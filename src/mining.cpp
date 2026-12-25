#include <Arduino.h>
#include <ArduinoJson.h>
#include <WiFi.h>
#include <esp_task_wdt.h>
#include <nvs_flash.h>
#include <nvs.h>
#include "ShaTests/nerdSHA256plus.h"
#include "stratum.h"
#include "mining.h"
#include "utils.h"
#include "monitor.h"
#include "timeconst.h"
#include "drivers/displays/display.h"
#include "drivers/storage/storage.h"
#include <mutex>
#include <new>
#include <list>
#include <map>
#include "mbedtls/sha256.h"
#include "i2c_master.h"
#include "consola.h"

// 10 Jobs per second
#define NONCE_PER_JOB_SW 4096

// M8AX - Tamaño de cada trozo de nonces del minero HW.
//  - ESP32 clásico con bucle en ensamblador: trozos grandes ( cada vez que se
//    vuelve a C hay un coste fijo: mutex, motor SHA, reset del periférico ).
//    Medido en el NerdMiner rápido: 256K es el punto óptimo.
//  - ESP32-S3 con bucle solapado: trozos de 64K ( ~0.2 s ): sale a C muy a
//    menudo y los que usan el motor SHA sin avisar esperan poco.
//  - Resto: igual que siempre.
#if defined(PIPELINED_ASM_MINING) && defined(CONFIG_IDF_TARGET_ESP32)
#define NONCE_PER_JOB_HW (256 * 1024)
#elif defined(PIPELINED_S3_MINING) && defined(CONFIG_IDF_TARGET_ESP32S3)
#define NONCE_PER_JOB_HW (64 * 1024)
#else
#define NONCE_PER_JOB_HW (16 * 1024)
#endif

// Los mineros SW y HW no deben probar nunca el mismo nonce de un trabajo ( el
// pool rechaza el segundo como "Duplicate" ). El bucle HW en ensamblador del
// ESP32 clásico busca nonces con los bytes invertidos desde su propio cursor,
// así que el espacio de nonces se reparte por el byte bajo del nonce nativo:
// los trozos SW solo usan nonces con byte bajo < 0x80 ( swNonce(): un trozo de
// 4096 nonces ocupa 8192 nativos ) y el cursor HW solo los de 0x80 en adelante.
#define SW_NONCE_SPAN (2 * NONCE_PER_JOB_SW)
static inline uint32_t swNonce(uint32_t start, uint32_t n)
{
  return start + ((n >> 7) << 8) + (n & 0x7F);
}
// #define I2C_SLAVE
// #define SHA256_VALIDATE
// #define RANDOM_NONCE
#define RANDOM_NONCE_MASK 0xFFFFC000

#ifdef HARDWARE_SHA265
#include <sha/sha_dma.h>
#include <hal/sha_hal.h>
#include <hal/sha_ll.h>

#if defined(CONFIG_IDF_TARGET_ESP32)
#include <sha/sha_parallel_engine.h>
#if defined(PIPELINED_ASM_MINING)
#include <driver/periph_ctrl.h>
#include <hal/efuse_hal.h>
#endif
#endif

#endif

nvs_handle_t stat_handle;
uint32_t templates = 0;
uint32_t hashes = 0;
uint32_t Mhashes = 0;
uint64_t totalKHashes = 0;
uint32_t elapsedKHs = 0;
uint64_t upTime = 0;

// M8AX - Pasa los hashes sueltos ( hashes ) a millones ( Mhashes ) en un solo
// paso indivisible: el monitor ( mayor prioridad, mismo núcleo ) leía entre las
// dos asignaciones y mostraba un hashrate absurdo durante un segundo.
static portMUX_TYPE s_hashMux = portMUX_INITIALIZER_UNLOCKED;
static void moveHashesToMega()
{
  portENTER_CRITICAL(&s_hashMux);
  uint32_t mh = hashes / 1000000;
  Mhashes += mh;
  hashes -= mh * 1000000;
  portEXIT_CRITICAL(&s_hashMux);
}

volatile uint32_t shares; // increase if blockhash has 32 bits of zeroes
volatile uint32_t valids; // increased if blockhash <= target

// M8AX - Shares que el pool ha rechazado ( solo desde el arranque, no se guarda en NVS ).
// Cuenta tanto las respuestas con "error" como las de "result": false sin error.
// No cambia "shares": lo que muestran tus pantallas sigue exactamente igual.
volatile uint32_t sharesRejected = 0;
volatile uint32_t sharesEnviados = 0; // Todos los que envio, no solo los de 32 bits que me acepta

// Track best diff
double best_diff = 0.0;

// Variables to hold data from custom textboxes
// Track mining stats in non volatile memory
extern TSettings Settings;

IPAddress serverIP(1, 1, 1, 1); // Temporally save poolIPaddres

// Global work data
static WiFiClient client;
static miner_data mMiner; // Global miner data (Create a miner class TODO)
mining_subscribe mWorker;
mining_job mJob;
monitor_data mMonitor;
static bool volatile isMinerSuscribed = false;
unsigned long mLastTXtoPool = millis();

int saveIntervals[7] = {5 * 60, 15 * 60, 30 * 60, 1 * 3600, 3 * 3600, 6 * 3600, 12 * 3600};
int saveIntervalsSize = sizeof(saveIntervals) / sizeof(saveIntervals[0]);
int currentIntervalIndex = 0;

bool checkPoolConnection(void)
{

  if (client.connected())
  {
    return true;
  }

  isMinerSuscribed = false;

  Serial.println("M8AX - Cliente No Conectado, Intentando Conectar...");

  // Resolve first time pool DNS and save IP
  if (serverIP == IPAddress(1, 1, 1, 1))
  {
    WiFi.hostByName(Settings.PoolAddress.c_str(), serverIP);
    Serial.printf("M8AX - DNS Resuelto E IP Guardada ( Primera Vez ) Obtenida: %s\n", serverIP.toString().c_str());
  }

  // Try connecting pool IP
  if (!client.connect(serverIP, Settings.PoolPort))
  {
    Serial.println("M8AX - Imposible Conectar A : " + Settings.PoolAddress);
    WiFi.hostByName(Settings.PoolAddress.c_str(), serverIP);
    Serial.printf("M8AX - DNS Resuelto, Obtenido: %s\n", serverIP.toString().c_str());
    return false;
  }

  return true;
}

// Implements a socketKeepAlive function and
// checks if pool is not sending any data to reconnect again.
// Even connection could be alive, pool could stop sending new job NOTIFY
unsigned long mStart0Hashrate = 0;
bool checkPoolInactivity(unsigned int keepAliveTime, unsigned long inactivityTime)
{

  uint64_t currentKHashes = (uint64_t)Mhashes * 1000 + hashes / 1000;
  unsigned long elapsedKHs = currentKHashes - totalKHashes;

  uint32_t time_now = millis();

  // If no shares sent to pool
  // send something to pool to hold socket oppened
  if ((uint32_t)(time_now - mLastTXtoPool) > keepAliveTime)
  {
    mLastTXtoPool = time_now;
    Serial.println("  M8AX - Enviando  : Mantener Conexión Activa Y Sugerir Dificultad");
    // if (client.print("{}\n") == 0) {
    tx_suggest_difficulty(client, DEFAULT_DIFFICULTY);
    /*if(tx_suggest_difficulty(client, DEFAULT_DIFFICULTY)){
      Serial.println("  M8AX - Enviando Mantener Conexión Activa A La Pool -> Detectado Cliente Desconectado");
      return true;
    }*/
  }

  if (elapsedKHs == 0)
  {
    // Check if hashrate is 0 during inactivityTIme
    if (mStart0Hashrate == 0)
      mStart0Hashrate = time_now;
    if ((time_now - mStart0Hashrate) > inactivityTime)
    {
      mStart0Hashrate = 0;
      return true;
    }
    return false;
  }

  mStart0Hashrate = 0;
  return false;
}

// Identidad del trabajo para enviar el share con su job aunque la pool
// cambie antes. Una sola copia por notify, compartida: con String en cada
// peticion y cada resultado de progreso reservaba y liberaba memoria
// decenas de veces por segundo y el heap libre bajaba unos 15K.
struct JobIdentity
{
  char job_id[129]; // hasta 128 que acepta la validacion, mas el cero final
  char ntime[16];
  char extranonce2[72];
  uint32_t nbits; // objetivo de SU trabajo, no del que haya al procesar el share
};

// Objetivo de red desde el nbits de un trabajo, igual que en utils.cpp.
// Se usa al comprobar si un share es bloque valido: el share puede venir
// de un trabajo anterior y mMiner ya ser el trabajo nuevo.
static void objetivoDesdeNbits(uint32_t nbits, uint8_t objetivo[32])
{
  memset(objetivo, 0, 32);
  int exponente = (int)(nbits >> 24);
  uint32_t mantisa = nbits & 0x007fffff;
  for (int k = 0; k < 3; k++)
  {
    int pos = 32 - exponente + k;
    if (pos >= 0 && pos < 32)
      objetivo[pos] = (uint8_t)((mantisa >> (16 - 8 * k)) & 0xFF);
  }
}

struct JobRequest
{
  std::shared_ptr<JobIdentity> identity;
  uint32_t id;
  uint32_t nonce_start;
  uint32_t nonce_count;
  double difficulty;
  uint8_t sha_buffer[128];
  uint32_t midstate[8];
  uint32_t bake[16];
};

struct JobResult
{
  std::shared_ptr<JobIdentity> identity; // solo en shares, el progreso no lo lleva
  double pool_difficulty = 0;
  uint32_t id;
  uint32_t nonce;
  uint32_t nonce_count;
  double difficulty;
  uint8_t hash[32];
};

static std::mutex s_job_mutex;
std::mutex g_hwShaMutex; // ver mining.h
#if defined(PIPELINED_S3_MINING)
std::atomic<int> g_hwShaWanted{0}; // ver mining.h
#endif
std::list<std::shared_ptr<JobRequest>> s_job_request_list_sw;
#ifdef HARDWARE_SHA265
std::list<std::shared_ptr<JobRequest>> s_job_request_list_hw;
#endif
std::list<std::shared_ptr<JobResult>> s_job_result_list;
static std::shared_ptr<JobIdentity> s_current_identity; // el del trabajo en curso
static volatile uint8_t s_working_current_job_id = 0xFF;

// En este firmware las excepciones de C++ NO funcionan ( un new que falla acaba en abort y reinicio ).
// Por eso antes de reservar memoria se comprueba que queda un bloque libre suficiente; si no, no se reserva.
#define MINERO_RAM_MIN 4096
static bool minerRamOk()
{
  // Lo miro una vez por segundo: pasear el heap a cada trozo me roba minado.
  static uint32_t ultimaVez = 0;
  static bool ultimoOk = true;
  if (millis() - ultimaVez < 1000)
    return ultimoOk;
  ultimaVez = millis();
  const uint32_t mb = ESP.getMaxAllocHeap();
  ultimoOk = mb >= MINERO_RAM_MIN;
  if (mb >= MINERO_RAM_MIN)
    return true;
  static uint32_t ultimoAviso = 0;
  if (millis() - ultimoAviso > 5000)
  {
    ultimoAviso = millis();
    Serial.printf("M8AX - [MINERO] RAM Baja ( Max Bloque %u ): No Reservo, Espero...\n", (unsigned)mb);
  }
  return false;
}

// Encola el resultado de un minero ( con s_job_mutex cogido ). Si la lista está
// llena ( el stratum ocupado un rato ) un resultado sin share se fundía antes y
// sus hashes nunca se contaban: ahora se suman al último resultado encolado.
// Los resultados con share se conservan; el tope duro solo protege de un
// stratum atascado.
static void pushJobResult(const std::shared_ptr<JobResult> &r, size_t limit)
{
  if (s_job_result_list.size() >= limit && !s_job_result_list.empty() &&
      (r->nonce == 0xFFFFFFFF || s_job_result_list.size() >= 4 * limit))
  {
    s_job_result_list.back()->nonce_count += r->nonce_count;
    return;
  }
  if (s_job_result_list.empty() && !minerRamOk())
    return; // sin RAM no se puede encolar ni un nodo
  s_job_result_list.push_back(r);
}

#if defined(PIPELINED_ASM_MINING) && defined(CONFIG_IDF_TARGET_ESP32)
// Con lo que trabaja el bucle HW en ensamblador ( el layout lo conoce el .S, ver
// src/pipelined_hw_sha_classic_v2.S ).
struct pl_ctx_t
{
  uint32_t hdr[20];      // palabras de la cabecera como las quiere el motor SHA ( bytes invertidos )
  uint32_t nonce;        // in: primer nonce a probar ( espacio invertido ); out: el siguiente
  uint32_t budget;       // in: nonces a probar; out: nonces sin probar
  volatile uint32_t run; // el ensamblador lo lee en cada nonce: ponerlo a 0 desde el
                         // stratum detiene al instante un trozo de un trabajo caducado
  uint32_t pad;          // 0x80000000
  uint32_t chk;          // solo builds de bench
};
static pl_ctx_t s_pl_ctx;
#endif

static bool JobPush(std::list<std::shared_ptr<JobRequest>> &job_list, uint32_t id, uint32_t nonce_start, uint32_t nonce_count, double difficulty,
                    const uint8_t *sha_buffer, const uint32_t *midstate, const uint32_t *bake)
{
  if (!minerRamOk())
    return false;
  std::shared_ptr<JobRequest> job = std::make_shared<JobRequest>();
  job->identity = s_current_identity;
  job->id = id;
  job->nonce_start = nonce_start;
  job->nonce_count = nonce_count;
  job->difficulty = difficulty;
  memcpy(job->sha_buffer, sha_buffer, sizeof(job->sha_buffer));
  memcpy(job->midstate, midstate, sizeof(job->midstate));
  memcpy(job->bake, bake, sizeof(job->bake));
  job_list.push_back(job);
  return true;
}

struct Submition
{
  double diff;
  bool is32bit;
  bool isValid;
};

static void MiningJobStop(uint32_t &job_pool, std::map<uint32_t, std::shared_ptr<Submition>> &submition_map)
{
  {
    std::lock_guard<std::mutex> lock(s_job_mutex);
    s_job_result_list.clear();
    s_job_request_list_sw.clear();
#ifdef HARDWARE_SHA265
    s_job_request_list_hw.clear();
#endif
  }
  s_working_current_job_id = 0xFF;
#if defined(PIPELINED_ASM_MINING) && defined(CONFIG_IDF_TARGET_ESP32)
  s_pl_ctx.run = 0; // que no termine el trozo del trabajo viejo
#endif
  job_pool = 0xFFFFFFFF;
  submition_map.clear();
}

#ifdef RANDOM_NONCE
uint64_t s_random_state = 1;
static uint32_t RandomGet()
{
  s_random_state += 0x9E3779B97F4A7C15ull;
  uint64_t z = s_random_state;
  z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
  z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
  return z ^ (z >> 31);
}

#endif

void runStratumWorker(void *name)
{

  // TEST: https://bitcoin.stackexchange.com/questions/22929/full-example-data-for-scrypt-stratum-client

  Serial.println("");
  Serial.printf("M8AX - [TRABAJADOR] Iniciado. Corriendo %s En Núcleo %d\n", (char *)name, xPortGetCoreID());

#ifdef DEBUG_MEMORY
  Serial.printf("### [Memoria Total / Memoria Libre / Memoria Libre Mínima]: %d / %d / %d \n", ESP.getHeapSize(), ESP.getFreeHeap(), ESP.getMinFreeHeap());
#endif

  std::map<uint32_t, std::shared_ptr<Submition>> s_submition_map;

#ifdef I2C_SLAVE
  std::vector<uint8_t> i2c_slave_vector;

  // scan for i2c slaves
  if (i2c_master_start() == 0)
    i2c_slave_vector = i2c_master_scan(0x0, 0x80);
  Serial.printf("M8AX - Encontrados %d Trabajadores Esclavos\n", i2c_slave_vector.size());
  if (!i2c_slave_vector.empty())
  {
    Serial.print("   M8AX - Trabajadores: ");
    for (size_t n = 0; n < i2c_slave_vector.size(); ++n)
      Serial.printf("0x%02X,", (uint32_t)i2c_slave_vector[n]);
    Serial.println("");
  }
#endif

  // connect to pool
  double currentPoolDifficulty = DEFAULT_DIFFICULTY;
  uint32_t nonce_pool = 0;
  uint32_t job_pool = 0xFFFFFFFF;
  uint32_t last_job_time = millis();

  // Autorizacion de wallet/clave pendiente de respuesta de la pool.
  // auth_id_pendiente = 0: nada que comprobar. auth_desde = 0 con id
  // distinto de 0: ya paso el tiempo de espera y sigo minando como antes,
  // pero aun acepto un rechazo tardio si la pool contesta despues.
  unsigned long auth_id_pendiente = 0;
  uint32_t auth_desde = 0;
  // Midstates del trabajo actual. Se rellenan con cada mining.notify y se vuelven
  // a leer en cada pasada para rellenar las colas de los mineros, así que tienen
  // que sobrevivir a una pasada del bucle ( declarados dentro del bucle, cada
  // relleno leía memoria de pila sin inicializar que solo "por casualidad"
  // seguía teniendo los valores buenos ).
  uint32_t hw_midstate[8] = {0};
  uint32_t diget_mid[8] = {0};
  uint32_t bake[16] = {0};
#if defined(CONFIG_IDF_TARGET_ESP32)
  uint8_t sha_buffer_swap[128] = {0};
#endif

  while (true)
  {
    try
    {

      if (WiFi.status() != WL_CONNECTED)
      {
        // WiFi is disconnected, so reconnect now
        mMonitor.NerdStatus = NM_Connecting;
        MiningJobStop(job_pool, s_submition_map);
        // Cierro el socket y marco no suscrito: si el corte fue breve el
        // socket puede quedar medio abierto y al volver el WiFi hay que
        // suscribirse de cero, no esperar un notify que no llega.
        client.stop();
        isMinerSuscribed = false;
        auth_id_pendiente = 0;
        auth_desde = 0;
        WiFi.reconnect();
        vTaskDelay(5000 / portTICK_PERIOD_MS);
        continue;
      }

      if (!checkPoolConnection())
      {
        // If server is not reachable add random delay for connection retries
        // Generate value between 1 and 60 secs
        MiningJobStop(job_pool, s_submition_map);
        vTaskDelay(((1 + rand() % 60) * 1000) / portTICK_PERIOD_MS);
        continue;
      }

      if (!isMinerSuscribed)
      {
        // Stop miner current jobs
        mWorker = init_mining_subscribe();

        // STEP 1: Pool server connection (SUBSCRIBE)
        if (!tx_mining_subscribe(client, mWorker))
        {
          client.stop();
          MiningJobStop(job_pool, s_submition_map);
          // Espera antes de reintentar: sin ella, una pool que rechaza
          // la suscripcion recibe un intento cada menos de 2 segundos
          // y puede banear por martilleo.
          vTaskDelay(5000 / portTICK_PERIOD_MS);
          continue;
        }

        strcpy(mWorker.wName, Settings.BtcWallet);
        strcpy(mWorker.wPass, Settings.PoolPassword);
        // STEP 2: Pool authorize work (Block Info)
        // La respuesta se comprueba en el bucle de lectura de abajo,
        // identificandola por auth_id_pendiente.
        if (!tx_mining_auth(client, mWorker.wName, mWorker.wPass, auth_id_pendiente))
        {
          auth_id_pendiente = 0;
          client.stop();
          MiningJobStop(job_pool, s_submition_map);
          continue;
        }
        auth_desde = millis();

        // STEP 3: Suggest pool difficulty
        tx_suggest_difficulty(client, currentPoolDifficulty);

        isMinerSuscribed = true;
        uint32_t time_now = millis();
        mLastTXtoPool = time_now;
        last_job_time = time_now;
      }

      // Si la pool no contesta a la autorizacion en 10 s, sigo como antes
      // de este arreglo ( hay pools que no contestan ): dejo de retener
      // shares, pero conservo el id por si llega un rechazo tardio.
      if (auth_id_pendiente != 0 && auth_desde != 0 &&
          (uint32_t)(millis() - auth_desde) >= 10 * 1000)
      {
        Serial.println("  M8AX - La Pool No Ha Contestado A La Autorización En 10 Segundos, Sigo Minando Como Antes...");
        auth_desde = 0;
      }

      // Si el hashrate lleva a cero mas de POOLINACTIVITY_TIME_ms (1 minuto), reiniciar la conexion con la pool
      if (checkPoolInactivity(KEEPALIVE_TIME_ms, POOLINACTIVITY_TIME_ms))
      {
        // Restart connection
        Serial.println("  M8AX - Detectado Más De 1 Minuto Sin Hashear. Cerrando El Socket Y Reabriendo...");
        client.stop();
        isMinerSuscribed = false;
        MiningJobStop(job_pool, s_submition_map);
        continue;
      }

      {
        uint32_t time_now = millis();
        if ((uint32_t)(time_now - last_job_time) >= 10 * 60 * 1000) // 10minutes without job
        {
          client.stop();
          isMinerSuscribed = false;
          MiningJobStop(job_pool, s_submition_map);
          continue;
        }
      }

      // Read pending messages from pool. Tope de 16 lineas por pasada:
      // una pool que inunde de mensajes no debe dejar al stratum sin
      // drenar shares ni rellenar colas; lo que quede se lee en la
      // siguiente vuelta del bucle principal.
      for (int leidas = 0, desdeLectura = (int)millis(); leidas < 16 && (uint32_t)(millis() - desdeLectura) < 2000 && client.connected() && client.available(); leidas++)
      {
        String line;
        if (!readPoolLine(client, line))
          continue; // Linea demasiado larga: descartada entera
        // Serial.println("  Received message from pool");
        stratum_method result = parse_mining_method(line);

        // Respuesta a mining.authorize: se identifica por su id, asi un
        // notify o un set_difficulty que lleguen antes se procesan igual
        // que siempre en el switch de abajo.
        if (auth_id_pendiente != 0 && result != MINING_NOTIFY && result != MINING_SET_DIFFICULTY)
        {
          int8_t auth = parse_mining_auth_result(line, auth_id_pendiente);
          if (auth != 2)
          {
            auth_id_pendiente = 0;
            auth_desde = 0;
            if (auth == 1)
            {
              Serial.println("  M8AX - La Pool Ha Aceptado La Wallet Y La Clave.");
              continue;
            }
            if (auth == 0)
            {
              // Formato no estandar: no rompo una pool que funcionaba.
              Serial.println("  M8AX - Respuesta De Autorización No Estándar, Sigo Minando Como Antes...");
              continue;
            }
            // auth == -1: rechazo explicito de wallet/clave.
            Serial.println("  M8AX - La Pool Ha Rechazado La Wallet O La Clave. Revisa La Wallet Y La Contraseña Del Pool En La Configuración.");
            Serial.println("  M8AX - Desconectando Y Esperando 30 Segundos Antes De Reintentar...");
            client.stop();
            isMinerSuscribed = false;
            MiningJobStop(job_pool, s_submition_map);
            vTaskDelay(30000 / portTICK_PERIOD_MS);
            break;
          }
        }

        switch (result)
        {
        case MINING_NOTIFY:
        {
          mining_job newJob;
          if (parse_mining_notify(line, newJob))
          {
            // Preparo el trabajo nuevo mientras el viejo sigue minando:
            // parar para calcular coinbase/merkle/midstate era tiempo
            // perdido en cada notify. Paro solo al intercambiar.
            miner_data newMiner = calculateMiningData(mWorker, newJob);

            // merkle_branch apunta al documento JSON global, que se
            // reutiliza al parsear el siguiente mensaje de la pool:
            // a partir de aqui ya no vale, se vacia para que un uso
            // futuro falle en vacio y no lea basura en silencio.
            newJob.merkle_branch = JsonArray();

            mMiner = newMiner; // los mineros trabajan con copias en su JobRequest

            memset(mMiner.bytearray_blockheader + 80, 0, 128 - 80);
            mMiner.bytearray_blockheader[80] = 0x80;
            mMiner.bytearray_blockheader[126] = 0x02;
            mMiner.bytearray_blockheader[127] = 0x80;

            nerd_mids(diget_mid, mMiner.bytearray_blockheader);
            nerd_sha256_bake(diget_mid, mMiner.bytearray_blockheader + 64, bake);

#if defined(CONFIG_IDF_TARGET_ESP32)
            for (int i = 0; i < 32; ++i)
              ((uint32_t *)sha_buffer_swap)[i] = __builtin_bswap32(((const uint32_t *)(mMiner.bytearray_blockheader))[i]);
#endif

#ifdef RANDOM_NONCE
            nonce_pool = RandomGet() & RANDOM_NONCE_MASK;
#else
#ifdef I2C_SLAVE
            if (!i2c_slave_vector.empty())
              nonce_pool = 0x10000000;
            else
#endif
              nonce_pool = 0xDA54E700; // nonce 0x00000000 is not possible, start from some random nonce
#endif

            HW_SHA_REQUEST(); // S3: el midstate HW de abajo necesita el motor SHA
#ifdef HARDWARE_SHA265
#if defined(CONFIG_IDF_TARGET_ESP32S2) || defined(CONFIG_IDF_TARGET_ESP32S3) || defined(CONFIG_IDF_TARGET_ESP32C3)
            g_hwShaMutex.lock();
            esp_sha_acquire_hardware();
            sha_hal_hash_block(SHA2_256, mMiner.bytearray_blockheader, 64 / 4, true);
            sha_hal_read_digest(SHA2_256, hw_midstate);
            esp_sha_release_hardware();
            g_hwShaMutex.unlock();
#endif
#endif
            // Intercambio: ahora si paro el trabajo viejo y encolo el nuevo
            {
              std::shared_ptr<JobIdentity> ident = std::make_shared<JobIdentity>();
              strncpy(ident->job_id, newJob.job_id.c_str(), sizeof(ident->job_id) - 1);
              ident->job_id[sizeof(ident->job_id) - 1] = 0;
              strncpy(ident->ntime, newJob.ntime.c_str(), sizeof(ident->ntime) - 1);
              ident->ntime[sizeof(ident->ntime) - 1] = 0;
              strncpy(ident->extranonce2, mWorker.extranonce2.c_str(), sizeof(ident->extranonce2) - 1);
              ident->extranonce2[sizeof(ident->extranonce2) - 1] = 0;
              ident->nbits = (uint32_t)strtoul(newJob.nbits.c_str(), NULL, 16);
              s_current_identity = ident;
            }
            mJob = newJob;
            templates++;
            job_pool++;
            s_working_current_job_id = job_pool & 0xFF;
#if defined(PIPELINED_ASM_MINING) && defined(CONFIG_IDF_TARGET_ESP32)
            s_pl_ctx.run = 0; // ...y para el bucle HW a mitad de trozo ahora mismo
#endif
            last_job_time = millis();
            mLastTXtoPool = last_job_time;
            moveHashesToMega();
            {
              std::lock_guard<std::mutex> lock(s_job_mutex);
              s_job_request_list_sw.clear();
#ifdef HARDWARE_SHA265
              s_job_request_list_hw.clear();
#endif
              for (int i = 0; i < 4; ++i)
              {
#if 1
                JobPush(s_job_request_list_sw, job_pool, nonce_pool, NONCE_PER_JOB_SW, currentPoolDifficulty, mMiner.bytearray_blockheader, diget_mid, bake);
#ifdef RANDOM_NONCE
                nonce_pool = RandomGet() & RANDOM_NONCE_MASK;
#else
                nonce_pool += SW_NONCE_SPAN;
#endif
#endif
#ifdef HARDWARE_SHA265
#if defined(CONFIG_IDF_TARGET_ESP32)
                JobPush(s_job_request_list_hw, job_pool, nonce_pool, NONCE_PER_JOB_HW, currentPoolDifficulty, sha_buffer_swap, hw_midstate, bake);
#else
                JobPush(s_job_request_list_hw, job_pool, nonce_pool, NONCE_PER_JOB_HW, currentPoolDifficulty, mMiner.bytearray_blockheader, hw_midstate, bake);
#endif
#ifdef RANDOM_NONCE
                nonce_pool = RandomGet() & RANDOM_NONCE_MASK;
#else
                nonce_pool += NONCE_PER_JOB_HW;
#endif
#endif
              }
            }
#ifdef I2C_SLAVE
            i2c_feed_slaves(i2c_slave_vector, job_pool & 0xFF, 0x20, currentPoolDifficulty, mMiner.bytearray_blockheader);
#endif
          }
          else
          {
            Serial.println("M8AX - Error De Análisis, Es Necesario Reiniciar...");
            client.stop();
            isMinerSuscribed = false;
            MiningJobStop(job_pool, s_submition_map);
          }
        }
        break;
        case MINING_SET_DIFFICULTY:
          parse_mining_set_difficulty(line, currentPoolDifficulty);
          break;
        case STRATUM_SUCCESS:
        {
          unsigned long id = parse_extract_id(line);
          auto itt = s_submition_map.find(id);
          if (itt != s_submition_map.end())
          {
            // "result": false sin "error": el pool lo ha rechazado aunque la respuesta sea de éxito
            bool rechazado = false;
            {
              StaticJsonDocument<512> rdoc;
              if (deserializeJson(rdoc, line) == DeserializationError::Ok && rdoc["result"].is<bool>() && !rdoc["result"].as<bool>())
              {
                rechazado = true;
                sharesRejected++;
                Serial.printf("M8AX - Rechazo De Envío %lu ( Resultado = Falso ) - Rechazados Totales: %u\n", id, (unsigned)sharesRejected);
              }
            }
            if (!rechazado && itt->second->diff > best_diff)
              best_diff = itt->second->diff;
            if (!rechazado && itt->second->is32bit)
              shares++;
            if (!rechazado && itt->second->isValid)
            {
              Serial.println("M8AX - !!! FELICIDADES !!! BLOQUE VÁLIDO ENCONTRADO...");
              valids++;
            }
            s_submition_map.erase(itt);
          }
        }
        break;
        case STRATUM_PARSE_ERROR:
        {
          unsigned long id = parse_extract_id(line);
          auto itt = s_submition_map.find(id);
          if (itt != s_submition_map.end())
          {
            Serial.printf("M8AX - Rechazo De Envío %d\n", id);
            sharesRejected++;
            Serial.printf("M8AX - Rechazados Totales: %u\n", (unsigned)sharesRejected);
            s_submition_map.erase(itt);
          }
        }
        break;
        default:
        {
          Serial.println("  M8AX - JSON Analizado: Desconocido");
          unsigned long id = parse_extract_id(line);
          auto itt = s_submition_map.find(id);
          if (itt != s_submition_map.end())
          {
            sharesRejected++;
            Serial.printf("M8AX - Rechazo De Envío %lu ( Error No Estándar ) - Rechazados Totales: %u\n", id, (unsigned)sharesRejected);
            s_submition_map.erase(itt);
          }
        }
        break;
        }
      }
      std::list<std::shared_ptr<JobResult>> job_result_list;
#ifdef I2C_SLAVE
      if (i2c_slave_vector.empty() || job_pool == 0xFFFFFFFF)
      {
        vTaskDelay(50 / portTICK_PERIOD_MS); // Small delay
      }
      else
      {
        uint32_t time_start = millis();
        i2c_hit_slaves(i2c_slave_vector);
        vTaskDelay(5 / portTICK_PERIOD_MS);
        uint32_t nonces_done = 0;
        std::vector<uint32_t> nonce_vector = i2c_harvest_slaves(i2c_slave_vector, job_pool & 0xFF, nonces_done);
        hashes += nonces_done;
        for (size_t n = 0; n < nonce_vector.size(); ++n)
        {
          if (!minerRamOk())
            break;
          std::shared_ptr<JobResult> result = std::make_shared<JobResult>();
          ((uint32_t *)(mMiner.bytearray_blockheader + 64 + 12))[0] = nonce_vector[n];
          if (nerd_sha256d_baked(diget_mid, mMiner.bytearray_blockheader + 64, bake, result->hash))
          {
            result->identity = s_current_identity;
            result->pool_difficulty = currentPoolDifficulty;
            result->id = job_pool;
            result->nonce = nonce_vector[n];
            result->nonce_count = 0;
            result->difficulty = diff_from_target(result->hash);
            job_result_list.push_back(result);
          }
        }
        uint32_t time_end = millis();
        // if (nonces_done > 16384)
        // Serial.printf("Harvest slaves in %dms hashes=%d\n", time_end - time_start, nonces_done);
        if (time_end > time_start)
        {
          uint32_t elapsed = time_end - time_start;
          if (elapsed < 50)
            vTaskDelay((50 - elapsed) / portTICK_PERIOD_MS);
        }
        else
          vTaskDelay(40 / portTICK_PERIOD_MS);
      }
#else
      vTaskDelay(50 / portTICK_PERIOD_MS); // Small delay
#endif

      if (job_pool != 0xFFFFFFFF)
      {
        std::lock_guard<std::mutex> lock(s_job_mutex);
        if (minerRamOk())
        {
          job_result_list.insert(job_result_list.end(), s_job_result_list.begin(), s_job_result_list.end());
          s_job_result_list.clear();
        }

#if 1
        while (s_job_request_list_sw.size() < 4)
        {
          if (!JobPush(s_job_request_list_sw, job_pool, nonce_pool, NONCE_PER_JOB_SW, currentPoolDifficulty, mMiner.bytearray_blockheader, diget_mid, bake))
            break;
#ifdef RANDOM_NONCE
          nonce_pool = RandomGet() & RANDOM_NONCE_MASK;
#else
          nonce_pool += SW_NONCE_SPAN;
#endif
        }
#endif

#ifdef HARDWARE_SHA265
        while (s_job_request_list_hw.size() < 4)
        {
#if defined(CONFIG_IDF_TARGET_ESP32)
          if (!JobPush(s_job_request_list_hw, job_pool, nonce_pool, NONCE_PER_JOB_HW, currentPoolDifficulty, sha_buffer_swap, hw_midstate, bake))
            break;
#else
          if (!JobPush(s_job_request_list_hw, job_pool, nonce_pool, NONCE_PER_JOB_HW, currentPoolDifficulty, mMiner.bytearray_blockheader, hw_midstate, bake))
            break;
#endif
#ifdef RANDOM_NONCE
          nonce_pool = RandomGet() & RANDOM_NONCE_MASK;
#else
          nonce_pool += NONCE_PER_JOB_HW;
#endif
        }
#endif
      }

      while (!job_result_list.empty())
      {
        std::shared_ptr<JobResult> res = job_result_list.front();
        job_result_list.pop_front();

        hashes += res->nonce_count;
        if (hashes >= 1000000000U) // a 1 MH/s el contador de 32 bits daría la vuelta en ~70 min sin trabajos nuevos
          moveHashesToMega();
        if (res->identity && res->difficulty > res->pool_difficulty && res->nonce != 0xFFFFFFFF)
        {
          if (!client.connected())
            break;
          // Sin autorizacion confirmada la pool rechazaria el share:
          // lo descarto ( en una pool normal la respuesta llega mucho
          // antes que el primer share ). Pasado el tiempo de espera
          // auth_desde vale 0 y se envia como antes.
          if (auth_id_pendiente != 0 && auth_desde != 0)
            continue;
          unsigned long sumbit_id = 0;
          // El share va con su trabajo, aunque la pool ya haya cambiado
          mining_job shareJob = mJob;
          shareJob.job_id = res->identity->job_id;
          shareJob.ntime = res->identity->ntime;
          mining_subscribe shareWorker = mWorker;
          shareWorker.extranonce2 = res->identity->extranonce2;
          tx_mining_submit(client, shareWorker, shareJob, res->nonce, sumbit_id);
          sharesEnviados++;
          Serial.print("   - Acción De Dificultad Actual : ");
          Serial.println(res->difficulty, 12);
          Serial.print("   - Dificultad Actual De La Pool: ");
          Serial.println(currentPoolDifficulty, 12);
          Serial.print("   - TRANSACCIÓN TX              : ");
          for (size_t i = 0; i < 32; i++)
            Serial.printf("%02x", res->hash[i]);
          Serial.println("");
          mLastTXtoPool = millis();
          if (!minerRamOk())
            continue;
          std::shared_ptr<Submition> submition = std::make_shared<Submition>();
          submition->diff = res->difficulty;
          submition->is32bit = (res->hash[29] == 0 && res->hash[28] == 0);
          if (submition->is32bit)
          {
            // Contra el objetivo de su trabajo, no el del trabajo actual
            uint8_t objetivo[32];
            objetivoDesdeNbits(res->identity->nbits, objetivo);
            submition->isValid = checkValid(res->hash, objetivo);
          }
          else
            submition->isValid = false;

          s_submition_map.insert(std::make_pair(sumbit_id, submition));
          if (s_submition_map.size() > 32)
            s_submition_map.erase(s_submition_map.begin());
        }
      }
    }
    catch (const std::bad_alloc &)
    {
      Serial.println("M8AX - [TRABAJADOR] Sin RAM Libre: Espero Un Segundo Y Reintento");
      vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
  }
}

//////////////////THREAD CALLS///////////////////

void minerWorkerSw(void *task_id)
{
  unsigned int miner_id = (uint32_t)task_id;
  Serial.printf("[MINERO-M8AX] - %d - ¡ Comenzando Tareas De Minado Por SoftWare !\n", miner_id);

  std::shared_ptr<JobRequest> job;
  std::shared_ptr<JobResult> result;
  uint8_t hash[32];
  uint32_t wdt_counter = 0;
  while (1)
  {
    {
      std::lock_guard<std::mutex> lock(s_job_mutex);
      if (result)
      {
        pushJobResult(result, 16);
        result.reset();
      }
      if (!s_job_request_list_sw.empty())
      {
        job = s_job_request_list_sw.front();
        s_job_request_list_sw.pop_front();
      }
      else
        job.reset();
    }
    if (job)
    {
      if (!minerRamOk())
      {
        job.reset();
        vTaskDelay(100 / portTICK_PERIOD_MS);
        esp_task_wdt_reset();
        continue;
      }
      result = std::make_shared<JobResult>();
      // Identidad de su trabajo: sin ella el stratum descarta el share
      result->identity = job->identity;
      result->pool_difficulty = job->difficulty;
      result->difficulty = job->difficulty;
      result->nonce = 0xFFFFFFFF;
      result->id = job->id;
      result->nonce_count = job->nonce_count;
      uint8_t job_in_work = job->id & 0xFF;
      for (uint32_t n = 0; n < job->nonce_count; ++n)
      {
        ((uint32_t *)(job->sha_buffer + 64 + 12))[0] = swNonce(job->nonce_start, n);
#if defined(NERD_SW_ASM)
        // Primero el prefiltro en ensamblador ( ESP32 clásico y S3 ); la versión en C
        // solo se ejecuta para el 1 nonce de cada 65536 que lo pasa, para dar el hash.
        if (nerd_sha256d_prefilter(job->midstate, job->sha_buffer + 64, job->bake) &&
            nerd_sha256d_baked(job->midstate, job->sha_buffer + 64, job->bake, hash))
#else
        if (nerd_sha256d_baked(job->midstate, job->sha_buffer + 64, job->bake, hash))
#endif
        {
          double diff_hash = diff_from_target(hash);
          if (diff_hash > result->difficulty)
          {
            result->difficulty = diff_hash;
            result->nonce = swNonce(job->nonce_start, n);
            memcpy(result->hash, hash, 32);
          }
        }

        if ((uint16_t)(n & 0xFF) == 0 && s_working_current_job_id != job_in_work)
        {
          result->nonce_count = n + 1;
          break;
        }
      }
    }
    else
      vTaskDelay(2 / portTICK_PERIOD_MS);

    wdt_counter++;
    if (wdt_counter >= 8)
    {
      wdt_counter = 0;
      esp_task_wdt_reset();
    }
  }
}

#ifdef HARDWARE_SHA265

#if defined(CONFIG_IDF_TARGET_ESP32S2) || defined(CONFIG_IDF_TARGET_ESP32S3) || defined(CONFIG_IDF_TARGET_ESP32C3)

static inline void nerd_sha_ll_fill_text_block_sha256(const void *input_text, uint32_t nonce)
{
  uint32_t *data_words = (uint32_t *)input_text;
  uint32_t *reg_addr_buf = (uint32_t *)(SHA_TEXT_BASE);

  REG_WRITE(&reg_addr_buf[0], data_words[0]);
  REG_WRITE(&reg_addr_buf[1], data_words[1]);
  REG_WRITE(&reg_addr_buf[2], data_words[2]);
#if 0
    REG_WRITE(&reg_addr_buf[3], nonce);
    //REG_WRITE(&reg_addr_buf[3], data_words[3]);    
    REG_WRITE(&reg_addr_buf[4], data_words[4]);
    REG_WRITE(&reg_addr_buf[5], data_words[5]);
    REG_WRITE(&reg_addr_buf[6], data_words[6]);
    REG_WRITE(&reg_addr_buf[7], data_words[7]);
    REG_WRITE(&reg_addr_buf[8], data_words[8]);
    REG_WRITE(&reg_addr_buf[9], data_words[9]);
    REG_WRITE(&reg_addr_buf[10], data_words[10]);
    REG_WRITE(&reg_addr_buf[11], data_words[11]);
    REG_WRITE(&reg_addr_buf[12], data_words[12]);
    REG_WRITE(&reg_addr_buf[13], data_words[13]);
    REG_WRITE(&reg_addr_buf[14], data_words[14]);
    REG_WRITE(&reg_addr_buf[15], data_words[15]);
#else
  REG_WRITE(&reg_addr_buf[3], nonce);
  REG_WRITE(&reg_addr_buf[4], 0x00000080);
  REG_WRITE(&reg_addr_buf[5], 0x00000000);
  REG_WRITE(&reg_addr_buf[6], 0x00000000);
  REG_WRITE(&reg_addr_buf[7], 0x00000000);
  REG_WRITE(&reg_addr_buf[8], 0x00000000);
  REG_WRITE(&reg_addr_buf[9], 0x00000000);
  REG_WRITE(&reg_addr_buf[10], 0x00000000);
  REG_WRITE(&reg_addr_buf[11], 0x00000000);
  REG_WRITE(&reg_addr_buf[12], 0x00000000);
  REG_WRITE(&reg_addr_buf[13], 0x00000000);
  REG_WRITE(&reg_addr_buf[14], 0x00000000);
  REG_WRITE(&reg_addr_buf[15], 0x80020000);
#endif
}

static inline void nerd_sha_ll_fill_text_block_sha256_inter()
{
  uint32_t *reg_addr_buf = (uint32_t *)(SHA_TEXT_BASE);

  DPORT_INTERRUPT_DISABLE();
  REG_WRITE(&reg_addr_buf[0], DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 0 * 4));
  REG_WRITE(&reg_addr_buf[1], DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 1 * 4));
  REG_WRITE(&reg_addr_buf[2], DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 2 * 4));
  REG_WRITE(&reg_addr_buf[3], DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 3 * 4));
  REG_WRITE(&reg_addr_buf[4], DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 4 * 4));
  REG_WRITE(&reg_addr_buf[5], DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 5 * 4));
  REG_WRITE(&reg_addr_buf[6], DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 6 * 4));
  REG_WRITE(&reg_addr_buf[7], DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 7 * 4));
  DPORT_INTERRUPT_RESTORE();

  REG_WRITE(&reg_addr_buf[8], 0x00000080);
  REG_WRITE(&reg_addr_buf[9], 0x00000000);
  REG_WRITE(&reg_addr_buf[10], 0x00000000);
  REG_WRITE(&reg_addr_buf[11], 0x00000000);
  REG_WRITE(&reg_addr_buf[12], 0x00000000);
  REG_WRITE(&reg_addr_buf[13], 0x00000000);
  REG_WRITE(&reg_addr_buf[14], 0x00000000);
  REG_WRITE(&reg_addr_buf[15], 0x00010000);
}

static inline void nerd_sha_ll_read_digest(void *ptr)
{
  DPORT_INTERRUPT_DISABLE();
  ((uint32_t *)ptr)[0] = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 0 * 4);
  ((uint32_t *)ptr)[1] = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 1 * 4);
  ((uint32_t *)ptr)[2] = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 2 * 4);
  ((uint32_t *)ptr)[3] = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 3 * 4);
  ((uint32_t *)ptr)[4] = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 4 * 4);
  ((uint32_t *)ptr)[5] = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 5 * 4);
  ((uint32_t *)ptr)[6] = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 6 * 4);
  ((uint32_t *)ptr)[7] = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 7 * 4);
  DPORT_INTERRUPT_RESTORE();
}

static inline bool nerd_sha_ll_read_digest_if(void *ptr)
{
  DPORT_INTERRUPT_DISABLE();
  uint32_t last = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 7 * 4);
#if 1
  if ((uint16_t)(last >> 16) != 0)
  {
    DPORT_INTERRUPT_RESTORE();
    return false;
  }
#endif

  ((uint32_t *)ptr)[7] = last;
  ((uint32_t *)ptr)[0] = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 0 * 4);
  ((uint32_t *)ptr)[1] = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 1 * 4);
  ((uint32_t *)ptr)[2] = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 2 * 4);
  ((uint32_t *)ptr)[3] = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 3 * 4);
  ((uint32_t *)ptr)[4] = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 4 * 4);
  ((uint32_t *)ptr)[5] = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 5 * 4);
  ((uint32_t *)ptr)[6] = DPORT_SEQUENCE_REG_READ(SHA_H_BASE + 6 * 4);
  DPORT_INTERRUPT_RESTORE();
  return true;
}

static inline void nerd_sha_ll_write_digest(void *digest_state)
{
  uint32_t *digest_state_words = (uint32_t *)digest_state;
  uint32_t *reg_addr_buf = (uint32_t *)(SHA_H_BASE);

  REG_WRITE(&reg_addr_buf[0], digest_state_words[0]);
  REG_WRITE(&reg_addr_buf[1], digest_state_words[1]);
  REG_WRITE(&reg_addr_buf[2], digest_state_words[2]);
  REG_WRITE(&reg_addr_buf[3], digest_state_words[3]);
  REG_WRITE(&reg_addr_buf[4], digest_state_words[4]);
  REG_WRITE(&reg_addr_buf[5], digest_state_words[5]);
  REG_WRITE(&reg_addr_buf[6], digest_state_words[6]);
  REG_WRITE(&reg_addr_buf[7], digest_state_words[7]);
}

static inline void nerd_sha_hal_wait_idle()
{
  while (REG_READ(SHA_BUSY_REG))
  {
  }
}

#if defined(PIPELINED_S3_MINING) && defined(CONFIG_IDF_TARGET_ESP32S3)
// Bucle HW solapado del ESP32-S3 ( flag PIPELINED_S3_MINING ).
//
// Medido en el chip: un bloque se calcula en ~150 ciclos de CPU, pero cada acceso
// a un registro cruza el bus de periféricos de 80 MHz ( ~12 ciclos por escritura,
// ~24 por lectura ), así que el bucle normal gasta casi todos sus ~1080 ciclos
// por nonce en tráfico de registros. El motor guarda el TEXT en el disparo y no
// toca los registros después, lo que permite dos ahorros:
//   - el TEXT del bloque siguiente se escribe mientras el actual se calcula;
//   - solo se escriben las palabras que cambian entre los dos bloques.
// Resultado: ~740 ciclos por nonce ( 324 KH/s frente a 222 ), todos los hashes
// comprobados.
//
// Prueba `count` nonces desde `nonce`. Devuelve cuántos hizo; *hit se pone a true
// cuando el último tiene los 16 bits a cero de un candidato ( el que llama lo
// recalcula en software ).
static uint32_t __attribute__((noinline, optimize("O2")))
s3_pl_mine(const uint32_t *mid, const uint32_t *tail, uint32_t nonce, uint32_t count, bool *hit)
{
  volatile uint32_t *const text = (volatile uint32_t *)SHA_TEXT_BASE;
  volatile uint32_t *const h = (volatile uint32_t *)SHA_H_BASE;
  volatile uint32_t *const busy = (volatile uint32_t *)SHA_BUSY_REG;
  const uint32_t m0 = mid[0], m1 = mid[1], m2 = mid[2], m3 = mid[3], m4 = mid[4], m5 = mid[5], m6 = mid[6],
                 m7 = mid[7];
  const uint32_t t0 = tail[0], t1 = tail[1], t2 = tail[2];

  // Segundo bloque de la cabecera para el primer nonce
  text[0] = t0;
  text[1] = t1;
  text[2] = t2;
  text[3] = nonce;
  text[4] = 0x00000080;
  for (int i = 5; i < 15; ++i)
    text[i] = 0;
  text[15] = 0x80020000;

  for (uint32_t i = 0; i < count; ++i)
  {
    h[0] = m0; // midstate del primer bloque de la cabecera
    h[1] = m1;
    h[2] = m2;
    h[3] = m3;
    h[4] = m4;
    h[5] = m5;
    h[6] = m6;
    h[7] = m7;
    REG_WRITE(SHA_CONTINUE_REG, 1); // primer hash
    text[8] = 0x00000080;           // mientras tanto: las palabras fijas del bloque del segundo hash
    text[15] = 0x00010000;          // ( 9..14 son cero en los dos bloques )
    while (*busy)
    {
    }
    text[0] = h[0];
    text[1] = h[1];
    text[2] = h[2];
    text[3] = h[3];
    text[4] = h[4];
    text[5] = h[5];
    text[6] = h[6];
    text[7] = h[7];
    REG_WRITE(SHA_START_REG, 1); // segundo hash
    text[0] = t0;                // mientras tanto: el bloque de cabecera del siguiente nonce
    text[1] = t1;
    text[2] = t2;
    text[3] = nonce + i + 1;
    text[4] = 0x00000080;
    text[5] = 0;
    text[6] = 0;
    text[7] = 0;
    text[8] = 0;
    text[15] = 0x80020000;
    while (*busy)
    {
    }
    if ((h[7] >> 16) == 0)
    {
      *hit = true;
      return i + 1;
    }
  }
  *hit = false;
  return count;
}

// Prueba de respuesta conocida: para la cabecera hdr[i] = i * 37 + 11, estos son
// los únicos candidatos entre los 131072 nonces desde 0x1000. El bucle la pasa si
// da exactamente estos, en orden.
static bool s3_pl_selftest()
{
  static const uint32_t expected[] = {0x642c, 0x66ce, 0x731b, 0x7697, 0x1478f};
  const uint32_t first = 0x1000, last = first + 131072;
  uint8_t hdr[80];
  uint32_t mid[8];
  for (int i = 0; i < 80; ++i)
    hdr[i] = (uint8_t)(i * 37 + 11);

  g_hwShaMutex.lock();
  esp_sha_acquire_hardware();
  sha_hal_hash_block(SHA2_256, hdr, 64 / 4, true);
  sha_hal_read_digest(SHA2_256, mid);
  REG_WRITE(SHA_MODE_REG, SHA2_256);
  size_t found = 0;
  bool ok = true;
  uint32_t n = first;
  while (n != last)
  {
    bool hit = false;
    n += s3_pl_mine(mid, (const uint32_t *)(hdr + 64), n, last - n, &hit);
    if (!hit)
      break;
    if (found >= sizeof(expected) / sizeof(expected[0]) || expected[found] != n - 1)
    {
      ok = false;
      break;
    }
    found++;
  }
  esp_sha_release_hardware();
  g_hwShaMutex.unlock();
  return ok && found == sizeof(expected) / sizeof(expected[0]);
}
#endif // PIPELINED_S3_MINING

// #define VALIDATION
void minerWorkerHw(void *task_id)
{
  unsigned int miner_id = (uint32_t)task_id;
  Serial.printf("[MINERO-MVIIIAX] - %d - ¡ Comenzando Tareas De Minado Por HardWare !\n", miner_id);

  std::shared_ptr<JobRequest> job;
  std::shared_ptr<JobResult> result;
  uint8_t interResult[64];
  uint8_t hash[32];
  uint8_t digest_mid[32];
  uint8_t sha_buffer[64];
  uint32_t wdt_counter = 0;

#if defined(PIPELINED_S3_MINING) && defined(CONFIG_IDF_TARGET_ESP32S3)
  // La mejor de tres: una pasada perturbada no debe costar el bucle rápido durante
  // todo el tiempo encendido; si falla se usa el bucle normal de abajo.
  const bool s3_pl_ok = s3_pl_selftest() || s3_pl_selftest() || s3_pl_selftest();
  Serial.printf("M8AX - [MINERO] Bucle HW SHA: %s\n", s3_pl_ok ? "Solapado ( Rápido )" : "Normal ( El Solapado Falló Su Autotest )");
#endif

#ifdef VALIDATION
  uint8_t doubleHash[32];
  uint32_t diget_mid[8];
  uint32_t bake[16];
#endif

  while (1)
  {
    {
      std::lock_guard<std::mutex> lock(s_job_mutex);
      if (result)
      {
        pushJobResult(result, 16);
        result.reset();
      }
      if (!s_job_request_list_hw.empty())
      {
        job = s_job_request_list_hw.front();
        s_job_request_list_hw.pop_front();
      }
      else
        job.reset();
    }
    if (job)
    {
      if (!minerRamOk())
      {
        job.reset();
        vTaskDelay(100 / portTICK_PERIOD_MS);
        esp_task_wdt_reset();
        continue;
      }
      result = std::make_shared<JobResult>();
      // Identidad de su trabajo: sin ella el stratum descarta el share
      result->identity = job->identity;
      result->pool_difficulty = job->difficulty;
      result->id = job->id;
      result->nonce = 0xFFFFFFFF;
      result->nonce_count = job->nonce_count;
      result->difficulty = job->difficulty;
      uint8_t job_in_work = job->id & 0xFF;
      memcpy(digest_mid, job->midstate, sizeof(digest_mid));
      memcpy(sha_buffer, job->sha_buffer + 64, sizeof(sha_buffer));
#ifdef VALIDATION
      nerd_mids(diget_mid, job->sha_buffer);
      nerd_sha256_bake(diget_mid, job->sha_buffer + 64, bake);
#endif

      g_hwShaMutex.lock();
      esp_sha_acquire_hardware();
      REG_WRITE(SHA_MODE_REG, SHA2_256);
      uint32_t nend = job->nonce_start + job->nonce_count;
#if defined(PIPELINED_S3_MINING) && defined(CONFIG_IDF_TARGET_ESP32S3)
      if (s3_pl_ok)
      {
        // Midstate por software de este trabajo, para recalcular los candidatos
        uint32_t sw_mid[8], sw_bake[16];
        nerd_mids(sw_mid, job->sha_buffer);
        nerd_sha256_bake(sw_mid, job->sha_buffer + 64, sw_bake);

        uint32_t n = job->nonce_start;
        uint32_t reported = 0; // nonces ya entregados a la tarea stratum
        while (n != nend)
        {
          // Hasta el siguiente múltiplo de 256, donde se mira si el trabajo caducó
          uint32_t want = 256 - (n & 0xFF);
          if (want > nend - n)
            want = nend - n;
          bool hit = false;
          n += s3_pl_mine((const uint32_t *)digest_mid, (const uint32_t *)sha_buffer, n, want, &hit);

          if (hit)
          {
            const uint32_t cand = n - 1;
            ((uint32_t *)(job->sha_buffer + 64 + 12))[0] = cand;
            uint8_t sw_hash[32];
            bool confirmed = nerd_sha256d_baked(sw_mid, job->sha_buffer + 64, sw_bake, sw_hash);
            const double cand_diff = confirmed && isSha256Valid(sw_hash) ? diff_from_target(sw_hash) : 0.0;
            if (cand_diff > job->difficulty)
            {
              // Un share: se entrega ya, no al acabar el trozo ( un cambio de
              // trabajo entremedias lo invalidaría ).
              std::shared_ptr<JobResult> share = std::make_shared<JobResult>();
              share->identity = job->identity;
              share->pool_difficulty = job->difficulty;
              share->id = job->id;
              share->nonce = cand;
              share->nonce_count = 0;
              share->difficulty = cand_diff;
              memcpy(share->hash, sw_hash, sizeof(sw_hash));
              std::lock_guard<std::mutex> lock(s_job_mutex);
              pushJobResult(share, 64);
            }
          }

          const uint32_t done = n - job->nonce_start;
          if (s_working_current_job_id != job_in_work)
          {
            nend = n; // trabajo caducado: parar aquí
          }
          else if (n != nend && g_hwShaWanted.load() != 0)
          {
            // Alguien necesita el motor SHA ( ver mining.h ): se le cede y me
            // aparto hasta que acabe.
            esp_sha_release_hardware();
            g_hwShaMutex.unlock();
            while (g_hwShaWanted.load() != 0)
              vTaskDelay(1);
            g_hwShaMutex.lock();
            esp_sha_acquire_hardware();
            REG_WRITE(SHA_MODE_REG, SHA2_256);
            continue;
          }
          else if (n != nend && done - reported >= 32768)
          {
            // El trabajo se cuenta a trozos pequeños: un trozo dura casi un
            // segundo y contarlo solo al final hace que el hashrate mostrado
            // salte entre segundos con un trozo y con dos.
            std::shared_ptr<JobResult> progress = std::make_shared<JobResult>();
            progress->id = job->id;
            progress->nonce = 0xFFFFFFFF;
            progress->nonce_count = done - reported;
            progress->difficulty = job->difficulty;
            reported = done;
            std::lock_guard<std::mutex> lock(s_job_mutex);
            pushJobResult(progress, 64);
          }
        }
        result->nonce_count = (n - job->nonce_start) - reported;
      }
      else
#endif
        for (uint32_t n = job->nonce_start; n < nend; ++n)
        {
          // nerd_sha_hal_wait_idle();
          nerd_sha_ll_write_digest(digest_mid);
          // nerd_sha_hal_wait_idle();
          nerd_sha_ll_fill_text_block_sha256(sha_buffer, n);
          // sha_ll_continue_block(SHA2_256);
          REG_WRITE(SHA_CONTINUE_REG, 1);

          sha_ll_load(SHA2_256);
          nerd_sha_hal_wait_idle();
          nerd_sha_ll_fill_text_block_sha256_inter();
          // sha_ll_start_block(SHA2_256);
          REG_WRITE(SHA_START_REG, 1);
          sha_ll_load(SHA2_256);
          nerd_sha_hal_wait_idle();
          if (nerd_sha_ll_read_digest_if(hash))
          {
          // Serial.printf("Hw 16bit Share, nonce=0x%X\n", n);
#ifdef VALIDATION
            // Validation
            ((uint32_t *)(job->sha_buffer + 64 + 12))[0] = n;
            nerd_sha256d_baked(diget_mid, job->sha_buffer + 64, bake, doubleHash);
            for (int i = 0; i < 32; ++i)
            {
              if (hash[i] != doubleHash[i])
              {
                Serial.println("***HW Sha256 Esp32s3 Error Detectado***");
                break;
              }
            }
#endif
            //~5 per second
            double diff_hash = diff_from_target(hash);
            if (diff_hash > result->difficulty)
            {
              if (isSha256Valid(hash))
              {
                result->difficulty = diff_hash;
                result->nonce = n;
                memcpy(result->hash, hash, sizeof(hash));
              }
            }
          }
          if (
              (uint8_t)(n & 0xFF) == 0 &&
              s_working_current_job_id != job_in_work)
          {
            result->nonce_count = n - job->nonce_start + 1;
            break;
          }
        }
      esp_sha_release_hardware();
      g_hwShaMutex.unlock();
#if defined(PIPELINED_S3_MINING) && defined(CONFIG_IDF_TARGET_ESP32S3)
      // Esta tarea tiene su núcleo para ella sola y volvería a coger el motor en
      // microsegundos. Se deja un hueco real una vez por trozo para los usuarios
      // del motor que no avisan ( las claves WiFi también pasan por mbedTLS ).
      if (s3_pl_ok)
        vTaskDelay(1);
#endif
    }
    else
      vTaskDelay(2 / portTICK_PERIOD_MS);

    wdt_counter++;
    if (wdt_counter >= 8)
    {
      wdt_counter = 0;
      esp_task_wdt_reset();
    }
  }
}

#endif // #if defined(CONFIG_IDF_TARGET_ESP32S2) || defined(CONFIG_IDF_TARGET_ESP32S3) || defined(CONFIG_IDF_TARGET_ESP32C3)

#if defined(CONFIG_IDF_TARGET_ESP32)

static inline bool nerd_sha_ll_read_digest_swap_if(void *ptr)
{
  DPORT_INTERRUPT_DISABLE();
  uint32_t fin = DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 7 * 4);
  if ((uint32_t)(fin & 0xFFFF) != 0)
  {
    DPORT_INTERRUPT_RESTORE();
    return false;
  }
  ((uint32_t *)ptr)[7] = __builtin_bswap32(fin);
  ((uint32_t *)ptr)[0] = __builtin_bswap32(DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 0 * 4));
  ((uint32_t *)ptr)[1] = __builtin_bswap32(DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 1 * 4));
  ((uint32_t *)ptr)[2] = __builtin_bswap32(DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 2 * 4));
  ((uint32_t *)ptr)[3] = __builtin_bswap32(DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 3 * 4));
  ((uint32_t *)ptr)[4] = __builtin_bswap32(DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 4 * 4));
  ((uint32_t *)ptr)[5] = __builtin_bswap32(DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 5 * 4));
  ((uint32_t *)ptr)[6] = __builtin_bswap32(DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 6 * 4));
  DPORT_INTERRUPT_RESTORE();
  return true;
}

static inline void nerd_sha_ll_read_digest(void *ptr)
{
  DPORT_INTERRUPT_DISABLE();
  ((uint32_t *)ptr)[0] = DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 0 * 4);
  ((uint32_t *)ptr)[1] = DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 1 * 4);
  ((uint32_t *)ptr)[2] = DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 2 * 4);
  ((uint32_t *)ptr)[3] = DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 3 * 4);
  ((uint32_t *)ptr)[4] = DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 4 * 4);
  ((uint32_t *)ptr)[5] = DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 5 * 4);
  ((uint32_t *)ptr)[6] = DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 6 * 4);
  ((uint32_t *)ptr)[7] = DPORT_SEQUENCE_REG_READ(SHA_TEXT_BASE + 7 * 4);
  DPORT_INTERRUPT_RESTORE();
}

static inline void nerd_sha_hal_wait_idle()
{
  while (DPORT_REG_READ(SHA_256_BUSY_REG))
  {
  }
}

static inline void nerd_sha_ll_fill_text_block_sha256(const void *input_text)
{
  uint32_t *data_words = (uint32_t *)input_text;
  uint32_t *reg_addr_buf = (uint32_t *)(SHA_TEXT_BASE);

  reg_addr_buf[0] = data_words[0];
  reg_addr_buf[1] = data_words[1];
  reg_addr_buf[2] = data_words[2];
  reg_addr_buf[3] = data_words[3];
  reg_addr_buf[4] = data_words[4];
  reg_addr_buf[5] = data_words[5];
  reg_addr_buf[6] = data_words[6];
  reg_addr_buf[7] = data_words[7];
  reg_addr_buf[8] = data_words[8];
  reg_addr_buf[9] = data_words[9];
  reg_addr_buf[10] = data_words[10];
  reg_addr_buf[11] = data_words[11];
  reg_addr_buf[12] = data_words[12];
  reg_addr_buf[13] = data_words[13];
  reg_addr_buf[14] = data_words[14];
  reg_addr_buf[15] = data_words[15];
}

static inline void nerd_sha_ll_fill_text_block_sha256_upper(const void *input_text, uint32_t nonce)
{
  uint32_t *data_words = (uint32_t *)input_text;
  uint32_t *reg_addr_buf = (uint32_t *)(SHA_TEXT_BASE);

  reg_addr_buf[0] = data_words[0];
  reg_addr_buf[1] = data_words[1];
  reg_addr_buf[2] = data_words[2];
  reg_addr_buf[3] = __builtin_bswap32(nonce);
#if 1
  reg_addr_buf[4] = 0x80000000;
  reg_addr_buf[5] = 0x00000000;
  reg_addr_buf[6] = 0x00000000;
  reg_addr_buf[7] = 0x00000000;
  reg_addr_buf[8] = 0x00000000;
  reg_addr_buf[9] = 0x00000000;
  reg_addr_buf[10] = 0x00000000;
  reg_addr_buf[11] = 0x00000000;
  reg_addr_buf[12] = 0x00000000;
  reg_addr_buf[13] = 0x00000000;
  reg_addr_buf[14] = 0x00000000;
  reg_addr_buf[15] = 0x00000280;
#else
  reg_addr_buf[4] = data_words[4];
  reg_addr_buf[5] = data_words[5];
  reg_addr_buf[6] = data_words[6];
  reg_addr_buf[7] = data_words[7];
  reg_addr_buf[8] = data_words[8];
  reg_addr_buf[9] = data_words[9];
  reg_addr_buf[10] = data_words[10];
  reg_addr_buf[11] = data_words[11];
  reg_addr_buf[12] = data_words[12];
  reg_addr_buf[13] = data_words[13];
  reg_addr_buf[14] = data_words[14];
  reg_addr_buf[15] = data_words[15];
#endif
}

static inline void nerd_sha_ll_fill_text_block_sha256_double()
{
  uint32_t *reg_addr_buf = (uint32_t *)(SHA_TEXT_BASE);

#if 0
    //No change
    reg_addr_buf[0]  = data_words[0];
    reg_addr_buf[1]  = data_words[1];
    reg_addr_buf[2]  = data_words[2];
    reg_addr_buf[3]  = data_words[3];
    reg_addr_buf[4]  = data_words[4];
    reg_addr_buf[5]  = data_words[5];
    reg_addr_buf[6]  = data_words[6];
    reg_addr_buf[7]  = data_words[7];
#endif
  reg_addr_buf[8] = 0x80000000;
  reg_addr_buf[9] = 0x00000000;
  reg_addr_buf[10] = 0x00000000;
  reg_addr_buf[11] = 0x00000000;
  reg_addr_buf[12] = 0x00000000;
  reg_addr_buf[13] = 0x00000000;
  reg_addr_buf[14] = 0x00000000;
  reg_addr_buf[15] = 0x00000100;
}

#ifdef PIPELINED_ASM_MINING
// Bucles HW segmentados: solapan el tráfico de registros de la CPU con el tiempo
// que el motor SHA está ocupado, en vez de esperar sin hacer nada. Todos comparten
// convención de llamada -- 1 = candidato en ctx->nonce - 1, 0 = presupuesto
// agotado o ctx->run a cero -- así el worker puede cambiar de uno a otro.
typedef uint32_t (*pl_mine_fn)(volatile uint32_t *sha_base, pl_ctx_t *ctx);

// src/pipelined_hw_sha_classic_v2.S: retardos contados, sin consultar el estado.
extern "C" uint32_t pipelined_hw_mine_classic_v2(volatile uint32_t *sha_base, pl_ctx_t *ctx);
extern "C" uint32_t pipelined_hw_mine_classic_v2_margin(volatile uint32_t *sha_base, pl_ctx_t *ctx);
extern "C" uint32_t pipelined_hw_mine_classic_v2_wide(volatile uint32_t *sha_base, pl_ctx_t *ctx);

// src/pipelined_hw_sha_classic.cpp: el bucle original consultando BUSY, ~27% más
// lento. Solo queda como último recurso.
extern "C" bool pipelined_hw_mine_classic(
    volatile uint32_t *sha_base,
    const uint32_t *header_swapped,
    uint32_t *nonce_swapped_inout,
    volatile uint32_t *hash_count_low,
    volatile bool *mining_flag,
    uint32_t iter_budget);
extern "C" void pipelined_hw_mine_classic_reinit(void);

static uint32_t pl_mine_legacy(volatile uint32_t *sha_base, pl_ctx_t *ctx)
{
  uint32_t done = 0;
  // Consulta un bool y lo pone a cero él mismo al agotar el presupuesto; el byte
  // bajo de ctx->run hace de ese bool.
  bool hit = pipelined_hw_mine_classic(sha_base, ctx->hdr, &ctx->nonce, &done,
                                       (volatile bool *)&ctx->run, ctx->budget);
  ctx->budget -= done;
  if (hit)
    pipelined_hw_mine_classic_reinit();
  else if (ctx->budget == 0)
    ctx->run = 1;
  return hit;
}

// El bucle sin segmentar ( la misma secuencia que el #else del worker ): menos de
// la mitad de velocidad, pero cada lectura de un registro SHA ( DPORT ) pasa por
// el apaño del SDK. Los bucles de arriba las leen en crudo, algo que solo
// toleran los chips de revisión 3 o posterior -- ver pl_select_loop.
static uint32_t pl_mine_plain(volatile uint32_t *sha_base, pl_ctx_t *ctx)
{
  uint8_t hash[32];
  while (ctx->run && ctx->budget > 0)
  {
    nerd_sha_ll_fill_text_block_sha256(ctx->hdr);
    sha_ll_start_block(SHA2_256);

    nerd_sha_hal_wait_idle();
    // ctx->nonce ya está en el orden de bytes del motor; el fill lo invierte.
    nerd_sha_ll_fill_text_block_sha256_upper(ctx->hdr + 16, __builtin_bswap32(ctx->nonce));
    sha_ll_continue_block(SHA2_256);

    nerd_sha_hal_wait_idle();
    sha_ll_load(SHA2_256);

    nerd_sha_hal_wait_idle();
    nerd_sha_ll_fill_text_block_sha256_double();
    sha_ll_start_block(SHA2_256);

    nerd_sha_hal_wait_idle();
    sha_ll_load(SHA2_256);

    ctx->nonce++;
    ctx->budget--;
    if (nerd_sha_ll_read_digest_swap_if(hash))
      return 1;
  }
  return 0;
}

static const struct
{
  pl_mine_fn fn;
  const char *name;
} s_pl_loops[] = {
    {pipelined_hw_mine_classic_v2, "Rápido"},
    {pipelined_hw_mine_classic_v2_margin, "Rápido, +2 Márgenes"},
    {pipelined_hw_mine_classic_v2_wide, "Rápido, Márgenes Amplios"},
    {pl_mine_legacy, "Consultando BUSY"},
    {pl_mine_plain, "Normal"},
};
#define PL_LOOP_COUNT (sizeof(s_pl_loops) / sizeof(s_pl_loops[0]))
#define PL_LOOP_PLAIN (PL_LOOP_COUNT - 1)
static unsigned s_pl_loop = 0;

// Prueba de respuesta conocida: para la cabecera hdr[i] = 0x9E3779B9 * (i + 1),
// estos son los únicos candidatos entre los 262144 nonces desde 0x1000. Un bucle
// la pasa si da exactamente estos, en orden -- un hash erróneo entre los 262144
// que resulte ser candidato, o que oculte uno, la suspende.
static bool pl_selftest(pl_mine_fn fn)
{
  static const uint32_t expected[] = {0xa94c, 0xe496, 0x1f476, 0x302f0, 0x35af9, 0x3cf5c};
  const uint32_t first = 0x1000;
  static pl_ctx_t c; // no s_pl_ctx: el stratum puede poner su run a cero en cualquier momento
  for (uint32_t i = 0; i < 19; ++i)
    c.hdr[i] = 0x9E3779B9u * (i + 1);
  c.nonce = first;
  c.budget = 262144;
  c.pad = 0x80000000u;
  c.run = 1;
  size_t found = 0;
  while (c.budget > 0 && fn((volatile uint32_t *)SHA_TEXT_BASE, &c))
  {
    if (found >= sizeof(expected) / sizeof(expected[0]) || c.nonce - 1 - first != expected[found])
      return false;
    found++;
  }
  return found == sizeof(expected) / sizeof(expected[0]) && c.budget == 0;
}

// Elige el bucle más rápido que este chip ejecuta bien. Los bucles rápidos se
// apoyan en los tiempos del motor medidos en un ESP32-D0WD-V3; cualquier chip que
// se comporte distinto suspende la prueba y baja al siguiente.
//
// A los chips anteriores a la revisión 3 no se les ofrecen los bucles segmentados:
// con ellos el bucle rápido pasa la prueba y hashea bien, pero a los pocos
// segundos el núcleo 0 se para ( el Monitor enmudece, el WiFi salta con un assert,
// sin reinicio ). Coincide con el fallo de silicio corregido en la revisión 3,
// donde una lectura DPORT en crudo en un núcleo corrompe las lecturas APB ( UART,
// MAC WiFi, temporizadores ) del otro, y la prueba no lo puede ver.
static void pl_select_loop()
{
  g_hwShaMutex.lock();
  esp_sha_lock_engine(SHA2_256);
  periph_module_reset(PERIPH_SHA_MODULE);
  unsigned n = 0;
  const unsigned chip_rev = efuse_hal_get_major_chip_version();
  if (chip_rev < 3)
  {
    Serial.printf("M8AX - [MINERO] Chip Revisión %u: Los Bucles HW Segmentados Necesitan Revisión 3\n", chip_rev);
    n = PL_LOOP_PLAIN;
  }
  // La mejor de tres: un candidato perdido ( una palabra del digest mal leída ) no
  // debe costar el bucle rápido durante todo el tiempo encendido.
  while (n + 1 < PL_LOOP_COUNT && !pl_selftest(s_pl_loops[n].fn) && !pl_selftest(s_pl_loops[n].fn) &&
         !pl_selftest(s_pl_loops[n].fn))
  {
    Serial.printf("M8AX - [MINERO] El Bucle HW SHA '%s' Ha Fallado Su Autotest\n", s_pl_loops[n].name);
    n++;
  }
#ifdef PL_FORCE_LOOP
  n = PL_FORCE_LOOP; // Pruebas A/B: 0 rápido, 1 +2 márgenes, 2 márgenes amplios, 3 BUSY, 4 normal
#endif
  s_pl_loop = n;
  esp_sha_unlock_engine(SHA2_256);
  g_hwShaMutex.unlock();
  Serial.printf("M8AX - [MINERO] Bucle HW SHA: %s\n", s_pl_loops[n].name);
}

// ---------------------------------------------------------------------------
// M8AX - OPCIONAL ( solo si se compila con -D TLS_SHA_CLAIM=1 ; sin el flag no cambia nada )
// Evita que mbedTLS ( HTTPS: Telegram, precio, noticias... ) use el hardware SHA mientras
// mina el ensamblador. El bucle ASM escribe directo en SHA_TEXT, que comparten TODOS los
// motores SHA, pero solo bloquea el de SHA-256. Aquí se reservan también SHA-1 y SHA-384/512
// de forma permanente: mbedTLS los pide con try-lock y, al encontrarlos ocupados, calcula
// esos hashes por software ( no espera, el minero no se para ).
// Si algún motor está ocupado ahora ( un TLS en curso ), se reintenta en el siguiente trabajo.
// ---------------------------------------------------------------------------
#ifdef TLS_SHA_CLAIM
static bool s_tlsClaim1 = false, s_tlsClaim384 = false, s_tlsClaim512 = false;
static bool s_tlsClaimLogged = false;
static inline void pl_claim_tls_sha_engines()
{
  if (s_tlsClaim1 && s_tlsClaim384 && s_tlsClaim512)
    return;
  if (!s_tlsClaim1)
    s_tlsClaim1 = esp_sha_try_lock_engine(SHA1);
  if (!s_tlsClaim384)
    s_tlsClaim384 = esp_sha_try_lock_engine(SHA2_384);
  if (!s_tlsClaim512)
    s_tlsClaim512 = esp_sha_try_lock_engine(SHA2_512); // puede compartir motor con SHA-384
  if (!s_tlsClaimLogged)
  {
    s_tlsClaimLogged = true;
    Serial.printf("M8AX - [MINERO] Motores SHA Reservados Para TLS Por Software ( SHA1 %s | SHA384 %s | SHA512 %s )\n",
                  s_tlsClaim1 ? "Sí" : "No", s_tlsClaim384 ? "Sí" : "No", s_tlsClaim512 ? "Sí" : "No ( O Comparte Motor )");
  }
}
#else
static inline void pl_claim_tls_sha_engines() {}
#endif

// Cada candidato se recalcula en software antes de usarlo, así que la proporción
// de candidatos que el software NO confirma estima cuántos hashes calcula mal el
// bucle. Es ~0 si todo va bien; si deja de serlo, se deja de confiar en el bucle y
// se pasa al siguiente, más conservador.
static void pl_health(bool confirmed)
{
  static uint32_t hits = 0, unconfirmed = 0;
  hits++;
  if (!confirmed)
    unconfirmed++;
  if (hits < 256)
    return;
  if (unconfirmed >= 8 && s_pl_loop + 1 < PL_LOOP_COUNT)
  {
    s_pl_loop++;
    Serial.printf("M8AX - [MINERO] %u De %u Candidatos HW Sin Confirmar; El Bucle HW SHA Pasa A: %s\n",
                  unconfirmed, hits, s_pl_loops[s_pl_loop].name);
  }
  hits = unconfirmed = 0;
}

// Trozo de nonces tras el cual el bucle segmentado entrega su progreso al stratum
// ( para que el hashrate mostrado no salte a golpes de 256K ).
#define PL_PROGRESS_SLICE 65536
#endif // PIPELINED_ASM_MINING

void minerWorkerHw(void *task_id)
{
  unsigned int miner_id = (uint32_t)task_id;
  Serial.printf("[MINERO-M8AX] - %d - ¡ Comenzando Tareas De Minado Por HardWare !\n", miner_id);

  std::shared_ptr<JobRequest> job;
  std::shared_ptr<JobResult> result;
  uint8_t hash[32];
  uint8_t sha_buffer[128];

#ifdef PIPELINED_ASM_MINING
  // El ensamblador busca incrementando como entero crudo el nonce con los bytes
  // invertidos ( eso es lo que hace rápido el truco ), pero los trozos de
  // job->nonce_start se reparten en el espacio de nonces NATIVO ( compartido con
  // la cola SW ). Invertir bytes no conserva la cercanía numérica, así que un
  // hueco limpio entre trozos nativos puede quedar casi a cero en el espacio
  // invertido: dos trozos escanearían casi lo mismo y se reenviaría el mismo nonce.
  // Solución: un cursor propio que incrementa solo en espacio invertido, y que
  // persiste entre trozos mientras sea el mismo trabajo stratum; solo se vuelve a
  // sembrar ( desde job->nonce_start ) cuando cambia el trabajo.
  uint32_t pipelined_swapped_cursor = 0;
  uint32_t pipelined_last_job_id = 0xFFFFFFFF;
  uint8_t pipelined_prev_header[76] = {0};
  // El midstate/bake SW ( y la cabecera nativa de la que salen ) solo dependen de
  // job->sha_buffer, que no cambia entre trozos del mismo trabajo: se guardan y se
  // rehacen solo al cambiar el trabajo.
  uint8_t pipelined_native_header_cache[80];
  uint32_t pipelined_midstate_cache[8];
  uint32_t pipelined_bake_cache[16];

  pl_select_loop();
  pl_claim_tls_sha_engines();
#endif

  while (1)
  {
    {
      std::lock_guard<std::mutex> lock(s_job_mutex);
      if (result)
      {
        pushJobResult(result, 16);
        result.reset();
      }
      if (!s_job_request_list_hw.empty())
      {
        job = s_job_request_list_hw.front();
        s_job_request_list_hw.pop_front();
      }
      else
        job.reset();
    }
    if (job)
    {
      if (!minerRamOk())
      {
        job.reset();
        vTaskDelay(100 / portTICK_PERIOD_MS);
        esp_task_wdt_reset();
        continue;
      }
      result = std::make_shared<JobResult>();
      // Identidad de su trabajo: sin ella el stratum descarta el share
      result->identity = job->identity;
      result->pool_difficulty = job->difficulty;
      result->id = job->id;
      result->nonce = 0xFFFFFFFF;
      result->nonce_count = job->nonce_count;
      result->difficulty = job->difficulty;
      uint8_t job_in_work = job->id & 0xFF;
      memcpy(sha_buffer, job->sha_buffer, 80);

#ifdef PIPELINED_ASM_MINING
      pl_claim_tls_sha_engines(); // no hace nada salvo con -D TLS_SHA_CLAIM=1
#endif
      g_hwShaMutex.lock();
      esp_sha_lock_engine(SHA2_256);
#ifdef PIPELINED_ASM_MINING
      {
        if (job->id != pipelined_last_job_id || memcmp(pipelined_prev_header, sha_buffer, 76) != 0)
        {
          // Trabajo stratum nuevo: se resiembra desde el nonce_start nativo de este
          // trabajo y se recalcula el midstate/bake SW con el que se recomprueban
          // los candidatos ( job->midstate es formato HW y no se calcula en el
          // ESP32 clásico ). Los trozos siguientes del mismo trabajo continúan
          // desde pipelined_swapped_cursor y reutilizan la caché, así que nunca
          // se solapan en el espacio realmente buscado.
          pipelined_last_job_id = job->id;
          memcpy(pipelined_prev_header, sha_buffer, 76);
          // Bit alto a 1: nonces nativos con byte bajo 0x80 o más, la mitad que el
          // minero SW nunca usa ( ver SW_NONCE_SPAN ). Dentro de un trabajo el
          // cursor no puede llegar a la otra mitad: haría falta 2^31 nonces ( ~36
          // min a 1 MH/s ) y un trabajo se sustituye, o la conexión se reinicia,
          // mucho antes ( 10 min sin trabajo ).
          pipelined_swapped_cursor = __builtin_bswap32(job->nonce_start) | 0x80000000u;
          for (int i = 0; i < 20; ++i)
            ((uint32_t *)pipelined_native_header_cache)[i] = __builtin_bswap32(((const uint32_t *)sha_buffer)[i]);
          nerd_mids(pipelined_midstate_cache, pipelined_native_header_cache);
          nerd_sha256_bake(pipelined_midstate_cache, pipelined_native_header_cache + 64, pipelined_bake_cache);
        }

        memcpy(s_pl_ctx.hdr, sha_buffer, sizeof(s_pl_ctx.hdr));
        s_pl_ctx.nonce = pipelined_swapped_cursor;
        s_pl_ctx.pad = 0x80000000u;
        // Se pone y luego se mira el id del trabajo: se intercale como se
        // intercale con el cambio de trabajo del stratum ( cambia el id primero y
        // pone run a cero después ), un trozo caducado acaba con run == 0.
        s_pl_ctx.run = 1;
        if (s_working_current_job_id != job_in_work)
          s_pl_ctx.run = 0;

        // Lo que usara el motor la última vez ( TLS, el bloque abandonado del
        // trozo anterior ) ya terminó; se parte de un periférico limpio.
        periph_module_reset(PERIPH_SHA_MODULE);

        uint32_t remaining = job->nonce_count; // nonces del trozo aún sin probar
        uint32_t reported = 0;                 // nonces ya entregados al stratum como progreso
        while (s_pl_ctx.run && remaining > 0)
        {
          const uint32_t slice = remaining > PL_PROGRESS_SLICE ? PL_PROGRESS_SLICE : remaining;
          s_pl_ctx.budget = slice;

          while (s_pl_ctx.run && s_pl_ctx.budget > 0)
          {
            if (!s_pl_loops[s_pl_loop].fn((volatile uint32_t *)SHA_TEXT_BASE, &s_pl_ctx))
              break;

            // El bucle solo mira 16 bits del digest y no lo guarda; se recalcula
            // el candidato ( el nonce anterior al que se paró ) en software.
            uint32_t cand_native_pl = __builtin_bswap32(s_pl_ctx.nonce - 1);
            ((uint32_t *)(pipelined_native_header_cache + 64 + 12))[0] = cand_native_pl;
            uint8_t sw_hash[32];
            bool confirmed = nerd_sha256d_baked(pipelined_midstate_cache, pipelined_native_header_cache + 64,
                                                pipelined_bake_cache, sw_hash);
            pl_health(confirmed);

            const double cand_diff = confirmed && isSha256Valid(sw_hash) ? diff_from_target(sw_hash) : 0.0;
            if (cand_diff > job->difficulty)
            {
              // Un share. Se entrega ya y no con el resultado del trozo: con
              // dificultad de pool baja un trozo de 256K tiene a menudo dos, y no
              // debe esperar ~0.3 s a que acabe ( un cambio de trabajo en ese
              // tiempo lo invalidaría ).
              std::shared_ptr<JobResult> share = std::make_shared<JobResult>();
              share->identity = job->identity;
              share->pool_difficulty = job->difficulty;
              share->id = job->id;
              share->nonce = cand_native_pl;
              share->nonce_count = 0;
              share->difficulty = cand_diff;
              memcpy(share->hash, sw_hash, sizeof(sw_hash));
              std::lock_guard<std::mutex> lock(s_job_mutex);
              pushJobResult(share, 64);
            }
          }

          const uint32_t sliceDone = slice - s_pl_ctx.budget;
          if (sliceDone == 0)
            break; // sin avance: no dar vueltas en vacío
          remaining -= sliceDone;

          if (remaining > 0 && s_pl_ctx.run)
          {
            // Progreso a trozos pequeños para un hashrate mostrado estable
            std::shared_ptr<JobResult> progress = std::make_shared<JobResult>();
            progress->id = job->id;
            progress->nonce = 0xFFFFFFFF;
            progress->nonce_count = sliceDone;
            progress->difficulty = job->difficulty;
            reported += sliceDone;
            std::lock_guard<std::mutex> lock(s_job_mutex);
            pushJobResult(progress, 64);
          }
        }
        // Se guarda dónde llegó la búsqueda para que el SIGUIENTE trozo de este
        // mismo trabajo continúe desde aquí y no desde un punto (posiblemente
        // solapado) derivado del nonce_start nativo de ese trozo.
        pipelined_swapped_cursor = s_pl_ctx.nonce;
        result->nonce_count = (job->nonce_count - remaining) - reported;
      }
#else
      for (uint32_t n = 0; n < job->nonce_count; ++n)
      {
        //((uint32_t*)(sha_buffer+64+12))[0] = __builtin_bswap32(job->nonce_start+n);

        // sha_hal_hash_block(SHA2_256, s_test_buffer, 64/4, true);
        // nerd_sha_hal_wait_idle();
        nerd_sha_ll_fill_text_block_sha256(sha_buffer);
        sha_ll_start_block(SHA2_256);

        // sha_hal_hash_block(SHA2_256, s_test_buffer+64, 64/4, false);
        nerd_sha_hal_wait_idle();
        nerd_sha_ll_fill_text_block_sha256_upper(sha_buffer + 64, job->nonce_start + n);
        sha_ll_continue_block(SHA2_256);

        nerd_sha_hal_wait_idle();
        sha_ll_load(SHA2_256);

        // sha_hal_hash_block(SHA2_256, interResult, 64/4, true);
        nerd_sha_hal_wait_idle();
        nerd_sha_ll_fill_text_block_sha256_double();
        sha_ll_start_block(SHA2_256);

        nerd_sha_hal_wait_idle();
        sha_ll_load(SHA2_256);
        if (nerd_sha_ll_read_digest_swap_if(hash))
        {
          //~5 per second
          double diff_hash = diff_from_target(hash);
          if (diff_hash > result->difficulty)
          {
            if (isSha256Valid(hash))
            {
              result->difficulty = diff_hash;
              result->nonce = job->nonce_start + n;
              memcpy(result->hash, hash, sizeof(hash));
            }
          }
        }
        if (
            (uint8_t)(n & 0xFF) == 0 &&
            s_working_current_job_id != job_in_work)
        {
          result->nonce_count = n + 1;
          break;
        }
      }
#endif // PIPELINED_ASM_MINING
      esp_sha_unlock_engine(SHA2_256);
      g_hwShaMutex.unlock();
    }
    else
      vTaskDelay(2 / portTICK_PERIOD_MS);

    esp_task_wdt_reset();
  }
}

#endif // CONFIG_IDF_TARGET_ESP32

#endif // HARDWARE_SHA265

#define DELAY 100
#define REDRAW_EVERY 10

void restoreStat()
{
  if (!Settings.saveStats)
    return;
  esp_err_t ret = nvs_flash_init();
  if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
  {
    Serial.printf("[MONITOR-MVIIIAX] La Partición NVS Está Llena O Tiene Una Versión Inválida, Borrando...\n");
    nvs_flash_erase();
    nvs_flash_init();
  }

  ret = nvs_open("state", NVS_READWRITE, &stat_handle);

  size_t required_size = sizeof(double);
  nvs_get_blob(stat_handle, "best_diff", &best_diff, &required_size);
  nvs_get_u32(stat_handle, "Mhashes", &Mhashes);
  uint32_t nv_shares = 0, nv_valids = 0;
  nvs_get_u32(stat_handle, "shares", &nv_shares);
  nvs_get_u32(stat_handle, "valids", &nv_valids);
  shares = nv_shares;
  valids = nv_valids;
  uint32_t nv_enviados = 0;
  esp_err_t ret_enviados = nvs_get_u32(stat_handle, "sharesTot", &nv_enviados);
  sharesEnviados = nv_enviados;
  nvs_get_u32(stat_handle, "templates", &templates);
  nvs_get_u64(stat_handle, "upTime", &upTime);

  uint32_t crc = crc32_reset();
  crc = crc32_add(crc, &best_diff, sizeof(best_diff));
  crc = crc32_add(crc, &Mhashes, sizeof(Mhashes));
  crc = crc32_add(crc, &nv_shares, sizeof(nv_shares));
  crc = crc32_add(crc, &nv_valids, sizeof(nv_valids));
  crc = crc32_add(crc, &templates, sizeof(templates));
  crc = crc32_add(crc, &upTime, sizeof(upTime));
  crc = crc32_finish(crc);

  uint32_t nv_crc = 0;
  nvs_get_u32(stat_handle, "crc32", &nv_crc);
  if (nv_crc != crc)
  {
    best_diff = 0.0;
    Mhashes = 0;
    shares = 0;
    valids = 0;
    templates = 0;
    upTime = 0;
    sharesEnviados = 0;
  }
  else if (ret_enviados != ESP_OK)
    sharesEnviados = shares; // Primera vez con mi contador nuevo: arranco desde los de 32 bits
}

void saveStat()
{
  if (!Settings.saveStats)
    return;
  Serial.printf("[MONITOR-M8AX] Grabando Estadísticas\n");
  // Copia unica de los valores: el minado sigue corriendo y si un valor
  // cambia entre escribirlo y calcular el CRC, al reiniciar el CRC no
  // coincide y se borran todas las estadisticas, incluido valids.
  double nv_best_diff = best_diff;
  uint32_t nv_Mhashes = Mhashes;
  uint32_t nv_shares = shares;
  uint32_t nv_sharesTot = sharesEnviados;
  uint32_t nv_valids = valids;
  uint32_t nv_templates = templates;
  uint64_t nv_upTime = upTime;
  nvs_set_blob(stat_handle, "best_diff", &nv_best_diff, sizeof(nv_best_diff));
  nvs_set_u32(stat_handle, "Mhashes", nv_Mhashes);
  nvs_set_u32(stat_handle, "shares", nv_shares);
  nvs_set_u32(stat_handle, "sharesTot", nv_sharesTot);
  nvs_set_u32(stat_handle, "valids", nv_valids);
  nvs_set_u32(stat_handle, "templates", nv_templates);
  nvs_set_u64(stat_handle, "upTime", nv_upTime);

  uint32_t crc = crc32_reset();
  crc = crc32_add(crc, &nv_best_diff, sizeof(nv_best_diff));
  crc = crc32_add(crc, &nv_Mhashes, sizeof(nv_Mhashes));
  crc = crc32_add(crc, &nv_shares, sizeof(nv_shares));
  crc = crc32_add(crc, &nv_valids, sizeof(nv_valids));
  crc = crc32_add(crc, &nv_templates, sizeof(nv_templates));
  crc = crc32_add(crc, &nv_upTime, sizeof(nv_upTime));
  crc = crc32_finish(crc);
  nvs_set_u32(stat_handle, "crc32", crc);
  nvs_commit(stat_handle);
}

void resetStat()
{
  Serial.printf("[MONITOR-M8AX] Reseteando Estadísticas De NVS\n");
  templates = hashes = Mhashes = totalKHashes = elapsedKHs = upTime = shares = valids = sharesEnviados = 0;
  best_diff = 0.0;
  saveStat();
}

void runMonitor(void *name)
{

  Serial.println("[MONITOR-M8AX] Comenzando...");
  restoreStat();

  unsigned long mLastCheck = 0;

  resetToFirstScreen();

  unsigned long frame = 0;

  uint32_t seconds_elapsed = 0;

  totalKHashes = (uint64_t)Mhashes * 1000 + hashes / 1000;
  uint32_t uptime_frac = 0;

  while (1)
  {
    uint32_t now_millis = millis();
    uint32_t mElapsed = now_millis - mLastCheck;
    if (mElapsed >= 1000)
    {
      mLastCheck = now_millis;
      uint64_t currentKHashes = (uint64_t)Mhashes * 1000 + hashes / 1000;
      elapsedKHs = currentKHashes - totalKHashes;
      totalKHashes = currentKHashes;

      uptime_frac += mElapsed;
      while (uptime_frac >= 1000)
      {
        uptime_frac -= 1000;
        upTime++;
      }

      drawCurrentScreen(mElapsed);

      // Monitor state when hashrate is 0.0
      if (elapsedKHs == 0 && (upTime % 5 == 0))
      {
        Serial.printf(">>> [i] Minero: Plantillas>%u - Cliente: Conectado>%s / Suscrito>%s / WiFiConectado>%s\n",
                      (unsigned)templates,
                      client.connected() ? "true" : "false",
                      isMinerSuscribed ? "true" : "false",
                      WiFi.status() == WL_CONNECTED ? "true" : "false");
      }

#ifdef DEBUG_MEMORY
      Serial.printf("### [Memoria Total / Memoria Libre / Memoria Libre Mínima]: %d / %d / %d \n", ESP.getHeapSize(), ESP.getFreeHeap(), ESP.getMinFreeHeap());
      Serial.printf("### Uso Máximo De Pila: %d\n", uxTaskGetStackHighWaterMark(NULL));
#endif

      seconds_elapsed++;

      if (seconds_elapsed % (saveIntervals[currentIntervalIndex]) == 0)
      {
        saveStat();
        seconds_elapsed = 0;
        if (currentIntervalIndex < saveIntervalsSize - 1)
          currentIntervalIndex++;
      }
    }
    animateCurrentScreen(frame);
    doLedStuff(frame);
    vTaskDelay(DELAY / portTICK_PERIOD_MS);
    frame++;
  }
}