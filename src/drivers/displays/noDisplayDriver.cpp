/***********************************************************************************************************************************
 *
 *   Escrito Por: M8AX
 *
 *   Descripción:
 *   ------------
 *
 *   Versión Para Placas WROOM ESP32D, Optimizada Para Minar A ~1000 KH/s Sin Pantalla.
 *   Utilizaremos El LED Para Indicar Estados Importantes.
 *
 *   Es **Necesario** Que Durante La **Primera Configuración Del Minero** Se Introduzca Correctamente
 *   La Zona Horaria ( Timezone ). Este Valor Es Esencial Para Inicializar Correctamente La Lógica De
 *   Sincronización Y Control Horario Del Sistema.
 *
 *   Esto Asegura Que, Tras La Configuración Inicial Correcta, El Sistema Mantenga Siempre La Hora Local
 *   Precisa Sin Necesidad De Intervención Manual.
 *
 *   Posteriormente, La Zona Horaria Se Actualizará Automáticamente Mediante La IP Pública Del Dispositivo,
 *   Ajustándose De Forma Dinámica A La Ubicación Real Del Usuario, Incluyendo También El Cambio Automático
 *   Por Horario De Verano ( Si Aplica ).
 *
 *   Cuando Se Ajusta La Hora Por Horario De Verano O Invierno, El Sistema Puede Tardar En Actualizar La Hora
 *   Del Sistema Un Máximo De 5 Horas, El Tiempo Establecido Entre Sincronizaciones. Esto Se Debe A Que El
 *   Sistema No Puede Sincronizar La Hora De Forma Continua, Ya Que Esto Podría Causar Problemas De Rendimiento.
 *   Así Que Si Llega El Día De Cambio De Hora Que Es De Madrugada Y No Cambia Al Instante No Te Preocupes
 *   Que El Sistema Lo Hará Automáticamente En La Siguiente Sincronización.
 *
 *   Comportamiento Del LED:
 *   -----------------------
 *
 *   I                     - **Al Arrancar** → "Hola M8AX" En Código Morse Con El LED.
 *   II                    - **LED Encendido Constante Tras Ligeros Parpadeos Rápidos** → Modo Configuración.
 *   III                   - **Sincronización De Hora Exitosa Al Arrancar** → Parpadeo Súper Rápido Del LED.
 *   IV                    - **Parpadeo Fuerte 2 Ticks + 2 Ticks** → Minando A Más De 900 KH/s - ( De 8h A 19h ).
 *   V                     - **Parpadeo Tenue 2 Ticks + 2 Ticks** → Minando A Más De 900 KH/s - ( De 20h A 7h ).
 *   NOTA SOBRE ( IV Y V ) - **Fin De Semana ( Vie / Sáb / Dom ) - Parpadeo 3 Ticks + 3 Ticks** → Misma Condición Horaria Y De Minado ( > 900 KH/s ).
 *   VI                    - **Parpadeo Fuerte Tick Medio Largo Y Uno Más Corto** → Minando A Menos De 900 KH/s.
 *   VII                   - **Sin LED Azul** → No Está Minando.
 *   VIII                  - **LED Encendiéndose Y Apagándose A Lo Loco No Simétricos** → ¡Has Minado Un Bloque! ¡Eres Rico!
 *   IX                    - **Parpadeo Estilo "Pi Pi" De Reloj Casio** → Es Una Hora En Punto.
 *   X                     - **Encendido Corto "Pi"** → Son Y Media.
 *   XI                    - **Encendido Largo (~2s)** → Enviando Mensaje A Telegram Con Estadísticas Y Datos Nerd ( Si Está Configurado ).
 *   XII                   - **Parpadeo Rápido Corto Después De Enviar Mensaje A Telegram** → Mensaje Enviado Correctamente.
 *   XIII                  - **Parpadeo Rápido Corto + Pausa 2s + Parpadeo Rápido Corto Después De Enviar Mensaje A Telegram** → Error En Envío :(
 *   XIV                   - **Parpadeos Largos** → Temperatura Entre 75°C Y 80°C.
 *   XV                    - **Share Enviado A La Pool** → 5 Ticks Rápidos Del LED.
 *   XVI                   - **Ritmo 'TA TA RI ROO RI ROOOO' ( Cumpleaños Feliz )** → ¡Es El Cumpleaños De M8AX! O De ¡Mi Madre! ( 10 De Marzo, De 8h A 20h O 10 De Noviembre Respectivamente A Las Mismas Horas ). Sale Tras Los Ticks De Minado, Cada 20s.
 *   XVII                  - NOTA - Si La Temperatura Se Mantiene Por Encima De 80°C Durante Unos 3 Minutos, El Dispositivo Entrará En Deep Sleep 10 Min, Pasados Los 10 Min, Rearrancará.
 *   XVIII                 - Espero Que Os Guste Y Minéis Un Bloque Y Si Es Así ¡Dadme Algo, Coño!
 *   XIX                   - 👽 👽 👽  ¡A Minar!  👽 👽 👽
 *
 *
 *   Blockchain Es Una Base De Datos Descentralizada Que Almacena Registros De Transacciones En Bloques Enlazados.
 *   Cada Bloque Tiene Información Sobre Las Transacciones, Un Hash Único Y El Hash Del Bloque Anterior.
 *   La Blockchain Es Pública Y Transparente, Permitiendo A Cualquier Persona Verificar Las Transacciones.
 *   Los Bloques Son Añadidos Mediante Un Proceso Llamado Minería, Que Asegura La Integridad De La Cadena.
 *   Minería Es El Proceso De Resolver Complejas Ecuaciones Matemáticas Mediante Poder Computacional.
 *   Hashrate Es La Medida De La Capacidad De Procesamiento De Un Minero, Cuántos Intentos De Hash Puede Hacer Por Segundo.
 *   Un Minero De Bitcoin Es Un Dispositivo O Programa Que Participa En La Minería De Bitcoin.
 *   Los Mineros Validan Y Agrupan Transacciones En Bloques, Resolviendo Un Problema Matemático Complejo.
 *   El Primer Minero En Resolver El Problema Obtiene Una Recompensa En Bitcoins Por Su Trabajo.
 *   Bitcoin Mining Se Basa En El Algoritmo SHA-256 Para Resolver Estos Problemas De Hash.
 *   Los Mineros También Validan Que Las Transacciones Sean Legítimas Antes De Añadirlas A La Blockchain.
 *   El Proceso De Minería Es Competitivo, Ya Que Varios Mineros Intentan Resolver El Problema Al Mismo Tiempo.
 *   Cuanto Mayor Sea El Hashrate, Más Probabilidades Tiene Un Minero De Ganar La Recompensa.
 *   Los Mineros Ayudan A Mantener La Seguridad Y El Funcionamiento Descentralizado De La Red De Bitcoin.
 *
 *   1 - "Bitcoin Es La Mejor Reserva De Valor Del Siglo XXI." – Michael Saylor, CEO De MicroStrategy.
 *   2 - "Creo Que Bitcoin Es Un Refugio Seguro Contra La Inflación Y Un Activo Para El Futuro." – Tim Draper, Inversionista.
 *   3 - "La Tecnología De Bitcoin Es Una Revolución Que Cambiará El Sistema Financiero Global." – Jack Dorsey, CEO De Block.
 *   4 - "Bitcoin Es La Libertad Financiera Que Todos Esperaban." – Winklevoss Twins, Fundadores De Gemini.
 *   5 - "Forma De Almacenar Valor Que No Depende De Gobiernos Ni Instituciones." – Barry Silbert, CEO De Digital Currency Group.
 *
 *
 *             ///\\\ --- Minimizando Código, Maximizando Funcionalidad. Solo 2580 Líneas De Código En 12h --- ///\\\
 *
 *                                                     .M8AX Corp. - ¡A Minar!
 *
 *                                                         Noviembre 2026
 *
 *
 *                        ===============================================================================
 *                                         ___  ___   _     _   _   _   _       ___  __    __
 *                                        /   |/   | | |   / / | | | | | |     /   | \ \  / /
 *                                       / /|   /| | | |  / /  | | | | | |    / /| |  \ \/ /
 *                                      / / |__/ | | | | / /   | | | | | |   / / | |   )  (
 *                                     / /       | | | |/ /    | | | | | |  / / -| |  / /\ \
 *                                    /_/        |_| |___/     |_| |_| |_| /_/   |_| /_/  \_\
 *
 *                        ===============================================================================
 *
 ***********************************************************************************************************************************/

#include "displayDriver.h"
#ifdef NO_DISPLAY
#include <Arduino.h>
#include "monitor.h"
#include "wManager.h"
#include "time.h"
#include <ctime>
#include "esp_timer.h"
#include <WiFi.h>
#include <WiFiClient.h>
#include <HTTPClient.h>
#include <clientntp.h>
#include <ArduinoJson.h>
#include "drivers/storage/storage.h"
#include "drivers/devices/device.h"
#include "drivers/storage/nvMemory.h"
#include <urlencode.h>
#include <string>
#include "mbedtls/sha256.h"

#define m8ax 2
#define MAX_RESULT_LENGTH 500
#define MAX_NUMBERS 6
#define MAX_HASHRATE 1000
#define BAR_LENGTH 42
#define GOTAAGUA 0.00005
#define pasoskm 0.0007

extern TSettings Settings;
extern volatile uint32_t sharesRejected;
extern volatile uint32_t sharesEnviados; // Todos los shares que envio a la pool ( mining.cpp )
extern nvMemory nvMem;
void saveStat();

struct moonData_t
{
  int32_t angle;
  double percentLit;
};

static int32_t m8axDiasDesdeCivil(int32_t y, int32_t m, int32_t d)
{
  y -= (m <= 2);
  const int32_t era = (y >= 0 ? y : y - 399) / 400;
  const uint32_t yoe = (uint32_t)(y - era * 400);
  const uint32_t doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  const uint32_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + (int32_t)doe - 719468;
}

static void m8axGmtime(uint32_t t, struct tm *o)
{
  const uint32_t dias = t / 86400UL;
  const uint32_t seg = t % 86400UL;
  o->tm_hour = seg / 3600;
  o->tm_min = (seg % 3600) / 60;
  o->tm_sec = seg % 60;
  o->tm_wday = (4 + dias) % 7;
  const int32_t z = (int32_t)dias + 719468;
  const int32_t era = z / 146097;
  const uint32_t doe = (uint32_t)(z - era * 146097);
  const uint32_t yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  int32_t y = (int32_t)yoe + era * 400;
  const uint32_t doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
  const uint32_t mp = (5 * doy + 2) / 153;
  const uint32_t d = doy - (153 * mp + 2) / 5 + 1;
  const uint32_t m = mp < 10 ? mp + 3 : mp - 9;
  y += (m <= 2);
  static const uint16_t acum[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
  const bool bisiesto = (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0));
  o->tm_year = y - 1900;
  o->tm_mon = m - 1;
  o->tm_mday = d;
  o->tm_yday = acum[m - 1] + d - 1 + ((bisiesto && m > 2) ? 1 : 0);
  o->tm_isdst = 0;
}

static uint32_t m8axMktime(const struct tm *t)
{
  int32_t mon = t->tm_mon, y = t->tm_year + 1900 + mon / 12;
  mon %= 12;
  if (mon < 0)
  {
    mon += 12;
    y--;
  }
  const int64_t s = (int64_t)m8axDiasDesdeCivil(y, mon + 1, 1) * 86400LL + (int64_t)(t->tm_mday - 1) * 86400LL +
                    (int64_t)t->tm_hour * 3600LL + (int64_t)t->tm_min * 60LL + t->tm_sec;
  return s < 0 ? 0 : (s > 0xFFFFFFFFLL ? 0xFFFFFFFFUL : (uint32_t)s);
}

static uint32_t m8axEpochLocal()
{
  uint32_t ep = (uint32_t)timeClient.getEpochTime();
  if (ep < 1700000000UL)
    ep = (uint32_t)time(nullptr) + (uint32_t)(3600L * Settings.Timezone);
  return ep;
}

static uint32_t m8axEpochUTC()
{
  return m8axEpochLocal() - (uint32_t)(3600L * Settings.Timezone);
}

const char *urlsm8ax[] = {
    "YT - https://youtube.com/m8ax",
    "OS - https://opensea.io/es/m8ax",
    "OC - https://oncyber.io/m8ax",
    "FW - https://m8ax.github.io/MvIiIaX-NerdMiner_V2-DeV",
    "OD - https://odysee.com/@m8ax",
    "GH - https://github.com/m8ax"};
const char *meses[] = {
    "ENERITO", "FEBRERITO", "MARZITO", "ABRILITO", "MAYITO", "JUNITO", "JULITO", "AGOSTITO", "SEPTIEMBRITO", "OCTUBRITO", "NOVIEMBRITO", "DICIEMBRITO"};
const char *morse[] = {
    "....",  // H
    "---",   // O
    ".-..",  // L
    ".-",    // A
    "--",    // M
    "---..", // 8
    ".-",    // A
    "-..-",  // X
};
const char *digitosAscii[] = {
    " 000 \n0   0\n0   0\n0   0\n 000 ", // 0
    "  1  \n 11  \n  1  \n  1  \n 111 ", // 1
    " 222 \n2   2\n  2  \n 2   \n22222", // 2
    " 333 \n3   3\n  33 \n3   3\n 333 ", // 3
    "4   4\n4   4\n 4444\n    4\n    4", // 4
    "55555\n5    \n5555 \n    5\n5555 ", // 5
    " 666 \n6    \n6666 \n6   6\n 666 ", // 6
    "77777\n    7\n   7 \n  7  \n 7   ", // 7
    " 888 \n8   8\n 888 \n8   8\n 888 ", // 8
    " 999 \n9   9\n 9999\n    9\n 999 "  // 9
};
char result[MAX_RESULT_LENGTH], porcentajeTexto[10];
String BOT_TOKEN, CHAT_ID, enviados, ipPublica = "", subebaja = "... ESPERANDO ...", subebaja2 = "... ESPERANDO ...", salidaypuesta;
std::pair<String, String> Tresultado;
const int morseLength = sizeof(morse) / sizeof(morse[0]);
int sumatele = 1, maxtemp = 0, mintemp = 1000, sumacalen = 0, fallos = 0, aciertos = 0, totalci = 0, cambioDeDia = 0, solouna = 0, zonilla;
uint32_t nominando = 0, cuenta = 0, rndnumero = 0, alertatemp = 0, totalparpadeosled = 0;
float maxkh = 0.00, minkh = 100000.00, porcentaje = 0.00, eficiencia = 0.00, consumo = 1.18, costo_mensual = 0.00, distanciaLuna = 384400, distanciaSol = 149600000, distanciadiamsol = 1390900, circumluna = 10921, precioDeBTC = 0.0, anterBTC = 0.0, anterBTC2 = 0.0;
double parpadeosPorSegundo = 1.0;
const unsigned long interval = 60 * 2 * 60;
const unsigned long minStartupTime = interval;
unsigned long lastTelegramEpochTime = 0, startTime = 0, epochTime;
uint64_t tiempoInicio = 0, tiempoTranscurrido = 0;

static inline uint64_t msDesdeArranque()
{
  return (uint64_t)(esp_timer_get_time() / 1000ULL);
}

mining_data data;

void noDisplay_Init(void)
{
}

void noDisplay_AlternateScreenState(void)
{
}

void noDisplay_AlternateRotation(void)
{
}

void MostrarComportamientoLED()
{
  Serial.println();
  Serial.println("--------------------------------------------------");
  Serial.println("  👽 👽 👽  Comportamiento Del LED  👽 👽 👽");
  Serial.println("--------------------------------------------------");
  Serial.println();
  Serial.println(" I                   - Al Arrancar → \"Hola M8AX\" En Código Morse Con El LED.");
  Serial.println(" II                  - LED Encendido Constante Tras Ligeros Parpadeos Rápidos → Modo Configuración.");
  Serial.println(" III                 - Sincronización De Hora Exitosa Al Arrancar → Parpadeo Súper Rápido Del LED.");
  Serial.println(" IV                  - Parpadeo Fuerte 2 Ticks + 2 Ticks → Minando A Más De 900 KH/s - ( De 8h A 19h ).");
  Serial.println(" V                   - Parpadeo Tenue 2 Ticks + 2 Ticks → Minando A Más De 900 KH/s - ( De 20h A 7h ).");
  Serial.println(" Nota Sobre (IV Y V) - Fin De Semana ( Vie / Sáb / Dom ) - Parpadeo 3 Ticks + 3 Ticks → Misma Condición Horaria Y De Minado ( > 900 KH/s ).");
  Serial.println(" VI                  - Parpadeo Fuerte Tick Medio Largo Y Uno Más Corto → Minando A Menos De 900 KH/s.");
  Serial.println(" VII                 - Sin LED Azul → No Está Minando.");
  Serial.println(" VIII                - LED Encendiéndose Y Apagándose A Lo Loco No Simétricos → ¡Has Minado Un Bloque! ¡Eres Rico!");
  Serial.println(" IX                  - Parpadeo Estilo \"Pi Pi\" De Reloj Casio → Es Una Hora En Punto.");
  Serial.println(" X                   - Encendido Corto \"Pi\" → Son Y Media.");
  Serial.println(" XI                  - Encendido Largo (~2s) → Enviando Mensaje A Telegram Con Estadísticas Y Datos Nerd ( Si Está Configurado ).");
  Serial.println(" XII                 - Parpadeo Rápido Corto Después De Enviar Mensaje A Telegram → Mensaje Enviado Correctamente.");
  Serial.println(" XIII                - Parpadeo Rápido Corto + Pausa 2s + Parpadeo Rápido Corto Después De Enviar Mensaje A Telegram → Error En Envío :(");
  Serial.println(" XIV                 - Parpadeos Largos → Temperatura Entre 75°C Y 80°C.");
  Serial.println(" XV                  - Share Enviado A La Pool → 5 Ticks Rápidos Del LED.");
  Serial.println(" XVI                 - Ritmo 'TA TA RI ROO RI ROOOO' ( Cumpleaños Feliz ) → ¡Es El Cumpleaños De M8AX! O De ¡Mi Madre! ( 10 De Marzo, De 8h A 20h O 10 De Noviembre Respectivamente A Las Mismas Horas ). Sale Tras Los Ticks De Minado, Cada 20s.");
  Serial.println(" XVII                - Nota - Si La Temperatura Se Mantiene Por Encima De 80°C Durante Unos 3 Minutos, El Dispositivo Entrará En Deep Sleep 10 Min, Pasados Los 10 Min, Rearrancará.");
  Serial.println(" XVIII               - Espero Que Os Guste Y Minéis Un Bloque Y Si Es Así ¡Dadme Algo, Coño!");
  Serial.println(" XIX                 - 👽 👽 👽  ¡A Minar!  👽 👽 👽");
  Serial.println();
  Serial.println("--------------------------------------------------");
}

int obtenHoraPorIP(const String &ip)
{
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("M8AX - Error: No Hay Conexión WiFi Para Obtener La Zona Horaria\n");
    return 1000;
  }
  String api_url = "http://ipwho.is/" + ip;
  int offset = Settings.Timezone;
  bool success = false;
  for (int intento = 1; intento <= 5; intento++)
  {
    HTTPClient http;
    http.useHTTP10(true);
    http.setTimeout(2000);
    http.begin(api_url);
    int httpCode = http.GET();
    if (httpCode == 200)
    {
      StaticJsonDocument<64> filter;
      filter["timezone"]["utc"] = true;
      StaticJsonDocument<128> doc;
      auto error = deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter));
      http.end();
      if (error)
      {
        Serial.printf("M8AX - Error Al Parsear El JSON ( Intento %d )\n", intento);
        delay(1000 * intento);
        continue;
      }
      const char *utc_offset = doc["timezone"]["utc"];
      if (!utc_offset)
      {
        Serial.printf("M8AX - UTC No Encontrado ( Intento %d )\n", intento);
        delay(1000 * intento);
        continue;
      }
      if ((utc_offset[0] == '+' || utc_offset[0] == '-') &&
          utc_offset[1] >= '0' && utc_offset[1] <= '9' &&
          utc_offset[2] >= '0' && utc_offset[2] <= '9')
      {
        int hours = (utc_offset[1] - '0') * 10 + (utc_offset[2] - '0');
        if (utc_offset[0] == '-')
          hours = -hours;
        offset = hours;
      }
      Serial.printf("M8AX - Zona Horaria Obtenida Correctamente ( Intento %d ): UTC %+d\n", intento, offset);
      success = true;
      break;
    }
    else
    {
      Serial.printf("M8AX - Error HTTP ( %d ) En ( Intento %d )\n", httpCode, intento);
      http.end();
      delay(1000 * intento);
    }
  }
  if (!success)
    Serial.println("M8AX - No Se Pudo Obtener La Zona Horaria Tras ( 5 Intentos )\n");
  return offset;
}

double degToRad(double degrees)
{
  return degrees * (PI / 180.0);
}

double radToDeg(double radians)
{
  return radians * (180.0 / PI);
}

void calculateSunTimes(int year, int month, int day, double lat, double lng, double &sunrise, double &sunset, int &estado)
{
  estado = 0;
  int a = (14 - month) / 12;
  int y = year + 4800 - a;
  int m = month + 12 * a - 3;
  double jd = day + (153 * m + 2) / 5 + 365.0 * y + y / 4 - y / 100 + y / 400 - 32045;
  double T = (jd - 2451545.0) / 36525.0;
  double L0 = fmod(280.46646 + T * (36000.76983 + T * 0.0003032), 360.0);
  double M = 357.52911 + T * (35999.05029 - 0.0001537 * T);
  double e = 0.016708634 - T * (0.000042037 + 0.0000001267 * T);
  double Mr = degToRad(M);
  double C = sin(Mr) * (1.914602 - T * (0.004817 + 0.000014 * T)) + sin(2 * Mr) * (0.019993 - 0.000101 * T) + sin(3 * Mr) * 0.000289;
  double omega = 125.04 - 1934.136 * T;
  double appLong = L0 + C - 0.00569 - 0.00478 * sin(degToRad(omega));
  double seconds = 21.448 - T * (46.815 + T * (0.00059 - T * 0.001813));
  double eps = 23.0 + (26.0 + seconds / 60.0) / 60.0 + 0.00256 * cos(degToRad(omega));
  double decl = asin(sin(degToRad(eps)) * sin(degToRad(appLong)));
  double yy = tan(degToRad(eps / 2.0));
  yy = yy * yy;
  double L0r = degToRad(L0);
  double eot = 4.0 * radToDeg(yy * sin(2 * L0r) - 2 * e * sin(Mr) + 4 * e * yy * sin(Mr) * cos(2 * L0r) - 0.5 * yy * yy * sin(4 * L0r) - 1.25 * e * e * sin(2 * Mr));
  double cosH = cos(degToRad(90.833)) / (cos(degToRad(lat)) * cos(decl)) - tan(degToRad(lat)) * tan(decl);
  if (cosH > 1)
  {
    sunrise = 0, sunset = 0;
    estado = 1;
    return;
  }
  if (cosH < -1)
  {
    sunrise = 0, sunset = 24, estado = 2;
    return;
  }
  double H = radToDeg(acos(cosH)) / 15.0;
  double noon = (720.0 - 4.0 * lng - eot) / 60.0;
  sunrise = noon - H, sunset = noon + H;
}

String getSunriseSunset(double latitude, double longitude)
{
  int year, month, day;
  struct tm timeinfo;
  m8axGmtime(m8axEpochLocal(), &timeinfo);
  day = timeinfo.tm_mday;
  month = timeinfo.tm_mon + 1;
  year = timeinfo.tm_year + 1900;
  double sunriseUTC, sunsetUTC;
  int estadoSol;
  calculateSunTimes(year, month, day, latitude, longitude, sunriseUTC, sunsetUTC, estadoSol);
  if (estadoSol == 1)
    return "El Sol No Sale Hoy ( Noche Polar )";
  if (estadoSol == 2)
    return "Sol Todo El Día ( Día Polar )";
  double timezoneOffset = Settings.Timezone;
  double sunriseLocal = sunriseUTC + timezoneOffset;
  double sunsetLocal = sunsetUTC + timezoneOffset;
  auto formatTime = [](double time) -> String
  {
    time = fmod(time, 24);
    if (time < 0)
      time += 24;
    int hours = (int)time;
    int minutes = (int)((time - hours) * 60 + 0.5);
    if (minutes >= 60)
    {
      minutes = 0;
      hours++;
      if (hours >= 24)
        hours = 0;
    }
    char buffer[6];
    snprintf(buffer, sizeof(buffer), "%02d:%02d", hours, minutes);
    return String(buffer);
  };
  String output = "Sol ^ - " + formatTime(sunriseLocal) + " | Sol v - " + formatTime(sunsetLocal);
  Serial.println("M8AX - Horas De Salida Y Puesta De Sol Calculadas");
  return output;
}

std::pair<String, String> obtenerCiudadYTemperatura(const String &ip)
{
  String ciudad = "ERROR";
  String temperatura = "ERROR";
  String latitud = "";
  String longitud = "";
  HTTPClient http;
  http.setConnectTimeout(3000);
  http.setTimeout(3000);
  String urlGeo = "http://ip-api.com/json/" + ip + "?fields=city,lat,lon";
  http.begin(urlGeo);
  int httpCode = http.GET();
  if (httpCode == HTTP_CODE_OK)
  {
    String payload = http.getString();
    DynamicJsonDocument doc(1024);
    DeserializationError error = deserializeJson(doc, payload);
    payload = "";
    payload.reserve(0);
    if (error)
    {
      Serial.println("M8AX - Error Al Parsear JSON De Geolocalización");
      http.end();
      return std::make_pair(ciudad, temperatura);
    }
    ciudad = doc["city"] | "ERROR";
    if (!doc["lat"].isNull() && !doc["lon"].isNull())
    {
      latitud = String(doc["lat"].as<float>(), 6);
      longitud = String(doc["lon"].as<float>(), 6);
      salidaypuesta = getSunriseSunset(latitud.toDouble(), longitud.toDouble());
    }
    Serial.println("M8AX - Obtenida Ciudad");
  }
  else
  {
    Serial.println("M8AX - Error Al Obtener Datos De Geolocalización");
    http.end();
    return std::make_pair(ciudad, temperatura);
  }
  http.end();
  if (latitud != "" && longitud != "")
  {
    bool obtenido = false;
    for (uint8_t intento = 0; intento < 2 && !obtenido; intento++)
    {
      bool seguro = (intento == 1);
      String urlTemp = String(seguro ? "https" : "http") + "://api.open-meteo.com/v1/forecast?latitude=" + latitud + "&longitude=" + longitud + "&current=temperature_2m";
      WiFiClientSecure clientS;
      HTTPClient h2;
      h2.setConnectTimeout(3000);
      h2.setTimeout(5000);
      if (seguro)
      {
        clientS.setInsecure();
        h2.begin(clientS, urlTemp);
      }
      else
      {
        h2.begin(urlTemp);
      }
      int code = h2.GET();
      if (code == HTTP_CODE_OK)
      {
        String cuerpo = h2.getString();
        StaticJsonDocument<64> filtro;
        filtro["current"]["temperature_2m"] = true;
        DynamicJsonDocument d(256);
        DeserializationError e = deserializeJson(d, cuerpo, DeserializationOption::Filter(filtro));
        cuerpo = "";
        if (!e && !d["current"]["temperature_2m"].isNull())
        {
          int t = (int)lroundf(d["current"]["temperature_2m"].as<float>());
          char buf[16];
          snprintf(buf, sizeof(buf), "%+d°C", t);
          temperatura = String(buf);
          obtenido = true;
          Serial.println("M8AX - Obtenida Temperatura");
        }
        else
        {
          Serial.println("M8AX - Error Al Parsear Temperatura");
        }
      }
      else
      {
        Serial.printf("M8AX - Error Al Obtener Temperatura %s - HTTP %d\n", seguro ? "HTTPS" : "HTTP", code);
      }
      h2.end();
    }
  }
  else
  {
    Serial.println("M8AX - Coordenadas No Encontradas Para La IP");
  }
  return std::make_pair(ciudad, temperatura);
}

uint32_t segundosDesdeCompilacion()
{
  struct tm compileTime = {0};
  char fechaHoraCompilacion[25];
  snprintf(fechaHoraCompilacion, sizeof(fechaHoraCompilacion), "%s %s", __DATE__, __TIME__);
  strptime(fechaHoraCompilacion, "%b %d %Y %H:%M:%S", &compileTime);
  uint32_t compiledEpoch = m8axMktime(&compileTime);
  uint32_t now = m8axEpochLocal();
  if (now < compiledEpoch)
    return 0;
  return (uint32_t)(now - compiledEpoch);
}

String horaEnIngles(int hora, int minutos, int segundos)
{
  String periodo = (hora < 12) ? "AM" : "PM";
  String horaStr, minutosStr, segundosStr;
  const char *unidades[] = {"", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine"};
  const char *decenas[] = {"", "Ten", "Twenty", "Thirty", "Forty", "Fifty"};
  const char *especiales[] = {"Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"};
  if (hora == 0)
    hora = 12;
  else if (hora > 12)
    hora -= 12;
  if (hora < 10)
    horaStr = unidades[hora];
  else if (hora == 10)
    horaStr = decenas[1];
  else if (hora == 12)
    horaStr = especiales[1];
  else
    horaStr = especiales[hora - 11];
  if (minutos == 0)
  {
    minutosStr = "O'Clock";
  }
  else if (minutos < 10)
  {
    minutosStr = "Oh " + String(unidades[minutos]);
  }
  else if (minutos < 20 && minutos > 10)
  {
    minutosStr = especiales[minutos - 11];
  }
  else
  {
    minutosStr = decenas[minutos / 10];
    if (minutos % 10 != 0)
    {
      minutosStr += "-" + String(unidades[minutos % 10]);
    }
  }
  if (segundos == 0)
  {
    segundosStr = "";
  }
  else if (segundos < 10)
  {
    segundosStr = "Oh " + String(unidades[segundos]) + String(" Seconds");
  }
  else if (segundos < 20 && segundos > 10)
  {
    segundosStr = especiales[segundos - 11] + String(" Seconds");
  }
  else
  {
    segundosStr = decenas[segundos / 10];
    if (segundos % 10 != 0)
    {
      segundosStr += "-" + String(unidades[segundos % 10]);
    }
    segundosStr += " Seconds";
  }
  String resultado = horaStr;
  if (minutosStr != "")
  {
    resultado += " " + minutosStr;
  }
  if (segundosStr != "")
  {
    resultado += " And " + segundosStr;
  }
  resultado += " " + periodo;
  return resultado;
}

struct M8AXTermLR
{
  int8_t d, m, mp, f;
  int32_t l;
  int32_t r;
};
static const M8AXTermLR M8AX_LR[60] = {
    {0, 0, 1, 0, 6288774, -20905355}, {2, 0, -1, 0, 1274027, -3699111}, {2, 0, 0, 0, 658314, -2955968}, {0, 0, 2, 0, 213618, -569925}, {0, 1, 0, 0, -185116, 48888}, {0, 0, 0, 2, -114332, -3149}, {2, 0, -2, 0, 58793, 246158}, {2, -1, -1, 0, 57066, -152138}, {2, 0, 1, 0, 53322, -170733}, {2, -1, 0, 0, 45758, -204586}, {0, 1, -1, 0, -40923, -129620}, {1, 0, 0, 0, -34720, 108743}, {0, 1, 1, 0, -30383, 104755}, {2, 0, 0, -2, 15327, 10321}, {0, 0, 1, 2, -12528, 0}, {0, 0, 1, -2, 10980, 79661}, {4, 0, -1, 0, 10675, -34782}, {0, 0, 3, 0, 10034, -23210}, {4, 0, -2, 0, 8548, -21636}, {2, 1, -1, 0, -7888, 24208}, {2, 1, 0, 0, -6766, 30824}, {1, 0, -1, 0, -5163, -8379}, {1, 1, 0, 0, 4987, -16675}, {2, -1, 1, 0, 4036, -12831}, {2, 0, 2, 0, 3994, -10445}, {4, 0, 0, 0, 3861, -11650}, {2, 0, -3, 0, 3665, 14403}, {0, 1, -2, 0, -2689, -7003}, {2, 0, -1, 2, -2602, 0}, {2, -1, -2, 0, 2390, 10056}, {1, 0, 1, 0, -2348, 6322}, {2, -2, 0, 0, 2236, -9884}, {0, 1, 2, 0, -2120, 5751}, {0, 2, 0, 0, -2069, 0}, {2, -2, -1, 0, 2048, -4950}, {2, 0, 1, -2, -1773, 4130}, {2, 0, 0, 2, -1595, 0}, {4, -1, -1, 0, 1215, -3958}, {0, 0, 2, 2, -1110, 0}, {3, 0, -1, 0, -892, 3258}, {2, 1, 1, 0, -810, 2616}, {4, -1, -2, 0, 759, -1897}, {0, 2, -1, 0, -713, -2117}, {2, 2, -1, 0, -700, 2354}, {2, 1, -2, 0, 691, 0}, {2, -1, 0, -2, 596, 0}, {4, 0, 1, 0, 549, -1423}, {0, 0, 4, 0, 537, -1117}, {4, -1, 0, 0, 520, -1571}, {1, 0, -2, 0, -487, -1739}, {2, 1, 0, -2, -399, 0}, {0, 0, 2, -2, -381, -4421}, {1, 1, 1, 0, 351, 0}, {3, 0, -2, 0, -340, 0}, {4, 0, -3, 0, 330, 0}, {2, -1, 2, 0, 327, 0}, {0, 2, 1, 0, -323, 1165}, {1, 1, -1, 0, 299, 0}, {2, 0, 3, 0, 294, 0}, {2, 0, -1, -2, 0, 8752}};
struct M8AXTermB
{
  int8_t d, m, mp, f;
  int32_t b;
};
static const M8AXTermB M8AX_B[60] = {
    {0, 0, 0, 1, 5128122}, {0, 0, 1, 1, 280602}, {0, 0, 1, -1, 277693}, {2, 0, 0, -1, 173237}, {2, 0, -1, 1, 55413}, {2, 0, -1, -1, 46271}, {2, 0, 0, 1, 32573}, {0, 0, 2, 1, 17198}, {2, 0, 1, -1, 9266}, {0, 0, 2, -1, 8822}, {2, -1, 0, -1, 8216}, {2, 0, -2, -1, 4324}, {2, 0, 1, 1, 4200}, {2, 1, 0, -1, -3359}, {2, -1, -1, 1, 2463}, {2, -1, 0, 1, 2211}, {2, -1, -1, -1, 2065}, {0, 1, -1, -1, -1870}, {4, 0, -1, -1, 1828}, {0, 1, 0, 1, -1794}, {0, 0, 0, 3, -1749}, {0, 1, -1, 1, -1565}, {1, 0, 0, 1, -1491}, {0, 1, 1, 1, -1475}, {0, 1, 1, -1, -1410}, {0, 1, 0, -1, -1344}, {1, 0, 0, -1, -1335}, {0, 0, 3, 1, 1107}, {4, 0, 0, -1, 1021}, {4, 0, -1, 1, 833}, {0, 0, 1, -3, 777}, {4, 0, -2, 1, 671}, {2, 0, 0, -3, 607}, {2, 0, 2, -1, 596}, {2, -1, 1, -1, 491}, {2, 0, -2, 1, -451}, {0, 0, 3, -1, 439}, {2, 0, 2, 1, 422}, {2, 0, -3, -1, 421}, {2, 1, -1, 1, -366}, {2, 1, 0, 1, -351}, {4, 0, 0, 1, 331}, {2, -1, 1, 1, 315}, {2, -2, 0, -1, 302}, {0, 0, 1, 3, -283}, {2, 1, 1, -1, -229}, {1, 1, 0, -1, 223}, {1, 1, 0, 1, 223}, {0, 1, -2, -1, -220}, {2, 1, -1, -1, -220}, {1, 0, 1, 1, -185}, {2, -1, -2, -1, 181}, {0, 1, 2, 1, -177}, {4, 0, -2, -1, 176}, {4, -1, -1, -1, 166}, {1, 0, 1, -1, -164}, {4, 0, 1, -1, 132}, {1, 0, -1, -1, -119}, {4, -1, 0, -1, 115}, {2, -2, 0, 1, 107}};

static void m8axLunaPos(double jde, double &lon, double &lat, double &dist)
{
  const double T = (jde - 2451545.0) / 36525.0;
  const double Lp = 218.3164477 + (481267.88123421 + (-0.0015786 + (1.0 / 538841.0 - T / 65194000.0) * T) * T) * T;
  const double D = 297.8501921 + (445267.1114034 + (-0.0018819 + (1.0 / 545868.0 - T / 113065000.0) * T) * T) * T;
  const double M = 357.5291092 + (35999.0502909 + (-0.0001536 + T / 24490000.0) * T) * T;
  const double Mp = 134.9633964 + (477198.8675055 + (0.0087414 + (1.0 / 69699.9 + T / 14712000.0) * T) * T) * T;
  const double F = 93.2720950 + (483202.0175233 + (-0.0036539 + (-1.0 / 3526000.0 + T / 863310000.0) * T) * T) * T;
  const double A1 = fmod(119.75 + 131.849 * T, 360.0) * DEG_TO_RAD;
  const double A2 = fmod(53.09 + 479264.290 * T, 360.0) * DEG_TO_RAD;
  const double A3 = fmod(313.45 + 481266.484 * T, 360.0) * DEG_TO_RAD;
  const double E = 1.0 + (-0.002516 - 0.0000074 * T) * T;
  const double E2 = E * E;
  const double Lr = fmod(Lp, 360.0) * DEG_TO_RAD;
  const double Dr = fmod(D, 360.0) * DEG_TO_RAD;
  const double Mr = fmod(M, 360.0) * DEG_TO_RAD;
  const double Mpr = fmod(Mp, 360.0) * DEG_TO_RAD;
  const double Fr = fmod(F, 360.0) * DEG_TO_RAD;
  double sl = 0.0, sr = 0.0, sb = 0.0;
  for (int i = 0; i < 60; i++)
  {
    const M8AXTermLR &t = M8AX_LR[i];
    const double arg = t.d * Dr + t.m * Mr + t.mp * Mpr + t.f * Fr;
    const double fe = (t.m == 0) ? 1.0 : ((t.m == 1 || t.m == -1) ? E : E2);
    sl += t.l * fe * sin(arg);
    sr += t.r * fe * cos(arg);
  }
  for (int i = 0; i < 60; i++)
  {
    const M8AXTermB &t = M8AX_B[i];
    const double arg = t.d * Dr + t.m * Mr + t.mp * Mpr + t.f * Fr;
    const double fe = (t.m == 0) ? 1.0 : ((t.m == 1 || t.m == -1) ? E : E2);
    sb += t.b * fe * sin(arg);
  }
  sl += 3958.0 * sin(A1) + 1962.0 * sin(Lr - Fr) + 318.0 * sin(A2);
  sb += -2235.0 * sin(Lr) + 382.0 * sin(A3) + 175.0 * sin(A1 - Fr) + 175.0 * sin(A1 + Fr) + 127.0 * sin(Lr - Mpr) - 115.0 * sin(Lr + Mpr);
  lon = fmod(Lp + sl / 1000000.0, 360.0);
  if (lon < 0)
    lon += 360.0;
  lat = sb / 1000000.0;
  dist = 385000.56 + sr / 1000.0;
}

static void m8axSolPos(double jde, double &lon, double &distUA)
{
  const double T = (jde - 2451545.0) / 36525.0;
  const double L0 = fmod(280.46646 + T * (36000.76983 + T * 0.0003032), 360.0);
  const double M = 357.52911 + T * (35999.05029 - 0.0001537 * T);
  const double e = 0.016708634 - T * (0.000042037 + 0.0000001267 * T);
  const double Mr = fmod(M, 360.0) * DEG_TO_RAD;
  const double C = (1.914602 - T * (0.004817 + 0.000014 * T)) * sin(Mr) + (0.019993 - 0.000101 * T) * sin(2.0 * Mr) + 0.000289 * sin(3.0 * Mr);
  lon = fmod(L0 + C, 360.0);
  if (lon < 0)
    lon += 360.0;
  distUA = 1.000001018 * (1.0 - e * e) / (1.0 + e * cos(Mr + C * DEG_TO_RAD));
}

static moonData_t m8axFaseLunaJDE(double jde)
{
  double lm, bm, dm, ls, R;
  m8axLunaPos(jde, lm, bm, dm);
  m8axSolPos(jde, ls, R);
  ls -= 0.0056916 / R;
  double dl = fmod(lm - ls, 360.0);
  if (dl < 0)
    dl += 360.0;
  double cpsi = cos(bm * DEG_TO_RAD) * cos(dl * DEG_TO_RAD);
  if (cpsi > 1.0)
    cpsi = 1.0;
  if (cpsi < -1.0)
    cpsi = -1.0;
  const double psi = acos(cpsi);
  const double Rkm = 149597870.7 * R;
  const double i = atan2(Rkm * sin(psi), dm - Rkm * cpsi);
  const moonData_t r{(int32_t)dl, (1.0 + cos(i)) / 2.0};
  return r;
}

static moonData_t m8axFaseLuna(uint32_t ep)
{
  const double utc = (double)ep;
  const double jd = utc / 86400.0 + 2440587.5;
  const double y = 2000.0 + (jd - 2451545.0) / 365.2425;
  double dT;
  if (y < 2050.0)
  {
    const double t = y - 2000.0;
    dT = 62.92 + 0.32217 * t + 0.005589 * t * t;
  }
  else
  {
    const double u = (y - 1820.0) / 100.0;
    dT = -20.0 + 32.0 * u * u - (y < 2150.0 ? 0.5628 * (2150.0 - y) : 0.0);
  }
  return m8axFaseLunaJDE(jd + dT / 86400.0);
}

const char *interpretarRangoTemperatura(float tempRang)
{
  if (tempRang < 10)
  {
    return "( Bajo )";
  }
  else if (tempRang < 20)
  {
    return "( Normal )";
  }
  else if (tempRang < 30)
  {
    return "( Alto )";
  }
  else
  {
    return "( Crítico )";
  }
}

bool esPrimillo(uint32_t num)
{
  if (num <= 1)
    return false;
  for (uint32_t i = 2; i <= 65535 && i * i <= num; i++)
  {
    if (num % i == 0)
      return false;
  }
  return true;
}

String abinyprimo(uint32_t num)
{
  String binario = "";
  for (int i = 31; i >= 0; i--)
  {
    binario += (num >> i) & 1 ? "1" : "0";
  }
  String primeLabel = esPrimillo(num) ? " - ( ES PRIMO )" : " - ( NO ES PRIMO )";
  return binario + primeLabel;
}

float calcularMbPorSegundo(float hashrateKHs)
{
  return (hashrateKHs * 1000 * 64) / 1048576.0;
}

float getPrecioBTC()
{
  const char *apiUrl = "https://api.coinbase.com/v2/prices/BTC-USD/spot";
  HTTPClient http;
  http.useHTTP10(true);
  http.setConnectTimeout(3000);
  http.setTimeout(3000);
  http.begin(apiUrl);
  int httpCode = http.GET();
  float btcPrice = 0.0;
  if (httpCode == HTTP_CODE_OK)
  {
    DynamicJsonDocument doc(192);
    DeserializationError error = deserializeJson(doc, http.getStream());
    http.end();
    if (!error)
    {
      btcPrice = doc["data"]["amount"].as<float>();
    }
  }
  else
  {
    http.end();
  }
  static float ultimoBueno = 0.0;
  if (btcPrice > 0)
  {
    ultimoBueno = btcPrice;
    Serial.println("M8AX - Obtenido Precio De BTC...");
  }
  else
    Serial.println("M8AX - Fallo Al Obtener El Precio De BTC, Se Mantiene El Último...");
  return ultimoBueno;
}

const char *evaluarRSSI(const String &rssiStr)
{
  int rssi = rssiStr.toInt();
  if (rssi >= -50)
  {
    return "Conexión Excelente";
  }
  else if (rssi >= -60)
  {
    return "Conexión Muy Buena";
  }
  else if (rssi >= -70)
  {
    return "Conexión Buena";
  }
  else if (rssi >= -80)
  {
    return "Conexión Regular";
  }
  else if (rssi >= -90)
  {
    return "Conexión Mala";
  }
  else
  {
    return "Conexión Muy Mala";
  }
}

String getPublicIP()
{
  HTTPClient http;
  String publicIP = "";
  http.setConnectTimeout(3000);
  http.setTimeout(3000);
  http.begin("http://api.ipify.org");
  if (http.GET() == HTTP_CODE_OK)
  {
    publicIP = http.getString();
    publicIP.trim();
    if (publicIP.length() < 7 || publicIP.length() > 15 || publicIP.indexOf('.') < 0)
    {
      Serial.println("M8AX - La Respuesta De La IP Pública No Parece Una IP, Se Descarta...");
      publicIP = "";
    }
    else
      Serial.println("M8AX - Obtenida IP Pública...");
  }
  else
  {
    Serial.println("M8AX - Error Al Obtener La IP Pública...");
  }
  http.end();
  return publicIP;
}

const char *obtenerEstadoTemperatura(int temperatura)
{
  if (temperatura <= 45)
  {
    return "Temperatura Baja | ";
  }
  else if (temperatura >= 46 && temperatura <= 65)
  {
    return "Temperatura Normal | ";
  }
  else if (temperatura >= 66 && temperatura <= 75)
  {
    return "Temperatura Alta | ";
  }
  else
  {
    return "Temperatura Muy Alta | ";
  }
}

String arteASCII(int number)
{
  String numberStr = (number <= 9) ? "0" + String(number) : String(number);
  String asciiArt[5] = {"", "", "", "", ""};
  for (size_t i = 0; i < numberStr.length(); i++)
  {
    int digit = numberStr[i] - '0';
    String digitArt = digitosAscii[digit];
    int lineIndex = 0;
    for (size_t j = 0; j < digitArt.length(); j++)
    {
      if (digitArt[j] == '\n')
      {
        lineIndex++;
      }
      else
      {
        asciiArt[lineIndex] += digitArt[j];
      }
    }
    for (int j = 0; j < 5; j++)
    {
      asciiArt[j] += "  ";
    }
  }
  String finalArt = "";
  for (int i = 0; i < 5; i++)
  {
    finalArt += asciiArt[i] + "\n";
  }
  return finalArt;
}

String generarBarraHash(float hashrate)
{
  if (hashrate > MAX_HASHRATE)
    hashrate = MAX_HASHRATE;
  if (hashrate < 0)
    hashrate = 0;
  int filled_blocks = (hashrate / MAX_HASHRATE) * BAR_LENGTH;
  String bar = "[";
  for (int i = 0; i < filled_blocks; i++)
    bar += "█";
  for (int i = filled_blocks; i < BAR_LENGTH; i++)
    bar += "-";
  bar += "] ";
  bar += String(hashrate, 2);
  bar += " KH/s";
  return bar;
}

int numSemana(uint32_t epochLocal)
{
  struct tm t;
  m8axGmtime(epochLocal, &t);
  const int anio = t.tm_year + 1900;
  const int wd = (t.tm_wday + 6) % 7;
  auto p = [](int a) -> int
  { return (a + a / 4 - a / 100 + a / 400) % 7; };
  auto semanasDelAnio = [&](int y) -> int
  { return (p(y) == 4 || p(y - 1) == 3) ? 53 : 52; };
  int sem = (t.tm_yday - wd + 10) / 7;
  if (sem < 1)
    return semanasDelAnio(anio - 1);
  if (sem > semanasDelAnio(anio))
    return 1;
  return sem;
}

void fiestaLED()
{
  for (int i = 0; i < 5; i++)
  {
    digitalWrite(m8ax, HIGH);
    vTaskDelay(pdMS_TO_TICKS(25));
    digitalWrite(m8ax, LOW);
    vTaskDelay(pdMS_TO_TICKS(25));
    totalparpadeosled++;
  }
  digitalWrite(m8ax, HIGH);
  vTaskDelay(pdMS_TO_TICKS(100));
  digitalWrite(m8ax, LOW);
  vTaskDelay(pdMS_TO_TICKS(50));
  digitalWrite(m8ax, HIGH);
  vTaskDelay(pdMS_TO_TICKS(50));
  digitalWrite(m8ax, LOW);
  vTaskDelay(pdMS_TO_TICKS(100));
  digitalWrite(m8ax, HIGH);
  vTaskDelay(pdMS_TO_TICKS(200));
  digitalWrite(m8ax, LOW);
  vTaskDelay(pdMS_TO_TICKS(100));
  digitalWrite(m8ax, HIGH);
  vTaskDelay(pdMS_TO_TICKS(100));
  digitalWrite(m8ax, LOW);
  totalparpadeosled += 4;
}

#define CUMPLE_DIA 10
#define CUMPLE_MES 3
#define CUMPLEM_DIA 10
#define CUMPLEM_MES 11

void cumpleLED()
{
  vTaskDelay(pdMS_TO_TICKS(600));
  digitalWrite(m8ax, LOW);
  const int ritmo[][2] = {{130, 140}, {130, 140}, {260, 140}, {520, 140}, {260, 240}, {900, 300}};
  for (int vez = 0; vez < 2; vez++)
  {
    for (int i = 0; i < 6; i++)
    {
      digitalWrite(m8ax, HIGH);
      vTaskDelay(pdMS_TO_TICKS(ritmo[i][0]));
      digitalWrite(m8ax, LOW);
      vTaskDelay(pdMS_TO_TICKS(ritmo[i][1]));
    }
    if (vez == 0)
      vTaskDelay(pdMS_TO_TICKS(700));
  }
  totalparpadeosled += 12;
}

void sincroLED()
{
  for (int i = 0; i < 50; i++)
  {
    digitalWrite(m8ax, HIGH);
    vTaskDelay(pdMS_TO_TICKS(25));
    digitalWrite(m8ax, LOW);
    vTaskDelay(pdMS_TO_TICKS(25));
    totalparpadeosled++;
  }
  enviados = data.completedShares;
}

void sincroLED2()
{
  for (int i = 0; i < 20; i++)
  {
    digitalWrite(m8ax, HIGH);
    vTaskDelay(pdMS_TO_TICKS(25));
    digitalWrite(m8ax, LOW);
    vTaskDelay(pdMS_TO_TICKS(25));
    totalparpadeosled++;
  }
}

void sincroLED3()
{
  for (int i = 0; i <= 20; i++)
  {
    if (i == 10)
    {
      vTaskDelay(pdMS_TO_TICKS(2000));
    }
    digitalWrite(m8ax, HIGH);
    vTaskDelay(pdMS_TO_TICKS(25));
    digitalWrite(m8ax, LOW);
    vTaskDelay(pdMS_TO_TICKS(25));
    totalparpadeosled++;
  }
}

double calcularKilometrosPorSegundo(double hashrateKH)
{
  const double caracteresPorHash = 64.0;
  const double anchoCaracterMm = 2.5;
  double hashrateHS = hashrateKH * 1000.0;
  double caracteresPorSegundo = hashrateHS * caracteresPorHash;
  double longitudMmPorSegundo = caracteresPorSegundo * anchoCaracterMm;
  double longitudKmPorSegundo = longitudMmPorSegundo / 1e6;
  return longitudKmPorSegundo;
}

String ABinario(int num)
{
  String binary = "";
  if (num == 0)
  {
    return "0";
  }
  while (num > 0)
  {
    binary = (num % 2 == 0 ? "0" : "1") + binary;
    num /= 2;
  }
  return binary;
}

String capitalizar(String palabra)
{
  if (palabra.length() > 0)
  {
    palabra[0] = toupper(palabra[0]);
  }
  return palabra;
}

String numeroAEscrito(int num, bool esDecimal = false)
{
  if (num < 0 || num > 9999)
    return "Número Fuera De Rango";
  String unidades[] = {"cero", "uno", "dos", "tres", "cuatro", "cinco", "seis", "siete", "ocho", "nueve"};
  String especiales[] = {"Diez", "Once", "Doce", "Trece", "Catorce", "Quince",
                         "Dieciséis", "Diecisiete", "Dieciocho", "Diecinueve"};
  String decenas[] = {"", "", "Veinte", "Treinta", "Cuarenta", "Cincuenta",
                      "Sesenta", "Setenta", "Ochenta", "Noventa"};
  String centenas[] = {"", "Ciento", "Doscientos", "Trescientos", "Cuatrocientos",
                       "Quinientos", "Seiscientos", "Setecientos", "Ochocientos", "Novecientos"};
  if (num == 100)
    return "Cien";
  if (num == 0)
    return "Cero";
  String resultado = "";
  if (esDecimal && num < 10)
  {
    resultado += "Cero ";
  }
  if (num >= 1000)
  {
    if (num / 1000 == 1)
    {
      resultado += "Mil";
    }
    else
    {
      resultado += capitalizar(unidades[num / 1000]) + " Mil";
    }
    num %= 1000;
    if (num > 0)
      resultado += " ";
  }
  if (num >= 100)
  {
    resultado += (num == 100) ? String("Cien") : capitalizar(centenas[num / 100]);
    num %= 100;
    if (num > 0)
      resultado += " ";
  }
  if (num >= 10 && num <= 19)
  {
    resultado += capitalizar(especiales[num - 10]);
  }
  else
  {
    if (num >= 20)
    {
      if (num == 20)
      {
        resultado += "Veinte";
      }
      else if (num < 30)
      {
        if (num % 10 == 2)
          resultado += "Veintidós";
        else if (num % 10 == 3)
          resultado += "Veintitrés";
        else if (num % 10 == 6)
          resultado += "Veintiséis";
        else
        {
          resultado += "Veinti";
          if (num % 10 > 0)
            resultado += unidades[num % 10];
        }
      }
      else
      {
        resultado += capitalizar(decenas[num / 10]);
        if (num % 10 > 0)
          resultado += " Y " + capitalizar(unidades[num % 10]);
      }
    }
    else if (num > 0)
    {
      resultado += capitalizar(unidades[num]);
    }
  }
  return resultado;
}

int obtenerDiasEnMes(int annio, int mes)
{
  if (mes == 2)
  {
    if ((annio % 4 == 0 && annio % 100 != 0) || (annio % 400 == 0))
    {
      return 29;
    }
    else
    {
      return 28;
    }
  }
  return (mes == 4 || mes == 6 || mes == 9 || mes == 11) ? 30 : 31;
}

int obtenerDiaSemanaInicio(int annio, int mes)
{
  if (mes < 3)
  {
    mes += 12;
    annio -= 1;
  }
  int k = annio % 100, j = annio / 100, dia = 1;
  int h = (dia + (13 * (mes + 1)) / 5 + k + (k / 4) + (j / 4) + (5 * j)) % 7;
  return (h + 5) % 7;
}

String generarCalendario(int annio, int mes)
{
  String calendario;
  const char *diasSemana[] = {"Lun", "Mar", "Mié", "Jue", "Vie", "Sáb", "Dom"};
  int diasEnMes = obtenerDiasEnMes(annio, mes);
  int diaInicio = obtenerDiaSemanaInicio(annio, mes);
  calendario += "\nM8AX - Calendario -> " + String(meses[mes - 1]) + " / " + String(annio) + "\n\n";
  for (int i = 0; i < 7; i++)
  {
    calendario += String(diasSemana[i]) + "     ";
  }
  calendario += "\n";
  for (int i = 0; i < diaInicio; i++)
  {
    calendario += "        ";
  }
  for (int dia = 1; dia <= diasEnMes; dia++)
  {
    char celda[9];
    snprintf(celda, sizeof(celda), "%-8d", dia);
    calendario += celda;
    diaInicio++;
    if (diaInicio == 7)
    {
      calendario += "\n";
      diaInicio = 0;
    }
  }
  calendario += (diaInicio != 0) ? "\n" : "";
  return calendario;
}

const char *convertirTiempoNoMinando(double segundosEntrada)
{
  uint32_t segundos;
  if (!(segundosEntrada > 0))
    segundos = 0;
  else if (segundosEntrada > 4294967000.0)
    segundos = 4294967000UL;
  else
    segundos = (uint32_t)segundosEntrada;
  uint32_t dias, horas, minutos, segs;
  dias = segundos / 86400;
  segundos %= 86400;
  horas = segundos / 3600;
  segundos %= 3600;
  minutos = segundos / 60;
  segs = segundos % 60;
  static char buffer[20];
  snprintf(buffer, sizeof(buffer), "%02lud %02luh %02lum %02lus", (unsigned long)dias, (unsigned long)horas, (unsigned long)minutos, (unsigned long)segs);
  return buffer;
}

#define CIFRAS_TIME_BUDGET_MS 2500
#define CIFRAS_MAX_STEPS (MAX_NUMBERS - 1)

struct CifraPaso
{
  int a;
  char op;
  int b;
  int r;
  int ia;
  int ib;
};

struct CifrasCtx
{
  int target;
  int bestVal;
  int bestDiff;
  int bestCount;
  CifraPaso best[CIFRAS_MAX_STEPS];
  CifraPaso cur[CIFRAS_MAX_STEPS];
  uint32_t nodes;
  uint32_t deadline;
  bool done;
};

static inline void cifras_candidate(CifrasCtx &c, int value, int steps)
{
  int diff = abs(value - c.target);
  if (diff < c.bestDiff)
  {
    c.bestDiff = diff;
    c.bestVal = value;
    c.bestCount = steps;
    for (int k = 0; k < steps; k++)
      c.best[k] = c.cur[k];
    if (diff == 0)
      c.done = true;
  }
}

static void cifras_search(CifrasCtx &c, const int *vals, const int *ids, int n, int depth)
{
  for (int i = 0; i < n - 1 && !c.done; i++)
  {
    bool dupI = false;
    for (int k = 0; k < i; k++)
      if (vals[k] == vals[i])
      {
        dupI = true;
        break;
      }
    if (dupI)
      continue;
    for (int j = i + 1; j < n && !c.done; j++)
    {
      bool dupJ = false;
      for (int k = i + 1; k < j; k++)
        if (vals[k] == vals[j])
        {
          dupJ = true;
          break;
        }
      if (dupJ)
        continue;
      int x = vals[i], y = vals[j];
      int ix = ids[i], iy = ids[j];
      if (x < y)
      {
        int t = x;
        x = y;
        y = t;
        t = ix;
        ix = iy;
        iy = t;
      }
      int rest[MAX_NUMBERS];
      int restId[MAX_NUMBERS];
      int m = 0;
      for (int k = 0; k < n; k++)
        if (k != i && k != j)
        {
          rest[m] = vals[k];
          restId[m] = ids[k];
          m++;
        }
      for (int o = 0; o < 4 && !c.done; o++)
      {
        int r;
        char op;
        switch (o)
        {
        case 0:
          if (x + y > 1000000000)
            continue;
          r = x + y;
          op = '+';
          break;
        case 1:
          if (x == y)
            continue;
          r = x - y;
          op = '-';
          break;
        case 2:
          if (x == 1 || y == 1 || (int64_t)x * y > 1000000000)
            continue;
          r = x * y;
          op = '*';
          break;
        default:
          if (y == 1 || x % y != 0)
            continue;
          r = x / y;
          op = '/';
          break;
        }
        if ((++c.nodes & 0x3FF) == 0)
        {
          if ((int32_t)(millis() - c.deadline) > 0)
          {
            c.done = true;
            return;
          }
          vTaskDelay(1);
        }
        c.cur[depth] = {x, op, y, r, ix, iy};
        cifras_candidate(c, r, depth + 1);
        if (c.done)
          return;
        if (m >= 1)
        {
          rest[m] = r;
          restId[m] = depth;
          cifras_search(c, rest, restId, m + 1, depth + 1);
        }
      }
    }
  }
}

void calculate_operations(int numbers[], int target, char *result)
{
  static CifrasCtx c;
  c.target = target;
  c.bestVal = numbers[0];
  c.bestDiff = abs(numbers[0] - target);
  c.bestCount = 0;
  c.nodes = 0;
  c.done = false;
  c.deadline = millis() + CIFRAS_TIME_BUDGET_MS;
  for (int i = 0; i < MAX_NUMBERS && c.bestDiff != 0; i++)
  {
    int d = abs(numbers[i] - target);
    if (d < c.bestDiff)
    {
      c.bestDiff = d;
      c.bestVal = numbers[i];
    }
  }
  if (c.bestDiff == 0)
    c.done = true;
  if (!c.done)
  {
    int ids0[MAX_NUMBERS];
    for (int k = 0; k < MAX_NUMBERS; k++)
      ids0[k] = -1;
    cifras_search(c, numbers, ids0, MAX_NUMBERS, 0);
  }

  bool usado[CIFRAS_MAX_STEPS];
  for (int k = 0; k < CIFRAS_MAX_STEPS; k++)
    usado[k] = false;
  if (c.bestCount > 0)
  {
    usado[c.bestCount - 1] = true;
    for (int k = c.bestCount - 1; k >= 0; k--)
    {
      if (!usado[k])
        continue;
      if (c.best[k].ia >= 0)
        usado[c.best[k].ia] = true;
      if (c.best[k].ib >= 0)
        usado[c.best[k].ib] = true;
    }
  }

  size_t len = 0;
  result[0] = '\0';
  if (c.bestCount == 0)
  {
    len = snprintf(result, MAX_RESULT_LENGTH, "Inicio - %d", c.bestVal);
  }
  else
  {
    bool primero = true;
    for (int k = 0; k < c.bestCount && len < MAX_RESULT_LENGTH - 60; k++)
    {
      if (!usado[k])
        continue;
      len += snprintf(result + len, MAX_RESULT_LENGTH - len, "%s(%d %c %d) = %d",
                      primero ? "" : " -> ", c.best[k].a, c.best[k].op, c.best[k].b, c.best[k].r);
      primero = false;
    }
  }
  snprintf(result + len, MAX_RESULT_LENGTH - len, "\n>>> M8AX - Resultado - %d", c.bestVal);

  bool exacto = (c.bestVal == target);
  if (exacto)
    aciertos++;
  else
    fallos++;
  totalci++;
  porcentaje = (static_cast<float>(aciertos) * 100) / totalci;
  char extra[64];
  if (exacto)
    snprintf(extra, sizeof(extra), ", ( EXACTO ) - ( AC %.2f%% )", porcentaje);
  else
    snprintf(extra, sizeof(extra), ", Dif. - ( %d ) - ( AC %.2f%% )", abs(c.bestVal - target), porcentaje);
  strncat(result, extra, MAX_RESULT_LENGTH - strlen(result) - 1);
}

void generate_random_numbers(int numbers[], int size, int min, int max)
{
  for (int i = 0; i < size; i++)
  {
    numbers[i] = min + (esp_random() % (max - min + 1));
  }
}

void convertirTiempo(const char *input, char *output)
{
  int dias = 0, horas = 0, minutos = 0, segundos = 0;
  sscanf(input, "%d %d:%d:%d", &dias, &horas, &minutos, &segundos);
  sprintf(output, "%02dd %02dh %02dm %02ds", dias, horas, minutos, segundos);
}

std::string obtenerDiaSemana(const std::string &fecha)
{
  static const char *diasem[] = {"Dom", "Lun", "Mar", "Mie", "Jue", "Vie", "Sab"};
  int dia = 1, mes = 1, anio = 1970;
  if (sscanf(fecha.c_str(), "%d/%d/%d", &dia, &mes, &anio) != 3)
    return "???";
  const int32_t dd = m8axDiasDesdeCivil(anio, mes, dia);
  int wd = (4 + dd) % 7;
  if (wd < 0)
    wd += 7;
  return diasem[wd];
}

void sincronizarTiempo()
{
  int nueva = obtenHoraPorIP(ipPublica);
  if (nueva != 1000)
  {
    if (abs(Settings.Timezone - nueva) <= 1 && Settings.Timezone != nueva)
    {
      Settings.Timezone = nueva;
      nvMem.saveConfig(&Settings);
      Serial.println(String("M8AX - Cambiando TimeZone... Actualmente Es UTC ") + (Settings.Timezone >= 0 ? "+" : "") + String(Settings.Timezone));
    }
  }
  zonilla = Settings.Timezone;
  int offset = Settings.Timezone * 3600;
  timeClient.setTimeOffset(3600 * Settings.Timezone);
  configTime(offset, 0, "pool.ntp.org", "time.nist.gov");
  Serial.println("M8AX - Esperando Sincronización Con NTP...");
  unsigned long inicioEspera = millis();
  while ((uint32_t)time(nullptr) < 100000UL && (uint32_t)timeClient.getEpochTime() < 1700000000UL)
  {
    if (millis() - inicioEspera > 30000)
    {
      Serial.println("\nM8AX - NTP No Responde, Se Reintentará Más Tarde...");
      return;
    }
    Serial.print(".");
    delay(200);
  }
  Serial.println("M8AX - Hora Sincronizada Correctamente...");
  if (cuenta <= 5)
  {
    sincroLED();
  }
}

const char *FactorizaM8AX(uint32_t number)
{
  char buffer[20];
  uint32_t factors[16];
  uint8_t exponents[16];
  uint8_t count = 0;
  if (number < 2)
  {
    strcpy(result, number == 0 ? "0 ( SIN FACTORES )" : "1 ( SIN FACTORES )");
    return result;
  }
  if (number % 2 == 0)
  {
    factors[count] = 2;
    exponents[count] = 0;
    while (number % 2 == 0)
    {
      number >>= 1;
      exponents[count]++;
    }
    count++;
  }
  uint32_t sqrt_num = sqrt(number);
  for (uint32_t divisor = 3; divisor <= sqrt_num; divisor += 2)
  {
    if (number % divisor == 0)
    {
      factors[count] = divisor;
      exponents[count] = 0;
      while (number % divisor == 0)
      {
        number /= divisor;
        exponents[count]++;
      }
      count++;
      sqrt_num = sqrt(number);
    }
  }
  if (number > 1)
  {
    factors[count] = number;
    exponents[count] = 1;
    count++;
  }
  result[0] = '\0';
  for (uint8_t i = 0; i < count; i++)
  {
    if (i > 0)
    {
      strcat(result, " * ");
    }
    if (exponents[i] == 1)
    {
      sprintf(buffer, "%u", factors[i]);
    }
    else
    {
      sprintf(buffer, "%ue%u", factors[i], exponents[i]);
    }
    strcat(result, buffer);
  }
  if (count == 1 && exponents[0] == 1)
  {
    strcat(result, " ( PRIMO )");
  }
  return result;
}

String convertirARomanos(int num)
{
  if (num == 0)
  {
    return "CERO";
  }
  String result = "";
  int values[] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
  String romans[] = {"M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX", "V", "IV", "I"};
  for (int i = 0; i < 13; i++)
  {
    while (num >= values[i])
    {
      result += romans[i];
      num -= values[i];
    }
  }
  return result;
}

static inline size_t tgCodifica(uint8_t c, char *o)
{
  static const char hexd[] = "0123456789ABCDEF";
  if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '-' || c == '_' || c == '.' || c == '~')
  {
    o[0] = (char)c;
    return 1;
  }
  if (c == ' ')
  {
    o[0] = '+';
    return 1;
  }
  o[0] = '%';
  o[1] = hexd[c >> 4];
  o[2] = hexd[c & 15];
  return 3;
}

bool enviarMensajeATelegram(String &mensaje)
{
  bool ok = false;
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("M8AX - Reconectando WiFi...");
    WiFi.disconnect();
    WiFi.reconnect();
    delay(5000);
    if (WiFi.status() != WL_CONNECTED)
    {
      Serial.println("M8AX - No Se Pudo Reconectar WiFi...");
      sincroLED3();
      return false;
    }
  }

  const char *m = mensaje.c_str();
  const size_t n = mensaje.length();
  const String cab = "chat_id=" + CHAT_ID + "&text=";
  char t[3];
  size_t largo = cab.length();
  for (size_t i = 0; i < n; i++)
    largo += tgCodifica((uint8_t)m[i], t);
  String head = "POST /bot" + BOT_TOKEN + "/sendMessage HTTP/1.1\r\nHost: api.telegram.org\r\nContent-Type: application/x-www-form-urlencoded\r\nContent-Length: " + String((unsigned)largo) + "\r\nConnection: close\r\n\r\n";
  const size_t total = head.length() + largo;

  WiFiClientSecure client;
  client.setInsecure();
  Serial.println("M8AX - Enviando Mensaje A Telegram...");
  if (client.connect("api.telegram.org", 443))
  {
    uint8_t *pet = (uint8_t *)malloc(total);
    if (!pet)
    {
      Serial.printf("M8AX - Telegram: No Hay RAM Para El Mensaje ( %u Bytes )\n", (unsigned)total);
      client.stop();
      sincroLED3();
      return false;
    }
    size_t p = head.length();
    memcpy(pet, head.c_str(), p);
    head = "";
    memcpy(pet + p, cab.c_str(), cab.length());
    p += cab.length();
    for (size_t i = 0; i < n; i++)
      p += tgCodifica((uint8_t)m[i], (char *)pet + p);
    mensaje = "", mensaje.reserve(0);

    bool fallo = client.write(pet, p) != p;
    free(pet);
    unsigned long t0 = millis();
    while (!client.available() && client.connected() && millis() - t0 < 12000)
    {
      vTaskDelay(pdMS_TO_TICKS(10));
    }
    String estado = client.readStringUntil('\n');
    bool sinRespuesta = !fallo && estado.length() == 0;
    bool acepto = !fallo && estado.indexOf(" 200") > 0;
    String resto;
    if (!acepto && !sinRespuesta)
    {
      unsigned long t1 = millis();
      while ((client.available() || client.connected()) && millis() - t1 < 1500 && resto.length() < 600)
      {
        while (client.available() && resto.length() < 600)
          resto += (char)client.read();
        vTaskDelay(pdMS_TO_TICKS(5));
      }
    }
    client.stop();
    if (acepto)
    {
      Serial.println("M8AX - Mensaje Enviado A Telegram...");
      sumatele += 1;
      ok = true;
      sincroLED2();
    }
    else if (sinRespuesta)
    {
      Serial.println("M8AX - Mensaje Enviado A Telegram ( Sin Confirmación A Tiempo )...");
      sumatele += 1;
      ok = true;
      sincroLED2();
    }
    else
    {
      estado.trim();
      if (fallo)
        Serial.println("M8AX - Se Cortó La Conexión Mientras Se Enviaba El Mensaje...");
      Serial.println("M8AX - Telegram No Lo Aceptó - Respuesta: [" + estado + "]");
      if (resto.length())
        Serial.println("M8AX - Detalle: " + resto);
      sincroLED3();
    }
  }
  else
  {
    mensaje = "", mensaje.reserve(0);
    Serial.println("M8AX - Error De Conexión, Mensaje A Telegram Falló...");
    client.stop();
    sincroLED3();
  }
  return ok;
}

bool recopilaTelegram()
{
  int horas, minutos, segundos, dia, mes, anio;
  int indice = esp_random() % 6;
  const uint32_t epochLoc = m8axEpochLocal();
  struct tm timeinfo;
  m8axGmtime(epochLoc, &timeinfo);
  horas = timeinfo.tm_hour;
  minutos = timeinfo.tm_min;
  segundos = timeinfo.tm_sec;
  dia = timeinfo.tm_mday;
  mes = timeinfo.tm_mon + 1;
  anio = timeinfo.tm_year + 1900;
  tiempoTranscurrido = msDesdeArranque() - tiempoInicio;
  char horaFormateada[9];
  char fechaFormateada[11];
  sprintf(horaFormateada, "%02d:%02d:%02d", horas, minutos, segundos);
  sprintf(fechaFormateada, "%02d/%02d/%04d", dia, mes, anio);
  uint8_t mac[6];
  WiFi.macAddress(mac);
  char u4digits[5];
  sprintf(u4digits, "%02X%02X", mac[4], mac[5]);
  std::string quediase = obtenerDiaSemana(std::string(fechaFormateada));
  String cadenaEnvio;
  cadenaEnvio.reserve(6000);
  cadenaEnvio = "";
  cadenaEnvio = F("--------------------------------------------------------------------------------------------------\n");
  cadenaEnvio += "--------------------- M8AX - PLACA-WROOM-ESP32D-" + String(u4digits) + " DATOS DE MINERÍA - M8AX ---------------------\n";
  cadenaEnvio += "--------------------- " + String(fechaFormateada) + " " + quediase.c_str() + " - " + horaFormateada + " - % Luna Visible - " + String(porcentajeTexto) + " ----------------------\n";
  cadenaEnvio += F("--------------------------------------------------------------------------------------------------\n");
  quediase.clear();
  quediase.shrink_to_fit();
  String numdesemana = convertirARomanos(numSemana(epochLoc));
  if (sumatele <= 3999)
  {
    cadenaEnvio += "Mensaje Número - " + convertirARomanos(sumatele) + " | Semana Del Año Número - " + numdesemana + "\n";
  }
  else
  {
    cadenaEnvio += "Mensaje Número - " + String(sumatele) + " | Semana Del Año Número - " + numdesemana + "\n";
  }
  cadenaEnvio += "F.C.FW - " + String(__DATE__) + " A Las " + String(__TIME__) + " | Hace - " + String(convertirTiempoNoMinando(segundosDesdeCompilacion())).c_str() + "\n";
  cadenaEnvio += Tresultado.first + ", " + Tresultado.second + " | " + salidaypuesta.c_str() + " | UTC " + ((zonilla >= 0) ? "+" : "") + String(zonilla) + "\n";
  String horaFinal = horaEnIngles(horas, minutos, segundos);
  cadenaEnvio += "Hora En Inglés - " + horaFinal + "\n";
  horaFinal = "";
  horaFinal.reserve(0);
  numdesemana.reserve(0);
  cadenaEnvio += "Señal WiFi ( RSSI ) -> " + String(WiFi.RSSI()) + " dBm -> ( " + evaluarRSSI(String(WiFi.RSSI())) + " ) -> ";
  cadenaEnvio += "Canal WiFi - " + String(WiFi.channel()) + "\n";
  char *hostname = strdup(WiFi.getHostname() ? WiFi.getHostname() : "SIN NOMBRE");
  cadenaEnvio += String("HostName - ") + strupr(hostname) + "\n";
  free(hostname);
  cadenaEnvio += String("Dir.MAC - ") + WiFi.macAddress().c_str() + "\n";
  cadenaEnvio += String("IP Pública - ") + ipPublica + "\n";
  cadenaEnvio += String("IP Local - ") + WiFi.localIP().toString() + "\n";
  float Gops = ((data.currentHashRate.toFloat() * 1000) * 5300) / 1e9;
  char tbuffer[10];
  dtostrf(Gops, 8, 6, tbuffer);
  cadenaEnvio += "Modelo Del Chip - " + String(ESP.getChipModel()) + ", " + String(ESP.getCpuFreqMHz()) + " Mhz, " + String(ESP.getChipCores()) + " Núcleos, ( " + String(tbuffer) + " RT.GOPS )\n";
  if (tiempoTranscurrido > 0)
  {
    parpadeosPorSegundo = (double)totalparpadeosled / ((double)tiempoTranscurrido / 1000.0);
  }
  cadenaEnvio += "M.RAM Libre - " + String(ESP.getFreeHeap()) + " Bytes\n";
  cadenaEnvio += "Parpadeos Del Led - " + String(totalparpadeosled) + " | Media De Parpadeos/s - " + String(parpadeosPorSegundo, 4) + "\n";
  cadenaEnvio += "Precio De BTC - " + String(precioDeBTC, 2) + " USD | En 2H -> " + subebaja + " | Ayer -> " + subebaja2 + "\n";
  char output[50];
  convertirTiempo(data.timeMining.c_str(), output);
  cadenaEnvio += "Tiempo Minando - " + String(output) + "\n";
  cadenaEnvio += "Tiempo No Minando - ";
  cadenaEnvio += (String(convertirTiempoNoMinando(nominando)).c_str());
  String valor = data.currentHashRate;
  cadenaEnvio += "\nHR Actual - " + valor + " KH/s ( MAX - " + String(maxkh) + " | MIN - " + String(minkh) + " )\n";
  cadenaEnvio += "Barra De Velocidad KH/s - " + generarBarraHash(valor.toFloat()) + "\n";
  int parteEntera = valor.substring(0, valor.indexOf(".")).toInt();
  int parteDecimal = valor.substring(valor.indexOf(".") + 1).toInt();
  if (valor.indexOf(".") >= 0 && valor.length() - valor.indexOf(".") - 1 == 1)
    parteDecimal *= 10;
  cadenaEnvio += "HR Escrito - " + numeroAEscrito(parteEntera, false) + " Con " + numeroAEscrito(parteDecimal, true) + " KH/s\n";
  cadenaEnvio += "HR Binario - " + ABinario(parteEntera) + " Con " + ABinario(parteDecimal) + " KH/s\n";
  cadenaEnvio += "HR Hex - " + String(parteEntera, HEX) + " Con " + String(parteDecimal, HEX) + " KH/s\n";
  cadenaEnvio += "HR Romano - " + convertirARomanos(parteEntera) + " Con " + convertirARomanos(parteDecimal) + " KH/s\n";
  float hrgfloat = data.currentHashRate.toFloat() / 1000000.0;
  float hrtfloat = data.currentHashRate.toFloat() / 1000000000.0;
  float hrpfloat = data.currentHashRate.toFloat() / 1000000000000.0;
  float semanagh = hrgfloat * 60 * 60 * 24 * 7;
  float semanath = hrtfloat * 60 * 60 * 24 * 7;
  float semanaph = hrpfloat * 60 * 60 * 24 * 7;
  cadenaEnvio += "+/- GH/SEM - " + String(semanagh, 2) + " GH/Semana | +/- TH/SEM - " + String(semanath, 2) + " TH/Semana | +/- PH/SEM - " + String(semanaph, 6) + " PH/Semana\n";
  uint8_t entrada[valor.length() + 1];
  memcpy(entrada, valor.c_str(), valor.length() + 1);
  uint8_t salida[32];
  mbedtls_sha256_context ctx;
  mbedtls_sha256_init(&ctx);
  mbedtls_sha256_starts(&ctx, 0);
  mbedtls_sha256_update(&ctx, entrada, sizeof(entrada) - 1);
  mbedtls_sha256_finish(&ctx, salida);
  char sha256String[65];
  for (int i = 0; i < 32; i++)
  {
    sprintf(&sha256String[i * 2], "%02x", salida[i]);
  }
  cadenaEnvio += "HR SHA-256 - " + String(sha256String) + " KH/s";
  mbedtls_sha256_free(&ctx);
  if (valor.toFloat() > 0)
  {
    cadenaEnvio += "\nSi Cada Hash (64 Caracteres), Se Escribiera En Línea Recta Con\n";
    cadenaEnvio += "Tamaño De Letra De Libro, Tu Minero Generaría Texto A - " + String(calcularKilometrosPorSegundo(valor.toFloat())) + " Km/s\n";
    float tiempoLunaSegundos = distanciaLuna / calcularKilometrosPorSegundo(valor.toFloat());
    float tiempoSolSegundos = distanciaSol / calcularKilometrosPorSegundo(valor.toFloat());
    float tiempoDiaSolSegundos = distanciadiamsol / calcularKilometrosPorSegundo(valor.toFloat());
    float tiemporecorrerluna = circumluna / calcularKilometrosPorSegundo(valor.toFloat());
    float litrostotales = ((valor.toFloat() * 1000) * 64) * GOTAAGUA;
    float kmandando = valor.toFloat() * pasoskm;
    float quijoteseg = (valor.toFloat() * 1000 * 64) / 2034611.0;
    float mbteseg = calcularMbPorSegundo(valor.toFloat());
    float tbdia = mbteseg * 86400 / 1024.0 / 1024.0;
    cadenaEnvio += "A La Luna Llegaríamos En - ";
    cadenaEnvio += (String(convertirTiempoNoMinando(tiempoLunaSegundos)).c_str());
    cadenaEnvio += "\nRecorreríamos La Circunferencia De La Luna En - ";
    cadenaEnvio += (String(convertirTiempoNoMinando(tiemporecorrerluna)).c_str());
    cadenaEnvio += "\nAl Sol Llegaríamos En - ";
    cadenaEnvio += (String(convertirTiempoNoMinando(tiempoSolSegundos)).c_str());
    cadenaEnvio += "\nRecorreríamos El Diámetro Del Sol En - ";
    cadenaEnvio += (String(convertirTiempoNoMinando(tiempoDiaSolSegundos)).c_str());
    cadenaEnvio += "\nSi Cada Carácter De Un Hash, Fuera Una Gota De Agua - ";
    cadenaEnvio += String(litrostotales) + " Litros/s";
    cadenaEnvio += "\nLlenaríamos Una Piscina Olímpica En - ";
    cadenaEnvio += (String(convertirTiempoNoMinando(2500000.0 / litrostotales)).c_str());
    cadenaEnvio += "\nSi Cada KH/s, Fuera Un Paso, Andarías A - ";
    cadenaEnvio += String(kmandando, 5) + " Km/s | " + String(kmandando * 3600.0, 5) + " Km/h";
    cadenaEnvio += "\nLibros Del Quijote Escritos - ";
    cadenaEnvio += String(quijoteseg, 2) + " QJS/s";
    cadenaEnvio += "\nSi Grabamos Hashes En TxT, La Velocidad Sería - ";
    cadenaEnvio += String(mbteseg, 2) + " MB/s - " + String(tbdia, 2) + " TB/Día";
  }
  eficiencia = data.currentHashRate.toFloat() / consumo;
  float eficiencia_redondeada = round(eficiencia * 1000) / 1000;
  float tempRange = maxtemp - mintemp;
  costo_mensual = consumo * (24 * 30 / 1000.0f) * 0.15;
  cadenaEnvio += "\nEficiencia Energética - ≈ " + String(eficiencia_redondeada, 3) + " KH/s/W - " + String(consumo) + "W - Al Mes - " + String(costo_mensual, 4) + "€\n";
  cadenaEnvio += "Temperatura De CPU - " + data.temp + "° ( MAX - " + String(maxtemp) + "° | MIN - " + String(mintemp) + "° | RANGO - " + String((int)tempRange) + "° - " + interpretarRangoTemperatura(tempRange) + " | TMP>75° - " + String(alertatemp) + " Veces )\n";
  cadenaEnvio += obtenerEstadoTemperatura(data.temp.toInt());
  cadenaEnvio += "Tiempo De CPU A Más De 75° - ";
  cadenaEnvio += (String(convertirTiempoNoMinando(alertatemp)).c_str());
  cadenaEnvio += "\nPlantillas De Bloque - " + data.templates + "\n";
  cadenaEnvio += "Sha. 32 Bit/Env. Al Pool - " + data.completedShares + "/" + String((unsigned)sharesEnviados) + "\n";
  cadenaEnvio += "Sha. Rech. - " + String((unsigned)sharesRejected) + " - " + String(sharesEnviados ? 100.0 * sharesRejected / sharesEnviados : 0.0, 2) + "%\n";
  cadenaEnvio += "Mejor Dif. Alcanzada - " + data.bestDiff + "\n";
  cadenaEnvio += "Cómputo Total - " + String(atof(data.totalKHashes.c_str()), 0) + " KH - ( " + String(atof(data.totalKHashes.c_str()) / 1e3, 3) + " MH | " + String(atof(data.totalKHashes.c_str()) / 1e6, 3) + " GH | " + String(atof(data.totalKHashes.c_str()) / 1e9, 3) + " TH )\n";
  cadenaEnvio += "Pool De Minería - " + Settings.PoolAddress + "\n";
  cadenaEnvio += "Puerto Del Pool - " + String(Settings.PoolPort) + "\n";
  cadenaEnvio += "Tu Wallet De BTC - " + String(Settings.BtcWallet) + "\n";
  cadenaEnvio += urlsm8ax[indice];
  cadenaEnvio += F("\n--------------------------------------------------------------------------------------------------\n");
  if (data.valids.toInt() > 0)
  {
    cadenaEnvio += "||| ¡ BLOQUE MINADO ! ¡ A COBRAR ! :) |||\n";
  }
  else
  {
    cadenaEnvio += "||| ¡ SIN PASTA, SIN GLORIA ! ¡ A SEGUIR CON LA HISTORIA ! |||\n";
  }
  cadenaEnvio += F("--------------------------------------------------------------------------------------------------\n");
  cadenaEnvio += F("----------------------------------- M8AX - DATOS NERD - M8AX -------------------------------------\n");
  cadenaEnvio += F("--------------------------------------------------------------------------------------------------\n");
  rndnumero = esp_random();
  cadenaEnvio += "Factorización De Número - 1 - " + String(rndnumero) + " -> " + FactorizaM8AX(rndnumero) + "\n";
  rndnumero = esp_random();
  cadenaEnvio += "Factorización De Número - 2 - " + String(rndnumero) + " -> " + FactorizaM8AX(rndnumero) + "\n";
  cadenaEnvio += F("--------------------------------------------------------------------------------------------------\n");
  int numeritos[6];
  int destino = 1 + (esp_random() % 1000);
  generate_random_numbers(numeritos, 6, 1, 100);
  calculate_operations(numeritos, destino, result);
  cadenaEnvio += ("Juego De Cifras Número - " + String(totalci) + " - ( 1 Cada 30s )\n");
  cadenaEnvio += ("Aciertos - " + String(aciertos) + " | Fallos - " + String(fallos) + "\n");
  cadenaEnvio += ("Números - ");
  for (int i = 0; i < 6; i++)
  {
    cadenaEnvio += (numeritos[i]);
    cadenaEnvio += (" ");
  }
  cadenaEnvio += ("\nObjetivo - " + String(destino) + "\n");
  String resultadoStr = String(result);
  memset(result, 0, sizeof(result));
  resultadoStr.replace(">>> M8AX - ", "");
  cadenaEnvio += (String(resultadoStr) + "\n");
  cadenaEnvio += "--------------------------------------------------------------------------------------------------\n                                       By M8AX Corp. " + convertirARomanos(anio);
  cadenaEnvio += F("\n--------------------------------------------------------------------------------------------------");
  unsigned int nch = 0;
  for (unsigned int i = 0; i < cadenaEnvio.length(); i++)
    if (((uint8_t)cadenaEnvio[i] & 0xC0) != 0x80)
      nch++;
  Serial.println("M8AX - Longitud Mensaje: " + String(nch) + " Caracteres");
  if (nch > 4080)
  {
    cadenaEnvio.replace("--------------------------------------------------------------------------------------------------", "----------------------------------------------------------------------");
    Serial.println("M8AX - Mensaje Recortado, Era Demasiado Largo");
  }
  bool enviado = enviarMensajeATelegram(cadenaEnvio);
  resultadoStr = "";
  resultadoStr.reserve(0), cadenaEnvio = "", cadenaEnvio.reserve(0), valor = "", valor.reserve(0);
  return enviado;
}

static int m8axValidosPrev = -1;
static bool m8axFiestaBloque = false;

void noDisplay_NoScreen(unsigned long mElapsed)
{
  data = getMiningData(mElapsed);
  int horas, minutos, segundos, dia, mes, anio, diaSemana;
  int temperatura = data.temp.toInt();
  int ganador = data.valids.toInt();
  if (m8axValidosPrev >= 0 && ganador > m8axValidosPrev)
    m8axFiestaBloque = true;
  m8axValidosPrev = ganador;
  float hhashrate = data.currentHashRate.toFloat();
  moonData_t moon;
  const uint32_t epochLoc = m8axEpochLocal();
  epochTime = epochLoc - (uint32_t)(3600L * Settings.Timezone);
  struct tm timeinfo;
  m8axGmtime(epochLoc, &timeinfo);
  moon = m8axFaseLuna(epochTime);
  double porcentajeIluminado = moon.percentLit * 100;
  snprintf(porcentajeTexto, sizeof(porcentajeTexto), "%07.3f%%", porcentajeIluminado);
  horas = timeinfo.tm_hour;
  minutos = timeinfo.tm_min;
  segundos = timeinfo.tm_sec;
  diaSemana = timeinfo.tm_wday;
  dia = timeinfo.tm_mday;
  mes = timeinfo.tm_mon + 1;
  anio = timeinfo.tm_year + 1900;
  cuenta++;
  if (cuenta == 5)
  {
    ipPublica = getPublicIP();
    vTaskDelay(pdMS_TO_TICKS(250));
    sincronizarTiempo();
    vTaskDelay(pdMS_TO_TICKS(250));
    epochTime = m8axEpochUTC();
    startTime = epochTime;
    precioDeBTC = getPrecioBTC();
    vTaskDelay(pdMS_TO_TICKS(250));
    Tresultado = obtenerCiudadYTemperatura(ipPublica);
    if (precioDeBTC > 0)
    {
      anterBTC = precioDeBTC;
      anterBTC2 = precioDeBTC;
    }
    zonilla = Settings.Timezone;
    BOT_TOKEN = Settings.botTelegram;
    CHAT_ID = Settings.ChanelIDTelegram;
    enviados = data.completedShares;
  }
  cambioDeDia = (cambioDeDia == 0 && cuenta == 7) ? dia : cambioDeDia;
  if (cuenta > 25)
  {
    if (hhashrate > maxkh)
    {
      maxkh = hhashrate;
    }
    if (hhashrate < minkh)
    {
      minkh = hhashrate;
    }
    if (temperatura > maxtemp)
    {
      maxtemp = temperatura;
    }
    if (temperatura < mintemp)
    {
      mintemp = temperatura;
    }
  }
  if (!m8axFiestaBloque)
  {
    if (hhashrate > 0)
    {
      if (temperatura > 75 && temperatura <= 80)
      {
        digitalWrite(m8ax, HIGH);
        vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 1000 : 1000));
        digitalWrite(m8ax, LOW);
        totalparpadeosled++;
      }
      else
      {
        if (hhashrate > 900)
        {
          if (horas >= 20 || horas < 8)
          {
            if (diaSemana >= 1 && diaSemana <= 4)
            {
              digitalWrite(m8ax, HIGH);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 1 : 2));
              digitalWrite(m8ax, LOW);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 200 : 100));
              digitalWrite(m8ax, HIGH);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 1 : 2));
              digitalWrite(m8ax, LOW);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 200 : 100));
              totalparpadeosled += 2;
            }
            else
            {
              digitalWrite(m8ax, HIGH);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 1 : 2));
              digitalWrite(m8ax, LOW);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 200 : 100));
              digitalWrite(m8ax, HIGH);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 1 : 2));
              digitalWrite(m8ax, LOW);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 200 : 100));
              digitalWrite(m8ax, HIGH);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 1 : 2));
              digitalWrite(m8ax, LOW);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 200 : 100));
              totalparpadeosled += 3;
            }
          }
          else
          {
            if (diaSemana >= 1 && diaSemana <= 4)
            {
              digitalWrite(m8ax, HIGH);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 25 : 50));
              digitalWrite(m8ax, LOW);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 200 : 100));
              digitalWrite(m8ax, HIGH);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 25 : 50));
              digitalWrite(m8ax, LOW);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 200 : 100));
              totalparpadeosled += 2;
            }
            else
            {
              digitalWrite(m8ax, HIGH);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 30 : 50));
              digitalWrite(m8ax, LOW);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 200 : 100));
              digitalWrite(m8ax, HIGH);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 30 : 50));
              digitalWrite(m8ax, LOW);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 200 : 100));
              digitalWrite(m8ax, HIGH);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 30 : 50));
              digitalWrite(m8ax, LOW);
              vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 200 : 100));
              totalparpadeosled += 3;
            }
          }
        }
        else
        {
          digitalWrite(m8ax, HIGH);
          vTaskDelay(pdMS_TO_TICKS((cuenta % 2 == 0) ? 25 : 125));
          digitalWrite(m8ax, LOW);
          totalparpadeosled++;
        }
      }
    }
    else
    {
      digitalWrite(m8ax, LOW);
      nominando++;
      Serial.printf(">>> M8AX - La CPU, No Ha Minado Por - %s\n", String(convertirTiempoNoMinando(nominando)).c_str());
    }
  }
  if (m8axFiestaBloque)
  {
    if (cuenta % 5 == 0)
    {
      Serial.println("\n>>> M8AX - ERES MILLONARIO - M8AX\n");
    }
    fiestaLED();
  }
  if (dia == CUMPLE_DIA && mes == CUMPLE_MES && horas >= 8 && horas < 20 && !m8axFiestaBloque && hhashrate > 0 && cuenta % 20 == 0)
  {
    Serial.println(">>> M8AX - ¡ FELIZ CUMPLEAÑOS M8AX !");
    cumpleLED();
  }
  if (dia == CUMPLEM_DIA && mes == CUMPLEM_MES && horas >= 8 && horas < 20 && !m8axFiestaBloque && hhashrate > 0 && cuenta % 20 == 0)
  {
    Serial.println(">>> M8AX - ¡ FELIZ CUMPLEAÑOS MAMÁ !");
    cumpleLED();
  }
  if (cuenta == 15)
  {
    sincronizarTiempo();
    if (startTime < 100000UL && m8axEpochUTC() > 100000UL)
      startTime = m8axEpochUTC();
  }
  if (cuenta % 30 == 0)
  {
    uint8_t mac[6];
    WiFi.macAddress(mac);
    char u4digits[5];
    sprintf(u4digits, "%02X%02X", mac[4], mac[5]);
    char horaFormateada[9];
    char fechaFormateada[11];
    sprintf(horaFormateada, "%02d:%02d:%02d", horas, minutos, segundos);
    sprintf(fechaFormateada, "%02d/%02d/%04d", dia, mes, anio);
    std::string quediase = obtenerDiaSemana(std::string(fechaFormateada));
    eficiencia = data.currentHashRate.toFloat() / consumo;
    costo_mensual = consumo * (24 * 30 / 1000.0f) * 0.15;
    float eficiencia_redondeada = round(eficiencia * 1000) / 1000;
    String numdesemana = convertirARomanos(numSemana(epochLoc));
    tiempoTranscurrido = msDesdeArranque() - tiempoInicio;
    if (cuenta % 1800 == 0)
    {
      Tresultado.first = "";
      Tresultado.second = "";
      salidaypuesta.clear();
      salidaypuesta.reserve(0);
      Tresultado.first.reserve(0);
      Tresultado.second.reserve(0);
      Tresultado = obtenerCiudadYTemperatura(ipPublica);
    }
    Serial.print("\n--------------------------------------------------------------------------------------------------------------");
    Serial.printf("\n>>> M8AX - Datos Serial Número - %s | PLACA-WROOM-ESP32D-%s\n", String(sumacalen + 1).c_str(), String(u4digits).c_str());
    Serial.printf(">>> M8AX - F.C.FW - %s A Las %s | Hace %s\n", __DATE__, __TIME__, String(convertirTiempoNoMinando(segundosDesdeCompilacion())).c_str());
    Serial.printf(">>> M8AX - Fecha - %s %s | Hora - %s | Semana Del Año Número - %s | %% Luna Visible - %s\n", fechaFormateada, quediase.c_str(), horaFormateada, numdesemana.c_str(), porcentajeTexto);
    Serial.printf(">>> M8AX - %s, %s | %s | UTC %s%d\n", Tresultado.first.c_str(), Tresultado.second.c_str(), salidaypuesta.c_str(), (zonilla >= 0) ? "+" : "", zonilla);
    String horaFinal = horaEnIngles(horas, minutos, segundos);
    Serial.printf(">>> M8AX - Hora En Inglés - %s\n", horaFinal.c_str());
    horaFinal = "", horaFinal.reserve(0);
    Serial.printf(">>> M8AX - Señal WiFi ( RSSI ) -> %d dBm -> ( %s ) -> Canal WiFi - %s\n", WiFi.RSSI(), String(evaluarRSSI(String(WiFi.RSSI()))).c_str(), String(WiFi.channel()).c_str());
    quediase.clear(), quediase.shrink_to_fit();
    char *hostname = strdup(WiFi.getHostname() ? WiFi.getHostname() : "SIN NOMBRE");
    Serial.printf(">>> M8AX - HostName - %s\n", strupr(hostname));
    free(hostname);
    Serial.printf(">>> M8AX - Dir.MAC - %s\n", WiFi.macAddress().c_str());
    Serial.printf(">>> M8AX - IP Pública - %s\n", ipPublica.c_str());
    Serial.printf(">>> M8AX - IP Local - %s\n", WiFi.localIP().toString().c_str());
    float Gops = ((data.currentHashRate.toFloat() * 1000) * 5300) / 1e9;
    char tbuffer[10];
    dtostrf(Gops, 8, 6, tbuffer);
    Serial.printf(">>> M8AX - Modelo Del Chip - %s, %d MHz, %d Núcleos, ( %s RT.GOPS )\n", ESP.getChipModel(), ESP.getCpuFreqMHz(), ESP.getChipCores(), tbuffer);
    if (tiempoTranscurrido > 0)
    {
      parpadeosPorSegundo = (double)totalparpadeosled / ((double)tiempoTranscurrido / 1000.0);
    }
    Serial.printf(">>> M8AX - M.RAM Libre - %d Bytes | Parpadeos Del Led - %u | Media De Parpadeos/s - %.4f\n", ESP.getFreeHeap(), totalparpadeosled, parpadeosPorSegundo);
    Serial.printf(">>> M8AX - Precio De BTC - %.2f USD | En 2H -> %s | Ayer -> %s\n", precioDeBTC, subebaja.c_str(), subebaja2.c_str());
    Serial.printf(">>> M8AX - Bloques Válidos - %s\n", data.valids.c_str());
    Serial.printf(">>> M8AX - Plantillas De Bloques - %s\n", data.templates.c_str());
    Serial.printf(">>> M8AX - Mejor Dificultad Alcanzada - %s\n", data.bestDiff.c_str());
    Serial.printf(">>> M8AX - Shares 32 Bit/Enviados A La Pool - %s/%u\n", data.completedShares.c_str(), (unsigned)sharesEnviados);
    Serial.printf(">>> M8AX - Shares Rechazados - %u - %.2f%%\n", (unsigned)sharesRejected, sharesEnviados ? 100.0 * sharesRejected / sharesEnviados : 0.0);
    Serial.printf(">>> M8AX - HashRate - %s KH/s\n", String(hhashrate).c_str());
    Serial.printf(">>> M8AX - Barra De Velocidad KH/s - %s\n", generarBarraHash(hhashrate).c_str());
    String valor = String(hhashrate);
    int parteEntera = valor.substring(0, valor.indexOf(".")).toInt();
    int parteDecimal = valor.substring(valor.indexOf(".") + 1).toInt();
    Serial.printf(">>> M8AX - HR Escrito - %s Con %s KH/s\n", numeroAEscrito(parteEntera, false).c_str(), numeroAEscrito(parteDecimal, true).c_str());
    Serial.printf(">>> M8AX - HR Binario - %s Con %s KH/s\n", ABinario(parteEntera).c_str(), ABinario(parteDecimal).c_str());
    Serial.printf(">>> M8AX - HR Hex - %s Con %s KH/s\n", String(parteEntera, HEX).c_str(), String(parteDecimal, HEX).c_str());
    Serial.printf(">>> M8AX - HR Romano - %s Con %s KH/s\n", convertirARomanos(parteEntera).c_str(), convertirARomanos(parteDecimal).c_str());
    float hrgfloat = data.currentHashRate.toFloat() / 1000000.0;
    float hrtfloat = data.currentHashRate.toFloat() / 1000000000.0;
    float hrpfloat = data.currentHashRate.toFloat() / 1000000000000.0;
    float semanagh = hrgfloat * 60 * 60 * 24 * 7;
    float semanath = hrtfloat * 60 * 60 * 24 * 7;
    float semanaph = hrpfloat * 60 * 60 * 24 * 7;
    Serial.printf(">>> M8AX - +/- GH/SEM - %s GH/Semana | +/- TH/SEM - %s TH/Semana | +/- PH/SEM - %s PH/Semana\n", String(semanagh, 2).c_str(), String(semanath, 2).c_str(), String(semanaph, 6).c_str());
    uint8_t entrada[valor.length() + 1];
    memcpy(entrada, valor.c_str(), valor.length() + 1);
    uint8_t salida[32];
    mbedtls_sha256_context ctx;
    mbedtls_sha256_init(&ctx);
    mbedtls_sha256_starts(&ctx, 0);
    mbedtls_sha256_update(&ctx, entrada, sizeof(entrada) - 1);
    mbedtls_sha256_finish(&ctx, salida);
    char sha256String[65];
    for (int i = 0; i < 32; i++)
    {
      sprintf(&sha256String[i * 2], "%02x", salida[i]);
    }
    Serial.printf(">>> M8AX - HR SHA-256 - %s KH/s\n", String(sha256String).c_str());
    mbedtls_sha256_free(&ctx);
    Serial.printf(">>> M8AX - Max HashRate - %s KH/s\n", String(maxkh).c_str());
    Serial.printf(">>> M8AX - Min HashRate - %s KH/s\n", String(minkh).c_str());
    if (hhashrate > 0)
    {
      Serial.printf(">>> M8AX - Si Cada Hash (64 Caracteres), Se Escribiera En Línea Recta Con\n");
      Serial.printf(">>> M8AX - Tamaño De Letra De Libro, Tu Minero Generaría Texto A - %s Km/s\n", String(calcularKilometrosPorSegundo(valor.toFloat())).c_str());
      float tiempoLunaSegundos = distanciaLuna / calcularKilometrosPorSegundo(hhashrate);
      float tiempoSolSegundos = distanciaSol / calcularKilometrosPorSegundo(hhashrate);
      float tiempoDiaSolSegundos = distanciadiamsol / calcularKilometrosPorSegundo(hhashrate);
      float tiemporecorrerluna = circumluna / calcularKilometrosPorSegundo(hhashrate);
      float litrostotales = ((valor.toFloat() * 1000) * 64) * GOTAAGUA;
      float kmandando = valor.toFloat() * pasoskm;
      float quijoteseg = (hhashrate * 1000 * 64) / 2034611.0;
      float mbteseg = calcularMbPorSegundo(valor.toFloat());
      float tbdia = mbteseg * 86400 / 1024.0 / 1024.0;
      Serial.printf(">>> M8AX - A La Luna Llegaríamos En - %s\n", String(convertirTiempoNoMinando(tiempoLunaSegundos)).c_str());
      Serial.printf(">>> M8AX - Recorreríamos La Circunferencia De La Luna En - %s\n", String(convertirTiempoNoMinando(tiemporecorrerluna)).c_str());
      Serial.printf(">>> M8AX - Al Sol Llegaríamos En - %s\n", String(convertirTiempoNoMinando(tiempoSolSegundos)).c_str());
      Serial.printf(">>> M8AX - Recorreríamos El Diámetro Del Sol En - %s\n", String(convertirTiempoNoMinando(tiempoDiaSolSegundos)).c_str());
      Serial.printf(">>> M8AX - Si Cada Carácter De Un Hash, Fuera Una Gota De Agua - %s Litros/s\n", String(litrostotales).c_str());
      Serial.printf(">>> M8AX - Llenaríamos Una Piscina Olímpica En - %s\n", (String(convertirTiempoNoMinando(2500000.0 / litrostotales)).c_str()));
      Serial.printf(">>> M8AX - Si Cada KH/s, Fuera Un Paso, Andarías A - %s Km/s | %s Km/h\n", String(kmandando, 5).c_str(), String(kmandando * 3600.0, 5).c_str());
      Serial.printf(">>> M8AX - Libros Del Quijote Escritos - %.2f QJS/s\n", quijoteseg);
      Serial.printf(">>> M8AX - Si Grabamos Hashes En TxT, La Velocidad Sería - %.2f MB/s - %.2f TB/Día\n", mbteseg, tbdia);
    }
    Serial.printf(">>> M8AX - Eficiencia Energética - ≈ %.3f KH/s/W - %sW - Al Mes - %s€\n", eficiencia_redondeada, String(consumo).c_str(), String(costo_mensual, 4).c_str());
    Serial.printf(">>> M8AX - %sTemperatura - %s°\n", obtenerEstadoTemperatura(data.temp.toInt()), data.temp.c_str());
    float tempRange = maxtemp - mintemp;
    Serial.printf(">>> M8AX - Max Temperatura - %s°\n", String(maxtemp).c_str());
    Serial.printf(">>> M8AX - Min Temperatura - %s°\n", String(mintemp).c_str());
    Serial.printf(">>> M8AX - Rango De Temperatura - %d° - %s\n", (int)tempRange, interpretarRangoTemperatura(tempRange));
    Serial.printf(">>> M8AX - Temperatura A Más De 75° - %s Veces\n", String(alertatemp).c_str());
    Serial.printf(">>> M8AX - Tiempo De CPU A Más De 75° - %s\n", String(convertirTiempoNoMinando(alertatemp)).c_str());
    Serial.printf(">>> M8AX - Cómputo Total - %.0f KH - ( %.3f MH | %.3f GH | %.3f TH )\n", atof(data.totalKHashes.c_str()), atof(data.totalKHashes.c_str()) / 1e3, atof(data.totalKHashes.c_str()) / 1e6, atof(data.totalKHashes.c_str()) / 1e9);
    Serial.printf(">>> M8AX - Pool De Minería - %s\n", Settings.PoolAddress.c_str());
    Serial.printf(">>> M8AX - Puerto Del Pool - %d\n", Settings.PoolPort);
    Serial.printf(">>> M8AX - Wallet De BTC - %s\n", Settings.BtcWallet);
    int indiceex = esp_random() % 6;
    Serial.printf(">>> M8AX - URL Aleatoria - %s\n", urlsm8ax[indiceex]);
    if (data.valids.toInt() > 0)
    {
      Serial.printf(">>> M8AX - ¡ BLOQUE MINADO ! ¡ A COBRAR ! :)\n");
    }
    else
    {
      Serial.printf(">>> M8AX - ¡ SIN PASTA, SIN GLORIA ! ¡ A SEGUIR CON LA HISTORIA !\n");
    }
    char output[50];
    convertirTiempo(data.timeMining.c_str(), output);
    Serial.printf(">>> M8AX - Tiempo Minando - %s\n", output);
    Serial.printf(">>> M8AX - Tiempo No Minando - %s\n", String(convertirTiempoNoMinando(nominando)).c_str());
    int numeritos[6];
    int destino = 1 + (esp_random() % 1000);
    generate_random_numbers(numeritos, 6, 1, 100);
    Serial.print("--------------------------------------------------------------------------------------------------------------\n");
    Serial.print(">>> M8AX - MEGA NERD - M8AX\n");
    Serial.print("--------------------------------------------------------------------------------------------------------------\n");
    rndnumero = esp_random();
    Serial.print(">>> M8AX - Factorización De Número - 1 - " + String(rndnumero) + " -> " + FactorizaM8AX(rndnumero) + "\n");
    rndnumero = esp_random();
    Serial.print(">>> M8AX - Factorización De Número - 2 - " + String(rndnumero) + " -> " + FactorizaM8AX(rndnumero) + "\n");
    rndnumero = esp_random();
    Serial.print(">>> M8AX - Factorización De Número - 3 - " + String(rndnumero) + " -> " + FactorizaM8AX(rndnumero) + "\n");
    rndnumero = esp_random();
    Serial.print(">>> M8AX - Factorización De Número - 4 - " + String(rndnumero) + " -> " + FactorizaM8AX(rndnumero) + "\n");
    rndnumero = esp_random();
    Serial.print(">>> M8AX - Factorización De Número - 5 - " + String(rndnumero) + " -> " + FactorizaM8AX(rndnumero) + "\n");
    Serial.print("--------------------------------------------------------------------------------------------------------------\n");
    rndnumero = esp_random();
    Serial.print(">>> M8AX - El Número - 1 - " + String(rndnumero) + " -> " + abinyprimo(rndnumero) + "\n");
    rndnumero = esp_random();
    Serial.print(">>> M8AX - El Número - 2 - " + String(rndnumero) + " -> " + abinyprimo(rndnumero) + "\n");
    rndnumero = esp_random();
    Serial.print(">>> M8AX - El Número - 3 - " + String(rndnumero) + " -> " + abinyprimo(rndnumero) + "\n");
    rndnumero = esp_random();
    Serial.print(">>> M8AX - El Número - 4 - " + String(rndnumero) + " -> " + abinyprimo(rndnumero) + "\n");
    rndnumero = esp_random();
    Serial.print(">>> M8AX - El Número - 5 - " + String(rndnumero) + " -> " + abinyprimo(rndnumero) + "\n");
    Serial.print("--------------------------------------------------------------------------------------------------------------\n");
    calculate_operations(numeritos, destino, result);
    Serial.print(">>> M8AX - Juego De Cifras Número - " + String(totalci) + " - ( 1 Cada 30s )\n");
    Serial.print(">>> M8AX - Aciertos - " + String(aciertos) + " | Fallos - " + String(fallos) + "\n");
    Serial.print(">>> M8AX - Números - ");
    for (int i = 0; i < 6; i++)
    {
      Serial.print(numeritos[i]);
      Serial.print(" ");
    }
    Serial.println();
    Serial.print(">>> M8AX - Objetivo - " + String(destino) + "\n");
    Serial.print(">>> M8AX - " + String(result) + "\n");
    memset(result, 0, sizeof(result));
    Serial.print("--------------------------------------------------------------------------------------------------------------\n");
    for (int i = 1; i <= 12; i++)
    {
      String calendario = generarCalendario(anio + sumacalen, i);
      Serial.println(calendario);
      Serial.print("\n--------------------------------------------------------------------------------------------------------------\n");
      calendario.clear();
      calendario.reserve(0);
    }
    Serial.print("\n");
    sumacalen++;
    Serial.print("---------------------------------------------KH/S-HASHRATE-ASCII----------------------------------------------\n\n");
    Serial.print(arteASCII(parteEntera));
    Serial.print("\n       PUNTO       \n\n");
    Serial.print(arteASCII(parteDecimal));
    Serial.print("\n--------------------------------------------------------------------------------------------------------------");
    Serial.print("\n\n--------------------------------------------------------------------------------------------------------------\n\n");
  }
  String fechaHora = String(timeinfo.tm_hour < 10 ? "0" : "") + String(timeinfo.tm_hour) + ":" +
                     String(timeinfo.tm_min < 10 ? "0" : "") + String(timeinfo.tm_min) + ":" +
                     String(timeinfo.tm_sec < 10 ? "0" : "") + String(timeinfo.tm_sec);
  Serial.printf("%s >>> M8AX - Completados %s Share(s), %s Khashes, Med. HashRate %s KH/s - %s°\n",
                fechaHora.c_str(), data.completedShares.c_str(), data.totalKHashes.c_str(), data.currentHashRate.c_str(), data.temp.c_str());
  fechaHora.clear();
  fechaHora.reserve(0);
  static int mediaSonada = -1, horaSonada = -1;
  if (minutos == 30 && segundos < 3 && mediaSonada != horas)
  {
    mediaSonada = horas;
    digitalWrite(m8ax, HIGH);
    vTaskDelay(pdMS_TO_TICKS(500));
    digitalWrite(m8ax, LOW);
    vTaskDelay(pdMS_TO_TICKS(500));
    precioDeBTC = getPrecioBTC();
    totalparpadeosled++;
  }
  if (minutos == 0 && segundos < 3 && horaSonada != horas)
  {
    horaSonada = horas;
    digitalWrite(m8ax, HIGH);
    vTaskDelay(pdMS_TO_TICKS(400));
    digitalWrite(m8ax, LOW);
    vTaskDelay(pdMS_TO_TICKS(150));
    digitalWrite(m8ax, HIGH);
    vTaskDelay(pdMS_TO_TICKS(400));
    digitalWrite(m8ax, LOW);
    vTaskDelay(pdMS_TO_TICKS(500));
    totalparpadeosled += 2;
  }
  if (data.completedShares != enviados && cuenta > 10)
  {
    enviados = data.completedShares;
    Serial.println("M8AX - Enviando Share A La Pool...");
    for (int a = 0; a < 5; a++)
    {
      digitalWrite(m8ax, HIGH);
      vTaskDelay(pdMS_TO_TICKS(125));
      digitalWrite(m8ax, LOW);
      vTaskDelay(pdMS_TO_TICKS(300));
      totalparpadeosled++;
    }
  }
  static int calientes = 0;
  calientes = (temperatura > 80) ? calientes + 1 : (calientes > 0 ? calientes - 1 : 0);
  if (temperatura > 75)
  {
    Serial.println("M8AX - La Temperatura De La CPU Ha Superado Los 75°C...");
    alertatemp++;
    if (calientes >= 180)
    {
      Serial.println("M8AX - ¡ Temperatura Muy Alta ! 80°C Superados. Entrando En Deep Sleep Por 10 Minutos Para Enfriar La CPU...");
      saveStat();
      esp_sleep_enable_timer_wakeup(600e6), esp_deep_sleep_start();
    }
  }
  if (cambioDeDia != dia && cuenta > 10)
  {
    precioDeBTC = getPrecioBTC(), cambioDeDia = dia;
    float variacion2 = (anterBTC2 > 0) ? ((precioDeBTC - anterBTC2) / anterBTC2) * 100 : 0;
    subebaja2 = (anterBTC2 > 0 && precioDeBTC > 0) ? ((variacion2 >= 0) ? "+" : "-") + String(fabs(variacion2), 5) + "%" : "... ERROR ...";
    if (precioDeBTC > 0)
      anterBTC2 = precioDeBTC;
  }
  if (startTime < 1700000000UL && epochTime > 1700000000UL)
    startTime = epochTime;
  if (startTime > 1700000000UL && epochTime - startTime >= minStartupTime && epochTime - lastTelegramEpochTime >= interval)
  {
    ipPublica = getPublicIP();
    vTaskDelay(pdMS_TO_TICKS(250));
    if ((mes == 3 || mes == 4 || mes == 9 || mes == 10 || mes == 11) && horas >= 0 && horas <= 5)
    {
      sincronizarTiempo();
      vTaskDelay(pdMS_TO_TICKS(250));
    }
    precioDeBTC = getPrecioBTC();
    vTaskDelay(pdMS_TO_TICKS(250));
    Tresultado = obtenerCiudadYTemperatura(ipPublica);
    float variacion = (anterBTC > 0) ? ((precioDeBTC - anterBTC) / anterBTC) * 100 : 0;
    subebaja = (anterBTC > 0 && precioDeBTC > 0) ? ((variacion >= 0) ? "+" : "-") + String(fabs(variacion), 5) + "%" : "... ERROR ...";
    static int fallosSeguidos = 0;
    bool enviado = true;
    if (BOT_TOKEN.length() > 0 && CHAT_ID.length() > 0 && BOT_TOKEN != "NO CONFIGURADO" && CHAT_ID != "NO CONFIGURADO")
    {
      digitalWrite(m8ax, HIGH);
      totalparpadeosled++;
      vTaskDelay(pdMS_TO_TICKS(2000));
      if (cuenta > 30)
      {
        enviado = recopilaTelegram();
      }
    }
    if (enviado && precioDeBTC > 0)
      anterBTC = precioDeBTC;
    if (enviado)
    {
      fallosSeguidos = 0;
      lastTelegramEpochTime = epochTime;
    }
    else if (++fallosSeguidos < 4)
    {
      lastTelegramEpochTime = epochTime - interval + 300;
    }
    else
    {
      fallosSeguidos = 0;
      lastTelegramEpochTime = epochTime;
    }
  }
}

void noDisplay_LoadingScreen(void)
{
  pinMode(m8ax, OUTPUT);
  MostrarComportamientoLED();
  tiempoInicio = msDesdeArranque();
  Serial.println("\n... M8AX - ARRANCANDO - M8AX ...\n\n... M8AX - SALUDO EN MORSE - M8AX ...\n");
  for (int i = 0; i < morseLength; i++)
  {
    const char *letra = morse[i];
    for (int j = 0; letra[j] != '\0'; j++)
    {
      if (letra[j] == '.')
      {
        Serial.print(".");
        digitalWrite(m8ax, HIGH);
        vTaskDelay(pdMS_TO_TICKS(200));
        digitalWrite(m8ax, LOW);
        vTaskDelay(pdMS_TO_TICKS(200));
        totalparpadeosled++;
      }
      else if (letra[j] == '-')
      {
        Serial.print("-");
        digitalWrite(m8ax, HIGH);
        vTaskDelay(pdMS_TO_TICKS(600));
        digitalWrite(m8ax, LOW);
        vTaskDelay(pdMS_TO_TICKS(200));
        totalparpadeosled++;
      }
    }
    Serial.print(" ");
    vTaskDelay(pdMS_TO_TICKS(600));
    if (i == 3)
    {
      Serial.print("   "), vTaskDelay(pdMS_TO_TICKS(1500));
    }
  }
  Serial.print("\n\n");
  vTaskDelay(pdMS_TO_TICKS(500));
}

void noDisplay_SetupScreen(void)
{
  if (solouna == 0)
  {
    solouna++;
    Serial.println("-----------------------------------------------------------------");
    Serial.println("... M8AX - PANTALLA DE CONFIGURACIÓN ...");
    Serial.println("-----------------------------------------------------------------");
    Serial.println("... M8AX - GRÁCIAS POR USAR MI FIRMWARE ...");
    Serial.println("... M8AX - NO TE OLVIDES DE VISITAR MI CANAL DE YOUTUBE ...");
    Serial.println("... M8AX - HTTPS://YOUTUBE.COM/M8AX ...");
    Serial.println("... M8AX - TAMPOCO TE OLVIDES DE VISITAR MI CANAL EN ODYSEE ...");
    Serial.println("... M8AX - HTTPS://ODYSEE.COM/@M8AX ...");
    Serial.println("... M8AX - Y TAMPOCO TE OLVIDES DE HACERME UNA DONACIÓN xD ...");
    Serial.println("... M8AX - HTTPS://PAYPAL.ME/M8AX/5 ...");
    Serial.println("-----------------------------------------------------------------");
    for (int i = 1; i <= 30; i++)
    {
      digitalWrite(m8ax, HIGH);
      vTaskDelay(pdMS_TO_TICKS((esp_random() % 50) + 1)), digitalWrite(m8ax, LOW);
      vTaskDelay(pdMS_TO_TICKS((esp_random() % 200) + 1)), totalparpadeosled++;
    }
  }
  digitalWrite(m8ax, HIGH), totalparpadeosled++;
}

void noDisplay_DoLedStuff(unsigned long frame)
{
}

void noDisplay_AnimateCurrentScreen(unsigned long frame)
{
}

CyclicScreenFunction noDisplayCyclicScreens[] = {noDisplay_NoScreen};

DisplayDriver noDisplayDriver = {
    noDisplay_Init,
    noDisplay_AlternateScreenState,
    noDisplay_AlternateRotation,
    noDisplay_LoadingScreen,
    noDisplay_SetupScreen,
    noDisplayCyclicScreens,
    noDisplay_AnimateCurrentScreen,
    noDisplay_DoLedStuff,
    SCREENS_ARRAY_SIZE(noDisplayCyclicScreens),
    0,
    0,
    0,
};
#endif

/***********************************************************************************************************************************
 *
 *                        ===============================================================================
 *
 *                                                  F   I   N          D   E
 *
 *                                                P   R   O   G   R   A   M   A
 *
 *                        ===============================================================================
 *
 *                                       ¡   H   A   S   T   A          O   T   R   A   !
 *
 *                        ===============================================================================
 *                                         ___  ___   _     _   _   _   _       ___  __    __
 *                                        /   |/   | | |   / / | | | | | |     /   | \ \  / /
 *                                       / /|   /| | | |  / /  | | | | | |    / /| |  \ \/ /
 *                                      / / |__/ | | | | / /   | | | | | |   / / | |   )  (
 *                                     / /       | | | |/ /    | | | | | |  / / -| |  / /\ \
 *                                    /_/        |_| |___/     |_| |_| |_| /_/   |_| /_/  \_\
 *
 *                        ===============================================================================
 *
 ***********************************************************************************************************************************/