#ifndef MINING_API_H
#define MINING_API_H

#include <Arduino.h>
#include <mutex>

// ---------------------------------------------------------------------------
// M8AX - Núcleo de minado rápido ( portado del NerdMiner de ~1 MH/s )
//
// Flags de compilación ( platformio.ini ):
//   -D PIPELINED_ASM_MINING=1   ESP32 clásico: bucles HW SHA256 en ensamblador
//   -D PIPELINED_S3_MINING=1    ESP32-S3: bucle HW SHA256 solapado
//   -D NERD_NO_SW_ASM=1         Desactiva el prefiltro SW en ensamblador
//                               ( por si la IRAM se queda corta al enlazar )
// Sin ningún flag el firmware minará exactamente igual que antes.
// ---------------------------------------------------------------------------

// Serializa el acceso a los registros SHA ( ESP32 clásico ) frente al hash por
// hardware que usa mbedTLS en los handshakes TLS ( HTTPS ). En el ESP32
// clásico el bloqueo de esp_sha_lock_engine() es POR TIPO de algoritmo, así
// que bloquear SHA2_256 NO bloquea SHA2_384/512 aunque compartan registros.
// Cualquier código que haga HTTPS debe llamar a shaGuardedGET() /
// shaGuardedConnect() ( más abajo ) en lugar de http.GET() / client.connect().
extern std::mutex g_hwShaMutex;

// ESP32-S3 ( PIPELINED_S3_MINING ): el bucle HW tiene el motor SHA casi todo el
// tiempo. Quien vaya a usarlo ( hashes de un trabajo nuevo, TLS ) pone
// HW_SHA_REQUEST() en su ámbito y el minero se aparta hasta que termine.
#if defined(PIPELINED_S3_MINING)
#include <atomic>
extern std::atomic<int> g_hwShaWanted;

struct HwShaRequest
{
  HwShaRequest() { g_hwShaWanted++; }
  ~HwShaRequest() { g_hwShaWanted--; }
};
#define HW_SHA_REQUEST() HwShaRequest hwShaRequest_
#else
#define HW_SHA_REQUEST()
#endif

// GET / connect HTTPS protegidos frente al minero ( ver g_hwShaMutex ).
template <class H>
static inline int shaGuardedGET(H &h)
{
  HW_SHA_REQUEST();
  std::lock_guard<std::mutex> shaLock(g_hwShaMutex);
  return h.GET();
}

template <class C, class... A>
static inline auto shaGuardedConnect(C &c, A... a) -> decltype(c.connect(a...))
{
  HW_SHA_REQUEST();
  std::lock_guard<std::mutex> shaLock(g_hwShaMutex);
  return c.connect(a...);
}

// Mining

#define MAX_NONCE_STEP 5000000U
#define MAX_NONCE 25000000U
#define TARGET_NONCE 471136297U
#define DEFAULT_DIFFICULTY 0.00015
#define KEEPALIVE_TIME_ms 30000
#define POOLINACTIVITY_TIME_ms 60000

// #if defined(CONFIG_IDF_TARGET_ESP32S2) || defined(CONFIG_IDF_TARGET_ESP32S3) || defined(CONFIG_IDF_TARGET_ESP32C3)

#define HARDWARE_SHA265

// #endif

#define TARGET_BUFFER_SIZE 64

void runMonitor(void *name);
void runStratumWorker(void *name);
void runMiner(void *name);
void minerWorkerSw(void *task_id);
void minerWorkerHw(void *task_id);
String printLocalTime(void);
void resetStat();
extern volatile uint32_t sharesRejected; // M8AX - shares rechazados por el pool desde el arranque
extern volatile uint32_t sharesEnviados; // Cuento todos los shares que envio a la pool

typedef struct
{
  uint8_t bytearray_target[32];
  uint8_t bytearray_pooltarget[32];
  uint8_t merkle_result[32];
  uint8_t bytearray_blockheader[128];
} miner_data;

#endif // UTILS_API_H