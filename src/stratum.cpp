#include <Arduino.h>
#include <ArduinoJson.h>
#include <WiFi.h>
#include "stratum.h"
#include "cJSON.h"
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "esp_log.h"
#include "lwip/sockets.h"
#include "utils.h"
#include "version.h"
#include "drivers/storage/nvMemory.h"
#include "consola.h"

extern TSettings Settings;

StaticJsonDocument<BUFFER_JSON_DOC> doc;
unsigned long id = 1;

// Get next JSON RPC Id
unsigned long getNextId(unsigned long id)
{
    if (id == ULONG_MAX)
    {
        id = 1;
        return id;
    }
    return ++id;
}

// Verify Payload doesn't has zero lenght
bool verifyPayload(String *line)
{
    if (line->length() == 0 || line->length() > 8192)
        return false;
    line->trim();
    if (line->isEmpty())
        return false;
    return true;
}

// Lee una linea de la pool con limite de 8192 bytes, el mismo que acepta
// verifyPayload. readStringUntil acumulaba sin limite: una pool rota u
// hostil mandando datos sin salto de linea agotaba el heap. Si la linea
// es mas larga se descarta entera y devuelve false.
bool readPoolLine(WiFiClient &client, String &linea)
{
    linea = "";
    linea.reserve(1024);
    bool larga = false;
    uint32_t ultimo = millis();
    uint32_t inicio = ultimo;
    while (true)
    {
        // Limite de tiempo total: una pool que gotee bytes sin salto de
        // linea no puede bloquear el stratum para siempre.
        if ((uint32_t)(millis() - inicio) >= 5000)
        {
            linea = "";
            return false;
        }
        int c = client.read();
        if (c < 0)
        {
            if ((uint32_t)(millis() - ultimo) >= 1000)
                break; // Como el timeout de readStringUntil: linea parcial
            vTaskDelay(1 / portTICK_PERIOD_MS);
            continue;
        }
        ultimo = millis();
        if (c == '\n')
            break;
        if (linea.length() < 8192)
            linea += (char)c;
        else
            larga = true;
    }
    if (larga)
    {
        linea = "";
        return false;
    }
    return true;
}

// La pool va por TCP sin cifrar: si manda un dato raro lo rechazo aqui,
// antes de que llegue a los buffers de utils, y reconecto como siempre.
static const char *poolTexto(JsonVariant valor)
{
    return valor.is<const char *>() ? valor.as<const char *>() : nullptr;
}

static bool poolHexOk(const char *texto, size_t minimo, size_t maximo)
{
    if (!texto)
        return false;
    size_t largo = strlen(texto);
    if (largo < minimo || largo > maximo || (largo % 2) != 0)
        return false;
    for (size_t i = 0; i < largo; i++)
    {
        char c = texto[i];
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')))
            return false;
    }
    return true;
}

static bool poolNumeroOk(JsonVariant valor, double &numero)
{
    if (valor.isNull() || valor.is<bool>() || valor.is<const char *>() ||
        valor.is<JsonArray>() || valor.is<JsonObject>())
        return false;
    numero = valor.as<double>();
    return isfinite(numero);
}

bool checkError(const StaticJsonDocument<BUFFER_JSON_DOC> &doc)
{
    if (!doc.containsKey("error") || doc["error"].isNull())
        return false;

    if (doc["error"].is<const char *>())
    {
        Serial.printf("ERROR: 0 | Motivo: %s \n", doc["error"].as<const char *>());
        return true;
    }
    if (doc["error"].is<JsonObject>())
    {
        Serial.println("ERROR De La Pool");
        return true;
    }
    if (!doc["error"].is<JsonArray>() || doc["error"].size() == 0)
        return false;

    int codigo = doc["error"][0].is<const char *>() ? 0 : (const int)doc["error"][0];
    const char *texto = doc["error"][1].is<const char *>() ? doc["error"][1].as<const char *>() : "";
    Serial.printf("ERROR: %d | Motivo: %s \n", codigo, texto);
    return true;
}

// Una linea es la respuesta a mining.subscribe si no trae method y su id
// es el de la suscripcion ( 1 ). Las notificaciones que algunas pools
// mandan antes ( set_difficulty, notify... ) no lo son: se descartan y se
// sigue esperando. Si la linea ni siquiera es JSON, la doy por respuesta
// fallida para no esperar en vano. Reutiliza el doc global: sin RAM nueva.
static bool esRespuestaSuscripcion(const String &line)
{
    // Basura, espacios o respuesta partida no son un rechazo: solo
    // marco sin BARRA ante JSON valido con id 1 y error de verdad.
    if (deserializeJson(doc, line) != DeserializationError::Ok)
        return false;
    if (doc.containsKey("method"))
        return false;
    double numero = 0;
    return poolNumeroOk(doc["id"], numero) && numero == 1;
}

// STEP 1: Pool server connection (SUBSCRIBE)
// Docs:
// - https://cs.braiins.com/stratum-v1/docs
// - https://github.com/aeternity/protocol/blob/master/STRATUM.md#mining-subscribe
bool tx_mining_subscribe(WiFiClient &client, mining_subscribe &mSubscribe)
{
    // Pruebo primero mi nombre con BARRA en cualquier pool. Si esa pool
    // no lo coge, reconecto como NerdMinerV2 y lo recuerdo esta sesion.
    static String poolSinBarra;
    String pool = Settings.PoolAddress + ":" + String(Settings.PoolPort);
    bool conBarra = poolSinBarra != pool;

    for (int intento = 0; intento < 2; intento++)
    {
        char payload[BUFFER] = {0};
        id = 1; // Initialize id messages
        const char *nombre = conBarra ? "NerdMinerV2-MvIiIaX.M8AX-----YouTube.Com-BARRA-M8AX" : "NerdMinerV2";
        sprintf(payload, "{\"id\": %u, \"method\": \"mining.subscribe\", \"params\": [\"%s/%s\"]}\n", id, nombre, CURRENT_VERSION);
        Serial.println("------------------------------------------------------------------------------------------------------------------------------------");
        Serial.println("M8AX - Minando En La Pool - " + Settings.PoolAddress + ", Nombre Del Minero - " + nombre + ", Puerto - " + Settings.PoolPort);
        Serial.println("------------------------------------------------------------------------------------------------------------------------------------");
        Serial.printf("[TRABAJADOR] ==> Suscripción A La Minería\n");
        Serial.print("  Enviando  : ");
        Serial.println(payload);
        client.print(payload);
        vTaskDelay(200 / portTICK_PERIOD_MS); // Small delay

        // No leo solo la primera linea: algunas pools mandan antes una
        // notificacion ( set_difficulty, notify... ) y la respuesta a la
        // suscripcion viene despues. Descarto lo que no sea la respuesta
        // y sigo esperando, con limite de lineas y de tiempo.
        uint32_t desde = millis();
        bool respuestaRechazada = false;
        for (int linea = 0; linea < 8 && (uint32_t)(millis() - desde) < 5000; linea++)
        {
            String line;
            if (!readPoolLine(client, line))
                continue; // Linea demasiado larga: descartada entera
            if (line.length() == 0 || line == "\r")
                continue; // Sin respuesta todavia: sigo esperando
            if (parse_mining_subscribe(line, mSubscribe) && mSubscribe.extranonce1.length() != 0)
            {
                Serial.print("    Detalles De Suscripción: ");
                Serial.println(mSubscribe.sub_details);
                Serial.print("    ExtraNonce1: ");
                Serial.println(mSubscribe.extranonce1);
                Serial.print("    Tamaño De ExtraNonce2: ");
                Serial.println(mSubscribe.extranonce2_size);
                return true;
            }
            if ((line.length() == 0 || (line.length() == 1 && line[0] == '\r')) && client.available() > 0)
                continue; // Linea en blanco y ya viene algo detras
            if (esRespuestaSuscripcion(line))
            {
                respuestaRechazada = true;
                break; // Era la respuesta y ha fallado: a lo de siempre
            }
            Serial.println("  M8AX - La Pool Ha Mandado Un Mensaje Antes De La Suscripción, Sigo Esperando La Respuesta...");
        }
        if (!conBarra)
            return false;
        if (!respuestaRechazada)
            return false; // Solo lentitud o timeout: no marco sin BARRA, se reintenta con BARRA
        poolSinBarra = pool;
        conBarra = false;
        mSubscribe = init_mining_subscribe();
        client.stop();
        if (!client.connect(Settings.PoolAddress.c_str(), Settings.PoolPort))
            return false;
    }
    return false;
}

bool parse_mining_subscribe(String line, mining_subscribe &mSubscribe)
{
    if (!verifyPayload(&line))
        return false;
    Serial.printf("  Recibiendo: %s\n", line.c_str());

    DeserializationError error = deserializeJson(doc, line);

    if (error || checkError(doc))
        return false;
    if (!doc.containsKey("result") || !doc["result"].is<JsonArray>() || doc["result"].size() < 3)
        return false;

    const char *extranonce1 = poolTexto(doc["result"][1]);
    double tamano = 0;
    if (!poolHexOk(extranonce1, 2, 64) || !poolNumeroOk(doc["result"][2], tamano) ||
        tamano < 1 || tamano > 32 || tamano != floor(tamano))
        return false;

    const char *detalles = nullptr;
    if (doc["result"][0].is<JsonArray>() && doc["result"][0].size() > 0 &&
        doc["result"][0][0].is<JsonArray>() && doc["result"][0][0].size() > 1)
        detalles = poolTexto(doc["result"][0][0][1]);
    mSubscribe.sub_details = detalles ? String(detalles).substring(0, 256) : "";
    mSubscribe.extranonce1 = String(extranonce1);
    mSubscribe.extranonce2_size = (int)tamano;

    return true;
}

mining_subscribe init_mining_subscribe(void)
{
    mining_subscribe new_mSub;

    new_mSub.extranonce1 = "";
    new_mSub.extranonce2 = "";
    new_mSub.extranonce2_size = 0;
    new_mSub.sub_details = "";

    return new_mSub;
}

// Escribe un texto escapado para JSON ( comillas, barras y caracteres de
// control ) en destino, sin salirse de espacio y dejando sitio al cero
// final. Devuelve los caracteres escritos o -1 si no cabe. Con una wallet
// y una clave normales escribe exactamente lo mismo que antes: no hay
// nada que escapar. Sin buffers nuevos: escribe sobre el payload de
// siempre.
static int escribeJsonEscapado(char *destino, size_t espacio, const char *texto)
{
    if (espacio == 0)
        return -1;
    if (!texto)
        texto = "";
    size_t usado = 0;
    for (size_t i = 0; texto[i]; i++)
    {
        unsigned char c = (unsigned char)texto[i];
        char escape[7];
        size_t largo;
        if (c == '"' || c == '\\')
        {
            escape[0] = '\\';
            escape[1] = (char)c;
            largo = 2;
        }
        else if (c == '\b' || c == '\f' || c == '\n' || c == '\r' || c == '\t')
        {
            escape[0] = '\\';
            escape[1] = c == '\b' ? 'b' : c == '\f' ? 'f'
                                      : c == '\n'   ? 'n'
                                      : c == '\r'   ? 'r'
                                                    : 't';
            largo = 2;
        }
        else if (c < 0x20)
        {
            snprintf(escape, sizeof(escape), "\\u%04x", c);
            largo = 6;
        }
        else
        {
            escape[0] = (char)c;
            largo = 1;
        }
        if (usado + largo >= espacio)
            return -1;
        memcpy(destino + usado, escape, largo);
        usado += largo;
    }
    destino[usado] = 0;
    return (int)usado;
}

static bool anadeTexto(char *payload, size_t &usado, const char *texto)
{
    int n = snprintf(payload + usado, BUFFER - usado, "%s", texto);
    if (n < 0 || (size_t)n >= BUFFER - usado)
        return false;
    usado += (size_t)n;
    return true;
}

static bool anadeJsonEscapado(char *payload, size_t &usado, const char *texto)
{
    int n = escribeJsonEscapado(payload + usado, BUFFER - usado, texto);
    if (n < 0)
        return false;
    usado += (size_t)n;
    return true;
}

// STEP 2: Pool server auth (authorize)
// Solo envio la peticion y devuelvo su id en auth_id. La respuesta la
// comprueba mining.cpp en su bucle principal, porque la pool puede mandar
// un mining.notify o un mining.set_difficulty antes que la respuesta y
// aqui se perderian si me pusiera a leer lineas esperando solo esta.
bool tx_mining_auth(WiFiClient &client, const char *user, const char *pass, unsigned long &auth_id)
{
    char payload[BUFFER] = {0};

    // Authorize
    id = getNextId(id);
    auth_id = id;

    // Wallet y clave escapadas: una comilla o una barra en la clave ya no
    // rompen el JSON, la pool recupera el texto original al leerlo.
    char cola[64];
    snprintf(cola, sizeof(cola), "\"], \"id\": %u, \"method\": \"mining.authorize\"}\n", id);
    size_t usado = 0;
    bool cabe = anadeTexto(payload, usado, "{\"params\": [\"") &&
                anadeJsonEscapado(payload, usado, user) &&
                anadeTexto(payload, usado, "\", \"") &&
                anadeJsonEscapado(payload, usado, pass) &&
                anadeTexto(payload, usado, cola);
    if (!cabe)
    {
        Serial.println("  M8AX - La Wallet O La Clave No Caben En El Mensaje De Autorización...");
        return false;
    }

    Serial.printf("[TRABAJADOR] ==> Autorización De Wallet Y Clave\n");
    Serial.print("  Enviando  : ");
    Serial.println(payload);
    bool enviado = client.print(payload) != 0;

    vTaskDelay(200 / portTICK_PERIOD_MS); // Small delay

    return enviado;
}

// Comprueba si una linea es la respuesta a mining.authorize y que dice.
// Reutiliza el doc JSON global que ya existe: no reserva RAM nueva.
// 1 = aceptada ( result:true ), -1 = rechazada ( result:false o error ),
// 0 = es la respuesta pero con un formato no estandar,
// 2 = no es la respuesta de autorizacion ( notify, share, etc. )
int8_t parse_mining_auth_result(const String &line, unsigned long auth_id)
{
    if (deserializeJson(doc, line) != DeserializationError::Ok)
        return 2;
    if (doc.containsKey("method"))
        return 2;

    double numero = 0;
    if (!poolNumeroOk(doc["id"], numero) || numero != (double)auth_id)
        return 2;

    if (doc.containsKey("error") && !doc["error"].isNull())
        return -1;
    if (doc["result"].is<bool>())
        return doc["result"].as<bool>() ? 1 : -1;
    return 0;
}

stratum_method parse_mining_method(String line)
{
    if (!verifyPayload(&line))
        return STRATUM_PARSE_ERROR;
    Serial.printf("  Recibiendo: %s\n", line.c_str());

    DeserializationError error = deserializeJson(doc, line);

    if (error || checkError(doc))
        return STRATUM_PARSE_ERROR;

    if (!doc.containsKey("method"))
    {
        // "error":null means success
        if (doc["error"].isNull())
            return STRATUM_SUCCESS;
        else
            return STRATUM_UNKNOWN;
    }
    stratum_method result = STRATUM_UNKNOWN;
    const char *metodo = poolTexto(doc["method"]);
    if (!metodo)
        return STRATUM_PARSE_ERROR;

    if (strcmp("mining.notify", metodo) == 0)
    {
        result = MINING_NOTIFY;
    }
    else if (strcmp("mining.set_difficulty", metodo) == 0)
    {
        result = MINING_SET_DIFFICULTY;
    }

    return result;
}

bool parse_mining_notify(String line, mining_job &mJob)
{
    Serial.println("    Analizando Método [NOTIFICACIÓN DE MINERÍA]");
    if (!verifyPayload(&line))
        return false;

    DeserializationError error = deserializeJson(doc, line);

    if (error || checkError(doc))
        return false;
    if (!doc.containsKey("params") || !doc["params"].is<JsonArray>() || doc["params"].size() < 9)
        return false;

    JsonArray params = doc["params"].as<JsonArray>();
    const char *job_id = poolTexto(params[0]);
    const char *prev_block_hash = poolTexto(params[1]);
    const char *coinb1 = poolTexto(params[2]);
    const char *coinb2 = poolTexto(params[3]);
    const char *version = poolTexto(params[5]);
    const char *nbits = poolTexto(params[6]);
    const char *ntime = poolTexto(params[7]);

    bool trabajoOk = job_id && strlen(job_id) >= 1 && strlen(job_id) <= 128 &&
                     poolHexOk(prev_block_hash, 64, 64) &&
                     poolHexOk(coinb1, 2, 2048) && poolHexOk(coinb2, 2, 2048) &&
                     strlen(coinb1) + strlen(coinb2) <= 3072 &&
                     params[4].is<JsonArray>() && params[4].size() <= MAX_MERKLE_BRANCHES &&
                     poolHexOk(version, 8, 8) && poolHexOk(nbits, 8, 8) && poolHexOk(ntime, 8, 8);
    if (trabajoOk)
    {
        for (size_t i = 0; job_id[i]; i++)
        {
            unsigned char c = (unsigned char)job_id[i];
            if (c <= ' ' || c >= 127 || c == '"' || c == '\\')
                trabajoOk = false;
        }
        for (size_t i = 0; i < params[4].size(); i++)
        {
            if (!poolHexOk(poolTexto(params[4][i]), 64, 64))
                trabajoOk = false;
        }
        // nbits: exponente 3..32, mantisa sin signo y distinta de cero
        int exponente = (nbits[0] <= '9' ? nbits[0] - '0' : (nbits[0] & ~32) - 'A' + 10) * 16 +
                        (nbits[1] <= '9' ? nbits[1] - '0' : (nbits[1] & ~32) - 'A' + 10);
        bool mantisaCero = true;
        for (size_t i = 2; i < 8; i++)
            mantisaCero = mantisaCero && nbits[i] == '0';
        trabajoOk = trabajoOk && exponente >= 3 && exponente <= 32 && nbits[2] <= '7' && !mantisaCero;
    }

    bool clean_jobs = false;
    double cleanNumero = 0;
    if (params[8].is<bool>())
        clean_jobs = params[8].as<bool>();
    else if (poolNumeroOk(params[8], cleanNumero) && (cleanNumero == 0 || cleanNumero == 1))
        clean_jobs = cleanNumero == 1;
    else
        trabajoOk = false;

    if (!trabajoOk)
    {
        Serial.println("    Trabajo De La Pool No Valido");
        return false;
    }

    mJob.job_id = String(job_id);
    mJob.prev_block_hash = String(prev_block_hash);
    mJob.coinb1 = String(coinb1);
    mJob.coinb2 = String(coinb2);
    mJob.merkle_branch = params[4];
    mJob.version = String(version);
    mJob.nbits = String(nbits);
    mJob.ntime = String(ntime);
    mJob.clean_jobs = clean_jobs;

#ifdef DEBUG_MINING
    Serial.print("    job_id: ");
    Serial.println(mJob.job_id);
    Serial.print("    prevhash: ");
    Serial.println(mJob.prev_block_hash);
    Serial.print("    coinb1: ");
    Serial.println(mJob.coinb1);
    Serial.print("    coinb2: ");
    Serial.println(mJob.coinb2);
    Serial.print("    merkle_branch size: ");
    Serial.println(mJob.merkle_branch.size());
    Serial.print("    version: ");
    Serial.println(mJob.version);
    Serial.print("    nbits: ");
    Serial.println(mJob.nbits);
    Serial.print("    ntime: ");
    Serial.println(mJob.ntime);
    Serial.print("    clean_jobs: ");
    Serial.println(mJob.clean_jobs);
#endif
    return true;
}

bool tx_mining_submit(WiFiClient &client, mining_subscribe mWorker, mining_job mJob, unsigned long nonce, unsigned long &submit_id)
{
    char payload[BUFFER] = {0};

    // Submit
    id = getNextId(id);
    submit_id = id;

    char nonceHex[9];
    snprintf(nonceHex, sizeof(nonceHex), "%08lx", nonce);

    // Wallet y job escapados igual que en la autorización. El resto son
    // hexadecimales ya validados: extranonce2, ntime y nonce.
    char cabecera[64];
    snprintf(cabecera, sizeof(cabecera), "{\"id\":%u,\"method\":\"mining.submit\",\"params\":[\"", id);
    char cola[128];
    snprintf(cola, sizeof(cola), "\",\"%s\",\"%s\",\"%s\"]}\n",
             mWorker.extranonce2.c_str(), mJob.ntime.c_str(), nonceHex);
    size_t usado = 0;
    bool cabe = anadeTexto(payload, usado, cabecera) &&
                anadeJsonEscapado(payload, usado, mWorker.wName) &&
                anadeTexto(payload, usado, "\",\"") &&
                anadeJsonEscapado(payload, usado, mJob.job_id.c_str()) &&
                anadeTexto(payload, usado, cola);
    if (!cabe)
    {
        Serial.println("  M8AX - El Share No Cabe En El Mensaje De Envío...");
        return false;
    }
    Serial.print("  Enviando  : ");
    Serial.print(payload);
    client.print(payload);

    return true;
}

bool parse_mining_set_difficulty(String line, double &difficulty)
{
    Serial.println("    Analizando Método [ESTABLECER DIFICULTAD]");
    if (!verifyPayload(&line))
        return false;

    DeserializationError error = deserializeJson(doc, line);

    if (error || checkError(doc))
        return false;
    if (!doc.containsKey("params") || !doc["params"].is<JsonArray>() || doc["params"].size() < 1)
        return false;

    double nueva = 0;
    if (!poolNumeroOk(doc["params"][0], nueva) || nueva < 0.000001 || nueva > 1e18)
        return false;

    Serial.print("    Dificultad: ");
    Serial.println(nueva, 12);
    difficulty = nueva;

    return true;
}

bool tx_suggest_difficulty(WiFiClient &client, double difficulty)
{
    char payload[BUFFER] = {0};

    id = getNextId(id);
    sprintf(payload, "{\"id\":%d,\"method\":\"mining.suggest_difficulty\",\"params\":[%.10g]}\n", id, difficulty);

    Serial.print("  Enviando  : ");
    Serial.print(payload);
    return client.print(payload);
}

unsigned long parse_extract_id(const String &line)
{
    DeserializationError error = deserializeJson(doc, line);
    if (error)
        return 0;

    if (!doc.containsKey("id"))
        return 0;

    double numero = 0;
    if (!poolNumeroOk(doc["id"], numero) || numero < 0 || numero > 4294967295.0 || numero != floor(numero))
        return 0;

    return (unsigned long)numero;
}