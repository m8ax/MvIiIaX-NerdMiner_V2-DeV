/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: ESP23_2432S028R Pant. Auto - Cambia De Una Pantalla A Otra Cada 1 Minuto. Al Tocar La Pantalla
 *                                             El Cambio Automático Se Detiene Y Permanece Parado Hasta Que Se
 *                                             Reinicie El Minero ESP23_2432S028R. Con Logo M8AX.
 *   -----------------------------------------------------------------------------------------------------------
 *
 *   Expansión de las pantallas del NerdMinerV2 con aún más datos y mucho más "nerd"
 *   de lo que ya era xD...
 *
 *   Se añaden más funciones y datos para que puedas ver en tiempo real lo que está
 *   ocurriendo en tu minero, además de poder enviar mensajes a tu canal de telegram.
 *
 *   Se añaden más funciones para que puedas ver datos en pantalla y enviarlos a tu
 *   canal de telegram, como la factorización prima de un número aleatorio, el día de
 *   la semana, la hora, la fecha, la IP pública, el precio de Bitcoin, el promedio por
 *   transacción, la altura de bloque, el hash rate global, el tiempo minando, la mejor
 *   dificultad alcanzada, la dificultad de la red, el cómputo total, el hash rate actual,
 *   la temperatura de la CPU, las plantillas de bloque, los shares enviados a la pool, En
 *   resumen, un montón de datos que podrás ver en pantalla y enviar a tu canal de telegram
 *   si lo has configurado, sino, no te preocupes, no pasa nada, todo seguirá funcionando y
 *   minando como siempre.
 *
 *   Es **necesario** que durante la **primera configuración del minero** se introduzca correctamente
 *   la zona horaria (timezone). Este valor es esencial para inicializar correctamente la lógica de
 *   sincronización y control horario del sistema.
 *
 *   Esto asegura que, tras la configuración inicial correcta, el sistema mantenga siempre la hora local
 *   precisa sin necesidad de intervención manual.
 *
 *   Posteriormente, la zona horaria se actualizará automáticamente mediante la IP pública del dispositivo,
 *   ajustándose de forma dinámica a la ubicación real del usuario, incluyendo también el cambio automático
 *   por horario de verano (si aplica).
 *
 *   Cuando se ajusta la hora por horario de verano o invierno, el sistema puede tardar en actualizar la hora
 *   en pantalla un máximo de 5 horas, el tiempo establecido entre sincronizaciones. Esto se debe a que el
 *   sistema no puede sincronizar la hora de forma continua, ya que esto podría causar problemas de rendimiento.
 *   Asi que si llega el día de cambio de hora que es de madrugada y no cambia al instante no te preocupes
 *   que el sistema lo hará automáticamente en la siguiente sincronización.
 *
 *   ------------------------------------------------------------------------------------------------------
 *                                  LEDS RGB DEL MINERO - COMPORTAMIENTO
 *   ------------------------------------------------------------------------------------------------------
 *
 *   MODO NORMAL ( según el hash rate ):
 *
 *   1. **Cuando el hash rate es mayor de 900 kH/s**:
 *      - Los LEDs **rojo**, **verde** y **azul** se encienden de uno en uno, en ese orden, y vuelta a empezar.
 *
 *   2. **Cuando el hash rate es mayor de 0 kH/s pero menor o igual a 900 kH/s**:
 *      - El LED **azul** está encendido de forma constante.
 *      - Los LEDs **rojo** y **verde** parpadean a la vez.
 *
 *   3. **Cuando el hash rate es 0**:
 *      - El LED **azul** está encendido de forma constante.
 *      - El LED **rojo** parpadea.
 *
 *   AJUSTES SEGÚN HORA Y DÍA ( se aplican a los 3 casos de arriba ):
 *
 *   4. **De noche, de 20:00 a 08:00**:
 *      - Hacen lo mismo, pero con menos brillo ( LED_BRILLO_NOCHE ), para no molestar en la oscuridad.
 *
 *   5. **Viernes, sábado y domingo**:
 *      - Hacen lo mismo, pero más rápido ( LED_MS_FINDE en vez de LED_MS_NORMAL ).
 *
 *   6. **Fin de semana + de noche**:
 *      - Las dos cosas a la vez: más rápido y más tenue.
 *
 *   MODOS ESPECIALES ( mandan sobre todo lo anterior, siempre a tope de brillo ):
 *
 *   7. **¡ BLOQUE MINADO !**:
 *      - Cuando el contador de bloques válidos SUBE con el minero encendido, fiesta de LEDs durante 12 horas:
 *        combinaciones de colores al azar sin parar, sea de día, de noche o fin de semana.
 *      - Si se reinicia el minero, la fiesta se corta ( no se graba nada aparte ).
 *      - Además suena el aviso del altavoz ( ver ALTAVOZ DEL MINERO - PITIDOS ).
 *
 *   8. **10 de marzo ( el cumple de M8AX )**:
 *      - Todo el día, de 00:00 a 23:59, los 3 LEDs parpadean a la vez y cambian de color al azar.
 *      - Sin noche, sin fin de semana, sin tenue. Siempre a tope. ¡ Felicidades ! xD...
 *
 *   PULSOS DE LOS LEDs ( valen en CUALQUIER pantalla, juegos incluidos, y mandan mientras parpadean ):
 *
 *   9. **Hora en punto y media hora**:
 *      - En punto ( 12:00, 13:00... ): los 3 LEDs hacen "pi pi", dos destellos cortos seguidos.
 *      - Y media ( 12:30, 13:30... ): los 3 LEDs hacen "piiii", un destello largo.
 *      - De noche ( 20:00 a 08:00 ) parpadean con menos brillo en las pantallas normales ( LED_BRILLO_NOCHE ).
 *      - Duran menos de medio segundo y después sigue el modo que hubiera ( normal, fiesta... ).
 *      - Necesitan la hora de internet: hasta que llegue, no parpadean.
 *      - Se ajustan con PITIDO_CORTO_MS, PITIDO_HUECO_MS y PITIDO_LARGO_MS.
 *      - Cada destello va acompañado de su pitido por el altavoz ( ver ALTAVOZ DEL MINERO - PITIDOS ).
 *
 *   APAGADO MANUAL ( desde el servidor web, manda sobre TODO, parpadeos pi pi y juegos incluidos ):
 *
 *   10. **Botón Apagar LEDs**:
 *      - Con los LEDs apagados desde la web no se enciende ninguno, en ninguna pantalla ni modo.
 *      - Al pulsar "Encender LEDs" todo vuelve a funcionar como siempre.
 *      - Solo afecta a los LEDs: el altavoz sigue sonando.
 *
 *   NOTA: este comportamiento solo se ve en las pantallas normales ( minero, precio, reloj, banners...).
 *   Los juegos y animaciones ( Pong, Tetris, Doom, Asteroides, Cifras, etc. ) hacen sus propios destellos
 *   a tope de brillo, sea la hora y el día que sea.
 *   Los pulsos ( 9 ) son la excepción: salen en cualquier pantalla, también en los juegos.
 *
 *   ------------------------------------------------------------------------------------------------------
 *                                  ALTAVOZ DEL MINERO - PITIDOS ( TONO CASIO )
 *   ------------------------------------------------------------------------------------------------------
 *
 *   Altavoz conectado al conector de altavoz de la CYD ( amplificador SC8002B, entrada = GPIO26 ).
 *   Todos los pitidos son secos y cortos, estilo reloj Casio. Usan su propio canal PWM ( SND_CANAL ),
 *   así que no interfieren con la luz de la pantalla ni con los LEDs.
 *
 *   1. **Hora en punto y media hora** ( van a la vez que los destellos de los LEDs, ver punto 9 ):
 *      - En punto ( 12:00, 13:00... ): "pi pi", dos pitidos cortos seguidos ( PITIDO_CORTO_MS ).
 *      - Y media ( 12:30, 13:30... ): "piiii", un pitido largo ( PITIDO_LARGO_MS ).
 *      - Necesitan la hora de internet: hasta que llegue, no suenan.
 *      - Si otro aviso está en cola, espera a que termine el de la hora y suena justo después.
 *
 *   2. **¡ BLOQUE MINADO !**:
 *      - "pi pi pi" a 2000 Hz ( SND_FREQ ). Se repite cada 30 segundos ( SND_BLOQUE_REPITE_MS ) hasta que
 *        se toque la pantalla, igual que el aviso parpadeante en pantalla. Con 0 suena una sola vez.
 *      - Suena a tope de volumen también de noche ( SND_BLOQUE_SUENA_DE_NOCHE = true ). Con false usa el
 *        volumen de noche como los demás.
 *
 *   3. **Telegram enviado**:
 *      - "pi pi pi pi pi", más cortito y más agudo ( 2400 Hz ), una sola vez por cada envío.
 *      - Solo suena si el mensaje salió ( también si se da por enviado sin confirmación a tiempo ). Si
 *        Telegram falla no suena, y sonará cuando por fin se envíe.
 *      - Sin Telegram configurado pero con microSD puesta: suena igual al grabar el mensaje en la SD.
 *      - Sin Telegram ni microSD no hay envío ni grabación, así que no suena.
 *      - Grabar en la SD con Telegram configurado no añade un pitido aparte: suena uno solo por ciclo.
 *
 *   VOLUMEN:
 *      - De día: SND_VOL_DIA ( 128 = 50 % de duty = volumen máximo, más de 128 no sube nada ).
 *      - De noche, de 20:00 a 08:00: SND_VOL_NOCHE ( 12 ). Con 0 queda mudo de noche.
 *      - La hora en punto, la y media y Telegram bajan de noche. El bloque minado no, salvo que pongas
 *        SND_BLOQUE_SUENA_DE_NOCHE en false.
 *      - Si todavía no ha llegado la hora de internet, se considera de día.
 *
 *   ------------------------------------------------------------------------------------------------------
 *                                  SERVIDOR WEB DEL MINERO - BOTONES
 *   ------------------------------------------------------------------------------------------------------
 *
 *   Se entra con la IP del minero en el navegador ( http://IP-DEL-MINERO ), que sale en el monitor serie
 *   al arrancar. Pide usuario y contraseña ( M8AX-Minero y MinaTuPasta ). Los botones salen CON o SIN microSD,
 *   y su estado se refresca solo cada 3 segundos.
 *
 *   1. **Selector de pantalla**:
 *      - Lista desplegable con todas las pantallas. Al elegir una, el minero salta a ella y el cambio
 *        automático se detiene ( igual que al tocar la pantalla ).
 *
 *   2. **Apagar Pantalla / Encender Pantalla**:
 *      - Apaga o enciende la luz de la pantalla. El minero sigue minando.
 *
 *   3. **Parpadear 60 s / Parar Parpadeo**:
 *      - La luz de la pantalla parpadea durante 60 segundos y se para sola. Se puede parar antes.
 *
 *   4. **Apagar LEDs / Encender LEDs**:
 *      - Apaga o enciende todos los LEDs del minero ( ver punto 10 de los LEDs ).
 *
 *   5. **Reiniciar Minero**:
 *      - Reinicia el minero ( pide confirmación ).
 *
 *   6. **Solo con microSD**:
 *      - Subir Archivos, Subir Carpeta, descargar y borrar ( pide confirmación ), con carpetas, tamaños,
 *        fechas y espacio libre. Sin tarjeta pone "No Hay MicroSD" y siguen saliendo los botones de arriba.
 *
 *   7. **Selector de brillo**:
 *      - Barra deslizante para subir o bajar el brillo a la pantalla de tu minero.
 *
 *   8. **Parar Automático / Activar Automático**:
 *      - Para o reactiva el cambio automático de pantalla cada 1 minuto. Al activarlo, la cuenta del minuto
 *        empieza de cero ( no salta de pantalla de golpe ).
 *      - Este botón se acuerda al reiniciar: el minero arranca como lo dejaste con él. Si nunca lo has
 *        pulsado, arranca con el automático activado.
 *      - Parar el automático tocando la pantalla o eligiendo una pantalla en el selector NO se guarda:
 *        al reiniciar vuelve a lo que dejó este botón.
 *
 *   9. **Dejar Mensaje En El Minero**:
 *      - Cuadro para pintar con el ratón ( o el dedo ), con selector de tinta, de fondo y de grosor, y
 *        botones Borrar y Enviar A La Pantalla.
 *      - Al enviar, el minero salta a la pantalla Mensaje ( la última ) y se queda ahí hasta que toques la
 *        pantalla. Mientras tanto sigue minando y sigue enviando Telegram y guardando en la SD ( si están
 *        configurados ). El dibujo no se pierde: su buffer no se libera al enviar.
 *      - Al tocar, el mensaje se borra y el minero vuelve a la pantalla en la que estaba, con el cambio
 *        automático como estaba ( si estaba activado sigue pasando cada minuto, si no, se queda ).
 *      - Si desde la web eliges otra pantalla en el selector, se va a esa sin volver atrás.
 *      - Sin mensaje, esa pantalla salta sola en el cambio automático y, si entras a mano, pone "Sin Mensaje".
 *
 *  10. **Noche: NO / Noche: 25% / Noche: APAGADA**:
 *      - Cada pulsación pasa al siguiente modo y se acuerda al reiniciar. Solo actúa de 20:00 a 08:00.
 *        Con "25%" la pantalla baja al 25 % real del brillo máximo ( o menos, si tu barra está por debajo ).
 *        Con "APAGADA" se apaga del todo, y al tocar la pantalla se enciende 60 segundos.
 *
 *  11. **Enviar A Telegram / SD Cada**:
 *      - Lista desplegable de 5 minutos a 24 horas ( por defecto 2 horas ) que marca cada cuánto se envía
 *        el mensaje a Telegram y se graba en la SD. Se acuerda al reiniciar.
 *      - Encima del selector pone si el Telegram está "Configurado" o "NO Configurado ( Solo SD )".
 *      - Al cambiarlo, la cuenta empieza de cero desde ese momento.
 *      - Sin Telegram ni microSD no se envía ni se graba nada, pero el selector se puede tocar igual.
 *
 *  12. **Hashrate En Grande ( Al Lado De Parar / Activar Automático )**:
 *      - Cuadro naranja con el hashrate actual en KH/s, grande como un botón, que se actualiza solo cada
 *        5 segundos sin pulsar nada ( pide /h al minero ). Debajo, los últimos 4 dígitos de la MAC del minero.
 *
 *  13. **Pie De Página ( Solo Con microSD )**:
 *      - Además de lo de siempre, enseña el nombre ( etiqueta de volumen ) de la tarjeta, si tiene, y los
 *        últimos 4 dígitos de la MAC del minero, con el mismo estilo que el tiempo activo.
 *
 *
 *           Un minero de Bitcoin es un dispositivo o software que realiza cálculos
 *           matemáticos complejos para verificar y validar transacciones en la red.
 *           Los mineros compiten para resolver estos problemas y añadir un bloque
 *           a la cadena. A cambio, reciben bitcoins recién creados como recompensa.
 *
 *
 *                                 HASHRATE - 950 / 1000 KH/S
 *
 *                     Tmp. De Programación 38H - 31135 Líneas De Código
 *                     -------------------------------------------------
 *
 ****************************************************************************************************************/

// Invocando las poderosas librerías que hacen posible esta obra maestra del minado nerd

#include "displayDriver.h"
#if defined(ESP32_2432S028R) || defined(ESP32_2432S028_2USB)
#include <TFT_eSPI.h>
#include <TFT_eTouch.h>
#include "media/images_320_170.h"
#include "media/images_bottom_320_70.h"
#include "media/myFonts.h"
#include "media/Free_Fonts.h"
#include "version.h"
#include "monitor.h"
#include "OpenFontRender.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <SPI.h>
#include <SD.h>
#include "esp_vfs_fat.h"
#include <qrcode.h>
#include "rotation.h"
#include <clientntp.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <time.h>
#include <ctime>
#include <WiFi.h>
#include <urlencode.h>
#include <esp_system.h>
#include "drivers/storage/nvMemory.h"
#include "drivers/storage/storage.h"
#include <Preferences.h>

#include "consola.h"

static bool m8axLedsApagados = false;
static inline void m8axDigitalWrite(uint8_t pin, uint8_t val)
{
  if (m8axLedsApagados && (pin == LED_PIN || pin == LED_PIN_G || pin == LED_PIN_B))
    val = HIGH; // LEDs activos en LOW: HIGH = apagado
  digitalWrite(pin, val);
}
#define digitalWrite(p, v) m8axDigitalWrite((p), (v))

// ---- Miga de pan: pantalla y si estaba enviando, antes de un reinicio ----
RTC_NOINIT_ATTR uint32_t migaMagia; // sobreviven a un panic o watchdog
RTC_NOINIT_ATTR uint8_t migaPantalla;
RTC_NOINIT_ATTR uint8_t migaEnvio;
static int migaPrevPantalla = -1; // -1 = nada que contar
static int migaPrevEnvio = 0;

static struct MigaInicio
{
  MigaInicio()
  {
    esp_reset_reason_t r = esp_reset_reason();
    if (migaMagia == 0xC0FFEE && (r == ESP_RST_PANIC || r == ESP_RST_INT_WDT || r == ESP_RST_TASK_WDT || r == ESP_RST_WDT))
    {
      migaPrevPantalla = migaPantalla;
      migaPrevEnvio = migaEnvio;
    }
    migaMagia = 0xC0FFEE;
    migaPantalla = 0;
    migaEnvio = 0;
  }
} migaInicio;

const char *motivoReinicio()
{
  switch (esp_reset_reason())
  {
  case ESP_RST_POWERON:
    return "Encendido ( Normal )";
  case ESP_RST_EXT:
    return "Botón De Reset";
  case ESP_RST_SW:
    return "Reinicio Por Software";
  case ESP_RST_PANIC:
    return "Fallo Del Programa ( Panic )";
  case ESP_RST_INT_WDT:
    return "Bloqueo ( Watchdog Int. )";
  case ESP_RST_TASK_WDT:
    return "Bloqueo ( Watchdog Tarea )";
  case ESP_RST_WDT:
    return "Bloqueo ( Otro Watchdog )";
  case ESP_RST_BROWNOUT:
    return "Falta De Voltaje ( Brownout )";
  case ESP_RST_DEEPSLEEP:
    return "Deep Sleep";
  default:
    return "Desconocido";
  }
}

struct moonData_t
{
  int32_t angle;
  double percentLit;
};

// ===================================================================================================
//  M8AX - FIX AÑO 2038
//  En el core 2 time_t es un entero de 32 bits CON signo: en 2038 da la vuelta y localtime()/mktime()
//  devuelven 1901. NTPClient da la hora en unsigned long (32 bits SIN signo, aguanta hasta 2106), asi
//  que estas funciones convierten ese epoch a fecha sin pasar por time_t. La hora ya llega con el
//  offset de zona aplicado (timeClient.setTimeOffset), por eso se trata como gmtime.
// ===================================================================================================

static int32_t m8axDiasDesdeCivil(int32_t y, int32_t m, int32_t d) // dias desde 01/01/1970 (puede ser negativo)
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
  o->tm_wday = (4 + dias) % 7; // el 01/01/1970 fue jueves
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

static uint32_t m8axMktime(const struct tm *t) // sustituye a mktime(); acepta campos fuera de rango como mktime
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

// M8AX - Comprueba si ya paso una fecha limite de millis() ( "now >= limite" ) sin los fallos de la comparacion normal:
//  - millis() da la vuelta cada 49,7 dias: con la comparacion normal un juego podia quedarse parado hasta otros 49 dias.
//  - Una fecha limite vieja ( pantalla sin abrir muchos dias ) no puede ser real: ningun plazo pasa de unos segundos, asi que
//    si esta a mas de 10 minutos en el futuro se da por vencida ( evita que un juego se quede esperando semanas ).

static inline bool m8axPlazoVencido(uint32_t ahoraMs, uint32_t limiteMs)
{
  const uint32_t d = ahoraMs - limiteMs;
  return d < 0x80000000UL || (uint32_t)(limiteMs - ahoraMs) > 600000UL;
}

#define WIDTH 130
#define HEIGHT 170
#define MAX_RESULT_LENGTH 500
static void liberaPantallasMem();

extern nvMemory nvMem;
extern monitor_data mMonitor;
extern pool_data pData;
extern DisplayDriver *currentDisplayDriver;
extern bool invertColors;
extern TSettings Settings;
extern volatile uint32_t sharesRejected; // M8AX - shares rechazados por el pool ( mining.cpp )
extern volatile uint32_t sharesEnviados; // Todos los shares que envio a la pool ( mining.cpp )
bool hasChangedScreen = true;
static bool simDentro = false; // estoy en Simulaciones: al salir se apaga y al volver empieza de cero
static void simLibera();       // suelta mi estado de Simulaciones al salir de la pantalla
unsigned long lastAutoChange = 0;
bool autoPantallas = true;

OpenFontRender render;
TFT_eSPI tft = TFT_eSPI();                  // Invoke library, pins defined in platformio.ini
TFT_eSprite background = TFT_eSprite(&tft); // Invoke library sprite
SPIClass hSPI(HSPI);
TFT_eTouch<TFT_eSPI> touch(tft, ETOUCH_CS, 0xFF, hSPI);

int colorI = 0, colorM8 = 0, colorIndex = 0, maxtemp = 0, mintemp = 1000, limite = 0, zonilla, solounavez = 0, solouna = 0, sumatele = 1;
uint16_t colors[] = {TFT_WHITE, TFT_RED, TFT_GREEN, TFT_BLUE, TFT_YELLOW, TFT_CYAN, TFT_MAGENTA, TFT_ORANGE, TFT_GREENYELLOW, TFT_PINK, TFT_VIOLET, TFT_SKYBLUE, 0x04FF, TFT_GOLD, 0xF810};
uint32_t rndnumero, uncontadormas = 0, refresca = 0, cuentita = 0, numnotis = 0, numfrases = 0, detectar = 0, detectar2 = 0;
unsigned long lastTelegramEpochTime = 0; // Guarda el tiempo de la última ejecución (en segundos desde Epoch)
unsigned long startTime = 0;             // Para guardar Epoch de inicio
// Cada cuánto se envía a Telegram y se graba en la SD. Se elige desde la web ( de 5 min a 24 h ) y se guarda en NVS
static const uint16_t TG_MINUTOS[] = {5, 10, 15, 30, 45, 60, 90, 120, 180, 240, 360, 480, 720, 1440};
#define TG_NUM_MINUTOS ((int)(sizeof(TG_MINUTOS) / sizeof(TG_MINUTOS[0])))
#define TG_MIN_DEFECTO 120                        // 2 horas
unsigned long interval = TG_MIN_DEFECTO * 60UL;   // en segundos. Al arrancar, el primer mensaje espera este mismo tiempo
static uint16_t tgMinutos = TG_MIN_DEFECTO;       // el elegido
static volatile bool tgIntervaloCambiado = false; // la web avisa y el bucle de pantalla lo aplica
static int fallosSeguidos = 0;                    // envíos fallidos seguidos

static bool tgMinutosValido(int m)
{
  for (int i = 0; i < TG_NUM_MINUTOS; i++)
    if (TG_MINUTOS[i] == m)
      return true;
  return false;
}

static String tgTextoMinutos(uint16_t m)
{
  if (m < 60)
    return String(m) + " MIN";
  String t = String(m / 60) + "H";
  if (m % 60)
    t += " " + String(m % 60) + " MIN";
  return t;
}
float maxkh = 0.00, minkh = 100000.00;
char result[MAX_RESULT_LENGTH];
const char *apiURL = "https://api.coingecko.com/api/v3/coins/markets?vs_currency=usd&ids=bitcoin&price_change_percentage=24h,7d", *serverName = "https://dummyjson.com/quotes/random";
const char *urlsm8ax[] = {
    "YT - https://youtube.com/m8ax",
    "OS - https://opensea.io/es/m8ax",
    "OC - https://oncyber.io/m8ax",
    "FW - https://m8ax.github.io/MvIiIaX-NerdMiner_V2-DeV",
    "OD - https://odysee.com/@m8ax",
    "GH - https://github.com/m8ax"};
String urls[] = {
    "https://cointelegraph.com/rss",
    "https://cointelegraph.com/rss/tag/altcoins",
    "https://cointelegraph.com/rss/tag/defi",
    "https://cointelegraph.com/rss/tag/regulation",
    "https://cointelegraph.com/rss/tag/bitcoin",
    "https://cointelegraph.com/rss/tag/blockchain",
    "https://cointelegraph.com/rss/tag/ethereum",
    "https://cointelegraph.com/rss/tag/nft",
    "https://cointelegraph.com/rss/tag/stablecoin"};
String BOT_TOKEN, CHAT_ID, cadenanoti = "", prebitco = "", alturabloque = "", variacion1dia, variacion1semana;
std::pair<String, String> Tresultado;
mining_data mineria;

void getChipInfo(void)
{
  Serial.print("\nM8AX - Chip: ");
  Serial.print(ESP.getChipModel());
  Serial.print("\nM8AX - Revisión Del Chip: ");
  Serial.print(ESP.getChipRevision());
  Serial.print("\nM8AX - Tamaño De PsRam: ");
  Serial.print(ESP.getPsramSize() / 1024);
  Serial.println("KB");
  Serial.print("M8AX - Tamaño De Flash: ");
  Serial.print(ESP.getFlashChipSize() / 1024);
  Serial.println("KB");
  Serial.print("M8AX - Frecuencia De CPU: ");
  Serial.print(ESP.getCpuFreqMHz());
  Serial.println("MHz\n");
}

bool esBisiesto(int anio)
{
  return ((anio % 4 == 0) && (anio % 100 != 0)) || (anio % 400 == 0);
}

static bool pantallaPesadaActiva();

bool obtenerVariacionesBTC(String &variacion1dia, String &variacion1semana)
{
  if (pantallaPesadaActiva())
    return false;
  HTTPClient http;
  http.begin(apiURL);
  int httpCode = http.GET();
  if (httpCode == HTTP_CODE_OK)
  {
    String payload = http.getString();
    DynamicJsonDocument doc(2048);
    DeserializationError error = deserializeJson(doc, payload);
    if (!error && !doc[0]["price_change_percentage_24h_in_currency"].isNull() && !doc[0]["price_change_percentage_7d_in_currency"].isNull())
    {
      float cambio24h = doc[0]["price_change_percentage_24h_in_currency"];
      float cambio7d = doc[0]["price_change_percentage_7d_in_currency"];
      variacion1dia = String(cambio24h, 2) + "%";
      variacion1semana = String(cambio7d, 2) + "%";
      http.end();
      return true;
    }
    Serial.println("M8AX - Variaciones BTC: Respuesta Sin Datos.");
  }
  else
    Serial.printf("M8AX - Error HTTP %d En Variaciones BTC.\n", httpCode);
  http.end();
  return false;
}

String alturab()
{
  WiFiClientSecure client;
  client.setInsecure(); // Desactiva la verificación SSL para facilitar la conexión
  HTTPClient https;
  const char *url = "https://blockstream.info/api/blocks/tip/height";
  if (https.begin(client, url))
  {
    int httpCode = https.GET();
    if (httpCode == 200)
    {
      String payload = https.getString();
      https.end();
      return payload; // Devuelve directamente el string con la altura del bloque
    }
    else
    {
      Serial.printf("M8AX - Error HTTP: %d\n", httpCode);
    }
    https.end();
  }
  else
  {
    Serial.println("M8AX - Conexión HTTPS Fallida");
  }
  return "ERROR"; // Devuelve "error" si algo falla
}

String preciob(void)
{
  static char ultimo[12] = "---$"; // ultimo precio bueno, en RAM fija
  if (WiFi.status() != WL_CONNECTED)
    return String(ultimo);
  HTTPClient http;
  try
  {
    http.begin(getBTCAPI);
    if (http.GET() == HTTP_CODE_OK)
    {
      StaticJsonDocument<256> doc; // en la pila, no en el heap
      if (!deserializeJson(doc, http.getString()))
      {
        const char *a = doc["data"]["amount"];
        if (a)
        {
          float p = atof(a);
          if (p > 0)
            snprintf(ultimo, sizeof(ultimo), "%d$", (int)p);
        }
      }
    }
  }
  catch (...)
  {
  }
  http.end();
  return String(ultimo);
}

/**************************************************************************
 *
 *   LEDs DEL MINERO - Noche tenue, finde rápido, fiesta de bloque y cumple
 *   ----------------------------------------------------------------------
 *
 *   Las pantallas normales solo avisan del hashrate ( manejandoLeds ), y
 *   el parpadeo lo hace actualizaLeds() desde DoLedStuff.
 *
 *   Prioridad: 10 de marzo > bloque minado > noche / fin de semana.
 *
 *   Ajustes: LED_BRILLO_NOCHE ( 0-255 ), LED_MS_NORMAL, LED_MS_FINDE y
 *   LED_MS_FIESTA ( ms entre cambios ). DoLedStuff se llama cada 100 ms,
 *   así que por debajo de eso no se nota diferencia.
 *
 **************************************************************************/

#define LED_BRILLO_DIA 255
#define LED_BRILLO_NOCHE 15             // 0-255, más bajo = más tenue (20:00 a 08:00)
#define LED_MS_NORMAL 1000              // ms entre cambios entre semana
#define LED_MS_FINDE 500                // ms entre cambios vie, sáb y dom
#define LED_MS_FIESTA 80                // ms entre cambios en la fiesta
#define LED_FIESTA_BLOQUE_MS 43200000UL // 12 horas

static float ledHashRate = 0;
static unsigned long ledUltimoManejo = 0;
static unsigned long fiestaBloqueHasta = 0;
static bool fiestaBloqueActiva = false;
static int validosPrev = -1;

// Aviso en pantalla de BLOQUE MINADO: parpadea cada 5 s ( ES / EN ) hasta que se toque la pantalla
#define BLOQUE_AVISO_CICLO_MS 5000   // cada cuántos ms sale el aviso ( 5000 = 5 s )
#define BLOQUE_AVISO_VISIBLE_MS 3000 // cuánto tiempo se ve el aviso en cada parpadeo
static bool bloqueAvisoActivo = false;
static bool bloqueAvisoIngles = false;
static unsigned long bloqueAvisoUltimo = 0;

/***********************************************************************
 *
 *   PWM de los LEDs: se configura UNA sola vez y los 3 canales quedan
 *   enganchados mientras estés en pantallas normales. ledsLibres() los
 *   suelta al cambiar de pantalla para que los juegos usen digitalWrite.
 *   brillo 0 = apagado, 255 = a tope ( LEDs activos en LOW ).
 *
 ***********************************************************************/

static bool ledPwmListo = false;

static void ledSet(uint8_t pin, uint8_t canal, uint8_t brillo)
{
  if (!ledPwmListo)
  {
    for (uint8_t c = 1; c <= 3; c++)
      ledcSetup(c, 5000, 8);
    ledcAttachPin(LED_PIN, 1);
    ledcAttachPin(LED_PIN_G, 2);
    ledcAttachPin(LED_PIN_B, 3);
    for (uint8_t c = 1; c <= 3; c++)
      ledcWrite(c, 255); // los 3 apagados antes de nada
    ledPwmListo = true;
  }
  if (m8axLedsApagados)
    brillo = 0;
  ledcWrite(canal, 255 - brillo);
}

static void ledsLibres()
{
  ledcDetachPin(LED_PIN);
  ledcDetachPin(LED_PIN_G);
  ledcDetachPin(LED_PIN_B);
  ledPwmListo = false;
  pinMode(LED_PIN, OUTPUT);
  pinMode(LED_PIN_G, OUTPUT);
  pinMode(LED_PIN_B, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(LED_PIN_G, HIGH);
  digitalWrite(LED_PIN_B, HIGH);
}

// Las pantallas normales solo avisan del hashrate; el parpadeo lo hace actualizaLeds()
void manejandoLeds(float currentHashRate)
{
  ledHashRate = currentHashRate;
  ledUltimoManejo = millis();
}

// mascara: bit0 rojo, bit1 verde, bit2 azul
static void ledMascara(uint8_t m)
{
  ledSet(LED_PIN, 1, (m & 1) ? 255 : 0);
  ledSet(LED_PIN_G, 2, (m & 2) ? 255 : 0);
  ledSet(LED_PIN_B, 3, (m & 4) ? 255 : 0);
}

// Pitidos de los LEDs (valen en cualquier pantalla): hora en punto = pi pi, y media = piiii
#define PITIDO_CORTO_MS 70  // cada destello del "pi pi"
#define PITIDO_HUECO_MS 110 // silencio entre los dos
#define PITIDO_LARGO_MS 400 // el "piiii" de la y media

static bool m8axPitidoOn = false; // true mientras suena (nada mas toca los LEDs)
static bool m8axPitidoNoche = false;
static uint8_t m8axPitidoPaso = 0;
static uint8_t m8axPitidoTipo = 0; // 1 = hora en punto, 2 = y media
static unsigned long m8axPitidoT = 0;
static int32_t m8axPitidoSlot = -1;

/***********************************************************************
 *   ALTAVOZ - Conector de altavoz de la CYD (SC8002B, entrada = GPIO26)
 ***********************************************************************/
#define SND_PIN 26
#define SND_CANAL 4                    // LEDC: 0 = pantalla, 1-3 = LEDs, 4 = libre ( timer propio )
#define SND_FREQ 2000                  // Hz del pitido ( tono Casio )
#define SND_VOL_DIA 128                // 0-128 ( 128 = 50 % de duty = volumen máximo )
#define SND_VOL_NOCHE 12               // de 20:00 a 08:00 ( 0 = mudo de noche )
#define SND_BLOQUE_SUENA_DE_NOCHE true // el bloque minado suena a tope aunque sea de noche
#define SND_BLOQUE_REPITE_MS 30000UL   // repite el aviso hasta que toques la pantalla ( 0 = una sola vez )

struct SndNota
{
  uint16_t f; // Hz ( 0 = silencio )
  uint16_t ms;
};
enum
{
  SND_BLOQUE = 0,
  SND_TELEGRAM = 1
};
// pi pi pi
static const SndNota SND_P_BLOQUE[] = {{SND_FREQ, 80}, {0, 100}, {SND_FREQ, 80}, {0, 100}, {SND_FREQ, 80}};
// pi pi pi pi pi ( más cortito y más agudo )
static const SndNota SND_P_TELEGRAM[] = {{2400, 35}, {0, 55}, {2400, 35}, {0, 55}, {2400, 35}, {0, 55}, {2400, 35}, {0, 55}, {2400, 35}};

static bool sndListo = false;
static uint8_t sndCola[4];
static uint8_t sndNCola = 0;
static const SndNota *sndCur = nullptr;
static uint8_t sndLen = 0, sndIdx = 0, sndVolAct = 0;
static unsigned long sndT = 0;
static unsigned long sndBloqueUlt = 0;

// f = 0 o vol = 0 -> silencio ( el pin se queda en LOW, sin siseo )
static void sndNota(uint16_t f, uint8_t vol)
{
  if (!sndListo)
  {
    ledcSetup(SND_CANAL, SND_FREQ, 8);
    ledcAttachPin(SND_PIN, SND_CANAL);
    ledcWrite(SND_CANAL, 0);
    sndListo = true;
  }
  if (f == 0 || vol == 0)
  {
    ledcWrite(SND_CANAL, 0);
    return;
  }
  ledcSetup(SND_CANAL, f, 8); // cambia la frecuencia del timer 2, que es solo del altavoz
  ledcWrite(SND_CANAL, vol);
}

static bool sndEsNoche()
{
  const uint32_t e = (uint32_t)timeClient.getEpochTime();
  if (e < 1700000000UL)
    return false;
  struct tm ti;
  m8axGmtime(e, &ti);
  return (ti.tm_hour >= 20 || ti.tm_hour < 8);
}

static bool sosSonando = false; // la pantalla S O S está pitando ( hay que callarla en cuanto se sale de ella )

static void m8axSonidoPide(uint8_t id)
{
  if (sndNCola < 4)
    sndCola[sndNCola++] = id;
}

static void m8axSonidoTick()
{
  if (m8axPitidoOn)
    return; // la hora en punto y la y media mandan
  const unsigned long ahora = millis();
  if (sndCur)
  {
    if (ahora - sndT < sndCur[sndIdx].ms)
      return;
    sndT = ahora;
    if (++sndIdx >= sndLen)
    {
      sndCur = nullptr;
      sndNota(0, 0);
    }
    else
      sndNota(sndCur[sndIdx].f, sndVolAct);
    return;
  }
  if (sndNCola == 0)
    return;
  const uint8_t id = sndCola[0];
  for (uint8_t i = 1; i < sndNCola; i++)
    sndCola[i - 1] = sndCola[i];
  sndNCola--;
  const bool noche = sndEsNoche();
  if (id == SND_BLOQUE)
  {
    sndCur = SND_P_BLOQUE;
    sndLen = sizeof(SND_P_BLOQUE) / sizeof(SndNota);
    sndVolAct = (noche && !SND_BLOQUE_SUENA_DE_NOCHE) ? SND_VOL_NOCHE : SND_VOL_DIA;
  }
  else
  {
    sndCur = SND_P_TELEGRAM;
    sndLen = sizeof(SND_P_TELEGRAM) / sizeof(SndNota);
    sndVolAct = noche ? SND_VOL_NOCHE : SND_VOL_DIA;
  }
  sndIdx = 0;
  sndT = ahora;
  sndNota(sndCur[0].f, sndVolAct);
}

static void m8axLedsTodos(bool on)
{
  sndNota(SND_FREQ, on ? (m8axPitidoNoche ? SND_VOL_NOCHE : SND_VOL_DIA) : 0);
  if (ledPwmListo) // pantallas normales: PWM, respeta el brillo de noche
  {
    const uint8_t br = on ? (m8axPitidoNoche ? LED_BRILLO_NOCHE : LED_BRILLO_DIA) : 0;
    ledSet(LED_PIN, 1, br);
    ledSet(LED_PIN_G, 2, br);
    ledSet(LED_PIN_B, 3, br);
  }
  else // juegos: digitalWrite, sin niveles de brillo
  {
    digitalWrite(LED_PIN, on ? LOW : HIGH);
    digitalWrite(LED_PIN_G, on ? LOW : HIGH);
    digitalWrite(LED_PIN_B, on ? LOW : HIGH);
  }
}

static void m8axPitidoTick()
{
  const unsigned long ahora = millis();
  if (m8axPitidoOn)
  {
    const bool hora = (m8axPitidoTipo == 1);
    const unsigned long dur = (m8axPitidoPaso % 2 == 0) ? (hora ? PITIDO_CORTO_MS : PITIDO_LARGO_MS) : PITIDO_HUECO_MS;
    if (ahora - m8axPitidoT < dur)
      return;
    m8axPitidoT = ahora;
    m8axPitidoPaso++;
    if (m8axPitidoPaso >= (hora ? 3 : 1))
    {
      m8axLedsTodos(false);
      m8axPitidoOn = false;
    }
    else
      m8axLedsTodos(m8axPitidoPaso % 2 == 0);
    return;
  }

  static unsigned long ultChk = 0;
  if (ahora - ultChk < 250)
    return;
  ultChk = ahora;
  const uint32_t epoch = (uint32_t)timeClient.getEpochTime();
  if (epoch < 1700000000UL)
    return;
  const int32_t slot = (int32_t)(epoch / 1800UL);
  if (slot == m8axPitidoSlot)
    return;
  struct tm ti;
  m8axGmtime(epoch, &ti);
  if (ti.tm_min % 30 != 0)
    return;
  m8axPitidoSlot = slot;
  m8axPitidoTipo = (ti.tm_min == 0) ? 1 : 2;
  m8axPitidoNoche = (ti.tm_hour >= 20 || ti.tm_hour < 8);
  m8axPitidoPaso = 0;
  m8axPitidoT = ahora;
  m8axPitidoOn = true;
  m8axLedsTodos(true);
}

static void actualizaLeds()
{
  unsigned long ahora = millis();
  if (m8axPitidoOn)
    return; // mientras suena el pitido no se tocan los LEDs

  // Detectar bloque minado: solo si el contador SUBE con el minero encendido
  int v = mineria.valids.toInt();
  if (validosPrev >= 0 && v > validosPrev)
  {
    fiestaBloqueActiva = true;
    fiestaBloqueHasta = ahora + LED_FIESTA_BLOQUE_MS;
    bloqueAvisoActivo = true; // aviso en pantalla hasta que se toque
    bloqueAvisoIngles = false;
    bloqueAvisoUltimo = 0;
    m8axSonidoPide(SND_BLOQUE);
    sndBloqueUlt = ahora;
    Serial.println("M8AX - BLOQUE MINADO! Fiesta De LEDs 12 Horas");
  }
  validosPrev = v;
  if (bloqueAvisoActivo && SND_BLOQUE_REPITE_MS > 0 && ahora - sndBloqueUlt >= SND_BLOQUE_REPITE_MS)
  {
    sndBloqueUlt = ahora;
    m8axSonidoPide(SND_BLOQUE);
  }
  if (fiestaBloqueActiva && (long)(fiestaBloqueHasta - ahora) <= 0)
    fiestaBloqueActiva = false;

  // Si ninguna pantalla normal ha avisado hace poco (estamos en un juego), no tocar nada
  if (ledUltimoManejo == 0 || ahora - ledUltimoManejo > 2500)
    return;

  bool noche = false, finde = false, cumple = false;
  uint32_t epoch = (uint32_t)timeClient.getEpochTime();
  if (epoch > 1700000000)
  {
    struct tm ti;
    m8axGmtime((uint32_t)epoch, &ti);
    noche = (ti.tm_hour >= 20 || ti.tm_hour < 8);
    finde = (ti.tm_wday == 0 || ti.tm_wday == 5 || ti.tm_wday == 6); // dom, vie, sáb
    cumple = (ti.tm_mon == 2 && ti.tm_mday == 10);                   // 10 de marzo
  }

  static unsigned long ultimo = 0;
  static uint8_t paso = 0;
  static uint8_t color = 7;

  // 10 de marzo: los 3 LEDs a la vez, a tope, cambiando de color
  if (cumple)
  {
    if (ahora - ultimo < LED_MS_FIESTA)
      return;
    ultimo = ahora;
    paso++;
    if (paso % 8 == 0)
      color = 1 + esp_random() % 7;
    ledMascara((paso % 2 == 0) ? color : 0);
    return;
  }

  // Bloque minado: locura total durante 12 horas
  if (fiestaBloqueActiva)
  {
    if (ahora - ultimo < LED_MS_FIESTA)
      return;
    ultimo = ahora;
    ledMascara(esp_random() % 8);
    return;
  }

  // Modo normal: noche más tenue, fin de semana más rápido
  uint8_t br = noche ? LED_BRILLO_NOCHE : LED_BRILLO_DIA;
  unsigned long ms = finde ? LED_MS_FINDE : LED_MS_NORMAL;
  static unsigned long dbg = 0;
  if (ahora - dbg > 10000)
  {
    dbg = ahora;
    Serial.printf("M8AX - LEDs Noche=%d Finde=%d Br=%d Hash=%.1f\n", noche, finde, br, ledHashRate);
  }
  if (ahora - ultimo < ms)
    return;
  ultimo = ahora;
  paso++;

  if (ledHashRate > 900)
  {
    // Rojo, verde, azul, uno cada vez
    uint8_t p = paso % 3;
    ledSet(LED_PIN, 1, p == 0 ? br : 0);
    ledSet(LED_PIN_G, 2, p == 1 ? br : 0);
    ledSet(LED_PIN_B, 3, p == 2 ? br : 0);
  }
  else if (ledHashRate > 0)
  {
    // Azul fijo, rojo y verde parpadean a la vez
    bool on = (paso % 2 == 0);
    ledSet(LED_PIN_B, 3, br);
    ledSet(LED_PIN, 1, on ? br : 0);
    ledSet(LED_PIN_G, 2, on ? br : 0);
  }
  else
  {
    // Azul fijo, rojo parpadea
    ledSet(LED_PIN_B, 3, br);
    ledSet(LED_PIN_G, 2, 0);
    ledSet(LED_PIN, 1, (paso % 2 == 0) ? br : 0);
  }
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
    return "Numero Fuera De Rango";

  String unidades[] = {"cero", "uno", "dos", "tres", "cuatro", "cinco", "seis", "siete", "ocho", "nueve"};
  String especiales[] = {"Diez", "Once", "Doce", "Trece", "Catorce", "Quince",
                         "Dieciseis", "Diecisiete", "Dieciocho", "Diecinueve"};
  String decenas[] = {"", "", "Veinte", "Treinta", "Cuarenta", "Cincuenta",
                      "Sesenta", "Setenta", "Ochenta", "Noventa"};
  String centenas[] = {"", "Ciento", "Doscientos", "Trescientos", "Cuatrocientos",
                       "Quinientos", "Seiscientos", "Setecientos", "Ochocientos", "Novecientos"};

  if (num == 100)
    return "Cien"; // Caso especial
  if (num == 0)
    return "Cero";

  String resultado = "";

  // Si es la parte decimal y el número es menor que 10, agregar "Cero"

  if (esDecimal && num < 10)
  {
    resultado += "Cero ";
  }

  // Miles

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
    num %= 1000; // Eliminamos los miles
    if (num > 0)
      resultado += " ";
  }

  // Centenas

  if (num >= 100)
  {
    resultado += (num == 100) ? String("Cien") : capitalizar(centenas[num / 100]);
    num %= 100; // Eliminamos las centenas
    if (num > 0)
      resultado += " ";
  }

  // Decenas y unidades

  if (num >= 10 && num <= 19)
  {
    resultado += capitalizar(especiales[num - 10]); // Números entre 10 y 19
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
        resultado += "Veinti";
        if (num % 10 > 0)
          resultado += unidades[num % 10];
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

String quitarAcentos(String str)
{
  // Sustituir Letra De Izquierda Por Letra Derecha
  str.replace("á", "a");
  str.replace("é", "e");
  str.replace("í", "i");
  str.replace("ó", "o");
  str.replace("ú", "u");
  str.replace("Á", "A");
  str.replace("É", "E");
  str.replace("Í", "I");
  str.replace("Ó", "O");
  str.replace("Ú", "U");
  str.replace("ñ", "n");
  str.replace("Ñ", "N");
  str.replace("¿", ""); // Eliminar signos de interrogación al principio de la frase
  str.replace("¡", ""); // Eliminar signos de exclamación al principio de la frase
  return str;
}

void displayQuote(String quote)
{
  tft.setTextColor(TFT_WHITE); // Establecer color de texto
  // Pongo mi fuente antes de pintar: la pantalla anterior pudo dejar otra
  // grande en tft y la frase salia enorme al venir hacia atras
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextDatum(TL_DATUM);
  int numCaracteres = quote.length();
  // A tamaño 2 entran 26 por linea y 7 lineas sobre el pie: si no cabe
  // entera la pongo a tamaño 1
  if (numCaracteres <= 182)
  {
    tft.setTextSize(2);
  }
  else
  {
    tft.setTextSize(1);
  }
  tft.setCursor(0, 28);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  tft.setTextColor(colors[colorI]);
  tft.drawLine(0, 20, 320, 20, colors[colorI]); // Dibujar línea de (0, y) a (320, y)
  tft.print(quitarAcentos(quote));
  // Dejo la fuente como estaba para la siguiente pantalla
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextDatum(TL_DATUM);
  quote = "";
  quote.reserve(0);
  taskYIELD();
}

String getQuote()
{
  HTTPClient http;
  http.begin(serverName);
  http.addHeader("Content-Type", "application/json");
  String quote = "ERROR AL OBTENER LA CITA... Mi Lema Es - ( ... Por Muchas Vueltas Que Demos, Siempre Tendremos El Culo Atras ... )\n\n- M8AX"; // Valor por defecto en caso de error
  bool ok = false;
  for (int attempts = 1; attempts <= 5 && !ok; attempts++)
  {
    int code = http.GET();
    taskYIELD();
    if (code == HTTP_CODE_OK)
    {
      String payload = http.getString();
      DynamicJsonDocument doc(1024);
      DeserializationError err = deserializeJson(doc, payload);
      if (!err && doc["quote"].is<const char *>())
      {
        String quoteText = doc["quote"].as<String>();
        String author = doc["author"].as<String>();
        quote = "\"" + quoteText + "\"\n\n- " + author;
        Serial.println("M8AX - Frase Número - " + String(numfrases) + " - " + quote + " - " + String(quote.length()) + " Caracteres");
        ok = true;
      }
    }
    if (!ok)
    {
      Serial.println("M8AX - Error Al Recibir La Cita. Reintentando...");
      delay(1000);
    }
  }
  if (!ok)
    Serial.println("M8AX - Se Alcanzó El Número Máximo De Intentos...");
  http.end();
  return quote;
}

void dibujarPorcentajeLunar(int centroX, int centroY, int radio, float porcentaje)
{
  // Aseguramos que el porcentaje esté en un rango válido (0% a 100%)
  if (porcentaje < 0)
    porcentaje = 0;
  if (porcentaje > 100)
    porcentaje = 100;
  // Calculamos la posición horizontal hasta donde se debe rellenar
  int limiteX = centroX + (porcentaje / 100.0) * (2 * radio) - radio; // Punto X del límite
  // Dibujar el círculo completo con el color de fondo
  tft.fillCircle(centroX, centroY, radio, TFT_TRANSPARENT);
  // Dibujar el porcentaje iluminado horizontalmente
  for (int x = -radio; x <= radio; x++)
  { // Recorrer el ancho del círculo
    for (int y = -radio; y <= radio; y++)
    { // Recorrer la altura del círculo
      // Verificar si el punto está dentro del círculo
      if (x * x + y * y <= radio * radio)
      {
        // Verificar si el punto está dentro del porcentaje horizontal
        if (centroX + x <= limiteX)
        {
          tft.drawPixel(centroX + x, centroY + y, colors[colorIndex]); // Color del área iluminada
        }
      }
    }
  }
}

// ===================================================================================================
//  M8AX - FASE LUNAR EXACTA
//  Teoria lunar completa de Meeus ( Astronomical Algorithms, cap. 47: 60 terminos en longitud y distancia
//  y 60 en latitud ), Sol del cap. 25 y fraccion iluminada del cap. 48 ( con el angulo de fase real ).
//  Error de la Luna: menos de 10" en longitud y 4 km en distancia. El porcentaje iluminado queda
//  dentro de +-0,003 puntos, incluso en 2050 o 2100 ( usa tiempo dinamico, ΔT, y no una formula de 1980 ).
// ===================================================================================================
struct M8AXTermLR
{
  int8_t d, m, mp, f;
  int32_t l; // 0,000001 grados
  int32_t r; // 0,001 km
};
static const M8AXTermLR M8AX_LR[60] = {
    {0, 0, 1, 0, 6288774, -20905355}, {2, 0, -1, 0, 1274027, -3699111}, {2, 0, 0, 0, 658314, -2955968}, {0, 0, 2, 0, 213618, -569925}, {0, 1, 0, 0, -185116, 48888}, {0, 0, 0, 2, -114332, -3149}, {2, 0, -2, 0, 58793, 246158}, {2, -1, -1, 0, 57066, -152138}, {2, 0, 1, 0, 53322, -170733}, {2, -1, 0, 0, 45758, -204586}, {0, 1, -1, 0, -40923, -129620}, {1, 0, 0, 0, -34720, 108743}, {0, 1, 1, 0, -30383, 104755}, {2, 0, 0, -2, 15327, 10321}, {0, 0, 1, 2, -12528, 0}, {0, 0, 1, -2, 10980, 79661}, {4, 0, -1, 0, 10675, -34782}, {0, 0, 3, 0, 10034, -23210}, {4, 0, -2, 0, 8548, -21636}, {2, 1, -1, 0, -7888, 24208}, {2, 1, 0, 0, -6766, 30824}, {1, 0, -1, 0, -5163, -8379}, {1, 1, 0, 0, 4987, -16675}, {2, -1, 1, 0, 4036, -12831}, {2, 0, 2, 0, 3994, -10445}, {4, 0, 0, 0, 3861, -11650}, {2, 0, -3, 0, 3665, 14403}, {0, 1, -2, 0, -2689, -7003}, {2, 0, -1, 2, -2602, 0}, {2, -1, -2, 0, 2390, 10056}, {1, 0, 1, 0, -2348, 6322}, {2, -2, 0, 0, 2236, -9884}, {0, 1, 2, 0, -2120, 5751}, {0, 2, 0, 0, -2069, 0}, {2, -2, -1, 0, 2048, -4950}, {2, 0, 1, -2, -1773, 4130}, {2, 0, 0, 2, -1595, 0}, {4, -1, -1, 0, 1215, -3958}, {0, 0, 2, 2, -1110, 0}, {3, 0, -1, 0, -892, 3258}, {2, 1, 1, 0, -810, 2616}, {4, -1, -2, 0, 759, -1897}, {0, 2, -1, 0, -713, -2117}, {2, 2, -1, 0, -700, 2354}, {2, 1, -2, 0, 691, 0}, {2, -1, 0, -2, 596, 0}, {4, 0, 1, 0, 549, -1423}, {0, 0, 4, 0, 537, -1117}, {4, -1, 0, 0, 520, -1571}, {1, 0, -2, 0, -487, -1739}, {2, 1, 0, -2, -399, 0}, {0, 0, 2, -2, -381, -4421}, {1, 1, 1, 0, 351, 0}, {3, 0, -2, 0, -340, 0}, {4, 0, -3, 0, 330, 0}, {2, -1, 2, 0, 327, 0}, {0, 2, 1, 0, -323, 1165}, {1, 1, -1, 0, 299, 0}, {2, 0, 3, 0, 294, 0}, {2, 0, -1, -2, 0, 8752}};
struct M8AXTermB
{
  int8_t d, m, mp, f;
  int32_t b; // 0,000001 grados
};
static const M8AXTermB M8AX_B[60] = {
    {0, 0, 0, 1, 5128122}, {0, 0, 1, 1, 280602}, {0, 0, 1, -1, 277693}, {2, 0, 0, -1, 173237}, {2, 0, -1, 1, 55413}, {2, 0, -1, -1, 46271}, {2, 0, 0, 1, 32573}, {0, 0, 2, 1, 17198}, {2, 0, 1, -1, 9266}, {0, 0, 2, -1, 8822}, {2, -1, 0, -1, 8216}, {2, 0, -2, -1, 4324}, {2, 0, 1, 1, 4200}, {2, 1, 0, -1, -3359}, {2, -1, -1, 1, 2463}, {2, -1, 0, 1, 2211}, {2, -1, -1, -1, 2065}, {0, 1, -1, -1, -1870}, {4, 0, -1, -1, 1828}, {0, 1, 0, 1, -1794}, {0, 0, 0, 3, -1749}, {0, 1, -1, 1, -1565}, {1, 0, 0, 1, -1491}, {0, 1, 1, 1, -1475}, {0, 1, 1, -1, -1410}, {0, 1, 0, -1, -1344}, {1, 0, 0, -1, -1335}, {0, 0, 3, 1, 1107}, {4, 0, 0, -1, 1021}, {4, 0, -1, 1, 833}, {0, 0, 1, -3, 777}, {4, 0, -2, 1, 671}, {2, 0, 0, -3, 607}, {2, 0, 2, -1, 596}, {2, -1, 1, -1, 491}, {2, 0, -2, 1, -451}, {0, 0, 3, -1, 439}, {2, 0, 2, 1, 422}, {2, 0, -3, -1, 421}, {2, 1, -1, 1, -366}, {2, 1, 0, 1, -351}, {4, 0, 0, 1, 331}, {2, -1, 1, 1, 315}, {2, -2, 0, -1, 302}, {0, 0, 1, 3, -283}, {2, 1, 1, -1, -229}, {1, 1, 0, -1, 223}, {1, 1, 0, 1, 223}, {0, 1, -2, -1, -220}, {2, 1, -1, -1, -220}, {1, 0, 1, 1, -185}, {2, -1, -2, -1, 181}, {0, 1, 2, 1, -177}, {4, 0, -2, -1, 176}, {4, -1, -1, -1, 166}, {1, 0, 1, -1, -164}, {4, 0, 1, -1, 132}, {1, 0, -1, -1, -119}, {4, -1, 0, -1, 115}, {2, -2, 0, 1, 107}};

// Luna: longitud ( grados, equinoccio medio de la fecha ), latitud ( grados ) y distancia ( km ) para un instante
// dado como dia juliano en tiempo dinamico ( jde ).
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

// Sol ( Meeus cap. 25 ): longitud verdadera ( grados ) y distancia a la Tierra ( UA ).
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

// Fase para un instante en dia juliano de tiempo dinamico. angle = elongacion Luna-Sol ( 0 nueva, 180 llena ),
// percentLit = fraccion iluminada del disco ( 0 a 1 ) calculada con el angulo de fase real.
static moonData_t m8axFaseLunaJDE(double jde)
{
  double lm, bm, dm, ls, R;
  m8axLunaPos(jde, lm, bm, dm);
  m8axSolPos(jde, ls, R);
  ls -= 0.0056916 / R; // aberracion del Sol. La nutacion afecta igual a los dos y se cancela en la elongacion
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

// M8AX - Fase lunar a partir de un epoch en UTC ( en este fichero ya se le resta la zona horaria antes de llamar )
static moonData_t m8axFaseLuna(uint32_t ep)
{
  const double utc = (double)ep; // ya llega en UTC
  const double jd = utc / 86400.0 + 2440587.5;
  const double y = 2000.0 + (jd - 2451545.0) / 365.2425;
  double dT; // TT - UT en segundos ( Espenak y Meeus )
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

void obtenerNoticias()
{
  int total = 9;
  int inicio = esp_random() % total;
  bool hayNoticias = false;

  for (int intento = 0; intento < total && !hayNoticias; intento++)
  {
    HTTPClient http;
    int indice = (inicio + intento) % total;
    String urlnot = urls[indice];
    http.begin(urlnot);
    http.useHTTP10(true);
    int httpCode = http.GET();
    cadenanoti = "";
    if (httpCode == HTTP_CODE_OK)
    {
      WiFiClient *stream = http.getStreamPtr();
      stream->setTimeout(3000);
      Serial.println("M8AX - Noticias Obtenidas. Procesando...");
      int itemIndex = 0;

      while (itemIndex < 5)
      {
        if (!stream->find("<item>"))
          break;
        if (!stream->find("<title>"))
          break;

        String title = "";
        bool completo = false;
        uint32_t t0 = millis();

        while (millis() - t0 < 3000 && title.length() < 300)
        {
          if (!stream->available())
          {
            if (!http.connected())
              break;
            delay(1);
            continue;
          }
          title += (char)stream->read();
          if (title.endsWith("</title>"))
          {
            title.remove(title.length() - 8);
            completo = true;
            break;
          }
        }

        if (!completo)
          break;

        int cdataStart = title.indexOf("<![CDATA[");
        int cdataEnd = title.indexOf("]]>");
        if (cdataStart != -1 && cdataEnd != -1)
        {
          title = title.substring(cdataStart + 9, cdataEnd);
        }

        if (title.indexOf("Cointelegraph.com News") != -1)
        {
          continue;
        }

        Serial.println(String(itemIndex + 1) + ". " + title);
        cadenanoti += String(itemIndex + 1) + ". " + title + "\n\n";
        itemIndex++;
        taskYIELD();
      }

      if (itemIndex > 0)
      {
        hayNoticias = true;
        // Pongo mi fuente antes de pintar: Prices o Frase pudieron
        // dejar otra grande en tft y las noticias salian enormes
        tft.setFreeFont(NULL);
        tft.setTextFont(1);
        tft.setTextDatum(TL_DATUM);
        tft.setCursor(1, 26);
        tft.setTextSize(1);
        colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
        tft.setTextColor(colors[colorI]);
        tft.print(quitarAcentos(cadenanoti));
      }
      else
      {
        Serial.println("M8AX - No Se Encontraron Noticias Válidas.");
      }
      cadenanoti = "";
      cadenanoti.reserve(0);
    }
    else
    {
      Serial.println("M8AX - Error Al Obtener El Feed RSS. Código HTTP: " + String(httpCode));
    }

    http.end();
  }

  if (!hayNoticias)
  {
    Serial.println("M8AX - Ningún Feed Ha Dado Noticias.");
    // Pongo mi fuente antes de pintar: Prices o Frase pudieron
    // dejar otra grande en tft y las noticias salian enormes
    tft.setFreeFont(NULL);
    tft.setTextFont(1);
    tft.setTextDatum(TL_DATUM);
    tft.setCursor(1, 26);
    tft.setTextSize(1);
    colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
    tft.setTextColor(colors[colorI]);
    tft.print("POR MUCHAS VUELTAS QUE DEMOS, SIEMPRE TENDREMOS EL CULO ATRAS...");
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
      publicIP = ""; // no parece una IP, la descarto
  }

  http.end();
  return publicIP;
}

// ===== Salida Y Puesta De Sol (cálculo local, sin internet) =====
static char salidaypuesta[48] = "";

static void solHora(char *o, double t)
{
  t = fmod(t, 24.0);
  if (t < 0)
    t += 24.0;
  int h = (int)t;
  int mi = (int)((t - h) * 60.0 + 0.5);
  if (mi >= 60)
  {
    mi = 0;
    h = (h + 1) % 24;
  }
  snprintf(o, 6, "%02d:%02d", h, mi);
}

static void calcSol(double lat, double lng)
{
  salidaypuesta[0] = 0;
  uint32_t epoch = (uint32_t)timeClient.getEpochTime();
  if (epoch < 1700000000) // reloj sin poner
    return;
  struct tm ti;
  m8axGmtime((uint32_t)epoch, &ti);
  int year = ti.tm_year + 1900, month = ti.tm_mon + 1, day = ti.tm_mday;
  int a = (14 - month) / 12;
  int y = year + 4800 - a;
  int m = month + 12 * a - 3;
  double jd = day + (153 * m + 2) / 5 + 365.0 * y + y / 4 - y / 100 + y / 400 - 32045;
  double T = (jd - 2451545.0) / 36525.0;
  double L0 = fmod(280.46646 + T * (36000.76983 + T * 0.0003032), 360.0);
  double M = 357.52911 + T * (35999.05029 - 0.0001537 * T);
  double e = 0.016708634 - T * (0.000042037 + 0.0000001267 * T);
  double Mr = M * DEG_TO_RAD;
  double C = sin(Mr) * (1.914602 - T * (0.004817 + 0.000014 * T)) + sin(2 * Mr) * (0.019993 - 0.000101 * T) + sin(3 * Mr) * 0.000289;
  double omega = 125.04 - 1934.136 * T;
  double appLong = L0 + C - 0.00569 - 0.00478 * sin(omega * DEG_TO_RAD);
  double seconds = 21.448 - T * (46.815 + T * (0.00059 - T * 0.001813));
  double eps = 23.0 + (26.0 + seconds / 60.0) / 60.0 + 0.00256 * cos(omega * DEG_TO_RAD);
  double decl = asin(sin(eps * DEG_TO_RAD) * sin(appLong * DEG_TO_RAD));
  double yy = tan(eps / 2.0 * DEG_TO_RAD);
  yy = yy * yy;
  double L0r = L0 * DEG_TO_RAD;
  double eot = 4.0 * RAD_TO_DEG * (yy * sin(2 * L0r) - 2 * e * sin(Mr) + 4 * e * yy * sin(Mr) * cos(2 * L0r) - 0.5 * yy * yy * sin(4 * L0r) - 1.25 * e * e * sin(2 * Mr));
  double cosH = cos(90.833 * DEG_TO_RAD) / (cos(lat * DEG_TO_RAD) * cos(decl)) - tan(lat * DEG_TO_RAD) * tan(decl);
  if (cosH > 1)
  {
    strcpy(salidaypuesta, "El Sol No Sale Hoy ( Noche Polar )");
    return;
  }
  if (cosH < -1)
  {
    strcpy(salidaypuesta, "Sol Todo El Día ( Día Polar )");
    return;
  }
  double H = acos(cosH) * RAD_TO_DEG / 15.0;
  double noon = (720.0 - 4.0 * lng - eot) / 60.0;
  char s1[6], s2[6];
  solHora(s1, noon - H + Settings.Timezone);
  solHora(s2, noon + H + Settings.Timezone);
  snprintf(salidaypuesta, sizeof(salidaypuesta), "Sol ^ - %s | Sol v - %s", s1, s2);
}

std::pair<String, String> obtenerCiudadYTemperatura(const String &ip)
{
  String ciudad = "ERROR", temperatura = "ERROR";
  String latitud = "", longitud = "";
  HTTPClient http;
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
    ciudad = doc["city"].as<String>();
    if (!doc["lat"].isNull() && !doc["lon"].isNull())
    {
      latitud = String(doc["lat"].as<float>(), 6);
      longitud = String(doc["lon"].as<float>(), 6);
      calcSol(doc["lat"].as<double>(), doc["lon"].as<double>());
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
    // Open-Meteo: primero HTTP; si falla, HTTPS
    for (uint8_t intento = 0; intento < 2 && !obtenido; intento++)
    {
      bool seguro = (intento == 1);
      String urlTemp = String(seguro ? "https" : "http") + "://api.open-meteo.com/v1/forecast?latitude=" + latitud + "&longitude=" + longitud + "&current=temperature_2m";
      HTTPClient h2;
      WiFiClientSecure clientS;
      h2.setTimeout(8000);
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
          temperatura = String(buf); // mismo formato que wttr: +3°C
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

void obtenerLocYTemp()
{
  salidaypuesta[0] = 0;
  Tresultado.first.clear();
  Tresultado.second.clear();
  Tresultado.first.reserve(0);
  Tresultado.second.reserve(0);
  Tresultado = obtenerCiudadYTemperatura(getPublicIP());
}

/***************************************************************************
 *  M8AX - REPINTADO SIN PARPADEO
 *
 *  Antes, estas pantallas ( Datos Del Minero, Gracias, Frases Bitcoin, QR Bitcoin, Reloj Rico / No Rico,
 *  Gran Hash y Factorizacion Nerd ) borraban 320x170 o repintaban la imagen entera en cada actualizacion
 *  y volvian a escribirlo todo, y eso se veia como un parpadeo.
 *
 *  Ahora el fondo se pinta UNA sola vez al entrar en la pantalla y despues cada texto solo se borra
 *  cuando CAMBIA, y solo su propio rectangulo ( se restaura el fondo o se pone en negro ). Los textos que
 *  no cambian simplemente se vuelven a escribir encima ( con el color nuevo ) sin borrar nada.
 *
 *  Sin sprites ni buffers de pantalla: solo una tabla fija de M8_CAMPOS campos ( 16 bytes cada uno ).
 ***************************************************************************/
#define M8_CAMPOS 40
#define M8_ALTO 170 // zona que repintan estas pantallas ( debajo va la barra del pool )

struct M8Campo
{
  int16_t kx, ky;     // donde se pone el cursor ( identifica el campo )
  int16_t x, y, w, h; // rectangulo que ocupo la ultima vez
  uint32_t hash;      // hash del ultimo texto
};
static M8Campo m8Campos[M8_CAMPOS];
static uint8_t m8NCampos = 0;
static const uint16_t *m8Fondo = nullptr; // imagen de fondo ( nullptr = fondo negro )
static bool m8AgujaOk = false, m8RelojOk = false, m8LunaOk = false;
static int m8AgX = 0, m8AgY = 0, m8QrH = -1, m8QrM = -1, m8QrS = -1, m8RuidoLim = 0, m8DadoPrev = -1, m8MonedaPrev = -1;
static uint32_t m8RuidoSem = 0;
static float m8Ang[4];

// Se llama al entrar en la pantalla ( hasChangedScreen ), justo despues de pintar el fondo
static void m8Reset(const uint16_t *img)
{
  m8NCampos = 0;
  m8Fondo = img;
  m8AgujaOk = m8RelojOk = m8LunaOk = false;
  m8QrH = m8QrM = m8QrS = -1;
  m8RuidoLim = 0;
  m8DadoPrev = m8MonedaPrev = -1;
}

// Restaura el fondo ( imagen o negro ) solo en un rectangulo
static void m8Borra(int x, int y, int w, int h)
{
  if (x < 0)
  {
    w += x;
    x = 0;
  }
  if (y < 0)
  {
    h += y;
    y = 0;
  }
  if (x + w > 320)
    w = 320 - x;
  if (y + h > M8_ALTO)
    h = M8_ALTO - y;
  if (w <= 0 || h <= 0)
    return;
  if (!m8Fondo)
  {
    tft.fillRect(x, y, w, h, TFT_BLACK);
    return;
  }
  for (int r = 0; r < h; r++)
    tft.pushImage(x, y + r, w, 1, m8Fondo + (size_t)(y + r) * initWidth + x);
}

// Restaura el fondo solo a lo largo de una recta ( la aguja del reloj de KH/s )
static void m8BorraLinea(int x0, int y0, int x1, int y1)
{
  const int ya = (y0 < y1) ? y0 : y1, yb = (y0 < y1) ? y1 : y0;
  const int xmin = ((x0 < x1) ? x0 : x1) - 1, xmax = ((x0 < x1) ? x1 : x0) + 1;
  for (int y = ya; y <= yb; y++)
  {
    int xa, xb;
    if (y1 == y0)
    {
      xa = xmin;
      xb = xmax;
    }
    else
    {
      const float t0 = ((float)y - 0.5f - y0) / (float)(y1 - y0);
      const float t1 = ((float)y + 0.5f - y0) / (float)(y1 - y0);
      float xA = x0 + t0 * (x1 - x0), xB = x0 + t1 * (x1 - x0);
      if (xA > xB)
      {
        const float t = xA;
        xA = xB;
        xB = t;
      }
      xa = (int)floorf(xA) - 1;
      xb = (int)ceilf(xB) + 1;
      if (xa < xmin)
        xa = xmin;
      if (xb > xmax)
        xb = xmax;
    }
    m8Borra(xa, y, xb - xa + 1, 1);
  }
}

static uint32_t m8Hash(const String &s)
{
  uint32_t h = 2166136261u;
  for (unsigned int i = 0; i < s.length(); i++)
  {
    h ^= (uint8_t)s[i];
    h *= 16777619u;
  }
  return h ^ (uint32_t)s.length();
}

// Recibe lo que escribiria tft.print() y lo deja en un String ( mismo formato exacto )
struct M8Str : public Print
{
  String s;
  size_t write(uint8_t c) override
  {
    s += (char)c;
    return 1;
  }
};

// Rectangulo que ocupa un texto con fuente normal ( TFT_eSPI lo parte en lineas al llegar al borde derecho )
static void m8RectTxt(const String &s, int cx, int cy, int &rx, int &ry, int &rw, int &rh, int extra)
{
  const int sw = tft.width();
  const int w = tft.textWidth(s), h = tft.fontHeight();
  if (cx + w <= sw)
  {
    rx = cx;
    ry = cy;
    rw = w;
    rh = h;
    return;
  }
  const int n = s.length();
  int cw = (n > 0) ? (w + n - 1) / n : 6; // ancho de un caracter
  if (cw < 1)
    cw = 1;
  int n1 = (sw - cx) / cw; // caracteres que caben en la primera linea
  if (n1 < 0)
    n1 = 0;
  int nn = sw / cw; // y en las siguientes
  if (nn < 1)
    nn = 1;
  int lineas = 1;
  if (n > n1)
    lineas += (n - n1 + nn - 1) / nn;
  lineas += extra; // en fuentes de ancho variable el reparto en lineas es aproximado: una de margen
  rx = 0;
  ry = cy;
  rw = sw;
  rh = lineas * h;
}

// Rectangulo que ocupa un texto con fuente FreeFont ( el cursor Y es la linea base )
static void m8RectGfx(const GFXfont *f, int size, const String &s, int cx, int cy, int &rx, int &ry, int &rw, int &rh)
{
  const int first = pgm_read_word(&f->first), last = pgm_read_word(&f->last);
  GFXglyph *gl = (GFXglyph *)pgm_read_dword(&f->glyph);
  int ymin = 0, ymax = 0, xmin = 0;
  bool ini = false;
  for (unsigned int i = 0; i < s.length(); i++)
  {
    const int c = (uint8_t)s[i];
    if (c < first || c > last)
      continue;
    GFXglyph *g = &gl[c - first];
    const int yo = (int8_t)pgm_read_byte(&g->yOffset), hh = pgm_read_byte(&g->height), xo = (int8_t)pgm_read_byte(&g->xOffset);
    if (!ini)
    {
      ymin = yo;
      ymax = yo + hh;
      xmin = xo;
      ini = true;
    }
    else
    {
      if (yo < ymin)
        ymin = yo;
      if (yo + hh > ymax)
        ymax = yo + hh;
      if (xo < xmin)
        xmin = xo;
    }
  }
  if (xmin > 0)
    xmin = 0;
  const int w = tft.textWidth(s);
  rx = cx + xmin * size - 2;
  ry = cy + ymin * size - 2;
  rw = (cx + w + 4 * size) - rx;
  rh = (ymax - ymin) * size + 4;
}

// "Pluma" que sustituye a tft.setCursor / setTextSize / setTextColor / print en estas pantallas
struct M8Pen
{
  int cx = 0, cy = 0, gsz = 1;
  uint8_t fnt = 1;
  const GFXfont *gfx = nullptr;
  void setCursor(int x, int y)
  {
    cx = x;
    cy = y;
    tft.setCursor(x, y);
  }
  void setTextSize(uint8_t s)
  {
    gsz = s;
    tft.setTextSize(s);
  }
  void setTextColor(uint16_t c) { tft.setTextColor(c); }
  void setTextFont(uint8_t f)
  {
    gfx = nullptr;
    fnt = f;
    tft.setTextFont(f);
  }
  void setFreeFont(const GFXfont *f)
  {
    gfx = f;
    fnt = 1;
    tft.setFreeFont(f);
  }
  template <typename T>
  void print(const T &v);
};
static M8Pen m8p;

template <typename T>
void M8Pen::print(const T &v)
{
  // Reaplico mi fuente y tamaño: otra pantalla pudo dejar los suyos en tft
  if (gfx)
    tft.setFreeFont(gfx);
  else
  {
    tft.setFreeFont(NULL);
    tft.setTextFont(fnt);
  }
  tft.setTextSize(gsz);
  M8Str m;
  m.print(v);
  const String &s = m.s;
  int rx, ry, rw, rh;
  if (gfx)
    m8RectGfx(gfx, gsz, s, cx, cy, rx, ry, rw, rh);
  else
    m8RectTxt(s, cx, cy, rx, ry, rw, rh, (fnt != 1) ? 1 : 0);
  const uint32_t hs = m8Hash(s);
  M8Campo *c = nullptr;
  for (uint8_t i = 0; i < m8NCampos; i++)
    if (m8Campos[i].kx == cx && m8Campos[i].ky == cy)
    {
      c = &m8Campos[i];
      break;
    }
  bool cambio = true;
  int bx = rx, by = ry, bw = rw, bh = rh;
  if (c)
  {
    if (c->hash == hs && c->x == rx && c->y == ry && c->w == rw && c->h == rh)
      cambio = false; // mismo texto en el mismo sitio: solo se repinta encima
    else
    {
      const int x2 = (rx + rw > c->x + c->w) ? rx + rw : c->x + c->w;
      const int y2 = (ry + rh > c->y + c->h) ? ry + rh : c->y + c->h;
      bx = (rx < c->x) ? rx : c->x;
      by = (ry < c->y) ? ry : c->y;
      bw = x2 - bx;
      bh = y2 - by;
    }
  }
  else if (m8NCampos < M8_CAMPOS)
  {
    c = &m8Campos[m8NCampos++];
    c->kx = cx;
    c->ky = cy;
  }
  if (cambio)
    m8Borra(bx, by, bw, bh);
  if (c)
  {
    c->x = rx;
    c->y = ry;
    c->w = rw;
    c->h = rh;
    c->hash = hs;
  }
  tft.setCursor(cx, cy);
  tft.print(s);
  cx = tft.getCursorX();
  cy = tft.getCursorY();
}

// Barra de 3 de alto: pista arriba y abajo, y en el centro la parte llena y el resto de la pista ( sin borrarla antes )
static void m8Barra3(int x, int y, int total, int llena, uint16_t pista, uint16_t color)
{
  if (llena < 0)
    llena = 0;
  if (llena > total)
    llena = total;
  tft.fillRect(x, y - 1, total + 1, 1, pista);
  tft.fillRect(x, y + 1, total + 1, 1, pista);
  tft.fillRect(x, y, llena + 1, 1, color);
  if (total - llena > 0)
    tft.fillRect(x + llena + 1, y, total - llena, 1, pista);
}

// Barra gruesa: primero la parte llena y despues el resto de la pista ( sin borrarla antes )
static void m8BarraR(int x, int y, int w, int h, int llena, uint16_t pista, uint16_t color)
{
  if (llena < 0)
    llena = 0;
  if (llena > w)
    llena = w;
  if (llena > 0)
    tft.fillRect(x, y, llena, h, color);
  if (w - llena > 0)
    tft.fillRect(x + llena, y, w - llena, h, pista);
}

// Luna: mismo dibujo que dibujarPorcentajeLunar, pero por lineas y sin borrar antes el circulo
static void m8Luna(int cx, int cy, int r, float porcentaje)
{
  if (porcentaje < 0)
    porcentaje = 0;
  if (porcentaje > 100)
    porcentaje = 100;
  const int limiteX = cx + (porcentaje / 100.0) * (2 * r) - r;
  if (!m8LunaOk)
  {
    tft.fillCircle(cx, cy, r, TFT_TRANSPARENT);
    m8LunaOk = true;
  }
  for (int y = -r; y <= r; y++)
  {
    int dx = 0;
    while ((dx + 1) * (dx + 1) + y * y <= r * r)
      dx++;
    while (dx > 0 && dx * dx + y * y > r * r)
      dx--;
    const int a = cx - dx, b = cx + dx;
    const int lb = (b < limiteX) ? b : limiteX;
    if (lb >= a)
      tft.fillRect(a, cy + y, lb - a + 1, 1, colors[colorIndex]);
    const int ua = (a > limiteX + 1) ? a : limiteX + 1;
    if (b >= ua)
      tft.fillRect(ua, cy + y, b - ua + 1, 1, TFT_TRANSPARENT);
  }
}

static inline uint32_t m8Xor(uint32_t &s)
{
  s ^= s << 13;
  s ^= s >> 17;
  s ^= s << 5;
  return s;
}

void dibujaAnalogKH(float khs)
{
  int centerX = 160, centerY = 85, radius = 60;
  if (m8AgujaOk) // la aguja de la vez anterior se borra a lo largo de su recta ( no el reloj entero )
  {
    m8BorraLinea(centerX, centerY, m8AgX, m8AgY);
    m8AgujaOk = false;
  }
  m8p.setTextSize(1);
  tft.drawCircle(centerX, centerY, radius, TFT_WHITE);
  for (int i = 0; i < 360; i += 15)
  {
    float angle = (i - 90) * DEG_TO_RAD;
    int outerX = centerX + radius * cos(angle);
    int outerY = centerY + radius * sin(angle);
    int innerX = centerX + (radius - 5) * cos(angle);
    int innerY = centerY + (radius - 5) * sin(angle);
    if (i % 90 == 0)
    {
      innerX = centerX + (radius - 10) * cos(angle);
      innerY = centerY + (radius - 10) * sin(angle);
      tft.drawLine(innerX, innerY, outerX, outerY, TFT_WHITE);
    }
    else
    {
      tft.drawLine(innerX, innerY, outerX, outerY, TFT_WHITE);
    }
    if (i % 90 == 0)
    {
      m8p.setTextColor(TFT_WHITE);
      int textX = centerX + (radius - 20) * cos(angle); // Coordenadas para el texto
      int textY = centerY + (radius - 20) * sin(angle);
      m8p.setCursor(textX - 5, textY - 5); // Ajustar el texto
      if (i == 0)
      {
        m8p.setCursor(textX - 12, textY - 5); // 4 cifras ( 24 px ): se mueve 12 px a la izquierda para centrarlas en la raya
        m8p.print("1000");                    // arriba ( 12h, 0° ): 1000 KH/s, es la vuelta completa
      }
      else if (i == 90)
      {
        m8p.setCursor(textX - 11, textY - 3); // 2 px más abajo: centrado con la raya de las 3
        m8p.print("250");                     // derecha ( 3h, 90° ): 250 KH/s
      }
      else if (i == 180)
      {
        m8p.setCursor(textX - 9, textY - 1); // 3 cifras ( 18 px ): 9 px a la izquierda para centrarlas, y 4 px más abajo para igualar el hueco con el 1000
        m8p.print("500");                    // abajo ( 6h, 180° ): 500 KH/s
      }
      else if (i == 270)
      {
        m8p.setCursor(textX - 5, textY - 3); // 2 px más abajo: centrado con la raya de las 9
        m8p.print("750");                    // izquierda ( 9h, 270° ): 750 KH/s
      }
    }
  }

  // No dibujar la aguja si khs es 0
  if (khs == 0)
  {
    return;
  }

  // Escala: 1000 KH/s = 360° ( vuelta completa ), o sea 0.36° por cada KH/s
  //   0 KH/s  =   0° desde las 12 ( arriba )                  -> -90° en pantalla
  // 250 KH/s  =  90° ( las 3, derecha )                       ->   0° en pantalla
  // 500 KH/s  = 180° ( las 6, abajo )                         ->  90° en pantalla
  // 750 KH/s  = 270° ( las 9, izquierda )                     -> 180° en pantalla
  // 1000 KH/s = 360° ( vuelta completa, otra vez arriba )     -> 270° en pantalla
  float angle = -90.0f + constrain(khs, 0.0f, 1000.0f) * 0.36f; // en pantalla 0° es la derecha y se gira en sentido horario

  // Convertir el ángulo a radianes
  float radianes = angle * DEG_TO_RAD;

  // Coordenadas de la punta de la aguja (calculada a partir del ángulo)
  int agujaX = centerX + radius * cos(radianes), agujaY = centerY + radius * sin(radianes);
  m8AgX = agujaX;
  m8AgY = agujaY;
  m8AgujaOk = true;

  // Dibujar la aguja
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  tft.drawLine(centerX, centerY, agujaX, agujaY, TFT_GREENYELLOW); // Dibuja la aguja
  m8p.setCursor(142, 96);
  m8p.setTextSize(1);
  m8p.setTextColor(colors[colorI]);
  m8p.print(String(khs, khs >= 999.995f ? 1 : 2)); // 6 caracteres como máximo ( 986.00 / 1003.4 ), igual que el monitor
  m8p.setCursor(142, 105);
  m8p.print(" KH/s");
}

void dibujaQR(String data, int xPos, int yPos, int qrSize, int color)
{
  QRCode qrcode;
  uint8_t qrcodeData[qrcode_getBufferSize(3)]; // Tamaño del QR, nivel 3

  // Inicializa el QR con los datos
  qrcode_initText(&qrcode, qrcodeData, 3, 0, data.c_str());

  // Tamaño real del QR en módulos
  int qrRealSize = qrcode.size;

  // Calcular el tamaño de cada bloque (módulo) según el tamaño total deseado
  int blockSize = qrSize / qrRealSize;

  // Dibujar los módulos (pixeles) del QR en la pantalla
  for (int y = 0; y < qrRealSize; y++)
  {
    for (int x = 0; x < qrRealSize; x++)
    {
      // Si es un módulo negro, dibujarlo
      if (qrcode_getModule(&qrcode, x, y))
      {
        tft.fillRect(xPos + x * blockSize, yPos + y * blockSize, blockSize, blockSize, color);
      }
      // Si es un módulo blanco, NO hacer nada (deja el fondo transparente)
    }
  }
}

const char *evaluarRSSI(const String &rssiStr)
{
  int rssi = rssiStr.toInt();
  if (rssi >= -50)
  {
    return "******";
  }
  else if (rssi >= -60)
  {
    return "*****";
  }
  else if (rssi >= -70)
  {
    return "****";
  }
  else if (rssi >= -80)
  {
    return "***";
  }
  else if (rssi >= -90)
  {
    return "**";
  }
  else
  {
    return "*";
  }
}

void relojAnalogicoM8AX(int hours, int minutes, int seconds)
{
  // Definir área específica para el reloj (parte superior)
  const int clockWidth = 320;
  const int clockHeight = 170;
  const int clockAreaX = (tft.width() - clockWidth) / 2; // Centrado horizontal
  const int clockAreaY = 0;                              // Parte superior

  // Calcular centro y radio del reloj dentro del área designada
  const int centerX = clockAreaX + clockWidth / 2;
  const int centerY = clockAreaY + clockHeight / 2;
  const int clockRadius = min(clockWidth, clockHeight) * 0.45; // 45% del área

  // Función interna para dibujar manecillas
  auto drawHand = [&](float angle, int length, uint16_t color, int width)
  {
    int endX = centerX + length * cos(angle);
    int endY = centerY + length * sin(angle);

    if (width > 1)
    {
      float perpAngle = angle + PI / 2;
      float dx = (width / 2) * cos(perpAngle);
      float dy = (width / 2) * sin(perpAngle);

      tft.fillTriangle(
          centerX + dx, centerY + dy,
          centerX - dx, centerY - dy,
          endX - dx, endY - dy,
          color);
      tft.fillTriangle(
          centerX + dx, centerY + dy,
          endX - dx, endY - dy,
          endX + dx, endY + dy,
          color);
    }
    else
    {
      tft.drawLine(centerX, centerY, endX, endY, color);
    }
  };

  // Sin borrar el reloj entero: solo se apagan las manecillas de la vez anterior y todo lo demas se repinta encima
  if (m8RelojOk)
  {
    drawHand(m8Ang[0], clockRadius * 0.35, TFT_BLACK, 3);
    drawHand(m8Ang[1], clockRadius * 0.5, TFT_BLACK, 5);
    drawHand(m8Ang[2], clockRadius * 0.7, TFT_BLACK, 3);
    drawHand(m8Ang[3], clockRadius * 0.85, TFT_BLACK, 1);
  }

  // Dibujar círculos del reloj
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  tft.drawCircle(centerX, centerY, clockRadius, colors[colorI]);
  colorIndex = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  tft.drawCircle(centerX, centerY, clockRadius * 0.4, colors[colorIndex]);

  // Dibujar marcas de horas (12)
  for (int i = 0; i < 12; i++)
  {
    float angle = i * PI / 6;
    int markLength = (i % 3 == 0) ? 12 : 8; // Marcas más largas cada 3 horas
    tft.drawLine(
        centerX + (clockRadius - markLength) * cos(angle),
        centerY + (clockRadius - markLength) * sin(angle),
        centerX + clockRadius * cos(angle),
        centerY + clockRadius * sin(angle),
        TFT_WHITE);
  }

  // Dibujar marcas de minutos (60)
  for (int i = 0; i < 60; i++)
  {
    if (i % 5 != 0)
    { // Saltar donde ya hay marcas de hora
      float angle = i * PI / 30;
      tft.drawPixel(
          centerX + (clockRadius - 5) * cos(angle),
          centerY + (clockRadius - 5) * sin(angle),
          TFT_WHITE);
    }
  }

  // Dibujar marcas de 24 horas
  for (int i = 0; i < 24; i++)
  {
    float angle = i * PI / 12;
    if (i % 6 == 0)
    { // Marcas más visibles cada 6 horas
      tft.drawLine(
          centerX + (clockRadius * 0.4 - 6) * cos(angle),
          centerY + (clockRadius * 0.4 - 6) * sin(angle),
          centerX + clockRadius * 0.4 * cos(angle),
          centerY + clockRadius * 0.4 * sin(angle),
          TFT_CYAN);
    }
    else
    {
      tft.drawPixel(
          centerX + (clockRadius * 0.4 - 4) * cos(angle),
          centerY + (clockRadius * 0.4 - 4) * sin(angle),
          TFT_CYAN);
    }
  }

  // Calcular ángulos con movimiento suave
  float hourAngle = (hours % 12 + minutes / 60.0) * PI / 6 - PI / 2;
  float minuteAngle = (minutes + seconds / 60.0) * PI / 30 - PI / 2;
  float secondAngle = seconds * PI / 30 - PI / 2;
  float hour24Angle = hours * PI / 12 - PI / 2;

  // Dibujar manecillas
  drawHand(hour24Angle, clockRadius * 0.35, TFT_CYAN, 3); // Manecilla 24h azul
  drawHand(hourAngle, clockRadius * 0.5, TFT_WHITE, 5);   // Hora blanca
  drawHand(minuteAngle, clockRadius * 0.7, TFT_WHITE, 3); // Minuto blanco
  drawHand(secondAngle, clockRadius * 0.85, TFT_RED, 1);  // Segundo rojo
  m8Ang[0] = hour24Angle;
  m8Ang[1] = hourAngle;
  m8Ang[2] = minuteAngle;
  m8Ang[3] = secondAngle;
  m8RelojOk = true;

  // Dibujar centro del reloj
  tft.fillCircle(centerX, centerY, 5, TFT_RED);
}

const char *obtenerEstadoTemperatura(int temperatura)
{
  if (temperatura <= 45)
  {
    return "Temperatura Baja";
  }
  else if (temperatura >= 46 && temperatura <= 65)
  {
    return "Temperatura Normal";
  }
  else if (temperatura >= 66 && temperatura <= 75)
  {
    return "Temperatura Alta";
  }
  else
  {
    return "Temperatura Muy Alta";
  }
}

void drawCenteredText(const char *text, int y, int delayTime)
{
  int screenWidth = tft.width();         // Ancho de la pantalla
  int textWidth = tft.textWidth(text);   // Ancho del texto
  int x = (screenWidth - textWidth) / 5; // Posición X para centrar el texto

  // Efecto de escritura letra por letra
  for (int i = 0; i < strlen(text); i++)
  {
    colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
    tft.setTextColor(colors[colorI], TFT_BLACK);
    tft.drawChar(text[i], x, y, 2);          // Dibuja una letra
    x += tft.textWidth(String(text[i])) + 5; // Ajusta la posición X para la siguiente letra
    delay(delayTime);                        // Retardo para el efecto
  }
}

void television()
{
  int barWidth = (esp_random() % (41 - 5)) + 5; // Genera un número entre 5 y 40
  int speed = (esp_random() % (26 - 5)) + 5;    // Genera un número entre 5 y 25

  // Barras horizontales
  for (int y = 0; y < tft.height(); y += barWidth)
  {
    colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
    tft.fillRect(0, y, tft.width(), barWidth, colors[colorI]);
    delay(speed);
    tft.fillRect(0, y, tft.width(), barWidth, TFT_BLACK);
  }

  // Barras verticales
  for (int x = 0; x < tft.width(); x += barWidth)
  {
    colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
    tft.fillRect(x, 0, barWidth, tft.height(), colors[colorI]);
    delay(speed);
    tft.fillRect(x, 0, barWidth, tft.height(), TFT_BLACK);
  }

  // Barras diagonales (de esquina a esquina)
  for (int i = 0; i < tft.width() + tft.height(); i += barWidth)
  {
    colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
    tft.drawLine(i, 0, 0, i, colors[colorI]); // Diagonal de arriba a la izquierda
    delay(speed);
    tft.drawLine(i, 0, 0, i, TFT_BLACK); // Borrar la línea
  }

  for (int i = 0; i < tft.width() + tft.height(); i += barWidth)
  {
    colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
    tft.drawLine(tft.width() - i, tft.height(), tft.width(), tft.height() - i, colors[colorI]); // Diagonal de abajo a la derecha
    delay(speed);
    tft.drawLine(tft.width() - i, tft.height(), tft.width(), tft.height() - i, TFT_BLACK); // Borrar la línea
  }

  // Finalizar con la pantalla en negro
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  int numeroSaludo = (esp_random() % 10) + 1;
  tft.setTextColor(colors[colorI], TFT_BLACK);
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(7);

  if (colorI % 2 == 0)
  {
    tft.setCursor(80, 90);
    (numeroSaludo % 2 == 0) ? tft.print("HOLA") : tft.print("EYEY");
  }
  else
  {
    tft.setCursor(60, 90);
    (numeroSaludo % 2 == 0) ? tft.print("HELLO") : tft.print("KAIXO");
  }

  tft.setTextSize(1);
}

void cortinas2()
{
  int centerX = tft.width() / 2;  // Centro de la pantalla en X
  int centerY = tft.height() / 2; // Centro de la pantalla en Y

  for (int i = 0; i <= centerX; i++)
  {
    // Dibuja líneas verticales que se alejan del centro
    tft.drawFastVLine(centerX - i, 0, tft.height(), TFT_BLACK); // Izquierda
    tft.drawFastVLine(centerX + i, 0, tft.height(), TFT_BLACK); // Derecha
    delay(10);                                                  // Ajusta la velocidad de la animación
  }
}

void cortinas()
{
  tft.fillScreen(TFT_BLACK); // Fondo negro
  cortinas2();
  drawCenteredText("M 8 A X", 50, 100);
  drawCenteredText("NerdMiner V2", 90, 100);
  drawCenteredText("V  10 . 03 . 77", 130, 100);
  delay(500);
  television();
  delay(1000);
  tft.setTextSize(1);
}

void M8AXTicker()
{
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(colors[colorI], TFT_BLACK);
  tft.setTextSize(2);
  drawCenteredText("M v I i I a X", 50, 100);
  drawCenteredText("NerdMiner V2", 90, 100);
  drawCenteredText("V  10 . 03 . 77", 130, 100);
  delay(500);
  television();
  delay(1000);
  tft.setTextSize(1);
}

// Nieve generica. Reserva RAM solo mientras dura y la libera al acabar.
// pausaMs = 0 -> pausa aleatoria 1..20 ms por vuelta
// colorCadaPixel = true -> color aleatorio en cada pixel
static void nevarCopos(int n, uint32_t ms, int vel, int pausaMs, bool colorCadaPixel)
{
  uint16_t *buf = (uint16_t *)malloc(n * 2 * sizeof(uint16_t));
  if (!buf)
  {
    delay(ms); // sin memoria: no hay nieve, pero no se cuelga
    return;
  }
  uint16_t *x = buf;
  uint16_t *y = buf + n;

  for (int i = 0; i < n; i++)
  {
    x[i] = esp_random() % 320;
    y[i] = esp_random() % 240;
  }
  unsigned long startTimeNev = millis();
  while (millis() - startTimeNev < ms)
  {
    for (int i = 0; i < n; i++)
    {
      tft.drawPixel(x[i], y[i], TFT_BLACK);
      y[i] += (esp_random() % vel) + 1;
      if (y[i] > 240)
      {
        y[i] = 0;
        x[i] = esp_random() % 320;
      }
      if (colorCadaPixel)
        colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
      tft.drawPixel(x[i], y[i], colors[colorI]);
    }
    delay(pausaMs ? pausaMs : (int)(esp_random() % 20 + 1));
  }
  free(buf);
}

void nevar3()
{
  tft.fillScreen(TFT_BLACK);
  nevarCopos(500, 2000, 5, 0, true);
  M8AXTicker();
}

void M8AXTicker2()
{
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(colors[colorI], TFT_BLACK);
  tft.setTextSize(2);
  drawCenteredText("B T C  M I N E R", 50, 100);
  drawCenteredText("NerdMiner V2", 90, 100);
  drawCenteredText("V  10 . 03 . 77", 130, 100);
  delay(500);
  television();
  delay(1000);
  tft.setTextSize(1);
}

void M8AXTicker3()
{
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(colors[colorI], TFT_BLACK);
  tft.setTextSize(2);
  drawCenteredText("M I N E  T E C H", 50, 100);
  drawCenteredText("NerdMiner V2", 90, 100);
  drawCenteredText("V  10 . 03 . 77", 130, 100);
  delay(500);
  television();
  delay(1000);
  tft.setTextSize(1);
}

void M8AXTicker4()
{
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(colors[colorI], TFT_BLACK);
  tft.setTextSize(2);
  drawCenteredText("I M O D   T E C H", 50, 100);
  drawCenteredText("NerdMiner V2", 90, 100);
  drawCenteredText("V  10 . 03 . 77", 130, 100);
  delay(500);
  television();
  delay(1000);
  tft.setTextSize(1);
}

void M8AXTicker5()
{
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(colors[colorI], TFT_BLACK);
  tft.setTextSize(2);
  drawCenteredText("E H D  -  M D D D", 50, 100);
  drawCenteredText("NerdMiner V2", 90, 100);
  drawCenteredText("V  10 . 03 . 77", 130, 100);
  delay(500);
  television();
  delay(1000);
  tft.setTextSize(1);
}

void animacionInicio()
{
  tft.fillScreen(TFT_BLACK); // Pantalla en negro
  int centroX = tft.width() / 2;
  int centroY = tft.height() / 2;
  int maxRadio = min(centroX, centroY);

  // Efecto de círculos concéntricos

  for (int r = 5; r < maxRadio; r += 5)
  {
    colorIndex = esp_random() % (sizeof(colors) / sizeof(colors[0]));
    tft.drawCircle(centroX, centroY, r, colors[colorIndex]);
    delay(20);
  }

  // Efecto de destello

  for (int i = 0; i < 3; i++)
  {
    colorIndex = esp_random() % (sizeof(colors) / sizeof(colors[0]));
    tft.fillScreen(colors[colorIndex]);
    delay(50);
    colorIndex = esp_random() % (sizeof(colors) / sizeof(colors[0]));
    tft.fillScreen(colors[colorIndex]);
    delay(50);
  }

  // Mostrar el texto principal

  tft.setTextColor(TFT_BLACK, colors[colorIndex]);
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(3);
  tft.drawString("M8AX", centroX, centroY - 20);
  tft.setTextSize(2);
  tft.drawString("MINADOR DE BTC", centroX, centroY + 20);
  delay(750); // Mantiene el mensaje en pantalla

  // Finalizar con la animación television

  television();
  delay(1000);
  tft.setTextSize(1);
}

void nevar()
{
  tft.fillScreen(TFT_BLACK); // Fondo negro (puedes cambiarlo)
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  nevarCopos(400, 5000, 4, 35, false);

  tft.fillScreen(TFT_BLACK);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  tft.setTextColor(colors[colorI], TFT_BLACK);
  tft.setTextDatum(MC_DATUM);                // Centra el texto
  tft.setFreeFont(FSB18);                    // Fuente grande (cambia si es necesario)
  tft.drawString("VAMOS A MINAR", 159, 100); // Texto en el centro
  delay(1500);
  tft.setFreeFont(NULL);
}

void nevar2()
{
  tft.fillScreen(TFT_BLACK); // Fondo negro (puedes cambiarlo)
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  nevarCopos(600, 5000, 5, 25, false);

  tft.fillScreen(TFT_BLACK);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  tft.setTextColor(colors[colorI], TFT_BLACK);
  tft.setTextDatum(MC_DATUM);                  // Centra el texto
  tft.setFreeFont(FSB18);                      // Fuente grande (cambia si es necesario)
  tft.drawString("LIBERTY BITCOIN", 159, 100); // Texto en el centro
  delay(1500);
  tft.setFreeFont(NULL);
}

// Nieve + felicitación ( Navidad y Año Nuevo ). Copos 100 / 200 como en el tDisplay
void nevarFelicita(const char *texto, int copos, int pausaMs)
{
  if (copos > 200)
    copos = 200;
  tft.fillScreen(TFT_BLACK);
  uint16_t *buf = (uint16_t *)malloc(copos * 2 * sizeof(uint16_t));
  if (buf)
  {
    uint16_t *x = buf;
    uint16_t *y = buf + copos;
    for (int i = 0; i < copos; i++)
    {
      x[i] = esp_random() % 320;
      y[i] = esp_random() % 240;
    }
    int vel = (copos > 100) ? 5 : 4;
    unsigned long inicio = millis();
    while (millis() - inicio < 5000)
    {
      for (int i = 0; i < copos; i++)
      {
        tft.fillRect(x[i], y[i], 2, 2, TFT_BLACK);
        y[i] += (esp_random() % vel) + 1;
        if (y[i] >= 240)
        {
          y[i] = 0;
          x[i] = esp_random() % 318;
        }
        tft.fillRect(x[i], y[i], 2, 2, TFT_WHITE);
      }
      delay(pausaMs);
    }
    free(buf);
  }
  else
  {
    delay(5000); // sin memoria: sin nieve, pero dura lo mismo
  }
  tft.fillScreen(TFT_BLACK);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  tft.setTextColor(colors[colorI], TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.setFreeFont(FSB18);
  tft.drawString(texto, 160, 85);
  delay(1500);
  tft.setFreeFont(NULL);
  tft.setTextDatum(TL_DATUM);
  hasChangedScreen = true;
}

int calcularPrimerDia(int dia, int mes, int anio)
{
  // Si el mes es enero o febrero, se ajusta como en el algoritmo de Zeller
  if (mes == 1)
  {
    mes = 13;
    anio--;
  }
  if (mes == 2)
  {
    mes = 14;
    anio--;
  }
  // Cálculo según la fórmula de Zeller
  int q = dia;
  int m = mes;
  int k = anio % 100;
  int j = anio / 100;
  int h = (q + (13 * (m + 1)) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;
  // Ajuste del valor de h para alinear correctamente los días de la semana
  // La fórmula de Zeller devuelve 0 = sábado, 1 = domingo, ..., 6 = viernes
  // Queremos que 0 sea domingo, 1 sea lunes, ..., 6 sea sábado
  h = (h + 5) % 7;
  return h;
}

String obtenerNombreMes(int mes)
{
  switch (mes)
  {
  case 1:
    return "Enero";
  case 2:
    return "Febrero";
  case 3:
    return "Marzo";
  case 4:
    return "Abril";
  case 5:
    return "Mayo";
  case 6:
    return "Junio";
  case 7:
    return "Julio";
  case 8:
    return "Agosto";
  case 9:
    return "Septiembre";
  case 10:
    return "Octubre";
  case 11:
    return "Noviembre";
  case 12:
    return "Diciembre";
  default:
    return "Mes Invalido";
  }
}

void mostrarCalendario(int dia, int mes, int anio, int h1, int h2, int m1, int m2)
{
  // Calcular el primer día del mes usando la función calcularPrimerDia
  int primerDia = calcularPrimerDia(1, mes, anio); // El día 1 del mes
  // Días de la semana
  String diasSemana[7] = {"LUN", "MAR", "MIE", "JUE", "VIE", "SAB", "DOM"};
  // Número de días en el mes (esto debe tenerse en cuenta para cada mes)
  int diasDelMes = 31; // Por defecto, asumir 31 días
  if (mes == 4 || mes == 6 || mes == 9 || mes == 11)
    diasDelMes = 30; // Meses con 30 días
  if (mes == 2)
  { // Febrero, comprobar si es bisiesto
    if ((anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0))
    {
      diasDelMes = 29; // Año bisiesto
    }
    else
    {
      diasDelMes = 28; // Año no bisiesto
    }
  }
  // Mostrar los días de la semana
  for (int i = 0; i < 7; i++)
  {
    tft.setCursor(20 + (i * 40), 10);
    tft.setTextColor(TFT_WHITE);
    tft.setTextSize(1);
    tft.print(diasSemana[i]);
  }
  // Mostrar los días del mes
  int x = primerDia * 40;
  int y = 30;
  for (int i = 1; i <= diasDelMes; i++)
  {
    // Si es el primer día, comenzamos en la posición correcta según el primer día del mes
    int diaDeLaSemana = (primerDia + i - 1) % 7;
    // Imprimir el día
    tft.setCursor(20 + x, y);
    tft.setTextSize(1);
    tft.setTextColor(TFT_WHITE);
    if (i == dia)
    {
      tft.setTextColor(TFT_YELLOW);
      tft.setTextSize(2);
    }
    else if (diaDeLaSemana == 5 || diaDeLaSemana == 6)
    {
      tft.setTextColor(TFT_ORANGE);
    }
    else
    { // Días regulares
      tft.setTextColor(TFT_WHITE);
    }
    tft.print(i);
    // Mover a la siguiente columna
    x += 40;
    // Si hemos llegado al final de la fila (7 días), pasamos a la siguiente fila
    if (x >= 7 * 40)
    {
      x = 0;
      y += 20;
    }
  }
  colorIndex = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  String mesecillo = String(obtenerNombreMes(mes));
  tft.setTextColor(colors[colorIndex]);
  tft.setTextSize(3);
  tft.setCursor(5, 145);
  tft.print(mesecillo + " " + String(anio));
  tft.setCursor(290, 11);
  tft.print(String(h1));
  tft.setCursor(290, 41);
  tft.print(String(h2));
  tft.setCursor(290, 71);
  tft.print("-");
  tft.setCursor(290, 101);
  tft.print(String(m1));
  tft.setCursor(290, 131);
  tft.print(String(m2));
  tft.setCursor(280, 158);
  tft.setTextSize(1);
  tft.print(mineria.currentHashRate);
}

const char *factorize(uint32_t number)
{
  char buffer[20];       // Buffer temporal para formatear factores
  uint32_t factors[16];  // Almacena factores primos
  uint8_t exponents[16]; // Almacena exponentes
  uint8_t count = 0;     // Número de factores encontrados

  // Si número menor que 2
  if (number < 2)
  {
    strcpy(result, number == 0 ? "0 ( SIN FACTORES )" : "1 ( SIN FACTORES )");
    return result;
  }

  // Factorización por 2
  if (number % 2 == 0)
  {
    factors[count] = 2;
    exponents[count] = 0;
    while (number % 2 == 0)
    {
      number >>= 1; // Dividir por 2 usando desplazamiento de bits
      exponents[count]++;
    }
    count++;
  }

  // Factorización por divisores impares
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

  // Si el número restante es primo
  if (number > 1)
  {
    factors[count] = number;
    exponents[count] = 1;
    count++;
  }

  // Construir la cadena de resultado
  result[0] = '\0'; // Inicializar el buffer de resultado
  for (uint8_t i = 0; i < count; i++)
  {
    if (i > 0)
    {
      strcat(result, " * "); // Separador
    }
    if (exponents[i] == 1)
    {
      sprintf(buffer, "%u", factors[i]);
    }
    else
    {
      sprintf(buffer, "%ue%u", factors[i], exponents[i]); // Formato "2e3"
    }
    strcat(result, buffer);
  }

  // Verificar si el número era primo
  if (count == 1 && exponents[0] == 1)
  {
    strcat(result, " ( PRIMO )");
  }
  return result;
}

const char *convertirTiempo(uint32_t segundos)
{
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

uint32_t segundosDesdeCompilacion()
{
  struct tm compileTime = {0};
  char fechaHoraCompilacion[25];
  snprintf(fechaHoraCompilacion, sizeof(fechaHoraCompilacion), "%s %s", __DATE__, __TIME__);
  strptime(fechaHoraCompilacion, "%b %d %Y %H:%M:%S", &compileTime);
  uint32_t compiledEpoch = m8axMktime(&compileTime);
  uint32_t currentEpoch = (uint32_t)timeClient.getEpochTime();
  if (currentEpoch < compiledEpoch)
    return 0;
  return (uint32_t)(currentEpoch - compiledEpoch);
}

// Codifica un byte para URL ( igual que urlEncode, el espacio sale como + ): escribe 1 o 3 caracteres en o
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

bool enviarMensajeATelegram(const String &mensaje)
{
  bool ok = false;
  // Verificar y reconectar WiFi si es necesario
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("M8AX - Reconectando WiFi...");
    WiFi.disconnect();
    WiFi.reconnect();
    delay(5000); // Espera para reconectar

    // Si después del intento sigue sin conexión, salir de la función

    if (WiFi.status() != WL_CONNECTED)
    {
      Serial.println("M8AX - No Se Pudo Reconectar WiFi...");
      return false;
    }
  }

  // Se cuenta cuánto ocupará el cuerpo ya codificado ( hace falta para Content-Length )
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
    // Sin bloques grandes de RAM: se envía por trozos pequeños desde la pila
    bool fallo = client.write((const uint8_t *)head.c_str(), head.length()) != head.length();
    head = "";
    if (!fallo)
      fallo = client.write((const uint8_t *)cab.c_str(), cab.length()) != cab.length();
    uint8_t trozo[264];
    size_t k = 0;
    for (size_t i = 0; i < n && !fallo; i++)
    {
      k += tgCodifica((uint8_t)m[i], (char *)trozo + k);
      if (k >= 256)
      {
        fallo = client.write(trozo, k) != k;
        k = 0;
      }
    }
    if (!fallo && k)
      fallo = client.write(trozo, k) != k;

    // Telegram a veces tarda en contestar ( la red está ocupada con el minero ): se espera hasta 12 s
    unsigned long t0 = millis();
    while (!client.available() && client.connected() && millis() - t0 < 12000)
    {
      delay(10);
    }
    String estado = client.readStringUntil('\n');
    bool sinRespuesta = !fallo && estado.length() == 0; // se envió todo pero no contestó a tiempo
    bool acepto = !fallo && estado.indexOf(" 200") > 0;
    String resto;
    if (!acepto && !sinRespuesta)
    {
      // Solo si falla de verdad: lee un trozo de la respuesta para ver el motivo ( máx. 600 bytes )
      unsigned long t1 = millis();
      while ((client.available() || client.connected()) && millis() - t1 < 1500 && resto.length() < 600)
      {
        while (client.available() && resto.length() < 600)
          resto += (char)client.read();
        delay(5);
      }
    }
    client.stop();
    if (acepto)
    {
      Serial.println("M8AX - Mensaje Enviado A Telegram...");
      sumatele += 1;
      ok = true;
    }
    else if (sinRespuesta)
    {
      // El mensaje se mandó entero; Telegram lo suele recibir aunque no conteste a tiempo.
      // Se da por enviado para no reintentar a los 5 minutos y que no salga repetido.
      Serial.println("M8AX - Mensaje Enviado A Telegram ( Sin Confirmación A Tiempo )...");
      sumatele += 1;
      ok = true;
    }
    else
    {
      estado.trim();
      if (fallo)
        Serial.println("M8AX - Se Cortó La Conexión Mientras Se Enviaba El Mensaje...");
      Serial.println("M8AX - Telegram No Lo Aceptó - Respuesta: [" + estado + "]");
      if (resto.length())
        Serial.println("M8AX - Detalle: " + resto);
    }
  }
  else
  {
    Serial.println("M8AX - Error De Conexión, Mensaje A Telegram Falló...");
    client.flush();
    client.stop();
  }
  if (ok)
    m8axSonidoPide(SND_TELEGRAM);
  return ok;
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

std::string obtenerDiaSemana(const std::string &fecha)
{
  static const char *diasem[] = {"Dom", "Lun", "Mar", "Mie", "Jue", "Vie", "Sab"};
  int dia = 1, mes = 1, anio = 1970;
  if (sscanf(fecha.c_str(), "%d/%d/%d", &dia, &mes, &anio) != 3)
    return "???";
  const int32_t dd = m8axDiasDesdeCivil(anio, mes, dia); // sin time_t: vale tambien despues de 2038
  int wd = (4 + dd) % 7;
  if (wd < 0)
    wd += 7;
  return diasem[wd];
}

String lunitaporc(String currentDate, String currentTime)
{
  moonData_t moon;
  int dia = currentDate.substring(0, 2).toInt();
  int mes = currentDate.substring(3, 5).toInt();
  int anio = currentDate.substring(6, 10).toInt();
  int hora = currentTime.substring(0, 2).toInt();
  int minuto = currentTime.substring(3, 5).toInt();
  unsigned long segundo = timeClient.getSeconds();

  struct tm timeinfo;
  timeinfo.tm_year = anio - 1900; // Año desde 1900
  timeinfo.tm_mon = mes - 1;      // Mes (0 = enero)
  timeinfo.tm_mday = dia;         // Día del mes
  timeinfo.tm_hour = hora;        // Hora
  timeinfo.tm_min = minuto;       // Minutos
  timeinfo.tm_sec = segundo;      // Segundos
  timeinfo.tm_isdst = -1;         // Automático DST

  // Convertir a epoch sin signo (sin time_t, vale despues de 2038)
  uint32_t cadenaDeTiempo = m8axMktime(&timeinfo);

  // Obtener fase de la luna
  moon = m8axFaseLuna(cadenaDeTiempo - (uint32_t)(3600L * Settings.Timezone));
  double porcentajeIluminado = moon.percentLit * 100;

  // Formatear texto
  char porcentajeTexto[10];
  snprintf(porcentajeTexto, sizeof(porcentajeTexto), "%.3f%%", porcentajeIluminado);

  return "Luna Ilu. Al - " + String(porcentajeTexto);
}

#include <new>
#define SD_CS 5
#define SD_SCK 18
#define SD_MISO 19
#define SD_MOSI 23
#define SD_BUS HSPI // la pantalla va por VSPI, así que la SD va por HSPI. Si no monta, prueba con VSPI

static SPIClass sdSPI(SD_BUS); // bus aparte del de la pantalla (pines 18/19/23/5 de la placa)
static bool sdOk = false;
static bool sdGuardadoCiclo = false;
static unsigned long sdFalloEn = 0;
static bool sdSinTarjeta = false; // true = la ranura está vacía ( no tiene sentido reintentar )
#define SD_COLA_MAX 2             // mensajes que esperan a la SD en RAM ( si la SD no vuelve, se pierde el más antiguo )
static String *sdCola[SD_COLA_MAX] = {nullptr, nullptr};
static uint8_t sdColaN = 0;
static unsigned long sdColaUltimo = 0;
static uint8_t sdUltimoCMD0 = 0xFF; // última respuesta de la tarjeta al CMD0 ( 0x01 = bien, 0xFF = no contesta )
static uint8_t sdFallosN = 0;       // fallos seguidos de "no hay tarjeta": solo tras 3 se da por ranura vacía

/**************************************************************************
 *
 *   Pone el reloj interno del ESP32 con la hora de NTP antes de tocar la
 *   SD. Sin esto todo lo que se crea sale con fecha de 1980 en la tarjeta
 *   y el servidor web no la enseña.
 *
 **************************************************************************/
static const uint32_t M8AX_SALTO_56A = 1767225600UL; // 56 años = 20454 dias ( 2 ciclos de 28: mismo calendario ). Reloj de la SD valido hasta 2094
static void sdPonHora()
{
  uint32_t ahora = (uint32_t)timeClient.getEpochTime();
  if (ahora < 1700000000UL)
    return;
  // Reloj del sistema (solo lo usa la SD para la fecha de los archivos): time_t llega a 2147483647 ( 19/01/2038 ).
  // Despues de esa fecha se le restan 56 años: el calendario se repite igual ( mismos dias de la semana y bisiestos ),
  // asi la fecha de los archivos sigue avanzando en vez de dar la vuelta a 1901. webFecha() los suma de nuevo al mostrarlos.
  // Los nombres de archivo salen de m8axGmtime, no de aqui.
  struct timeval tv;
  tv.tv_sec = (time_t)((ahora > 0x7FFFFFFFUL) ? (ahora - M8AX_SALTO_56A) : ahora);
  tv.tv_usec = 0;
  settimeofday(&tv, NULL);
}

// Prueba rápida: manda CMD0 a la tarjeta. Si contesta 0x01 hay tarjeta; si no, la ranura está vacía
static bool sdHayTarjeta()
{
  sdSPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);
  sdSPI.beginTransaction(SPISettings(400000, MSBFIRST, SPI_MODE0));
  for (int i = 0; i < 10; i++)
    sdSPI.transfer(0xFF); // 80 pulsos con CS alto
  digitalWrite(SD_CS, LOW);
  // si la tarjeta sigue ocupada escribiendo, MISO está a 0: espero a que suelte ( máx. 500 ms )
  uint32_t t0 = millis();
  while (sdSPI.transfer(0xFF) != 0xFF && millis() - t0 < 500)
    ;
  const uint8_t cmd0[6] = {0x40, 0x00, 0x00, 0x00, 0x00, 0x95};
  for (int i = 0; i < 6; i++)
    sdSPI.transfer(cmd0[i]);
  uint8_t r = 0xFF;
  for (int i = 0; i < 100 && (r & 0x80); i++) // un R1 válido tiene el bit 7 a 0
    r = sdSPI.transfer(0xFF);
  digitalWrite(SD_CS, HIGH);
  sdSPI.transfer(0xFF);
  sdSPI.endTransaction();
  sdSPI.end();
  sdUltimoCMD0 = r;
  return r == 0x01;
}

static bool sdMonta(bool forzar = false)
{
  sdPonHora();
  if (sdOk)
    return true;
  if (!forzar && pantallaPesadaActiva())
    return false; // pantalla gorda: montar la SD cuesta ~27 KB y el minero se queda sin RAM
  if (!forzar && sdFalloEn && millis() - sdFalloEn < 60000UL)
    return false;
  uint32_t antes = ESP.getFreeHeap();
  hSPI.end(); // libera el bus del táctil
  bool hay = false;
  for (int k = 0; k < 5 && !hay; k++) // 5 pruebas por si una falla de casualidad
  {
    hay = sdHayTarjeta();
    if (!hay)
      delay(50);
  }
  if (!hay)
  {
    Serial.printf("M8AX - SD: No Hay Tarjeta En La Ranura ( CMD0 Respuesta 0x%02X )\n", sdUltimoCMD0);
    if (++sdFallosN >= 3) // un fallo suelto no cuenta como ranura vacía
      sdSinTarjeta = true;
    sdFalloEn = millis() | 1;
    hSPI.begin(TOUCH_CLK, TOUCH_MISO, TOUCH_MOSI, ETOUCH_CS);
    pinMode(SD_CS, OUTPUT);
    digitalWrite(SD_CS, HIGH); // devuelve el bus al táctil
    return false;
  }
  sdSinTarjeta = false; // hay tarjeta: si falla el montaje, sí se reintenta
  sdFallosN = 0;
  // 3 intentos, cada uno más despacio: a 20 MHz alguna tarjeta o cable falla de vez en cuando
  static const uint32_t VEL_RAPIDA[3] = {20000000, 10000000, 4000000}; // servidor web ( sdMonta() sin forzar ): descargas rápidas
  static const uint32_t VEL_LENTA[3] = {4000000, 4000000, 1000000};    // grabar Telegram ( sdMonta(true) ): pocos KB, manda la fiabilidad
  const uint32_t *VEL = forzar ? VEL_LENTA : VEL_RAPIDA;
  for (int i = 0; i < 3 && !sdOk; i++)
  {
    esp_vfs_fat_unregister_path("/sd");
    sdSPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
    sdOk = SD.begin(SD_CS, sdSPI, VEL[i]);
    if (!sdOk)
    {
      Serial.printf("M8AX - SD: Intento %d A %u MHz Falló ( Heap Libre %u | Max Bloque %u )\n", i + 1, (unsigned)(VEL[i] / 1000000), (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMaxAllocHeap());
      SD.end();
      esp_vfs_fat_unregister_path("/sd");
      sdSPI.end();
      delay(60);
    }
  }
  if (!sdOk)
  {
    sdFalloEn = millis() | 1;
    hSPI.begin(TOUCH_CLK, TOUCH_MISO, TOUCH_MOSI, ETOUCH_CS);
    pinMode(SD_CS, OUTPUT);
    digitalWrite(SD_CS, HIGH);
  }
  else
    sdFalloEn = 0;
  if (sdOk && !SD.exists("/-M8AX-NerdMinerV2-PG-M8AX-Logs"))
    SD.mkdir("/-M8AX-NerdMinerV2-PG-M8AX-Logs");
  Serial.printf("M8AX - SD %s (RAM Usada: %d Bytes)\n", sdOk ? "Montada" : "No Encontrada", (int)(antes - ESP.getFreeHeap()));
  return sdOk;
}

// Comprueba si hay tarjeta puesta ( solo CMD0, sin montar: casi no gasta RAM ).
// Si no hay, deja la SD desmontada y marca la ranura como vacia. Si hay, la marca como buena.
static bool sdPresencia()
{
  hSPI.end(); // libera el bus del tactil para sondear la tarjeta
  bool hay = false;
  for (int k = 0; k < 8 && !hay; k++) // 8 pruebas por si una falla de casualidad
  {
    hay = sdHayTarjeta();
    if (!hay)
      delay(80);
  }
  if (!hay)
  {
    if (sdOk)
    {
      SD.end(); // sin tarjeta: se desmonta
      sdOk = false;
    }
    sdSinTarjeta = true;
  }
  else
  {
    sdSinTarjeta = false;
    sdFallosN = 0;
  }
  hSPI.begin(TOUCH_CLK, TOUCH_MISO, TOUCH_MOSI, ETOUCH_CS); // el bus vuelve al tactil
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);
  Serial.printf("M8AX - SD: %s\n", hay ? "Tarjeta Puesta" : "Sin Tarjeta ( Desmontada )");
  return hay;
}

String sdEspacioTexto()
{
  if (!sdMonta(true))
    return "Espacio Libre En La MicroSD - SIN TARJETA";
  uint32_t t0 = millis();
  uint64_t total = SD.totalBytes();
  uint64_t usado = SD.usedBytes();
  Serial.printf("M8AX - SD UsedBytes Tardó %lu ms\n", (unsigned long)(millis() - t0));
  uint64_t libre = total > usado ? total - usado : 0;
  String r = "Espacio Libre En La MicroSD - " + String((unsigned long)(libre / 1048576ULL)) + "/" + String((unsigned long)(total / 1048576ULL)) + " MB";
  SD.end(); // se desmonta antes de enviar a Telegram: no ocupa RAM durante la conexión segura
  sdSPI.end();
  hSPI.begin(TOUCH_CLK, TOUCH_MISO, TOUCH_MOSI, ETOUCH_CS);
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH); // devuelve el bus al táctil
  sdOk = false;
  return r;
}

bool sdGuardaTelegram(const String &texto)
{
  uint32_t epoch = (uint32_t)timeClient.getEpochTime();
  if (epoch < 1700000000) // aun sin hora de internet, no se guarda
  {
    Serial.println("M8AX - SD: Aún Sin Hora De Internet, No Se Guarda...");
    return false;
  }
  struct tm ti_buf;
  m8axGmtime((uint32_t)epoch, &ti_buf);
  struct tm *ti = &ti_buf;
  const int anio = ti->tm_year + 1900, mes = ti->tm_mon, dia = ti->tm_mday;
  static const char *MESES[12] = {"Enero", "Febrero", "Marzo", "Abril", "Mayo", "Junio", "Julio", "Agosto", "Septiembre", "Octubre", "Noviembre", "Diciembre"};
  const size_t esperado = texto.length() + 2;
  bool ok = false;
  // Hasta 3 intentos completos: cada uno desmonta, monta de nuevo ( forzado, sin esperar el minuto de castigo ) y escribe
  const int maxInt = sdSinTarjeta ? 1 : 3; // la última vez la ranura estaba vacía: un solo intento, sin parones
  for (int intento = 1; intento <= maxInt && !ok; intento++)
  {
    if (!sdMonta(true))
    {
      if (sdSinTarjeta && intento == maxInt) // ranura vacía
        return false;
      Serial.printf("M8AX - SD: No Monta ( Intento %d De 3 )\n", intento);
      delay(200);
      continue;
    }
    char carpetaAnio[64];
    snprintf(carpetaAnio, sizeof(carpetaAnio), "/-M8AX-NerdMinerV2-PG-M8AX-Logs/M8AX-%04d", anio);
    char carpeta[96];
    snprintf(carpeta, sizeof(carpeta), "%s/M8AX-%s", carpetaAnio, MESES[mes]);
    bool carpetasOk = (SD.exists(carpetaAnio) || SD.mkdir(carpetaAnio)) && (SD.exists(carpeta) || SD.mkdir(carpeta));
    char nombre[128];
    nombre[0] = 0;
    File w; // solo se abre si las carpetas existen: en la raíz de la tarjeta no se escribe nada
    if (carpetasOk)
    {
      snprintf(nombre, sizeof(nombre), "%s/M8AX-Telegram-%04d%02d%02d.TxT", carpeta, anio, mes + 1, dia);
      w = SD.open(nombre, FILE_APPEND);
    }
    if (w)
    {
      size_t escritos = w.print(texto);
      escritos += w.print("\n\n");
      w.flush();
      w.close();
      if (escritos == esperado)
      {
        ok = true;
        Serial.println("M8AX - Telegram Guardado En La SD...");
      }
      else
        Serial.printf("M8AX - SD: Escritura Incompleta ( %u De %u Bytes ) - Intento %d De 3\n", (unsigned)escritos, (unsigned)esperado, intento);
    }
    else
      Serial.printf("M8AX - SD: No Se Pudo Crear La Carpeta O Abrir El Archivo ( Intento %d De 3 )\n", intento);
    SD.end();
    sdSPI.end();
    hSPI.begin(TOUCH_CLK, TOUCH_MISO, TOUCH_MOSI, ETOUCH_CS);
    pinMode(SD_CS, OUTPUT);
    digitalWrite(SD_CS, HIGH); // devuelve el bus al táctil
    sdOk = false;
    if (!ok)
      delay(200);
  }
  if (!ok)
    Serial.printf("M8AX - ###### NO SE PUDO GUARDAR EN LA SD ###### ( Heap Libre %u | Max Bloque %u )\n", (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMaxAllocHeap());
  return ok;
}

// Cola de mensajes que esperan a la SD. Cada mensaje vive en el heap solo hasta que se graba
static void sdEncola(const String &t)
{
  if (sdColaN >= SD_COLA_MAX)
  {
    Serial.println("M8AX - SD: Cola Llena, Se Descarta El Mensaje Más Antiguo...");
    delete sdCola[0];
    for (uint8_t i = 1; i < SD_COLA_MAX; i++)
      sdCola[i - 1] = sdCola[i];
    sdCola[--sdColaN] = nullptr;
  }
  String *p = new (std::nothrow) String(t);
  if (!p || p->length() != t.length())
  {
    Serial.println("M8AX - SD: Sin RAM Para La Cola, Mensaje Perdido...");
    delete p;
    return;
  }
  sdCola[sdColaN++] = p;
}

// Graba lo que haya en cola, el más antiguo primero. Se para en el primer fallo y se reintenta luego
static void sdVuelcaCola()
{
  while (sdColaN)
  {
    if (!sdGuardaTelegram(*sdCola[0]))
    {
      sdColaUltimo = millis();
      Serial.printf("M8AX - SD: %u Mensaje(s) En Cola, Se Reintentará...\n", (unsigned)sdColaN);
      return;
    }
    delete sdCola[0];
    for (uint8_t i = 1; i < sdColaN; i++)
      sdCola[i - 1] = sdCola[i];
    sdCola[--sdColaN] = nullptr;
  }
}

/***************************************************************************
 *  SERVIDOR WEB DE LA MICROSD
 *
 *  Monta la SD solo cuando entra una petición y la desmonta al terminar,
 *  así el bus SPI vuelve al táctil. Lista carpetas primero y archivos
 *  después, con tamaño en B / KB / MB / GB, fecha de modificación,
 *  migas de pan para navegar y un pie con espacio usado y libre de la
 *  tarjeta y datos del ESP32. El CSS vive en flash y todo se manda por
 *  trozos directamente desde buffers de pila, sin String ni copias.
 ***************************************************************************/
static WebServer web(80);

#define WEB_USER "M8AX-Minero"
#define WEB_PASS "MinaTuPasta"
#define WEB_RAM_MIN 16000

// Solo mi pagina manda esta cabecera: una web ajena no puede ponerla sin CORS y aqui no se concede
static bool webCsrfOk() { return web.header("X-M8AX") == "1"; }

static const char WEB_CSS[] PROGMEM =
    "<!doctype html><meta charset=utf-8>"
    "<meta name=viewport content='width=device-width,initial-scale=1'>"
    "<title>M8AX-NerdminerV2-PG-M8AX &middot; MicroSD</title>"
    "<link id=ic rel=icon>"
    "<style>"
    "body{margin:0;font:15px system-ui,sans-serif;background:#0f1419;color:#d7dde4;position:relative;overflow-x:hidden}"
    "#network{position:fixed;inset:0;width:100%;height:100%;pointer-events:none;z-index:0}"
    "main{max-width:760px;margin:auto;padding:14px;position:relative;z-index:1}"
    "h1{font-size:18px;margin:0 0 10px;color:#f7931a}"
    "a{color:#6cb6ff;text-decoration:none}"
    ".m{padding:8px 10px;background:#1a212b;border-radius:8px;margin-bottom:8px;word-break:break-all}"
    ".r{display:flex;align-items:center;gap:8px;padding:9px 10px;border-bottom:1px solid #222b36}"
    ".r:hover{background:#1a212b}"
    ".b{display:inline-block;padding:6px 12px;background:#f7931a;color:#0f1419;border-radius:6px;cursor:pointer;margin-right:8px}"
    ".n{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}"
    ".s{color:#8b98a5;font-size:12px;white-space:nowrap}"
    "select{width:100%;padding:8px;margin-bottom:8px;background:#0f1419;color:#d7dde4;border:1px solid #f7931a;border-radius:6px;font:inherit}"
    "@media(max-width:560px){"
    ".r{flex-wrap:wrap}"
    ".n{flex:1 1 calc(100% - 60px)}"
    ".n+.s{margin-left:28px}"
    "}"
    ".f{margin-top:12px;color:#8b98a5;font-size:12px;line-height:1.7}"
    ".h{display:flex;align-items:center;gap:12px;margin-bottom:10px}"
    ".h img{height:42px}.h h1{margin:0}"
    ".h a{display:flex;align-items:center;cursor:pointer}"
    "</style>"
    "<canvas id=network></canvas>"
    "<main><div class=h>"
    "<a id=ml target=_blank rel=noopener>"
    "<img id=lg onerror=\"this.style.display='none'\">"
    "</a>"
    "<h1>M8AX-NerdminerV2-PG-M8AX &middot; MicroSD</h1></div>"
    "<script>"

    /* LOGOTIPO Y FAVICON */
    "var u='https://m8ax.github.io/MvIiIaX-NerdMiner_V2-DeV/webflash/m8axweb'+(1+Math.floor(Math.random()*2))+'.png';"
    "document.getElementById('lg').src=u;document.getElementById('ic').href=u;"

    /* WEBS ALEATORIAS */
    "var webs=["
    "'https://youtube.com/m8ax',"
    "'https://opensea.io/es/m8ax',"
    "'https://oncyber.io/m8ax',"
    "'https://m8ax.github.io/MvIiIaX-NerdMiner_V2-DeV/',"
    "'https://github.com/m8ax',"
    "'https://odysee.com/@m8ax'"
    "];"
    "document.getElementById('ml').href=webs[Math.floor(Math.random()*webs.length)];"
    "function bx(a,f){"
    "var n=a.parentNode.querySelector('a.n'),p=new URL(n.href).searchParams.get(f?'d':'p');"
    "if(!confirm((f?'Borrar Carpeta Y Todo Su Contenido:\\n':'Borrar Archivo:\\n')+p))return false;"
    "fetch('/x?p='+encodeURIComponent(p),{method:'POST',headers:{'X-M8AX':'1'}})"
    ".then(function(r){return r.text().then(function(t){if(!r.ok)alert(t);location.reload()})})"
    ".catch(function(){alert('Error')});"
    "return false}"
    "function sb(i){"
    "var fs=i.files,t=fs.length,n=0,d=i.closest('.m').dataset.d,u=document.getElementById('us');"
    "if(!t)return;"
    "function s(){"
    "if(n>=t){location.reload();return}"
    "u.textContent='Subiendo '+(n+1)+'/'+t+' ...';"
    "var f=fs[n],fd=new FormData();fd.append('f',f,f.name);"
    "fetch('/u?d='+d+'&r='+encodeURIComponent(f.webkitRelativePath||f.name),{method:'POST',headers:{'X-M8AX':'1'},body:fd})"
    ".then(function(r){if(r.ok){n++;s()}else r.text().then(function(m){alert(m);location.reload()})})"
    ".catch(function(){alert('Error');location.reload()})}"
    "s()}"
    "function rm(){"
    "if(!confirm('¿Reiniciar El Minero?'))return;"
    "fetch('/r',{method:'POST',headers:{'X-M8AX':'1'}})"
    ".then(function(){document.body.innerHTML='<p style=padding:20px>Reiniciando... Recarga La Página En Unos 30 Segundos...<br><br><br>Mientras... Si Te Apetece, Puedes Ver Mi Canal De Youtube Y Suscribirte xD - <a href=\"https://youtube.com/m8ax\" target=\"_blank\" rel=\"noopener noreferrer\">https://youtube.com/m8ax</a></p>'})"
    ".catch(function(){alert('Error')})}"
    "function tg(s){"
    "fetch('/t?v='+s.value,{method:'POST',headers:{'X-M8AX':'1'}})"
    ".then(function(r){return r.text().then(function(t){alert(r.ok?'Guardado. Envío Cada '+s.options[s.selectedIndex].text:t)})})"
    ".catch(function(){alert('Error')})}"
    "function ps(s){"
    "fetch('/s?n='+s.value,{method:'POST',headers:{'X-M8AX':'1'}})"
    ".then(function(r){if(!r.ok)r.text().then(function(t){alert(t)})})"
    ".catch(function(){alert('Error')})}"
    "function lz(){"
    "fetch('/l',{method:'POST',headers:{'X-M8AX':'1'}})"
    ".then(function(r){return r.text()})"
    ".then(function(t){document.getElementById('lz').textContent=t=='ON'?'Apagar Pantalla':'Encender Pantalla'})"
    ".catch(function(){alert('Error')});"
    "return false}"
    "function pq(){"
    "fetch('/p',{method:'POST',headers:{'X-M8AX':'1'}})"
    ".then(function(r){return r.text()})"
    ".then(function(t){document.getElementById('pq').textContent=t=='ON'?'Parar Parpadeo':'Parpadear 60 s'})"
    ".catch(function(){alert('Error')});"
    "return false}"
    "function ld(){"
    "fetch('/led',{method:'POST',headers:{'X-M8AX':'1'}})"
    ".then(function(r){return r.text()})"
    ".then(function(t){document.getElementById('ld').textContent=t=='ON'?'Apagar LEDs':'Encender LEDs'})"
    ".catch(function(){alert('Error')});"
    "return false}"
    "function nc(){"
    "fetch('/n',{method:'POST',headers:{'X-M8AX':'1'}})"
    ".then(function(r){return r.text()})"
    ".then(function(t){document.getElementById('nc').textContent=t})"
    ".catch(function(){alert('Error')});"
    "return false}"
    "function au(){"
    "fetch('/a',{method:'POST',headers:{'X-M8AX':'1'}})"
    ".then(function(r){return r.text()})"
    ".then(function(t){document.getElementById('au').textContent=t=='ON'?'Parar Automático':'Activar Automático'})"
    ".catch(function(){alert('Error')});"
    "return false}"
    "var bt=0;function bv(s,g){"
    "var p=document.getElementById('bp');if(p)p.textContent=Math.round(s.value*100/255)+'%';"
    "var n=Date.now();if(!g&&n-bt<200)return;bt=n;"
    "fetch('/b?v='+s.value+(g?'&g=1':''),{method:'POST',headers:{'X-M8AX':'1'}}).catch(function(){})}"
    "function st(){"
    "var z=document.getElementById('lz'),q=document.getElementById('pq'),d=document.getElementById('ld'),u=document.getElementById('au');if(!z||!q||!d)return;"
    "fetch('/e').then(function(r){return r.text()}).then(function(t){"
    "var a=t.split(',');"
    "z.textContent=a[0]=='1'?'Apagar Pantalla':'Encender Pantalla';"
    "q.textContent=a[1]=='1'?'Parar Parpadeo':'Parpadear 60 s';"
    "d.textContent=a[2]=='1'?'Apagar LEDs':'Encender LEDs';"
    "if(u)u.textContent=a[3]=='1'?'Parar Automático':'Activar Automático'"
    "}).catch(function(){})}"
    "setInterval(st,3000);"
    "function hs(){var h=document.getElementById('hr');if(!h)return;"
    "fetch('/h').then(function(r){return r.text()}).then(function(t){var a=t.split(',');h.textContent=a[0]+' KH/s';var m=document.getElementById('rm');if(m&&a[1])m.textContent=a[1];var f=document.getElementById('rf');if(f&&a[2])f.textContent=a[2]}).catch(function(){})}"
    "setInterval(hs,5000);"

    /* MENSAJE DIBUJADO */
    "var pd=0,px=0,py=0,ci=1,"
    "PAL=['','#ffffff','#ff0000','#00ff00','#0000ff','#ffff00','#00ffff','#ff00ff','#ff8000','#ff80c0','#8000ff','#804000','#808080','#80ff80','#80c0ff','#000000'];"
    "function pI(){var c=document.getElementById('pz');if(!c)return;"
    "var x=c.getContext('2d');x.lineCap='round';x.lineJoin='round';"
    "function g(e){var r=c.getBoundingClientRect();return[(e.clientX-r.left)*160/r.width,(e.clientY-r.top)*120/r.height]}"
    "function t(a){x.strokeStyle=PAL[ci];x.lineWidth=document.getElementById('pg').value*1;x.beginPath();x.moveTo(px,py);x.lineTo(a[0],a[1]);x.stroke();px=a[0];py=a[1]}"
    "c.addEventListener('pointerdown',function(e){e.preventDefault();c.setPointerCapture(e.pointerId);pd=1;var a=g(e);px=a[0];py=a[1];t([a[0]+.01,a[1]])});"
    "c.addEventListener('pointermove',function(e){if(pd)t(g(e))});"
    "c.addEventListener('pointerup',function(){pd=0});"
    "c.addEventListener('pointercancel',function(){pd=0});"
    "document.getElementById('pf').addEventListener('input',function(){c.style.background=this.value});"
    "var pp=document.getElementById('pp');"
    "for(var j=1;j<16;j++){var s=document.createElement('span');s.style.cssText='display:inline-block;width:22px;height:22px;margin:2px;border-radius:4px;cursor:pointer;border:2px solid #555;background:'+PAL[j];"
    "s.onclick=(function(j,s){return function(){ci=j;var a=pp.children;for(var k=0;k<a.length;k++)a[k].style.borderColor='#555';s.style.borderColor='#fff'}})(j,s);pp.appendChild(s)}"
    "pp.children[0].style.borderColor='#fff'}"
    "document.addEventListener('DOMContentLoaded',pI);"
    "function pb(){var c=document.getElementById('pz');c.getContext('2d').clearRect(0,0,160,120);return false}"
    "function pe(){var c=document.getElementById('pz'),d=c.getContext('2d').getImageData(0,0,160,120).data,s='',i,j,k,bd,bj,dr,dg,db,dd,R=[],G=[],B=[];"
    "for(j=1;j<16;j++){R[j]=parseInt(PAL[j].substr(1,2),16);G[j]=parseInt(PAL[j].substr(3,2),16);B[j]=parseInt(PAL[j].substr(5,2),16)}"
    "for(i=0;i<19200;i++){k=i*4;if(d[k+3]<=100){s+='0';continue}bd=1e9;bj=1;for(j=1;j<16;j++){dr=d[k]-R[j];dg=d[k+1]-G[j];db=d[k+2]-B[j];dd=dr*dr+dg*dg+db*db;if(dd<bd){bd=dd;bj=j}}s+=bj.toString(16)}"
    "if(s.replace(/0/g,'')==''){alert('Dibuja Algo Primero');return false}"
    "var fd=new FormData();fd.append('d',new Blob([s]),'d.txt');"
    "fetch('/m?f='+document.getElementById('pf').value.slice(1),{method:'POST',headers:{'X-M8AX':'1'},body:fd})"
    ".then(function(r){return r.text().then(function(t){alert(r.ok?'Mensaje En La Pantalla Del Minero':t)})})"
    ".catch(function(){alert('Error')});return false}"

    /* NODOS ANIMADOS */
    "(()=>{"
    "const c=document.getElementById('network');"
    "const ctx=c.getContext('2d');"
    "let w=0,h=0,nodes=[];"
    "const colors=['#f7931a','#6cb6ff','#00e5ff','#a78bfa'];"
    "const reduced=window.matchMedia('(prefers-reduced-motion: reduce)').matches;"
    "function resize(){"
    "const dpr=Math.min(window.devicePixelRatio||1,1.5);"
    "w=window.innerWidth;h=window.innerHeight;"
    "c.width=w*dpr;c.height=h*dpr;"
    "ctx.setTransform(dpr,0,0,dpr,0,0);"
    "const count=Math.min(40,Math.max(15,Math.floor(w*h/18000)));"
    "nodes=Array.from({length:count},()=>({"
    "x:Math.random()*w,y:Math.random()*h,"
    "vx:(Math.random()-.5)*.35,vy:(Math.random()-.5)*.35,"
    "r:1.3+Math.random()*1.5,"
    "color:colors[Math.floor(Math.random()*colors.length)]"
    "}));"
    "}"
    "function draw(){"
    "ctx.clearRect(0,0,w,h);"
    "for(let i=0;i<nodes.length;i++){"
    "let a=nodes[i];"
    "a.x+=a.vx;a.y+=a.vy;"
    "if(a.x<0||a.x>w)a.vx*=-1;"
    "if(a.y<0||a.y>h)a.vy*=-1;"
    "for(let j=i+1;j<nodes.length;j++){"
    "let b=nodes[j];"
    "let dx=a.x-b.x,dy=a.y-b.y;"
    "let dist=Math.sqrt(dx*dx+dy*dy);"
    "if(dist<145){"
    "ctx.beginPath();"
    "ctx.moveTo(a.x,a.y);ctx.lineTo(b.x,b.y);"
    "ctx.strokeStyle='rgba(108,182,255,'+(0.20*(1-dist/145))+')';"
    "ctx.lineWidth=.7;ctx.stroke();"
    "}"
    "}"
    "ctx.beginPath();ctx.arc(a.x,a.y,a.r,0,Math.PI*2);"
    "ctx.fillStyle=a.color;ctx.globalAlpha=.75;ctx.fill();ctx.globalAlpha=1;"
    "}"
    "if(!reduced)requestAnimationFrame(draw);"
    "}"
    "resize();draw();"
    "window.addEventListener('resize',resize,{passive:true});"
    "})();"
    "</script>";

static bool rutaOk(const char *p)
{
  if (p[0] != '/')
    return false;
  for (const char *s = p; *s;)
  {
    const char *e = strchr(s, '/');
    size_t ln = e ? (size_t)(e - s) : strlen(s);
    if (ln == 2 && s[0] == '.' && s[1] == '.')
      return false;
    s = e ? e + 1 : s + ln;
  }
  return true;
}

static void webEnv(const char *s) { web.sendContent(s, strlen(s)); }

void esp32_2432S028R_AlternateScreenState(void); // se define mas abajo

static bool m8axPantallaOn = true;
static bool m8axParp = false, m8axParpFase = false;
static unsigned long m8axParpIni = 0, m8axParpUlt = 0;

static uint8_t m8axNoche = 0; // 0 = no, 1 = 25 % del brillo máximo, 2 = apagada
static unsigned long m8axDespierta = 0;

static uint8_t m8axBrillo()
{
  uint32_t e = timeClient.getEpochTime();
  if (m8axNoche == 0 || e < 1700000000UL)
    return Settings.Brightness;
  int h = (e % 86400UL) / 3600;
  if (h >= 8 && h < 20)
    return Settings.Brightness;
  if (m8axNoche == 1)
    return Settings.Brightness < 64 ? Settings.Brightness : 64;
  if (m8axDespierta != 0 && millis() - m8axDespierta < 60000UL)
    return Settings.Brightness;
  return 0;
}

static void m8axParpadeoTick()
{
  m8axPitidoTick();
  m8axSonidoTick();
  if (m8axNoche == 2 && digitalRead(36) == LOW) // toque
    m8axDespierta = millis();
  static unsigned long ultNoche = 0;
  if (m8axPantallaOn && !m8axParp && millis() - ultNoche >= 500)
  {
    ultNoche = millis();
    ledcWrite(0, m8axBrillo());
  }
  if (!m8axParp)
    return;
  const unsigned long ahora = millis();
  if (ahora - m8axParpIni >= 60000UL)
  {
    m8axParp = false;
    ledcWrite(0, m8axPantallaOn ? m8axBrillo() : 0);
    return;
  }
  if (ahora - m8axParpUlt >= 300UL)
  {
    m8axParpUlt = ahora;
    m8axParpFase = !m8axParpFase;
    ledcWrite(0, m8axParpFase ? (uint8_t)Settings.Brightness : 0);
  }
}

static const char *const WEB_PANT[] = {
    "Minero - Pantalla Principal: Hashrate, Pool Y Datos De Minado",                       // 0  MinerScreen
    "Precio BTC - Precio En Grande, Altura De Bloque, Hashrate Y Fecha",                   // 1  BTCprice
    "Reloj - Hora Y Fecha",                                                                // 2  ClockScreen
    "Gráfica BTC - Precio De Bitcoin De Las Últimas 24 Horas",                             // 3  BTCGrafica
    "Halving - Cuenta Atrás Del Halving Y Fuegos Artificiales Con Cada Share",             // 4  Halving Y Fuegos
    "Tiempo - Temperatura, Humedad, Presión, Viento, Lluvia, UV Y Previsión",              // 5  WeatherScreen
    "Astronomía - Luna Dibujada, Fase, Salida Y Puesta, Distancia Y Todos Sus Datos",      // 6  AstroScreen
    "ECG Hashrate - Electro Con Los Últimos 30 Min De Hashrate",                           // 7  ECGScreen
    "Gran Hash - Hora, Fecha, Precio BTC A 1 Día Y 1 Semana Y Barra De Hash/s",            // 8  granHash
    "Hash Gigante - Hashrate En Números Gigantes Con Barra De Criptos",                    // 9  hashGigante
    "Reloj Rico / No Rico - Hora, Fecha, KH/s, Bloques Válidos Y Barras De KH/s Y 24 H",   // 10 RelojDeNumeros
    "Frases Bitcoin - Frases Aleatorias Sobre Bitcoin",                                    // 11 m8axScreen7
    "Datos Del Minero - KH/s, WiFi, Ciudad, Temperatura Y Enlaces",                        // 12 m8axScreen1
    "Calendario - Calendario Del Mes Con La Hora En Dígitos",                              // 13 m8axScreen2
    "Factorización Nerd - Factorizando Números Y Datos Nerd ( GH/Día, GOPS, MOPS, TOPS )", // 14 MegaNerd
    "Noticias - Noticias Numeradas Con Hora, Fecha, KH/s, Temperatura Y Rico / No Rico",   // 15 m8axScreen5
    "Frases - Frases Numeradas Con Fecha, KH/s, Temperatura Y Rico / No Rico",             // 16 m8axScreen6
    "Precios Cripto - Los 18 Precios De Binance A La Vez, Con Flechas De Sube Y Baja",     // 17 PreciosScreen
    "Banner M8AX - Banner Animado ( Necesita RAM Libre )",                                 // 18 BannerScreen
    "Primos - Cálculo De Números Primos",                                                  // 19 Primos
    "Cifras - Juego De Cifras Que Se Resuelve Solo En Bucle",                              // 20 Cifras
    "Hanoi - Torres De Hanoi Resolviéndose Solas",                                         // 21 Hanoi
    "Tetris - Tetris Jugado Por La CPU",                                                   // 22 Tetris
    "Ajedrez - Partida De Ajedrez Entre Dos CPU",                                          // 23 Ajedrez
    "Galaxian - Galaxian Jugado Por La CPU",                                               // 24 Galaxian
    "Nemesis - Matamarcianos Estilo Gradius",                                              // 25 Nemesis
    "Asteroides - Asteroides Jugado Por La CPU",                                           // 26 Asteroides
    "Pong - Pong Con Hashrate Y Hora",                                                     // 27 Pong
    "Krakout - Rompeladrillos Estilo Arkanoid",                                            // 28 Krakout
    "Snake - Snake Jugado Por La CPU",                                                     // 29 Snake
    "Flappy Hash - Flappy Bird Con Tu Hashrate",                                           // 30 FlappyHash
    "Doom - Demo 3D Estilo Doom",                                                          // 31 Doom
    "Life - Juego De La Vida De Conway",                                                   // 32 Life
    "Fractales - Mandelbrot, Julia, Burning Ship, Tricorn Y Newton",                       // 33 Fractal
    "Fractal 3D - Fractales En 3D",                                                        // 34 Fractal3D
    "Atractores - Atractores Extraños",                                                    // 35 Atractores
    "Galaxias - Simulación De Galaxias",                                                   // 36 Galaxias
    "Lluvia - Efecto De Lluvia Animada",                                                   // 37 Rain
    "Acuario - Peces, Cangrejo Y Algas",                                                   // 38 Acuario
    "Demoscene - Efectos Calculados Pixel A Pixel",                                        // 39 Demo
    "Dado Y Moneda - El Dado Y La Moneda De La Suerte",                                    // 40 monedaYdado
    "Notas - Bloc De Notas Con Teclado Táctil",                                            // 41 Notas
    "Calculadora - Calculadora Táctil",                                                    // 42 Calc
    "Simon - Juego De Memoria Simon",                                                      // 43 Simon
    "Conecta 4 - El 4 En Raya Contra La CPU",                                              // 44 Conecta4
    "QR Bitcoin - Código QR Para Donar Bitcoin Con KH/s",                                  // 45 m8axScreen3
    "Gracias - Agradecimiento Con Enlaces A YouTube Y PayPal",                             // 46 m8axScreen4
    "Cine MSX - El Minero De M8AX, Película De 1 Minuto Con Fecha, Hora Y Hashrate",       // 47 Cine
    "Simulaciones - Luna, Sol, Piscina, Quijote Y Mas Con Tu Hashrate",                    // 48 Simulaciones
    "Mensaje - Dibujo Enviado Desde La Web",                                               // 49 Mensaje
    "S O S - Fecha Y Hora, Hashrate Y S O S En Morse Parpadeando En Blanco Y Negro"};      // 50 SOS
#define WEB_NPANT ((int)(sizeof(WEB_PANT) / sizeof(WEB_PANT[0])))

/***************************************************************************
 *  MENSAJE DIBUJADO DESDE LA WEB
 *
 *  En la web hay un cuadro para pintar con el ratón ( o el dedo ). Al pulsar
 *  "Enviar A La Pantalla" el dibujo viaja al minero ( 160x120 puntos, 9600
 *  bytes de heap solo mientras el mensaje está en pantalla ), el minero salta a la pantalla
 *  Mensaje ( la última del array ) y se queda ahí hasta que se toque la
 *  pantalla. Mientras tanto sigue minando y sigue enviando Telegram y guardando en la SD ( si están
 *  configurados ). El dibujo no se pierde: su buffer no se libera al enviar.
 *
 *  Al enviar se apunta en qué pantalla estabas y si el cambio automático
 *  estaba activado. Al tocar la pantalla ( donde sea ) el mensaje se borra,
 *  se vuelve a esa pantalla y el automático queda como estaba. Si desde la
 *  web eliges otra pantalla en el selector, se va a esa sin volver atrás.
 *
 *    M46_AUTO            1 = versión PA ( con cambio automático ), 0 = no PA
 *    M46_W / M46_H       tamaño del dibujo ( 320 y 240 tienen que ser múltiplos
 *                        de ellos, y el JS de la web tiene los mismos números )
 ***************************************************************************/
#define M46_AUTO 1 // <<< 1 = PA, 0 = no PA   ( en el NORMAL pon 0 )
#define M46_W 160
#define M46_H 120
#define M46_BYTES ((M46_W * M46_H) / 2)
#define M46_IDX 49            // índice de la pantalla Mensaje ( la penúltima: la última es S O S )
#define SOS_IDX (M46_IDX + 1) // índice de la pantalla S O S ( la última )
#define SIM_IDX (M46_IDX - 1) // índice de Simulaciones ( justo antes de Mensaje )

static_assert((M46_W * M46_H) % 2 == 0 && 320 % M46_W == 0 && 240 % M46_H == 0 && 320 / M46_W == 240 / M46_H, "M46: Tamaño No Valido");

static uint8_t *m46Buf = nullptr; // se reserva al enviar el mensaje y se libera al salir ( 0 bytes el resto del tiempo )
static uint16_t m46Fondo = TFT_BLACK;
static bool m46Hay = false;      // hay un dibujo guardado
static bool m46Mostrado = false; // ya se pintó en la pantalla del minero
static int m46Previa = 0;        // pantalla en la que estabas antes de enviar el mensaje
#if M46_AUTO
static bool m46AutoPrevio = false; // y si el cambio automático estaba activado
#endif

// Libera solo la memoria del dibujo
static void m46SoltarBuf()
{
  if (m46Buf)
  {
    free(m46Buf);
    m46Buf = nullptr;
  }
}

// Borra el mensaje y libera su memoria
static void m46Libera()
{
  m46Hay = false;
  m46Mostrado = false;
  m46SoltarBuf();
}

// Paleta de 15 colores ( el 0 = vacio ). Tiene que ser IGUAL que PAL[] del JS de la web
static const uint32_t M46_RGB[16] = {0x000000, 0xFFFFFF, 0xFF0000, 0x00FF00, 0x0000FF, 0xFFFF00, 0x00FFFF, 0xFF00FF,
                                     0xFF8000, 0xFF80C0, 0x8000FF, 0x804000, 0x808080, 0x80FF80, 0x80C0FF, 0x000000};

static inline uint8_t m46Px(int x, int y)
{
  const int i = y * M46_W + x;
  const uint8_t b = m46Buf[i >> 1];
  return (i & 1) ? (b >> 4) : (b & 15);
}

static inline uint16_t m46Color565(uint8_t i)
{
  const uint32_t v = M46_RGB[i & 15];
  return tft.color565((v >> 16) & 255, (v >> 8) & 255, v & 255);
}

static void m46Dibuja()
{
  if (!m46Hay || !m46Buf)
  {
    tft.fillScreen(TFT_BLACK), tft.setTextColor(TFT_WHITE);

    // Bloque de 164 px de alto: se centra en vertical con la altura real de la pantalla
    int y0 = (tft.height() - 164) / 2;

    tft.setTextSize(3);
    tft.setCursor((320 - tft.textWidth("Sin Mensaje")) / 2, y0);
    tft.print("Sin Mensaje");

    tft.setTextSize(2);
    tft.setCursor((320 - tft.textWidth("Dibuja Uno En La Web")) / 2, y0 + 40);
    tft.print("Dibuja Uno En La Web");

    IPAddress localIp = WiFi.localIP();
    char ip[16];
    snprintf(ip, sizeof(ip), "%d.%d.%d.%d", localIp[0], localIp[1], localIp[2], localIp[3]);
    tft.setCursor((320 - tft.textWidth(ip)) / 2, y0 + 64);
    tft.print(ip);

    uint8_t mac[6];
    WiFi.macAddress(mac);
    char txtMac[24];
    snprintf(txtMac, sizeof(txtMac), "MAC: %02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    tft.setCursor((320 - tft.textWidth(txtMac)) / 2, y0 + 88);
    tft.print(txtMac);

    tft.setCursor((320 - tft.textWidth("Usuario: M8AX-Minero")) / 2, y0 + 124);
    tft.print("Usuario: M8AX-Minero");

    tft.setCursor((320 - tft.textWidth("Password: MinaTuPasta")) / 2, y0 + 148);
    tft.print("Password: MinaTuPasta");
    return;
  }
  const int E = 320 / M46_W; // cada punto del dibujo = E x E puntos de la pantalla
  tft.fillScreen(m46Fondo);
  for (int y = 0; y < M46_H; y++)
  {
    int x = 0;
    while (x < M46_W)
    {
      const uint8_t c = m46Px(x, y);
      if (!c)
      {
        x++;
        continue;
      }
      const int x0 = x;
      while (x < M46_W && m46Px(x, y) == c)
        x++;
      tft.fillRect(x0 * E, y * E, (x - x0) * E, E, m46Color565(c));
    }
  }
}

// Pantalla "Mensaje": pinta el dibujo cuando hace falta y deja los LEDs como en las demás
void esp32_2432S028R_MensajeScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
#if M46_AUTO
  if (!m46Hay && autoPantallas) // sin mensaje no se pierde un minuto aquí: salta a la siguiente
  {
    currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
    return;
  }
#endif
  if (hasChangedScreen)
  {
    hasChangedScreen = false;
    m46Dibuja();
    m46Mostrado = m46Hay;
  }
  manejandoLeds(mineria.currentHashRate.toFloat());
}

// Se llama desde el selector de la web: se va a otra pantalla sin volver atrás
static void m46Descarta()
{
  m46Libera();
}

// Se llama en cada fotograma: si se tocó la pantalla Mensaje, se borra y se vuelve a donde estabas
static void m46Vigila()
{
  if (m46Mostrado && currentDisplayDriver->current_cyclic_screen != M46_IDX)
  {
    m46Libera();
    currentDisplayDriver->current_cyclic_screen = m46Previa; // vuelve a la pantalla que estaba
#if M46_AUTO
    autoPantallas = m46AutoPrevio; // y el cambio automático como estaba
    lastAutoChange = millis();     // el minuto empieza de cero
#endif
    hasChangedScreen = true;
  }
}

static int m46Hex(char c)
{
  if (c >= '0' && c <= '9')
    return c - '0';
  if (c >= 'a' && c <= 'f')
    return c - 'a' + 10;
  if (c >= 'A' && c <= 'F')
    return c - 'A' + 10;
  return -1;
}

static uint16_t m46Color(const String &s, uint16_t def)
{
  if (s.length() != 6)
    return def;
  uint32_t v = 0;
  for (int i = 0; i < 6; i++)
  {
    const int h = m46Hex(s[i]);
    if (h < 0)
      return def;
    v = (v << 4) | (uint32_t)h;
  }
  return tft.color565((v >> 16) & 255, (v >> 8) & 255, v & 255);
}

static int m46N = 0; // caracteres recibidos
static bool m46Ok = false;

// Recibe el dibujo por trozos y lo mete directamente en m46Buf ( sin String ni bloques grandes )
static void webMensajeSube()
{
  HTTPUpload &up = web.upload();
  if (up.status == UPLOAD_FILE_START)
  {
    m46N = 0;
    m46Ok = web.authenticate(WEB_USER, WEB_PASS) && webCsrfOk();
    if (m46Ok)
    {
      m46Hay = false; // mientras llega, no hay dibujo válido ( solo si la clave es correcta )
      if (!m46Buf)
        m46Buf = (uint8_t *)malloc(M46_BYTES);
      if (!m46Buf)
        m46Ok = false; // sin RAM libre
    }
  }
  else if (up.status == UPLOAD_FILE_WRITE && m46Ok)
  {
    for (size_t k = 0; k < up.currentSize; k++)
    {
      const int h = m46Hex((char)up.buf[k]);
      if (h < 0 || m46N >= M46_W * M46_H)
      {
        m46Ok = false;
        break;
      }
      if (m46N & 1)
        m46Buf[m46N >> 1] |= (uint8_t)(h << 4);
      else
        m46Buf[m46N >> 1] = (uint8_t)h;
      m46N++;
    }
  }
  else if (up.status == UPLOAD_FILE_ABORTED)
  {
    m46Ok = false;
    if (!m46Hay)
      m46SoltarBuf(); // subida cortada: se suelta la memoria
  }
}

// POST /m?f=RRGGBB  ( multipart, el dibujo llega por webMensajeSube )
static void webMensaje()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (!webCsrfOk())
    return web.send(403, "text/plain; charset=utf-8", "Prohibido");
  if (!m46Ok || m46N != M46_W * M46_H)
  {
    if (!m46Hay)
      m46SoltarBuf();
    return web.send(400, "text/plain; charset=utf-8", "Mensaje No Valido O Sin RAM");
  }
  m46Fondo = m46Color(web.arg("f"), TFT_BLACK);
  if (currentDisplayDriver->current_cyclic_screen != M46_IDX)
  {
    m46Previa = currentDisplayDriver->current_cyclic_screen; // se apunta dónde estabas ( solo la primera vez )
#if M46_AUTO
    m46AutoPrevio = autoPantallas;
#endif
  }
  m46Hay = true;
  m46Mostrado = false;
#if M46_AUTO
  autoPantallas = false; // se queda parado en el mensaje hasta que se toque
#endif
  bloqueAvisoActivo = false;
  currentDisplayDriver->current_cyclic_screen = M46_IDX; // Mensaje
  hasChangedScreen = true;
  Serial.println("M8AX - Mensaje Dibujado Recibido Desde La Web");
  web.send(200, "text/plain; charset=utf-8", "OK");
}

// Últimos 4 dígitos de la MAC ( los mismos que salen en el mensaje de Telegram ). o = 5 bytes como mínimo
static void webMac4(char *o)
{
  uint8_t mac[6];
  WiFi.macAddress(mac);
  snprintf(o, 5, "%02X%02X", mac[4], mac[5]);
}

static uint16_t webLe16(const uint8_t *p) { return (uint16_t)(p[0] | (p[1] << 8)); }
static uint32_t webLe32(const uint8_t *p) { return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24); }

// Nombre ( etiqueta de volumen ) de la tarjeta. La SD tiene que estar montada.
// Lee sectores en crudo ( FAT16 o FAT32 ): primero la entrada de etiqueta del directorio raíz ( la que
// pone Windows al formatear o renombrar ) y, si no hay, la que va dentro del sector de arranque.
// Devuelve false si no tiene nombre ( o es el "NO NAME" de fábrica ). o = 12 bytes como mínimo.
static bool sdEtiqueta(char *o, size_t n)
{
  o[0] = 0;
  uint8_t *b = (uint8_t *)malloc(512);
  if (!b)
    return false;
  char lab[11], labBoot[11];
  bool hayEntrada = false, hayBoot = false;
  do
  {
    if (!SD.readRAW(b, 0) || b[510] != 0x55 || b[511] != 0xAA)
      break;
    uint32_t lba = 0;
    if (b[0] != 0xEB && b[0] != 0xE9) // no es un sector de arranque: es el MBR, la partición empieza donde dice
    {
      lba = webLe32(b + 446 + 8);
      if (lba == 0 || !SD.readRAW(b, lba) || b[510] != 0x55 || b[511] != 0xAA)
        break;
    }
    if (webLe16(b + 11) != 512)
      break;
    const uint8_t spc = b[13];
    const uint32_t rsv = webLe16(b + 14);
    const uint8_t nf = b[16];
    const uint32_t rootEnt = webLe16(b + 17);
    const bool f32 = (rootEnt == 0);
    const uint32_t fsz = f32 ? webLe32(b + 36) : webLe16(b + 22);
    memcpy(labBoot, b + (f32 ? 71 : 43), 11);
    hayBoot = true;
    if (spc == 0 || nf == 0)
      break;
    uint32_t sec, nsec;
    if (f32)
    {
      const uint32_t rc = webLe32(b + 44); // primer cluster del directorio raíz
      if (rc < 2)
        break;
      sec = lba + rsv + (uint32_t)nf * fsz + (rc - 2) * spc;
      nsec = spc;
    }
    else
    {
      sec = lba + rsv + (uint32_t)nf * fsz;
      nsec = (rootEnt * 32 + 511) / 512;
    }
    if (nsec > 32)
      nsec = 32;
    bool fin = false;
    for (uint32_t i = 0; i < nsec && !fin; i++)
    {
      if (!SD.readRAW(b, sec + i))
        break;
      for (int e = 0; e < 512; e += 32)
      {
        if (b[e] == 0x00) // no hay más entradas
        {
          fin = true;
          break;
        }
        if (b[e] == 0xE5) // borrada
          continue;
        const uint8_t at = b[e + 11];
        if ((at & 0x0F) == 0x0F) // trozo de nombre largo
          continue;
        if ((at & 0x08) && !(at & 0x10)) // etiqueta de volumen
        {
          memcpy(lab, b + e, 11);
          hayEntrada = true;
          fin = true;
          break;
        }
      }
    }
  } while (0);
  free(b);
  if (!hayEntrada && !hayBoot)
    return false;
  const char *q = hayEntrada ? lab : labBoot;
  char t[12];
  for (int i = 0; i < 11; i++)
  {
    uint8_t c = (uint8_t)q[i];
    t[i] = (c >= 0x20 && c < 0x7F) ? (char)c : (c == 0 ? ' ' : '?');
  }
  t[11] = 0;
  for (int i = 10; i >= 0 && t[i] == ' '; i--)
    t[i] = 0;
  if (!t[0] || !strcmp(t, "NO NAME"))
    return false;
  strlcpy(o, t, n);
  return true;
}

// GET /h -> hashrate, RAM libre y heap. La web lo pide sola cada 5 segundos, sin otra petición
static void webHash()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  String h = mineria.currentHashRate;
  if (h.length() == 0 || h.length() > 12)
    h = "0";
  char r[80];
  snprintf(r, sizeof(r), "%s,RAM Libre %u KB · Heap %u KB,%u", h.c_str(),
           (unsigned)(ESP.getFreeHeap() / 1024), (unsigned)(ESP.getMaxAllocHeap() / 1024),
           (unsigned)(ESP.getFreeHeap() / 1024));
  web.sendHeader("Cache-Control", "no-store");
  web.send(200, "text/plain; charset=utf-8", r);
}

static void webBarra()
{
  char l[420];
  int act = currentDisplayDriver->current_cyclic_screen;
  int n = currentDisplayDriver->num_cyclic_screens;
  webEnv("<div class=m><select onchange='ps(this)'>");
  for (int i = 0; i < n; i++)
  {
    if (i < WEB_NPANT)
      snprintf(l, sizeof(l), "<option value=%d%s>%02d - %s</option>", i, i == act ? " selected" : "", i + 1, WEB_PANT[i]);
    else
      snprintf(l, sizeof(l), "<option value=%d%s>%02d - Pantalla %d</option>", i, i == act ? " selected" : "", i + 1, i + 1);
    webEnv(l);
  }
  snprintf(l, sizeof(l), "</select><span class=b id=lz onclick='return lz()'>%s</span><span class=b id=pq onclick='return pq()'>%s</span><span class=b id=ld onclick='return ld()'>%s</span><a class=b href='/consola' target=_blank style='text-decoration:none'>Ver Consola</a></div>",
           m8axPantallaOn ? "Apagar Pantalla" : "Encender Pantalla", m8axParp ? "Parar Parpadeo" : "Parpadear 60 s",
           m8axLedsApagados ? "Encender LEDs" : "Apagar LEDs");
  webEnv(l);
  snprintf(l, sizeof(l), "<div class=m style='display:flex;align-items:center;flex-wrap:wrap;gap:8px'><span class=b id=au onclick='return au()' style='margin:0'>%s</span>",
           autoPantallas ? "Parar Automático" : "Activar Automático");
  webEnv(l);
  {
    char mc[5];
    webMac4(mc);
    String hr0 = mineria.currentHashRate;
    if (hr0.length() == 0 || hr0.length() > 12)
      hr0 = "0";
    snprintf(l, sizeof(l), "<span style='margin-left:auto;padding:6px 16px;background:#f7931a;color:#0f1419;border-radius:8px;text-align:center;line-height:1.15'>"
                           "<b id=hr style='font-size:26px;white-space:nowrap'>%s KH/s</b><br><small>MAC %s</small><br><small id=rm>RAM Libre %u KB &middot; Heap %u KB</small></span></div>",
             hr0.c_str(), mc, (unsigned)(ESP.getFreeHeap() / 1024), (unsigned)(ESP.getMaxAllocHeap() / 1024));
    webEnv(l);
  }
  snprintf(l, sizeof(l), "<div class=m><span class=b id=nc onclick='return nc()'>%s</span><br>De 20:00 a 08:00</div>",
           m8axNoche == 0 ? "Noche: NO" : m8axNoche == 1 ? "Noche: 25%"
                                                         : "Noche: APAGADA");
  webEnv(l);
  snprintf(l, sizeof(l), "<div class=m>Brillo <input type=range min=10 max=255 value=%d style='width:60%%;vertical-align:middle' oninput='bv(this,0)' onchange='bv(this,1)'> <b id=bp style='color:#f7931a'>%d%%</b></div>", (int)Settings.Brightness, (int)((Settings.Brightness * 100 + 127) / 255));
  webEnv(l);
  const bool tgBotOk = (BOT_TOKEN.length() > 0 && CHAT_ID.length() > 0 && BOT_TOKEN != "NO CONFIGURADO" && CHAT_ID != "NO CONFIGURADO");
  snprintf(l, sizeof(l), "<div class=m>Enviar A Telegram / SD Cada<br>%s<br><select onchange='tg(this)'>",
           tgBotOk ? "Telegram: Configurado" : "Telegram: NO Configurado ( Solo SD )");
  webEnv(l);
  for (int i = 0; i < TG_NUM_MINUTOS; i++)
  {
    snprintf(l, sizeof(l), "<option value=%u%s>%s</option>", TG_MINUTOS[i], TG_MINUTOS[i] == tgMinutos ? " selected" : "", tgTextoMinutos(TG_MINUTOS[i]).c_str());
    webEnv(l);
  }
  webEnv("</select></div>");
  webEnv("<div class=m>Dejar Mensaje En El Minero<br>"
         "<canvas id=pz width=160 height=120 style='width:100%;max-width:480px;aspect-ratio:4/3;background:#000;border:1px solid #f7931a;border-radius:6px;touch-action:none;cursor:crosshair;image-rendering:pixelated;margin:6px 0'></canvas><br>"
         "Tinta <span id=pp></span><br>"
         "Fondo <input type=color id=pf value=#000000> Grosor <input type=range id=pg min=1 max=10 value=3 style='width:90px;vertical-align:middle'><br>"
         "<span class=b onclick='return pb()'>Borrar</span><span class=b onclick='return pe()'>Enviar A La Pantalla</span></div>");
}

static void webPantalla()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (!webCsrfOk())
    return web.send(403, "text/plain; charset=utf-8", "Prohibido");
  int n = web.arg("n").toInt();
  if (!web.hasArg("n") || n < 0 || n >= currentDisplayDriver->num_cyclic_screens)
    return web.send(400, "text/plain; charset=utf-8", "Pantalla No Valida");
  autoPantallas = false;
  m46Descarta();
  bloqueAvisoActivo = false;
  currentDisplayDriver->current_cyclic_screen = n;
  web.send(200, "text/plain; charset=utf-8", "OK");
}

static void webPantallaLuz()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (!webCsrfOk())
    return web.send(403, "text/plain; charset=utf-8", "Prohibido");
  esp32_2432S028R_AlternateScreenState();
  web.send(200, "text/plain; charset=utf-8", m8axPantallaOn ? "ON" : "OFF");
}

static void webParpadeo()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (!webCsrfOk())
    return web.send(403, "text/plain; charset=utf-8", "Prohibido");
  if (m8axParp)
  {
    m8axParp = false;
    ledcWrite(0, m8axPantallaOn ? m8axBrillo() : 0);
  }
  else
  {
    m8axParp = true;
    m8axParpFase = false;
    m8axParpIni = millis();
    m8axParpUlt = 0;
  }
  web.send(200, "text/plain; charset=utf-8", m8axParp ? "ON" : "OFF");
}

static void webLeds()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (!webCsrfOk())
    return web.send(403, "text/plain; charset=utf-8", "Prohibido");
  m8axLedsApagados = !m8axLedsApagados;
  {
    Preferences pf;
    if (pf.begin("m8axled", false))
    {
      pf.putBool("off", m8axLedsApagados);
      pf.end();
    }
  }
  if (m8axLedsApagados) // se apagan ya, sin esperar al siguiente ciclo de LEDs
  {
    if (ledPwmListo)
      for (uint8_t c = 1; c <= 3; c++)
        ledcWrite(c, 255);
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(LED_PIN_G, HIGH);
    digitalWrite(LED_PIN_B, HIGH);
  }
  web.send(200, "text/plain; charset=utf-8", m8axLedsApagados ? "OFF" : "ON");
}

static void webNoche()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (!webCsrfOk())
    return web.send(403, "text/plain; charset=utf-8", "Prohibido");
  m8axNoche = (m8axNoche + 1) % 3;
  m8axDespierta = 0;
  Preferences pf;
  if (pf.begin("m8axled", false))
  {
    pf.putUChar("noche", m8axNoche);
    pf.end();
  }
  web.send(200, "text/plain; charset=utf-8", m8axNoche == 0 ? "Noche: NO" : m8axNoche == 1 ? "Noche: 25%"
                                                                                           : "Noche: APAGADA");
}

static void webAuto()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (!webCsrfOk())
    return web.send(403, "text/plain; charset=utf-8", "Prohibido");
  autoPantallas = !autoPantallas;
  if (autoPantallas)
    lastAutoChange = millis(); // que no salte de pantalla de golpe al activarlo
  {
    Preferences pp;
    if (pp.begin("m8axpant", false))
    {
      pp.putBool("auto", autoPantallas);
      pp.end();
    }
  }
  web.send(200, "text/plain; charset=utf-8", autoPantallas ? "ON" : "OFF");
}

static void webBrillo()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (!webCsrfOk())
    return web.send(403, "text/plain; charset=utf-8", "Prohibido");
  if (!web.hasArg("v"))
    return web.send(400, "text/plain; charset=utf-8", "Falta v");
  int v = web.arg("v").toInt();
  if (v < 10)
    v = 10;
  if (v > 255)
    v = 255;
  Settings.Brightness = v;
  if (m8axPantallaOn && !m8axParp)
    ledcWrite(0, m8axBrillo()); // si la pantalla esta apagada o parpadeando, ya lo aplican ellas con el nuevo valor
  if (web.hasArg("g"))
    nvMem.saveConfig(&Settings); // solo al soltar el slider
  web.send(200, "text/plain; charset=utf-8", "OK");
}

// POST /t?v=minutos
static void webTelegram()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (!webCsrfOk())
    return web.send(403, "text/plain; charset=utf-8", "Prohibido");
  int v = web.arg("v").toInt();
  if (!tgMinutosValido(v))
    return web.send(400, "text/plain; charset=utf-8", "Tiempo No Valido");
  if (v != tgMinutos)
  {
    tgMinutos = v;
    Preferences pt;
    if (pt.begin("m8axtg", false))
    {
      pt.putUShort("min", tgMinutos);
      pt.end();
    }
    tgIntervaloCambiado = true;
  }
  web.send(200, "text/plain; charset=utf-8", "OK");
}

static const char CONSOLA_HTML[] PROGMEM =
    "<!doctype html><meta charset=utf-8><title>Consola M8AX</title>"
    "<meta name=viewport content='width=device-width,initial-scale=1'>"
    "<style>html,body{margin:0;height:100%;background:#0c0c0c;color:#33ff66;font:14px Consolas,monospace}"
    "#t{position:fixed;top:0;left:0;right:0;background:#1b1b1b;padding:6px;border-bottom:1px solid #333}"
    "#t button{margin-right:6px;padding:4px 10px;cursor:pointer}"
    "#o{margin:0;padding:44px 8px 8px;white-space:pre-wrap;word-break:break-all}</style>"
    "<div id=t><button id=p>Pausa</button><button id=l>Limpiar</button>"
    "<button id=d>Descargar</button><label><input type=checkbox id=a checked> Autoscroll</label></div>"
    "<pre id=o></pre>"
    "<script>"
    "var pos=0,pausa=false,dec=new TextDecoder(),o=document.getElementById('o');"
    "p.onclick=function(){pausa=!pausa;p.textContent=pausa?'Seguir':'Pausa'};"
    "l.onclick=function(){o.textContent=''};"
    "d.onclick=function(){var b=new Blob([o.textContent],{type:'text/plain'}),u=document.createElement('a');"
    "u.href=URL.createObjectURL(b);u.download='consola.txt';u.click()};"
    "function pide(){if(pausa)return setTimeout(pide,500);"
    "fetch('/c?d='+pos,{cache:'no-store'}).then(function(r){if(!r.ok)throw 0;var n=r.headers.get('X-Pos');"
    "return r.arrayBuffer().then(function(b){return[n,b]})}).then(function(x){"
    "pos=parseInt(x[0]);if(x[1].byteLength){o.textContent+=dec.decode(x[1],{stream:true});"
    "if(o.textContent.length>200000)o.textContent=o.textContent.slice(-100000);"
    "if(a.checked)window.scrollTo(0,document.body.scrollHeight)}"
    "setTimeout(pide,x[1].byteLength>=1024?50:800)}).catch(function(){setTimeout(pide,2000)})}"
    "pide();"
    "</script>";

static void webConsolaPag()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (!Consola.activar())
    return web.send(503, "text/plain; charset=utf-8", "Sin RAM Para La Consola");
  web.send_P(200, "text/html; charset=utf-8", CONSOLA_HTML);
}

static void webConsolaDatos()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (!Consola.activar())
    return web.send(503, "text/plain; charset=utf-8", "Sin RAM Para La Consola");
  char out[1025]; // En pila, Solo Durante La Petición
  uint32_t nueva;
  uint32_t desde = strtoul(web.arg("d").c_str(), nullptr, 10);
  size_t n = Consola.leer(desde, out, 1024, nueva);
  out[n] = 0;
  web.sendHeader("X-Pos", String(nueva));
  web.sendHeader("Cache-Control", "no-store");
  web.send(200, "text/plain; charset=utf-8", out);
}

static void webEstado()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  char r[8] = {m8axPantallaOn ? '1' : '0', ',', m8axParp ? '1' : '0', ',', m8axLedsApagados ? '0' : '1', ',', autoPantallas ? '1' : '0', 0};
  web.sendHeader("Cache-Control", "no-store");
  web.send(200, "text/plain; charset=utf-8", r);
}

static void webNoEncontrado()
{
  web.send(404, "text/plain; charset=utf-8", "M8AX - Esta Dirección No Existe: " + web.uri());
}

static void webSdCierra()
{
  SD.end();
  sdSPI.end();
  hSPI.begin(TOUCH_CLK, TOUCH_MISO, TOUCH_MOSI, ETOUCH_CS);
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH); // devuelve el bus al táctil
  sdOk = false;
}

static void webTam(char *o, size_t n, uint64_t b)
{
  if (b < 1024)
    snprintf(o, n, "%u B", (unsigned)b);
  else if (b < 1048576ULL)
    snprintf(o, n, "%.1f KB", b / 1024.0);
  else if (b < 1073741824ULL)
    snprintf(o, n, "%.2f MB", b / 1048576.0);
  else
    snprintf(o, n, "%.2f GB", b / 1073741824.0);
}

static void webFecha(char *o, size_t n, time_t t)
{
  o[0] = 0;
  if (t < 347155200) // antes del 01/01/1981: reloj sin poner (FAT sin hora = 1980). Los archivos de despues de 2038 se guardan desfasados 56 años ( 1982 en adelante ) y deben pasar
    return;
  uint32_t ut = (uint32_t)t;
  if (ut < 1735689600UL) // antes del 01/01/2025 no puede ser real: es un archivo guardado despues de 2038 ( ver sdPonHora )
    ut += M8AX_SALTO_56A;
  struct tm tm;
  m8axGmtime(ut, &tm);
  strftime(o, n, "%d/%m/%y %H:%M", &tm);
}

static void webEsc(char *o, size_t n, const char *s)
{
  size_t i = 0;
  for (; *s && i + 7 < n; s++)
  {
    const char *r = *s == '&' ? "&amp;" : *s == '<' ? "&lt;"
                                      : *s == '>'   ? "&gt;"
                                      : *s == '\''  ? "&#39;"
                                                    : nullptr;
    if (r)
    {
      strcpy(o + i, r);
      i += strlen(r);
    }
    else
      o[i++] = *s;
  }
  o[i] = 0;
}

static void webUrl(char *o, size_t n, const char *s)
{
  size_t i = 0;
  for (; *s && i + 4 < n; s++)
  {
    if (isalnum((uint8_t)*s) || strchr("-_./", *s))
      o[i++] = *s;
    else
      i += snprintf(o + i, 4, "%%%02X", (uint8_t)*s);
  }
  o[i] = 0;
}

static bool webBorraTodo(char *p, size_t n)
{
  size_t base = strlen(p);
  for (;;)
  {
    File d = SD.open(p);
    if (!d || !d.isDirectory())
    {
      if (d)
        d.close();
      return false;
    }
    File f = d.openNextFile();
    if (!f)
    {
      d.close();
      if (!SD.rmdir(p))
        return false;
      if (strlen(p) <= base)
        return true;
      *strrchr(p, '/') = 0;
      continue;
    }
    bool esDir = f.isDirectory();
    const char *fn = f.name();
    const char *bn = strrchr(fn, '/');
    bn = bn ? bn + 1 : fn;
    size_t a = strlen(p);
    if (a + 1 + strlen(bn) >= n)
    {
      f.close();
      d.close();
      return false;
    }
    snprintf(p + a, n - a, "/%s", bn);
    f.close();
    d.close();
    if (esDir)
      continue;
    if (!SD.remove(p))
      return false;
    p[a] = 0;
    yield();
  }
}

static void webBorrar()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (!webCsrfOk())
    return web.send(403, "text/plain; charset=utf-8", "Prohibido");
  char p[128];
  strlcpy(p, web.arg("p").c_str(), sizeof(p));
  size_t l = strlen(p);
  while (l > 1 && p[l - 1] == '/')
    p[--l] = 0;
  if (!rutaOk(p) || l < 2)
    return web.send(400, "text/plain; charset=utf-8", "Ruta No Valida");
  if (!sdMonta())
    return web.send(503, "text/plain; charset=utf-8", "No Hay MicroSD");
  File f = SD.open(p);
  if (!f)
  {
    webSdCierra();
    return web.send(404, "text/plain; charset=utf-8", "No Existe");
  }
  bool esDir = f.isDirectory();
  f.close();
  bool ok = esDir ? webBorraTodo(p, sizeof(p)) : SD.remove(p);
  webSdCierra();
  web.send(ok ? 200 : 500, "text/plain; charset=utf-8", ok ? "OK" : "No Se Ha Podido Borrar");
}

static File webSubF;
static bool webSubFallo = false;

static bool webSubRuta(char *o, size_t n, const char *fn)
{
  char dir[128] = "/", rel[128];
  if (web.hasArg("d"))
    strlcpy(dir, web.arg("d").c_str(), sizeof(dir));
  if (!rutaOk(dir))
    return false;
  size_t dl = strlen(dir);
  while (dl > 1 && dir[dl - 1] == '/')
    dir[--dl] = 0;
  strlcpy(rel, web.hasArg("r") ? web.arg("r").c_str() : fn, sizeof(rel));
  for (char *s = rel; *s; s++)
    if (*s == '\\')
      *s = '/';
  const char *r = rel;
  while (*r == '/')
    r++;
  if (!*r || r[strlen(r) - 1] == '/' || strstr(r, "//") || strpbrk(r, "\"*:<>?|"))
    return false;
  for (const char *s = r; *s;)
  {
    const char *e = strchr(s, '/');
    size_t ln = e ? (size_t)(e - s) : strlen(s);
    if ((ln == 1 && s[0] == '.') || (ln == 2 && s[0] == '.' && s[1] == '.'))
      return false;
    s = e ? e + 1 : s + ln;
  }
  int w = snprintf(o, n, "%s%s%s", dir, dl > 1 ? "/" : "", r);
  return w > 0 && (size_t)w < n;
}

static void webSubida()
{
  HTTPUpload &up = web.upload();
  char ruta[128];
  if (up.status == UPLOAD_FILE_START)
  {
    if (webSubF)
      webSubF.close();
    if (!web.authenticate(WEB_USER, WEB_PASS) || !webCsrfOk() || !sdMonta() || !webSubRuta(ruta, sizeof(ruta), up.filename.c_str()))
    {
      webSubFallo = true;
      return;
    }
    for (char *s = ruta + 1; *s; s++)
      if (*s == '/')
      {
        *s = 0;
        if (!SD.exists(ruta))
          SD.mkdir(ruta);
        *s = '/';
      }
    webSubF = SD.open(ruta, FILE_WRITE);
    if (!webSubF)
      webSubFallo = true;
  }
  else if (up.status == UPLOAD_FILE_WRITE)
  {
    if (webSubF && webSubF.write(up.buf, up.currentSize) != up.currentSize)
    {
      webSubFallo = true;
      webSubF.close();
      if (webSubRuta(ruta, sizeof(ruta), up.filename.c_str()))
        SD.remove(ruta);
    }
  }
  else if (up.status == UPLOAD_FILE_END)
  {
    if (webSubF)
      webSubF.close();
  }
  else if (up.status == UPLOAD_FILE_ABORTED)
  {
    if (webSubF)
    {
      webSubF.close();
      if (webSubRuta(ruta, sizeof(ruta), up.filename.c_str()))
        SD.remove(ruta);
    }
    if (sdOk)
      webSdCierra(); // si se corta la subida, devuelve el bus SPI al táctil
    webSubFallo = false;
  }
}

static void webSubidaFin()
{
  bool fallo = webSubFallo;
  webSubFallo = false;
  if (webSubF)
    webSubF.close();
  if (sdOk)
    webSdCierra();
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (!webCsrfOk())
    return web.send(403, "text/plain; charset=utf-8", "Prohibido");
  if (fallo)
    return web.send(500, "text/plain; charset=utf-8", "Fallo Al Subir ( Nombre No Valido, SD Llena O Sin SD )");
  web.send(200, "text/plain; charset=utf-8", "OK");
}

static void webListar()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (pantallaPesadaActiva())
  {
    web.setContentLength(CONTENT_LENGTH_UNKNOWN);
    web.send(200, "text/html; charset=utf-8", "");
    web.sendContent(WEB_CSS, sizeof(WEB_CSS) - 1);
    webBarra();
    webEnv("<div class=m><span class=b style='float:right;margin:0;background:#d32f2f;color:#fff' onclick='return rm()'>Reiniciar Minero</span><b>Pantalla Pesada: Elige Otra Para Ver La SD</b></div></main>");
    web.sendContent("");
    return;
  }
  if (!sdMonta())
  {
    web.setContentLength(CONTENT_LENGTH_UNKNOWN);
    web.send(200, "text/html; charset=utf-8", "");
    web.sendContent(WEB_CSS, sizeof(WEB_CSS) - 1);
    webBarra();
    webEnv("<div class=m><span class=b style='float:right;margin:0;background:#d32f2f;color:#fff' onclick='return rm()'>Reiniciar Minero</span><b>No Hay MicroSD</b></div></main>");
    web.sendContent("");
    return;
  }
  char dir[128] = "/";
  if (web.hasArg("d"))
    strlcpy(dir, web.arg("d").c_str(), sizeof(dir));
  if (!rutaOk(dir))
  {
    webSdCierra();
    return web.send(400, "text/plain; charset=utf-8", "Ruta No Válida");
  }
  size_t dl = strlen(dir);
  if (dl > 1 && dir[dl - 1] == '/')
    dir[dl - 1] = 0;
  File root = SD.open(dir);
  if (!root || !root.isDirectory())
  {
    if (root)
      root.close();
    webSdCierra();
    return web.send(404, "text/plain; charset=utf-8", "No Existe");
  }
  web.setContentLength(CONTENT_LENGTH_UNKNOWN);
  web.send(200, "text/html; charset=utf-8", "");
  web.sendContent(WEB_CSS, sizeof(WEB_CSS) - 1);

  char ruta[128], enc[400], nom[64], tam[16], tar[16], u[16], v[16], l[1200];

  webEnv("<div class=m><a href='/'>&#128190; SD</a>");
  ruta[0] = 0; // aquí hace de acumulador de la miga
  for (const char *p = dir + 1; *p;)
  {
    const char *e = strchr(p, '/');
    size_t ln = e ? (size_t)(e - p) : strlen(p);
    if (ln)
    {
      char seg[40];
      strlcpy(seg, p, ln + 1 < sizeof(seg) ? ln + 1 : sizeof(seg));
      size_t a = strlen(ruta);
      snprintf(ruta + a, sizeof(ruta) - a, "/%s", seg);
      webUrl(enc, sizeof(enc), ruta);
      webEsc(nom, sizeof(nom), seg);
      snprintf(l, sizeof(l), " / <a href='/?d=%s'>%s</a>", enc, nom);
      webEnv(l);
    }
    p = e ? e + 1 : p + ln;
  }
  webEnv("</div>");
  webBarra();
  webUrl(enc, sizeof(enc), dir);
  snprintf(l, sizeof(l), "<div class=m data-d='%s'>", enc);
  webEnv(l);
  webEnv("<span class=b style='float:right;margin:0;background:#d32f2f;color:#fff' onclick='return rm()'>Reiniciar Minero</span>");
  webEnv("<label class=b>Subir Archivos<input type=file multiple hidden onchange='sb(this)'></label>"
         "<label class=b>Subir Carpeta<input type=file webkitdirectory hidden onchange='sb(this)'></label>"
         "<b id=us></b></div>");

  if (strcmp(dir, "/"))
  {
    strlcpy(ruta, dir, sizeof(ruta));
    char *s = strrchr(ruta, '/');
    if (s == ruta)
      ruta[1] = 0;
    else
      *s = 0;
    webUrl(enc, sizeof(enc), ruta);
    snprintf(l, sizeof(l), "<div class=r><span>&#11014;</span><a class=n href='/?d=%s'>..</a></div>", enc);
    webEnv(l);
  }

  int nd = 0, nf = 0;
  uint64_t tot = 0;
  for (int pasada = 0; pasada < 2; pasada++) // primero carpetas, luego archivos
  {
    root.rewindDirectory();
    while ((pasada == 0 ? nd : nf) < 200)
    {
      File f = root.openNextFile();
      if (!f)
        break;
      bool d = f.isDirectory();
      if (d == (pasada == 0))
      {
        snprintf(ruta, sizeof(ruta), "%s%s%s", dir, strcmp(dir, "/") ? "/" : "", f.name());
        webUrl(enc, sizeof(enc), ruta);
        webEsc(nom, sizeof(nom), f.name());
        webFecha(u, sizeof(u), f.getLastWrite());
        if (d)
        {
          nd++;
          snprintf(l, sizeof(l),
                   "<div class=r><span>&#128193;</span><a class=n href='/?d=%s'>%s</a>"
                   "<span class=s>%s</span>"
                   "<a href='#' title=Borrar onclick=\"return bx(this,1)\">&#128465;</a></div>",
                   enc, nom, u);
        }
        else
        {
          nf++;
          tot += f.size();
          webTam(tam, sizeof(tam), f.size());
          snprintf(l, sizeof(l),
                   "<div class=r><span>&#128196;</span><a class=n href='/f?p=%s'>%s</a>"
                   "<span class=s>%s</span><span class=s>%s</span>"
                   "<a href='/f?p=%s&dl=1' title=Descargar>&#11015;</a>"
                   "<a href='#' title=Borrar onclick=\"return bx(this,0)\">&#128465;</a></div>",
                   enc, nom, u, tam, enc);
        }
        webEnv(l);
      }
      f.close();
    }
  }
  root.close();

  uint64_t tb = SD.totalBytes(), ub = SD.usedBytes();
  webTam(tam, sizeof(tam), tot);
  webTam(tar, sizeof(tar), tb);
  webTam(u, sizeof(u), ub);
  webTam(v, sizeof(v), tb > ub ? tb - ub : 0);
  const char *tipo = SD.cardType() == CARD_MMC ? "MMC" : SD.cardType() == CARD_SD ? "SDSC"
                                                                                  : "SDHC/SDXC";
  unsigned long min = (unsigned long)(esp_timer_get_time() / 60000000ULL);
  char nsd[96] = "", etq[16], etqE[64], mc[5];
  if (sdEtiqueta(etq, sizeof(etq))) // solo sale si la tarjeta tiene nombre
  {
    webEsc(etqE, sizeof(etqE), etq);
    snprintf(nsd, sizeof(nsd), " &middot; Nombre %s", etqE);
  }
  webMac4(mc);
  snprintf(l, sizeof(l),
           "<div class=f>%d Carpetas &middot; %d Archivos &middot; %s En Esta Carpeta<br>"
           "Tarjeta %s %s%s &middot; Usado %s &middot; Libre %s<br>"
           "RAM Libre <span id=rf>%u</span> KB &middot; WiFi %d dBm &middot; Activo %lud %02luh %02lum &middot; MAC %s</div></main>",
           nd, nf, tam, tipo, tar, nsd, u, v, (unsigned)(ESP.getFreeHeap() / 1024), WiFi.RSSI(), min / 1440, (min / 60) % 24, min % 60, mc);
  webEnv(l);
  web.sendContent("");
  webSdCierra();
}

static void webArchivo()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (!sdMonta())
    return web.send(200, "text/plain; charset=utf-8", "No Hay MicroSD");
  char p[128];
  strlcpy(p, web.arg("p").c_str(), sizeof(p));
  if (!rutaOk(p))
  {
    webSdCierra();
    return web.send(400, "text/plain; charset=utf-8", "Ruta No Válida");
  }
  File f = SD.open(p, FILE_READ);
  if (!f || f.isDirectory())
  {
    if (f)
      f.close();
    webSdCierra();
    return web.send(404, "text/plain; charset=utf-8", "No Existe");
  }
  if (web.hasArg("dl"))
  {
    char cab[160];
    snprintf(cab, sizeof(cab), "attachment; filename=\"%s\"", strrchr(p, '/') + 1);
    web.sendHeader("Content-Disposition", cab);
    web.streamFile(f, "application/octet-stream");
  }
  else
    web.streamFile(f, "text/plain; charset=utf-8");
  f.close();
  webSdCierra();
}

static void webReinicia()
{
  if (!web.authenticate(WEB_USER, WEB_PASS))
    return web.requestAuthentication();
  if (!webCsrfOk())
    return web.send(403, "text/plain; charset=utf-8", "Prohibido");
  web.send(200, "text/plain; charset=utf-8", "Reiniciando");
  delay(500); // da tiempo a que la respuesta llegue al navegador
  ESP.restart();
}

void webAtender()
{
  m8axParpadeoTick();
  Consola.vigila();
  if (ESP.getMaxAllocHeap() < WEB_RAM_MIN)
    return;
  static bool iniciado = false;
  if (!iniciado)
  {
    if (WiFi.status() != WL_CONNECTED)
      return;
    static const char *cabCsrf[] = {"X-M8AX"};
    web.collectHeaders(cabCsrf, 1);
    web.on("/", webListar);
    web.on("/f", webArchivo);
    web.on("/x", HTTP_POST, webBorrar);
    web.on("/u", HTTP_POST, webSubidaFin, webSubida);
    web.on("/r", HTTP_POST, webReinicia);
    web.on("/s", HTTP_POST, webPantalla);
    web.on("/l", HTTP_POST, webPantallaLuz);
    web.on("/p", HTTP_POST, webParpadeo);
    web.on("/led", HTTP_POST, webLeds);
    web.on("/n", HTTP_POST, webNoche);
    web.on("/b", HTTP_POST, webBrillo);
    web.on("/m", HTTP_POST, webMensaje, webMensajeSube);
    web.on("/a", HTTP_POST, webAuto);
    web.on("/e", webEstado);
    web.on("/consola", webConsolaPag);
    web.on("/c", webConsolaDatos);
    web.on("/h", webHash);
    web.on("/t", HTTP_POST, webTelegram);
    web.onNotFound(webNoEncontrado);
    web.begin();
    iniciado = true;
    Serial.printf("\nM8AX - Servidor Web De La SD En http://%s\n", WiFi.localIP().toString().c_str());
  }
  web.handleClient();
}

String bloqueCriptos(); // se define más abajo, junto a los precios

void wxHistMuestrea(void);

String cifrasTelegram();

static int numSemana(uint32_t epochLocal)
{
  // Semana ISO ( igual que strftime %V ) sin time_t: vale tambien para despues de 2038
  struct tm t;
  m8axGmtime(epochLocal, &t);
  const int anio = t.tm_year + 1900;
  const int wd = (t.tm_wday + 6) % 7; // lunes = 0 ... domingo = 6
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

bool recopilaTelegram()
{
  unsigned long epochTime = timeClient.getEpochTime(); // Obtener segundos desde 1970
  uint32_t epoch = (uint32_t)epochTime;                // Epoch sin signo ( aguanta hasta 2106 )
  struct tm timeinfo_buf;
  m8axGmtime((uint32_t)epoch, &timeinfo_buf);
  struct tm *timeinfo = &timeinfo_buf; // Convertir a una estructura de fecha y hora
  int dia = timeinfo->tm_mday;         // Día del mes (1 a 31)
  int mes = timeinfo->tm_mon + 1;      // Mes (1 a 12)
  int anio = timeinfo->tm_year + 1900; // Año (por defecto es desde 1900)
  int horita = timeinfo->tm_hour;      // Hora
  int minutitos = timeinfo->tm_min;    // Minutos
  int segundos = timeinfo->tm_sec;     // Segundos
  int indice = esp_random() % 6;
  // Formatear la hora en "00:00:00"
  char horaFormateada[9];
  sprintf(horaFormateada, "%02d:%02d:%02d", horita, minutitos, segundos);
  // Formatear la fecha en "dia/mes/año"
  char fechaFormateada[11];
  sprintf(fechaFormateada, "%02d/%02d/%04d", dia, mes, anio);
  String LUNAP = lunitaporc(fechaFormateada, horaFormateada);
  prebitco = preciob().c_str();
  String nuevaAltura = alturab();
  if (nuevaAltura.toInt() > 0)
    alturabloque = nuevaAltura; // si falla, se queda la última buena
  int altura = 1;
  int bloquesPorHalving = 210000;
  int bloquesCompletados = 1;
  int bloquesRestantes = 1;
  float porcentaje = 0.00;
  if (alturabloque.toInt() > 0)
  {
    altura = alturabloque.toInt();
    bloquesCompletados = altura % bloquesPorHalving;
    porcentaje = (bloquesCompletados * 100.0) / bloquesPorHalving;
  }
  // Extraer los últimos 4 dígitos de la mac
  uint8_t mac[6];
  WiFi.macAddress(mac);
  char u4digits[5];
  sprintf(u4digits, "%02X%02X", mac[4], mac[5]);
  std::string quediase = obtenerDiaSemana(std::string(fechaFormateada));
  String numdesemana = convertirARomanos(numSemana(epoch));
  String cadenaEnvio;
  cadenaEnvio.reserve(4000);
  cadenaEnvio = "";
  cadenaEnvio = F("------------------------------------------------------------------------------------------------\n");
  cadenaEnvio += "----------------------- M8AX - NerdMinerV2PG-" + String(u4digits) + " DATOS DE MINERÍA - M8AX ----------------------\n";
  cadenaEnvio += "----------------------------------- " + String(fechaFormateada) + " " + quediase.c_str() + " - " + horaFormateada + " ----------------------------------\n";
  cadenaEnvio += F("------------------------------------------------------------------------------------------------\n");
  quediase.clear(), quediase.shrink_to_fit();
  if (sumatele <= 3999)
  {
    cadenaEnvio += "Mensaje Número - " + convertirARomanos(sumatele) + " | F.C.FW - " + String(__DATE__) + " A Las " + String(__TIME__) + " | Hace - " + String(convertirTiempo(segundosDesdeCompilacion())).c_str() + "\n";
  }
  else
  {
    cadenaEnvio += "Mensaje Número - " + String(sumatele) + " | F.C.FW - " + String(__DATE__) + " A Las " + String(__TIME__) + " | Hace - " + String(convertirTiempo(segundosDesdeCompilacion())).c_str() + "\n";
  }
  if (Tresultado.first != "" && Tresultado.second != "")
  {
    Serial.println("M8AX - Ciudad: " + Tresultado.first);
    Serial.println("M8AX - Temperatura: " + Tresultado.second);
  }
  else
  {
    Tresultado.first = "Quien Sabe Donde";
    Tresultado.second = "xxC";
    Serial.println("M8AX - No Se Pudo Obtener La Ciudad O La Temperatura.");
  }
  cadenaEnvio += quitarAcentos(Tresultado.first) + ", " + Tresultado.second;
  if (salidaypuesta[0])
  {
    cadenaEnvio += String(" | ") + salidaypuesta;
    Serial.printf("M8AX - %s\n", salidaypuesta);
  }
  cadenaEnvio += String(" | UTC ") + ((zonilla >= 0) ? "+" : "") + String(zonilla) + " | " + LUNAP + String(" | Sem - ") + numdesemana + "\n";
  cadenaEnvio += "Tiempo Minando - " + (mineria.timeMining.substring(0, mineria.timeMining.indexOf(" ")).length() == 1 ? "0" + mineria.timeMining.substring(0, mineria.timeMining.indexOf(" ")) : mineria.timeMining.substring(0, mineria.timeMining.indexOf(" "))) + " Días" + mineria.timeMining.substring(mineria.timeMining.indexOf(" ") + 1) + "\n";
  cadenaEnvio += "HR Actual - " + mineria.currentHashRate + " KH/s ( MAX - " + String(maxkh) + " | MIN - " + String(minkh) + " )\n";
  cadenaEnvio += "Temp. De CPU - " + mineria.temp + "° ( MAX - " + String(maxtemp) + "° | MIN - " + String(mintemp) + "° ) | " + obtenerEstadoTemperatura(mineria.temp.toInt()) + "\n";
  cadenaEnvio += "RAM Libre - " + String(ESP.getFreeHeap()) + " Bytes | Max Bloque - " + String(ESP.getMaxAllocHeap()) + " | Último Reinicio - " + motivoReinicio() + "\n";
  if (migaPrevPantalla >= 0)
    cadenaEnvio += "Reinicio En Pantalla - " + String(migaPrevPantalla) + (migaPrevEnvio ? " | Env. Telegram\n" : " | Sin Envío\n");
  if (startTime > 0) // hora a la que arrancó el minero ( la del último reinicio, con unos segundos de margen )
  {
    struct tm tmA;
    m8axGmtime((uint32_t)startTime, &tmA);
    char bufA[64];
    snprintf(bufA, sizeof(bufA), "Último Arranque - %02d/%02d/%04d - %02d:%02d:%02d\n",
             tmA.tm_mday, tmA.tm_mon + 1, tmA.tm_year + 1900, tmA.tm_hour, tmA.tm_min, tmA.tm_sec);
    cadenaEnvio += bufA;
  }
  cadenaEnvio += sdEspacioTexto() + "\n";
  cadenaEnvio += "Plantillas De Bloque - " + mineria.templates + "\n";
  cadenaEnvio += "Shares 32 Bit/Enviados A La Pool - " + mineria.completedShares + "/" + String((unsigned)sharesEnviados) + "\n";
  cadenaEnvio += "Shares Rechazados - " + String((unsigned)sharesRejected) + " - " + String(sharesEnviados ? 100.0 * sharesRejected / sharesEnviados : 0.0, 2) + "%\n";
  cadenaEnvio += "Mejor Dificultad Alcanzada - " + mineria.bestDiff + "\n";
  cadenaEnvio += "Cómputo Total - " + mineria.totalKHashes + " KH - ( " + String(atof(mineria.totalKHashes.c_str()) / 1000, 3) + " MH )\n";
  cadenaEnvio += "Pool De Minería - " + Settings.PoolAddress + "\n";
  cadenaEnvio += "Puerto Del Pool - " + String(Settings.PoolPort) + "\n";
  cadenaEnvio += "Tu Wallet De BTC - " + String(Settings.BtcWallet) + "\n";
  cadenaEnvio += "Precio De BTC - " + String(prebitco) + " | Var. 1 Sem -> " + (variacion1semana.length() ? variacion1semana : String("ERROR")) + " | Var. 1 Día -> " + (variacion1dia.length() ? variacion1dia : String("ERROR")) + "\n";
  if (alturabloque.toInt() > 0)
  {
    cadenaEnvio += "Bloques Minados - " + alturabloque + "\n";
    bloquesCompletados = altura % bloquesPorHalving;
    bloquesRestantes = bloquesPorHalving - bloquesCompletados;
    cadenaEnvio += "Bloques Restantes Para Halving - " + String(bloquesRestantes) + "\n";
    cadenaEnvio += "Progreso Hacia El Halving - " + String(bloquesCompletados) + " Bloques | " + String(porcentaje, 2) + "% Completado\n";
  }
  else
    cadenaEnvio += "Bloques Minados - ERROR | Halving - ERROR ( Sin Datos De Blockstream )\n";
  cadenaEnvio += "Tu IP - " + getPublicIP() + "\n";
  cadenaEnvio += "WiFi RSSI " + String(WiFi.RSSI()) + " | Señal 1 A 6 - " + evaluarRSSI(String(WiFi.RSSI())) + "\n";
  cadenaEnvio += urlsm8ax[indice];
  cadenaEnvio += F("\n------------------------------------------------------------------------------------------------\n");
  cadenaEnvio += bloqueCriptos();
  cadenaEnvio += F("------------------------------------------------------------------------------------------------\n");
  if (mineria.valids.toInt() > 0)
  {
    cadenaEnvio += "||| ¡ BLOQUE MINADO ! ¡ A COBRAR ! :) |||\n";
  }
  else
  {
    cadenaEnvio += "||| ¡ SIN PASTA, SIN GLORIA ! ¡ A SEGUIR CON LA HISTORIA ! |||\n";
  }
  cadenaEnvio += F("------------------------------------------------------------------------------------------------\n");
  cadenaEnvio += F("---------------------------------- M8AX - DATOS NERD - M8AX ------------------------------------\n");
  cadenaEnvio += F("------------------------------------------------------------------------------------------------\n");
  rndnumero = esp_random();
  cadenaEnvio += "Factorización De Número - " + String(rndnumero) + " -> " + factorize(rndnumero) + "\n";
  rndnumero = esp_random();
  cadenaEnvio += "Factorización De Número - " + String(rndnumero) + " -> " + factorize(rndnumero) + "\n";
  rndnumero = esp_random();
  cadenaEnvio += "Factorización De Número - " + String(rndnumero) + " -> " + factorize(rndnumero);
  cadenaEnvio += "\n------------------------------------------------------------------------------------------------\n";
  cadenaEnvio += cifrasTelegram();
  cadenaEnvio += "\n";
  cadenaEnvio += "------------------------------------------------------------------------------------------------\n                                       By M8AX Corp. " + convertirARomanos(anio);
  cadenaEnvio += F("\n------------------------------------------------------------------------------------------------");
  bool botOk = (BOT_TOKEN != "NO CONFIGURADO" && CHAT_ID != "NO CONFIGURADO");
  bool enviado = true;
  if (!sdSinTarjeta) // sin tarjeta no se encola ni se intenta grabar: seria trabajo inutil
  {
    if (!sdGuardadoCiclo) // el mensaje del ciclo entra en la cola una sola vez: ya no se pierde aunque la SD falle
    {
      sdEncola(cadenaEnvio);
      sdGuardadoCiclo = true;
    }
    sdVuelcaCola();
  }
  else if (sdGuardaTelegram(cadenaEnvio)) // no se detectó tarjeta: un solo intento por si la detección falló ( sin encolar )
    Serial.println("M8AX - SD: Tarjeta Detectada Al Grabar, Mensaje Guardado...");
  Serial.printf("M8AX - Tamaño Del Mensaje: %u Caracteres\n", (unsigned)cadenaEnvio.length());
  if (botOk)
    enviado = enviarMensajeATelegram(cadenaEnvio);
  else
  {
    sumatele += 1;
    m8axSonidoPide(SND_TELEGRAM); // sin bot: pitido igualmente al grabar en la SD
  }
  // segunda oportunidad para la SD, con la RAM ya liberada de Telegram: solo si antes falló
  if (sdColaN && !sdSinTarjeta) // ranura vacía: un solo intento por ciclo
    sdVuelcaCola();
  cadenaEnvio = "", cadenaEnvio.reserve(0); // ahora sí se libera, ya sin hacer falta
  return enviado;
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

void ajustarZonaHoraria()
{
  int nueva = obtenHoraPorIP(getPublicIP());
  if (nueva == 1000)
    return;
  if (abs(Settings.Timezone - nueva) <= 1 && Settings.Timezone != nueva)
  {
    long salto = 3600L * (nueva - Settings.Timezone); // los tiempos guardados van en hora local
    if (startTime)
      startTime += salto;
    if (lastTelegramEpochTime)
      lastTelegramEpochTime += salto;
    Settings.Timezone = nueva;
    nvMem.saveConfig(&Settings);
    Serial.println(String("M8AX - Cambiando TimeZone... Actualmente Es UTC ") + (Settings.Timezone >= 0 ? "+" : "") + String(Settings.Timezone));
    timeClient.setTimeOffset(3600 * Settings.Timezone);
  }
  zonilla = Settings.Timezone;
  Serial.println("M8AX - Comprobación De Ajuste De Hora ( TimeZone ), Correcta...");
}

void esp32_2432S028R_Init(void)
{
  getChipInfo();
  tft.init();
  if (nvMem.loadConfig(&Settings))
  {
    // Serial.print("Invert Colors: ");
    // Serial.println(Settings.invertColors);
    // invertColors= false; Si Pantallas Raras...
    // invertColors = Settings.invertColors; Si Pantallas Normales...
    invertColors = Settings.invertColors;
  }
  tft.invertDisplay(invertColors);
  tft.setRotation(1);
  // Swap the colour byte order when rendering
  tft.setSwapBytes(true);
  if (invertColors)
  {
    tft.writecommand(ILI9341_GAMMASET);
    tft.writedata(2);
    delay(120);
    // Gamma curve selected
    tft.writecommand(ILI9341_GAMMASET);
    tft.writedata(1);
  }
  hSPI.begin(TOUCH_CLK, TOUCH_MISO, TOUCH_MOSI, ETOUCH_CS);
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);
  touch.init();
  TFT_eTouchBase::Calibation calibation = {233, 3785, 3731, 120, 2};
  touch.setCalibration(calibation);
  // Configuring screen backlight brightness using ledcontrol channel 0.
  // Using 5000Hz in 8bit resolution, which gives 0-255 possible duty cycle setting.
  ledcSetup(0, 5000, 8);
  ledcAttachPin(TFT_BL, 0);
  ledcWrite(0, Settings.Brightness);
  // background.createSprite(WIDTH, HEIGHT); // Background Sprite
  // background.setSwapBytes(true);
  // render.setDrawer(background);  // Link drawing object to background instance (so font will be rendered on background)
  // render.setLineSpaceRatio(0.9); // Espaciado entre texto
  // Load the font and check it can be read OK
  // if (render.loadFont(NotoSans_Bold, sizeof(NotoSans_Bold)))
  if (render.loadFont(DigitalNumbers, sizeof(DigitalNumbers)))
  {
    Serial.println("M8AX - Inicialización Errónea");
    return;
  }
  {
    Preferences pf;
    if (pf.begin("m8axled", false))
    {
      m8axLedsApagados = pf.getBool("off", false);
      m8axNoche = pf.getUChar("noche", 0);
      pinMode(36, INPUT);
      pf.end();
    }
  }
  {
    Preferences pt;
    if (pt.begin("m8axtg", false))
    {
      int m = pt.getUShort("min", TG_MIN_DEFECTO);
      pt.end();
      if (tgMinutosValido(m))
        tgMinutos = m;
      interval = tgMinutos * 60UL;
    }
  }
  pinMode(LED_PIN, OUTPUT);
  pinMode(LED_PIN_B, OUTPUT);
  pinMode(LED_PIN_G, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(LED_PIN_B, HIGH);
  digitalWrite(LED_PIN_G, HIGH);
  pData.bestDifficulty = "0";
  pData.workersHash = "0";
  pData.workersCount = 0;
  // Serial.println("=========== Fim Display ==============") ;
}

void esp32_2432S028R_AlternateScreenState(void)
{
  Serial.println("M8AX - Cambiando Estado De Pantalla");
  if (m8axPantallaOn)
  {
    ledcWrite(0, 0);
    m8axPantallaOn = false;
  }
  else
  {
    ledcWrite(0, m8axBrillo());
    m8axPantallaOn = true;
  }
}

static volatile bool giroPendiente = false;

void esp32_2432S028R_AlternateRotation(void)
{
  giroPendiente = true; // el giro lo hace la tarea que dibuja la pantalla
}

bool bottomScreenBlue = true;

void printheap()
{
  Serial.printf("M8AX - $$ Free Heap: %u  Max Bloque: %u\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());
}

bool createBackgroundSprite(int16_t wdt, int16_t hgt)
{
  // Si ya hay un sprite de otro tamaño, se libera. Si es del mismo tamaño, se reutiliza.
  if (background.created() && (background.width() != wdt || background.height() != hgt))
    background.deleteSprite();

  // Si no hay RAM contigua, reintenta hasta ~3 s (deja que termine el TLS de otra tarea)
  for (int intento = 0; intento < 30 && !background.created(); intento++)
  {
    background.setColorDepth(16); // antes de crear, nunca con el sprite ya creado
    background.createSprite(wdt, hgt);
    if (!background.created())
      vTaskDelay(pdMS_TO_TICKS(100));
  }

  if (background.created())
  {
    background.setSwapBytes(true);
    render.setDrawer(background);
    render.setLineSpaceRatio(0.9);
  }
  else
  {
    Serial.println("M8AX - #### Sprite Error ####");
    Serial.printf("M8AX - Size W:%d H:%d \n", wdt, hgt);
    printheap();
  }
  return background.created();
}

extern unsigned long mPoolUpdate;

struct Cripto
{
  const char *par;     // par de Binance, ej. BTCUSDT
  const char *simbolo; // texto que se ve en pantalla
  float precio;        // último precio (0 = sin datos)
  int8_t tendencia;    // 0 = sin datos, 1 = sube, -1 = baja
};

const int NUM_CRIPTOS = 18; // 3 páginas de 6
int paginaCriptos = 0;      // página que se está enseñando (0, 1 o 2)

// Cada página tiene 6 monedas: [recuadro 1: 2] [recuadro 2: 2] [recuadro 3: 2]
Cripto criptos[NUM_CRIPTOS] = {
    // Página 0
    {"BTCUSDT", "BTC", 0},
    {"ETHUSDT", "ETH", 0},
    {"XRPUSDT", "XRP", 0},
    {"ADAUSDT", "ADA", 0},
    {"SOLUSDT", "SOL", 0},
    {"BNBUSDT", "BNB", 0},
    // Página 1
    {"DOGEUSDT", "DOGE", 0},
    {"TRXUSDT", "TRX", 0},
    {"AVAXUSDT", "AVAX", 0},
    {"LINKUSDT", "LINK", 0},
    {"SUIUSDT", "SUI", 0},
    {"DOTUSDT", "DOT", 0},
    // Página 2
    {"LTCUSDT", "LTC", 0},
    {"BCHUSDT", "BCH", 0},
    {"XLMUSDT", "XLM", 0},
    {"UNIUSDT", "UNI", 0},
    {"NEARUSDT", "NEAR", 0},
    {"ATOMUSDT", "ATOM", 0}};

unsigned long ultimaActualizacionCriptos = 0;
unsigned long ultimaRotacionCriptos = 0; // última vez que cambió de página la barra
bool preciosCriptosOk = false;           // true si la última petición de precios fue bien
unsigned long ultimoOkCriptos = 0;

bool obtenerPreciosCriptos()
{
  if (WiFi.status() != WL_CONNECTED)
    return false;

  String query = "/api/v3/ticker/price?symbols=%5B";
  for (int i = 0; i < NUM_CRIPTOS; i++)
  {
    query += "%22";
    query += criptos[i].par;
    query += "%22";
    if (i < NUM_CRIPTOS - 1)
      query += ",";
  }
  query += "%5D";

  const char *hosts[] = {"https://api.binance.com", "https://data-api.binance.vision"};
  for (int h = 0; h < 2; h++)
  {
    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient http;
    http.setTimeout(2500);
    http.setConnectTimeout(2500);
    if (!http.begin(client, String(hosts[h]) + query))
      continue;
    int httpCode = http.GET();
    if (httpCode == HTTP_CODE_OK)
    {
      String payload = http.getString();
      http.end();
      DynamicJsonDocument doc(4096);
      if (!deserializeJson(doc, payload))
      {
        bool ok = false;
        for (JsonObject o : doc.as<JsonArray>())
        {
          const char *sym = o["symbol"];
          const char *pr = o["price"];
          if (!sym || !pr)
            continue;
          for (int j = 0; j < NUM_CRIPTOS; j++)
          {
            if (strcmp(sym, criptos[j].par) == 0)
            {
              float nuevo = atof(pr);
              if (criptos[j].precio > 0)
              {
                if (nuevo > criptos[j].precio)
                  criptos[j].tendencia = 1;
                else if (nuevo < criptos[j].precio)
                  criptos[j].tendencia = -1;
              }
              criptos[j].precio = nuevo;
              ok = true;
            }
          }
        }
        if (ok)
        {
          ultimoOkCriptos = millis();
          Serial.println("M8AX - Precios De Criptos Actualizados (Binance)");
          for (int j = 0; j < NUM_CRIPTOS; j++)
          {
            const char *flecha = criptos[j].tendencia > 0 ? "SUBE" : (criptos[j].tendencia < 0 ? "BAJA" : "----");
            Serial.printf("  %-5s %12.4f USDT  %s\n", criptos[j].simbolo, criptos[j].precio, flecha);
          }
          return true;
        }
      }
    }
    else
    {
      Serial.printf("M8AX - Error HTTP Binance (%s): %d\n", hosts[h], httpCode);
      http.end();
    }
  }
  return false;
}

String formatoPrecio(float p)
{
  if (p <= 0)
    return "---";
  char buf[16];
  if (p >= 1000)
    snprintf(buf, sizeof(buf), "%.0f", p);
  else if (p >= 100)
    snprintf(buf, sizeof(buf), "%.1f", p);
  else if (p >= 10)
    snprintf(buf, sizeof(buf), "%.2f", p);
  else if (p >= 1)
    snprintf(buf, sizeof(buf), "%.3f", p);
  else
    snprintf(buf, sizeof(buf), "%.4f", p);
  return String(buf);
}

// Bloque de precios para Telegram y la SD: 6 columnas x 3 filas, todas las celdas del mismo ancho y centradas en 96 caracteres
String bloqueCriptos()
{
  const int ANCHO = 96;
  const int COLS = 6;
  const int CELDA = ANCHO / COLS; // 16 caracteres por moneda
  int wSim = 0, wPre = 0;
  for (int i = 0; i < NUM_CRIPTOS; i++)
  {
    int a = strlen(criptos[i].simbolo);
    int b = formatoPrecio(criptos[i].precio).length();
    if (a > wSim)
      wSim = a;
    if (b > wPre)
      wPre = b;
  }
  int wCelda = wSim + 1 + wPre;
  if ((CELDA - wCelda) % 2) // que sobre lo mismo a izquierda y derecha
  {
    wPre++;
    wCelda++;
  }
  int margen = (CELDA - wCelda) / 2;
  if (margen < 0)
    margen = 0;

  String r;
  r.reserve(450);
  String t = " M8AX - PRECIOS CRIPTO (USDT) - M8AX ";
  int izq = (ANCHO - (int)t.length()) / 2;
  for (int i = 0; i < izq; i++)
    r += '-';
  r += t;
  for (int i = 0; i < ANCHO - izq - (int)t.length(); i++)
    r += '-';
  r += "\n------------------------------------------------------------------------------------------------\n";
  for (int fila = 0; fila < NUM_CRIPTOS / COLS; fila++)
  {
    for (int col = 0; col < COLS; col++)
    {
      Cripto &c = criptos[fila * COLS + col];
      String precio = formatoPrecio(c.precio);
      for (int i = 0; i < margen; i++)
        r += ' ';
      r += c.simbolo;
      for (int i = strlen(c.simbolo); i < wSim; i++) // símbolo pegado a la izquierda
        r += ' ';
      r += ' ';
      for (int i = precio.length(); i < wPre; i++) // precio pegado a la derecha
        r += ' ';
      r += precio;
      for (int i = 0; i < margen; i++)
        r += ' ';
    }
    r += '\n';
  }
  if (ultimoOkCriptos == 0)
    r += "\n  AVISO - Binance No Ha Contestado Desde Que Arrancó El Minero, Aún No Hay Precios\n";
  else if ((millis() - ultimoOkCriptos) / 60000UL >= 10)
    r += "\n  AVISO - Binance No Contesta Desde Hace " + String((millis() - ultimoOkCriptos) / 60000UL) + " Min, Los Precios De Arriba Son De Entonces\n";
  return r;
}

const int BARRA_CX[3] = {54, 159, 266}; // centro horizontal de cada recuadro
const int BARRA_MEDIO_ANCHO = 44;       // mitad del ancho útil dentro de cada recuadro
const int BARRA_SPR_Y = 186;            // y real donde empieza el sprite de texto
const int BARRA_SPR_H = 42;             // alto del sprite
const int BARRA_FILA_Y[2] = {190, 204}; // y real de cada moneda (arriba, abajo)
const int BARRA_PIE_Y = 220;            // y real de la línea de abajo (webs / By M8AX)
const int BARRA_PRECIO_TAM = 8;         // tamaño de la letra digital del precio
const bool BARRA_MOSTRAR_USDT = true;   // false = quita el "USDT" de cada línea
const int BARRA_ETIQ_DY = 3;            // bajada extra de símbolo y USDT para alinearlos con el precio
// Textos de abajo de cada recuadro (máx. 14 letras para que quepan).
const uint16_t BARRA_COLOR_SUBE = 0x07E0; // verde brillante
const uint16_t BARRA_COLOR_BAJA = 0xFC00; // naranja brillante
const char *BARRA_PIE[3] = {"opensea.io/m8ax", " youtube.com/m8ax", "\\\\\\ By M8AX ///"};
const unsigned long BARRA_REFRESCO_MS = 60000; // cada cuántos ms se repinta la barra
const unsigned long BARRA_PRECIOS_MS = 300000; // cada cuántos ms se piden precios nuevos (300000 = 5 min)

/***********************************************************************************************
 *
 *   Carita de ánimo: ojo guiñando ( guiña y abre ) o cara sacando la lengua ( sale y entra ).
 *   Cara grande centrada en la pantalla de 320 x 240. Dura 3 segundos en total.
 *
 ***********************************************************************************************/
static void animoOjo(int x, int y)
{
  tft.fillCircle(x, y, 20, TFT_WHITE);
  tft.drawCircle(x, y, 20, TFT_BLACK);
  tft.fillCircle(x + 4, y + 3, 9, TFT_BLACK);
  tft.fillCircle(x + 7, y - 1, 3, TFT_WHITE); // brillo
}

static void animoArco(int cx, int cy, int r, int a0, int a1, int grosor, uint16_t color)
{
  for (int a = a0; a <= a1; a += 3)
  {
    float rad = a * 0.0174533f;
    tft.fillCircle(cx + (int)lroundf(r * cosf(rad)), cy + (int)lroundf(r * sinf(rad)), grosor, color);
  }
}

static void animoSonrisa()
{
  animoArco(160, 100, 62, 25, 155, 4, TFT_BLACK);
}

static void animoOjoDcho(bool abierto)
{
  tft.fillCircle(198, 84, 24, TFT_YELLOW); // borra lo que hubiera
  if (abierto)
    animoOjo(198, 84);
  else
    animoArco(198, 96, 18, 200, 340, 4, TFT_BLACK); // ojo cerrado
}

static void animoLengua(bool fuera)
{
  tft.fillRect(134, 148, 52, 48, TFT_YELLOW); // borra lengua y sonrisa de esa zona
  animoSonrisa();
  if (fuera)
  {
    tft.fillRoundRect(140, 152, 40, 42, 16, TFT_RED);
    tft.drawFastVLine(160, 160, 24, TFT_MAROON);
  }
}

static void animoCarita(bool guino)
{
  tft.fillScreen(TFT_BLACK);
  tft.fillCircle(160, 106, 102, TFT_ORANGE);
  tft.fillCircle(160, 106, 98, TFT_YELLOW);
  animoOjo(122, 84);
  animoOjo(198, 84);
  animoSonrisa();
  tft.setTextDatum(TC_DATUM);
  tft.setTextPadding(0);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE);
  tft.drawString("... By M8AX ...", 160, 214);
  if (guino)
  {
    delay(600);
    animoOjoDcho(false);
    delay(600);
    animoOjoDcho(true);
    delay(500);
    animoOjoDcho(false);
    delay(600);
    animoOjoDcho(true);
    delay(700);
  }
  else
  {
    delay(500);
    animoLengua(true);
    delay(800);
    animoLengua(false);
    delay(400);
    animoLengua(true);
    delay(800);
    animoLengua(false);
    delay(500);
  }
}

/***********************************************************************************************
 *
 *   Mensaje de ánimo: 6 variantes al azar ( 4 textos centrados + ojo guiñando + lengua ).
 *   Siempre dura 3 segundos. El color del texto se elige al azar cada vez.
 *
 ***********************************************************************************************/
static void mensajeAnimo(uint32_t n)
{
  uint8_t v = n % 6;
  if (v >= 4)
  {
    animoCarita(v == 4);
    tft.setTextDatum(TL_DATUM);
    tft.setTextSize(1);
    return;
  }
  const char *lineas[6];
  int nl;
  if (v == 0)
  {
    lineas[0] = "La Esperanza Es";
    lineas[1] = "Lo Ultimo Que";
    lineas[2] = "Se Pierde...";
    lineas[3] = "Lo Conseguiremos!";
    lineas[4] = "";
    lineas[5] = "VAMOS !";
    nl = 6;
  }
  else if (v == 1)
  {
    lineas[0] = "Hope Is The Last";
    lineas[1] = "Thing To Lose, We";
    lineas[2] = "Will Achieve It!";
    lineas[3] = "";
    lineas[4] = "COME ON !";
    nl = 5;
  }
  else if (v == 2)
  {
    lineas[0] = "Paciencia, Que Un";
    lineas[1] = "Dia Seremos Ricos";
    lineas[2] = "Y Lo Celebraremos";
    lineas[3] = "";
    lineas[4] = "ANIMO !";
    nl = 5;
  }
  else
  {
    lineas[0] = "Someday We Will";
    lineas[1] = "Be Rich, Keep";
    lineas[2] = "Mining, Friend!";
    lineas[3] = "";
    lineas[4] = "NEVER GIVE UP !";
    nl = 5;
  }
  int y = (240 - (nl * 24 + 8 + 16)) / 2;
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(TC_DATUM);
  tft.setTextPadding(0);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(3);
  tft.setTextColor(colors[esp_random() % (sizeof(colors) / sizeof(colors[0]))]);
  for (int i = 0; i < nl; i++, y += 24)
    tft.drawString(lineas[i], 160, y);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE);
  tft.drawString("... By M8AX ...", 160, y + 8);
  delay(3000);
  tft.setTextDatum(TL_DATUM);
  tft.setTextSize(1);
}

static bool mensajeBloque(bool ingles)
{
  const char *lineas[3];
  if (ingles)
  {
    lineas[0] = "YOU MINED A";
    lineas[1] = "BLOCK CHAMPION";
    lineas[2] = "CONGRATULATIONS!";
  }
  else
  {
    lineas[0] = "HAS MINADO UN";
    lineas[1] = "BLOQUE CAMPEON";
    lineas[2] = "ENHORABUENA!";
  }
  int y = (240 - (3 * 24 + 40 + 32)) / 2;
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(TC_DATUM);
  tft.setTextPadding(0);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(3);
  tft.setTextColor(colors[esp_random() % (sizeof(colors) / sizeof(colors[0]))]);
  for (int i = 0; i < 3; i++, y += 24)
    tft.drawString(lineas[i], 160, y);
  y += 40; // doble espacio
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE);
  tft.drawString("... By M8AX ...", 160, y);
  tft.drawString("youtube.com/m8ax", 160, y + 20);

  bool tocado = false;
  unsigned long t0 = millis();
  int16_t tx, ty;
  while (millis() - t0 < BLOQUE_AVISO_VISIBLE_MS)
  {
    if (touch.getXY(tx, ty))
    {
      tocado = true;
      break;
    }
    delay(30);
  }
  tft.setTextDatum(TL_DATUM);
  tft.setTextSize(1);
  return tocado;
}

/***********************************************************************************************
 *
 *   Cartel al tocar el centro de la barra de precios: "No Toques" en español o en inglés
 *   ( al azar ), centrado, durante 1 segundo. \xA8 = ¿   \xAD = ¡   \x82 = é en la fuente 1.
 *
 ***********************************************************************************************/
static void cartelNoToques()
{
  bool ingles = esp_random() & 1;
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.setTextPadding(0);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(3);
  tft.setTextColor(colors[esp_random() % (sizeof(colors) / sizeof(colors[0]))]);
  if (ingles)
  {
    tft.drawString("Don't Touch!", 160, 84);
    tft.drawString("Why Are You", 160, 132);
    tft.drawString("Touching?", 160, 162);
  }
  else
  {
    tft.drawString("\xADNo Toques!", 160, 96);
    tft.drawString("\xA8Por Qu\x82 Tocas?", 160, 144);
  }
  delay(1000);
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(TL_DATUM);
  tft.setTextSize(1);

  // Si se deja el dedo puesto, no vuelve a salir hasta que se levante ( espera 3 s como mucho )
  int16_t tx, ty;
  unsigned long t0 = millis();
  while (touch.getXY(tx, ty) && millis() - t0 < 3000)
    delay(30);
}

/***********************************************************************************************
 *
 *   Pinta un recuadro de la barra de abajo ( 2 monedas + texto del pie ). Vale para un sprite
 *   o para la pantalla directa: si no hay RAM para el sprite, el texto sale igual sin él.
 *   ox, oy = esquina del recuadro donde empieza a dibujar ( 0, 0 dentro del sprite ).
 *
 ***********************************************************************************************/
template <typename T>
static void barraRecuadro(T &d, int ox, int oy, int col)
{
  const int MED = 54;
  render.setDrawer(d);
  render.setLineSpaceRatio(1);
  render.setAlignment(Align::TopLeft);
  render.setFontSize(BARRA_PRECIO_TAM);
  d.setFreeFont(NULL);
  d.setTextFont(1);
  d.setTextSize(1);

  for (int fila = 0; fila < 2; fila++)
  {
    Cripto &c = criptos[paginaCriptos * 6 + col * 2 + fila];
    int y = oy + BARRA_FILA_Y[fila] - BARRA_SPR_Y;
    int xl = ox + MED - BARRA_MEDIO_ANCHO;
    int xr = ox + MED + BARRA_MEDIO_ANCHO;
    int ini = xl + strlen(c.simbolo) * 6 + 1;
    int fin = xr;
    d.setTextDatum(TL_DATUM);
    d.setTextColor(TFT_YELLOW);
    d.drawString(c.simbolo, xl, y + BARRA_ETIQ_DY);
    if (BARRA_MOSTRAR_USDT)
    {
      d.setTextDatum(TR_DATUM);
      d.setTextColor(TFT_CYAN);
      d.drawString("USDT", xr, y + BARRA_ETIQ_DY);
      fin = xr - 24 - 1;
    }
    uint16_t colorPrecio = TFT_WHITE;
    if (c.tendencia > 0)
      colorPrecio = BARRA_COLOR_SUBE;
    else if (c.tendencia < 0)
      colorPrecio = BARRA_COLOR_BAJA;
    render.cdrawString(formatoPrecio(c.precio).c_str(), (ini + fin) / 2, y, colorPrecio);
  }
  d.setTextDatum(TC_DATUM);
  colorM8 = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  d.setTextColor(colors[colorM8]);
  d.drawString(BARRA_PIE[col], ox + MED, oy + BARRA_PIE_Y - BARRA_SPR_Y);
  d.setTextDatum(TL_DATUM);
}

/***********************************************************************************************
 *
 *   Barra de precios de abajo ( función completa ). Un sprite pequeño por recuadro; si no hay
 *   RAM para alguno, ese recuadro se escribe directo en la pantalla.
 *
 ***********************************************************************************************/
void printPoolData()
{
  if ((hasChangedScreen) || (mPoolUpdate == 0) || (millis() - mPoolUpdate > BARRA_REFRESCO_MS))
  {
    if (Settings.PoolAddress != "tn.vkbit.com")
    {
      background.deleteSprite();                                             // libera un sprite viejo que haya dejado otra pantalla
                                                                             // Precios: como mucho 1 petición cada 300 segundos. Cada petición cambia de página.
      bool sinPrecios = (ultimoOkCriptos == 0);                              // todavía no ha llegado ningún precio desde el arranque
      unsigned long esperaPrecios = sinPrecios ? 15000UL : BARRA_PRECIOS_MS; // sin precios, reintenta pronto
      if ((ultimaActualizacionCriptos == 0 || millis() - ultimaActualizacionCriptos > esperaPrecios) && (sinPrecios || !pantallaPesadaActiva()))
      {
        preciosCriptosOk = obtenerPreciosCriptos();
        Serial.printf("M8AX - Stack Libre Minimo: %u Bytes\n", (unsigned)uxTaskGetStackHighWaterMark(NULL));
        if (ultimaActualizacionCriptos == 0)
          ultimaRotacionCriptos = millis(); // la primera vez no cambia de página
        ultimaActualizacionCriptos = millis();
      }
      // Cada minuto cambia de página con los precios que ya hay, si la última petición fue bien
      if (millis() - ultimaRotacionCriptos > BARRA_REFRESCO_MS)
      {
        if (preciosCriptosOk)
          paginaCriptos = (paginaCriptos + 1) % (NUM_CRIPTOS / 6);
        ultimaRotacionCriptos = millis();
      }
      mPoolUpdate = millis();
      // 1) Fondo completo de la barra (borra todo lo anterior)
      if (bottomScreenBlue)
        tft.pushImage(0, 170, 320, 70, bottonPoolScreen);
      else
        tft.pushImage(0, 170, 320, 70, bottonPoolScreen_g);

      // 2) Un sprite pequeño por recuadro; si no hay RAM, ese recuadro va directo a la pantalla
      for (int col = 0; col < 3; col++)
      {
        const int x0 = BARRA_CX[col] - 54;
        background.setColorDepth(16);
        background.createSprite(108, BARRA_SPR_H);
        if (background.created())
        {
          background.setSwapBytes(true);
          if (bottomScreenBlue)
            background.pushImage(-x0, -(BARRA_SPR_Y - 170), 320, 70, bottonPoolScreen);
          else
            background.pushImage(-x0, -(BARRA_SPR_Y - 170), 320, 70, bottonPoolScreen_g);
          barraRecuadro(background, 0, 0, col);
          background.pushSprite(x0, BARRA_SPR_Y);
          background.deleteSprite();
        }
        else
        {
          Serial.println("M8AX - Barra: Sin RAM Para El Sprite, Dibujo Directo");
          barraRecuadro(tft, x0, BARRA_SPR_Y, col);
        }
      }
      render.setDrawer(background);
    }
    else
    {
      pData.bestDifficulty = "TESTNET";
      pData.workersHash = "TESTNET";
      pData.workersCount = 1;
      tft.fillRect(0, 170, 320, 70, TFT_DARKGREEN);
      background.deleteSprite(); // libera un sprite viejo que haya dejado otra pantalla
      background.createSprite(320, 40);
      background.fillSprite(TFT_DARKGREEN);
      if (!background.created())
      {
        Serial.println("M8AX - ###### POOL SPRITE ERROR ######");
        printheap();
      }
      background.setFreeFont(FF24);
      background.setTextDatum(TL_DATUM);
      background.setTextSize(1);
      background.setTextColor(TFT_WHITE, TFT_DARKGREEN);
      background.drawString("TESTNET", 50, 0, GFXFF);
      background.pushSprite(0, 185);
      mPoolUpdate = millis();
      Serial.println("Testnet");
      background.deleteSprite();
    }
  }
}

enum
{
  C_TOTAL,
  C_TEMPL,
  C_BEST,
  C_SHARES,
  C_HORAS,
  C_VALIDS,
  C_CABECERA,
  C_HASH,
  C_POOL,
  N_CAMPOS
};

#define M8_IZQ 0
#define M8_DER 1
#define M8_CEN 2

#define NCOLORES (sizeof(colors) / sizeof(colors[0]))

struct Fondo
{
  const uint16_t *img;
  int w, h;
};
static const Fondo F_MINER = {MinerScreen, MinerWidth, MinerHeight};
static const Fondo F_RELOJ = {minerClockScreen, minerClockWidth, minerClockHeight};
static const Fondo F_PRECIO = {priceScreen, priceScreenWidth, priceScreenHeight};

#define LON_CACHE 32
typedef char Cache[LON_CACHE];

#define INVALIDAR(c, n)              \
  do                                 \
  {                                  \
    for (int _i = 0; _i < (n); _i++) \
    {                                \
      (c)[_i][0] = 1;                \
      (c)[_i][1] = 0;                \
    }                                \
  } while (0)

static bool abrirCampo(const Fondo &f, int x, int y, int w, int h)
{
  if (!createBackgroundSprite(w, h))
    return false;
  background.pushImage(-x, -y, f.w, f.h, f.img);
  return true;
}

static void cerrarCampo(int x, int y)
{
  background.pushSprite(x, y);
  background.deleteSprite();
}

static void campo(const Fondo &f, int x, int y, int w, int h, const char *txt, Cache c,
                  int tam, uint16_t col, int modo)
{
  if (strncmp(c, txt, LON_CACHE - 1) == 0)
    return;
  if (!abrirCampo(f, x, y, w, h))
    return;
  strlcpy(c, txt, LON_CACHE);
  render.setFontSize(tam);
  if (modo == M8_DER)
    render.rdrawString(txt, w - 1, 0, col);
  else if (modo == M8_CEN)
  {
    render.setAlignment(Align::TopCenter);
    render.drawString(txt, w / 2, 0, col);
  }
  else
  {
    render.setAlignment(Align::TopLeft);
    render.drawString(txt, 0, 0, col);
  }
  cerrarCampo(x, y);
}

static void campoLibre(const Fondo &f, int x, int y, int w, int h, const char *txt, Cache c,
                       const GFXfont *fuente, uint16_t col)
{
  if (strncmp(c, txt, LON_CACHE - 1) == 0)
    return;
  if (!abrirCampo(f, x, y, w, h))
    return;
  strlcpy(c, txt, LON_CACHE);
  background.setFreeFont(fuente);
  background.setTextSize(1);
  background.setTextDatum(TL_DATUM);
  background.setTextColor(col);
  background.drawString(txt, 0, 0, GFXFF);
  cerrarCampo(x, y);
}

static void barra(int x0, int x1, int y, long pintada, int &ant)
{
  int total = x1 - x0;
  if (pintada < 0)
    pintada = 0;
  if (pintada > total)
    pintada = total;
  int p = (int)pintada;
  if (p == ant)
    return;
  ant = p;
  uint16_t col = colors[esp_random() % NCOLORES];
  tft.drawFastHLine(x0, y - 1, p + 1, TFT_DARKGREY);
  tft.drawFastHLine(x0, y, p + 1, col);
  tft.drawFastHLine(x0, y + 1, p + 1, TFT_DARKGREY);
  if (p < total)
    tft.fillRect(x0 + p + 1, y - 1, total - p, 3, TFT_DARKGREY);
}

static void barraGruesa(int x0, int x1, int y, long pintada, int &ant)
{
  int total = x1 - x0;
  if (pintada < 0)
    pintada = 0;
  if (pintada > total)
    pintada = total;
  int p = (int)pintada;
  if (p == ant)
    return;
  ant = p;
  uint16_t col = colors[esp_random() % NCOLORES];
  if (p > 0)
    tft.fillRect(x0, y - 1, p, 4, col);
  tft.fillRect(x0 + p, y - 1, total + 1 - p, 4, TFT_DARKGREY);
}

static void logSerie(uint32_t epoch)
{
  static uint32_t ult = 0;
  if (epoch - ult < 0)
    return;
  ult = epoch;
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(),
                mineria.currentHashRate.c_str(), mineria.temp.c_str());
}

static void tareasPeriodicas()
{
  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

void esp32_2432S028R_MinerScreen(unsigned long mElapsed)
{
  static Cache cache[N_CAMPOS];
  static int ant[6] = {-1, -1, -1, -1, -1, -1};
  static char poolCorto[16];

  mineria = getMiningData(mElapsed);
  detectar = 0;

  uint32_t epoch = (uint32_t)timeClient.getEpochTime();
  struct tm timeinfo_buf;
  m8axGmtime(epoch, &timeinfo_buf);
  struct tm *timeinfo = &timeinfo_buf;
  int anio = timeinfo->tm_year + 1900;
  int horita = timeinfo->tm_hour;
  int minutitos = timeinfo->tm_min;
  int segundos = timeinfo->tm_sec;
  int wday = timeinfo->tm_wday;
  int diaSemana = wday == 0 ? 7 : wday;
  int diaDelAno = timeinfo->tm_yday;
  int segundosDelDia = horita * 3600 + minutitos * 60 + segundos;
  uint32_t segundosDelAno = diaDelAno * 86400 + segundosDelDia;
  uint32_t segundosTotalesDelAno = esBisiesto(anio) ? 366 * 86400 : 365 * 86400;

  tft.setTextFont(1);
  tft.setTextSize(1);
  printPoolData();

  if (hasChangedScreen)
  {
    tft.pushImage(0, 0, initWidth, initHeight, MinerScreen);
    INVALIDAR(cache, N_CAMPOS);
    for (int i = 0; i < 6; i++)
      ant[i] = -1;

    const char *p = Settings.PoolAddress.c_str();
    static const char *const prefijos[] = {"stratum+tcp://", "pool.", "web.", "eu.", "stratum."};
    for (int i = 0; i < 5; i++)
      if (strncmp(p, prefijos[i], strlen(prefijos[i])) == 0)
        p += strlen(prefijos[i]);
    strlcpy(poolCorto, p, sizeof(poolCorto));
  }
  hasChangedScreen = false;

  campo(F_MINER, 190, 143, 84, 21, mineria.totalMHashes.c_str(), cache[C_TOTAL], 14, TFT_BLACK, M8_DER);
  campo(F_MINER, 188, 21, 74, 27, mineria.templates.c_str(), cache[C_TEMPL], 16, 0xDEDB, M8_IZQ);
  campo(F_MINER, 188, 48, 74, 26, mineria.bestDiff.c_str(), cache[C_BEST], 16, 0xDEDB, M8_IZQ);
  campo(F_MINER, 188, 74, 74, 29, mineria.completedShares.c_str(), cache[C_SHARES], 18, 0xDEDB, M8_IZQ);
  campo(F_MINER, 190, 106, 121, 17, mineria.timeMining.c_str(), cache[C_HORAS], 12, 0xDEDB, M8_DER);
  campo(F_MINER, 262, 56, 50, 42, mineria.valids.c_str(), cache[C_VALIDS], 24,
        (mineria.valids.toInt() == 0) ? 0xF00F : 0x07E0, M8_CEN);

  {
    char clave[LON_CACHE];
    snprintf(clave, sizeof(clave), "%s|%s", mineria.temp.c_str(), mineria.currentTime.c_str());
    if (strncmp(clave, cache[C_CABECERA], LON_CACHE - 1) != 0 && abrirCampo(F_MINER, 190, 1, 98, 20))
    {
      strlcpy(cache[C_CABECERA], clave, LON_CACHE);
      render.setFontSize(10);
      render.rdrawString(mineria.temp.c_str(), 49, 0, TFT_BLACK);
      render.setFontSize(4);
      render.rdrawString("0", 54, 2, TFT_BLACK);
      render.setFontSize(10);
      render.rdrawString(mineria.currentTime.c_str(), 96, 0, TFT_BLACK);
      cerrarCampo(190, 1);
    }
  }

  campo(F_MINER, 0, 116, 122, 42, mineria.currentHashRate.c_str(), cache[C_HASH], 30, TFT_BLACK, M8_DER);

  {
    char txt[32];
    int xTxt;
    int ciclo = segundos % 20;
    if (ciclo < 5 && poolCorto[0] != 0)
    {
      strlcpy(txt, poolCorto, sizeof(txt));
      xTxt = 69 - (int)strlen(txt) * 3 - 20;
    }
    else if (ciclo >= 10 && ciclo < 15)
    {
      snprintf(txt, sizeof(txt), "Heap %u/%uKB", (unsigned)(ESP.getFreeHeap() / 1024), (unsigned)(ESP.getMaxAllocHeap() / 1024));
      xTxt = 69 - (int)strlen(txt) * 3 - 20;
    }
    else
    {
      strcpy(txt, (segundos % 2 == 0) ? "- EHD-MDDD -" : "- MvIiIaX -");
      xTxt = 33 - 20;
    }
    if (strncmp(txt, cache[C_POOL], LON_CACHE - 1) != 0 && abrirCampo(F_MINER, 20, 105, 100, 11))
    {
      strlcpy(cache[C_POOL], txt, LON_CACHE);
      colorI = esp_random() % NCOLORES;
      background.setTextFont(1);
      background.setTextSize(1);
      background.setTextColor(colors[colorI]);
      background.setCursor(xTxt, 2);
      background.print(txt);
      cerrarCampo(20, 105);
    }
  }

  tft.startWrite();
  barra(155, 310, 104, (long)(310 - 155) * segundosDelDia / 86400, ant[0]);
  barra(155, 310, 124, (long)(310 - 155) * segundos / 59, ant[1]);
  barra(3, 167, 161, (long)(167 - 3) * diaSemana / 7, ant[2]);
  barra(173, 316, 137, (long)(316 - 173) * mineria.currentHashRate.toInt() / 1000, ant[3]);
  barra(110, 212, 11, (long)(212 - 110) * minutitos / 59, ant[4]);
  barra(184, 316, 165, (long)(316 - 184) * (segundosDelAno / 60) / (segundosTotalesDelAno / 60), ant[5]);
  tft.endWrite();

  tareasPeriodicas();
  logSerie(epoch);
  manejandoLeds(mineria.currentHashRate.toFloat());
#ifdef DEBUG_MEMORY
  printheap();
#endif
}

enum
{
  K_HASH,
  K_ALTURA,
  K_PRECIO,
  K_HORA,
  K_FECHA,
  N_CAMPOS_K
};

void esp32_2432S028R_ClockScreen(unsigned long mElapsed)
{
  static Cache cache[N_CAMPOS_K];
  static int ant[2] = {-1, -1};

  mineria = getMiningData(mElapsed);

  uint32_t epoch = (uint32_t)timeClient.getEpochTime();
  struct tm timeinfo_buf;
  m8axGmtime(epoch, &timeinfo_buf);
  struct tm *timeinfo = &timeinfo_buf;
  int dia = timeinfo->tm_mday;
  int mes = timeinfo->tm_mon + 1;
  int anio = timeinfo->tm_year + 1900;
  int diaDelAno = timeinfo->tm_yday;
  int horita = timeinfo->tm_hour;
  int minutitos = timeinfo->tm_min;
  int segundos = timeinfo->tm_sec;
  int segundosDelDia = horita * 3600 + minutitos * 60 + segundos;
  uint32_t segundosDelAno = diaDelAno * 86400 + segundosDelDia;
  uint32_t segundosTotalesDelAno = esBisiesto(anio) ? 366 * 86400 : 365 * 86400;

  char horaFormateada[9];
  snprintf(horaFormateada, sizeof(horaFormateada), "%02d:%02d:%02d", horita, minutitos, segundos);
  char fechaFormateada[11];
  snprintf(fechaFormateada, sizeof(fechaFormateada), "%02d/%02d/%04d", dia, mes, anio);

  if (hasChangedScreen)
  {
    tft.pushImage(0, 0, minerClockWidth, minerClockHeight, minerClockScreen);
    INVALIDAR(cache, N_CAMPOS_K);
    ant[0] = ant[1] = -1;
  }
  detectar = 0;
  printPoolData();
  if (detectar2 == 0)
  {
    prebitco = preciob().c_str();
    {
      String n = alturab();
      if (n.toInt() > 0)
        alturabloque = n;
    }
  }
  detectar2++;
  if (detectar2 % 60 == 0)
  {
    prebitco = preciob().c_str();
    {
      String n = alturab();
      if (n.toInt() > 0)
        alturabloque = n;
    }
  }
  hasChangedScreen = false;

  campo(F_RELOJ, 0, 130, 96, 30, mineria.currentHashRate.c_str(), cache[K_HASH], 22, TFT_BLACK, M8_DER);
  campo(F_RELOJ, 170, 139, 85, 22, alturabloque.c_str(), cache[K_ALTURA], 18, TFT_BLACK, M8_DER);
  campoLibre(F_RELOJ, 202, 3, 97, 24, prebitco.c_str(), cache[K_PRECIO], FSSB9, TFT_BLACK);
  campoLibre(F_RELOJ, 145, 42, 154, 33, horaFormateada, cache[K_HORA], FF23, TFT_WHITE);
  campoLibre(F_RELOJ, 125, 80, 174, 27, fechaFormateada, cache[K_FECHA], FF23, TFT_WHITE);

  tft.startWrite();
  barraGruesa(124, 312, 117, (long)(312 - 124) * (segundosDelAno / 60) / (segundosTotalesDelAno / 60), ant[0]);
  barraGruesa(124, 312, 32, (long)(312 - 124) * segundos / 59, ant[1]);
  tft.endWrite();

  logSerie(epoch);
  tareasPeriodicas();
  manejandoLeds(mineria.currentHashRate.toFloat());
#ifdef DEBUG_MEMORY
  printheap();
#endif
}

void esp32_2432S028R_m8axScreen2(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  unsigned long epochTime = timeClient.getEpochTime(); // Obtener segundos desde 1970
  uint32_t epoch = (uint32_t)epochTime;                // Epoch sin signo ( aguanta hasta 2106 )
  struct tm timeinfo_buf;
  m8axGmtime((uint32_t)epoch, &timeinfo_buf);
  struct tm *timeinfo = &timeinfo_buf; // Convertir a estructura de fecha y hora
  int dia = timeinfo->tm_mday;         // Día del mes (1 a 31)
  int mes = timeinfo->tm_mon + 1;      // Mes (0 a 11) -> +1
  int anio = timeinfo->tm_year + 1900; // Año desde 1900
  int horita = timeinfo->tm_hour;      // Hora
  int minutitos = timeinfo->tm_min;    // Minutos
  // Formatear fecha dd/mm/aaaa
  char fecha[11]; // "dd/mm/aaaa" + null terminator
  sprintf(fecha, "%02d/%02d/%04d", dia, mes, anio);
  // Formatear hora hh:mm
  char hora[6]; // "hh:mm" + null terminator
  sprintf(hora, "%02d:%02d", horita, minutitos);
  // Obtener dígitos individuales de hora y minutos
  int num1 = horita / 10;
  int num2 = horita % 10;
  int num3 = minutitos / 10;
  int num4 = minutitos % 10;
  if (hasChangedScreen)
    tft.pushImage(0, 0, initWidth, initHeight, M8AXQuote1);
  printPoolData();
  refresca++;
  if (refresca > 4)
  {
    tft.pushImage(0, 0, initWidth, initHeight, M8AXQuote1);
    mostrarCalendario(dia, mes, anio, num1, num2, num3, num4);
    refresca = 0;
  }
  hasChangedScreen = false;
  int wdtOffset = 190;
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());
  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
  manejandoLeds(mineria.currentHashRate.toFloat());
#ifdef DEBUG_MEMORY
  // Print heap
  printheap();
#endif
}

void RelojDeNumeros(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  unsigned long epochTime = timeClient.getEpochTime(); // Obtener segundos desde 1970
  uint32_t epoch = (uint32_t)epochTime;                // Epoch sin signo ( aguanta hasta 2106 )
  struct tm timeinfo_buf;
  m8axGmtime((uint32_t)epoch, &timeinfo_buf);
  struct tm *timeinfo = &timeinfo_buf; // Convertir a estructura de fecha y hora
  int dia = timeinfo->tm_mday;         // Día del mes (1 a 31)
  int mes = timeinfo->tm_mon + 1;      // Mes (0 a 11) -> +1
  int anio = timeinfo->tm_year + 1900; // Año desde 1900
  int horas = timeinfo->tm_hour;       // Hora
  int minutos = timeinfo->tm_min;      // Minutos
  int segundos = timeinfo->tm_sec;     // Segundos
  detectar2 = 0;
  // Formatear fecha dd/mm/aaaa
  char fecha[11]; // "dd/mm/aaaa" + null terminator
  sprintf(fecha, "%02d/%02d/%04d", dia, mes, anio);
  // Formatear hora hh:mm
  char hora[6]; // "hh:mm" + null terminator
  sprintf(hora, "%02d:%02d", horas, minutos);
  // Obtener dígitos individuales de hora y minutos
  int millonario = atoi(mineria.valids.c_str());
  int horis1 = horas / 10;       // Primer dígito de las horas
  int horis2 = horas % 10;       // Segundo dígito de las horas
  int minutis1 = minutos / 10;   // Primer dígito de los minutos
  int minutis2 = minutos % 10;   // Segundo dígito de los minutos
  int segundis1 = segundos / 10; // Primer dígito de los segundos
  int segundis2 = segundos % 10; // Segundo dígito de los segundos
  std::string quediase = obtenerDiaSemana(std::string(fecha));
  int horis = horas;
  int mins = minutos;
  int segundosDelDia = (horis * 3600) + (mins * 60) + segundos;
  String hRoman1 = numeroAEscrito(horis1);
  hRoman1.toUpperCase();
  String hRoman2 = numeroAEscrito(horis2);
  hRoman2.toUpperCase();
  String mRoman1 = numeroAEscrito(minutis1);
  mRoman1.toUpperCase();
  String mRoman2 = numeroAEscrito(minutis2);
  mRoman2.toUpperCase();
  String sRoman1 = numeroAEscrito(segundis1);
  sRoman1.toUpperCase();
  String sRoman2 = numeroAEscrito(segundis2);
  sRoman2.toUpperCase();
  String RDia = String(dia);
  String RMes = String(mes);
  String RAnio = String(anio);
  String TempCPU = String(mineria.temp.c_str());
  if (hasChangedScreen)
  {
    tft.pushImage(0, 0, initWidth, initHeight, ImagenM8AX);
    m8Reset(ImagenM8AX);
  }
  printPoolData();
  refresca = 0;
  hasChangedScreen = false;
  int wdtOffset = 190;
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());
  m8p.setTextSize(3);
  m8p.setCursor(3, 2);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print(hRoman1);
  m8p.setCursor(133, 2);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print(hRoman2);
  m8p.setCursor(3, 77);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print(mRoman1);
  m8p.setCursor(133, 77);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print(mRoman2);
  m8p.setCursor(3, 148);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print(sRoman1);
  m8p.setCursor(133, 148);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print(sRoman2);
  m8p.setTextSize(1);
  m8p.setCursor(250, 2);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print("d " + RDia);
  m8p.setCursor(250, 16);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print("m " + RMes);
  m8p.setCursor(250, 30);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print("a " + RAnio);
  m8p.setCursor(250, 44);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print(String(quediase.c_str()));
  m8p.setCursor(250, 58);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print(String(mineria.currentHashRate.c_str()) + " KH/s");
  if (millonario > 0)
  {
    m8p.setCursor(250, 72);
    colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
    m8p.setTextColor(colors[colorI]);
    m8p.print("ERES RICO");
  }
  else
  {
    m8p.setCursor(250, 72);
    colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
    m8p.setTextColor(colors[colorI]);
    m8p.print("NO RICO");
  }
  m8p.setCursor(250, 93);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print("V.BLOCKS");
  m8p.setCursor(260, 109);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.setTextSize(5);
  m8p.print(millonario);
  m8p.setTextSize(1);
  m8p.setCursor(250, 153);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print("T " + TempCPU + "g");
  m8p.setTextSize(1);
  m8p.setCursor(5, 50);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print("0 KH/s ");
  m8p.setCursor(186, 50); // "1000 KH/s" ( 9 caracteres x 6 px = 54 px ): va de x = 186 a x = 240, pegado al final de la barra
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print("1000 KH/s");
  int grosor = 5;
  int X_INICIO = 5;                                                                 // Inicio de la barra ( izquierda )
  int X_FINAL = 242;                                                                // Final de la barra ( derecha )
  int Y_POS = 43;                                                                   // Altura de la barra
  int longitud_total = X_FINAL - X_INICIO;                                          // Longitud total de la barra (237 píxeles)
  int longitud_pintada = (longitud_total * mineria.currentHashRate.toInt()) / 1000; // Parte de la barra según el hashrate ( 1000 KH/s = llena )
  if (longitud_pintada > longitud_total)
    longitud_pintada = longitud_total;
  if (longitud_pintada < 0)
    longitud_pintada = 0;
  m8BarraR(X_INICIO, Y_POS - (grosor / 2), longitud_total + 1, grosor, longitud_pintada, TFT_BLACK, colors[colorI]);
  m8p.setCursor(5, 124);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print("0 Horas");
  m8p.setCursor(192, 124);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print("24 Horas");
  grosor = 5;
  X_INICIO = 4;                                                 // Inicio de la barra ( izquierda )
  X_FINAL = 242;                                                // Final de la barra ( derecha )
  Y_POS = 117;                                                  // Altura de la barra
  longitud_total = X_FINAL - X_INICIO;                          // Longitud total de la barra (238 píxeles)
  longitud_pintada = (longitud_total * segundosDelDia) / 86400; // Porcentaje de la barra según los segundos
  m8BarraR(X_INICIO, Y_POS - (grosor / 2), longitud_total + 1, grosor, longitud_pintada, TFT_BLACK, colors[colorI]);
  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
  manejandoLeds(mineria.currentHashRate.toFloat());
#ifdef DEBUG_MEMORY
  // Print heap
  printheap();
#endif
}

void esp32_2432S028R_m8axScreen1(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  unsigned long epochTime = timeClient.getEpochTime(); // Obtener segundos desde 1970
  uint32_t epoch = (uint32_t)epochTime;                // Epoch sin signo ( aguanta hasta 2106 )
  struct tm timeinfo_buf;
  m8axGmtime((uint32_t)epoch, &timeinfo_buf);
  struct tm *timeinfo = &timeinfo_buf; // Convertir a estructura de fecha y hora
  int dia = timeinfo->tm_mday;
  int mes = timeinfo->tm_mon + 1;
  int anio = timeinfo->tm_year + 1900;
  int hora = timeinfo->tm_hour;
  int minuto = timeinfo->tm_min;
  int segundo = timeinfo->tm_sec;
  int millonario = atoi(mineria.valids.c_str());
  int segundosDelDia = (hora * 3600) + (minuto * 60) + segundo;
  moonData_t moon;
  uint32_t cadenaDeTiempo = (uint32_t)epochTime; // el epoch ya lleva el offset de zona, igual que antes con mktime(localtime(epoch))
  moon = m8axFaseLuna(cadenaDeTiempo - (uint32_t)(3600L * Settings.Timezone));
  double porcentajeIluminado = moon.percentLit * 100;
  char porcentajeTexto[10];
  snprintf(porcentajeTexto, sizeof(porcentajeTexto), "%.3f%%", porcentajeIluminado);
  String textoFinal = String(porcentajeTexto);
  int horis = hora;
  int minutis = minuto;
  int secondis = segundo;
  if (hasChangedScreen)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    m8Reset(nullptr); // fondo negro
  }
  printPoolData();
  refresca = 0;
  hasChangedScreen = false;
  int wdtOffset = 190;
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());
  colorIndex = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  relojAnalogicoM8AX(horis, minutis, secondis);
  m8p.setCursor(4, 42);
  m8p.setTextColor(colors[colorIndex]);
  m8p.setTextSize(3);
  m8p.print(dia);
  m8p.setCursor(4, 74);
  String mesecillo = obtenerNombreMes(mes).substring(0, 3);
  m8p.print(mesecillo);
  m8p.setCursor(4, 106);
  char fechaFormateada[11];
  sprintf(fechaFormateada, "%02d/%02d/%04d", dia, mes, anio);
  std::string quediase = obtenerDiaSemana(std::string(fechaFormateada));
  m8p.print(String(quediase.c_str()));
  quediase.clear();
  quediase.shrink_to_fit();
  m8p.setCursor(4, 138);
  m8p.print(anio);
  m8p.setCursor(230, 150);
  m8p.setTextSize(2);
  m8p.print(mineria.currentHashRate);
  m8p.setCursor(250, 126);
  m8p.print("KH/s");
  m8p.setCursor(250, 37);
  m8p.print("RSSI");
  m8p.setCursor(250, 69);
  m8p.print(String(WiFi.RSSI()) + "dB");
  m8p.setCursor(240, 101);
  m8p.print(evaluarRSSI(String(WiFi.RSSI())));
  if (millonario == 0)
  {
    m8p.setCursor(4, 5);
    m8p.setTextSize(1);
    m8p.print("MvIiIaX - M8AX - NR");
  }
  else
  {
    m8p.setCursor(4, 5);
    m8p.setTextSize(1);
    m8p.print("MvIiIaX - M8AX - SR");
  }
  if (Tresultado.first != "" && Tresultado.second != "")
  {
    Serial.println("M8AX - Ciudad: " + Tresultado.first);
    Serial.println("M8AX - Temperatura: " + Tresultado.second);
    m8p.setCursor(4, 17);
    m8p.print(quitarAcentos(Tresultado.first));
    m8p.setCursor(4, 27);
    Tresultado.second.replace("°", "");
    m8p.print(Tresultado.second);
    m8p.setCursor(38, 27);
    m8p.print(textoFinal);
  }
  else
  {
    Serial.println("M8AX - No Se Pudo Obtener La Ciudad O La Temperatura.");
    m8p.setCursor(4, 17);
    m8p.print("Quien Sabe Donde");
    m8p.setCursor(4, 27);
    m8p.print("xxC");
    m8p.setCursor(38, 27);
    m8p.print(textoFinal);
    obtenerLocYTemp();
  }
  m8p.setCursor(215, 5);
  m8p.print("youtube.com/m8ax");
  m8p.setCursor(215, 15);
  m8p.print("paypal.me/m8ax/5");
  cuentita++;
  m8Luna(61, 57, 16, porcentajeIluminado);
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
  if (cuentita % 1800 == 0)
  {
    obtenerLocYTemp();
  }
  int X_INICIO = 1, X_FINAL = 320, Y_POS = 1, longitud_total = X_FINAL - X_INICIO, longitud_pintada = (longitud_total * segundosDelDia) / 86400;
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8Barra3(X_INICIO, Y_POS, longitud_total, longitud_pintada, TFT_DARKCYAN, colors[colorIndex]);
  manejandoLeds(mineria.currentHashRate.toFloat());
#ifdef DEBUG_MEMORY
  // Print heap
  printheap();
#endif
}

#define M8_EN_HASH(px, py) ((px) >= 30 && (py) >= 60 && (py) < 117)
static char m8HashPrev[8] = "";

void tDisplay_m8axScreen4(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  if (hasChangedScreen)
  {
    tft.pushImage(0, 0, initWidth, initHeight, M8AXRelojLunar);
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    m8Reset(nullptr); // fondo negro
    m8HashPrev[0] = 0;
  }
  printPoolData();
  refresca = 0;
  hasChangedScreen = false;
  int wdtOffset = 190;
  // Print background screen
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  if (colorI % 2 == 0)
  {
    limite = esp_random() % 10377; // Rango: 0 a 10376
  }
  else
  {
    limite = esp_random() % 3750; // Rango: 0 a 3749
  }
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.setCursor(25, 15);
  m8p.setTextSize(3);
  m8p.print("... GRACIAS ...");
  m8p.setCursor(16, 118);
  m8p.setTextSize(2);
  m8p.print("https://youtube.com/m8ax");
  m8p.setCursor(16, 145);
  m8p.setTextSize(2);
  m8p.print("https://paypal.me/m8ax/5");
  {
    const uint32_t semNueva = esp_random() | 1;
    // Pasada única: todos los puntos a la vez ( zona del hashrate incluida )
    {
      uint32_t sa = m8RuidoSem, sb = semNueva;
      const int antes = m8RuidoLim, hasta = (limite > antes) ? limite : antes;
      for (int i = 0; i < hasta; i++)
      {
        if (i < antes)
        {
          const uint32_t r1 = m8Xor(sa), r2 = m8Xor(sa);
          m8Xor(sa);
          const int px = r1 % 320, py = r2 % 171;
          if (py < M8_ALTO)
            tft.drawPixel(px, py, TFT_BLACK);
        }
        if (i < limite)
        {
          const uint32_t r1 = m8Xor(sb), r2 = m8Xor(sb), r3 = m8Xor(sb);
          const int px = r1 % 320, py = r2 % 171;
          if (py < M8_ALTO)
            tft.drawPixel(px, py, colors[r3 % (sizeof(colors) / sizeof(colors[0]))]);
        }
      }
    }
    // Hashrate grande: sin fondo, encima de los puntos
    char hr[8];
    snprintf(hr, sizeof(hr), "%s", mineria.currentHashRate.c_str());
    tft.setTextFont(1);
    tft.setTextSize(7);
    if (strcmp(hr, m8HashPrev) != 0)
    {
      // Se apagan solo los píxeles de los dígitos viejos...
      tft.setCursor(30, 60);
      tft.setTextColor(TFT_BLACK);
      tft.print(m8HashPrev);
      // ...y se devuelven los puntos nuevos que caían en esa zona ( sin sombra )
      uint32_t sb = semNueva;
      for (int i = 0; i < limite; i++)
      {
        const uint32_t r1 = m8Xor(sb), r2 = m8Xor(sb), r3 = m8Xor(sb);
        const int px = r1 % 320, py = r2 % 171;
        if (py < M8_ALTO && M8_EN_HASH(px, py))
          tft.drawPixel(px, py, colors[r3 % (sizeof(colors) / sizeof(colors[0]))]);
      }
    }
    tft.setCursor(30, 60);
    tft.setTextColor(colors[colorI]);
    tft.print(hr);
    snprintf(m8HashPrev, sizeof(m8HashPrev), "%s", hr);
    m8RuidoSem = semNueva;
    m8RuidoLim = limite;
  }
  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
  manejandoLeds(mineria.currentHashRate.toFloat());
#ifdef DEBUG_MEMORY
  // Print heap
  printheap();
#endif
}

void tDisplay_m8axScreen5(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  unsigned long epochTime = timeClient.getEpochTime(); // Obtener segundos desde 1970
  uint32_t epoch = (uint32_t)epochTime;                // Epoch sin signo ( aguanta hasta 2106 )
  struct tm timeinfo_buf;
  m8axGmtime((uint32_t)epoch, &timeinfo_buf);
  struct tm *timeinfo = &timeinfo_buf; // Convertir a estructura de fecha y hora
  int dia = timeinfo->tm_mday;         // Día del mes (1 a 31)
  int mes = timeinfo->tm_mon + 1;      // Mes (0 a 11) -> +1
  int anio = timeinfo->tm_year + 1900; // Año desde 1900
  int horita = timeinfo->tm_hour;      // Hora
  int minutitos = timeinfo->tm_min;    // Minutos
  // Formatear fecha dd/mm/aaaa
  char fecha[11]; // "dd/mm/aaaa" + null terminator
  sprintf(fecha, "%02d/%02d/%04d", dia, mes, anio);
  // Formatear hora hh:mm
  char hora[6]; // "hh:mm" + null terminator
  sprintf(hora, "%02d:%02d", horita, minutitos);
  solouna = 0;
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());
  if (hasChangedScreen)
    tft.pushImage(0, 0, initWidth, initHeight, M8AXRelojLunar);
  printPoolData();
  refresca++;
  hasChangedScreen = false;
  int wdtOffset = 190;
  if (solounavez == 0)
  {
    numnotis++;
    refresca = 0;
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    solounavez = 1;
    obtenerNoticias();
    tft.setTextColor(TFT_WHITE);
    tft.setCursor(112, 160);
    tft.setTextSize(1);
    tft.print("M8AX-Noticias Num-" + String(numnotis));
    tft.setTextColor(TFT_WHITE);
    tft.drawLine(0, 20, 320, 20, colors[colorI]); // Dibujar línea de (0, y) a (320, y)
    tft.setCursor(1, 6);
    tft.setTextSize(1);
    int millonario = atoi(mineria.valids.c_str());
    if (millonario == 0)
    {
      tft.print(String(hora) + " - " + String(fecha) + " - " + mineria.currentHashRate + " KH/s - " + mineria.temp + " Grados." + " NO RICO");
    }
    else
    {
      tft.print(String(hora) + " - " + String(fecha) + " - " + mineria.currentHashRate + " KH/s - " + mineria.temp + " Grados." + " SI RICO");
    }
  }
  if (refresca > 60)
  {
    refresca = 0;
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    numnotis++;
    obtenerNoticias();
    tft.setTextColor(TFT_WHITE);
    tft.setCursor(112, 160);
    tft.setTextSize(1);
    tft.print("M8AX-Noticias Num-" + String(numnotis));
    tft.setTextColor(TFT_WHITE);
    tft.drawLine(0, 20, 320, 20, colors[colorI]); // Dibujar línea de (0, y) a (320, y)
    tft.setCursor(1, 6);
    tft.setTextSize(1);
    int millonario = atoi(mineria.valids.c_str());
    if (millonario == 0)
    {
      tft.print(String(hora) + " - " + String(fecha) + " - " + mineria.currentHashRate + " KH/s - " + mineria.temp + " Grados." + " NO RICO");
    }
    else
    {
      tft.print(String(hora) + " - " + String(fecha) + " - " + mineria.currentHashRate + " KH/s - " + mineria.temp + " Grados." + " SI RICO");
    }
  }
  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
  manejandoLeds(mineria.currentHashRate.toFloat());
#ifdef DEBUG_MEMORY
  // Print heap
  printheap();
#endif
}

void tDisplay_m8axScreen6(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  unsigned long epochTime = timeClient.getEpochTime(); // Obtener segundos desde 1970
  uint32_t epoch = (uint32_t)epochTime;                // Epoch sin signo ( aguanta hasta 2106 )
  struct tm timeinfo_buf;
  m8axGmtime((uint32_t)epoch, &timeinfo_buf);
  struct tm *timeinfo = &timeinfo_buf; // Convertir a estructura de fecha y hora
  int dia = timeinfo->tm_mday;         // Día del mes (1 a 31)
  int mes = timeinfo->tm_mon + 1;      // Mes (0 a 11) -> +1
  int anio = timeinfo->tm_year + 1900; // Año desde 1900
  // Formatear fecha dd/mm/aaaa
  char fecha[11]; // "dd/mm/aaaa" + null terminator
  sprintf(fecha, "%02d/%02d/%04d", dia, mes, anio);
  solounavez = 0;
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());
  if (hasChangedScreen)
    tft.pushImage(0, 0, initWidth, initHeight, M8AXRelojLunar);
  printPoolData();
  refresca++;
  hasChangedScreen = false;
  int wdtOffset = 190;
  if (solouna == 0)
  {
    numfrases++;
    solouna = 1;
    refresca = 0;
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    HTTPClient http;
    String quote = getQuote();
    displayQuote(quote);
    quote = "";
    quote.reserve(0);
    tft.setTextColor(TFT_WHITE);
    tft.setCursor(112, 160);
    tft.setTextSize(1);
    tft.print("M8AX-Frase Num-" + String(numfrases));
    tft.setTextColor(TFT_WHITE);
    tft.setCursor(1, 6);
    tft.setTextSize(1);
    int millonario = atoi(mineria.valids.c_str());
    if (millonario == 0)
    {
      tft.print(mineria.currentTime + " - " + String(fecha) + " - " + mineria.currentHashRate + " KH/s - " + mineria.temp + " Grados." + " NO RICO");
    }
    else
    {
      tft.print(mineria.currentTime + " - " + String(fecha) + " - " + mineria.currentHashRate + " KH/s - " + mineria.temp + " Grados." + " SI RICO");
    }
  }
  if (refresca > 10)
  {
    refresca = 0;
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    numfrases++;
    HTTPClient http;
    String quote = getQuote();
    displayQuote(quote);
    quote = "";
    quote.reserve(0);
    tft.setTextColor(TFT_WHITE);
    tft.setCursor(112, 160);
    tft.setTextSize(1);
    tft.print("M8AX-Frase Num-" + String(numfrases));
    tft.setTextColor(TFT_WHITE);
    tft.setCursor(1, 6);
    tft.setTextSize(1);
    int millonario = atoi(mineria.valids.c_str());
    if (millonario == 0)
    {
      tft.print(mineria.currentTime + " - " + String(fecha) + " - " + mineria.currentHashRate + " KH/s - " + mineria.temp + " Grados." + " NO RICO");
    }
    else
    {
      tft.print(mineria.currentTime + " - " + String(fecha) + " - " + mineria.currentHashRate + " KH/s - " + mineria.temp + " Grados." + " SI RICO");
    }
  }
  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
  manejandoLeds(mineria.currentHashRate.toFloat());
#ifdef DEBUG_MEMORY
  // Print heap
  printheap();
#endif
}

void tDisplay_m8axScreen7(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  unsigned long epochTime = timeClient.getEpochTime(); // Obtener segundos desde 1970
  uint32_t epoch = (uint32_t)epochTime;                // Epoch sin signo ( aguanta hasta 2106 )
  struct tm timeinfo_buf;
  m8axGmtime((uint32_t)epoch, &timeinfo_buf);
  struct tm *timeinfo = &timeinfo_buf; // Convertir a estructura de fecha y hora
  int dia = timeinfo->tm_mday;         // Día del mes (1 a 31)
  int mes = timeinfo->tm_mon + 1;      // Mes (0 a 11) -> +1
  int anio = timeinfo->tm_year + 1900; // Año desde 1900
  int horita = timeinfo->tm_hour;      // Hora
  int minutitos = timeinfo->tm_min;    // Minutos
  int segundos = timeinfo->tm_sec;     // Segundos
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());
  if (hasChangedScreen)
  {
    tft.pushImage(0, 0, initWidth, initHeight, M8AXRelojLunar);
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    m8Reset(nullptr); // fondo negro
  }
  printPoolData();
  refresca = 0;
  hasChangedScreen = false;
  int wdtOffset = 190;
  uint16_t colorss[] = {TFT_WHITE, TFT_YELLOW, TFT_CYAN, TFT_GREENYELLOW, TFT_LIGHTGREY, TFT_SILVER}; // Array de colores
  int colorrr = esp_random() % 6;
  if (m8QrH != horita)
  {
    tft.fillRect(0, 0, 98, 98, TFT_BLACK);
    m8QrH = horita;
  }
  dibujaQR(String(horita), 0, 0, 98, colorss[colorrr]); // Dibuja el QR centrado en la pantalla 320x170
  colorrr = esp_random() % 6;
  if (m8QrM != minutitos)
  {
    tft.fillRect(115, 0, 98, 98, TFT_BLACK);
    m8QrM = minutitos;
  }
  dibujaQR(String(minutitos), 115, 0, 98, colorss[colorrr]); // Dibuja el QR centrado en la pantalla 320x170
  colorrr = esp_random() % 6;
  if (m8QrS != segundos)
  {
    tft.fillRect(228, 0, 92, 98, TFT_BLACK);
    m8QrS = segundos;
  }
  dibujaQR(String(segundos), 228, 0, 98, colorss[colorrr]); // Dibuja el QR centrado en la pantalla 320x170
  m8p.setTextSize(5);
  m8p.setCursor(87, 30);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print(":");
  m8p.setCursor(202, 30);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.setTextColor(TFT_WHITE);
  m8p.print(":");
  m8p.setTextSize(2);
  m8p.setCursor(3, 92);
  int numero = random(1, 101);
  if (numero == 1)
  {
    m8p.print("Por Muchas Vueltas Que Demos, Siempre Tendremos El Culo Atras...");
  }
  else if (numero == 2)
  {
    m8p.print("El Futuro No Esta Establecido, No Hay Destino, Solo Existe El Que Nosotros Hacemos...");
  }
  else if (numero == 3)
  {
    m8p.print("Oro Digital: Minado Con Codigo, Asegurado Con Blockchain...");
  }
  else if (numero == 4)
  {
    m8p.print("Quien Controla El Dinero, Controla La Sociedad. Bitcoin Le Devuelve El Poder A La Gente.");
  }
  else if (numero == 5)
  {
    m8p.print("No Confies, Verifica. La Cadena De Bloques No Miente, Pero Los Gobiernos Si.");
  }
  else if (numero == 6)
  {
    m8p.print("El Dinero Fuerte Crea Civilizaciones Fuertes; La Inflacion Es El Impuesto De Los Tiranos.");
  }
  else if (numero == 7)
  {
    m8p.print("El Oro Fue Dinero Durante Siglos, Bitcoin Lo Es En La Era Digital.");
  }
  else if (numero == 8)
  {
    m8p.print("Las Reglas Del Sistema Financiero Tradicional Benefician A Pocos; Bitcoin Cambia El Juego.");
  }
  else if (numero == 9)
  {
    m8p.print("El Tiempo Es La Moneda Mas Valiosa. Bitcoin Es La Unica Que No Se Devalua.");
  }
  else if (numero == 10)
  {
    m8p.print("Los Bancos Imprimen Dinero Sin Control, Bitcoin Solo 21 Millones. Haz Los Calculos.");
  }
  else if (numero == 11)
  {
    m8p.print("Blockchain No Duerme, No Cierra, No Pide Permiso.");
  }
  else if (numero == 12)
  {
    m8p.print("Si Tu Dinero No Es Tuyo, Es Del Banco.");
  }
  else if (numero == 13)
  {
    m8p.print("Bitcoin No Se Quema, No Se Devalua, No Se Congela.");
  }
  else if (numero == 14)
  {
    m8p.print("Los Billeteros Pierden Llaves, Bitcoin No Pierde Valor.");
  }
  else if (numero == 15)
  {
    m8p.print("Fiat Es Promesa, Bitcoin Es Codigo.");
  }
  else if (numero == 16)
  {
    m8p.print("Las Ballenas Compran En La Caida, Los Novatos Venden.");
  }
  else if (numero == 17)
  {
    m8p.print("Bitcoin Es Paciencia, No Loteria.");
  }
  else if (numero == 18)
  {
    m8p.print("El Precio Sube Y Baja, Pero Bitcoin Se Queda.");
  }
  else if (numero == 19)
  {
    m8p.print("Si No Controlas Tus Llaves, No Controlas Tu Dinero.");
  }
  else if (numero == 20)
  {
    m8p.print("El Dinero Bueno Expulsa Al Malo, Bitcoin Gana.");
  }
  else if (numero == 21)
  {
    m8p.print("Bitcoin No Pide Permiso, Se Usa.");
  }
  else if (numero == 22)
  {
    m8p.print("Las Reglas De Bitcoin Son Claras, Las Del Banco Cambian Diario.");
  }
  else if (numero == 23)
  {
    m8p.print("Si Puedes Imprimirlo, No Es Escaso.");
  }
  else if (numero == 24)
  {
    m8p.print("Tu Banco Puede Cerrar, Tu Wallet No.");
  }
  else if (numero == 25)
  {
    m8p.print("El Mercado Es Volatil, Pero La Inflacion Es Segura.");
  }
  else if (numero == 26)
  {
    m8p.print("Minar Es Convertir Electricidad En Dinero.");
  }
  else if (numero == 27)
  {
    m8p.print("Blockchain No Pregunta Quien Eres, Solo Si Tienes La Llave.");
  }
  else if (numero == 28)
  {
    m8p.print("El Futuro Financiero Es Descentralizado.");
  }
  else if (numero == 29)
  {
    m8p.print("Bitcoin No Es Anonimo, Pero Es Libre.");
  }
  else if (numero == 30)
  {
    m8p.print("El Primer Bitcoin Que Compras Es El Mas Dificil.");
  }
  else if (numero == 31)
  {
    m8p.print("Tu Abuela No Entiende Bitcoin, Pero Tampoco Entiende SWIFT.");
  }
  else if (numero == 32)
  {
    m8p.print("El Dinero Facil Se Imprime, Bitcoin Se Gana.");
  }
  else if (numero == 33)
  {
    m8p.print("El Verdadero Hodler No Se Preocupa Por La Caida.");
  }
  else if (numero == 34)
  {
    m8p.print("Bitcoin No Te Hace Rico Rapido, Pero Te Protege De Hacerte Pobre.");
  }
  else if (numero == 35)
  {
    m8p.print("Si La Luz Se Apaga, El Efectivo No Funciona; Bitcoin Si.");
  }
  else if (numero == 36)
  {
    m8p.print("Los Bancos Se Rescatan, Los Bitcoiners Se Adaptan.");
  }
  else if (numero == 37)
  {
    m8p.print("La Revolucion No Sera Televisada, Sera Minada.");
  }
  else if (numero == 38)
  {
    m8p.print("Bitcoin No Se Imprime, Se Descubre.");
  }
  else if (numero == 39)
  {
    m8p.print("La Verdad Es Inmutable, Como La Blockchain.");
  }
  else if (numero == 40)
  {
    m8p.print("Bitcoin No Es Para Todos, Solo Para Quienes Lo Entienden.");
  }
  else if (numero == 41)
  {
    m8p.print("Tu Banco Te Cobra Por Guardar Tu Dinero, Bitcoin No.");
  }
  else if (numero == 42)
  {
    m8p.print("Las Transacciones Son Baratas Hasta Que El Banco Cobra Comision.");
  }
  else if (numero == 43)
  {
    m8p.print("Bitcoin No Tiene Fronteras, Pero Los Bancos Si.");
  }
  else if (numero == 44)
  {
    m8p.print("No Es Demasiado Tarde, Solo Es Mas Caro Que Ayer.");
  }
  else if (numero == 45)
  {
    m8p.print("Bitcoin No Necesita Rescates, Solo Tiempo.");
  }
  else if (numero == 46)
  {
    m8p.print("El Precio No Es Importante, La Adopcion Lo Es.");
  }
  else if (numero == 47)
  {
    m8p.print("El Efecto Red Hace Bitcoin Mas Fuerte Cada Dia.");
  }
  else if (numero == 48)
  {
    m8p.print("El Dinero Centralizado Es Herramienta De Control.");
  }
  else if (numero == 49)
  {
    m8p.print("Bitcoin Es Un Experimento Que Funciona.");
  }
  else if (numero == 50)
  {
    m8p.print("No Es Magia, Es Matematica.");
  }
  else if (numero == 51)
  {
    m8p.print("No Matter How Many Laps We Take, We Will Always Have Our Backside Behind Us...");
  }
  else if (numero == 52)
  {
    m8p.print("The Future Is Not Set, There Is No Fate, Only What We Make For Ourselves...");
  }
  else if (numero == 53)
  {
    m8p.print("Digital Gold: Mined With Code, Secured By Blockchain...");
  }
  else if (numero == 54)
  {
    m8p.print("Whoever Controls Money Controls Society. Bitcoin Gives The Power Back To The People.");
  }
  else if (numero == 55)
  {
    m8p.print("Dont Trust, Verify. The Blockchain Does Not Lie, But Governments Do.");
  }
  else if (numero == 56)
  {
    m8p.print("Strong Money Builds Strong Civilizations; Inflation Is The Tax Of Tyrants.");
  }
  else if (numero == 57)
  {
    m8p.print("Gold Was Money For Centuries, Bitcoin Is Money In The Digital Age.");
  }
  else if (numero == 58)
  {
    m8p.print("The Rules Of The Traditional Financial System Benefit A Few; Bitcoin Changes The Game.");
  }
  else if (numero == 59)
  {
    m8p.print("Time Is The Most Valuable Currency. Bitcoin Is The Only One That Does Not Lose Value.");
  }
  else if (numero == 60)
  {
    m8p.print("Banks Print Money Without Control, Bitcoin Only 21 Million. Do The Math.");
  }
  else if (numero == 61)
  {
    m8p.print("Blockchain Never Sleeps, Never Closes, Never Asks Permission.");
  }
  else if (numero == 62)
  {
    m8p.print("If Your Money Is Not Yours, It Belongs To The Bank.");
  }
  else if (numero == 63)
  {
    m8p.print("Bitcoin Cannot Be Burned, Devalued Or Frozen.");
  }
  else if (numero == 64)
  {
    m8p.print("Wallets Can Lose Keys, Bitcoin Never Loses Value.");
  }
  else if (numero == 65)
  {
    m8p.print("Fiat Is A Promise, Bitcoin Is Code.");
  }
  else if (numero == 66)
  {
    m8p.print("Whales Buy The Dip, Rookies Sell.");
  }
  else if (numero == 67)
  {
    m8p.print("Bitcoin Is Patience, Not A Lottery.");
  }
  else if (numero == 68)
  {
    m8p.print("The Price Goes Up And Down, But Bitcoin Stays.");
  }
  else if (numero == 69)
  {
    m8p.print("If You Dont Control Your Keys, You Dont Control Your Money.");
  }
  else if (numero == 70)
  {
    m8p.print("Good Money Drives Out Bad, Bitcoin Wins.");
  }
  else if (numero == 71)
  {
    m8p.print("Bitcoin Does Not Ask Permission, It Is Simply Used.");
  }
  else if (numero == 72)
  {
    m8p.print("Bitcoins Rules Are Clear, The Banks Change Daily.");
  }
  else if (numero == 73)
  {
    m8p.print("If You Can Print It, It Is Not Scarce.");
  }
  else if (numero == 74)
  {
    m8p.print("Your Bank Can Close, Your Wallet Cannot.");
  }
  else if (numero == 75)
  {
    m8p.print("The Market Is Volatile, But Inflation Is Certain.");
  }
  else if (numero == 76)
  {
    m8p.print("Mining Is Turning Electricity Into Money.");
  }
  else if (numero == 77)
  {
    m8p.print("Blockchain Does Not Ask Who You Are, Only If You Have The Key.");
  }
  else if (numero == 78)
  {
    m8p.print("The Financial Future Is Decentralized.");
  }
  else if (numero == 79)
  {
    m8p.print("Bitcoin Is Not Anonymous, But It Is Free.");
  }
  else if (numero == 80)
  {
    m8p.print("The First Bitcoin You Buy Is The Hardest One.");
  }
  else if (numero == 81)
  {
    m8p.print("Your Grandma Does Not Understand Bitcoin, But She Does Not Understand SWIFT Either.");
  }
  else if (numero == 82)
  {
    m8p.print("Easy Money Gets Printed, Bitcoin Gets Earned.");
  }
  else if (numero == 83)
  {
    m8p.print("A True Hodler Does Not Worry About The Dip.");
  }
  else if (numero == 84)
  {
    m8p.print("Bitcoin Wont Make You Rich Quick, But It Protects You From Getting Poor.");
  }
  else if (numero == 85)
  {
    m8p.print("If The Power Goes Out, Cash Does Not Work; Bitcoin Does.");
  }
  else if (numero == 86)
  {
    m8p.print("Banks Get Bailed Out, Bitcoiners Adapt.");
  }
  else if (numero == 87)
  {
    m8p.print("The Revolution Will Not Be Televised, It Will Be Mined.");
  }
  else if (numero == 88)
  {
    m8p.print("Bitcoin Is Not Printed, It Is Discovered.");
  }
  else if (numero == 89)
  {
    m8p.print("Truth Is Immutable, Just Like The Blockchain.");
  }
  else if (numero == 90)
  {
    m8p.print("Bitcoin Is Not For Everyone, Only For Those Who Understand It.");
  }
  else if (numero == 91)
  {
    m8p.print("Your Bank Charges You To Hold Your Money, Bitcoin Does Not.");
  }
  else if (numero == 92)
  {
    m8p.print("Transactions Are Cheap Until The Bank Charges A Fee.");
  }
  else if (numero == 93)
  {
    m8p.print("Bitcoin Has No Borders, But Banks Do.");
  }
  else if (numero == 94)
  {
    m8p.print("It Is Not Too Late, It Is Just More Expensive Than Yesterday.");
  }
  else if (numero == 95)
  {
    m8p.print("Bitcoin Needs No Bailouts, Only Time.");
  }
  else if (numero == 96)
  {
    m8p.print("The Price Is Not Important, Adoption Is.");
  }
  else if (numero == 97)
  {
    m8p.print("The Network Effect Makes Bitcoin Stronger Every Day.");
  }
  else if (numero == 98)
  {
    m8p.print("Centralized Money Is A Tool Of Control.");
  }
  else if (numero == 99)
  {
    m8p.print("Bitcoin Is An Experiment That Works.");
  }
  else if (numero == 100)
  {
    m8p.print("It Is Not Magic, It Is Math.");
  }
  m8p.setCursor(128, 160);
  m8p.setTextSize(1);
  m8p.print(mineria.currentHashRate + " KH/s");
  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
  manejandoLeds(mineria.currentHashRate.toFloat());
#ifdef DEBUG_MEMORY
  // Print heap
  printheap();
#endif
}

void tDisplay_m8axScreen3(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  solounavez = 0;
  solouna = 0;
  String btcm8 = "bitcoin:bc1qljq00pm2plq2l9jxzdzt0xc8t79j9wcmu7r8em";
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());
  if (hasChangedScreen)
  {
    tft.pushImage(0, 0, initWidth, initHeight, M8AXRelojLunar);
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    m8Reset(nullptr); // fondo negro
  }
  printPoolData();
  refresca = 0;
  hasChangedScreen = false;
  int wdtOffset = 190;
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.setTextSize(3);
  m8p.setCursor(20, 1);
  m8p.print("D");
  m8p.setCursor(20, 30);
  m8p.print("O");
  m8p.setCursor(20, 60);
  m8p.print("N");
  m8p.setCursor(20, 90);
  m8p.print("A");
  m8p.setCursor(20, 120);
  m8p.print("M");
  m8p.setCursor(20, 149);
  m8p.print("E");
  m8p.setCursor(50, 1);
  m8p.print("B");
  m8p.setCursor(50, 26);
  m8p.print("I");
  m8p.setCursor(50, 51);
  m8p.print("T");
  m8p.setCursor(50, 76);
  m8p.print("C");
  m8p.setCursor(50, 101);
  m8p.print("O");
  m8p.setCursor(50, 126);
  m8p.print("I");
  m8p.setCursor(50, 151);
  m8p.print("N");
  m8p.setCursor(242, 20);
  m8p.print("S");
  m8p.setCursor(242, 55);
  m8p.print("I");
  m8p.setCursor(242, 106);
  m8p.print("T");
  m8p.setCursor(242, 131);
  m8p.print("E");
  m8p.setCursor(272, 1);
  m8p.print("M");
  m8p.setCursor(272, 26);
  m8p.print("O");
  m8p.setCursor(272, 51);
  m8p.print("L");
  m8p.setCursor(272, 76);
  m8p.print("A");
  m8p.setCursor(272, 101);
  m8p.print(" ");
  m8p.setCursor(272, 126);
  m8p.print("M");
  m8p.setCursor(272, 151);
  m8p.print("I");
  m8p.setCursor(300, 1);
  m8p.print("T");
  m8p.setCursor(300, 26);
  m8p.print("R");
  m8p.setCursor(300, 51);
  m8p.print("A");
  m8p.setCursor(300, 76);
  m8p.print("B");
  m8p.setCursor(300, 101);
  m8p.print("A");
  m8p.setCursor(300, 126);
  m8p.print("J");
  m8p.setCursor(300, 151);
  m8p.print("O");
  m8p.setCursor(128, 160);
  m8p.setTextSize(1);
  m8p.print(mineria.currentHashRate + " KH/s");
  uint16_t colorss[] = {TFT_WHITE, TFT_YELLOW, TFT_CYAN, TFT_GREENYELLOW}; // Array de colores
  int colorrr = esp_random() % 4;
  dibujaQR(btcm8, (320 - 150) / 2, (170 - 150) / 2, 150, colorss[colorrr]); // Dibuja el QR centrado en la pantalla 320x170
  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
  manejandoLeds(mineria.currentHashRate.toFloat());
#ifdef DEBUG_MEMORY
  // Print heap
  printheap();
#endif
}

void tDisplay_m8axScreenMegaNerd(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  unsigned long epochTime = timeClient.getEpochTime(); // Obtener segundos desde 1970
  uint32_t epoch = (uint32_t)epochTime;                // Epoch sin signo ( aguanta hasta 2106 )
  struct tm timeinfo_buf;
  m8axGmtime((uint32_t)epoch, &timeinfo_buf);
  struct tm *timeinfo = &timeinfo_buf; // Convertir a estructura de fecha y hora
  int dia = timeinfo->tm_mday;         // Día del mes (1 a 31)
  int mes = timeinfo->tm_mon + 1;      // Mes (0 a 11) -> +1
  int anio = timeinfo->tm_year + 1900; // Año desde 1900
  int horita = timeinfo->tm_hour;      // Hora
  int minutitos = timeinfo->tm_min;    // Minutos
  int segundos = timeinfo->tm_sec;     // Segundos
  // Formatear fecha dd/mm/aaaa
  char fecha[11]; // "dd/mm/aaaa" + null terminator
  sprintf(fecha, "%02d/%02d/%04d", dia, mes, anio);
  solounavez = 0;
  int horas = horita, minutos = minutitos;
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());
  if (hasChangedScreen)
  {
    tft.pushImage(0, 0, initWidth, initHeight, M8AXRelojLunar);
    m8Reset(M8AXRelojLunar);
  }
  printPoolData();
  refresca = 0;
  hasChangedScreen = false;
  int wdtOffset = 190;
  const char *hashRateStr = mineria.currentHashRate.c_str(); // Obtener la cadena
  float hashRa = atof(hashRateStr);                          // Convertirla a flotante (float)
  dibujaAnalogKH(hashRa);
  m8p.setTextColor(TFT_WHITE);
  m8p.setTextSize(1);
  uint32_t rndnumero2 = esp_random();
  const char *factorizacion = factorize(rndnumero2);
  m8p.setCursor(4, 154);
  m8p.print(String(rndnumero2) + " - " + (factorizacion));
  Serial.println("M8AX - Factorizando Número - " + String(rndnumero2) + " - " + (factorizacion));
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setCursor(4, 144);
  m8p.setTextColor(colors[colorI]);
  m8p.print("Factorizacion Nerd");
  m8p.setTextColor(TFT_WHITE);
  m8p.setCursor(2, 6);
  m8p.setTextSize(1);
  int millonario = atoi(mineria.valids.c_str());
  if (millonario == 0)
  {
    m8p.print(mineria.currentTime + " - " + String(fecha) + " - " + mineria.currentHashRate + " KH/s - " + mineria.temp + " Grados." + " NO RICO");
  }
  else
  {
    m8p.print(mineria.currentTime + " - " + String(fecha) + " - " + mineria.currentHashRate + " KH/s - " + mineria.temp + " Grados." + " SI RICO");
  }
  m8p.setCursor(4, 23);
  m8p.setTextSize(1);
  m8p.setTextColor(colors[colorI]);
  m8p.print("... DATOS NERD I ...");
  m8p.setTextColor(TFT_WHITE);
  m8p.setCursor(4, 40);
  m8p.setTextColor(colors[colorI]);
  m8p.print("Hashes/Seg");
  m8p.setTextColor(TFT_WHITE);
  float hasheseg = hashRa * 1000;
  m8p.setCursor(4, 50);
  m8p.print((uint32_t)hasheseg);
  m8p.setCursor(4, 65);
  m8p.setTextColor(colors[colorI]);
  m8p.print("+-/Ops_Simp/Seg");
  m8p.setTextColor(TFT_WHITE);
  uint64_t opsseg = (uint64_t)(hashRa * 1000) * 5300;
  m8p.setCursor(4, 75);
  m8p.print((unsigned long long)opsseg);
  m8p.setCursor(4, 90);
  m8p.setTextColor(colors[colorI]);
  m8p.print("GH/Dia");
  m8p.setTextColor(TFT_WHITE);
  float ghdia = hashRa * 86400.0f / 1000000.0f;
  m8p.setCursor(4, 100);
  char buffer[20];              // Buffer para almacenar el número formateado
  dtostrf(ghdia, 1, 3, buffer); // (valor, ancho mínimo, decimales, buffer)
  m8p.print(buffer);
  m8p.setCursor(4, 115);
  m8p.setTextColor(colors[colorI]);
  m8p.print("GOPS");
  m8p.setTextColor(TFT_WHITE);
  float gops = ((hashRa * 1000) * 5300) / 1e9f;
  m8p.setCursor(4, 125);
  m8p.print(gops);
  m8p.setTextColor(colors[colorI]);
  m8p.setCursor(65, 115);
  m8p.print("MH/s");
  m8p.setTextColor(TFT_WHITE);
  m8p.setCursor(65, 125);
  float mhss = (hashRa / 1000);
  m8p.print(mhss);
  m8p.setCursor(193, 23);
  m8p.setTextColor(colors[colorI]);
  m8p.print("... DATOS NERD II ...");
  m8p.setTextColor(TFT_WHITE);
  m8p.setCursor(230, 40);
  m8p.setTextColor(colors[colorI]);
  m8p.print("MOPS");
  m8p.setTextColor(TFT_WHITE);
  float Mops = ((hashRa * 1000) * 5300) / 1000000;
  m8p.setCursor(230, 50);
  char bufferrr[20];             // Buffer para almacenar el número formateado
  dtostrf(Mops, 8, 6, bufferrr); // (valor, ancho mínimo, decimales, buffer)
  m8p.print(bufferrr);
  m8p.setCursor(230, 65);
  m8p.setTextColor(colors[colorI]);
  m8p.print("TOPS");
  m8p.setTextColor(TFT_WHITE);
  float Tops = ((hashRa * 1000) * 5300) / 1e12f;
  m8p.setCursor(230, 75);
  char bufferr[20];
  dtostrf(Tops, 8, 6, bufferr);
  m8p.print(bufferr);
  tft.drawLine(230, 90, 310, 90, TFT_WHITE);
  m8p.setCursor(236, 95);
  m8p.setTextColor(colors[colorI]);
  m8p.print("TEMPERATURA");
  m8p.setTextSize(3);
  m8p.setCursor(246, 107);
  m8p.setTextColor(TFT_WHITE);
  m8p.print(mineria.temp);
  m8p.setTextSize(1);
  m8p.setCursor(283, 103);
  m8p.print("o");
  m8p.setCursor(208, 138);
  m8p.print("HMS");
  std::string quediase = obtenerDiaSemana(std::string(fecha));
  m8p.setCursor(153, 68);
  m8p.setTextColor(colors[colorI]);
  m8p.print(quediase.c_str());
  m8p.setTextColor(TFT_WHITE);
  int X_INICIO = 230;                                      // Inicio de la barra ( izquierda )
  int X_FINAL = 310;                                       // Final de la barra ( derecha )
  int Y_POS = 147;                                         // Altura de la barra
  int longitud_total = X_FINAL - X_INICIO;                 // Longitud total de la barra (80 píxeles)
  int longitud_pintada = (longitud_total * segundos) / 59; // Porcentaje de la barra según los segundos
  m8Barra3(X_INICIO, Y_POS, longitud_total, longitud_pintada, TFT_BLACK, TFT_WHITE);
  Y_POS = 135;
  longitud_pintada = (longitud_total * horas) / 23; // Porcentaje de la barra según las horas
  m8Barra3(X_INICIO, Y_POS, longitud_total, longitud_pintada, TFT_BLACK, TFT_WHITE);
  Y_POS = 141;
  longitud_pintada = (longitud_total * minutos) / 59; // Porcentaje de la barra según los minutos
  m8Barra3(X_INICIO, Y_POS, longitud_total, longitud_pintada, TFT_BLACK, TFT_WHITE);
  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
  manejandoLeds(mineria.currentHashRate.toFloat());
#ifdef DEBUG_MEMORY
  // Print heap
  printheap();
#endif
}

enum
{
  B_HASH,
  B_ALTURA,
  B_FECHA,
  B_PRECIO,
  B_HORA,
  N_CAMPOS_B
};

void esp32_2432S028R_BTCprice(unsigned long mElapsed)
{
  static Cache cache[N_CAMPOS_B];
  static int ant[2] = {-1, -1};

  mineria = getMiningData(mElapsed);

  uint32_t epoch = (uint32_t)timeClient.getEpochTime();
  struct tm timeinfo_buf;
  m8axGmtime(epoch, &timeinfo_buf);
  struct tm *timeinfo = &timeinfo_buf;
  int dia = timeinfo->tm_mday;
  int mes = timeinfo->tm_mon + 1;
  int anio = timeinfo->tm_year + 1900;
  int hora = timeinfo->tm_hour;
  int minuto = timeinfo->tm_min;
  int segundo = timeinfo->tm_sec;
  int segundosDelDia = hora * 3600 + minuto * 60 + segundo;

  detectar2 = 0;
  tft.setTextFont(1);
  tft.setTextSize(1);
  if (detectar == 0)
  {
    prebitco = preciob().c_str();
    {
      String n = alturab();
      if (n.toInt() > 0)
        alturabloque = n;
    }
  }
  detectar++;
  if (detectar % 60 == 0)
  {
    prebitco = preciob().c_str();
    {
      String n = alturab();
      if (n.toInt() > 0)
        alturabloque = n;
    }
  }

  char hora_formateada[9];
  snprintf(hora_formateada, sizeof(hora_formateada), "%02d:%02d:%02d", hora, minuto, segundo);
  char fecha[11];
  snprintf(fecha, sizeof(fecha), "%02d/%02d/%04d", dia, mes, anio);

  if (hasChangedScreen)
  {
    tft.pushImage(0, 0, priceScreenWidth, priceScreenHeight, priceScreen);
    INVALIDAR(cache, N_CAMPOS_B);
    ant[0] = ant[1] = -1;
  }
  printPoolData();
  hasChangedScreen = false;

  campo(F_PRECIO, 0, 130, 96, 30, mineria.currentHashRate.c_str(), cache[B_HASH], 23, TFT_BLACK, M8_DER);
  campo(F_PRECIO, 170, 139, 85, 22, alturabloque.c_str(), cache[B_ALTURA], 18, TFT_WHITE, M8_DER);
  campoLibre(F_PRECIO, 185, 3, 114, 24, fecha, cache[B_FECHA], FSSB9, TFT_BLACK);
  campoLibre(F_PRECIO, 130, 43, 169, 36, prebitco.c_str(), cache[B_PRECIO], FF23, TFT_WHITE);
  campoLibre(F_PRECIO, 130, 81, 169, 27, hora_formateada, cache[B_HORA], FF23, TFT_WHITE);

  tft.startWrite();
  barraGruesa(124, 312, 117, (long)(312 - 124) * segundosDelDia / 86400, ant[0]);
  barraGruesa(124, 312, 32, (long)(312 - 124) * segundo / 59, ant[1]);
  tft.endWrite();

  logSerie(epoch);
  tareasPeriodicas();
  manejandoLeds(mineria.currentHashRate.toFloat());
#ifdef DEBUG_MEMORY
  printheap();
#endif
}

void tDisplay_granHash(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  unsigned long epochTime = timeClient.getEpochTime(); // Obtener segundos desde 1970
  uint32_t epoch = (uint32_t)epochTime;                // Epoch sin signo ( aguanta hasta 2106 )
  struct tm timeinfo_buf;
  m8axGmtime((uint32_t)epoch, &timeinfo_buf);
  struct tm *timeinfo = &timeinfo_buf; // Convertir a estructura de fecha y hora
  int dia = timeinfo->tm_mday;         // Día del mes (1 a 31)
  int mes = timeinfo->tm_mon + 1;      // Mes (0 a 11) -> +1
  int diaDelAno = timeinfo->tm_yday;   // 0-365
  int anio = timeinfo->tm_year + 1900; // Año desde 1900
  int hora = timeinfo->tm_hour;        // Hora
  int minuto = timeinfo->tm_min;       // Minutos
  int segundo = timeinfo->tm_sec;      // Segundos
  int segundosDelDia = hora * 3600 + minuto * 60 + segundo;
  uint32_t segundosDelAno = diaDelAno * 86400 + segundosDelDia, segundosTotalesDelAno = esBisiesto(anio) ? 366 * 86400 : 365 * 86400;
  // Formatear la hora
  char hora_formateada[9]; // "HH:MM:SS" + null
  snprintf(hora_formateada, sizeof(hora_formateada), "%02d:%02d:%02d", hora, minuto, segundo);
  // Formatear fecha dd/mm/aaaa
  char fecha[11]; // "dd/mm/aaaa" + null terminator
  sprintf(fecha, "%02d/%02d/%04d", dia, mes, anio);
  detectar = 0;
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());
  if (hasChangedScreen)
  {
    tft.pushImage(0, 0, initWidth, initHeight, M8AXQuote2);
    m8Reset(M8AXQuote2);
  }
  printPoolData();
  refresca = 0;
  hasChangedScreen = false;
  int wdtOffset = 190;
  m8p.setFreeFont(FF24);
  m8p.setTextSize(2);
  m8p.setCursor(18, 115);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print(mineria.currentHashRate);
  m8p.setTextFont(2);
  m8p.setTextSize(2);
  m8p.setCursor(10, 1);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8p.setTextColor(colors[colorI]);
  m8p.print(String(hora_formateada) + " - " + fecha);
  m8p.setCursor(107, 138);
  m8p.print(String(prebitco));
  m8p.setTextFont(1);
  m8p.setTextSize(1);
  m8p.setCursor(1, 125);
  m8p.print("PRECIO 1 DIA");
  m8p.setCursor(210, 125);
  m8p.print("   PRECIO 1 SEMANA");
  m8p.setCursor(23, 149);
  m8p.print(variacion1dia);
  m8p.setCursor(255, 149);
  m8p.print(variacion1semana);
  m8p.setCursor(31, 125);
  m8p.print("         BARRA DE HASH/S 0-1000");
  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
  if (cuentita % 60 == 0)
  {
    prebitco = preciob().c_str();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
  int X_INICIO = 228;
  int X_FINAL = 316;
  int Y_POS = 135;
  int longitud_total = X_FINAL - X_INICIO;
  int longitud_pintada = (longitud_total * segundosDelDia) / 86400;
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8Barra3(X_INICIO, Y_POS, longitud_total, longitud_pintada, TFT_DARKGREY, colors[colorI]);
  X_INICIO = 1;
  X_FINAL = 72;
  Y_POS = 135;
  longitud_total = X_FINAL - X_INICIO;
  longitud_pintada = (longitud_total * segundo) / 59;
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8Barra3(X_INICIO, Y_POS, longitud_total, longitud_pintada, TFT_DARKGREY, colors[colorI]);
  X_INICIO = 10;
  X_FINAL = 308;
  Y_POS = 35;
  longitud_total = X_FINAL - X_INICIO;
  longitud_pintada = (longitud_total * (segundosDelAno / 60)) / (segundosTotalesDelAno / 60);
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8BarraR(X_INICIO, Y_POS - 1, longitud_total + 1, 7, longitud_pintada, TFT_DARKGREY, colors[colorI]);
  X_INICIO = 84; // debajo de la B de "BARRA DE HASH/S 0-1000" ( x = 31 + 9 espacios * 6 = 85 ), 1 px menos como siempre
  X_FINAL = 216;
  Y_POS = 135;
  longitud_total = X_FINAL - X_INICIO;
  longitud_pintada = (longitud_total * mineria.currentHashRate.toDouble()) / 1000.00;
  if (longitud_pintada > longitud_total)
    longitud_pintada = longitud_total;
  if (longitud_pintada < 0)
    longitud_pintada = 0;
  colorI = esp_random() % (sizeof(colors) / sizeof(colors[0]));
  m8Barra3(X_INICIO, Y_POS, longitud_total, longitud_pintada, TFT_DARKGREY, colors[colorI]);
  manejandoLeds(mineria.currentHashRate.toFloat());
#ifdef DEBUG_MEMORY
  // Print heap
  printheap();
#endif
}

const int HASHG_S = 18;                 // lado de cada bloque (3 cifras = 17 columnas x 18 = 306 px, cabe en 320)
const bool HASHG_CEROS = true;          // true = 005 (siempre 3 dígitos), false = 5
const bool HASHG_MOSTRAR_UNIDAD = true; // false = quita el "KH/s" pequeñito

// Mismas cifras 5x7 que el banner (el bit 0 es la fila de arriba)
static const uint8_t HASHG_FONT[10][5] = {
    {0x3E, 0x51, 0x49, 0x45, 0x3E}, // 0
    {0x00, 0x42, 0x7F, 0x40, 0x00}, // 1
    {0x72, 0x49, 0x49, 0x49, 0x46}, // 2
    {0x21, 0x41, 0x49, 0x4D, 0x33}, // 3
    {0x18, 0x14, 0x12, 0x7F, 0x10}, // 4
    {0x27, 0x45, 0x45, 0x45, 0x39}, // 5
    {0x3C, 0x4A, 0x49, 0x49, 0x31}, // 6
    {0x41, 0x21, 0x11, 0x09, 0x07}, // 7
    {0x36, 0x49, 0x49, 0x49, 0x36}, // 8
    {0x46, 0x49, 0x49, 0x29, 0x1E}  // 9
};
static const uint16_t HASHG_COLORES[8] = {TFT_RED, TFT_GREEN, TFT_CYAN, TFT_YELLOW, TFT_MAGENTA, TFT_ORANGE, TFT_WHITE, TFT_SKYBLUE};
static int hashgUltimo = -1;
static unsigned long hashgSeg = 0xFFFFFFFF;
static uint8_t hashgColor = 0;

void tDisplay_hashGigante(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  detectar = 0;

  // Barra de criptos de abajo (ella sola decide cuándo repintarse)
  printPoolData();

  bool repintar = hasChangedScreen;
  hasChangedScreen = false;

  // Hashrate sin decimales, máximo 4 dígitos
  int hr = (int)mineria.currentHashRate.toFloat();
  if (hr < 0)
    hr = 0;
  if (hr > 9999)
    hr = 9999;

  unsigned long seg = millis() / 1000;

  // Repinta si cambió el valor, si cambió el segundo (color nuevo) o si acabamos de entrar
  if (repintar || hr != hashgUltimo || seg != hashgSeg)
  {
    if (seg != hashgSeg)
      hashgColor = (hashgColor + 1) % 8;
    hashgSeg = seg;
    hashgUltimo = hr;

    char txt[6];
    snprintf(txt, sizeof(txt), (hr > 999 || !HASHG_CEROS) ? "%d" : "%03d", hr);
    int n = strlen(txt);

    static int hashgN = 0;
    if (n != hashgN) // al pasar de 3 a 4 cifras (o al revés) se repinta todo
    {
      repintar = true;
      hashgN = n;
    }

    const int S = (n > 3) ? 13 : HASHG_S; // 4 cifras: 23 columnas x 13 = 299 px
    int ancho = (n * 6 - 1) * S;
    int x0 = (320 - ancho) / 2; // centrado en horizontal
    int y0 = (170 - 7 * S) / 2; // centrado en vertical

    if (repintar)
    {
      tft.fillRect(0, 0, 320, 170, TFT_BLACK);
      if (HASHG_MOSTRAR_UNIDAD)
      {
        tft.setTextFont(1);
        tft.setTextSize(1);
        tft.setTextColor(TFT_DARKGREY, TFT_BLACK);
        tft.setCursor(290, 160);
        tft.print("KH/s");
      }
    }
    else
      tft.fillRect(0, y0, 320, 7 * S, TFT_BLACK);

    uint16_t color = HASHG_COLORES[hashgColor];
    for (int d = 0; d < n; d++)
    {
      int g = txt[d] - '0';
      int xd = x0 + d * 6 * S;
      for (int f = 0; f < 7; f++)
      {
        int k = 0;
        while (k < 5)
        {
          if (!(HASHG_FONT[g][k] & (1 << f)))
          {
            k++;
            continue;
          }
          int ini = k;
          while (k < 5 && (HASHG_FONT[g][k] & (1 << f)))
            k++;
          tft.fillRect(xd + ini * S, y0 + f * S, (k - ini) * S, S, color);
        }
      }
    }
  }
  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
  manejandoLeds(mineria.currentHashRate.toFloat());
}

void esp32_2432S028R_LoadingScreen(void)
{
  int effect = esp_random() % 10;
  switch (effect)
  {
  case 0:
    cortinas();
    break;
  case 1:
    M8AXTicker2();
    break;
  case 2:
    M8AXTicker();
    break;
  case 3:
    M8AXTicker3();
    break;
  case 4:
    M8AXTicker4();
    break;
  case 5:
    nevar3();
    break;
  case 6:
    animacionInicio();
    break;
  case 7:
    M8AXTicker5();
    break;
  case 8:
    nevar();
    break;
  case 9:
    nevar2();
    break;
  }
  tft.fillScreen(TFT_BLACK);
  tft.pushImage(0, 33, initWidth, initHeight, initScreen);
  tft.setTextColor(TFT_BLACK);
  tft.drawString(CURRENT_VERSION, 24, 182, FONT2);
  // delay(2000);
  // tft.fillScreen(TFT_BLACK);
  // tft.pushImage(0, 0, initWidth, initHeight, MinerScreen);
}

void esp32_2432S028R_SetupScreen(void)
{
  tft.fillScreen(TFT_BLACK);
  tft.pushImage(0, 33, setupModeWidth, setupModeHeight, setupModeScreen);
}

extern unsigned long previousTouchMillis; // se define mas abajo, la reutilizo para no duplicar toques

#define PONG_YT 34  // linea superior del campo
#define PONG_YB 148 // linea inferior del campo
#define PONG_PW 4   // ancho de pala
#define PONG_PH 24  // alto de pala
#define PONG_BS 5   // tamaño de la bola
#define PONG_LX 8   // x de la pala izquierda (CPU2)
#define PONG_RX 308 // x de la pala derecha (CPU1)
#define PONG_SPEED0 2.4f
#define PONG_SPEEDMAX 6.0f
#define PONG_PADDLE_SPEED 3.0f
#define PONG_SLICE_MS 5000 // tandas largas = menos cortes entre tandas (el tactil se atiende dentro)

struct PongState
{
  bool init;
  float bx, by, vx, vy; // bola (esquina superior izquierda)
  float lp, rp;         // y (arriba) de cada pala
  float lerr, rerr;     // error de punteria de cada CPU en este golpe
  int sL, sR;           // sL = CPU2 (izquierda), sR = CPU1 (derecha)
  unsigned long serveAt;
};
static PongState pg = {false};

// Donde llegara la bola (centro) a la x indicada, contando rebotes en las paredes
static float pongPredict(float bx, float by, float vx, float vy, float tx)
{
  float top = PONG_YT + 2;
  float h = (PONG_YB - PONG_BS) - top;
  float t = (tx - bx) / vx;
  float y = by + vy * t - top;
  float r = fmodf(y, 2.0f * h);
  if (r < 0)
    r += 2.0f * h;
  if (r > h)
    r = 2.0f * h - r;
  return top + r + PONG_BS / 2.0f;
}

// Error de punteria: mas rapida la bola, mas impreciso; de vez en cuando se despista del todo
static float pongNewErr()
{
  float sp = fabsf(pg.vx);
  float amp = 5.0f + (sp - PONG_SPEED0) * 2.0f;
  if (amp > 11.0f)
    amp = 11.0f;
  float e = ((int)(esp_random() % 2001) - 1000) / 1000.0f * amp;
  if (esp_random() % 100 < 9)
    e += ((esp_random() & 1) ? 1.0f : -1.0f) * 20.0f;
  return e;
}

static void pongServe(int dir)
{
  pg.bx = 160 - PONG_BS / 2;
  pg.by = (PONG_YT + PONG_YB) / 2 - PONG_BS / 2 + (int)(esp_random() % 41) - 20;
  float ang = ((int)(esp_random() % 101) - 50) / 50.0f; // -1..1
  pg.vx = PONG_SPEED0 * dir;
  pg.vy = ang * 1.8f;
  pg.lerr = pongNewErr();
  pg.rerr = pongNewErr();
  pg.serveAt = millis() + 700;
}

static void pongCenterLine()
{
  for (int y = PONG_YT + 2; y < PONG_YB; y += 8)
    tft.fillRect(159, y, 2, 4, TFT_WHITE);
}

static void pongDrawField()
{
  tft.fillRect(0, 0, 320, 170, TFT_BLACK);
  tft.fillRect(0, PONG_YT, 320, 2, TFT_WHITE);
  tft.fillRect(0, PONG_YB, 320, 2, TFT_WHITE);
  pongCenterLine();
}

static void pongDrawScores()
{
  char b[16];
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextPadding(144);
  tft.setTextDatum(TL_DATUM);
  snprintf(b, sizeof(b), "CPU-1 %06d", pg.sL);
  tft.drawString(b, 4, 153);
  tft.setTextDatum(TR_DATUM);
  snprintf(b, sizeof(b), "CPU-2 %06d", pg.sR);
  tft.drawString(b, 316, 153);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

static void pongDrawHud(const char *hash, const char *hora)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  // Hora arriba a la izquierda
  tft.setTextPadding(100);
  tft.setTextDatum(TL_DATUM);
  tft.drawString(hora, 4, 9);
  // Hashrate arriba a la derecha
  char b[24];
  snprintf(b, sizeof(b), "%s KH/s", hash);
  tft.setTextPadding(150);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(b, 316, 9);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

// Mueve una pala repintando solo lo que cambia (sin parpadeo)
static void pongMovePaddle(int x, int oldY, int newY)
{
  if (oldY == newY)
    return;
  int d = abs(newY - oldY);
  if (d >= PONG_PH)
  {
    tft.fillRect(x, oldY, PONG_PW, PONG_PH, TFT_BLACK);
    tft.fillRect(x, newY, PONG_PW, PONG_PH, TFT_WHITE);
  }
  else if (newY > oldY)
  {
    tft.fillRect(x, oldY, PONG_PW, d, TFT_BLACK);
    tft.fillRect(x, oldY + PONG_PH, PONG_PW, d, TFT_WHITE);
  }
  else
  {
    tft.fillRect(x, newY + PONG_PH, PONG_PW, d, TFT_BLACK);
    tft.fillRect(x, newY, PONG_PW, d, TFT_WHITE);
  }
}

static inline float pongClampPaddle(float p)
{
  if (p < PONG_YT + 2)
    return PONG_YT + 2;
  if (p > PONG_YB - PONG_PH)
    return PONG_YB - PONG_PH;
  return p;
}

// IA de una pala. toward = la bola viene hacia ella
static void pongMoveAI(float &p, bool toward, float contactX, float err, float dt)
{
  float target;
  float spd;
  if (toward)
  {
    float c = pongPredict(pg.bx, pg.by, pg.vx, pg.vy, contactX);
    target = c + err - PONG_PH / 2.0f;
    spd = PONG_PADDLE_SPEED;
  }
  else
  {
    target = (PONG_YT + 2 + PONG_YB - PONG_PH) / 2.0f; // vuelve al centro
    spd = 1.2f;
  }
  target = pongClampPaddle(target);
  float d = target - p;
  float m = spd * dt;
  if (d > m)
    d = m;
  else if (d < -m)
    d = -m;
  p = pongClampPaddle(p + d);
}

// Un paso de fisica (dt <= 1)
static bool pongStep(float dt)
{
  bool scored = false;
  pg.bx += pg.vx * dt;
  pg.by += pg.vy * dt;

  // Paredes
  float ymin = PONG_YT + 2, ymax = PONG_YB - PONG_BS;
  if (pg.by < ymin)
  {
    pg.by = ymin + (ymin - pg.by);
    pg.vy = -pg.vy;
  }
  else if (pg.by > ymax)
  {
    pg.by = ymax - (pg.by - ymax);
    pg.vy = -pg.vy;
  }

  float c = pg.by + PONG_BS / 2.0f;

  // Pala izquierda (CPU2)
  if (pg.vx < 0 && pg.bx <= PONG_LX + PONG_PW && pg.bx + PONG_BS >= PONG_LX &&
      c >= pg.lp - 1 && c <= pg.lp + PONG_PH + 1)
  {
    float off = (c - (pg.lp + PONG_PH / 2.0f)) / (PONG_PH / 2.0f);
    float sp = fabsf(pg.vx) * 1.04f;
    if (sp > PONG_SPEEDMAX)
      sp = PONG_SPEEDMAX;
    pg.bx = PONG_LX + PONG_PW;
    pg.vx = sp;
    pg.vy = pg.vy * 0.4f + off * 3.0f;
    pg.rerr = pongNewErr();
  }
  // Pala derecha (CPU1)
  else if (pg.vx > 0 && pg.bx + PONG_BS >= PONG_RX && pg.bx <= PONG_RX + PONG_PW &&
           c >= pg.rp - 1 && c <= pg.rp + PONG_PH + 1)
  {
    float off = (c - (pg.rp + PONG_PH / 2.0f)) / (PONG_PH / 2.0f);
    float sp = fabsf(pg.vx) * 1.04f;
    if (sp > PONG_SPEEDMAX)
      sp = PONG_SPEEDMAX;
    pg.bx = PONG_RX - PONG_BS;
    pg.vx = -sp;
    pg.vy = pg.vy * 0.4f + off * 3.0f;
    pg.lerr = pongNewErr();
  }
  else
  {
    // Evita tiros demasiado planos y limita el angulo
    if (fabsf(pg.vy) > 3.4f)
      pg.vy = (pg.vy > 0) ? 3.4f : -3.4f;
    if (pg.bx + PONG_BS < 0) // se le escapa a CPU2 -> punto de CPU1
    {
      pg.sR++;
      scored = true;
      pongServe(-1);
    }
    else if (pg.bx > 320) // se le escapa a CPU1 -> punto de CPU2
    {
      pg.sL++;
      scored = true;
      pongServe(1);
    }
  }
  if (fabsf(pg.vy) > 3.4f)
    pg.vy = (pg.vy > 0) ? 3.4f : -3.4f;
  if (fabsf(pg.vy) < 0.35f)
    pg.vy = (esp_random() & 1) ? 0.8f : -0.8f;
  return scored;
}

#define PONG_LED_MS 80 // cuanto dura el destello (ms)
static void pongLeds(bool encendidos)
{
  digitalWrite(LED_PIN, encendidos ? LOW : HIGH);
  digitalWrite(LED_PIN_G, encendidos ? LOW : HIGH);
  digitalWrite(LED_PIN_B, encendidos ? LOW : HIGH);
}

static void pongLedRojo(bool encendido)
{
  digitalWrite(LED_PIN, encendido ? LOW : HIGH);
  digitalWrite(LED_PIN_G, HIGH);
  digitalWrite(LED_PIN_B, HIGH);
}

#define LED_FLASH_MS 20
static void ledFlash(bool r, bool g, bool b, uint16_t ms)
{
  digitalWrite(LED_PIN, r ? LOW : HIGH);
  digitalWrite(LED_PIN_G, g ? LOW : HIGH);
  digitalWrite(LED_PIN_B, b ? LOW : HIGH);
  delay(ms);
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(LED_PIN_G, HIGH);
  digitalWrite(LED_PIN_B, HIGH);
}

void esp32_2432S028R_PongScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!pg.init)
  {
    pg.init = true;
    pg.lp = pg.rp = (PONG_YT + 2 + PONG_YB - PONG_PH) / 2.0f;
    pg.sL = pg.sR = 0;
    pongServe((esp_random() & 1) ? 1 : -1);
    redraw = true;
  }

  if (redraw)
    pongDrawField();
  printPoolData(); // pie de las criptos (solo se repinta cuando toca)
  hasChangedScreen = false;

  char horaStr[9] = "";
  char lastHora[9] = "";
  char hashStr[16];
  char lastHash[16] = "";
  int lastSL = -1, lastSR = -1;
  if (redraw)
  {
    lastHora[0] = 0;
    lastHash[0] = 0;
  }

  int olx = (int)pg.lp, orx = (int)pg.rp;
  int obx = (int)pg.bx, oby = (int)pg.by;
  // Palas y bola en su sitio al empezar cada tanda
  tft.fillRect(PONG_LX, olx, PONG_PW, PONG_PH, TFT_WHITE);
  tft.fillRect(PONG_RX, orx, PONG_PW, PONG_PH, TFT_WHITE);
  tft.fillRect(obx, oby, PONG_BS, PONG_BS, TFT_WHITE);

  unsigned long start = millis();
  unsigned long last = start;
  unsigned long lastHud = 0;
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  unsigned long ledApagarEn = 0; // 0 = LEDs apagados
  bool golpePala = false;
  pongLeds(false); // empieza con los LEDs apagados

  while (millis() - start < PONG_SLICE_MS)
  {
    unsigned long now = millis();
    float dt = (now - last) / 16.667f;
    if (dt > 3.0f)
      dt = 3.0f;
    last = now;

    // ---- Tactil (misma logica que esp32_2432S028R_DoLedStuff) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    // ---- IA ----
    bool serving = (!m8axPlazoVencido(now, pg.serveAt));
    pongMoveAI(pg.lp, !serving && pg.vx < 0, PONG_LX + PONG_PW, pg.lerr, dt);
    pongMoveAI(pg.rp, !serving && pg.vx > 0, PONG_RX - PONG_BS, pg.rerr, dt);

    // ---- Fisica (subpasos para que no atraviese las palas) ----
    bool scored = false;
    if (!serving)
    {
      int steps = (int)ceilf(dt * fabsf(pg.vx) / 3.0f);
      if (steps < 1)
        steps = 1;
      for (int i = 0; i < steps; i++)
      {
        float vxAntes = pg.vx;
        bool punto = pongStep(dt / steps);
        // Si la bola cambia de sentido y no hay punto, ha rebotado en una pala
        if (!punto && ((vxAntes < 0) != (pg.vx < 0)))
          golpePala = true;
        if (punto)
        {
          scored = true;
          break;
        }
      }
    }
    if (pg.sL > 999999 || pg.sR > 999999)
    {
      pg.sL = pg.sR = 0;
      scored = true;
    }

    // ---- LEDs: golpe de pala -> todos a tope y se apagan enseguida ----
    if (ledApagarEn && m8axPlazoVencido(now, ledApagarEn))
    {
      pongLeds(false);
      ledApagarEn = 0;
    }
    if (golpePala)
    {
      pongLeds(true);
      ledApagarEn = now + PONG_LED_MS;
      golpePala = false;
    }

    // ---- Dibujo ----
    int nlx = (int)(pg.lp + 0.5f), nrx = (int)(pg.rp + 0.5f);
    int nbx = (int)pg.bx, nby = (int)pg.by;

    pongMovePaddle(PONG_LX, olx, nlx);
    pongMovePaddle(PONG_RX, orx, nrx);
    olx = nlx;
    orx = nrx;

    if (scored)
    {
      // La bola vieja se borra y se repinta el campo entre las lineas
      tft.fillRect(0, PONG_YT + 2, 320, PONG_YB - PONG_YT - 2, TFT_BLACK);
      pongCenterLine();
      tft.fillRect(PONG_LX, olx, PONG_PW, PONG_PH, TFT_WHITE);
      tft.fillRect(PONG_RX, orx, PONG_PW, PONG_PH, TFT_WHITE);
      tft.fillRect(nbx, nby, PONG_BS, PONG_BS, TFT_WHITE);
      obx = nbx;
      oby = nby;
    }
    else if (nbx != obx || nby != oby)
    {
      tft.fillRect(obx, oby, PONG_BS, PONG_BS, TFT_BLACK);
      if (abs(obx - 160) < 10 || abs(nbx - 160) < 10)
        pongCenterLine();
      if (obx <= PONG_LX + PONG_PW + 6 || obx + PONG_BS >= PONG_RX - 6)
      {
        tft.fillRect(PONG_LX, olx, PONG_PW, PONG_PH, TFT_WHITE);
        tft.fillRect(PONG_RX, orx, PONG_PW, PONG_PH, TFT_WHITE);
      }
      tft.fillRect(nbx, nby, PONG_BS, PONG_BS, TFT_WHITE);
      obx = nbx;
      oby = nby;
    }

    // ---- Marcadores ----
    if (pg.sL != lastSL || pg.sR != lastSR || redraw)
    {
      pongDrawScores();
      lastSL = pg.sL;
      lastSR = pg.sR;
      redraw = false;
    }

    // ---- Hashrate y hora (arriba a la derecha) ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;

      // Consultar nuevamente los datos de mineria
      mineria = getMiningData(mElapsed);

      // Actualizar hashrate
      snprintf(hashStr, sizeof(hashStr), "%s",
               mineria.currentHashRate.c_str());

      // Actualizar hora
      uint32_t epoch = (uint32_t)timeClient.getEpochTime();
      struct tm ti_buf;
      m8axGmtime((uint32_t)epoch, &ti_buf);
      struct tm *ti = &ti_buf;

      snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d",
               ti->tm_hour, ti->tm_min, ti->tm_sec);

      if (strcmp(horaStr, lastHora) != 0 ||
          strcmp(hashStr, lastHash) != 0)
      {
        pongDrawHud(hashStr, horaStr);

        strcpy(lastHora, horaStr);
        strcpy(lastHash, hashStr);
      }
    }
    webAtender();
    delay(10);
  }

  pongLeds(false); // por si salimos con los LEDs encendidos
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

#define LIFE_CS 4          // tamano de celda en pixeles
#define LIFE_W 80          // 320 / 4
#define LIFE_H 38          // 152 / 4 (abajo quedan 18 px para los textos)
#define LIFE_STEP_MS 15    // ms entre generaciones
#define LIFE_SLICE_MS 5000 // tandas largas, como en el Pong
#define LIFE_HIST 24       // generaciones recordadas para detectar repeticion
#define LIFE_MAX_GEN 3000  // reinicia aunque no se repita
#define LIFE_PAUSE_MS 1000 // pausa mostrando el dibujo final antes de reiniciar
#define LIFE_N (LIFE_W * LIFE_H)

struct LifeState
{
  bool init;
  bool needSeed;
  uint8_t *age;   // 0 = muerta, 1..255 = edad (apunta dentro de lifeBuf)
  uint8_t *shown; // banda de color pintada ahora (0 = negro)
  uint8_t *nx;    // copia temporal de lifeStep
  uint32_t gen;
  uint32_t hist[LIFE_HIST];
  uint8_t histN;
  unsigned long pauseUntil;
};
static LifeState lf = {false};
static uint8_t *lifeBuf = NULL;

static const uint16_t LIFE_COLORS[7] = {0x0000, 0xFFFF, 0x07FF, 0x07E0, 0xFFE0, 0xFD20, 0xF81F};

static inline uint8_t lifeBand(uint8_t a)
{
  if (a == 0)
    return 0;
  if (a == 1)
    return 1;
  if (a <= 3)
    return 2;
  if (a <= 8)
    return 3;
  if (a <= 20)
    return 4;
  if (a <= 60)
    return 5;
  return 6;
}

// Semilla simetrica: se rellena un cuarto al azar y se refleja en los otros tres
static void lifeSeed()
{
  memset(lf.age, 0, LIFE_N);
  for (int y = 0; y < LIFE_H / 2; y++)
  {
    for (int x = 0; x < LIFE_W / 2; x++)
    {
      if (esp_random() % 100 < 25)
      {
        int x2 = LIFE_W - 1 - x;
        int y2 = LIFE_H - 1 - y;
        lf.age[y * LIFE_W + x] = 1;
        lf.age[y * LIFE_W + x2] = 1;
        lf.age[y2 * LIFE_W + x] = 1;
        lf.age[y2 * LIFE_W + x2] = 1;
      }
    }
  }
  lf.gen = 0;
  lf.histN = 0;
  memset(lf.hist, 0, sizeof(lf.hist));
}

// Una generacion (mundo toroidal: lo que sale por un borde entra por el contrario).
// Devuelve cuantas celdas hay vivas y un hash del estado para detectar repeticiones.
static int lifeStep(uint32_t &hash)
{
  uint8_t *nx = lf.nx;
  int alive = 0;
  hash = 2166136261u;
  for (int y = 0; y < LIFE_H; y++)
  {
    int yu = ((y + LIFE_H - 1) % LIFE_H) * LIFE_W;
    int yc = y * LIFE_W;
    int yd = ((y + 1) % LIFE_H) * LIFE_W;
    for (int x = 0; x < LIFE_W; x++)
    {
      int xl = (x + LIFE_W - 1) % LIFE_W;
      int xr = (x + 1) % LIFE_W;
      int n = (lf.age[yu + xl] > 0) + (lf.age[yu + x] > 0) + (lf.age[yu + xr] > 0) +
              (lf.age[yc + xl] > 0) + (lf.age[yc + xr] > 0) +
              (lf.age[yd + xl] > 0) + (lf.age[yd + x] > 0) + (lf.age[yd + xr] > 0);
      uint8_t a = lf.age[yc + x];
      uint8_t r;
      if (a)
        r = (n == 2 || n == 3) ? (a < 255 ? a + 1 : 255) : 0;
      else
        r = (n == 3) ? 1 : 0;
      nx[yc + x] = r;
      if (r)
        alive++;
      hash = (hash ^ (r ? 1u : 0u)) * 16777619u;
    }
  }
  memcpy(lf.age, nx, LIFE_N);
  return alive;
}

// Pinta solo las celdas cuyo color ha cambiado (sin parpadeo)
static void lifeDrawCells(bool force)
{
  if (force)
  {
    tft.fillRect(0, 0, 320, LIFE_H * LIFE_CS, TFT_BLACK);
    memset(lf.shown, 0, LIFE_N);
  }
  for (int y = 0; y < LIFE_H; y++)
  {
    for (int x = 0; x < LIFE_W; x++)
    {
      int i = y * LIFE_W + x;
      uint8_t b = lifeBand(lf.age[i]);
      if (b != lf.shown[i])
      {
        tft.fillRect(x * LIFE_CS, y * LIFE_CS, LIFE_CS - 1, LIFE_CS - 1, LIFE_COLORS[b]);
        lf.shown[i] = b;
      }
    }
  }
}

static void lifeDrawHud(const char *izq, const char *der)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextPadding(150);
  tft.setTextDatum(TL_DATUM);
  tft.drawString(izq, 4, 153);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(der, 316, 153);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

void esp32_2432S028R_LifeScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!lifeBuf)
  {
    liberaPantallasMem();
    lifeBuf = (uint8_t *)malloc(3 * LIFE_N);
    if (!lifeBuf)
    {
      Serial.println("M8AX - Life: No Hay RAM Libre");
      delay(1000);
      return;
    }
    lf.age = lifeBuf;
    lf.shown = lifeBuf + LIFE_N;
    lf.nx = lifeBuf + 2 * LIFE_N;
    lf.needSeed = false;
    lifeSeed();
    redraw = true;
  }
  const int lifeMiPantalla = currentDisplayDriver->current_cyclic_screen;

  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    lifeDrawCells(true);
  }
  printPoolData(); // pie de las criptos (solo se repinta cuando toca)
  hasChangedScreen = false;

  char hashStr[16];
  snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
  char izq[24], der[24];
  char lastIzq[24] = "", lastDer[24] = "";

  unsigned long start = millis();
  unsigned long lastStep = 0;
  unsigned long lastHud = 0;
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  unsigned long ledApagarEn = 0; // 0 = LEDs apagados
  pongLeds(false);

  while (millis() - start < LIFE_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Tactil (misma logica que esp32_2432S028R_DoLedStuff) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    // ---- LEDs: destello corto cuando se siembra una vida nueva ----
    if (ledApagarEn && m8axPlazoVencido(now, ledApagarEn))
    {
      pongLeds(false);
      ledApagarEn = 0;
    }

    // ---- Reinicio: tras la pausa se siembra otra vida ----
    if (lf.needSeed && m8axPlazoVencido(now, lf.pauseUntil))
    {
      lifeSeed();
      lifeDrawCells(true);
      lf.needSeed = false;
      pongLeds(true);
      ledApagarEn = now + PONG_LED_MS;
    }

    // ---- Una generacion ----
    if (!lf.needSeed && now - lastStep >= LIFE_STEP_MS)
    {
      lastStep = now;
      uint32_t h;
      int alive = lifeStep(h);

      // Si el estado ya ha aparecido en las ultimas generaciones, esta estancado u oscila
      bool repetido = false;
      for (int i = 0; i < lf.histN; i++)
      {
        if (lf.hist[i] == h)
        {
          repetido = true;
          break;
        }
      }
      lf.hist[lf.gen % LIFE_HIST] = h;
      if (lf.histN < LIFE_HIST)
        lf.histN++;
      lf.gen++;

      lifeDrawCells(false);

      if (alive == 0 || repetido || lf.gen >= LIFE_MAX_GEN)
      {
        lf.needSeed = true;
        lf.pauseUntil = now + LIFE_PAUSE_MS;
      }
    }

    // ---- Hashrate (cada segundo) ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
    }

    // ---- Textos de abajo: generacion y hashrate ----
    if (now - lastHud >= 200)
    {
      lastHud = now;
      snprintf(izq, sizeof(izq), "GEN %lu", (unsigned long)lf.gen);
      snprintf(der, sizeof(der), "%s KH/s", hashStr);
      if (strcmp(izq, lastIzq) != 0 || strcmp(der, lastDer) != 0)
      {
        lifeDrawHud(izq, der);
        strcpy(lastIzq, izq);
        strcpy(lastDer, der);
      }
    }
    webAtender();
    delay(10);
  }

  pongLeds(false); // por si salimos con los LEDs encendidos
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  if (currentDisplayDriver->current_cyclic_screen != lifeMiPantalla)
  {
    free(lifeBuf);
    lifeBuf = NULL;
    lf.age = lf.shown = lf.nx = NULL;
  }

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

#define BRK_COLS 16
#define BRK_ROWS 7
#define BRK_W 20          // ancho de ladrillo (16 * 20 = 320)
#define BRK_H 8           // alto de ladrillo
#define BRK_Y0 12         // y donde empiezan los ladrillos
#define BRK_PY 140        // y de la pala
#define BRK_PH 5          // alto de la pala
#define BRK_PW 40         // ancho de la pala
#define BRK_BS 4          // tamano de la bola
#define BRK_SLICE_MS 5000 // tandas largas, como en el Pong
#define BRK_LIVES 3

struct BrkState
{
  bool init;
  uint8_t br[BRK_ROWS * BRK_COLS]; // 0 = vacio, 1 = ladrillo, 2 = ladrillo duro
  float bx, by, vx, vy;            // bola (esquina superior izquierda)
  float px;                        // x (izquierda) de la pala
  float aim, err;                  // punteria de la CPU para el proximo golpe
  int lives, level, left;
  unsigned long score;
  unsigned long serveAt;
  unsigned long clearUntil; // 0 = jugando; si no, pausa de nivel completado
};
static BrkState bk = {false};

static const uint16_t BRK_COLORS[BRK_ROWS] = {0xF800, 0xFD20, 0xFFE0, 0x07E0, 0x07FF, 0x041F, 0xF81F};
#define BRK_HARD_COLOR 0xC618

static float brkSpeed()
{
  float s = 2.6f + 0.18f * (bk.level - 1);
  return s > 4.6f ? 4.6f : s;
}

// Dibujo de cada nivel (se repite cada 6 niveles, pero mas rapido)
static uint8_t brkPattern(int level, int r, int c)
{
  int cm = c < BRK_COLS - 1 - c ? c : BRK_COLS - 1 - c; // columna espejada
  bool on;
  switch ((level - 1) % 6)
  {
  case 0: // lleno
    on = true;
    break;
  case 1: // ajedrez
    on = ((r + c) % 2) == 0;
    break;
  case 2: // piramide invertida
    on = (c >= r && c < BRK_COLS - r);
    break;
  case 3: // columnas con huecos
    on = (c % 4) != 3;
    break;
  case 4: // marco + bloque central
    on = (r == 0 || r == BRK_ROWS - 1 || c == 0 || c == BRK_COLS - 1 ||
          (r >= 2 && r <= 4 && c >= 5 && c <= 10));
    break;
  default: // simetrico irregular
    on = ((r * 7 + cm * 13 + level * 5) % 5) != 0;
    break;
  }
  if (!on)
    return 0;
  if (level >= 8 && r <= 1)
    return 2;
  if (level >= 4 && r == 0)
    return 2;
  return 1;
}

static void brkDrawBrick(int r, int c)
{
  int x = c * BRK_W, y = BRK_Y0 + r * BRK_H;
  uint8_t h = bk.br[r * BRK_COLS + c];
  if (h == 0)
    tft.fillRect(x, y, BRK_W, BRK_H, TFT_BLACK);
  else
    tft.fillRect(x + 1, y + 1, BRK_W - 2, BRK_H - 2, h == 2 ? BRK_HARD_COLOR : BRK_COLORS[r]);
}

static void brkDrawAllBricks()
{
  for (int r = 0; r < BRK_ROWS; r++)
    for (int c = 0; c < BRK_COLS; c++)
      if (bk.br[r * BRK_COLS + c])
        brkDrawBrick(r, c);
}

static void brkBuildLevel()
{
  bk.left = 0;
  for (int r = 0; r < BRK_ROWS; r++)
    for (int c = 0; c < BRK_COLS; c++)
    {
      uint8_t h = brkPattern(bk.level, r, c);
      bk.br[r * BRK_COLS + c] = h;
      if (h)
        bk.left++;
    }
}

static void brkNewAim()
{
  bk.aim = ((int)(esp_random() % 1401) - 700) / 1000.0f;                    // -0.7..0.7
  bk.err = ((int)(esp_random() % 1001) - 500) / 1000.0f * (BRK_PW * 0.16f); // fallo pequeno
  if (esp_random() % 100 < 2)                                               // a veces se despista
    bk.err = ((esp_random() & 1) ? 1.0f : -1.0f) * BRK_PW * 0.85f;
}

// Bola pegada a la pala esperando para salir
static void brkServe()
{
  bk.bx = bk.px + BRK_PW / 2.0f - BRK_BS / 2.0f;
  bk.by = BRK_PY - BRK_BS;
  float sp = brkSpeed();
  float a = ((int)(esp_random() % 1001) - 500) / 1000.0f * 0.9f; // -0.45..0.45 rad
  bk.vx = sp * sinf(a);
  bk.vy = -sp * cosf(a);
  bk.serveAt = millis() + 700;
  brkNewAim();
}

// Comprueba las 4 esquinas de la bola; si toca un ladrillo lo golpea y devuelve true
static bool brkHitBricks(float x, float y)
{
  float cx[4] = {x, x + BRK_BS - 1, x, x + BRK_BS - 1};
  float cy[4] = {y, y, y + BRK_BS - 1, y + BRK_BS - 1};
  for (int i = 0; i < 4; i++)
  {
    int py = (int)cy[i] - BRK_Y0;
    int px = (int)cx[i];
    if (py < 0 || px < 0 || px >= 320)
      continue;
    int r = py / BRK_H, c = px / BRK_W;
    if (r >= BRK_ROWS)
      continue;
    uint8_t &h = bk.br[r * BRK_COLS + c];
    if (h)
    {
      h--;
      if (h == 0)
      {
        bk.left--;
        bk.score += (BRK_ROWS - r) * 10;
        if (bk.score > 999999)
          bk.score = 0;
      }
      brkDrawBrick(r, c);
      return true;
    }
  }
  return false;
}

// Donde llegara el centro de la bola a la altura de la pala (con rebotes en las paredes)
static float brkPredict()
{
  float w = 320 - BRK_BS;
  float t = (BRK_PY - BRK_BS - bk.by) / bk.vy;
  float x = bk.bx + bk.vx * t;
  float r = fmodf(x, 2.0f * w);
  if (r < 0)
    r += 2.0f * w;
  if (r > w)
    r = 2.0f * w - r;
  return r + BRK_BS / 2.0f;
}

#define BRK_EV_PALA 1
#define BRK_EV_LADRILLO 2
#define BRK_EV_PERDIDA 4

static int brkStep(float dt)
{
  int ev = 0;
  float ox = bk.bx, oy = bk.by;

  // Eje X
  bk.bx += bk.vx * dt;
  if (bk.bx < 0)
  {
    bk.bx = -bk.bx;
    bk.vx = -bk.vx;
  }
  else if (bk.bx > 320 - BRK_BS)
  {
    bk.bx = 2 * (320 - BRK_BS) - bk.bx;
    bk.vx = -bk.vx;
  }
  if (brkHitBricks(bk.bx, bk.by))
  {
    bk.bx = ox;
    bk.vx = -bk.vx;
    ev |= BRK_EV_LADRILLO;
  }

  // Eje Y
  bk.by += bk.vy * dt;
  if (bk.by < 0)
  {
    bk.by = -bk.by;
    bk.vy = -bk.vy;
  }
  if (brkHitBricks(bk.bx, bk.by))
  {
    bk.by = oy;
    bk.vy = -bk.vy;
    ev |= BRK_EV_LADRILLO;
  }

  // Pala
  if (bk.vy > 0 && bk.by + BRK_BS >= BRK_PY && bk.by <= BRK_PY + BRK_PH &&
      bk.bx + BRK_BS >= bk.px && bk.bx <= bk.px + BRK_PW)
  {
    float off = (bk.bx + BRK_BS / 2.0f - (bk.px + BRK_PW / 2.0f)) / (BRK_PW / 2.0f);
    if (off > 1)
      off = 1;
    if (off < -1)
      off = -1;
    float sp = sqrtf(bk.vx * bk.vx + bk.vy * bk.vy) * 1.012f;
    if (sp > 5.2f)
      sp = 5.2f;
    float ang = off * 1.05f; // hasta ~60 grados
    bk.vx = sp * sinf(ang);
    bk.vy = -sp * cosf(ang);
    bk.by = BRK_PY - BRK_BS;
    brkNewAim();
    ev |= BRK_EV_PALA;
  }
  else if (bk.by > BRK_PY + BRK_PH + 1)
  {
    ev |= BRK_EV_PERDIDA;
  }
  return ev;
}

// Mueve la pala repintando solo lo que cambia (sin parpadeo)
static void brkMovePaddle(int oldX, int newX)
{
  if (oldX == newX)
    return;
  int d = abs(newX - oldX);
  if (d >= BRK_PW)
  {
    tft.fillRect(oldX, BRK_PY, BRK_PW, BRK_PH, TFT_BLACK);
    tft.fillRect(newX, BRK_PY, BRK_PW, BRK_PH, TFT_WHITE);
  }
  else if (newX > oldX)
  {
    tft.fillRect(oldX, BRK_PY, d, BRK_PH, TFT_BLACK);
    tft.fillRect(oldX + BRK_PW, BRK_PY, d, BRK_PH, TFT_WHITE);
  }
  else
  {
    tft.fillRect(newX + BRK_PW, BRK_PY, d, BRK_PH, TFT_BLACK);
    tft.fillRect(newX, BRK_PY, d, BRK_PH, TFT_WHITE);
  }
}

static void brkDrawHud(const char *izq, const char *der)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextPadding(160);
  tft.setTextDatum(TL_DATUM);
  tft.drawString(izq, 4, 153);
  tft.setTextPadding(150);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(der, 316, 153);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

static void brkNewGame()
{
  bk.level = 1;
  bk.lives = BRK_LIVES;
  bk.score = 0;
  bk.px = (320 - BRK_PW) / 2.0f;
  bk.clearUntil = 0;
  brkBuildLevel();
  brkServe();
}

void esp32_2432S028R_KrakoutScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!bk.init)
  {
    bk.init = true;
    brkNewGame();
    redraw = true;
  }

  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    brkDrawAllBricks();
  }
  printPoolData(); // pie de las criptos (solo se repinta cuando toca)
  hasChangedScreen = false;

  char hashStr[16];
  snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
  char izq[28], der[28];
  char lastIzq[28] = "", lastDer[28] = "";

  int opx = (int)(bk.px + 0.5f);
  int obx = (int)bk.bx, oby = (int)bk.by;
  // Pala y bola en su sitio al empezar cada tanda
  tft.fillRect(opx, BRK_PY, BRK_PW, BRK_PH, TFT_WHITE);
  tft.fillRect(obx, oby, BRK_BS, BRK_BS, TFT_WHITE);

  unsigned long start = millis();
  unsigned long last = start;
  unsigned long lastHud = 0;
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  unsigned long ledApagarEn = 0; // 0 = LEDs apagados
  pongLeds(false);

  while (millis() - start < BRK_SLICE_MS)
  {
    unsigned long now = millis();
    float dt = (now - last) / 16.667f;
    if (dt > 3.0f)
      dt = 3.0f;
    last = now;

    // ---- Tactil (misma logica que esp32_2432S028R_DoLedStuff) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    // ---- LEDs: se apagan solos tras el destello ----
    if (ledApagarEn && m8axPlazoVencido(now, ledApagarEn))
    {
      pongLeds(false);
      ledApagarEn = 0;
    }

    bool serving = (!m8axPlazoVencido(now, bk.serveAt));

    // ---- Nivel completado: pausa y nivel nuevo ----
    if (bk.clearUntil)
    {
      if (m8axPlazoVencido(now, bk.clearUntil))
      {
        bk.clearUntil = 0;
        bk.level++;
        if (bk.lives < BRK_LIVES)
          bk.lives++; // premio: una vida extra (hasta 3)
        tft.fillRect(0, 0, 320, 152, TFT_BLACK);
        brkBuildLevel();
        brkDrawAllBricks();
        brkServe();
        serving = true;
        opx = -1000; // fuerza repintar la pala
        obx = (int)bk.bx;
        oby = (int)bk.by;
        tft.fillRect(obx, oby, BRK_BS, BRK_BS, TFT_WHITE);
      }
    }

    // ---- IA de la pala ----
    {
      float tc, spd;
      if (serving || bk.clearUntil)
      {
        tc = 160;
        spd = 2.0f;
      }
      else if (bk.vy > 0)
      {
        tc = brkPredict() - bk.aim * (BRK_PW / 2.0f) + bk.err;
        spd = 5.0f;
      }
      else
      {
        tc = bk.bx + BRK_BS / 2.0f; // la bola sube: sigue su x con calma
        spd = 2.2f;
      }
      float tx = tc - BRK_PW / 2.0f;
      if (tx < 0)
        tx = 0;
      if (tx > 320 - BRK_PW)
        tx = 320 - BRK_PW;
      float d = tx - bk.px;
      float m = spd * dt;
      if (d > m)
        d = m;
      else if (d < -m)
        d = -m;
      bk.px += d;
      if (bk.px < 0)
        bk.px = 0;
      if (bk.px > 320 - BRK_PW)
        bk.px = 320 - BRK_PW;
    }

    // ---- Fisica ----
    if (serving)
    {
      // la bola va pegada a la pala hasta que sale
      bk.bx = bk.px + BRK_PW / 2.0f - BRK_BS / 2.0f;
      bk.by = BRK_PY - BRK_BS;
    }
    else if (!bk.clearUntil)
    {
      float sp = sqrtf(bk.vx * bk.vx + bk.vy * bk.vy);
      int steps = (int)ceilf(dt * sp / 2.0f);
      if (steps < 1)
        steps = 1;
      for (int i = 0; i < steps; i++)
      {
        int ev = brkStep(dt / steps);
        if (ev & BRK_EV_LADRILLO)
        {
          pongLedRojo(true);
          ledApagarEn = now + PONG_LED_MS;
        }
        if (ev & BRK_EV_PALA)
        {
          pongLeds(true);
          ledApagarEn = now + PONG_LED_MS;
        }
        if (ev & BRK_EV_PERDIDA)
        {
          bk.lives--;
          if (bk.lives < 0)
          {
            // sin vidas: empieza otra partida desde el nivel 1
            bk.level = 1;
            bk.lives = BRK_LIVES;
            bk.score = 0;
            tft.fillRect(0, 0, 320, 152, TFT_BLACK);
            brkBuildLevel();
            brkDrawAllBricks();
            opx = -1000;
          }
          brkServe();
          break;
        }
        if (bk.left <= 0)
        {
          bk.clearUntil = now + 1200;
          pongLeds(true); // destello largo al limpiar el nivel
          ledApagarEn = now + 400;
          break;
        }
      }
    }

    // ---- Dibujo ----
    int npx = (int)(bk.px + 0.5f);
    int nbx = (int)bk.bx, nby = (int)bk.by;
    if (opx == -1000)
    {
      tft.fillRect(npx, BRK_PY, BRK_PW, BRK_PH, TFT_WHITE);
      opx = npx;
    }
    else
    {
      brkMovePaddle(opx, npx);
      opx = npx;
    }
    if (nbx != obx || nby != oby)
    {
      tft.fillRect(obx, oby, BRK_BS, BRK_BS, TFT_BLACK);
      if (oby + BRK_BS >= BRK_PY - 2) // la bola borrada pudo rozar la pala
        tft.fillRect(npx, BRK_PY, BRK_PW, BRK_PH, TFT_WHITE);
      tft.fillRect(nbx, nby, BRK_BS, BRK_BS, TFT_WHITE);
      obx = nbx;
      oby = nby;
    }

    // ---- Hashrate (cada segundo) ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
    }

    // ---- Textos de abajo: nivel, vidas, puntos y hashrate ----
    if (now - lastHud >= 200)
    {
      lastHud = now;
      int vidas = bk.lives < 0 ? 0 : bk.lives;
      snprintf(izq, sizeof(izq), "N%02d V%d %lu", bk.level, vidas, bk.score);
      snprintf(der, sizeof(der), "%s KH/s", hashStr);
      if (strcmp(izq, lastIzq) != 0 || strcmp(der, lastDer) != 0)
      {
        brkDrawHud(izq, der);
        strcpy(lastIzq, izq);
        strcpy(lastDer, der);
      }
    }
    webAtender();
    delay(10);
  }

  pongLeds(false); // por si salimos con los LEDs encendidos
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: AJEDREZ CPU VS CPU - Pantalla para ESP32_2432S028R (Pant. Auto)
 *   ----------------------------------------------------------------------------
 *
 *   Dos CPUs juegan al ajedrez de verdad en la pantalla del minero, con todas las reglas: enroque corto y
 *   largo, captura al paso, coronación, jaque, jaque mate, tablas por ahogado, por repetición (3 veces),
 *   por la regla de los 50 movimientos y por falta de material. Nada de partidas guionizadas, cada jugada
 *   sale de una búsqueda (alfa-beta con tabla de transposición, jugada nula, reducciones, evaluación con
 *   peones pasados, movilidad y seguridad del rey; ~1800-1900 de Elo estimado) y entre jugadas parecidas sortea una, así que no
 *   se repite ninguna partida xD...
 *
 *   Arriba a la izquierda la hora y arriba a la derecha el hashrate, igual que en el Pong. Abajo el
 *   marcador: CPU-1 a la izquierda, CPU-2 a la derecha. Cuando acaba una partida el ganador suma 1 punto
 *   y el otro se queda como estaba (las tablas no puntúan, se cuentan en el numerito del centro).
 *   Cada partida se cambia de color, para que ninguna CPU tenga siempre las blancas.
 *
 *   Los paneles de los lados enseñan el color de cada CPU, quién está pensando, el balance de material y
 *   sus últimas jugadas en notación algebraica (C = caballo, A = alfil, T = torre, D = dama, R = rey).
 *   La última jugada y el rey en jaque se marcan en el tablero.
 *
 *   Para activarla solo hay que meter esp32_2432S028R_AjedrezScreen en el array
 *   esp32_2432S028RCyclicScreens[] y pegar este bloque antes de ese array (encima de analiCadaSegundo vale).
 *
 *   El motor (todo lo que hay entre ">>> MOTOR" y "<<< MOTOR") no toca la pantalla para nada, así que se
 *   puede probar en el PC aparte. Pasa el perft en 6 posiciones de referencia, que es la prueba de que las
 *   reglas están bien hechas.
 *
 ****************************************************************************************************************/

// >>> MOTOR
#define CH_P 1
#define CH_N 2
#define CH_B 3
#define CH_R 4
#define CH_Q 5
#define CH_K 6

#define CHF_CAP 1   // captura
#define CHF_EP 2    // captura al paso
#define CHF_ENR 4   // enroque
#define CHF_DOBLE 8 // peon que sale de dos en dos

#define CH_MAXMOV 96
#define CH_MAXPLY 14 // plies maximos de la busqueda (incluye la busqueda de capturas)
#define CH_MATE 30000
#define CH_INF 32000
#define CH_KI(s) ((s) == 1 ? 0 : 1)

#ifndef CH_TT_BITS
#define CH_TT_BITS 10 // tabla de transposicion: 2^10 entradas x 8 bytes = 8 KB (pon 11 para 16 KB, 12 para 32 KB)
#endif
#ifndef CH_TT_RESERVA
#define CH_TT_RESERVA 25000 // bytes de heap que deben quedar libres tras reservar la tabla (si no cabe, juega sin tabla)
#endif
#ifndef CH_CONTEMPT
#define CH_CONTEMPT 12 // centipeones: prefieren jugar a ganar antes que tablas si estan igualadas
#endif
#ifndef CH_CEDE
#define CH_CEDE() vTaskDelay(1) // cede CPU al minero cada cierto numero de nodos
#endif

struct ChMove
{
  int8_t from, to, promo;
  uint8_t flag;
};

struct ChUndo
{
  int8_t cap, ep;
  uint8_t castle, half;
  uint64_t key;
};

// Casillas 0..63: 0 = a8 (arriba izquierda) y 63 = h1. Blancas en positivo, negras en negativo
struct ChGame
{
  int8_t sq[64];
  int8_t side;    // 1 = mueven blancas, -1 = mueven negras
  uint8_t castle; // 1 = O-O blancas, 2 = O-O-O blancas, 4 = O-O negras, 8 = O-O-O negras
  int8_t ep;      // casilla "al paso" o -1
  uint8_t half;   // medios movimientos desde la ultima captura o peon (regla de los 50)
  int8_t kp[2];   // donde esta cada rey (0 = blanco, 1 = negro)
  uint64_t key;   // clave Zobrist de la posicion (se actualiza sola en chMake/chUnmake)
};

// ---- Zobrist y tablas de saltos del caballo ----
// RAM del motor: va en el HEAP y solo existe mientras estas en la pantalla de ajedrez (chMemAlloc / chMemLibera).
// Asi, en las demas pantallas el ajedrez no ocupa nada (~22 KB menos de RAM fija que antes).
struct ChMem
{
  uint64_t Z[13][64], Zs, Zc[16], Ze[8];
  int8_t Kn[64][9]; // destinos del caballo desde cada casilla, terminado en -1
  ChMove buf[CH_MAXPLY + 1][CH_MAXMOV];
  int16_t sc[CH_MAXPLY + 1][CH_MAXMOV];
  uint16_t kill[CH_MAXPLY + 1][2]; // jugadas "asesinas"
  int16_t hist[7][64];             // historial de jugadas tranquilas buenas
  uint64_t path[CH_MAXPLY + 2];    // claves de la rama actual (repeticiones)
};
static ChMem *chMem = NULL;
#define chZ (chMem->Z)
#define chZs (chMem->Zs)
#define chZc (chMem->Zc)
#define chZe (chMem->Ze)
#define chKn (chMem->Kn)
#define chBuf (chMem->buf)
#define chSc (chMem->sc)
#define chKill (chMem->kill)
#define chHist (chMem->hist)
#define chPath (chMem->path)
static bool chZok = false;

static uint64_t chSplit(uint64_t &x)
{
  x += 0x9E3779B97F4A7C15ULL;
  uint64_t z = x;
  z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
  z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
  return z ^ (z >> 31);
}

static void chZInit()
{
  if (chZok)
    return;
  uint64_t x = 0x4D38415853454E47ULL;
  for (int i = 0; i < 13; i++)
    for (int j = 0; j < 64; j++)
      chZ[i][j] = chSplit(x);
  chZs = chSplit(x);
  for (int i = 0; i < 16; i++)
    chZc[i] = chSplit(x);
  for (int i = 0; i < 8; i++)
    chZe[i] = chSplit(x);
  static const int8_t kn[8][2] = {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}};
  for (int i = 0; i < 64; i++)
  {
    int k = 0;
    for (int d = 0; d < 8; d++)
    {
      int r = (i >> 3) + kn[d][0], c = (i & 7) + kn[d][1];
      if (r >= 0 && r < 8 && c >= 0 && c < 8)
        chKn[i][k++] = r * 8 + c;
    }
    chKn[i][k] = -1;
  }
  chZok = true;
}

static uint64_t chKeyOf(const ChGame &g)
{
  uint64_t k = 0;
  for (int i = 0; i < 64; i++)
    if (g.sq[i])
      k ^= chZ[g.sq[i] + 6][i];
  if (g.side == -1)
    k ^= chZs;
  k ^= chZc[g.castle & 15];
  if (g.ep >= 0)
    k ^= chZe[g.ep & 7];
  return k;
}

static void chRecalcKey(ChGame &g)
{
  chZInit();
  g.key = chKeyOf(g);
}

static const int16_t chVal[7] = {0, 100, 320, 330, 500, 900, 0};

// Tablas de casillas (vista de las blancas, fila 0 = octava). 1..5 piezas, 6 rey medio juego, 7 rey final
static const int8_t chPst[8][64] = {
    {0},
    {0, 0, 0, 0, 0, 0, 0, 0, 50, 50, 50, 50, 50, 50, 50, 50, 10, 10, 20, 30, 30, 20, 10, 10, 5, 5, 10, 25, 25, 10, 5, 5, 0, 0, 0, 20, 20, 0, 0, 0, 5, -5, -10, 0, 0, -10, -5, 5, 5, 10, 10, -20, -20, 10, 10, 5, 0, 0, 0, 0, 0, 0, 0, 0},
    {-50, -40, -30, -30, -30, -30, -40, -50, -40, -20, 0, 0, 0, 0, -20, -40, -30, 0, 10, 15, 15, 10, 0, -30, -30, 5, 15, 20, 20, 15, 5, -30, -30, 0, 15, 20, 20, 15, 0, -30, -30, 5, 10, 15, 15, 10, 5, -30, -40, -20, 0, 5, 5, 0, -20, -40, -50, -40, -30, -30, -30, -30, -40, -50},
    {-20, -10, -10, -10, -10, -10, -10, -20, -10, 0, 0, 0, 0, 0, 0, -10, -10, 0, 5, 10, 10, 5, 0, -10, -10, 5, 5, 10, 10, 5, 5, -10, -10, 0, 10, 10, 10, 10, 0, -10, -10, 10, 10, 10, 10, 10, 10, -10, -10, 5, 0, 0, 0, 0, 5, -10, -20, -10, -10, -10, -10, -10, -10, -20},
    {0, 0, 0, 0, 0, 0, 0, 0, 5, 10, 10, 10, 10, 10, 10, 5, -5, 0, 0, 0, 0, 0, 0, -5, -5, 0, 0, 0, 0, 0, 0, -5, -5, 0, 0, 0, 0, 0, 0, -5, -5, 0, 0, 0, 0, 0, 0, -5, -5, 0, 0, 0, 0, 0, 0, -5, 0, 0, 0, 5, 5, 0, 0, 0},
    {-20, -10, -10, -5, -5, -10, -10, -20, -10, 0, 0, 0, 0, 0, 0, -10, -10, 0, 5, 5, 5, 5, 0, -10, -5, 0, 5, 5, 5, 5, 0, -5, 0, 0, 5, 5, 5, 5, 0, -5, -10, 5, 5, 5, 5, 5, 0, -10, -10, 0, 5, 0, 0, 0, 0, -10, -20, -10, -10, -5, -5, -10, -10, -20},
    {-30, -40, -40, -50, -50, -40, -40, -30, -30, -40, -40, -50, -50, -40, -40, -30, -30, -40, -40, -50, -50, -40, -40, -30, -30, -40, -40, -50, -50, -40, -40, -30, -20, -30, -30, -40, -40, -30, -30, -20, -10, -20, -20, -20, -20, -20, -20, -10, 20, 20, 0, 0, 0, 0, 20, 20, 20, 30, 10, 0, 0, 10, 30, 20},
    {-50, -40, -30, -20, -20, -30, -40, -50, -30, -20, -10, 0, 0, -10, -20, -30, -30, -10, 20, 30, 30, 20, -10, -30, -30, -10, 30, 40, 40, 30, -10, -30, -30, -10, 30, 40, 40, 30, -10, -30, -30, -10, 20, 30, 30, 20, -10, -30, -30, -30, 0, 0, 0, 0, -30, -30, -50, -30, -30, -30, -30, -30, -30, -50}};

// Si se mueve o se captura en estas casillas, se pierde el derecho a enrocar
static uint8_t chCastleMask(int i)
{
  switch (i)
  {
  case 60:
    return ~3;
  case 63:
    return ~1;
  case 56:
    return ~2;
  case 4:
    return ~12;
  case 7:
    return ~4;
  case 0:
    return ~8;
  }
  return 0xFF;
}

// Valores y tablas extra para el final de partida
static const int16_t chValEg[7] = {0, 120, 300, 320, 520, 950, 0};
static const int8_t chPstPEg[64] = {0, 0, 0, 0, 0, 0, 0, 0, 80, 80, 80, 80, 80, 80, 80, 80, 50, 50, 50, 50, 50, 50, 50, 50, 30, 30, 30, 30, 30, 30, 30, 30, 15, 15, 15, 15, 15, 15, 15, 15, 5, 5, 5, 5, 5, 5, 5, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
static const int16_t chPasMg[8] = {0, 2, 5, 10, 20, 40, 70, 0}; // peon pasado segun fila relativa
static const int16_t chPasEg[8] = {0, 8, 15, 30, 55, 90, 140, 0};

static void chInicio(ChGame &g)
{
  static const int8_t fila[8] = {CH_R, CH_N, CH_B, CH_Q, CH_K, CH_B, CH_N, CH_R};
  memset(g.sq, 0, 64);
  for (int c = 0; c < 8; c++)
  {
    g.sq[c] = -fila[c];
    g.sq[8 + c] = -CH_P;
    g.sq[48 + c] = CH_P;
    g.sq[56 + c] = fila[c];
  }
  g.side = 1;
  g.castle = 15;
  g.ep = -1;
  g.half = 0;
  g.kp[0] = 60;
  g.kp[1] = 4;
  chRecalcKey(g);
}

// true si la casilla idx esta atacada por el bando "por" (1 blancas, -1 negras)
static bool chAtacada(const ChGame &g, int idx, int por)
{
  static const int8_t kn[8][2] = {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}};
  static const int8_t dg[4][2] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
  static const int8_t rt[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
  int r = idx >> 3, c = idx & 7;

  int pr = r + (por == 1 ? 1 : -1); // un peon blanco ataca hacia arriba, asi que esta una fila por debajo
  if (pr >= 0 && pr < 8)
  {
    if (c > 0 && g.sq[pr * 8 + c - 1] == por * CH_P)
      return true;
    if (c < 7 && g.sq[pr * 8 + c + 1] == por * CH_P)
      return true;
  }
  for (int k = 0; k < 8; k++)
  {
    int nr = r + kn[k][0], nc = c + kn[k][1];
    if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8 && g.sq[nr * 8 + nc] == por * CH_N)
      return true;
  }
  for (int dr = -1; dr <= 1; dr++)
    for (int dc = -1; dc <= 1; dc++)
    {
      if (!dr && !dc)
        continue;
      int nr = r + dr, nc = c + dc;
      if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8 && g.sq[nr * 8 + nc] == por * CH_K)
        return true;
    }
  for (int d = 0; d < 4; d++) // diagonales: alfil o dama
  {
    int nr = r + dg[d][0], nc = c + dg[d][1];
    while (nr >= 0 && nr < 8 && nc >= 0 && nc < 8)
    {
      int p = g.sq[nr * 8 + nc];
      if (p)
      {
        if (p == por * CH_B || p == por * CH_Q)
          return true;
        break;
      }
      nr += dg[d][0];
      nc += dg[d][1];
    }
  }
  for (int d = 0; d < 4; d++) // rectas: torre o dama
  {
    int nr = r + rt[d][0], nc = c + rt[d][1];
    while (nr >= 0 && nr < 8 && nc >= 0 && nc < 8)
    {
      int p = g.sq[nr * 8 + nc];
      if (p)
      {
        if (p == por * CH_R || p == por * CH_Q)
          return true;
        break;
      }
      nr += rt[d][0];
      nc += rt[d][1];
    }
  }
  return false;
}

static inline void chAdd(ChMove *l, int &n, int f, int t, int promo, int flag)
{
  if (n < CH_MAXMOV)
  {
    l[n].from = f;
    l[n].to = t;
    l[n].promo = promo;
    l[n].flag = flag;
    n++;
  }
}

static void chPromos(ChMove *l, int &n, int f, int t, int flag, bool soloCap)
{
  static const int8_t pz[4] = {CH_Q, CH_N, CH_R, CH_B};
  for (int k = 0; k < (soloCap ? 1 : 4); k++)
    chAdd(l, n, f, t, pz[k], flag);
}

// Movimientos pseudo-legales (aun puede quedar el rey en jaque). soloCap = solo capturas y coronaciones
static int chGen(const ChGame &g, ChMove *l, bool soloCap)
{
  static const int8_t kn[8][2] = {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}};
  static const int8_t kg[8][2] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};
  static const int8_t sl[8][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1}}; // 0..3 recto, 4..7 diagonal
  int n = 0;
  const int s = g.side;

  for (int i = 0; i < 64; i++)
  {
    int p = g.sq[i] * s;
    if (p <= 0)
      continue;
    int r = i >> 3, c = i & 7;

    if (p == CH_P)
    {
      int dr = (s == 1) ? -1 : 1;
      int r1 = r + dr;
      int promoRow = (s == 1) ? 0 : 7;
      int startRow = (s == 1) ? 6 : 1;
      for (int dc = -1; dc <= 1; dc += 2)
      {
        int c1 = c + dc;
        if (c1 < 0 || c1 > 7)
          continue;
        int to = r1 * 8 + c1;
        if (g.sq[to] * s < 0)
        {
          if (r1 == promoRow)
            chPromos(l, n, i, to, CHF_CAP, soloCap);
          else
            chAdd(l, n, i, to, 0, CHF_CAP);
        }
        else if (to == g.ep)
          chAdd(l, n, i, to, 0, CHF_CAP | CHF_EP);
      }
      int to = r1 * 8 + c;
      if (g.sq[to] == 0)
      {
        if (r1 == promoRow)
          chPromos(l, n, i, to, 0, soloCap);
        else if (!soloCap)
        {
          chAdd(l, n, i, to, 0, 0);
          if (r == startRow && g.sq[to + dr * 8] == 0)
            chAdd(l, n, i, to + dr * 8, 0, CHF_DOBLE);
        }
      }
    }
    else if (p == CH_N || p == CH_K)
    {
      const int8_t (*d)[2] = (p == CH_N) ? kn : kg;
      for (int k = 0; k < 8; k++)
      {
        int nr = r + d[k][0], nc = c + d[k][1];
        if (nr < 0 || nr > 7 || nc < 0 || nc > 7)
          continue;
        int to = nr * 8 + nc;
        int t = g.sq[to] * s;
        if (t > 0)
          continue;
        if (t < 0)
          chAdd(l, n, i, to, 0, CHF_CAP);
        else if (!soloCap)
          chAdd(l, n, i, to, 0, 0);
      }
      if (p == CH_K && !soloCap)
      {
        // enroques: casillas libres y que el rey no salga, pase ni caiga en jaque
        if (s == 1 && i == 60)
        {
          if ((g.castle & 1) && !g.sq[61] && !g.sq[62] && g.sq[63] == CH_R &&
              !chAtacada(g, 60, -1) && !chAtacada(g, 61, -1) && !chAtacada(g, 62, -1))
            chAdd(l, n, 60, 62, 0, CHF_ENR);
          if ((g.castle & 2) && !g.sq[59] && !g.sq[58] && !g.sq[57] && g.sq[56] == CH_R &&
              !chAtacada(g, 60, -1) && !chAtacada(g, 59, -1) && !chAtacada(g, 58, -1))
            chAdd(l, n, 60, 58, 0, CHF_ENR);
        }
        else if (s == -1 && i == 4)
        {
          if ((g.castle & 4) && !g.sq[5] && !g.sq[6] && g.sq[7] == -CH_R &&
              !chAtacada(g, 4, 1) && !chAtacada(g, 5, 1) && !chAtacada(g, 6, 1))
            chAdd(l, n, 4, 6, 0, CHF_ENR);
          if ((g.castle & 8) && !g.sq[3] && !g.sq[2] && !g.sq[1] && g.sq[0] == -CH_R &&
              !chAtacada(g, 4, 1) && !chAtacada(g, 3, 1) && !chAtacada(g, 2, 1))
            chAdd(l, n, 4, 2, 0, CHF_ENR);
        }
      }
    }
    else // alfil, torre, dama
    {
      int d0 = (p == CH_B) ? 4 : 0;
      int d1 = (p == CH_R) ? 4 : 8;
      for (int k = d0; k < d1; k++)
      {
        int nr = r + sl[k][0], nc = c + sl[k][1];
        while (nr >= 0 && nr < 8 && nc >= 0 && nc < 8)
        {
          int to = nr * 8 + nc;
          int t = g.sq[to] * s;
          if (t > 0)
            break;
          if (t < 0)
          {
            chAdd(l, n, i, to, 0, CHF_CAP);
            break;
          }
          if (!soloCap)
            chAdd(l, n, i, to, 0, 0);
          nr += sl[k][0];
          nc += sl[k][1];
        }
      }
    }
  }
  return n;
}

static void chMake(ChGame &g, const ChMove &m, ChUndo &u)
{
  const int s = g.side;
  int p = g.sq[m.from];
  u.cap = g.sq[m.to];
  u.castle = g.castle;
  u.ep = g.ep;
  u.half = g.half;
  u.key = g.key;
  uint64_t k = g.key ^ chZ[p + 6][m.from];
  if (u.cap)
    k ^= chZ[u.cap + 6][m.to];

  g.sq[m.from] = 0;
  if (m.flag & CHF_EP)
  {
    int idx = m.to + (s == 1 ? 8 : -8); // el peon capturado esta detras de la casilla de destino
    u.cap = g.sq[idx];
    k ^= chZ[u.cap + 6][idx];
    g.sq[idx] = 0;
  }
  int np = m.promo ? s * m.promo : p;
  g.sq[m.to] = np;
  k ^= chZ[np + 6][m.to];
  if (m.flag & CHF_ENR)
  {
    int rf, rt;
    if (m.to > m.from)
    {
      rf = m.from + 3;
      rt = m.from + 1;
    }
    else
    {
      rf = m.from - 4;
      rt = m.from - 1;
    }
    int rook = g.sq[rf];
    g.sq[rt] = rook;
    g.sq[rf] = 0;
    k ^= chZ[rook + 6][rf] ^ chZ[rook + 6][rt];
  }
  k ^= chZc[g.castle & 15];
  g.castle &= chCastleMask(m.from) & chCastleMask(m.to);
  k ^= chZc[g.castle & 15];
  if (g.ep >= 0)
    k ^= chZe[g.ep & 7];
  g.ep = (m.flag & CHF_DOBLE) ? (m.from + m.to) / 2 : -1;
  if (g.ep >= 0)
    k ^= chZe[g.ep & 7];
  if (p * s == CH_K)
    g.kp[CH_KI(s)] = m.to;
  g.half = ((p * s == CH_P) || (m.flag & CHF_CAP)) ? 0 : (g.half < 250 ? g.half + 1 : 250);
  g.side = -s;
  g.key = k ^ chZs;
}

static void chUnmake(ChGame &g, const ChMove &m, const ChUndo &u)
{
  g.side = -g.side;
  const int s = g.side;
  int p = m.promo ? s * CH_P : g.sq[m.to];
  g.sq[m.from] = p;
  if (m.flag & CHF_EP)
  {
    g.sq[m.to] = 0;
    g.sq[m.to + (s == 1 ? 8 : -8)] = u.cap;
  }
  else
    g.sq[m.to] = u.cap;
  if (m.flag & CHF_ENR)
  {
    if (m.to > m.from)
    {
      g.sq[m.from + 3] = g.sq[m.from + 1];
      g.sq[m.from + 1] = 0;
    }
    else
    {
      g.sq[m.from - 4] = g.sq[m.from - 1];
      g.sq[m.from - 1] = 0;
    }
  }
  g.castle = u.castle;
  g.ep = u.ep;
  g.half = u.half;
  g.key = u.key;
  if (p * s == CH_K)
    g.kp[CH_KI(s)] = m.from;
}

// Jugada nula (pasar turno) para la poda del mismo nombre
static void chMakeNull(ChGame &g, ChUndo &u)
{
  u.ep = g.ep;
  u.key = g.key;
  if (g.ep >= 0)
    g.key ^= chZe[g.ep & 7];
  g.ep = -1;
  g.key ^= chZs;
  g.side = -g.side;
}

static void chUnmakeNull(ChGame &g, const ChUndo &u)
{
  g.side = -g.side;
  g.ep = u.ep;
  g.key = u.key;
}

static inline bool chReyEnJaque(const ChGame &g, int bando)
{
  return chAtacada(g, g.kp[CH_KI(bando)], -bando);
}

// Rellena l con los movimientos legales y devuelve cuantos hay
static int chLegales(ChGame &g, ChMove *l)
{
  ChMove tmp[CH_MAXMOV];
  int n = chGen(g, tmp, false), k = 0;
  const int s = g.side;
  for (int i = 0; i < n; i++)
  {
    ChUndo u;
    chMake(g, tmp[i], u);
    bool ok = !chReyEnJaque(g, s);
    chUnmake(g, tmp[i], u);
    if (ok)
      l[k++] = tmp[i];
  }
  return k;
}

// Casillas a las que llega una pieza deslizante por una direccion (propias no, capturas si)
static inline int chRayo(const ChGame &g, int i, int dr, int dc, int col)
{
  int r = (i >> 3) + dr, c = (i & 7) + dc, n = 0;
  while (r >= 0 && r < 8 && c >= 0 && c < 8)
  {
    int p = g.sq[r * 8 + c];
    if (p == 0)
      n++;
    else
    {
      if ((p > 0) != (col == 0))
        n++;
      break;
    }
    r += dr;
    c += dc;
  }
  return n;
}

// Evaluacion en centipeones desde el punto de vista de quien mueve.
// Material + casillas + movilidad + estructura de peones (doblados, aislados, pasados) + torres en columnas
// abiertas y en septima + pareja de alfiles + seguridad del rey (escudo de peones) + final de partida
// (mezcla suave entre medio juego y final segun el material que queda) + mates con rey y torre/dama.
static int chEval(const ChGame &g)
{
  int mg[2] = {0, 0}, eg[2] = {0, 0}, mat[2] = {0, 0}, npm[2] = {0, 0}, nb[2] = {0, 0};
  int fase = 0, peones = 0;
  int8_t pf[2][8], minR[2][8], maxR[2][8];
  for (int c = 0; c < 8; c++)
  {
    pf[0][c] = pf[1][c] = 0;
    minR[0][c] = minR[1][c] = 8;
    maxR[0][c] = maxR[1][c] = -1;
  }
  for (int i = 0; i < 64; i++)
  {
    int v = g.sq[i];
    if (v == CH_P || v == -CH_P)
    {
      int col = v > 0 ? 0 : 1, f = i & 7, r = i >> 3;
      pf[col][f]++;
      peones++;
      if (r < minR[col][f])
        minR[col][f] = r;
      if (r > maxR[col][f])
        maxR[col][f] = r;
    }
  }

  static const int8_t dg[4][2] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
  static const int8_t rt[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
  for (int i = 0; i < 64; i++)
  {
    int v = g.sq[i];
    if (!v)
      continue;
    int t = v < 0 ? -v : v;
    if (t == CH_K)
      continue;
    int col = v > 0 ? 0 : 1;
    int si = col ? (i ^ 56) : i;
    int f = i & 7, r = i >> 3;
    mat[col] += chVal[t];
    mg[col] += chVal[t] + chPst[t][si];
    eg[col] += chValEg[t] + (t == CH_P ? chPstPEg[si] : chPst[t][si]);
    if (t == CH_P)
    {
      int rel = col == 0 ? 7 - r : r;
      if ((f == 0 || !pf[col][f - 1]) && (f == 7 || !pf[col][f + 1]))
      {
        mg[col] -= 12;
        eg[col] -= 18;
      }
      bool pasado = true;
      for (int ff = f - 1; ff <= f + 1 && pasado; ff++)
      {
        if (ff < 0 || ff > 7)
          continue;
        if (col == 0 ? (minR[1][ff] < r) : (maxR[0][ff] > r))
          pasado = false;
      }
      if (pasado)
      {
        mg[col] += chPasMg[rel];
        eg[col] += chPasEg[rel];
      }
      continue;
    }
    npm[col] += chVal[t];
    if (t == CH_N)
    {
      fase += 1;
      int n = 0;
      for (const int8_t *q = chKn[i]; *q >= 0; q++)
      {
        int p = g.sq[*q];
        if (p == 0 || (p > 0) != (col == 0))
          n++;
      }
      mg[col] += 4 * (n - 4);
      eg[col] += 4 * (n - 4);
    }
    else if (t == CH_B)
    {
      fase += 1;
      nb[col]++;
      int n = 0;
      for (int d = 0; d < 4; d++)
        n += chRayo(g, i, dg[d][0], dg[d][1], col);
      mg[col] += 4 * (n - 6);
      eg[col] += 5 * (n - 6);
    }
    else if (t == CH_R)
    {
      fase += 2;
      int n = 0;
      for (int d = 0; d < 4; d++)
        n += chRayo(g, i, rt[d][0], rt[d][1], col);
      mg[col] += 2 * (n - 7);
      eg[col] += 4 * (n - 7);
      if (!pf[col][f])
      {
        if (!pf[1 - col][f])
        {
          mg[col] += 20;
          eg[col] += 10;
        }
        else
        {
          mg[col] += 10;
          eg[col] += 5;
        }
      }
      if (col == 0 ? r == 1 : r == 6)
      {
        mg[col] += 10;
        eg[col] += 20;
      }
    }
    else // dama
    {
      fase += 4;
      int n = 0;
      for (int d = 0; d < 4; d++)
        n += chRayo(g, i, dg[d][0], dg[d][1], col) + chRayo(g, i, rt[d][0], rt[d][1], col);
      mg[col] += 1 * (n - 14);
      eg[col] += 2 * (n - 14);
    }
  }
  if (peones == 0 && npm[0] <= 330 && npm[1] <= 330)
    return 0; // rey solo, rey y una pieza menor...: nadie puede ganar

  for (int col = 0; col < 2; col++)
  {
    for (int f = 0; f < 8; f++)
      if (pf[col][f] > 1)
      {
        mg[col] -= (pf[col][f] - 1) * 10;
        eg[col] -= (pf[col][f] - 1) * 18;
      }
    if (nb[col] >= 2)
    {
      mg[col] += 30;
      eg[col] += 45;
    }
    int k = g.kp[col], kr = k >> 3, kc = k & 7;
    if ((col == 0 ? 7 - kr : kr) <= 1) // rey en sus dos primeras filas: contar el escudo de peones
    {
      int dir = col == 0 ? -1 : 1, files = 0, found = 0;
      for (int ff = kc - 1; ff <= kc + 1; ff++)
      {
        if (ff < 0 || ff > 7)
          continue;
        files++;
        for (int d = 1; d <= 2; d++)
        {
          int rr = kr + dir * d;
          if (rr < 0 || rr > 7)
            break;
          if (g.sq[rr * 8 + ff] == (col == 0 ? CH_P : -CH_P))
          {
            found++;
            break;
          }
        }
      }
      mg[col] -= (files - found) * 12;
      if (!pf[col][kc])
        mg[col] -= 10;
    }
    int ks = col ? (g.kp[col] ^ 56) : g.kp[col];
    mg[col] += chPst[6][ks];
    eg[col] += chPst[7][ks];
  }
  if (fase > 24)
    fase = 24;
  int score = ((mg[0] - mg[1]) * fase + (eg[0] - eg[1]) * (24 - fase)) / 24;

  // Final con ventaja clara: empujar al rey contrario a una esquina y acercar el nuestro (si no, no sabe dar mate)
  int dif = mat[0] - mat[1];
  if (npm[0] + npm[1] <= 2600 && (dif >= 250 || dif <= -250))
  {
    int w = dif > 0 ? 0 : 1;
    int lk = g.kp[1 - w], wk = g.kp[w];
    int lr = lk >> 3, lc = lk & 7;
    int cd = (lr < 4 ? 3 - lr : lr - 4) + (lc < 4 ? 3 - lc : lc - 4);
    int dr = (lk >> 3) - (wk >> 3), dc = (lk & 7) - (wk & 7);
    int dist = (dr < 0 ? -dr : dr) + (dc < 0 ? -dc : dc);
    int b = cd * 10 + (14 - dist) * 4;
    score += (w == 0) ? b : -b;
  }
  return score * g.side + 8; // +8 por tener el turno
}

static uint32_t chNodes;
static uint32_t chDeadline;
static bool chAbort;
static const uint32_t *chHistG; // posiciones ya jugadas en la partida
static int chNHistG;

// Tabla de transposicion: recuerda lo ya calculado de cada posicion (8 bytes por entrada)
struct ChTT
{
  uint16_t k;  // 16 bits altos de la clave
  uint16_t mv; // mejor jugada empaquetada
  int16_t sc;
  int8_t d;
  uint8_t fg; // bits 0-1: 1 exacto, 2 cota inferior, 3 cota superior; bits 2-7: generacion
};
static ChTT *chTT = NULL;
static uint32_t chTTmask = 0;
static uint8_t chGen8 = 0;
static bool chTTtry = false;

static void chTTInit()
{
  if (chTTtry)
    return;
  chTTtry = true;
  size_t sz = sizeof(ChTT) * ((size_t)1 << CH_TT_BITS);
  if ((size_t)ESP.getMaxAllocHeap() >= sz && (size_t)ESP.getFreeHeap() >= sz + CH_TT_RESERVA)
  {
    chTT = (ChTT *)malloc(sz);
    if (chTT)
    {
      memset(chTT, 0, sz);
      chTTmask = ((uint32_t)1 << CH_TT_BITS) - 1;
    }
  }
}

// Reserva / libera toda la RAM del motor (llamar al entrar y al salir de la pantalla)
static bool chMemAlloc()
{
  if (chMem)
    return true;
  liberaPantallasMem();
  chMem = (ChMem *)calloc(1, sizeof(ChMem));
  chZok = false; // se recalculan las tablas (semilla fija: mismas claves siempre)
  return chMem != NULL;
}

static void chMemLibera()
{
  if (chTT)
  {
    free(chTT);
    chTT = NULL;
    chTTmask = 0;
  }
  chTTtry = false;
  if (chMem)
  {
    free(chMem);
    chMem = NULL;
  }
  chZok = false;
}

// Llamar al empezar cada partida
static void chNuevoJuego()
{
  chZInit();
  chTTInit();
  if (chTT)
    memset(chTT, 0, sizeof(ChTT) * ((size_t)1 << CH_TT_BITS));
  memset(chKill, 0, sizeof(chKill));
  memset(chHist, 0, sizeof(chHist));
  chGen8 = 0;
}

static inline uint16_t chPack(const ChMove &m) { return (uint16_t)(m.from | (m.to << 6) | (m.promo << 12)); }

static const int16_t chFutM[3] = {0, 140, 280};

// Ordena: jugada de la tabla, capturas buenas (victima valiosa, atacante barato), coronaciones, asesinas, historial
static void chPuntua(const ChGame &g, const ChMove *mv, int16_t *sc, int n, int ply, uint16_t ttMove)
{
  for (int i = 0; i < n; i++)
  {
    uint16_t pk = chPack(mv[i]);
    int v;
    int at = g.sq[mv[i].from] < 0 ? -g.sq[mv[i].from] : g.sq[mv[i].from];
    if (pk == ttMove)
      v = 32000;
    else if (mv[i].flag & CHF_CAP)
    {
      int cap = (mv[i].flag & CHF_EP) ? CH_P : (g.sq[mv[i].to] < 0 ? -g.sq[mv[i].to] : g.sq[mv[i].to]);
      v = 20000 + chVal[cap] * 10 - chVal[at] + 100;
      if (mv[i].promo == CH_Q)
        v += 8000;
    }
    else if (mv[i].promo)
      v = (mv[i].promo == CH_Q) ? 28000 : 100;
    else if (pk == chKill[ply][0])
      v = 15000;
    else if (pk == chKill[ply][1])
      v = 14500;
    else
      v = chHist[at][mv[i].to];
    sc[i] = (int16_t)(v > 31999 ? 31999 : v);
  }
}

static inline int chSiguiente(ChMove *mv, int16_t *sc, int n, int desde)
{
  int b = desde;
  for (int j = desde + 1; j < n; j++)
    if (sc[j] > sc[b])
      b = j;
  if (b != desde)
  {
    ChMove t = mv[b];
    mv[b] = mv[desde];
    mv[desde] = t;
    int16_t ts = sc[b];
    sc[b] = sc[desde];
    sc[desde] = ts;
  }
  return desde;
}

static inline bool chHayPiezas(const ChGame &g, int s)
{
  for (int i = 0; i < 64; i++)
  {
    int p = g.sq[i] * s;
    if (p >= CH_N && p <= CH_Q)
      return true;
  }
  return false;
}

// Busqueda de capturas: sigue hasta que la posicion se calma, para no evaluar en medio de un cambio de piezas
static int chQ(ChGame &g, int alpha, int beta, int ply)
{
  if ((++chNodes & 255) == 0)
  {
    if ((int32_t)(millis() - chDeadline) > 0)
      chAbort = true;
    if ((chNodes & 2047) == 0)
      CH_CEDE();
  }
  if (chAbort)
    return 0;
  int stand = chEval(g);
  if (ply >= CH_MAXPLY - 1)
    return stand;
  if (stand >= beta)
    return stand;
  if (stand > alpha)
    alpha = stand;
  ChMove *mv = chBuf[ply];
  int16_t *sc = chSc[ply];
  int n = chGen(g, mv, true);
  chPuntua(g, mv, sc, n, ply, 0);
  const int s = g.side;
  int best = stand;
  for (int i = 0; i < n; i++)
  {
    chSiguiente(mv, sc, n, i);
    if (!mv[i].promo) // poda delta: ni capturando esa pieza se llega a alpha
    {
      int cap = (mv[i].flag & CHF_EP) ? CH_P : (g.sq[mv[i].to] < 0 ? -g.sq[mv[i].to] : g.sq[mv[i].to]);
      if (stand + chVal[cap] + 200 < alpha)
        continue;
    }
    ChUndo u;
    chMake(g, mv[i], u);
    if (chReyEnJaque(g, s))
    {
      chUnmake(g, mv[i], u);
      continue;
    }
    int v = -chQ(g, -beta, -alpha, ply + 1);
    chUnmake(g, mv[i], u);
    if (chAbort)
      return 0;
    if (v > best)
    {
      best = v;
      if (v > alpha)
      {
        alpha = v;
        if (alpha >= beta)
          break;
      }
    }
  }
  return best;
}

// Busqueda principal: negamax con poda alfa-beta, variante principal (PVS), tabla de transposicion, jugada nula,
// reducciones de jugadas tardias (LMR), poda por futilidad, extension por jaque, asesinas e historial.
static int chNeg(ChGame &g, int depth, int alpha, int beta, int ply, bool nulaOK)
{
  if ((++chNodes & 255) == 0)
  {
    if ((int32_t)(millis() - chDeadline) > 0)
      chAbort = true;
    if ((chNodes & 2047) == 0)
      CH_CEDE();
  }
  if (chAbort)
    return 0;
  const int s = g.side;
  const bool pv = (beta - alpha) > 1;
  chPath[ply] = g.key;

  if (ply > 0)
  {
    if (g.half >= 100)
      return (ply & 1) ? CH_CONTEMPT : -CH_CONTEMPT;
    if (g.half >= 4) // repeticion: dentro de la busqueda o con posiciones ya jugadas en la partida
    {
      for (int j = ply - 2; j >= 0 && (ply - j) <= g.half; j -= 2)
        if (chPath[j] == g.key)
          return (ply & 1) ? CH_CONTEMPT : -CH_CONTEMPT;
      uint32_t fk = (uint32_t)(g.key ^ (g.key >> 32));
      for (int j = (ply & 1); j < chNHistG && ply + j <= g.half; j += 2)
        if (chHistG[chNHistG - 1 - j] == fk)
          return (ply & 1) ? CH_CONTEMPT : -CH_CONTEMPT;
    }
  }

  const bool jaque = chReyEnJaque(g, s);
  if (jaque && ply < CH_MAXPLY - 4)
    depth++;
  if (depth <= 0 || ply >= CH_MAXPLY - 1)
    return chQ(g, alpha, beta, ply);

  uint16_t ttMove = 0;
  if (chTT)
  {
    const ChTT *e = &chTT[(uint32_t)g.key & chTTmask];
    if (e->k == (uint16_t)(g.key >> 48))
    {
      ttMove = e->mv;
      if (!pv && e->d >= depth)
      {
        int v = e->sc;
        if (v > CH_MATE - 200)
          v -= ply;
        else if (v < -(CH_MATE - 200))
          v += ply;
        int f = e->fg & 3;
        if (f == 1 || (f == 2 && v >= beta) || (f == 3 && v <= alpha))
          return v;
      }
    }
  }

  int se = 0;
  if (!pv && !jaque)
  {
    se = chEval(g);
    if (depth <= 3 && se - 110 * depth >= beta && beta > -(CH_MATE - 200) && beta < CH_MATE - 200)
      return se; // tan por encima de beta que no hace falta mirar
    if (nulaOK && depth >= 3 && se >= beta && chHayPiezas(g, s))
    {
      ChUndo nu;
      chMakeNull(g, nu);
      int v = -chNeg(g, depth - 3 - (depth >= 6 ? 1 : 0), -beta, -beta + 1, ply + 1, false);
      chUnmakeNull(g, nu);
      if (chAbort)
        return 0;
      if (v >= beta)
        return v >= CH_MATE - 200 ? beta : v;
    }
  }

  ChMove *mv = chBuf[ply];
  int16_t *sc = chSc[ply];
  int n = chGen(g, mv, false);
  chPuntua(g, mv, sc, n, ply, ttMove);
  const int alpha0 = alpha;
  int best = -CH_INF, legal = 0;
  uint16_t bestMv = 0;
  for (int i = 0; i < n; i++)
  {
    chSiguiente(mv, sc, n, i);
    const ChMove m = mv[i];
    const bool tranquila = !(m.flag & CHF_CAP) && !m.promo;
    ChUndo u;
    chMake(g, m, u);
    if (chReyEnJaque(g, s))
    {
      chUnmake(g, m, u);
      continue;
    }
    legal++;
    int nd = depth - 1;
    if (legal > 1 && tranquila && !jaque)
    {
      if (!pv && depth <= 2 && se + chFutM[depth] <= alpha && alpha > -(CH_MATE - 200) && !chReyEnJaque(g, g.side))
      {
        chUnmake(g, m, u); // futilidad: una jugada tranquila no va a levantar la posicion hasta alpha
        continue;
      }
    }
    int v;
    if (legal == 1)
      v = -chNeg(g, nd, -beta, -alpha, ply + 1, true);
    else
    {
      int red = 0;
      if (depth >= 3 && tranquila && !jaque && legal >= 4 && chPack(m) != chKill[ply][0] && chPack(m) != chKill[ply][1])
      {
        red = 1;
        if (depth >= 6 && legal >= 9)
          red = 2;
        if (chReyEnJaque(g, g.side))
          red = 0;
      }
      v = -chNeg(g, nd - red, -alpha - 1, -alpha, ply + 1, true);
      if (v > alpha && red)
        v = -chNeg(g, nd, -alpha - 1, -alpha, ply + 1, true);
      if (v > alpha && v < beta)
        v = -chNeg(g, nd, -beta, -alpha, ply + 1, true);
    }
    chUnmake(g, m, u);
    if (chAbort)
      return 0;
    if (v > best)
    {
      best = v;
      bestMv = chPack(m);
      if (v > alpha)
      {
        alpha = v;
        if (alpha >= beta)
        {
          if (tranquila)
          {
            uint16_t pk = chPack(m);
            if (chKill[ply][0] != pk)
            {
              chKill[ply][1] = chKill[ply][0];
              chKill[ply][0] = pk;
            }
            int at = g.sq[m.from] < 0 ? -g.sq[m.from] : g.sq[m.from];
            int h = chHist[at][m.to] + depth * depth;
            if (h > 12000)
            {
              for (int a = 0; a < 7; a++)
                for (int b = 0; b < 64; b++)
                  chHist[a][b] >>= 1;
              h >>= 1;
            }
            chHist[at][m.to] = (int16_t)h;
          }
          break;
        }
      }
    }
  }
  if (!legal)
    return jaque ? -CH_MATE + ply : 0; // mate (cuanto mas cerca mejor) o ahogado

  if (chTT)
  {
    ChTT *e = &chTT[(uint32_t)g.key & chTTmask];
    uint16_t chk = (uint16_t)(g.key >> 48);
    if (e->k != chk || e->d <= depth || (e->fg >> 2) != chGen8)
    {
      int v = best;
      if (v > CH_MATE - 200)
        v += ply;
      else if (v < -(CH_MATE - 200))
        v -= ply;
      e->k = chk;
      e->mv = bestMv;
      e->sc = (int16_t)v;
      e->d = (int8_t)depth;
      e->fg = (uint8_t)((best <= alpha0 ? 3 : (best >= beta ? 2 : 1)) | (chGen8 << 2));
    }
  }
  return best;
}

// Clave de 32 bits de la posicion (para el historial de repeticiones de la partida)
static uint32_t chClave(const ChGame &g)
{
  return (uint32_t)(g.key ^ (g.key >> 32));
}

// Elige jugada: profundizacion iterativa con limite de tiempo. Entre las jugadas casi igual de buenas
// sortea una (mas margen en la apertura, casi nada en el final), asi no juegan siempre la misma partida.
static bool chElegir(ChGame &g, ChMove &out, int profMax, uint32_t ms, const uint32_t *hist, int nHist)
{
  ChMove root[CH_MAXMOV];
  int16_t rs[CH_MAXMOV], cur[CH_MAXMOV];
  chZInit();
  chTTInit();
  int n = chLegales(g, root);
  if (n == 0)
    return false;
  out = root[esp_random() % n];
  if (n == 1)
    return true;

  int piezas = 0;
  for (int i = 0; i < 64; i++)
    if (g.sq[i])
      piezas++;
#ifndef CH_M1
#define CH_M1 20 // margen (cp) para sortear entre jugadas casi iguales: apertura
#define CH_M2 12
#define CH_M3 6
#define CH_M4 3 // final
#endif
  const int margen = piezas >= 30 ? CH_M1 : (piezas >= 26 ? CH_M2 : (piezas >= 20 ? CH_M3 : CH_M4));

  chHistG = hist;
  chNHistG = nHist;
  chPath[0] = g.key;
  chGen8 = (chGen8 + 1) & 63;
  memset(chKill, 0, sizeof(chKill));
  for (int a = 0; a < 7; a++)
    for (int b = 0; b < 64; b++)
      chHist[a][b] >>= 1;

  const uint32_t t0 = millis();
  chAbort = false;
  chNodes = 0;
  chPuntua(g, root, rs, n, 0, 0);

  for (int d = 1; d <= profMax; d++)
  {
    chDeadline = (d == 1) ? t0 + 600000u : t0 + ms; // la primera vuelta siempre se completa
    for (int i = 1; i < n; i++)                     // la mejor de la vuelta anterior, primero
    {
      ChMove m = root[i];
      int16_t v = rs[i];
      int j = i - 1;
      while (j >= 0 && rs[j] < v)
      {
        root[j + 1] = root[j];
        rs[j + 1] = rs[j];
        j--;
      }
      root[j + 1] = m;
      rs[j + 1] = v;
    }
    int best = -CH_INF;
    bool completa = true;
    for (int i = 0; i < n; i++)
    {
      ChUndo u;
      chMake(g, root[i], u);
      int alpha = (best == -CH_INF) ? -CH_INF : best - margen;
      int v = -chNeg(g, d - 1, -CH_INF, -alpha, 1, true);
      chUnmake(g, root[i], u);
      if (chAbort)
      {
        completa = false;
        break;
      }
      cur[i] = (int16_t)v;
      if (v > best)
        best = v;
    }
    if (!completa)
      break;
    int cand[CH_MAXMOV], nc = 0;
    for (int i = 0; i < n; i++)
      if (cur[i] > best - margen)
        cand[nc++] = i;
    out = root[cand[esp_random() % nc]];
    Serial.printf("M8AX - Aj Prof=%d Nodos=%u T=%lu ms\n", d, (unsigned)chNodes, (unsigned long)(millis() - t0));
    for (int i = 0; i < n; i++)
      rs[i] = cur[i];
    if (best >= CH_MATE - 50 || best <= -CH_MATE + 50)
      break;
    if ((uint32_t)(millis() - t0) * 2 > ms) // ya gastado el 50 %: otra vuelta mas no cabe
      break;
  }
  return true;
}

// Notacion algebraica (Cf3, exd5, O-O, e8=D#...). Hay que llamarla ANTES de hacer la jugada
static void chSAN(ChGame &g, const ChMove &m, char *b)
{
  static const char letras[7] = {' ', 'P', 'C', 'A', 'T', 'D', 'R'};
  int s = g.side;
  int p = g.sq[m.from] * s;
  int k = 0;
  if (m.flag & CHF_ENR)
  {
    const char *t = (m.to > m.from) ? "O-O" : "O-O-O";
    while (*t)
      b[k++] = *t++;
  }
  else
  {
    if (p == CH_P)
    {
      if (m.flag & CHF_CAP)
      {
        b[k++] = 'a' + (m.from & 7);
        b[k++] = 'x';
      }
    }
    else
    {
      b[k++] = letras[p];
      ChMove l[CH_MAXMOV];
      int n = chLegales(g, l);
      bool otra = false, mismaCol = false, mismaFila = false;
      for (int i = 0; i < n; i++)
        if (l[i].to == m.to && l[i].from != m.from && g.sq[l[i].from] == g.sq[m.from])
        {
          otra = true;
          if ((l[i].from & 7) == (m.from & 7))
            mismaCol = true;
          if ((l[i].from >> 3) == (m.from >> 3))
            mismaFila = true;
        }
      if (otra)
      {
        if (!mismaCol)
          b[k++] = 'a' + (m.from & 7);
        else if (!mismaFila)
          b[k++] = '8' - (m.from >> 3);
        else
        {
          b[k++] = 'a' + (m.from & 7);
          b[k++] = '8' - (m.from >> 3);
        }
      }
      if (m.flag & CHF_CAP)
        b[k++] = 'x';
    }
    b[k++] = 'a' + (m.to & 7);
    b[k++] = '8' - (m.to >> 3);
    if (m.promo)
    {
      b[k++] = '=';
      b[k++] = letras[m.promo];
    }
  }
  ChUndo u;
  chMake(g, m, u);
  if (chReyEnJaque(g, g.side))
  {
    ChMove l[CH_MAXMOV];
    b[k++] = chLegales(g, l) ? '+' : '#';
  }
  chUnmake(g, m, u);
  b[k] = 0;
}

// Rey solo, rey y un caballo/alfil, o solo alfiles del mismo color: nadie puede dar mate
static bool chMaterialInsuf(const ChGame &g)
{
  int menores = 0, caballos = 0;
  bool claro = false, oscuro = false;
  for (int i = 0; i < 64; i++)
  {
    int p = g.sq[i] < 0 ? -g.sq[i] : g.sq[i];
    if (p == CH_P || p == CH_R || p == CH_Q)
      return false;
    if (p == CH_N)
    {
      menores++;
      caballos++;
    }
    if (p == CH_B)
    {
      menores++;
      if (((i >> 3) + (i & 7)) & 1)
        oscuro = true;
      else
        claro = true;
    }
  }
  if (menores <= 1)
    return true;
  return caballos == 0 && !(claro && oscuro);
}
// <<< MOTOR

// ---------------------------------------------------------------------------------------------------------
//  PANTALLA
// ---------------------------------------------------------------------------------------------------------

#define CH_BX 104         // x del tablero
#define CH_BY 34          // y del tablero (casillas de 14x14 -> 112 px)
#define CH_SQ 14          // lado de la casilla
#define CH_SLICE_MS 5000  // tandas de 5 s como el Pong, el táctil se atiende dentro
#define CH_PROF 10        // profundidad máxima de búsqueda (manda el tiempo)
#define CH_TIEMPO_MS 2000 // tiempo máximo que piensa cada CPU por jugada
#define CH_PAUSA_MS 650   // pausa entre jugadas para que dé tiempo a verlas
#define CH_FIN_MS 7000    // cuánto se queda el tablero final antes de empezar otra

#define CH_C_CLARA 0xF6D6
#define CH_C_OSCURA 0xB44C
#define CH_C_CLARA_HL 0xCE8D
#define CH_C_OSCURA_HL 0xACC7
#define CH_C_JAQUE 0xD9E7
#define CH_GRIS 0xBDF7
#define CH_VERDE 0x07E0
#define CH_ROJO 0xF800
#define CH_AMARILLO 0xFFE0

// Dibujo de las piezas en 12x12 (X = pieza). Se pintan con borde para que se vean sobre cualquier casilla
static const char *const CH_SPR[7][12] = {
    {""},
    {"............", ".....XX.....", "....XXXX....", "....XXXX....", ".....XX.....", "....XXXX....", ".....XX.....", ".....XX.....", "....XXXX....", "...XXXXXX...", "..XXXXXXXX..", "............"},
    {"...XX.......", "..XXXXX.....", ".XXXXXXX....", ".XXXXXXXX...", "XXX.XXXXX...", "XX..XXXXX...", ".....XXXX...", "....XXXXX...", "...XXXXXX...", "..XXXXXXXX..", ".XXXXXXXXXX.", "............"},
    {".....XX.....", "....XXXX....", "...XXX.XX...", "...XXXXXX...", "....XXXX....", ".....XX.....", "....XXXX....", ".....XX.....", "....XXXX....", "..XXXXXXXX..", ".XXXXXXXXXX.", "............"},
    {"............", "..XX.XX.XX..", "..XXXXXXXX..", "...XXXXXX...", "...XXXXXX...", "...XXXXXX...", "...XXXXXX...", "...XXXXXX...", "..XXXXXXXX..", "..XXXXXXXX..", ".XXXXXXXXXX.", "............"},
    {"X..X.XX.X..X", "XX.XXXXXX.XX", "XXXXXXXXXXXX", ".XXXXXXXXXX.", "..XXXXXXXX..", "...XXXXXX...", "...XXXXXX...", "....XXXX....", "...XXXXXX...", "..XXXXXXXX..", ".XXXXXXXXXX.", "............"},
    {".....XX.....", "....XXXX....", ".....XX.....", "..XX.XX.XX..", ".XXXXXXXXXX.", ".XXXXXXXXXX.", "..XXXXXXXX..", "...XXXXXX...", "...XXXXXX...", "..XXXXXXXX..", ".XXXXXXXXXX.", "............"}};

struct ChPartida
{
  bool init;
  ChGame g;
  uint32_t hist[104];
  int nHist;
  int full;          // número de jugada (1, 2, 3...)
  int8_t cpuBlancas; // 1 o 2: qué CPU lleva las blancas en esta partida
  int estado;        // 0 jugando, 1 mate, 2 ahogado, 3 repetición, 4 regla 50, 5 material, 6 límite
  int ganador;       // 0 nadie (tablas), 1 CPU-1, 2 CPU-2
  int score1, score2, tablas;
  bool hayUlt, enJaque;
  ChMove ult;
  int matDif; // material blancas - negras (en peones)
  unsigned long siguiente, finAt;
  char log[2][6][16];
  int16_t shown[64];
};
static ChPartida ch = {false};

static bool chM(int p, int x, int y)
{
  if (x < 0 || x > 11 || y < 0 || y > 11)
    return false;
  return CH_SPR[p][y][x] == 'X';
}

static void chPintaCasilla(int i, int pz, bool hl, bool jaque)
{
  uint16_t buf[CH_SQ * CH_SQ];
  int r = i >> 3, c = i & 7;
  uint16_t base = ((r + c) & 1) ? (hl ? CH_C_OSCURA_HL : CH_C_OSCURA) : (hl ? CH_C_CLARA_HL : CH_C_CLARA);
  if (jaque)
    base = CH_C_JAQUE;
  int t = pz < 0 ? -pz : pz;
  uint16_t relleno = pz > 0 ? 0xFFFF : 0x0000;
  uint16_t borde = pz > 0 ? 0x0000 : 0xFFFF;
  for (int y = 0; y < CH_SQ; y++)
    for (int x = 0; x < CH_SQ; x++)
    {
      uint16_t col = base;
      if (t)
      {
        if (chM(t, x - 1, y - 1))
          col = relleno;
        else if (chM(t, x - 2, y - 1) || chM(t, x, y - 1) || chM(t, x - 1, y - 2) || chM(t, x - 1, y))
          col = borde;
      }
      buf[y * CH_SQ + x] = col;
    }
  tft.startWrite();
  tft.setAddrWindow(CH_BX + c * CH_SQ, CH_BY + r * CH_SQ, CH_SQ, CH_SQ);
  tft.pushColors(buf, CH_SQ * CH_SQ, true);
  tft.endWrite();
}

// Solo repinta las casillas que han cambiado (sin parpadeo)
static void chPintaTablero(bool forzar)
{
  for (int i = 0; i < 64; i++)
  {
    int pz = ch.g.sq[i];
    bool hl = ch.hayUlt && (i == ch.ult.from || i == ch.ult.to);
    bool jaque = ch.enJaque && ch.estado != 2 && (pz == ((ch.g.side == 1) ? CH_K : -CH_K));
    int16_t key = (pz + 8) | (hl ? 16 : 0) | (jaque ? 32 : 0);
    if (forzar || key != ch.shown[i])
    {
      chPintaCasilla(i, pz, hl, jaque);
      ch.shown[i] = key;
    }
  }
}

static void chPintaMarcador()
{
  char b[16];
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextPadding(144);
  tft.setTextDatum(TL_DATUM);
  snprintf(b, sizeof(b), "CPU-1 %05d", ch.score1);
  tft.drawString(b, 4, 153);
  tft.setTextDatum(TR_DATUM);
  snprintf(b, sizeof(b), "CPU-2 %05d", ch.score2);
  tft.drawString(b, 316, 153);
  // tablas, chiquito y en el centro
  tft.setTextSize(1);
  tft.setTextColor(CH_GRIS, TFT_BLACK);
  tft.setTextPadding(28);
  tft.setTextDatum(TC_DATUM);
  snprintf(b, sizeof(b), "=%d", ch.tablas);
  tft.drawString(b, 160, 157);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

static void chPintaPanel(int cpu) // 1 = izquierda, 2 = derecha
{
  const int x = (cpu == 1) ? 4 : 222;
  const bool blancas = (ch.cpuBlancas == cpu);
  const int mover = (ch.g.side == 1) ? ch.cpuBlancas : 3 - ch.cpuBlancas;
  char b[24];
  const char *txt = "";
  uint16_t col = CH_GRIS;

  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextDatum(TL_DATUM);
  tft.setTextPadding(94);

  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString(cpu == 1 ? "CPU-1" : "CPU-2", x, 36);

  tft.setTextSize(1);
  tft.setTextColor(CH_GRIS, TFT_BLACK);
  tft.drawString(blancas ? "BLANCAS" : "NEGRAS", x, 54);

  // linea de estado
  if (ch.estado == 0)
  {
    if (cpu == mover)
    {
      txt = ch.enJaque ? "EN JAQUE" : "Pensando...";
      col = ch.enJaque ? CH_ROJO : CH_AMARILLO;
    }
  }
  else if (ch.ganador == 0)
  {
    txt = "TABLAS";
  }
  else if (ch.ganador == cpu)
  {
    txt = "GANA";
    col = CH_VERDE;
  }
  else
  {
    txt = "PIERDE";
    col = CH_ROJO;
  }
  tft.setTextColor(col, TFT_BLACK);
  tft.drawString(txt, x, 64);

  // segunda linea: motivo del final o material
  tft.setTextColor(CH_GRIS, TFT_BLACK);
  if (ch.estado == 0)
  {
    int d = blancas ? ch.matDif : -ch.matDif;
    if (d == 0)
      snprintf(b, sizeof(b), "Mat: =");
    else
      snprintf(b, sizeof(b), "Mat: %+d", d);
  }
  else
  {
    static const char *const motivo[] = {"", "JAQUE MATE", "AHOGADO", "REPETICION", "REGLA 50 MOV", "SIN MATERIAL", "LIMITE JUGADAS"};
    snprintf(b, sizeof(b), "%s", motivo[ch.estado]);
  }
  tft.drawString(b, x, 74);

  // ultimas jugadas de esta CPU
  for (int i = 0; i < 6; i++)
    tft.drawString(ch.log[cpu - 1][i], x, 88 + i * 9);

  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

static void chPintaTodo()
{
  tft.fillRect(0, 0, 320, 170, TFT_BLACK);
  tft.drawRect(CH_BX - 1, CH_BY - 1, CH_SQ * 8 + 2, CH_SQ * 8 + 2, CH_GRIS);
  memset(ch.shown, 0xFF, sizeof(ch.shown));
  chPintaTablero(true);
  chPintaPanel(1);
  chPintaPanel(2);
  chPintaMarcador();
}

static void chMaterial()
{
  int m = 0;
  for (int i = 0; i < 64; i++)
  {
    int v = ch.g.sq[i];
    if (!v)
      continue;
    int t = v < 0 ? -v : v;
    if (t == CH_K)
      continue;
    m += (v > 0 ? 1 : -1) * (t == CH_B ? 3 : chVal[t] / 100);
  }
  ch.matDif = m;
}

static void chNuevaPartida(bool primera)
{
  chInicio(ch.g);
  chNuevoJuego(); // limpia la memoria de posiciones del motor
  ch.nHist = 0;
  ch.hist[ch.nHist++] = chClave(ch.g);
  ch.full = 1;
  ch.estado = 0;
  ch.ganador = 0;
  ch.hayUlt = false;
  ch.enJaque = false;
  ch.matDif = 0;
  memset(ch.log, 0, sizeof(ch.log));
  if (primera)
  {
    ch.cpuBlancas = 1;
    ch.score1 = ch.score2 = ch.tablas = 0;
  }
  else
    ch.cpuBlancas = 3 - ch.cpuBlancas; // cambio de colores
  ch.siguiente = millis() + 1200;
}

static void chFin(int estado, int ganador)
{
  ch.estado = estado;
  ch.ganador = ganador;
  if (ganador == 1)
  {
    if (ch.score1 < 99999)
      ch.score1++;
  }
  else if (ganador == 2)
  {
    if (ch.score2 < 99999)
      ch.score2++;
  }
  else if (ch.tablas < 9999)
    ch.tablas++;
  ch.finAt = millis();
}

// Aplica la jugada, apunta la notacion y comprueba si la partida se ha acabado
static void chJuega(const ChMove &m)
{
  ChGame &g = ch.g;
  const int mover = (g.side == 1) ? ch.cpuBlancas : 3 - ch.cpuBlancas;
  char san[12];
  chSAN(g, m, san);
  const int num = ch.full;
  const bool juegaBlanca = (g.side == 1);
  const bool hayCaptura = (g.sq[m.to] != 0) || (m.flag & CHF_CAP) || (m.flag & CHF_EP);

  ChUndo u;
  chMake(g, m, u);
  if (g.side == 1)
    ch.full++; // acaban de mover las negras

  char (*lg)[16] = ch.log[mover - 1];
  for (int i = 0; i < 5; i++)
    memcpy(lg[i], lg[i + 1], 16);
  snprintf(lg[5], 16, "%3d %s", num, san);

  ch.ult = m;
  ch.hayUlt = true;
  ch.enJaque = chReyEnJaque(g, g.side);
  chMaterial();

  if (g.half == 0)
    ch.nHist = 0; // tras captura o peon no puede repetirse nada de lo anterior
  if (ch.nHist < 104)
    ch.hist[ch.nHist++] = chClave(g);

  ChMove l[CH_MAXMOV];
  int nl = chLegales(g, l);
  int rep = 0;
  for (int i = 0; i < ch.nHist; i++)
    if (ch.hist[i] == ch.hist[ch.nHist - 1])
      rep++;

  if (nl == 0)
  {
    if (ch.enJaque)
      chFin(1, mover);
    else
      chFin(2, 0);
  }
  else if (g.half >= 100)
    chFin(4, 0);
  else if (chMaterialInsuf(g))
    chFin(5, 0);
  else if (rep >= 3)
    chFin(3, 0);
  else if (ch.full > 250) // por si acaso, que ninguna partida dure eternamente
    chFin(6, 0);
  if (hayCaptura)
    ledFlash(true, true, true, 120);
  else if (juegaBlanca)
    ledFlash(false, true, false, 60);
  else
    ledFlash(true, false, false, 60);
  ch.siguiente = millis() + CH_PAUSA_MS;
}

void esp32_2432S028R_AjedrezScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  if (!chMemAlloc()) // sin RAM libre no se juega (y no se rompe nada de las otras pantallas)
  {
    Serial.println("M8AX - ### Ajedrez: Sin RAM Para El Motor ###");
    printheap();
    delay(1000);
    return;
  }
  const int chMiPantalla = currentDisplayDriver->current_cyclic_screen;

  bool redraw = hasChangedScreen;
  if (!ch.init)
  {
    ch.init = true;
    chNuevaPartida(true);
    redraw = true;
  }
  if (redraw)
    chPintaTodo();
  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;
  tft.fillCircle(160, 7, 2, chTT ? TFT_GREEN : TFT_RED);

  char horaStr[9] = "";
  char lastHora[9] = "";
  char hashStr[16];
  char lastHash[16] = "";

  unsigned long start = millis();
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;

  while (millis() - start < CH_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil (misma lógica que el Pong) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false; // al tocar se para el cambio automatico
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    // ---- Partida ----
    if (ch.estado == 0)
    {
      if (m8axPlazoVencido(now, ch.siguiente))
      {
        ChMove m;
        if (chElegir(ch.g, m, CH_PROF, CH_TIEMPO_MS, ch.hist, ch.nHist))
          chJuega(m);
        else
          chFin(2, 0); // no debería pasar, pero así no se cuelga
        chPintaTablero(false);
        chPintaPanel(1);
        chPintaPanel(2);
        if (ch.estado != 0)
          chPintaMarcador();
      }
    }
    else if (now - ch.finAt >= CH_FIN_MS)
    {
      chNuevaPartida(false);
      chPintaTodo();
    }

    // ---- Hora (izquierda) y hashrate (derecha), arriba como en las demás ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
      uint32_t epoch = (uint32_t)timeClient.getEpochTime();
      struct tm ti_buf;
      m8axGmtime((uint32_t)epoch, &ti_buf);
      struct tm *ti = &ti_buf;
      snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d", ti->tm_hour, ti->tm_min, ti->tm_sec);
      if (strcmp(horaStr, lastHora) != 0 || strcmp(hashStr, lastHash) != 0)
      {
        pongDrawHud(hashStr, horaStr);
        strcpy(lastHora, horaStr);
        strcpy(lastHash, hashStr);
      }
    }
    webAtender();
    delay(10);
  }

  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  // Si nos vamos a otra pantalla (tactil o cambio automatico) se devuelve toda la RAM del ajedrez
  if (currentDisplayDriver->current_cyclic_screen != chMiPantalla)
    chMemLibera();

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: TETRIS CPU - Pantalla para ESP32_2432S028R (Pant. Auto)
 *   --------------------------------------------------------------------
 *
 *   La CPU juega sola al Tetris. Antes de soltar cada pieza mira todos los giros y columnas posibles (y
 *   también dónde podría caer la siguiente) y se queda con lo que deja el campo más limpio: menos huecos,
 *   columnas más bajas y más parejas, y más líneas hechas. La pieza se va girando y moviendo a la vista
 *   mientras cae. Para que no juegue perfecta eternamente, según sube el nivel se equivoca un poquito
 *   más, así que tarde o temprano se llena, sale GAME OVER y empieza otra partida xD...
 *
 *   Arriba a la izquierda la hora y arriba a la derecha el hashrate, como en las demás. A la izquierda
 *   nivel, líneas y partidas jugadas; a la derecha la pieza siguiente, los puntos y el récord. Se puntúa
 *   como el Tetris de siempre (40, 100, 300 y 1200 por 1, 2, 3 o 4 líneas, por el nivel + 1) y se sube de
 *   nivel cada 10 líneas, con lo que cae más rápido.
 *
 *   Memoria: no pide NADA al heap. Mientras no está en pantalla solo guarda la partida en unos 150 bytes
 *   (el campo va comprimido a 4 bits por casilla). El campo de trabajo (200 bytes) y lo que usa la CPU
 *   para pensar viven en la pila solo mientras la pantalla corre, y se liberan al salir de cada tanda.
 *
 *   Para activarla hay que pegar este bloque antes del array esp32_2432S028RCyclicScreens[] (encima de
 *   analiCadaSegundo vale) y meter esp32_2432S028R_TetrisScreen en ese array.
 *
 *   Lleva lo de las pantallas automáticas: al tocar se para el cambio y cada minuto salta a la siguiente.
 *
 ****************************************************************************************************************/

// ---------------------------------------------------------------------------------------------------------
//  TETRIS
// ---------------------------------------------------------------------------------------------------------

#define TT_FX 125 // x del campo
#define TT_FY 28  // y del campo
#define TT_C 7    // lado de cada casilla
#define TT_COLS 10
#define TT_ROWS 20
#define TT_FIN_MS 5000 // lo que se queda el campo lleno antes de empezar otra partida

#define TT_GRIS 0xBDF7
#define TT_ROJO 0xF800
#define TT_AMARILLO 0xFFE0

// colores por pieza (I O T S Z J L) y el gris del game over; el 0 es casilla vacia
static const uint16_t TT_COL[9] = {0x0000, 0x07FF, 0xFFE0, 0xA01E, 0x07E0, 0xF800, 0x041F, 0xFD20, 0x7BEF};

// piezas en su posicion inicial (x, y de cada una de las 4 casillas)
static const int8_t TT_BASE[7][4][2] = {
    {{0, 0}, {1, 0}, {2, 0}, {3, 0}}, // I
    {{0, 0}, {1, 0}, {0, 1}, {1, 1}}, // O
    {{1, 0}, {0, 1}, {1, 1}, {2, 1}}, // T
    {{1, 0}, {2, 0}, {0, 1}, {1, 1}}, // S
    {{0, 0}, {1, 0}, {1, 1}, {2, 1}}, // Z
    {{0, 0}, {0, 1}, {1, 1}, {2, 1}}, // J
    {{2, 0}, {0, 1}, {1, 1}, {2, 1}}  // L
};
static const uint8_t TT_NROT[7] = {2, 1, 4, 2, 2, 4, 4}; // giros distintos de cada pieza

// Lo unico que se guarda entre tandas: ~150 bytes. El campo va a 4 bits por casilla (dos por byte)
struct TtGuardado
{
  uint8_t celdas[100];
  uint8_t init, estado; // estado: 0 jugando, 1 game over
  int8_t pieza, rot, px, py, sig, tgtRot, tgtX;
  uint8_t bolsa[7], bolsaI;
  uint32_t puntos, record, lineas, partidas;
  unsigned long finAt, ultLlamada;
};
static TtGuardado tt = {{0}, 0};

typedef uint8_t TtCampo[TT_ROWS][TT_COLS];

static void ttGuarda(TtCampo b)
{
  const uint8_t *p = &b[0][0];
  for (int i = 0; i < 100; i++)
    tt.celdas[i] = (p[i * 2] & 15) | (p[i * 2 + 1] << 4);
}

static void ttCarga(TtCampo b)
{
  uint8_t *p = &b[0][0];
  for (int i = 0; i < 100; i++)
  {
    p[i * 2] = tt.celdas[i] & 15;
    p[i * 2 + 1] = tt.celdas[i] >> 4;
  }
}

// Casillas de la pieza p girada rot veces (a la derecha), pegadas arriba a la izquierda
static void ttCeldas(int p, int rot, int8_t c[4][2], int &w, int &h)
{
  int x[4], y[4];
  for (int i = 0; i < 4; i++)
  {
    x[i] = TT_BASE[p][i][0];
    y[i] = TT_BASE[p][i][1];
  }
  for (int r = 0; r < rot; r++)
    for (int i = 0; i < 4; i++)
    {
      int nx = 3 - y[i];
      y[i] = x[i];
      x[i] = nx;
    }
  int mx = 9, my = 9, Mx = 0, My = 0;
  for (int i = 0; i < 4; i++)
  {
    if (x[i] < mx)
      mx = x[i];
    if (y[i] < my)
      my = y[i];
  }
  for (int i = 0; i < 4; i++)
  {
    c[i][0] = x[i] - mx;
    c[i][1] = y[i] - my;
    if (c[i][0] > Mx)
      Mx = c[i][0];
    if (c[i][1] > My)
      My = c[i][1];
  }
  w = Mx + 1;
  h = My + 1;
}

static bool ttChoca(TtCampo b, const int8_t c[4][2], int px, int py)
{
  for (int i = 0; i < 4; i++)
  {
    int x = px + c[i][0], y = py + c[i][1];
    if (x < 0 || x >= TT_COLS || y >= TT_ROWS)
      return true;
    if (y >= 0 && b[y][x])
      return true;
  }
  return false;
}

static void ttColoca(TtCampo b, const int8_t c[4][2], int px, int py, uint8_t id)
{
  for (int i = 0; i < 4; i++)
    if (py + c[i][1] >= 0)
      b[py + c[i][1]][px + c[i][0]] = id;
}

// Quita las filas completas y devuelve cuantas eran
static int ttLimpia(TtCampo b)
{
  int w = TT_ROWS - 1, n = 0;
  for (int r = TT_ROWS - 1; r >= 0; r--)
  {
    bool llena = true;
    for (int c = 0; c < TT_COLS; c++)
      if (!b[r][c])
      {
        llena = false;
        break;
      }
    if (llena)
    {
      n++;
      continue;
    }
    if (w != r)
      memcpy(b[w], b[r], TT_COLS);
    w--;
  }
  for (; w >= 0; w--)
    memset(b[w], 0, TT_COLS);
  return n;
}

// ---- La CPU: puntua como queda el campo (menos altura, huecos y desniveles; mas lineas hechas) ----
static int32_t ttEval(TtCampo b, int lineas)
{
  int h[TT_COLS], alto = 0, huecos = 0, desn = 0;
  for (int c = 0; c < TT_COLS; c++)
  {
    h[c] = 0;
    bool visto = false;
    for (int r = 0; r < TT_ROWS; r++)
    {
      if (b[r][c])
      {
        if (!visto)
        {
          h[c] = TT_ROWS - r;
          visto = true;
        }
      }
      else if (visto)
        huecos++;
    }
    alto += h[c];
  }
  for (int c = 0; c < TT_COLS - 1; c++)
    desn += h[c] > h[c + 1] ? h[c] - h[c + 1] : h[c + 1] - h[c];
  int mx = 0;
  for (int c = 0; c < TT_COLS; c++)
    if (h[c] > mx)
      mx = h[c];
  int32_t v = -510 * alto + 760 * lineas - 360 * huecos - 184 * desn;
  if (mx > 14)
    v -= (mx - 14) * 1500; // cerca del techo, a bajar como sea
  return v;
}

// Deja la pieza en la columna x con ese giro sobre una copia del campo. false si no cabe
static bool ttSim(TtCampo b, TtCampo nb, int p, int rot, int x, int &lineas)
{
  int8_t c[4][2];
  int w, h;
  ttCeldas(p, rot, c, w, h);
  if (x < 0 || x + w > TT_COLS || ttChoca(b, c, x, 0))
    return false;
  int y = 0;
  while (!ttChoca(b, c, x, y + 1))
    y++;
  memcpy(nb, b, TT_ROWS * TT_COLS);
  ttColoca(nb, c, x, y, p + 1);
  lineas = ttLimpia(nb);
  return true;
}

struct TtCand
{
  int8_t rot, x;
  int32_t v;
};

// Mira todas las colocaciones de la pieza y, para cada una, la mejor de la siguiente. Elige la mejor
// (o, de vez en cuando segun el nivel, una de las otras dos: asi acaba cometiendo fallos)
static void ttPlan(TtCampo b, int p, int sig, int nivel)
{
  TtCand cand[TT_COLS * 4];
  int n = 0;
  uint8_t nb[TT_ROWS][TT_COLS], nb2[TT_ROWS][TT_COLS];
  for (int rot = 0; rot < TT_NROT[p]; rot++)
    for (int x = 0; x < TT_COLS; x++)
    {
      int l1;
      if (!ttSim(b, nb, p, rot, x, l1))
        continue;
      int32_t v = ttEval(nb, l1);
      if (sig >= 0)
      {
        int32_t mejor = -2000000000;
        for (int r2 = 0; r2 < TT_NROT[sig]; r2++)
          for (int x2 = 0; x2 < TT_COLS; x2++)
          {
            int l2;
            if (!ttSim(nb, nb2, sig, r2, x2, l2))
              continue;
            int32_t v2 = ttEval(nb2, l2);
            if (v2 > mejor)
              mejor = v2;
          }
        v = (mejor == -2000000000) ? -900000 : v / 2 + mejor;
      }
      cand[n].rot = rot;
      cand[n].x = x;
      cand[n].v = v;
      n++;
    }
  if (n == 0)
  {
    tt.tgtRot = 0;
    tt.tgtX = 3;
    return;
  }
  for (int k = 0; k < 3 && k < n; k++) // las tres mejores al principio
  {
    int m = k;
    for (int j = k + 1; j < n; j++)
      if (cand[j].v > cand[m].v)
        m = j;
    TtCand t = cand[k];
    cand[k] = cand[m];
    cand[m] = t;
  }
  int perr = nivel * 25;
  if (perr > 450)
    perr = 450;
  int e = 0;
  if (n > 1 && (int)(esp_random() % 1000) < perr)
    e = 1 + esp_random() % ((n < 3 ? n : 3) - 1);
  tt.tgtRot = cand[e].rot;
  tt.tgtX = cand[e].x;
}

static int ttSiguiente()
{
  if (tt.bolsaI >= 7) // bolsa de 7: salen todas las piezas antes de repetir
  {
    for (int i = 0; i < 7; i++)
      tt.bolsa[i] = i;
    for (int i = 6; i > 0; i--)
    {
      int j = esp_random() % (i + 1);
      uint8_t t = tt.bolsa[i];
      tt.bolsa[i] = tt.bolsa[j];
      tt.bolsa[j] = t;
    }
    tt.bolsaI = 0;
  }
  return tt.bolsa[tt.bolsaI++];
}

static inline int ttNivel() { return (int)(tt.lineas / 10); }

// ---- Dibujo ----
static void ttCeldaPx(int x0, int y0, int id)
{
  if (!id)
  {
    tft.fillRect(x0, y0, TT_C, TT_C, TFT_BLACK);
    tft.drawPixel(x0 + 3, y0 + 3, 0x2104);
    return;
  }
  uint16_t c = TT_COL[id];
  tft.fillRect(x0, y0, TT_C, TT_C, (c >> 1) & 0x7BEF); // borde mas oscuro
  tft.fillRect(x0 + 1, y0 + 1, TT_C - 2, TT_C - 2, c);
}

static inline void ttCelda(int c, int r, int id) { ttCeldaPx(TT_FX + c * TT_C, TT_FY + r * TT_C, id); }

static void ttDibujaCampo(TtCampo b, bool gris)
{
  for (int r = 0; r < TT_ROWS; r++)
    for (int c = 0; c < TT_COLS; c++)
      ttCelda(c, r, (gris && b[r][c]) ? 8 : b[r][c]);
}

static void ttDibujaPieza(int id) // id 0 = borrarla
{
  int8_t c[4][2];
  int w, h;
  ttCeldas(tt.pieza, tt.rot, c, w, h);
  for (int i = 0; i < 4; i++)
  {
    int y = tt.py + c[i][1];
    if (y >= 0)
      ttCelda(tt.px + c[i][0], y, id);
  }
}

static void ttTxt(const char *s, int x, int y, int size, uint16_t col, int pad)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(size);
  tft.setTextColor(col, TFT_BLACK);
  tft.setTextPadding(pad);
  tft.setTextDatum(TL_DATUM);
  tft.drawString(s, x, y);
}

static void ttPanelIzq()
{
  char b[24];
  ttTxt("M8AX-TRIS", 4, 30, 2, TT_AMARILLO, 100);
  if (tt.estado)
    ttTxt("GAME OVER", 4, 50, 1, TT_ROJO, 112);
  else
    ttTxt("JUEGA LA CPU", 4, 50, 1, TT_GRIS, 112);
  ttTxt("NIVEL", 4, 72, 1, TT_GRIS, 100);
  snprintf(b, sizeof(b), "%d", ttNivel());
  ttTxt(b, 4, 82, 2, TFT_WHITE, 100);
  ttTxt("LINEAS", 4, 104, 1, TT_GRIS, 100);
  snprintf(b, sizeof(b), "%lu", (unsigned long)tt.lineas);
  ttTxt(b, 4, 114, 2, TFT_WHITE, 100);
  snprintf(b, sizeof(b), "PARTIDAS %lu", (unsigned long)tt.partidas);
  ttTxt(b, 4, 142, 1, TT_GRIS, 112);
  tft.setTextPadding(0);
}

static void ttPanelDer()
{
  char b[24];
  ttTxt("SIGUIENTE", 208, 30, 1, TT_GRIS, 100);
  tft.fillRect(208, 42, 60, 30, TFT_BLACK);
  int8_t c[4][2];
  int w, h;
  ttCeldas(tt.sig, 0, c, w, h);
  for (int i = 0; i < 4; i++)
    ttCeldaPx(214 + c[i][0] * TT_C, 46 + c[i][1] * TT_C, tt.sig + 1);
  ttTxt("PUNTOS", 208, 82, 1, TT_GRIS, 100);
  snprintf(b, sizeof(b), "%06lu", (unsigned long)tt.puntos);
  ttTxt(b, 208, 92, 2, TFT_WHITE, 108);
  ttTxt("RECORD", 208, 116, 1, TT_GRIS, 100);
  snprintf(b, sizeof(b), "%06lu", (unsigned long)tt.record);
  ttTxt(b, 208, 126, 2, TT_AMARILLO, 108);
  tft.setTextPadding(0);
}

static void ttPintaTodo(TtCampo b)
{
  tft.drawRect(TT_FX - 2, TT_FY - 2, TT_COLS * TT_C + 4, TT_ROWS * TT_C + 4, TT_GRIS);
  ttDibujaCampo(b, tt.estado != 0);
  if (!tt.estado)
    ttDibujaPieza(tt.pieza + 1);
  ttPanelIzq();
  ttPanelDer();
}

// ---- Partida ----
static void ttFin()
{
  tt.estado = 1;
  tt.finAt = millis();
  if (tt.puntos > tt.record)
    tt.record = tt.puntos;
  tt.partidas++;
}

// Saca la pieza siguiente arriba y planea donde ponerla. false = no cabe (game over)
static bool ttSpawn(TtCampo b)
{
  tt.pieza = tt.sig;
  tt.sig = ttSiguiente();
  tt.rot = 0;
  tt.px = 3;
  tt.py = 0;
  int8_t c[4][2];
  int w, h;
  ttCeldas(tt.pieza, 0, c, w, h);
  if (ttChoca(b, c, tt.px, tt.py))
    return false;
  ttPlan(b, tt.pieza, tt.sig, ttNivel());
  return true;
}

static void ttNueva(TtCampo b)
{
  memset(b, 0, TT_ROWS * TT_COLS);
  tt.puntos = 0;
  tt.lineas = 0;
  tt.estado = 0;
  tt.bolsaI = 7;
  tt.sig = ttSiguiente();
  ttSpawn(b);
}

static inline unsigned long ttPasoMs()
{
  int ms = 190 - ttNivel() * 14;
  return ms < 28 ? 28 : ms;
}

// Un paso: la CPU gira o mueve un poco la pieza y esta baja una fila
static void ttPaso(TtCampo b)
{
  int8_t c[4][2];
  int w, h;
  ttDibujaPieza(0);
  if (tt.rot != tt.tgtRot)
  {
    int nr = (tt.rot + 1) % TT_NROT[tt.pieza];
    ttCeldas(tt.pieza, nr, c, w, h);
    if (!ttChoca(b, c, tt.px, tt.py))
      tt.rot = nr;
    else
      tt.tgtRot = tt.rot; // no puede girar: se queda como esta
  }
  else if (tt.px != tt.tgtX)
  {
    int nx = tt.px + (tt.tgtX > tt.px ? 1 : -1);
    ttCeldas(tt.pieza, tt.rot, c, w, h);
    if (!ttChoca(b, c, nx, tt.py))
      tt.px = nx;
    else
      tt.tgtX = tt.px;
  }
  ttCeldas(tt.pieza, tt.rot, c, w, h);
  if (!ttChoca(b, c, tt.px, tt.py + 1))
  {
    tt.py++;
    ttDibujaPieza(tt.pieza + 1);
    ledFlash(true, false, false, 15);
    return;
  }

  // aterriza
  ttColoca(b, c, tt.px, tt.py, tt.pieza + 1);
  bool llena[TT_ROWS];
  int n = 0;
  for (int r = 0; r < TT_ROWS; r++)
  {
    llena[r] = true;
    for (int x = 0; x < TT_COLS; x++)
      if (!b[r][x])
      {
        llena[r] = false;
        break;
      }
    if (llena[r])
      n++;
  }
  if (n)
  {
    static const uint16_t pts[5] = {0, 40, 100, 300, 1200};
    tt.puntos += pts[n] * (ttNivel() + 1);
    tt.lineas += n;
    for (int r = 0; r < TT_ROWS; r++) // destello antes de borrarlas
      if (llena[r])
        tft.fillRect(TT_FX, TT_FY + r * TT_C, TT_COLS * TT_C, TT_C, TFT_WHITE);
    ledFlash(true, true, true, 250);
    ttLimpia(b);
    ttDibujaCampo(b, false);
  }
  else
  {
    ttDibujaPieza(tt.pieza + 1);
    ledFlash(false, true, false, 40);
  }
  tt.puntos += 4;
  if (!ttSpawn(b))
  {
    ttFin();
    ttDibujaCampo(b, true);
    ttPanelIzq();
    ttPanelDer();
    return;
  }
  ttDibujaPieza(tt.pieza + 1);
  ttPanelIzq();
  ttPanelDer();
}

// Tandas de 5 s como el Pong, el tactil se atiende dentro
#define TT_SLICE_MS 5000

void esp32_2432S028R_TetrisScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  uint8_t b[TT_ROWS][TT_COLS]; // el campo vive aqui, en la pila, solo mientras dura la tanda
  if (!tt.init)
  {
    tt.init = 1;
    tt.record = 0;
    tt.partidas = 0;
    ttNueva(b);
    hasChangedScreen = true;
  }
  else
    ttCarga(b);
  if (hasChangedScreen)
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
  ttPintaTodo(b);
  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;

  char horaStr[9] = "";
  char lastHora[9] = "";
  char hashStr[16];
  char lastHash[16] = "";

  unsigned long start = millis();
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  unsigned long siguiente = start + ttPasoMs();

  while (millis() - start < TT_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil (misma lógica que el Pong) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false; // al tocar se para el cambio automatico
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    // ---- Partida ----
    if (!tt.estado)
    {
      if (m8axPlazoVencido(now, siguiente))
      {
        ttPaso(b);
        siguiente = millis() + ttPasoMs();
      }
    }
    else if (now - tt.finAt >= TT_FIN_MS)
    {
      ttNueva(b);
      tft.fillRect(TT_FX, TT_FY, TT_COLS * TT_C, TT_ROWS * TT_C, TFT_BLACK);
      ttPintaTodo(b);
      siguiente = millis() + ttPasoMs();
    }

    // ---- Hora (izquierda) y hashrate (derecha), arriba como en las demás ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
      uint32_t epoch = (uint32_t)timeClient.getEpochTime();
      struct tm ti_buf;
      m8axGmtime((uint32_t)epoch, &ti_buf);
      struct tm *ti = &ti_buf;
      snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d", ti->tm_hour, ti->tm_min, ti->tm_sec);
      if (strcmp(horaStr, lastHora) != 0 || strcmp(hashStr, lastHash) != 0)
      {
        pongDrawHud(hashStr, horaStr);
        strcpy(lastHora, horaStr);
        strcpy(lastHash, hashStr);
      }
    }
    webAtender();
    delay(5);
  }

  ttGuarda(b); // la partida se guarda comprimida y el campo de trabajo desaparece con la pila
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: PRIMOS A SACO - Pantalla para NerdminerV2
 *   ------------------------------------------------------
 *
 *   Un número enorme en el centro y debajo de él los primos anteriores, uno encima de otro y cada vez más
 *   apagados. Salen todos los primos seguidos (2 3 5 7 11 13...), sin saltarse ninguno, hasta llegar al
 *   mayor primo que cabe en 64 bits, 18446744073709551557 (2^64 - 59). Ahí se para y se queda mostrándolo.
 *
 *   El número grande es de 7 segmentos y se ajusta solo al ancho: con una cifra ocupa media pantalla y con
 *   las 20 cifras de un uint64 llena la pantalla entera de lado a lado, en una sola línea. Los primos no
 *   se sacan de una tabla, se calculan de verdad: es Miller-Rabin con las 12 primeras bases, que es exacto
 *   para cualquier número de 64 bits (la multiplicación grande se hace sumando y duplicando, así no hace
 *   falta nada de 128 bits). Con números pequeños el cálculo es casi instantáneo y lo que limita es el
 *   dibujo; por encima de 2^32 cada primo cuesta bastante más.
 *
 *   Arriba a la izquierda la hora y arriba a la derecha el hashrate, como en las demás. Abajo una barra con
 *   cuántos de los 64 bits lleva usados el número y el 2^64-1 de referencia.
 *
 *   Memoria: no pide NADA al heap. Guarda solo unos 100 bytes de estado entre tandas, el resto vive en la
 *   pila mientras corre la pantalla.
 *
 *   Para activarla hay que pegar este bloque antes del array tDisplayCyclicScreens[] y meter tDisplay_Primos
 *   en ese array. El táctil funciona como en el Pong: los lados cambian de pantalla, la zona de arriba a la
 *   derecha alterna el estado de la pantalla y el centro de abajo saca el cartel "No Toques". Como la pantalla puede
 *   cambiar en cualquier momento, el estado se guarda y sigue donde se quedó cuando vuelve a salir.
 *
 ****************************************************************************************************************/

// ---------------------------------------------------------------------------------------------------------
//  PRIMOS
// ---------------------------------------------------------------------------------------------------------

#define PM_MAXPRIMO 18446744073709551557ULL // el primo mas grande que cabe en un uint64 (2^64 - 59)
#define PM_PASO_SEC_MS 0                    // ms entre primos mientras salen seguidos
#define PM_BANDA_Y 76                       // la banda del numero grande
#define PM_BANDA_H 54

static const uint16_t PM_COL[7] = {0x07FF, 0x07E0, 0xFFE0, 0xFD20, 0xF81F, 0xF800, 0x041F};

// ---- Primalidad exacta para cualquier uint64 (Miller-Rabin con las 12 primeras bases, determinista) ----
static uint64_t pmMulMod(uint64_t a, uint64_t b, uint64_t m)
{
  if (m <= 0xFFFFFFFFULL) // cabe en 64 bits, multiplicacion directa
    return (a % m) * (b % m) % m;
  uint64_t r = 0; // si no, multiplicar sumando y duplicando sin pasarse de 64 bits
  a %= m;
  while (b)
  {
    if (b & 1)
      r = (r >= m - a) ? r - (m - a) : r + a;
    a = (a >= m - a) ? a - (m - a) : a + a;
    b >>= 1;
  }
  return r;
}

static uint64_t pmPowMod(uint64_t a, uint64_t e, uint64_t m)
{
  uint64_t r = 1;
  a %= m;
  while (e)
  {
    if (e & 1)
      r = pmMulMod(r, a, m);
    a = pmMulMod(a, a, m);
    e >>= 1;
  }
  return r;
}

static bool pmEsPrimo(uint64_t n)
{
  static const uint8_t sp[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
  if (n < 2)
    return false;
  for (int i = 0; i < 12; i++)
  {
    if (n == sp[i])
      return true;
    if (n % sp[i] == 0)
      return false;
  }
  if (n < 1369) // 37 * 37
    return true;
  uint64_t d = n - 1;
  int s = 0;
  while (!(d & 1))
  {
    d >>= 1;
    s++;
  }
  for (int i = 0; i < 12; i++)
  {
    uint64_t x = pmPowMod(sp[i], d, n);
    if (x == 1 || x == n - 1)
      continue;
    bool compuesto = true;
    for (int r = 1; r < s; r++)
    {
      x = pmMulMod(x, x, n);
      if (x == n - 1)
      {
        compuesto = false;
        break;
      }
    }
    if (compuesto)
      return false;
  }
  return true;
}

// Primer primo >= n. Devuelve 0 si ya no queda ninguno dentro de los 64 bits
static uint64_t pmSiguiente(uint64_t n)
{
  if (n <= 2)
    return 2;
  if (!(n & 1))
    n++;
  while (n <= PM_MAXPRIMO)
  {
    if (pmEsPrimo(n))
      return n;
    if (n > PM_MAXPRIMO - 2)
      break;
    n += 2;
  }
  return 0;
}

// ---- Estado: lo unico que se guarda entre tandas (~100 bytes, nada de heap) ----
struct PmEstado
{
  uint8_t init, fase; // fase: 0 contando, 2 mayor primo (parado)
  uint64_t actual;
  uint64_t hist[4]; // los 4 anteriores, el mas reciente primero
  uint8_t nHist;
  uint32_t k; // numero de orden mientras salen seguidos
  unsigned long ultLlamada;
  char vista[21]; // lo que hay dibujado en la banda (para repintar solo las cifras que cambian)
};
static PmEstado pm = {0};
// Medicion de primos calculados por segundo
static uint32_t pmCuentaVelocidad = 0;
static unsigned long pmTiempoVelocidad = 0;
static uint32_t pmVelocidadMostrada = 0;

static void pmStr(uint64_t v, char *b)
{
  char t[21];
  int n = 0;
  do
  {
    t[n++] = '0' + (int)(v % 10);
    v /= 10;
  } while (v);
  for (int i = 0; i < n; i++)
    b[i] = t[n - 1 - i];
  b[n] = 0;
}

static int pmBits(uint64_t v)
{
  int b = 0;
  while (v)
  {
    b++;
    v >>= 1;
  }
  return b;
}

// Siguiente primo de la lista: todos los consecutivos, sin saltarse ninguno, hasta el mayor de 64 bits
static void pmAvanza()
{
  for (int i = 3; i > 0; i--)
    pm.hist[i] = pm.hist[i - 1];

  pm.hist[0] = pm.actual;

  if (pm.nHist < 4)
    pm.nHist++;

  // Buscar siempre el siguiente primo consecutivo
  uint64_t p = pmSiguiente(pm.actual + 1);

  if (p == 0)
  {
    // Se han agotado los primos representables en uint64
    pm.fase = 2;
    return;
  }

  pm.actual = p;
  pm.k++;
  pmCuentaVelocidad++;
}

static void pmReinicia()
{
  pm.fase = 0;
  pm.actual = 2;
  pm.k = 1;
  pm.nHist = 0;
  pm.vista[0] = 0;
}

// ---- Dibujo ----
// Digitos de 7 segmentos: a(arriba) b(arriba dcha) c(abajo dcha) d(abajo) e(abajo izq) f(arriba izq) g(medio)
static const uint8_t PM_SEG[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};

static void pmDigito(int x0, int y0, int w, int h, int d, uint16_t col)
{
  int t = w / 6 < 2 ? 2 : w / 6;
  int hv = (h - 3 * t) / 2;
  uint8_t m = PM_SEG[d];
  tft.fillRect(x0, y0, w, h, TFT_BLACK); // borra la casilla del digito
  if (m & 0x01)
    tft.fillRect(x0 + t, y0, w - 2 * t, t, col);
  if (m & 0x02)
    tft.fillRect(x0 + w - t, y0 + t, t, hv, col);
  if (m & 0x04)
    tft.fillRect(x0 + w - t, y0 + 2 * t + hv, t, hv, col);
  if (m & 0x08)
    tft.fillRect(x0 + t, y0 + 2 * t + 2 * hv, w - 2 * t, t, col);
  if (m & 0x10)
    tft.fillRect(x0, y0 + 2 * t + hv, t, hv, col);
  if (m & 0x20)
    tft.fillRect(x0, y0 + t, t, hv, col);
  if (m & 0x40)
    tft.fillRect(x0 + t, y0 + t + hv, w - 2 * t, t, col);
}

// El numero grande, centrado y del tamano justo para que quepan hasta 20 cifras en toda la pantalla.
// Solo repinta las cifras que han cambiado; si cambia el numero de cifras, repinta la banda entera.
static void pmPintaNumero(bool forzar)
{
  char s[21];
  pmStr(pm.actual, s);
  int n = strlen(s);
  int p = 316 / n;
  if (p > 32)
    p = 32;
  int gap = p / 5 < 2 ? 2 : p / 5;
  int w = p - gap;
  int t = w / 6 < 2 ? 2 : w / 6;
  int hv = (w * 9 / 5 - 3 * t) / 2;
  int h = 3 * t + 2 * hv;
  int x0 = (320 - (n * p - gap)) / 2;
  int y0 = PM_BANDA_Y + (PM_BANDA_H - h) / 2;
  uint16_t col = (pm.fase == 2) ? 0xFFE0 : PM_COL[(n - 1) % 7];

  bool todo = forzar || (int)strlen(pm.vista) != n;
  if (todo)
    tft.fillRect(0, PM_BANDA_Y, 320, PM_BANDA_H, TFT_BLACK);
  for (int i = 0; i < n; i++)
    if (todo || pm.vista[i] != s[i] || pm.fase == 2)
      pmDigito(x0 + i * p, y0, w, h, s[i] - '0', col);
  strcpy(pm.vista, s);
}

static void pmTxt(const char *s, int y, int size, uint16_t col)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(size);
  tft.setTextColor(col, TFT_BLACK);
  tft.setTextPadding(320);
  tft.setTextDatum(TC_DATUM);
  tft.drawString(s, 160, y);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

// Los anteriores, uno encima de otro y cada vez mas apagados
static void pmPintaPila()
{
  static const int ys[4] = {56, 44, 36, 28};
  static const int tam[4] = {2, 1, 1, 1};
  static const uint16_t cl[4] = {0xBDF7, 0x8410, 0x4A69, 0x2965};
  char s[21];
  for (int i = 0; i < 4; i++)
  {
    if (i < pm.nHist)
      pmStr(pm.hist[i], s);
    else
      s[0] = 0;
    pmTxt(s, ys[i], tam[i], cl[i]);
  }
}

static void pmPintaInfo()
{
  char b[64];
  uint16_t col = 0xBDF7;

  if (pm.fase == 2)
  {
    snprintf(b, sizeof(b), "MAYOR PRIMO DE 64 BITS");
    col = 0x07E0;
  }
  else
  {
    snprintf(b, sizeof(b), "PRIMO N. %llu",
             (unsigned long long)pm.k);
  }

  pmTxt(b, 136, 1, col);

  // Velocidad de calculo a la derecha
  char v[32];
  snprintf(v, sizeof(v), "%lu PRIMOS/SEG",
           (unsigned long)pmVelocidadMostrada);

  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextColor(0x07E0, TFT_BLACK);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(v, 316, 136);
  tft.setTextDatum(TL_DATUM);

  // Barra de progreso de los 64 bits
  tft.drawRect(10, 148, 300, 8, 0xBDF7);

  int ancho = 296 * pmBits(pm.actual) / 64;

  tft.fillRect(12, 150, ancho, 4,
               (pm.fase == 2) ? 0x07E0 : 0x07FF);

  tft.fillRect(12 + ancho, 150, 296 - ancho, 4, TFT_BLACK);

  pmTxt("2^64-1 = 18446744073709551615", 160, 1, 0x4A69);
}

static void pmPintaTodo()
{
  pmPintaPila();
  pmPintaNumero(true);
  pmPintaInfo();
}

static inline unsigned long pmPasoMs() { return PM_PASO_SEC_MS; }

// Un paso de la animacion
static void pmPaso()
{
  pmAvanza();
  pmPintaPila();
  pmPintaNumero(false);
  pmPintaInfo();
  ledFlash(true, false, false, LED_FLASH_MS);
}

// Tandas de 1 s para que el cambio de pantalla (táctil o automático) responda enseguida
#define PM_SLICE_MS 1000

// Hora arriba a la izquierda, hashrate arriba a la derecha
static void pmPintaHud(const char *hash, const char *hora)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextPadding(100);
  tft.setTextDatum(TL_DATUM);
  tft.drawString(hora, 4, 9);
  char b[24];
  snprintf(b, sizeof(b), "%s KH/s", hash);
  tft.setTextPadding(150);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(b, 316, 9);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

void tDisplay_Primos(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());
  // Si hace rato que no nos llaman es que se ha visto otra pantalla: borrar antes de pintar
  bool limpiar = !pm.init || (millis() - pm.ultLlamada > 2500) || hasChangedScreen;
  if (!pm.init)
  {
    pm.init = 1;
    pmReinicia();
  }
  if (limpiar)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    pmCuentaVelocidad = 0;
    pmTiempoVelocidad = millis();
  }
  pmPintaTodo();
  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;

  char horaStr[9] = "";
  char lastHora[9] = "";
  char hashStr[16];
  char lastHash[16] = "";

  unsigned long start = millis();
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  unsigned long siguiente = start + pmPasoMs();

  // Inicializar el cronometro solamente la primera vez
  if (pmTiempoVelocidad == 0)
    pmTiempoVelocidad = start;

  while (millis() - start < PM_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil (misma lógica que el Pong) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false; // al tocar se para el cambio automatico
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }
    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }
    // Calcular primos encontrados por segundo
    if (now - pmTiempoVelocidad >= 1000)
    {
      pmVelocidadMostrada = pmCuentaVelocidad;
      pmCuentaVelocidad = 0;
      pmTiempoVelocidad = now;
      pmPintaInfo();
    }

    // ---- Primos ----

    if (pm.fase != 2)
    {
      if (m8axPlazoVencido(now, siguiente))
      {
        pmPaso();
        siguiente = millis() + pmPasoMs();
      }
    }

    // ---- Hora y hashrate ----

    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
      uint32_t epoch = (uint32_t)timeClient.getEpochTime();
      struct tm ti_buf;
      m8axGmtime((uint32_t)epoch, &ti_buf);
      struct tm *ti = &ti_buf;
      snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d", ti->tm_hour, ti->tm_min, ti->tm_sec);
      if (strcmp(horaStr, lastHora) != 0 || strcmp(hashStr, lastHash) != 0)
      {
        pmPintaHud(hashStr, horaStr);
        strcpy(lastHora, horaStr);
        strcpy(lastHash, hashStr);
      }
    }
    webAtender();
    delay(5);
  }

  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }

  pm.ultLlamada = millis(); // al final, para que lo que tarde la red no cuente como "hace rato que no nos llaman"
}

/********************************************************************************************
 *  PANTALLA CIFRAS - Juego de cifras que se resuelve solo, en bucle, mientras el minero sigue
 *
 *  Cada vuelta saca 6 numeros al azar (1-100) y un objetivo (1-1000), y busca la mejor
 *  cuenta posible con + - * / usando los numeros como piezas. No hace falta usarlos todos
 *  y solo valen divisiones exactas, sin negativos ni fracciones. Si no hay cuenta exacta,
 *  se queda con la que mas se acerca al objetivo.
 *
 *  La busqueda es por fuerza bruta con poda de numeros repetidos y esta limitada en tiempo
 *  (CIF_BUDGET_MS). Cada cierto numero de nodos cede CPU con vTaskDelay, asi no ahoga al
 *  minero ni al watchdog. Al terminar se descartan los pasos que no intervienen en el
 *  resultado final, de modo que solo se pinta la resolucion que de verdad hace falta.
 *
 *  En pantalla: arriba la hora y el hashrate, en el centro los numeros, el objetivo, la
 *  velocidad (OBJ/S) y la resolucion paso a paso con su resultado (EXACTO en verde, DIF en
 *  naranja), y en el pie los aciertos, los fallos y el porcentaje. Abajo se mantiene la
 *  barra de precios de criptos. Cada cuenta hace parpadear el LED y se vuelca por Serial.
 *
 *  Tactil igual que Pong/Life/Krakout: zona central inferior saca el cartel "No Toques", esquina
 *  superior derecha alterna pantalla y los laterales pasan a la siguiente o a la anterior.
 *
 *  Ajustes: CIF_BUDGET_MS (tiempo maximo por cuenta), CIF_PAUSA_MS (pausa entre cuentas)
 *  y CIF_SLICE_MS (duracion de cada tanda antes de devolver el control).
 ********************************************************************************************/

#define CIF_MAX_NUMBERS 6
#define CIF_MAX_STEPS (CIF_MAX_NUMBERS - 1)
#define CIF_BUDGET_MS 1200 // tiempo maximo buscando la mejor cuenta (baja a 800 si lo notas lento)
#define CIF_PAUSA_MS 0     // pausa entre cuenta y cuenta (0 = a toda pastilla)
#define CIF_SLICE_MS 5000  // tandas largas, como en Pong/Life/Krakout

struct CifPaso
{
  int a;
  char op;
  int b;
  int r;
  int ia; // -1 = numero original, si no indice del paso que lo produjo
  int ib;
};

struct CifCtx
{
  int target;
  int bestVal;
  int bestDiff;
  int bestCount;
  CifPaso best[CIF_MAX_STEPS];
  CifPaso cur[CIF_MAX_STEPS];
  uint32_t nodes;
  uint32_t deadline;
  bool done;
};

struct CifState
{
  bool init;
  bool tiene; // ya hay una cuenta calculada para pintar
  int nums[CIF_MAX_NUMBERS];
  int target;
  CifPaso pasos[CIF_MAX_STEPS]; // solo los pasos que de verdad se usan
  int nPasos;
  int valor;
  bool exacto;
  int ac, fa;
  unsigned long nextAt;
};

static CifState cf = {false};

// ---- Medida real de objetivos por segundo ----
static uint32_t cifWinN = 0;
static unsigned long cifWinT = 0;
static float cifRate = 0.0f;
static unsigned long cifSolveUs = 0;
static uint32_t cifSolveN = 0;

static inline void cif_candidate(CifCtx &c, int value, int steps)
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

static void cif_search(CifCtx &c, const int *vals, const int *ids, int n, int depth)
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
      int rest[CIF_MAX_NUMBERS];
      int restId[CIF_MAX_NUMBERS];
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
          vTaskDelay(1); // cede CPU al minero / watchdog
        }
        c.cur[depth] = {x, op, y, r, ix, iy};
        cif_candidate(c, r, depth + 1);
        if (c.done)
          return;
        if (m >= 1)
        {
          rest[m] = r;
          restId[m] = depth;
          cif_search(c, rest, restId, m + 1, depth + 1);
        }
      }
    }
  }
}

// Genera numeros y objetivo nuevos, busca la mejor cuenta y deja todo en cf
static void cifNuevaCuenta()
{
  static CifCtx c;
  for (int i = 0; i < CIF_MAX_NUMBERS; i++)
    cf.nums[i] = 1 + (esp_random() % 100);
  cf.target = 1 + (esp_random() % 1000);

  c.target = cf.target;
  c.bestVal = cf.nums[0];
  c.bestDiff = abs(cf.nums[0] - cf.target);
  c.bestCount = 0;
  c.nodes = 0;
  c.done = false;
  c.deadline = millis() + CIF_BUDGET_MS;
  for (int i = 0; i < CIF_MAX_NUMBERS && c.bestDiff != 0; i++)
  {
    int d = abs(cf.nums[i] - cf.target);
    if (d < c.bestDiff)
    {
      c.bestDiff = d;
      c.bestVal = cf.nums[i];
    }
  }
  if (c.bestDiff == 0)
    c.done = true;
  if (!c.done)
  {
    int ids0[CIF_MAX_NUMBERS];
    for (int k = 0; k < CIF_MAX_NUMBERS; k++)
      ids0[k] = -1;
    cif_search(c, cf.nums, ids0, CIF_MAX_NUMBERS, 0);
  }

  // Quedarse solo con los pasos que de verdad se usan
  bool usado[CIF_MAX_STEPS];
  for (int k = 0; k < CIF_MAX_STEPS; k++)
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
  cf.nPasos = 0;
  for (int k = 0; k < c.bestCount; k++)
    if (usado[k])
      cf.pasos[cf.nPasos++] = c.best[k];

  cf.valor = c.bestVal;
  cf.exacto = (c.bestVal == cf.target);
  if (cf.exacto)
    cf.ac++;
  else
    cf.fa++;
  cf.tiene = true;
}

static int tgCifJuego = 0, tgCifAc = 0, tgCifFa = 0; // juegos enviados a Telegram, aciertos y fallos

// Juega una cuenta del juego de las cifras y devuelve el texto para Telegram
String cifrasTelegram()
{
  CifState guardado = cf; // la pantalla de Cifras no se entera
  cifNuevaCuenta();
  tgCifJuego++;
  if (cf.exacto)
    tgCifAc++;
  else
    tgCifFa++;
  int total = tgCifAc + tgCifFa;
  float pAc = tgCifAc * 100.0f / total;
  float pFa = tgCifFa * 100.0f / total;

  String res = "... JUEGO " + String(tgCifJuego) + " DE LAS CIFRAS - ( 1 CADA " + tgTextoMinutos(tgMinutos) + " ) ...\n";
  res += "Números -> ";
  for (int i = 0; i < CIF_MAX_NUMBERS; i++)
  {
    res += String(cf.nums[i]);
    if (i < CIF_MAX_NUMBERS - 1)
      res += "  ";
  }
  res += "\nObjetivo -> " + String(cf.target) + "\n";
  for (int k = 0; k < cf.nPasos; k++)
  {
    const CifPaso &p = cf.pasos[k];
    char linea[40];
    snprintf(linea, sizeof(linea), "%d. %d %c %d = %d\n", k + 1, p.a, (p.op == '*') ? 'x' : p.op, p.b, p.r);
    res += linea;
  }
  if (cf.exacto)
    res += "¡ EXACTO !\n";
  else
    res += "No Exacto, Lo Más Cercano -> " + String(cf.valor) + " ( Dif " + String(abs(cf.valor - cf.target)) + " )\n";
  res += "Aciertos -> " + String(tgCifAc) + " ( " + String(pAc, 1) + "% )\n";
  res += "Fallos -> " + String(tgCifFa) + " ( " + String(pFa, 1) + "% )";
  cf = guardado;
  return res;
}

static void cifDrawRate()
{
  char b[12];
  if (cifRate >= 100.0f)
    snprintf(b, sizeof(b), "%.0f", cifRate);
  else
    snprintf(b, sizeof(b), "%.1f", cifRate);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextDatum(TR_DATUM);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextSize(2);
  tft.setTextPadding(72);
  tft.drawString(b, 316, 67);
  tft.setTextPadding(0);
  tft.setTextSize(1);
  tft.drawString("OBJ/S", 316, 83);
  tft.setTextDatum(TL_DATUM);
}

// Cuerpo de la pantalla (numeros, objetivo y resolucion). Deja libre la linea de arriba y el pie.
static void cifDrawAll()
{
  tft.fillRect(0, 23, 320, 129, TFT_BLACK);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextPadding(0);
  tft.drawFastHLine(0, 22, 320, TFT_DARKGREY);

  // Numeros seleccionados
  tft.setTextSize(1);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.drawString("NUMEROS", 4, 27);
  tft.setTextSize(2);
  tft.setTextDatum(MC_DATUM);
  for (int i = 0; i < CIF_MAX_NUMBERS; i++)
  {
    int x = 4 + i * 52;
    tft.drawRect(x, 38, 48, 24, TFT_CYAN);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.drawString(String(cf.nums[i]), x + 24, 51);
  }

  // Objetivo
  tft.setTextDatum(TL_DATUM);
  tft.setTextSize(2);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.drawString("OBJETIVO", 4, 70);
  tft.setTextSize(3);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.drawString(String(cf.target), 150, 67);
  cifDrawRate();
  tft.drawFastHLine(0, 92, 320, TFT_DARKGREY);

  // Resolucion paso a paso (2 columnas)
  tft.setTextSize(1);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  if (cf.nPasos == 0)
  {
    tft.drawString("Sin Operaciones: Ya Hay Un Numero Asi", 4, 98);
  }
  else
  {
    char b[32];
    for (int i = 0; i < cf.nPasos; i++)
    {
      snprintf(b, sizeof(b), "%d) %d %c %d = %d", i + 1, cf.pasos[i].a, cf.pasos[i].op, cf.pasos[i].b, cf.pasos[i].r);
      tft.drawString(b, 4 + (i % 2) * 160, 98 + (i / 2) * 12);
    }
  }

  // Resultado
  char r[40];
  tft.setTextSize(2);
  if (cf.exacto)
  {
    snprintf(r, sizeof(r), "= %d  EXACTO", cf.valor);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
  }
  else
  {
    snprintf(r, sizeof(r), "= %d  DIF %d", cf.valor, abs(cf.valor - cf.target));
    tft.setTextColor(TFT_ORANGE, TFT_BLACK);
  }
  tft.drawString(r, 4, 134);
  tft.setTextSize(1);
}

// Linea de arriba: hora a la izquierda, hashrate a la derecha
static void cifDrawTop(const char *hora, const char *hash)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextPadding(110);
  tft.setTextDatum(TL_DATUM);
  tft.drawString(hora, 4, 4);
  char b[24];
  snprintf(b, sizeof(b), "%s KH/s", hash);
  tft.setTextPadding(190);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(b, 316, 4);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

// Pie: aciertos / fallos y porcentaje
static bool cifFootChico = false;

static void cifDrawFoot()
{
  char izq[40], der[16];
  int tot = cf.ac + cf.fa;
  float pct = tot > 0 ? (cf.ac * 100.0f) / tot : 0.0f;
  snprintf(izq, sizeof(izq), "AC %d FA %d", cf.ac, cf.fa);
  snprintf(der, sizeof(der), "%.1f%%", pct);

  bool chico = strlen(izq) > 20; // tamano 2 solo cabe hasta 20 caracteres
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  if (chico != cifFootChico)
  {
    cifFootChico = chico;
    tft.fillRect(0, 152, 244, 18, TFT_BLACK); // borra los restos del otro tamano
  }
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextPadding(240);
  tft.setTextDatum(TL_DATUM);
  tft.setTextSize(chico ? 1 : 2);
  tft.drawString(izq, 4, chico ? 157 : 153);
  tft.setTextSize(2);
  tft.setTextPadding(72);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(der, 316, 153);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

// Misma logica tactil que Pong/Life/Krakout. Devuelve true si hay que salir de la tanda.
static bool cifTouch(unsigned long now)
{
  int16_t t_x, t_y;
  if (!touch.getXY(t_x, t_y))
    return false;
  previousTouchMillis = now;
  autoPantallas = false;
  bloqueAvisoActivo = false;
  if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
  {
    cartelNoToques();
    hasChangedScreen = true;
  }
  else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
  {
    esp32_2432S028R_AlternateScreenState();
  }
  else if (t_x > 160)
  {
    currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
  }
  else
  {
    currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
    if (currentDisplayDriver->current_cyclic_screen < 0)
      currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
  }
  return true;
}

void esp32_2432S028R_CifrasScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!cf.init)
  {
    cf.init = true;
    cf.tiene = false;
    cf.ac = cf.fa = 0;
    cf.nextAt = millis();
    cifRate = 0.0f;
    cifWinN = 0;
    cifSolveUs = 0;
    cifSolveN = 0;
    redraw = true;
  }

  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    if (cf.tiene)
      cifDrawAll();
  }
  printPoolData(); // barra de criptos de abajo
  hasChangedScreen = false;

  char hashStr[16];
  char horaStr[9];
  snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
  {
    uint32_t ep = (uint32_t)timeClient.getEpochTime();
    struct tm ti_buf;
    m8axGmtime((uint32_t)ep, &ti_buf);
    struct tm *ti = &ti_buf;
    snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d", ti->tm_hour, ti->tm_min, ti->tm_sec);
  }
  cifDrawTop(horaStr, hashStr);
  cifDrawFoot();

  unsigned long start = millis();
  cifWinT = start;
  cifWinN = 0;
  unsigned long lastMining = start;
  unsigned long lastTouchChk = 0;
  pongLeds(false);

  while (millis() - start < CIF_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Tactil ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      if (cifTouch(now))
        break;
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    // ---- Cuenta nueva (la busqueda cede CPU con vTaskDelay, no bloquea al minero) ----
    if (m8axPlazoVencido(now, cf.nextAt))
    {
      unsigned long t0 = micros();
      cifNuevaCuenta();
      cifSolveUs += micros() - t0;
      cifSolveN++;
      cifWinN++;
      cifDrawAll();
      cifDrawFoot();
      ledFlash(!cf.exacto, cf.exacto, false, LED_FLASH_MS);
      // ---- INFORMACION DE LA CUENTA POR SERIAL ----
      Serial.printf("M8AX - Cifras %d %d %d %d %d %d -> OBJETIVO %d\n",
                    cf.nums[0], cf.nums[1], cf.nums[2],
                    cf.nums[3], cf.nums[4], cf.nums[5],
                    cf.target);

      // Mostrar operaciones realizadas
      if (cf.nPasos == 0)
      {
        Serial.printf("M8AX - Sin Operaciones: Resultado %d\n", cf.valor);
      }
      else
      {
        for (int i = 0; i < cf.nPasos; i++)
        {
          Serial.printf("M8AX - %d) %d %c %d = %d\n",
                        i + 1,
                        cf.pasos[i].a,
                        cf.pasos[i].op,
                        cf.pasos[i].b,
                        cf.pasos[i].r);
        }
      }
      Serial.printf("M8AX - RESULTADO %d (%s)\n",
                    cf.valor,
                    cf.exacto ? "EXACTO" : "DIF");
      cf.nextAt = millis() + CIF_PAUSA_MS;
    }

    // ---- Hora y hashrate cada segundo ----
    if (now - lastMining >= 1000)
    {
      lastMining = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
      uint32_t ep = (uint32_t)timeClient.getEpochTime();
      struct tm ti_buf;
      m8axGmtime((uint32_t)ep, &ti_buf);
      struct tm *ti = &ti_buf;
      snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d", ti->tm_hour, ti->tm_min, ti->tm_sec);
      cifDrawTop(horaStr, hashStr);
      unsigned long dtW = now - cifWinT;
      cifRate = cifWinN * 1000.0f / (float)dtW;
      Serial.printf("M8AX - Cifras: %.1f Obj/s Reales | %.1f Obj/s Solo Busqueda\n",
                    cifRate,
                    cifSolveUs ? (float)cifSolveN * 1000000.0f / (float)cifSolveUs : 0.0f);
      cifWinN = 0;
      cifSolveN = 0;
      cifSolveUs = 0;
      cifWinT = now;
      cifDrawRate();
    }
    webAtender();
    delay(10);
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp(), obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/********************************************************************************************
 *  PANTALLA LLUVIA MATRIX (HEX) - Columnas de digitos hexadecimales cayendo como en Matrix
 ********************************************************************************************/
#define RAIN_COLS 40       // 320 / 8
#define RAIN_ROWS 19       // 152 / 8 ( abajo quedan 18 px para los textos )
#define RAIN_CW 8          // ancho de celda en pixeles
#define RAIN_CH 8          // alto de celda en pixeles
#define RAIN_SLICE_MS 5000 // tandas largas, como en Life / Pong
#define RAIN_MIN_LEN 8     // longitud minima de la estela ( no bajar de 8 )
#define RAIN_MAX_LEN 17    // longitud maxima de la estela ( no pasar de 19 )
#define RAIN_STEP_MIN 70   // ms por paso de la gota mas rapida
#define RAIN_STEP_VAR 150  // hasta cuantos ms mas lenta puede ser ( mas numero = mas calma )

struct RainCol
{
  bool active;
  int16_t head;    // fila de la cabeza ( -1 = todavia no ha entrado, puede pasarse del final )
  uint8_t len;     // longitud de la estela
  uint16_t stepMs; // ms entre pasos ( velocidad de esta gota )
  uint32_t nextAt; // cuando toca el siguiente paso
};

static RainCol rainCols[RAIN_COLS];
static char rainCells[RAIN_ROWS][RAIN_COLS];
static bool rainInit = false;
static const char RAIN_HEX[] = "0123456789ABCDEF";
static const uint16_t RAIN_COLORS[] = {0xFFFF, 0xAFE5, 0x07E0, 0x03E0, 0x0200}; // blanco, lima, verde, verde medio, verde oscuro

static uint16_t rainColor(int off)
{
  if (off <= 0)
    return RAIN_COLORS[0];
  if (off == 1)
    return RAIN_COLORS[1];
  if (off <= 3)
    return RAIN_COLORS[2];
  if (off <= 6)
    return RAIN_COLORS[3];
  return RAIN_COLORS[4];
}

static void rainDrawCell(int row, int col, uint16_t color)
{
  if (row < 0 || row >= RAIN_ROWS)
    return;
  char s[2] = {rainCells[row][col], 0};
  tft.setTextColor(color, TFT_BLACK);
  tft.drawString(s, col * RAIN_CW + 1, row * RAIN_CH);
}

static void rainEraseCell(int row, int col)
{
  if (row < 0 || row >= RAIN_ROWS)
    return;
  tft.fillRect(col * RAIN_CW, row * RAIN_CH, RAIN_CW, RAIN_CH, TFT_BLACK);
}

static void rainSpawn(int c, uint32_t now)
{
  RainCol &d = rainCols[c];
  d.active = true;
  d.head = -1;
  d.len = RAIN_MIN_LEN + esp_random() % (RAIN_MAX_LEN - RAIN_MIN_LEN + 1);
  d.stepMs = RAIN_STEP_MIN + esp_random() % RAIN_STEP_VAR;
  d.nextAt = now;
}

// Un paso de una gota: solo se repintan las celdas que cambian de color ( 5 ) y la que se borra ( 1 )
static void rainStep(int c)
{
  RainCol &d = rainCols[c];
  d.head++;
  int h = d.head;
  if (h >= 0 && h < RAIN_ROWS)
    rainCells[h][c] = RAIN_HEX[esp_random() & 15];

  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextDatum(TL_DATUM);
  tft.setTextPadding(0);

  static const int offs[] = {0, 1, 2, 4, 7};
  for (int k = 0; k < 5; k++)
  {
    int off = offs[k];
    if (off >= d.len)
      break;
    int row = h - off;
    if (row < 0 || row >= RAIN_ROWS)
      continue;
    if (off == 1 && (esp_random() % 5) == 0)
      rainCells[row][c] = RAIN_HEX[esp_random() & 15]; // pequeño centelleo
    rainDrawCell(row, c, rainColor(off));
  }
  rainEraseCell(h - d.len, c);
}

void esp32_2432S028R_RainScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!rainInit)
  {
    rainInit = true;
    redraw = true;
  }

  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    memset(rainCells, ' ', sizeof(rainCells));
    unsigned long t0 = millis();
    for (int c = 0; c < RAIN_COLS; c++)
    {
      rainCols[c].active = false;
      rainCols[c].nextAt = t0 + esp_random() % 3000; // entran escalonadas, la lluvia "se va llenando"
    }
  }
  printPoolData(); // pie de las criptos (solo se repinta cuando toca)
  hasChangedScreen = false;

  char hashStr[16];
  snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
  char izq[24], der[24];
  char lastIzq[24] = "", lastDer[24] = "";

  unsigned long start = millis();
  unsigned long lastHud = 0;
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  pongLeds(false); // LEDs apagados para dormir
  unsigned long ledApagarEn = 0;
  unsigned long ledUlt = 0;

  while (millis() - start < RAIN_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Tactil (misma logica que esp32_2432S028R_DoLedStuff) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    if (ledApagarEn && m8axPlazoVencido(now, ledApagarEn))
    {
      pongLeds(false);
      ledApagarEn = 0;
    }

    // ---- Lluvia: cada columna avanza a su ritmo ----
    for (int c = 0; c < RAIN_COLS; c++)
    {
      RainCol &d = rainCols[c];
      if (!m8axPlazoVencido(now, d.nextAt))
        continue;
      if (!d.active)
      {
        rainSpawn(c, now); // el primer paso se da en la vuelta siguiente
        continue;
      }
      rainStep(c);
      if (now - ledUlt >= 80)
      {
        pongLeds(false);
        digitalWrite(LED_PIN_G, LOW);
        ledApagarEn = now + 15;
        ledUlt = now;
      }
      d.nextAt = now + d.stepMs;
      if (d.head - d.len >= RAIN_ROWS) // la estela ya ha salido entera por abajo
      {
        d.active = false;
        d.nextAt = now + 300 + esp_random() % 3000; // descansa un rato antes de volver a caer
      }
    }

    // ---- Hashrate (cada segundo) ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
    }

    // ---- Textos de abajo ----
    if (now - lastHud >= 200)
    {
      lastHud = now;
      snprintf(izq, sizeof(izq), "LLUVIA M.HEX");
      snprintf(der, sizeof(der), "%s KH/s", hashStr);
      if (strcmp(izq, lastIzq) != 0 || strcmp(der, lastDer) != 0)
      {
        lifeDrawHud(izq, der);
        strcpy(lastIzq, izq);
        strcpy(lastDer, der);
      }
    }
    webAtender();
    delay(10);
  }

  pongLeds(false); // por si salimos con los LEDs encendidos
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria(), obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: SNAKE CPU - Pantalla para ESP32_2432S028R
 *   ------------------------------------------------------
 *
 *   La CPU juega sola a la serpiente en un campo de 40x15 casillas. Cada vez que tiene que moverse busca el
 *   camino más corto hasta la comida, pero antes de seguirlo comprueba, imaginando que ya se la ha comido,
 *   que la cabeza todavía podría llegar hasta su propia cola. Si es así, va a por ella; si no, se queda
 *   dando vueltas por el sitio libre, alejándose de la comida, hasta que se abre un camino seguro. Gracias
 *   a eso aguanta mucho más de lo que parece y suele pasar de 100 casillas sin encerrarse.
 *
 *   Para que no juegue perfecta eternamente, de vez en cuando (más a menudo cuanto más larga es) se mueve
 *   a una casilla libre cualquiera sin mirar si es segura, y tarde o temprano se encierra sola, sale GAME
 *   OVER y empieza otra partida xD... También se rinde si pasa demasiado tiempo sin comer, por si se pone
 *   a dar vueltas sin fin.
 *
 *   Arriba a la izquierda la hora y arriba a la derecha el hashrate, como en las demás. Abajo a la
 *   izquierda la longitud y el récord, y a la derecha las partidas jugadas. Cada comida hace un destello
 *   verde en el LED y cada GAME OVER uno rojo.
 *
 *   Memoria: al arrancar el minero no ocupa NADA. Las tablas (unos 6 KB: la serpiente, el mapa y las de la
 *   búsqueda de caminos) se piden con malloc al entrar en la pantalla y se liberan al salir a otra, como en
 *   el ajedrez. Solo quedan fijos el récord y las partidas (8 bytes). Al volver a la pantalla empieza una
 *   partida nueva. Si no hubiera RAM para las tablas, se salta la pantalla sin pintar nada.
 *
 *   Para activarla hay que pegar este bloque antes de analiCadaSegundo y meter esp32_2432S028R_SnakeScreen
 *   en el array esp32_2432S028RCyclicScreens[].
 *
 ****************************************************************************************************************/

#define SNK_C 8 // lado de cada casilla
#define SNK_COLS 40
#define SNK_ROWS 15
#define SNK_N (SNK_COLS * SNK_ROWS)
#define SNK_FX 0
#define SNK_FY 29
#define SNK_LARGO0 3
#define SNK_PASO_MS 40
#define SNK_FIN_MS 3000    // lo que se queda el GAME OVER antes de empezar otra partida
#define SNK_SLICE_MS 5000  // tandas largas, como en las demás
#define SNK_ERR 20         // fallos por mil en cada paso (se le suma largo / 2)
#define SNK_SIN_COMER 1200 // pasos seguidos sin comer antes de rendirse

struct SnkMem
{
  uint8_t estado; // 0 jugando, 1 partida terminada
  bool gana;
  uint16_t cuerpo[SNK_N]; // anillo: de la cola a la cabeza
  uint16_t cola;
  uint16_t largo;
  uint16_t comida;
  uint16_t sinComer;
  uint8_t ocupa[SNK_N];
  unsigned long finAt;
  uint16_t fila[SNK_N];
  uint16_t dist[SNK_N];
  uint16_t camino[SNK_N];
  uint8_t virt[SNK_N];
};
static SnkMem *snkM = NULL;
static uint32_t snkRecord = 0;
static uint32_t snkPartidas = 0;

static inline int snkElem(int i)
{
  return snkM->cuerpo[(snkM->cola + i) % SNK_N];
}

static int snkVecino(int c, int d)
{
  int x = c % SNK_COLS, y = c / SNK_COLS;
  switch (d)
  {
  case 0:
    y--;
    break;
  case 1:
    x++;
    break;
  case 2:
    y++;
    break;
  default:
    x--;
    break;
  }
  if (x < 0 || x >= SNK_COLS || y < 0 || y >= SNK_ROWS)
    return -1;
  return y * SNK_COLS + x;
}

// Distancias desde una casilla sin cruzar las bloqueadas. Las que no se alcanzan quedan en 0xFFFF
static void snkBfs(const uint8_t *bloq, int desde)
{
  for (int i = 0; i < SNK_N; i++)
    snkM->dist[i] = 0xFFFF;
  int ini = 0, fin = 0;
  snkM->fila[fin++] = desde;
  snkM->dist[desde] = 0;
  while (ini < fin)
  {
    int c = snkM->fila[ini++];
    for (int d = 0; d < 4; d++)
    {
      int n = snkVecino(c, d);
      if (n < 0 || snkM->dist[n] != 0xFFFF || bloq[n])
        continue;
      snkM->dist[n] = snkM->dist[c] + 1;
      snkM->fila[fin++] = n;
    }
  }
}

// Reconstruye en snkM->camino el camino hasta una casilla, tras un snkBfs. Devuelve los pasos, -1 si no llega
static int snkCaminoA(int hasta)
{
  if (snkM->dist[hasta] == 0xFFFF)
    return -1;
  int L = snkM->dist[hasta];
  int c = hasta;
  for (int k = L - 1; k >= 0; k--)
  {
    snkM->camino[k] = c;
    for (int d = 0; d < 4; d++)
    {
      int n = snkVecino(c, d);
      if (n >= 0 && snkM->dist[n] == k)
      {
        c = n;
        break;
      }
    }
  }
  return L;
}

// Tras seguir el camino de L pasos y comerse la comida, ¿la cabeza todavía llega a la cola?
static bool snkSegura(int L)
{
  int largo = snkM->largo;
  memset(snkM->virt, 0, sizeof(snkM->virt));
  for (int i = L - 1; i < largo + L; i++)
    snkM->virt[i < largo ? snkElem(i) : snkM->camino[i - largo]] = 1;
  int cabeza = snkM->camino[L - 1];
  int cola = (L - 1 < largo) ? snkElem(L - 1) : snkM->camino[L - 1 - largo];
  snkM->virt[cola] = 0;
  snkBfs(snkM->virt, cabeza);
  return snkM->dist[cola] != 0xFFFF;
}

// Lo mismo para un solo paso sin comer
static bool snkSalidaLibre(int n)
{
  if (snkM->largo < 2)
    return true;
  memset(snkM->virt, 0, sizeof(snkM->virt));
  for (int i = 1; i < snkM->largo; i++)
    snkM->virt[snkElem(i)] = 1;
  snkM->virt[n] = 1;
  int cola = snkElem(1);
  snkM->virt[cola] = 0;
  snkBfs(snkM->virt, n);
  return snkM->dist[cola] != 0xFFFF;
}

// Casilla a la que va la cabeza. -1 = no tiene a dónde ir
static int snkElige()
{
  int cabeza = snkElem(snkM->largo - 1);
  int cola = snkElem(0);
  int cand[4], nc = 0;
  for (int d = 0; d < 4; d++)
  {
    int n = snkVecino(cabeza, d);
    if (n >= 0 && (!snkM->ocupa[n] || n == cola))
      cand[nc++] = n;
  }
  if (!nc)
    return -1;

  if ((int)(esp_random() % 1000) < SNK_ERR + snkM->largo / 2)
    return cand[esp_random() % nc];

  memcpy(snkM->virt, snkM->ocupa, sizeof(snkM->virt));
  snkBfs(snkM->virt, cabeza);
  int L = snkCaminoA(snkM->comida);
  if (L > 0 && snkSegura(L))
    return snkM->camino[0];

  int mejor = -1, mejorD = -1;
  for (int i = 0; i < nc; i++)
  {
    if (!snkSalidaLibre(cand[i]))
      continue;
    int d = abs(cand[i] % SNK_COLS - snkM->comida % SNK_COLS) + abs(cand[i] / SNK_COLS - snkM->comida / SNK_COLS);
    if (d > mejorD)
    {
      mejorD = d;
      mejor = cand[i];
    }
  }
  return mejor >= 0 ? mejor : cand[0];
}

static void snkCelda(int c, uint16_t col)
{
  tft.fillRect(SNK_FX + (c % SNK_COLS) * SNK_C, SNK_FY + (c / SNK_COLS) * SNK_C, SNK_C - 1, SNK_C - 1, col);
}

static void snkFoot()
{
  char izq[24], der[16];
  uint32_t rec = snkRecord > snkM->largo ? snkRecord : snkM->largo;
  snprintf(izq, sizeof(izq), "LON %u REC %lu", snkM->largo, (unsigned long)rec);
  snprintf(der, sizeof(der), "PART %lu", (unsigned long)snkPartidas);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextPadding(190);
  tft.setTextDatum(TL_DATUM);
  tft.drawString(izq, 4, 153);
  tft.setTextPadding(120);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(der, 316, 153);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

static void snkTextoFin()
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(3);
  tft.setTextPadding(0);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(snkM->gana ? TFT_GREEN : TFT_RED, TFT_BLACK);
  tft.drawString(snkM->gana ? "LLENO!" : "GAME OVER", 160, SNK_FY + SNK_ROWS * SNK_C / 2);
  tft.setTextDatum(TL_DATUM);
}

static void snkPintaTodo()
{
  tft.fillRect(0, 26, 320, 126, TFT_BLACK);
  tft.drawFastHLine(0, 27, 320, TFT_DARKGREY);
  tft.drawFastHLine(0, SNK_FY + SNK_ROWS * SNK_C, 320, TFT_DARKGREY);
  for (int i = 0; i < snkM->largo - 1; i++)
    snkCelda(snkElem(i), TFT_GREEN);
  snkCelda(snkElem(snkM->largo - 1), TFT_WHITE);
  snkCelda(snkM->comida, TFT_RED);
  if (snkM->estado)
    snkTextoFin();
  snkFoot();
}

static void snkNuevaComida()
{
  int k = esp_random() % (SNK_N - snkM->largo);
  for (int c = 0; c < SNK_N; c++)
  {
    if (!snkM->ocupa[c] && k-- == 0)
    {
      snkM->comida = c;
      return;
    }
  }
}

static void snkNueva()
{
  memset(snkM->ocupa, 0, sizeof(snkM->ocupa));
  snkM->largo = SNK_LARGO0;
  snkM->cola = 0;
  for (int i = 0; i < snkM->largo; i++)
  {
    int c = (SNK_ROWS / 2) * SNK_COLS + 10 + i;
    snkM->cuerpo[i] = c;
    snkM->ocupa[c] = 1;
  }
  snkM->estado = 0;
  snkM->gana = false;
  snkM->sinComer = 0;
  snkNuevaComida();
}

static void snkFin(bool gana)
{
  snkM->estado = 1;
  snkM->gana = gana;
  snkM->finAt = millis();
  if (snkM->largo > snkRecord)
    snkRecord = snkM->largo;
  snkPartidas++;
  snkTextoFin();
  snkFoot();
  Serial.printf("M8AX - Snake: Partida %lu | Longitud %u | Record %lu\n",
                (unsigned long)snkPartidas, snkM->largo, (unsigned long)snkRecord);
  ledFlash(!gana, gana, false, 150);
}

static void snkPaso()
{
  int n = snkElige();
  if (n < 0)
  {
    snkFin(false);
    return;
  }
  int cabeza = snkElem(snkM->largo - 1);
  bool come = (n == snkM->comida);
  int pos = (snkM->cola + snkM->largo) % SNK_N;
  int libre = -1;
  if (come)
    snkM->largo++;
  else
  {
    libre = snkM->cuerpo[snkM->cola];
    snkM->ocupa[libre] = 0;
    snkM->cola = (snkM->cola + 1) % SNK_N;
  }
  snkM->cuerpo[pos] = n;
  snkM->ocupa[n] = 1;

  snkCelda(cabeza, TFT_GREEN);
  if (libre >= 0 && libre != n)
    snkCelda(libre, TFT_BLACK);
  snkCelda(n, TFT_WHITE);

  if (come)
  {
    snkM->sinComer = 0;
    if (snkM->largo >= SNK_N - 1)
    {
      snkFin(true);
      return;
    }
    snkNuevaComida();
    snkCelda(snkM->comida, TFT_RED);
    snkFoot();
    ledFlash(false, true, false, LED_FLASH_MS);
  }
  else if (++snkM->sinComer > SNK_SIN_COMER)
    snkFin(false);
}

void esp32_2432S028R_SnakeScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!snkM)
  {
    liberaPantallasMem();
    snkM = (SnkMem *)malloc(sizeof(SnkMem));
    if (!snkM)
    {
      Serial.println("M8AX - Snake: No Hay RAM Libre");
      delay(1000);
      return;
    }
    memset(snkM, 0, sizeof(SnkMem));
    snkNueva();
    redraw = true;
  }
  const int snkMiPantalla = currentDisplayDriver->current_cyclic_screen;
  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    snkPintaTodo();
  }
  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;

  char horaStr[9] = "";
  char lastHora[9] = "";
  char hashStr[16];
  char lastHash[16] = "";

  unsigned long start = millis();
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  unsigned long siguiente = start;
  pongLeds(false);

  while (millis() - start < SNK_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil (misma lógica que el Pong) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }
    // ---- Partida ----
    if (!snkM->estado)
    {
      if (m8axPlazoVencido(now, siguiente))
      {
        snkPaso();
        siguiente = millis() + SNK_PASO_MS;
      }
    }
    else if (now - snkM->finAt >= SNK_FIN_MS)
    {
      snkNueva();
      snkPintaTodo();
      siguiente = millis() + SNK_PASO_MS;
    }

    // ---- Hora (izquierda) y hashrate (derecha), arriba como en las demás ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
      uint32_t epoch = (uint32_t)timeClient.getEpochTime();
      struct tm ti_buf;
      m8axGmtime((uint32_t)epoch, &ti_buf);
      struct tm *ti = &ti_buf;
      snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d", ti->tm_hour, ti->tm_min, ti->tm_sec);
      if (strcmp(horaStr, lastHora) != 0 || strcmp(hashStr, lastHash) != 0)
      {
        pongDrawHud(hashStr, horaStr);
        strcpy(lastHora, horaStr);
        strcpy(lastHash, hashStr);
      }
    }
    webAtender();
    delay(5);
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  if (currentDisplayDriver->current_cyclic_screen != snkMiPantalla)
  {
    free(snkM);
    snkM = NULL;
  }

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: GALAXIAN CPU - Pantalla para ESP32_2432S028R
 *   ----------------------------------------------------------
 *
 *   La CPU juega sola al Galaxian: una formación de 8x5 marcianos que se mueve de lado a lado y de vez en
 *   cuando se lanzan en picado contra la nave, disparando por el camino. La nave decide ella sola: si hay un
 *   disparo o un marciano en picado cerca se aparta, y si no se coloca debajo del marciano que más le
 *   conviene (adelantándose a donde estará cuando llegue la bala) y dispara. Cada oleada es un poco más
 *   rápida y pica más a menudo, y como la CPU esquiva peor cuanto más avanza el juego, tarde o temprano la
 *   matan. Tiene 3 vidas; al perder la última sale GAME OVER y empieza otra partida xD...
 *
 *   Arriba a la izquierda la hora y arriba a la derecha el hashrate, como en las demás. Abajo van los
 *   puntos, la oleada, las vidas y el récord.
 *
 *   LED: disparo = rojo corto, marciano destruido = verde, y si matan a la nave se encienden los tres a la vez.
 *
 *   Memoria: al arrancar el minero no ocupa NADA. Las tablas (poco más de 1 KB) se piden con malloc al entrar
 *   en la pantalla y se liberan al salir a otra, como en el ajedrez. Solo quedan fijos el récord y las
 *   partidas (8 bytes). Si no hubiera RAM, se salta la pantalla sin pintar nada.
 *
 *   Para activarla hay que pegar este bloque antes de analiCadaSegundo y meter
 *   esp32_2432S028R_GalaxianScreen en el array esp32_2432S028RCyclicScreens[].
 *
 ****************************************************************************************************************/

#define GAL_COLS 8
#define GAL_ROWS 5
#define GAL_N (GAL_COLS * GAL_ROWS)
#define GAL_DX 26
#define GAL_DY 12
#define GAL_AW 12
#define GAL_AH 7
#define GAL_FY 36
#define GAL_FXMIN 4
#define GAL_FXMAX 122
#define GAL_TOP 28
#define GAL_SHIPY 146
#define GAL_SW 13
#define GAL_SH 8
#define GAL_FRAME_MS 25
#define GAL_FIN_MS 3000
#define GAL_SLICE_MS 5000 // tandas largas, como en las demás
#define GAL_VIDAS 3
#define GAL_MAXB 3
#define GAL_MAXE 5
#define GAL_MAXX 6

struct GalAlien
{
  int x, y;   // donde está
  int dx, dy; // donde se pintó la última vez
  int x0;
  float ph;
  uint8_t vivo, modo, amp; // modo: 0 formación, 1 picando, 2 volviendo
};

struct GalBala
{
  int x, y;
  bool on;
};

struct GalExp
{
  int x, y, w, h, ttl;
};

struct GalMem
{
  GalAlien al[GAL_N];
  GalBala bp[GAL_MAXB]; // las de la nave
  GalBala be[GAL_MAXE]; // las de los marcianos
  GalExp ex[GAL_MAXX];
  int fx, fdir;
  int nx, nxPintada;
  uint16_t nCol;
  uint8_t estado; // 0 jugando, 1 nave explotando, 2 game over, 3 oleada limpia
  uint8_t vidas, nivel, vivos, ledPrio;
  bool anim, sucio;
  uint32_t puntos, fr;
  unsigned long finAt, disparoAt, picadoAt, animAt, inmuneHasta, ledOff;
};
static GalMem *galM = NULL;
static uint32_t galRecord = 0;
static uint32_t galPartidas = 0;
static const uint16_t GAL_COL[GAL_ROWS] = {TFT_MAGENTA, TFT_ORANGE, TFT_CYAN, TFT_GREEN, TFT_SKYBLUE};

static void galLed(bool r, bool g, bool b, uint16_t ms, uint8_t prio)
{
  unsigned long now = millis();
  if (galM->ledOff && !m8axPlazoVencido(now, galM->ledOff) && prio < galM->ledPrio)
    return;
  digitalWrite(LED_PIN, r ? LOW : HIGH);
  digitalWrite(LED_PIN_G, g ? LOW : HIGH);
  digitalWrite(LED_PIN_B, b ? LOW : HIGH);
  galM->ledOff = now + ms;
  galM->ledPrio = prio;
}

static void galDibujaAlien(int x, int y, uint16_t c, bool f)
{
  tft.fillRect(x + 2, y, 8, 2, c);
  tft.fillRect(x, y + 2, 12, 3, c);
  tft.fillRect(x + 3, y + 2, 2, 1, TFT_BLACK);
  tft.fillRect(x + 7, y + 2, 2, 1, TFT_BLACK);
  if (f)
  {
    tft.fillRect(x, y + 5, 2, 2, c);
    tft.fillRect(x + 10, y + 5, 2, 2, c);
  }
  else
  {
    tft.fillRect(x + 2, y + 5, 2, 2, c);
    tft.fillRect(x + 8, y + 5, 2, 2, c);
  }
}

static void galDibujaNave(int x, uint16_t c)
{
  tft.fillRect(x + 5, GAL_SHIPY, 3, 2, c);
  tft.fillRect(x + 3, GAL_SHIPY + 2, 7, 2, c);
  tft.fillRect(x, GAL_SHIPY + 4, 13, 4, c);
}

static void galStatus()
{
  char b[64];
  uint32_t rec = (galM->puntos > galRecord) ? galM->puntos : galRecord;
  snprintf(b, sizeof(b), "PTS %06lu   NIV %02u   VIDAS %u   REC %06lu",
           (unsigned long)galM->puntos, galM->nivel, galM->vidas, (unsigned long)rec);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextDatum(TC_DATUM);
  tft.setTextPadding(312);
  tft.drawString(b, 160, 160);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

static void galTextoFin()
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(3);
  tft.setTextColor(TFT_RED, TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("GAME OVER", 160, 95);
  tft.setTextDatum(TL_DATUM);
  tft.setTextSize(1);
}

static void galExplota(int x, int y, int w, int h, int ttl)
{
  for (int i = 0; i < GAL_MAXX; i++)
    if (!galM->ex[i].ttl)
    {
      galM->ex[i] = {x, y, w, h, ttl};
      return;
    }
}

static void galExplosiones()
{
  for (int i = 0; i < GAL_MAXX; i++)
  {
    GalExp *e = &galM->ex[i];
    if (!e->ttl)
      continue;
    if (--e->ttl == 0)
    {
      tft.fillRect(e->x, e->y, e->w, e->h, TFT_BLACK);
      continue;
    }
    uint16_t c = (e->ttl & 1) ? TFT_YELLOW : TFT_RED;
    tft.fillRect(e->x + e->w / 3, e->y, e->w / 3, e->h, c);
    tft.fillRect(e->x, e->y + e->h / 3, e->w, e->h / 3, c);
  }
}

static void galOleada()
{
  galM->fx = 60;
  galM->fdir = 1;
  for (int i = 0; i < GAL_N; i++)
  {
    int hx = galM->fx + (i % GAL_COLS) * GAL_DX;
    int hy = GAL_FY + (i / GAL_COLS) * GAL_DY;
    galM->al[i] = {hx, hy, hx, hy, 0, 0.0f, 1, 0, 0};
  }
  for (int i = 0; i < GAL_MAXB; i++)
    galM->bp[i].on = false;
  for (int i = 0; i < GAL_MAXE; i++)
    galM->be[i].on = false;
  galM->vivos = GAL_N;
  galM->picadoAt = millis() + 1500;
}

static void galNueva()
{
  memset(galM, 0, sizeof(GalMem));
  galM->vidas = GAL_VIDAS;
  galM->nivel = 1;
  galM->nx = 150;
  galM->nxPintada = 150;
  galM->sucio = true;
  galOleada();
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(LED_PIN_G, HIGH);
  digitalWrite(LED_PIN_B, HIGH);
}

static void galPintaTodo()
{
  tft.fillRect(0, GAL_TOP, 320, 170 - GAL_TOP, TFT_BLACK);
  for (int i = 0; i < GAL_N; i++)
  {
    GalAlien *a = &galM->al[i];
    if (!a->vivo)
      continue;
    galDibujaAlien(a->x, a->y, GAL_COL[i / GAL_COLS], galM->anim);
    a->dx = a->x;
    a->dy = a->y;
  }
  if (galM->estado == 0 || galM->estado == 3)
  {
    galDibujaNave(galM->nx, TFT_WHITE);
    galM->nxPintada = galM->nx;
    galM->nCol = TFT_WHITE;
  }
  galStatus();
  if (galM->estado == 2)
    galTextoFin();
}

static void galDisparo()
{
  for (int i = 0; i < GAL_MAXB; i++)
    if (!galM->bp[i].on)
    {
      galM->bp[i] = {galM->nx + 6, GAL_SHIPY - 6, true};
      galM->disparoAt = millis() + 230;
      galLed(true, false, false, 45, 0);
      return;
    }
}

static void galDisparoEnemigo(GalAlien *a)
{
  for (int i = 0; i < GAL_MAXE; i++)
    if (!galM->be[i].on)
    {
      galM->be[i] = {a->x + 5, a->y + GAL_AH, true};
      return;
    }
}

static void galMata(int i, bool puntua)
{
  GalAlien *a = &galM->al[i];
  tft.fillRect(a->dx, a->dy, GAL_AW, GAL_AH, TFT_BLACK);
  galExplota(a->x, a->y, GAL_AW, GAL_AH, 6);
  a->vivo = 0;
  if (galM->vivos)
    galM->vivos--;
  if (puntua)
  {
    uint32_t pts = 10 * (GAL_ROWS - i / GAL_COLS);
    if (a->modo != 0)
      pts *= 3;
    galM->puntos += pts;
    galM->sucio = true;
    galLed(false, true, false, 110, 1);
  }
}

static void galNaveMuere()
{
  tft.fillRect(galM->nxPintada, GAL_SHIPY, GAL_SW, GAL_SH, TFT_BLACK);
  galExplota(galM->nxPintada - 4, GAL_SHIPY - 3, 21, 14, 16);
  galM->estado = 1;
  galM->finAt = millis();
  if (galM->vidas)
    galM->vidas--;
  galM->sucio = true;
  galLed(true, true, true, 450, 2);
}

static void galFin()
{
  galM->estado = 2;
  galM->finAt = millis();
  if (galM->puntos > galRecord)
    galRecord = galM->puntos;
  galPartidas++;
  Serial.printf("M8AX - Galaxian: Partida %lu | Puntos %lu | Oleada %u | Record %lu\n",
                (unsigned long)galPartidas, (unsigned long)galM->puntos, galM->nivel, (unsigned long)galRecord);
  galStatus();
  galTextoFin();
}

// Aquí decide la CPU: esquivar si hay peligro, y si no, apuntar y disparar
static void galIA(unsigned long now)
{
  int cx = galM->nx + 6;
  int ventana = 46 - galM->nivel * 3;
  if (ventana < 22)
    ventana = 22;
  int yPeor = -1, dPeor = 0;
  for (int i = 0; i < GAL_MAXE; i++)
  {
    GalBala *b = &galM->be[i];
    if (b->on && b->y > GAL_SHIPY - ventana && b->y < GAL_SHIPY + 4 && abs(b->x + 1 - cx) < 14 && b->y > yPeor)
    {
      yPeor = b->y;
      dPeor = b->x + 1 - cx;
    }
  }
  for (int i = 0; i < GAL_N; i++)
  {
    GalAlien *a = &galM->al[i];
    if (a->vivo && a->modo == 1 && a->y > GAL_SHIPY - ventana - 8 && abs(a->x + 6 - cx) < 20 && a->y > yPeor)
    {
      yPeor = a->y;
      dPeor = a->x + 6 - cx;
    }
  }

  int dir = 0, paso = 3;
  if (yPeor >= 0)
  {
    dir = (dPeor > 0) ? -1 : 1;
    if (dPeor == 0)
      dir = (cx > 160) ? -1 : 1;
    if ((galM->nx <= 3 && dir < 0) || (galM->nx >= 320 - GAL_SW - 3 && dir > 0))
      dir = -dir;
    paso = 4;
  }
  else
  {
    int mejor = -1, mejorD = 9999;
    for (int i = 0; i < GAL_N; i++)
    {
      GalAlien *a = &galM->al[i];
      if (!a->vivo)
        continue;
      int d = abs(a->x + 6 - cx);
      if (a->modo == 1 && a->y > 50)
        d -= 400;
      if (d < mejorD)
      {
        mejorD = d;
        mejor = i;
      }
    }
    if (mejor >= 0)
    {
      GalAlien *a = &galM->al[mejor];
      int lead = 0;
      if (a->modo == 0)
        lead = galM->fdir * ((galM->nivel > 3) ? 2 : 1) * ((GAL_SHIPY - a->y) / 6);
      int d = a->x + 6 + lead - cx;
      if (abs(d) > 3)
        dir = (d > 0) ? 1 : -1;
      if (abs(d) <= 5 && m8axPlazoVencido(now, galM->disparoAt))
        galDisparo();
    }
  }
  galM->nx += dir * paso;
  if (galM->nx < 2)
    galM->nx = 2;
  if (galM->nx > 320 - GAL_SW - 2)
    galM->nx = 320 - GAL_SW - 2;
}

static void galFrame(unsigned long now)
{
  galM->fr++;

  if (galM->estado == 2)
  {
    if (now - galM->finAt >= GAL_FIN_MS)
    {
      galNueva();
      galPintaTodo();
    }
    return;
  }
  if (galM->estado == 1 && now - galM->finAt >= 1200)
  {
    if (galM->vidas > 0)
    {
      galM->estado = 0;
      galM->nx = 150;
      galM->nxPintada = 150;
      galM->nCol = 0;
      galM->inmuneHasta = now + 1500;
    }
    else
    {
      galFin();
      return;
    }
  }
  if (galM->estado == 3 && now - galM->finAt >= 1200)
  {
    galM->nivel++;
    galOleada();
    galM->estado = 0;
    galM->sucio = true;
    galPintaTodo();
  }

  bool cambio = false;
  if (now - galM->animAt >= 350)
  {
    galM->anim = !galM->anim;
    galM->animAt = now;
    cambio = true;
  }

  int paso = (galM->nivel > 3) ? 2 : 1;
  galM->fx += galM->fdir * paso;
  if (galM->fx >= GAL_FXMAX)
  {
    galM->fx = GAL_FXMAX;
    galM->fdir = -1;
  }
  else if (galM->fx <= GAL_FXMIN)
  {
    galM->fx = GAL_FXMIN;
    galM->fdir = 1;
  }

  int cx = galM->nx + 6;
  bool vulnerable = (galM->estado == 0 && m8axPlazoVencido(now, galM->inmuneHasta));

  for (int i = 0; i < GAL_N; i++)
  {
    GalAlien *a = &galM->al[i];
    if (!a->vivo)
      continue;
    int hx = galM->fx + (i % GAL_COLS) * GAL_DX;
    int hy = GAL_FY + (i / GAL_COLS) * GAL_DY;
    if (a->modo == 0)
    {
      a->x = hx;
      a->y = hy;
    }
    else if (a->modo == 1)
    {
      a->y += (galM->nivel > 2) ? 3 : 2;
      a->ph += 0.11f;
      if (galM->nivel > 1 && (galM->fr & 1))
        a->x0 += (cx > a->x0 + 6) ? 1 : -1;
      int xx = a->x0 + (int)(a->amp * sinf(a->ph));
      if (xx < 0)
        xx = 0;
      if (xx > 308)
        xx = 308;
      a->x = xx;
      if (a->y > 98 && a->y < GAL_SHIPY - 24 && (int)(esp_random() % 1000) < 7 + galM->nivel * 2)
        galDisparoEnemigo(a);
      if (a->y >= GAL_SHIPY + 2)
      {
        a->modo = 2;
        a->x = hx;
        a->y = GAL_TOP;
      }
    }
    else
    {
      a->x = hx;
      a->y += 2;
      if (a->y >= hy)
      {
        a->y = hy;
        a->modo = 0;
      }
    }
    if (a->modo == 1 && vulnerable && a->x + GAL_AW > galM->nx && a->x < galM->nx + GAL_SW && a->y + GAL_AH > GAL_SHIPY)
    {
      galMata(i, false);
      galNaveMuere();
      vulnerable = false;
      continue;
    }
    if (cambio || a->x != a->dx || a->y != a->dy)
    {
      tft.fillRect(a->dx, a->dy, GAL_AW, GAL_AH, TFT_BLACK);
      galDibujaAlien(a->x, a->y, GAL_COL[i / GAL_COLS], galM->anim);
      a->dx = a->x;
      a->dy = a->y;
    }
  }

  if (galM->estado != 3 && m8axPlazoVencido(now, galM->picadoAt))
  {
    int picando = 0;
    for (int i = 0; i < GAL_N; i++)
      if (galM->al[i].vivo && galM->al[i].modo == 1)
        picando++;
    int maxPicando = 1 + galM->nivel / 2;
    if (maxPicando > 4)
      maxPicando = 4;
    if (picando < maxPicando)
    {
      for (int t = 0; t < 10; t++)
      {
        GalAlien *a = &galM->al[esp_random() % GAL_N];
        if (a->vivo && a->modo == 0)
        {
          a->modo = 1;
          a->x0 = a->x;
          a->ph = 0.0f;
          a->amp = 18 + esp_random() % 24;
          break;
        }
      }
    }
    int base = 1700 - galM->nivel * 170;
    if (base < 450)
      base = 450;
    galM->picadoAt = now + base + esp_random() % 500;
  }

  if (galM->estado == 0 || galM->estado == 3)
  {
    if (galM->estado == 0)
      galIA(now);
    uint16_t col = (!m8axPlazoVencido(now, galM->inmuneHasta)) ? TFT_CYAN : TFT_WHITE;
    if (galM->nx != galM->nxPintada || col != galM->nCol)
    {
      tft.fillRect(galM->nxPintada, GAL_SHIPY, GAL_SW, GAL_SH, TFT_BLACK);
      galDibujaNave(galM->nx, col);
      galM->nxPintada = galM->nx;
      galM->nCol = col;
    }
  }

  for (int i = 0; i < GAL_MAXB; i++)
  {
    GalBala *b = &galM->bp[i];
    if (!b->on)
      continue;
    tft.fillRect(b->x, b->y, 2, 6, TFT_BLACK);
    b->y -= 6;
    if (b->y < GAL_TOP)
    {
      b->on = false;
      continue;
    }
    for (int j = 0; j < GAL_N; j++)
    {
      GalAlien *a = &galM->al[j];
      if (a->vivo && b->x + 1 >= a->x && b->x <= a->x + GAL_AW - 1 && b->y <= a->y + GAL_AH - 1 && b->y + 5 >= a->y)
      {
        galMata(j, true);
        b->on = false;
        break;
      }
    }
    if (b->on)
      tft.fillRect(b->x, b->y, 2, 6, TFT_YELLOW);
  }

  for (int i = 0; i < GAL_MAXE; i++)
  {
    GalBala *b = &galM->be[i];
    if (!b->on)
      continue;
    tft.fillRect(b->x, b->y, 2, 5, TFT_BLACK);
    b->y += (galM->nivel > 3) ? 4 : 3;
    if (b->y > GAL_SHIPY + GAL_SH)
    {
      b->on = false;
      continue;
    }
    if (vulnerable && b->x + 1 >= galM->nx && b->x <= galM->nx + GAL_SW - 1 && b->y + 4 >= GAL_SHIPY)
    {
      b->on = false;
      galNaveMuere();
      vulnerable = false;
      continue;
    }
    tft.fillRect(b->x, b->y, 2, 5, TFT_RED);
  }

  galExplosiones();

  if (galM->vivos == 0 && galM->estado == 0)
  {
    galM->estado = 3;
    galM->finAt = now;
  }
  if (galM->sucio)
  {
    galStatus();
    galM->sucio = false;
  }
}

void esp32_2432S028R_GalaxianScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!galM)
  {
    liberaPantallasMem();
    galM = (GalMem *)malloc(sizeof(GalMem));
    if (!galM)
    {
      Serial.println("M8AX - Galaxian: No Hay RAM Libre");
      delay(1000);
      return;
    }
    galNueva();
    redraw = true;
  }
  const int galMiPantalla = currentDisplayDriver->current_cyclic_screen;
  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    galPintaTodo();
  }
  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;

  char horaStr[9] = "";
  char lastHora[9] = "";
  char hashStr[16];
  char lastHash[16] = "";

  unsigned long start = millis();
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  unsigned long siguiente = start;
  pongLeds(false);
  galM->ledOff = 0;

  while (millis() - start < GAL_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil (misma lógica que el Pong) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }
    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }
    if (galM->ledOff && m8axPlazoVencido(now, galM->ledOff))
    {
      pongLeds(false);
      galM->ledOff = 0;
      galM->ledPrio = 0;
    }

    if (m8axPlazoVencido(now, siguiente))
    {
      galFrame(now);
      siguiente = millis() + GAL_FRAME_MS;
    }

    // ---- Hora (izquierda) y hashrate (derecha), arriba como en las demás ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
      uint32_t epoch = (uint32_t)timeClient.getEpochTime();
      struct tm ti_buf;
      m8axGmtime((uint32_t)epoch, &ti_buf);
      struct tm *ti = &ti_buf;
      snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d", ti->tm_hour, ti->tm_min, ti->tm_sec);
      if (strcmp(horaStr, lastHora) != 0 || strcmp(hashStr, lastHash) != 0)
      {
        pongDrawHud(hashStr, horaStr);
        strcpy(lastHora, horaStr);
        strcpy(lastHash, hashStr);
      }
    }
    webAtender();
    delay(2);
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  if (currentDisplayDriver->current_cyclic_screen != galMiPantalla)
  {
    free(galM);
    galM = NULL;
  }

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: BANNER M8AX - Pantalla para ESP32_2432S028R
 *   --------------------------------------------------------
 *
 *   Un letrero con letras gigantes que entra por la derecha, cruza la pantalla hasta salir por la izquierda y
 *   vuelta a empezar, cada pasada de un color distinto. El mensaje es:
 *
 *       M8AX - FECHA - HORA - HASHRATE KH/s
 *
 *   y se vuelve a montar al empezar cada pasada, así que fecha, hora y hashrate van siempre al día.
 *
 *   LED: cambia cada 150 ms, rojo, verde, azul y otra vez rojo, uno solo encendido cada vez.
 *
 *   La librería de la pantalla no deja pasar del tamaño 7 de letra, así que aquí las letras se dibujan a mano:
 *   cada píxel de una letra de 5x7 es un bloque de BAN_S x BAN_S píxeles de pantalla. Con BAN_S 24 las letras
 *   ocupan toda la altura (168 píxeles). Para moverlas no se repinta nada: en cada paso solo se tapa la
 *   franja que se queda atrás y se pinta la que entra por delante, así que no parpadea.
 *
 *   Memoria: al arrancar el minero no ocupa NADA. La estructura del mensaje (unos 100 bytes) se pide al entrar
 *   en la pantalla y se libera al salir a otra, como en el ajedrez. Si no hubiera RAM, se salta la pantalla
 *   sin pintar nada.
 *
 *   Ajustes: BAN_S (tamaño de los bloques, la letra mide 6 x BAN_S de ancho y 7 x BAN_S de alto; se centra
 *   sola en vertical) y BAN_PXS (velocidad).
 *
 *   Para activarla hay que pegar este bloque antes de analiCadaSegundo y meter
 *   esp32_2432S028R_BannerScreen en el array esp32_2432S028RCyclicScreens[].
 *
 ****************************************************************************************************************/

#define BAN_S 24                      // lado de cada bloque
#define BAN_Y ((170 - 7 * BAN_S) / 2) // la letra queda centrada en vertical
#define BAN_MAXC (320 / BAN_S + 4)    // columnas que pueden verse a la vez
#define BAN_PXS 500                   // píxeles por segundo
#define BAN_FRAME_MS 20
#define BAN_LED_MS 150
#define BAN_SLICE_MS 5000                                              // tandas largas, como en las demás
#define BAN_USDT 1                                                     // 1 = pone " USDT" detrás de cada precio
#define BAN_POR_GRUPO 6                                                // criptos por tanda
#define BAN_GRUPOS ((NUM_CRIPTOS + BAN_POR_GRUPO - 1) / BAN_POR_GRUPO) // 18 criptos = 3 tandas
#define BAN_HASH_TODOS 0                                               // 1 = el hashrate sale en las 3 tandas, 0 = solo en la primera
#define BAN_MSG_MAX 480                                                // sitio de sobra para fecha, día, hora, hashrate y 6 criptos

static uint8_t banGrupo = 0; // tanda actual, se conserva al salir y volver al banner

struct BanMem
{
  char msg[BAN_MSG_MAX];
  int len;
  int x;
  uint8_t color;
  uint8_t led;
  unsigned long ledAt;
  unsigned long t;
};
static BanMem *banM = NULL;
static const uint16_t BAN_COLORS[8] = {TFT_RED, TFT_GREEN, TFT_CYAN, TFT_YELLOW, TFT_MAGENTA, TFT_ORANGE, TFT_WHITE, TFT_SKYBLUE};

// Letras de 5x7: el primer byte es el carácter y los otros cinco las columnas (el bit 0 es la fila de arriba)
static const uint8_t BAN_FONT[][6] = {
    {' ', 0x00, 0x00, 0x00, 0x00, 0x00},
    {'-', 0x08, 0x08, 0x08, 0x08, 0x08},
    {'.', 0x00, 0x60, 0x60, 0x00, 0x00},
    {'/', 0x20, 0x10, 0x08, 0x04, 0x02},
    {'0', 0x3E, 0x51, 0x49, 0x45, 0x3E},
    {'1', 0x00, 0x42, 0x7F, 0x40, 0x00},
    {'2', 0x72, 0x49, 0x49, 0x49, 0x46},
    {'3', 0x21, 0x41, 0x49, 0x4D, 0x33},
    {'4', 0x18, 0x14, 0x12, 0x7F, 0x10},
    {'5', 0x27, 0x45, 0x45, 0x45, 0x39},
    {'6', 0x3C, 0x4A, 0x49, 0x49, 0x31},
    {'7', 0x41, 0x21, 0x11, 0x09, 0x07},
    {'8', 0x36, 0x49, 0x49, 0x49, 0x36},
    {'9', 0x46, 0x49, 0x49, 0x29, 0x1E},
    {':', 0x00, 0x36, 0x36, 0x00, 0x00},
    {'A', 0x7C, 0x12, 0x11, 0x12, 0x7C},
    {'H', 0x7F, 0x08, 0x08, 0x08, 0x7F},
    {'K', 0x7F, 0x08, 0x14, 0x22, 0x41},
    {'M', 0x7F, 0x02, 0x0C, 0x02, 0x7F},
    {'X', 0x63, 0x14, 0x08, 0x14, 0x63},
    {'B', 0x7F, 0x49, 0x49, 0x49, 0x36},
    {'C', 0x3E, 0x41, 0x41, 0x41, 0x22},
    {'D', 0x7F, 0x41, 0x41, 0x22, 0x1C},
    {'E', 0x7F, 0x49, 0x49, 0x49, 0x41},
    {'G', 0x3E, 0x41, 0x49, 0x49, 0x7A},
    {'I', 0x00, 0x41, 0x7F, 0x41, 0x00},
    {'J', 0x20, 0x40, 0x41, 0x3F, 0x01},
    {'L', 0x7F, 0x40, 0x40, 0x40, 0x40},
    {'N', 0x7F, 0x04, 0x08, 0x10, 0x7F},
    {'O', 0x3E, 0x41, 0x41, 0x41, 0x3E},
    {'R', 0x7F, 0x09, 0x19, 0x29, 0x46},
    {'S', 0x46, 0x49, 0x49, 0x49, 0x31},
    {'T', 0x01, 0x01, 0x7F, 0x01, 0x01},
    {'U', 0x3F, 0x40, 0x40, 0x40, 0x3F},
    {'V', 0x1F, 0x20, 0x40, 0x20, 0x1F},
    {'P', 0x7F, 0x09, 0x09, 0x09, 0x06},
    {'Y', 0x07, 0x08, 0x70, 0x08, 0x07},
    {'s', 0x48, 0x54, 0x54, 0x54, 0x24}};

static void banLed(uint8_t k)
{
  digitalWrite(LED_PIN, k == 0 ? LOW : HIGH);
  digitalWrite(LED_PIN_G, k == 1 ? LOW : HIGH);
  digitalWrite(LED_PIN_B, k == 2 ? LOW : HIGH);
}

static const char *BAN_DIAS[7] = {"DOMINGO", "LUNES", "MARTES", "MIERCOLES", "JUEVES", "VIERNES", "SABADO"};

static void banMensaje(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  uint32_t epoch = (uint32_t)timeClient.getEpochTime();
  struct tm ti_buf;
  m8axGmtime((uint32_t)epoch, &ti_buf);
  struct tm *ti = &ti_buf;
  int n = snprintf(banM->msg, BAN_MSG_MAX, "M8AX - %02d/%02d/%04d - %s - %02d:%02d:%02d",
                   ti->tm_mday, ti->tm_mon + 1, ti->tm_year + 1900, BAN_DIAS[ti->tm_wday],
                   ti->tm_hour, ti->tm_min, ti->tm_sec);
  if (n >= BAN_MSG_MAX)
    n = BAN_MSG_MAX - 1;
  // el hashrate solo sale en la primera tanda (BAN_HASH_TODOS 1 = en las tres)
  if (banGrupo == 0 || BAN_HASH_TODOS)
  {
    n += snprintf(banM->msg + n, BAN_MSG_MAX - n, " - %s KH/s", mineria.currentHashRate.c_str());
    if (n >= BAN_MSG_MAX)
      n = BAN_MSG_MAX - 1;
  }
  // solo las 6 criptos que tocan en esta tanda (0-5, 6-11, 12-17)
  int ini = banGrupo * BAN_POR_GRUPO;
  int fin = ini + BAN_POR_GRUPO;
  if (fin > NUM_CRIPTOS)
    fin = NUM_CRIPTOS;
  for (int k = ini; k < fin && n < BAN_MSG_MAX - 1; k++)
  {
    n += snprintf(banM->msg + n, BAN_MSG_MAX - n, " - %s %s%s",
                  criptos[k].simbolo, formatoPrecio(criptos[k].precio).c_str(), BAN_USDT ? " USDT" : "");
    if (n >= BAN_MSG_MAX)
      n = BAN_MSG_MAX - 1;
  }
  banM->len = strlen(banM->msg);
  banM->x = 320;
}

// Columna c del mensaje (6 por letra: 5 de la letra y una vacía de separación)
static uint8_t banColumna(int c)
{
  if (c < 0 || c >= banM->len * 6 || c % 6 == 5)
    return 0;
  char ch = banM->msg[c / 6];
  for (unsigned i = 0; i < sizeof(BAN_FONT) / sizeof(BAN_FONT[0]); i++)
    if (BAN_FONT[i][0] == (uint8_t)ch)
      return BAN_FONT[i][1 + c % 6];
  return 0;
}

static void banRect(int x, int y, int w, int h, uint16_t c)
{
  if (x < 0)
  {
    w += x;
    x = 0;
  }
  if (x + w > 320)
    w = 320 - x;
  if (w > 0 && h > 0)
    tft.fillRect(x, y, w, h, c);
}

// av = lo que se ha movido el texto hacia la izquierda desde el último dibujo (0 = pintarlo entero)
static void banPaso(int av)
{
  int t = -banM->x - av;
  int c0 = (t < 0) ? 0 : t / BAN_S;
  int r = 320 - banM->x;
  int c1 = (r <= 0) ? -1 : (r + BAN_S - 1) / BAN_S - 1;
  if (c1 > banM->len * 6 - 1)
    c1 = banM->len * 6 - 1;
  if (c1 - c0 + 1 > BAN_MAXC)
    c1 = c0 + BAN_MAXC - 1;
  int n = c1 - c0 + 1;
  if (n <= 0)
    return;

  uint8_t col[BAN_MAXC];
  for (int k = 0; k < n; k++)
    col[k] = banColumna(c0 + k);

  uint16_t color = BAN_COLORS[banM->color];
  for (int f = 0; f < 7; f++)
  {
    int y = BAN_Y + f * BAN_S;
    int k = 0;
    while (k < n)
    {
      if (!(col[k] & (1 << f)))
      {
        k++;
        continue;
      }
      int ini = k;
      while (k < n && (col[k] & (1 << f)))
        k++;
      int xi = banM->x + (c0 + ini) * BAN_S;
      int w = (k - ini) * BAN_S;
      if (av > 0)
      {
        banRect(xi + w, y, av, BAN_S, TFT_BLACK); // la franja que se queda atrás
        banRect(xi, y, av, BAN_S, color);         // la que entra por delante
      }
      else
        banRect(xi, y, w, BAN_S, color);
    }
  }
}

void esp32_2432S028R_BannerScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!banM)
  {
    liberaPantallasMem();
    banM = (BanMem *)malloc(sizeof(BanMem));
    if (!banM)
    {
      Serial.println("M8AX - Banner: No Hay RAM Libre");
      delay(1000);
      return;
    }
    memset(banM, 0, sizeof(BanMem));
    banM->color = esp_random() % 8;
    banMensaje(mElapsed);
    banM->t = millis();
    banM->ledAt = millis();
    redraw = true;
  }
  const int banMiPantalla = currentDisplayDriver->current_cyclic_screen;
  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    banPaso(0);
  }
  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;

  unsigned long start = millis();
  unsigned long lastTouchChk = 0;
  banLed(banM->led);

  while (millis() - start < BAN_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil (misma lógica que el Pong) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }
    if (now - banM->ledAt >= BAN_LED_MS)
    {
      banM->led = (banM->led + 1) % 3;
      banM->ledAt = now;
      banLed(banM->led);
    }

    if (now - banM->t >= BAN_FRAME_MS)
    {
      int avance = (int)((now - banM->t) * BAN_PXS / 1000);
      if (avance < 1)
        avance = 1;
      if (avance > BAN_S)
        avance = BAN_S;
      banM->t = now;
      banM->x -= avance;
      banPaso(avance);
      if (banM->x + banM->len * 6 * BAN_S <= 0)
      {
        banGrupo = (banGrupo + 1) % BAN_GRUPOS; // siguiente tanda, aunque luego cambie de pantalla
        // Cambio automático (cada 1 min): solo cuando el texto ha salido ENTERO, para no cortar las criptos
        if (autoPantallas && millis() - lastAutoChange >= 60000UL)
        {
          currentDisplayDriver->current_cyclic_screen =
              (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
          lastAutoChange = millis();
          break;
        }
        banM->color = (banM->color + 1) % 8;
        banMensaje(mElapsed);
      }
    }
    webAtender();
    delay(2);
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  if (currentDisplayDriver->current_cyclic_screen != banMiPantalla)
  {
    free(banM);
    banM = NULL;
  }

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/********************************************************************************************
 *  PANTALLA FRACTALES - Mandelbrot, Julia, Burning Ship, Tricorn y Newton, calculados por el ESP32
 ********************************************************************************************/
#define FRAC_W 320
#define FRAC_H 152
#define FRAC_SLICE_MS 5000 // tandas de 5 s como las demás
#define FRAC_HOLD_MS 8000  // tiempo que se queda el fractal terminado antes de sacar otro

struct FracEstado
{
  uint8_t tipo; // 0 Mandelbrot, 1 Julia, 2 Burning Ship, 3 Tricorn, 4 Newton
  float cx, cy, ancho;
  float jx, jy; // constante c de Julia
  int iterMax;
  float escala;
  uint16_t paso; // 0..152 filas pintadas
  unsigned long holdHasta;
  char nombre[16];
  uint16_t pal[256];
};

static FracEstado fr;
static uint16_t frLinea[FRAC_W];
static bool fracInit = false;

static float fracRnd() { return (esp_random() >> 8) / 16777216.0f; }

static uint16_t fracDim(uint16_t c, int f) // oscurece un color RGB565 ( f = 0..255 )
{
  int r = ((c >> 11) & 31) * f / 255;
  int g = ((c >> 5) & 63) * f / 255;
  int b = (c & 31) * f / 255;
  return (r << 11) | (g << 5) | b;
}

static uint16_t fracPunto(float x, float y)
{
  int n = 0;
  float r2 = 0;

  if (fr.tipo == 4) // ---- Newton z^3 - 1 ----
  {
    float zx = x, zy = y;
    for (n = 0; n < 40; n++)
    {
      float z2x = zx * zx - zy * zy, z2y = 2 * zx * zy;
      float z3x = z2x * zx - z2y * zy, z3y = z2x * zy + z2y * zx;
      float nx = 2 * z3x + 1, ny = 2 * z3y;
      float ax = 3 * z2x, ay = 3 * z2y;
      float den = ax * ax + ay * ay;
      if (den < 1e-12f)
        return 0;
      zx = (nx * ax + ny * ay) / den;
      zy = (ny * ax - nx * ay) / den;
      float d0 = (zx - 1) * (zx - 1) + zy * zy;
      float d1 = (zx + 0.5f) * (zx + 0.5f) + (zy - 0.8660254f) * (zy - 0.8660254f);
      float d2 = (zx + 0.5f) * (zx + 0.5f) + (zy + 0.8660254f) * (zy + 0.8660254f);
      int raiz = -1;
      if (d0 < 1e-4f)
        raiz = 0;
      else if (d1 < 1e-4f)
        raiz = 1;
      else if (d2 < 1e-4f)
        raiz = 2;
      if (raiz >= 0)
      {
        int f = 255 - n * 22;
        if (f < 60)
          f = 60;
        return fracDim(fr.pal[raiz * 85], f);
      }
    }
    return 0;
  }

  float zx, zy, cx, cy;
  if (fr.tipo == 1) // Julia: z empieza en el punto, c fija
  {
    zx = x;
    zy = y;
    cx = fr.jx;
    cy = fr.jy;
  }
  else // Mandelbrot, Burning Ship y Tricorn: z empieza en 0, c es el punto
  {
    zx = 0;
    zy = 0;
    cx = x;
    cy = y;
    if (fr.tipo == 0) // atajo: cardioide y bulbo principal, dentro seguro
    {
      float q = (x - 0.25f) * (x - 0.25f) + y * y;
      if (q * (q + (x - 0.25f)) < 0.25f * y * y)
        return 0;
      if ((x + 1.0f) * (x + 1.0f) + y * y < 0.0625f)
        return 0;
    }
  }

  if (fr.tipo == 2) // Burning Ship
  {
    while (n < fr.iterMax)
    {
      float zx2 = zx * zx, zy2 = zy * zy;
      r2 = zx2 + zy2;
      if (r2 > 256.0f)
        break;
      zy = fabsf(2 * zx * zy) + cy;
      zx = zx2 - zy2 + cx;
      n++;
    }
  }
  else if (fr.tipo == 3) // Tricorn
  {
    while (n < fr.iterMax)
    {
      float zx2 = zx * zx, zy2 = zy * zy;
      r2 = zx2 + zy2;
      if (r2 > 256.0f)
        break;
      zy = -2 * zx * zy + cy;
      zx = zx2 - zy2 + cx;
      n++;
    }
  }
  else // Mandelbrot y Julia
  {
    while (n < fr.iterMax)
    {
      float zx2 = zx * zx, zy2 = zy * zy;
      r2 = zx2 + zy2;
      if (r2 > 256.0f)
        break;
      zy = 2 * zx * zy + cy;
      zx = zx2 - zy2 + cx;
      n++;
    }
  }

  if (n >= fr.iterMax)
    return 0;                                   // dentro del conjunto: negro
  float mu = n + 1.0f - log2f(0.5f * logf(r2)); // color suave, sin bandas
  return fr.pal[((int)(mu * fr.escala)) & 255];
}

static void fracNuevo()
{
  fr.tipo = esp_random() % 5;
  fr.paso = 0;
  fr.holdHasta = 0;
  fr.ancho = 3.4f;
  fr.cx = -0.5f;
  fr.cy = 0.0f;

  switch (fr.tipo)
  {
  case 0: // Mandelbrot: vista completa o zoom a un sitio famoso con un poco de azar
  {
    static const float pts[][2] = {{-0.7436f, 0.1318f}, {0.2820f, 0.0107f}, {-0.0880f, 0.6540f}, {-1.7549f, 0.0f}, {-1.9854f, 0.0f}, {-0.7269f, 0.1889f}, {-0.1600f, 1.0405f}};
    if (esp_random() % 6 != 0)
    {
      int p = esp_random() % 7;
      fr.ancho = 3.0f / (float)(1 << (2 + esp_random() % 7)); // de 0.75 a 0.012 ( el float no da para más )
      fr.cx = pts[p][0] + (fracRnd() - 0.5f) * fr.ancho * 0.4f;
      fr.cy = pts[p][1] + (fracRnd() - 0.5f) * fr.ancho * 0.4f;
    }
    strcpy(fr.nombre, "MANDELBROT");
    break;
  }
  case 1: // Julia: constante conocida o una al azar en un círculo
  {
    static const float cs[][2] = {{-0.8f, 0.156f}, {-0.4f, 0.6f}, {0.285f, 0.01f}, {-0.70176f, -0.3842f}, {-0.835f, -0.2321f}, {-0.7269f, 0.1889f}, {0.355f, 0.355f}};
    if (esp_random() & 1)
    {
      int p = esp_random() % 7;
      fr.jx = cs[p][0];
      fr.jy = cs[p][1];
    }
    else
    {
      float a = fracRnd() * 6.2831853f;
      fr.jx = 0.7885f * cosf(a);
      fr.jy = 0.7885f * sinf(a);
    }
    fr.ancho = 1.8f + fracRnd() * 1.4f;
    fr.cx = (fracRnd() - 0.5f) * 0.4f;
    fr.cy = (fracRnd() - 0.5f) * 0.3f;
    strcpy(fr.nombre, "JULIA");
    break;
  }
  case 2: // Burning Ship
  {
    static const float pts[][2] = {{-1.76f, -0.03f}, {-1.65f, -0.04f}, {-1.86f, -0.005f}, {-1.62f, -0.02f}};
    if (esp_random() % 5 == 0)
    {
      fr.cx = -0.5f;
      fr.cy = -0.5f;
      fr.ancho = 3.6f;
    }
    else
    {
      int p = esp_random() % 4;
      fr.ancho = 0.4f / (float)(1 << (esp_random() % 5));
      fr.cx = pts[p][0] + (fracRnd() - 0.5f) * fr.ancho * 0.4f;
      fr.cy = pts[p][1] + (fracRnd() - 0.5f) * fr.ancho * 0.4f;
    }
    strcpy(fr.nombre, "BURNING SHIP");
    break;
  }
  case 3: // Tricorn
    fr.ancho = 0.4f + fracRnd() * 3.0f;
    fr.cx = -0.3f + (fracRnd() - 0.5f) * 1.0f;
    fr.cy = (fracRnd() - 0.5f) * 0.8f;
    strcpy(fr.nombre, "TRICORN");
    break;
  default: // Newton
    fr.ancho = 0.15f + fracRnd() * 3.5f;
    fr.cx = (fracRnd() - 0.5f) * 2.0f;
    fr.cy = (fracRnd() - 0.5f) * 1.4f;
    strcpy(fr.nombre, "NEWTON");
    break;
  }

  fr.iterMax = 60 + (int)(35.0f * log2f(3.4f / fr.ancho));
  if (fr.iterMax < 60)
    fr.iterMax = 60;
  if (fr.iterMax > 300)
    fr.iterMax = 300;
  fr.escala = 3.0f + fracRnd() * 6.0f;

  // Paleta nueva al azar ( 3 ondas de color con fase distinta )
  float pf[3], pd[3];
  for (int k = 0; k < 3; k++)
  {
    pf[k] = 1.0f + (float)(esp_random() % 2);
    pd[k] = fracRnd();
  }
  for (int i = 0; i < 256; i++)
  {
    float t = i / 255.0f;
    float r = 0.5f + 0.5f * cosf(6.2831853f * (pf[0] * t + pd[0]));
    float g = 0.5f + 0.5f * cosf(6.2831853f * (pf[1] * t + pd[1]));
    float b = 0.5f + 0.5f * cosf(6.2831853f * (pf[2] * t + pd[2]));
    fr.pal[i] = tft.color565((uint8_t)(r * 255), (uint8_t)(g * 255), (uint8_t)(b * 255));
  }
}

// Orden de pintado entrelazado: primero borroso ( bloques de 8 filas ), luego se afina hasta 1 fila
static void fracPaso(uint16_t s, int &y, int &h)
{
  if (s < 19)
  {
    y = s * 8;
    h = 8;
  }
  else if (s < 38)
  {
    y = (s - 19) * 8 + 4;
    h = 4;
  }
  else if (s < 76)
  {
    y = (s - 38) * 4 + 2;
    h = 2;
  }
  else
  {
    y = (s - 76) * 2 + 1;
    h = 1;
  }
}

static void fracPintaFila(int y, int h)
{
  float alto = fr.ancho * ((float)FRAC_H / (float)FRAC_W);
  float py = fr.cy + ((float)y / (float)FRAC_H - 0.5f) * alto;
  float dx = fr.ancho / (float)FRAC_W;
  float px = fr.cx - fr.ancho * 0.5f;
  for (int i = 0; i < FRAC_W; i++)
  {
    frLinea[i] = fracPunto(px, py);
    px += dx;
  }
  tft.startWrite();
  tft.setAddrWindow(0, y, FRAC_W, h);
  for (int k = 0; k < h; k++)
    tft.pushColors(frLinea, FRAC_W, true);
  tft.endWrite();
}

/****************************************************************************************************************
 *
 *   LEDs De La Pantalla Fractal
 *   ---------------------------
 *   Mientras se pinta parpadean cambiando de color según lo fino que va el dibujo: rojo en el borroso,
 *   luego amarillo, verde y cian al afinar. Al terminar, destello blanco. Cuando sale un fractal nuevo,
 *   destello magenta. Sin delay, el apagado lo hace el bucle con ledApagarEn.
 *
 ****************************************************************************************************************/

static void fracLed(bool r, bool g, bool b)
{
  digitalWrite(LED_PIN, r ? LOW : HIGH);
  digitalWrite(LED_PIN_G, g ? LOW : HIGH);
  digitalWrite(LED_PIN_B, b ? LOW : HIGH);
}

static void fracLedEtapa(uint16_t paso)
{
  if (paso < 19)
    fracLed(true, false, false);
  else if (paso < 38)
    fracLed(true, true, false);
  else if (paso < 76)
    fracLed(false, true, false);
  else
    fracLed(false, true, true);
}

void esp32_2432S028R_FractalScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!fracInit)
  {
    fracInit = true;
    redraw = true;
  }

  if (redraw) // cada vez que se entra en la pantalla sale un fractal distinto
  {
    fracNuevo();
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
  }
  printPoolData();
  hasChangedScreen = false;

  char hashStr[16];
  snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
  char izq[24], der[24];
  char lastIzq[24] = "", lastDer[24] = "";

  unsigned long start = millis();
  unsigned long lastHud = 0;
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  pongLeds(false);
  unsigned long ledApagarEn = 0;
  unsigned long ledSigue = 0;

  while (millis() - start < FRAC_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Tactil (misma logica que esp32_2432S028R_DoLedStuff) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    if (ledApagarEn && m8axPlazoVencido(now, ledApagarEn))
    {
      pongLeds(false);
      ledApagarEn = 0;
    }
    if (fr.paso < FRAC_H && !ledApagarEn && m8axPlazoVencido(now, ledSigue))
    {
      fracLedEtapa(fr.paso);
      ledApagarEn = now + 60;
      ledSigue = now + 260;
    }

    // ---- Fractal: una tanda de filas por vuelta ----
    if (fr.paso < FRAC_H)
    {
      int y, h;
      fracPaso(fr.paso, y, h);
      fracPintaFila(y, h);
      fr.paso++;
      if (fr.paso == FRAC_H) // terminado: destello azul y a esperar
      {
        fr.holdHasta = millis() + FRAC_HOLD_MS;
        fracLed(true, true, true);
        ledApagarEn = millis() + 150;
      }
    }
    else if (m8axPlazoVencido(now, fr.holdHasta)) // toca otro fractal nuevo
    {
      fracNuevo();
      tft.fillRect(0, 0, 320, FRAC_H, TFT_BLACK);
      fracLed(true, false, true);
      ledApagarEn = millis() + 100;
    }

    // ---- Hashrate (cada segundo) ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
    }

    // ---- Textos de abajo ----
    if (now - lastHud >= 200)
    {
      lastHud = now;
      snprintf(izq, sizeof(izq), "%s", fr.nombre);
      snprintf(der, sizeof(der), "%s KH/s", hashStr);
      if (strcmp(izq, lastIzq) != 0 || strcmp(der, lastDer) != 0)
      {
        lifeDrawHud(izq, der);
        strcpy(lastIzq, izq);
        strcpy(lastDer, der);
      }
    }
    webAtender();
    delay(fr.paso < FRAC_H ? 1 : 10); // cede CPU al minero
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: GALAXIAS N CUERPOS - Pantalla para ESP32_2432S028R
 *   ----------------------------------------------------------------
 *
 *   Dos galaxias de 160 cuerpos cada una, con su núcleo pesado y sus estrellas en órbita, se acercan y chocan.
 *   Cada cuerpo atrae a todos los demás de verdad (gravedad de Newton en 3D, sin trampas), así que en cada paso
 *   el ESP32 resuelve 51.040 interacciones. Los pasos se encadenan sin parar hasta que toca pintar el cuadro
 *   (cada 40 ms), o sea que la CPU va a tope todo el rato, y aun así se atiende el táctil, el servidor web y
 *   el minero igual que en las demás pantallas.
 *
 *   Abajo a la izquierda sale cuántos millones de interacciones por segundo se están calculando de verdad
 *   y a la derecha el hashrate. La cámara gira despacio alrededor de las galaxias.
 *
 *   Matemáticas: paso de integración simpléctico (Euler semi-implícito), suavizado de la fuerza para que
 *   no se disparen los encuentros cercanos y raíz inversa rápida (1/sqrt(x) con un truco de bits y una
 *   iteración de Newton) para no gastar divisiones. Los dos núcleos se atraen con un suavizado mayor, así
 *   no forman una pareja dura que lance las estrellas fuera de la pantalla.
 *
 *   Colores: una galaxia azul y la otra naranja; cuanto más rápida va una estrella, más brillante.
 *   LED: destello corto cuando nace una pareja nueva y cada vez que los dos núcleos se cruzan.
 *
 *   Cada 5000 pasos (más o menos un minuto) nace otra pareja de galaxias con inclinaciones y giros al azar.
 *
 *   Memoria: al arrancar el minero no ocupa NADA. Los unos 16 KB de los cuerpos se piden al entrar en la
 *   pantalla y se liberan al salir a otra, como en el ajedrez. Si no hubiera RAM, se salta la pantalla.
 *
 *   Ajustes: NBD_N (cuerpos, el coste sube con el cuadrado: 240 va más de sobra, 400 ya ahoga), NBD_DT (paso
 *   de tiempo), NBD_ESC (zoom) y NBD_PASOS_MAX (cuánto dura cada pareja).
 *
 *   Para activarla hay que pegar este bloque antes de analiCadaSegundo y meter
 *   esp32_2432S028R_GalaxiasScreen en el array esp32_2432S028RCyclicScreens[].
 *
 ****************************************************************************************************************/

#define NBD_N 320 // cuerpos: 2 núcleos + estrellas (par, y mejor que no baje de 8)
#define NBD_PARES ((NBD_N * (NBD_N - 1)) / 2)
#define NBD_DT 0.002f
#define NBD_EPS2 0.0064f // suavizado al cuadrado
#define NBD_EC2 0.36f    // suavizado al cuadrado entre los dos núcleos
#define NBD_MC 12.0f     // masa de cada núcleo
#define NBD_MS 0.02f     // masa de cada estrella
#define NBD_ESC 48.0f    // píxeles por unidad
#define NBD_ALTO 152
#define NBD_FRAME_MS 40
#define NBD_SLICE_MS 5000
#define NBD_PASOS_MAX 5000
#define NBD_LED_MS 80

struct NbdMem
{
  float x[NBD_N], y[NBD_N], z[NBD_N];
  float vx[NBD_N], vy[NBD_N], vz[NBD_N];
  float m[NBD_N];
  float ax[NBD_N], ay[NBD_N], az[NBD_N];
  int16_t px[NBD_N], py[NBD_N]; // dónde está pintado cada cuerpo (-1 = en ningún sitio)
  int16_t nx[NBD_N], ny[NBD_N];
  uint8_t gal[NBD_N];
  uint32_t pasos;
  float giro;
  bool cerca;
};
static NbdMem *nbd = NULL;

static const uint16_t NBD_COL_A[8] = {0x0010, 0x001F, 0x041F, 0x07FF, 0x4FFF, 0x8FFF, 0xCFFF, 0xFFFF};
static const uint16_t NBD_COL_B[8] = {0x4000, 0x8000, 0xC000, 0xF800, 0xFC00, 0xFD20, 0xFFE0, 0xFFFF};

static float nbdRnd() { return (esp_random() >> 8) / 16777216.0f; }

static inline float nbdRsqrt(float x)
{
  float h = 0.5f * x;
  uint32_t i;
  memcpy(&i, &x, 4);
  i = 0x5f3759df - (i >> 1);
  memcpy(&x, &i, 4);
  return x * (1.5f - h * x * x);
}

static void nbdGalaxia(int nucleo, int ini, int fin, float cx, float cy, float cz, float vx, float vy, float vz, float incl, float sentido)
{
  float si = sinf(incl), co = cosf(incl);
  nbd->x[nucleo] = cx;
  nbd->y[nucleo] = cy;
  nbd->z[nucleo] = cz;
  nbd->vx[nucleo] = vx;
  nbd->vy[nucleo] = vy;
  nbd->vz[nucleo] = vz;
  nbd->m[nucleo] = NBD_MC;
  for (int i = ini; i < fin; i++)
  {
    float r = 0.25f + 0.75f * powf(nbdRnd(), 0.7f);
    float a = nbdRnd() * 6.2831853f;
    float v = sqrtf(NBD_MC / r) * (0.97f + 0.06f * nbdRnd()) * sentido; // velocidad circular
    float px = r * cosf(a), pz = r * sinf(a), py = (nbdRnd() - 0.5f) * 0.04f;
    float qx = -sinf(a) * v, qz = cosf(a) * v;
    nbd->x[i] = cx + px;
    nbd->y[i] = cy + py * co - pz * si;
    nbd->z[i] = cz + py * si + pz * co;
    nbd->vx[i] = vx + qx;
    nbd->vy[i] = vy - qz * si;
    nbd->vz[i] = vz + qz * co;
    nbd->m[i] = NBD_MS;
  }
}

static void nbdNueva()
{
  memset(nbd, 0, sizeof(NbdMem));
  float off = (nbdRnd() < 0.5f ? -1.0f : 1.0f) * (1.8f + 0.6f * nbdRnd());
  float vv = 1.0f + 0.2f * nbdRnd();
  int mitad = 2 + (NBD_N - 2) / 2;
  nbdGalaxia(0, 2, mitad, -1.6f, 0, -off / 2, vv, 0, 0, nbdRnd() * 3.1416f, nbdRnd() < 0.5f ? 1.0f : -1.0f);
  nbdGalaxia(1, mitad, NBD_N, 1.6f, 0, off / 2, -vv, 0, 0, nbdRnd() * 3.1416f, nbdRnd() < 0.5f ? 1.0f : -1.0f);
  for (int i = 0; i < NBD_N; i++)
  {
    nbd->gal[i] = (i == 0 || (i >= 2 && i < mitad)) ? 0 : 1;
    nbd->px[i] = nbd->py[i] = -1;
  }
}

static void nbdPaso()
{
  NbdMem *m = nbd;
  for (int i = 0; i < NBD_N; i++)
    m->ax[i] = m->ay[i] = m->az[i] = 0;

  for (int i = 0; i < NBD_N - 1; i++)
  {
    float xi = m->x[i], yi = m->y[i], zi = m->z[i], mi = m->m[i];
    float axi = 0, ayi = 0, azi = 0;
    for (int j = (i == 0 ? 2 : i + 1); j < NBD_N; j++) // el par de núcleos (0,1) va aparte
    {
      float dx = m->x[j] - xi, dy = m->y[j] - yi, dz = m->z[j] - zi;
      float inv = nbdRsqrt(dx * dx + dy * dy + dz * dz + NBD_EPS2);
      float f = inv * inv * inv;
      float fi = f * m->m[j], fj = f * mi;
      axi += dx * fi;
      ayi += dy * fi;
      azi += dz * fi;
      m->ax[j] -= dx * fj;
      m->ay[j] -= dy * fj;
      m->az[j] -= dz * fj;
    }
    m->ax[i] += axi;
    m->ay[i] += ayi;
    m->az[i] += azi;
  }

  float dx = m->x[1] - m->x[0], dy = m->y[1] - m->y[0], dz = m->z[1] - m->z[0];
  float inv = nbdRsqrt(dx * dx + dy * dy + dz * dz + NBD_EC2);
  float f = inv * inv * inv * NBD_MC;
  m->ax[0] += dx * f;
  m->ay[0] += dy * f;
  m->az[0] += dz * f;
  m->ax[1] -= dx * f;
  m->ay[1] -= dy * f;
  m->az[1] -= dz * f;

  for (int i = 0; i < NBD_N; i++)
  {
    m->vx[i] += m->ax[i] * NBD_DT;
    m->vy[i] += m->ay[i] * NBD_DT;
    m->vz[i] += m->az[i] * NBD_DT;
    m->x[i] += m->vx[i] * NBD_DT;
    m->y[i] += m->vy[i] * NBD_DT;
    m->z[i] += m->vz[i] * NBD_DT;
  }
}

static void nbdDibuja()
{
  NbdMem *m = nbd;
  float cg = cosf(m->giro), sg = sinf(m->giro);
  const float ct = 0.58f, st = 0.81f; // la cámara mira desde arriba, inclinada unos 55 grados

  for (int i = 0; i < NBD_N; i++)
  {
    float x1 = m->x[i] * cg - m->z[i] * sg;
    float z1 = m->x[i] * sg + m->z[i] * cg;
    float y1 = m->y[i] * ct - z1 * st;
    int sx = 160 + (int)(x1 * NBD_ESC);
    int sy = NBD_ALTO / 2 + (int)(y1 * NBD_ESC);
    if (sx < 3 || sx > 316 || sy < 3 || sy > NBD_ALTO - 4)
      sx = sy = -1;
    m->nx[i] = sx;
    m->ny[i] = sy;
  }

  for (int i = 0; i < NBD_N; i++)
  {
    if (m->px[i] >= 0 && (m->px[i] != m->nx[i] || m->py[i] != m->ny[i]))
    {
      if (i < 2)
        tft.fillCircle(m->px[i], m->py[i], 3, TFT_BLACK);
      else
        tft.drawPixel(m->px[i], m->py[i], TFT_BLACK);
    }
  }

  for (int i = 2; i < NBD_N; i++)
  {
    if (m->nx[i] < 0)
      continue;
    int b = (int)((m->vx[i] * m->vx[i] + m->vy[i] * m->vy[i] + m->vz[i] * m->vz[i]) * 0.025f);
    if (b > 7)
      b = 7;
    tft.drawPixel(m->nx[i], m->ny[i], m->gal[i] ? NBD_COL_B[b] : NBD_COL_A[b]);
  }
  if (m->nx[0] >= 0)
    tft.fillCircle(m->nx[0], m->ny[0], 3, 0x5FFF);
  if (m->nx[1] >= 0)
    tft.fillCircle(m->nx[1], m->ny[1], 3, TFT_YELLOW);

  memcpy(m->px, m->nx, sizeof(m->px));
  memcpy(m->py, m->ny, sizeof(m->py));
}

static void nbdDrawHud(const char *izq, const char *der)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextPadding(150);
  tft.setTextDatum(TL_DATUM);
  tft.drawString(izq, 4, 153);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(der, 316, 153);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

void esp32_2432S028R_GalaxiasScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!nbd)
  {
    liberaPantallasMem();
    nbd = (NbdMem *)malloc(sizeof(NbdMem));
    if (!nbd)
    {
      Serial.println("M8AX - Galaxias: No Hay RAM Libre");
      delay(1000);
      return;
    }
    nbdNueva();
    redraw = true;
  }
  const int nbdMiPantalla = currentDisplayDriver->current_cyclic_screen;
  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    for (int i = 0; i < NBD_N; i++)
      nbd->px[i] = nbd->py[i] = -1;
  }
  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;

  char hashStr[16];
  snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
  char izq[24], der[24];
  char lastIzq[24] = "", lastDer[24] = "";

  unsigned long start = millis();
  unsigned long tSeg = start;
  unsigned long lastTouchChk = 0;
  unsigned long lastMiningUpdate = 0;
  unsigned long ledApagarEn = 0;
  unsigned long ledSigue = 0;
  uint32_t pasosSeg = 0;
  float mint = 0;
  pongLeds(false);

  while (millis() - start < NBD_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil (misma lógica que el Pong) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    // ---- LEDs: apagado del destello que toque ----
    if (ledApagarEn && m8axPlazoVencido(now, ledApagarEn))
    {
      pongLeds(false);
      ledApagarEn = 0;
    }

    // ---- LED latido: destello corto cada 400 ms, color según lo avanzada que va la simulación ----
    // azul (primer tercio), verde (segundo), amarillo (último). El LED es activo en LOW.
    if (!ledApagarEn && m8axPlazoVencido(now, ledSigue))
    {
      int fase = (int)((uint64_t)nbd->pasos * 3 / NBD_PASOS_MAX);
      if (fase > 2)
        fase = 2;
      digitalWrite(LED_PIN, fase == 2 ? LOW : HIGH);
      digitalWrite(LED_PIN_G, fase >= 1 ? LOW : HIGH);
      digitalWrite(LED_PIN_B, fase == 0 ? LOW : HIGH);
      ledApagarEn = now + 60;
      ledSigue = now + 400;
    }

    // ---- Física a tope hasta que toque pintar ----
    unsigned long t0 = millis();
    do
    {
      nbdPaso();
      nbd->pasos++;
      pasosSeg++;
    } while (millis() - t0 < NBD_FRAME_MS);

    float ddx = nbd->x[1] - nbd->x[0], ddy = nbd->y[1] - nbd->y[0], ddz = nbd->z[1] - nbd->z[0];
    float d2 = ddx * ddx + ddy * ddy + ddz * ddz;
    if (!nbd->cerca && d2 < 0.64f)
    {
      nbd->cerca = true;
      pongLeds(true); // destello blanco: pasan muy cerca
      ledApagarEn = millis() + NBD_LED_MS;
    }
    else if (nbd->cerca && d2 > 1.7f)
      nbd->cerca = false;

    nbd->giro += 0.012f;
    nbdDibuja();

    if (nbd->pasos >= NBD_PASOS_MAX)
    {
      nbdNueva();
      tft.fillRect(0, 0, 320, NBD_ALTO, TFT_BLACK);
      digitalWrite(LED_PIN, LOW); // destello rojo: simulación nueva
      digitalWrite(LED_PIN_G, HIGH);
      digitalWrite(LED_PIN_B, HIGH);
      ledApagarEn = millis() + NBD_LED_MS;
    }

    now = millis();
    if (now - tSeg >= 1000)
    {
      mint = pasosSeg * (float)NBD_PARES / ((now - tSeg) * 1000.0f);
      tSeg = now;
      pasosSeg = 0;
    }
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
    }

    snprintf(izq, sizeof(izq), "%.1fM INT/S", mint);
    snprintf(der, sizeof(der), "%s KH/s", hashStr);
    if (strcmp(izq, lastIzq) != 0 || strcmp(der, lastDer) != 0)
    {
      nbdDrawHud(izq, der);
      strcpy(lastIzq, izq);
      strcpy(lastDer, der);
    }
    webAtender();
    delay(1);
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  if (currentDisplayDriver->current_cyclic_screen != nbdMiPantalla)
  {
    free(nbd);
    nbd = NULL;
  }

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: DOOM M8AX - Demo 3D estilo Doom para ESP32_2432S028R
 *   -----------------------------------------------------------------
 *
 *   Un raycaster ( la técnica de los primeros shooters ) calculado por el propio ESP32. La CPU juega sola:
 *   recorre un mapa de salas y pasillos, apunta a los demonios que ve, les dispara hasta matarlos y a los
 *   pocos segundos reaparecen. Todo es propio y se genera por código: texturas, demonios y arma.
 *
 *   Se dibuja por columnas de 2 píxeles, sin buffer de pantalla entero, así que no parpadea.
 *
 *   LEDs: destello ROJO al disparar, BLANCO al matar a un demonio y VERDE al llegar a un punto del recorrido.
 *
 *   Memoria: el mapa va en flash. El estado ( unos 4 KB ) se pide al entrar en la pantalla y se libera al
 *   salir a otra, como el Banner y las Galaxias. Si no hay RAM, se salta la pantalla sin pintar nada.
 *
 *   Para activarla hay que pegar este bloque antes de analiCadaSegundo y meter
 *   esp32_2432S028R_DoomScreen en el array esp32_2432S028RCyclicScreens[].
 *
 ****************************************************************************************************************/

// >>> DOOM MOTOR
#define DM_W 320
#define DM_H 152 // el HUD de abajo ocupa el resto, como en los fractales
#define DM_COLW 2
#define DM_COLS (DM_W / DM_COLW)
#define DM_N 16
#define DM_NEN 8
#define DM_NWP 9
#define DM_SLICE_MS 5000
#define DM_RGB(r, g, b) ((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)))

// 0 = vacío; 1 ladrillo, 2 metal, 3 piedra, 4 carne
static const uint8_t DM_MAP[DM_N][DM_N] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 1},
    {1, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 3, 0, 0, 0, 0, 3, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 3, 0, 4, 4, 0, 3, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 3, 0, 4, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 3, 0, 0, 4, 4, 3, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 3, 0, 0, 0, 0, 3, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 1},
    {1, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};

// Recorrido de ida y vuelta: pasillos, puerta este de la sala central, puerta oeste y vuelta
static const float DM_WP[DM_NWP][2] = {{2.5f, 2.5f}, {13.5f, 2.5f}, {13.5f, 7.5f}, {10.5f, 7.5f}, {7.5f, 8.5f}, {2.5f, 8.5f}, {2.5f, 13.5f}, {13.5f, 13.5f}, {13.5f, 9.5f}};
static const float DM_SPAWN[DM_NEN][2] = {{6.5f, 1.5f}, {10.5f, 3.5f}, {12.5f, 5.5f}, {8.5f, 7.5f}, {3.5f, 10.5f}, {6.5f, 12.5f}, {11.5f, 12.5f}, {12.5f, 10.5f}};

struct DmEn
{
  float x, y;
  int8_t hp;
  uint8_t estado; // 0 vivo, 1 cayendo, 2 muerto esperando reaparecer
  uint32_t t;
  uint32_t flash;
};

struct DmMem
{
  float px, py, ang;
  uint8_t wp;
  int8_t wpDir;
  uint16_t kills;
  float paso;
  uint32_t disparoSig, armaHasta, ultimo;
  uint8_t evDisparo, evKill, evWp;
  DmEn en[DM_NEN];
  uint8_t tex[4][256];
  uint16_t pal[4][64];
  uint32_t techo[DM_H], suelo[DM_H]; // cada uno son dos píxeles iguales ( columna de 2 px )
  uint32_t col[DM_H];
};
static DmMem *dmM = NULL;

struct DmSpr
{
  int8_t i;
  uint8_t tipo, sombra;
  bool blanco, sangre;
  int cl, cr, top, h;
  float dist;
};

static void dmInit()
{
  DmMem &d = *dmM;
  memset(&d, 0, sizeof(DmMem));

  // Texturas de 16x16 ( intensidad 0..255 ) generadas por código
  for (int y = 0; y < 16; y++)
    for (int x = 0; x < 16; x++)
    {
      int n = (x * 7 + y * 13 + x * y) & 31;
      int v;
      if ((y & 7) == 0 || ((x + ((y >> 3) & 1) * 8) & 15) == 0) // ladrillo
        v = 70;
      else
        v = 175 + n;
      d.tex[0][y * 16 + x] = v;

      v = 170 + (n >> 2); // metal con remaches
      if (x == 0 || y == 0)
        v = 80;
      else if (y == 8)
        v = 125;
      if ((x == 3 || x == 12) && (y == 3 || y == 12))
        v = 250;
      d.tex[1][y * 16 + x] = v;

      v = 140 + n * 2; // piedra con juntas
      if (y == 7 || y == 15 || (x == 7 && y < 7) || (x == 3 && y > 7))
        v = 75;
      d.tex[2][y * 16 + x] = v;

      v = 110 + ((x ^ y) & 15) * 8; // carne con venas
      if (x % 5 == 0)
        v = v * 2 / 3;
      d.tex[3][y * 16 + x] = v;
    }
  static const uint8_t base[4][3] = {{175, 105, 70}, {100, 120, 150}, {125, 125, 112}, {170, 38, 32}};
  for (int t = 0; t < 4; t++)
    for (int l = 0; l < 64; l++)
      d.pal[t][l] = DM_RGB(base[t][0] * l / 63, base[t][1] * l / 63, base[t][2] * l / 63);

  // Techo oscuro y suelo marrón, más claros cuanto más cerca
  for (int y = 0; y < DM_H; y++)
  {
    uint32_t c = 0;
    if (y < DM_H / 2)
    {
      int v = 10 + y * 34 / (DM_H / 2);
      uint16_t p = DM_RGB(v, v, v + v / 3);
      d.techo[y] = p | ((uint32_t)p << 16);
    }
    else
    {
      int v = 22 + (y - DM_H / 2) * 70 / (DM_H / 2);
      uint16_t p = DM_RGB(v, v * 7 / 10, v / 2);
      d.suelo[y] = p | ((uint32_t)p << 16);
    }
    (void)c;
  }

  for (int i = 0; i < DM_NEN; i++)
  {
    d.en[i].x = DM_SPAWN[i][0];
    d.en[i].y = DM_SPAWN[i][1];
    d.en[i].hp = 3;
  }
  d.px = DM_WP[0][0];
  d.py = DM_WP[0][1];
  d.ang = 0;
  d.wp = 1;
  d.wpDir = 1;
}

// ¿Hay línea de visión libre entre dos puntos?
static bool dmLibre(float x1, float y1, float x2, float y2)
{
  float dx = x2 - x1, dy = y2 - y1;
  int n = (int)(sqrtf(dx * dx + dy * dy) / 0.12f) + 1;
  for (int k = 1; k < n; k++)
  {
    float t = (float)k / n;
    if (DM_MAP[(int)(y1 + dy * t)][(int)(x1 + dx * t)])
      return false;
  }
  return true;
}

static float dmNorm(float a)
{
  while (a > 3.14159265f)
    a -= 6.2831853f;
  while (a < -3.14159265f)
    a += 6.2831853f;
  return a;
}

// La CPU juega: apunta, dispara, o sigue el recorrido
static void dmUpdate(uint32_t now, float dt)
{
  DmMem &d = *dmM;

  for (int i = 0; i < DM_NEN; i++)
  {
    DmEn &e = d.en[i];
    if (e.estado == 1 && m8axPlazoVencido(now, e.t))
    {
      e.estado = 2;
      e.t = now + 6000 + (esp_random() % 4000);
    }
    else if (e.estado == 2 && m8axPlazoVencido(now, e.t))
    {
      e.estado = 0;
      e.hp = 3;
    }
  }

  // Objetivo: el demonio vivo más cercano que se ve
  int obj = -1;
  float mejorD = 99.0f, dif = 0;
  for (int i = 0; i < DM_NEN; i++)
  {
    DmEn &e = d.en[i];
    if (e.estado != 0)
      continue;
    float ex = e.x - d.px, ey = e.y - d.py;
    float dist = sqrtf(ex * ex + ey * ey);
    if (dist > 8.0f || dist >= mejorD)
      continue;
    float a = dmNorm(atan2f(ey, ex) - d.ang);
    if (fabsf(a) > 0.8f || !dmLibre(d.px, d.py, e.x, e.y))
      continue;
    obj = i;
    mejorD = dist;
    dif = a;
  }

  float giro = 3.2f * dt, vel = 0;
  if (obj >= 0)
  {
    d.ang += (dif > giro) ? giro : (dif < -giro ? -giro : dif);
    if (fabsf(dif) < 0.07f && m8axPlazoVencido(now, d.disparoSig))
    {
      d.disparoSig = now + 300 + (esp_random() & 127);
      d.armaHasta = now + 90;
      d.evDisparo = 1;
      DmEn &e = d.en[obj];
      e.hp--;
      e.flash = now + 90;
      if (e.hp <= 0)
      {
        e.estado = 1;
        e.t = now + 350;
        d.kills++;
        d.evKill = 1;
      }
    }
    if (mejorD > 2.6f)
      vel = 1.2f;
  }
  else
  {
    float tx = DM_WP[d.wp][0] - d.px, ty = DM_WP[d.wp][1] - d.py;
    float a = dmNorm(atan2f(ty, tx) - d.ang);
    d.ang += (a > giro) ? giro : (a < -giro ? -giro : a);
    if (fabsf(a) < 0.35f)
      vel = 2.0f;
    if (tx * tx + ty * ty < 0.09f)
    {
      int nw = d.wp + d.wpDir;
      if (nw < 0 || nw >= DM_NWP)
      {
        d.wpDir = -d.wpDir;
        nw = d.wp + d.wpDir;
      }
      d.wp = nw;
      d.evWp = 1;
    }
  }
  if (d.ang > 100.0f || d.ang < -100.0f)
    d.ang = dmNorm(d.ang);

  if (vel > 0)
  {
    float cs = cosf(d.ang), sn = sinf(d.ang);
    float nx = d.px + cs * vel * dt, ny = d.py + sn * vel * dt;
    if (!DM_MAP[(int)d.py][(int)(nx + (cs > 0 ? 0.2f : -0.2f))])
      d.px = nx;
    if (!DM_MAP[(int)(ny + (sn > 0 ? 0.2f : -0.2f))][(int)d.px])
      d.py = ny;
    d.paso += dt * 9.0f;
  }
}

// Un píxel de demonio ( rejilla de 32x32 ). Devuelve 0 si es transparente.
static uint16_t dmSprPix(uint8_t tipo, int ux, int vy, int sombra, bool blanco, bool sangre)
{
  static const uint8_t col[3][3] = {{165, 100, 55}, {205, 115, 125}, {195, 45, 40}};
  int r = 0, g = 0, b = 0;
  bool on = false;
  int l = 220;
  if (tipo == 2) // cacodemonio: una bola con un ojo enorme
  {
    int dx = ux - 16, dy = vy - 15;
    int d2 = dx * dx + dy * dy;
    if (d2 <= 225)
    {
      on = true;
      l = 255 - d2 / 2;
      r = col[2][0];
      g = col[2][1];
      b = col[2][2];
      if (dy > 5 && dy < 12 && abs(dx) < 9 && ((ux + vy) & 3) == 0) // dientes
        r = g = b = 230;
      if (d2 <= 30)
      {
        r = g = b = 240;
        l = 255;
        if (d2 <= 8)
        {
          r = 30;
          g = 210;
          b = 40;
        }
      }
    }
  }
  else // humanoide: cabeza, cuerpo, brazos y dos patas
  {
    bool cab = ((ux - 16) * (ux - 16) + (vy - 7) * (vy - 7)) <= 28;
    bool cuerpo = (ux >= 10 && ux <= 21 && vy >= 12) && !(vy > 24 && (ux == 15 || ux == 16));
    bool brazo = (vy >= 13 && vy <= 24) && ((ux >= 5 && ux <= 9) || (ux >= 22 && ux <= 26));
    if (cab || cuerpo || brazo)
    {
      on = true;
      l = 235 - abs(ux - 16) * 5 + ((ux * 5 + vy * 3) & 15);
      r = col[tipo][0];
      g = col[tipo][1];
      b = col[tipo][2];
      if (cab && vy == 6 && (ux == 14 || ux == 18))
      {
        r = 255;
        g = 235;
        b = 40;
        l = 255;
      }
      if (tipo == 0 && vy < 4 && (ux == 13 || ux == 19)) // cuernos
        r = g = b = 210;
    }
  }
  if (!on)
    return 0;
  if (blanco)
    r = g = b = 255;
  else if (sangre)
  {
    r = 210;
    g = 25;
    b = 10;
  }
  if (l > 255)
    l = 255;
  if (l < 0)
    l = 0;
  r = (r * l >> 8) * sombra >> 8;
  g = (g * l >> 8) * sombra >> 8;
  b = (b * l >> 8) * sombra >> 8;
  uint16_t c = DM_RGB(r, g, b);
  return c ? c : 1;
}

// Dibuja todo el fotograma, columna a columna
static void dmRender(uint32_t now)
{
  DmMem &d = *dmM;
  float dx = cosf(d.ang), dy = sinf(d.ang);
  float plx = -dy * 0.66f, ply = dx * 0.66f;

  // Demonios visibles, proyectados y ordenados del más lejano al más cercano
  DmSpr sp[DM_NEN];
  int ns = 0;
  float inv = 1.0f / (plx * dy - dx * ply);
  for (int i = 0; i < DM_NEN; i++)
  {
    DmEn &e = d.en[i];
    if (e.estado == 2)
      continue;
    float ex = e.x - d.px, ey = e.y - d.py;
    float tx = inv * (dy * ex - dx * ey);
    float ty = inv * (-ply * ex + plx * ey);
    if (ty < 0.25f)
      continue;
    int hh = (int)(DM_H * 0.8f / ty);
    float suelo = DM_H / 2 + DM_H * 0.5f / ty;
    if (e.estado == 1) // cayendo: se encoge mientras se pone rojo
    {
      int resta = (int)(e.t - now);
      if (resta < 0)
        resta = 0;
      if (resta > 350)
        resta = 350;
      hh = (int)(hh * (0.35f + 0.65f * resta / 350.0f));
    }
    int wc = hh / DM_COLW;
    int sx = (int)((DM_COLS / 2) * (1.0f + tx / ty));
    if (wc < 2 || hh < 2 || sx + wc / 2 <= 0 || sx - wc / 2 >= DM_COLS)
      continue;
    DmSpr s;
    s.i = i;
    s.tipo = i % 3;
    int sh = 255 - (int)(ty * 22.0f);
    s.sombra = sh < 50 ? 50 : sh;
    s.blanco = !m8axPlazoVencido(now, e.flash);
    s.sangre = e.estado == 1;
    s.cl = sx - wc / 2;
    s.cr = s.cl + wc;
    s.h = hh;
    s.top = (int)suelo - hh;
    s.dist = ty;
    int k = ns++;
    while (k > 0 && sp[k - 1].dist < s.dist) // inserción: lejos primero
    {
      sp[k] = sp[k - 1];
      k--;
    }
    sp[k] = s;
  }

  int bob = (int)(sinf(d.paso) * 3.0f);
  int gTop = DM_H - 58 + (bob < 0 ? -bob : bob) + (!m8axPlazoVencido(now, d.armaHasta) ? 7 : 0);
  bool fuego = !m8axPlazoVencido(now, d.armaHasta);

  tft.startWrite();
  for (int c = 0; c < DM_COLS; c++)
  {
    float cam = 2.0f * c / DM_COLS - 1.0f;
    float rdx = dx + plx * cam, rdy = dy + ply * cam;
    int mx = (int)d.px, my = (int)d.py;
    float ddx = (rdx == 0) ? 1e30f : fabsf(1.0f / rdx);
    float ddy = (rdy == 0) ? 1e30f : fabsf(1.0f / rdy);
    int stx, sty;
    float sdx, sdy;
    if (rdx < 0)
    {
      stx = -1;
      sdx = (d.px - mx) * ddx;
    }
    else
    {
      stx = 1;
      sdx = (mx + 1.0f - d.px) * ddx;
    }
    if (rdy < 0)
    {
      sty = -1;
      sdy = (d.py - my) * ddy;
    }
    else
    {
      sty = 1;
      sdy = (my + 1.0f - d.py) * ddy;
    }
    int lado = 0, tipo = 1;
    for (int it = 0; it < 32; it++)
    {
      if (sdx < sdy)
      {
        sdx += ddx;
        mx += stx;
        lado = 0;
      }
      else
      {
        sdy += ddy;
        my += sty;
        lado = 1;
      }
      if (DM_MAP[my][mx])
      {
        tipo = DM_MAP[my][mx];
        break;
      }
    }
    float perp = (lado == 0) ? sdx - ddx : sdy - ddy;
    if (perp < 0.1f)
      perp = 0.1f;
    float wx = (lado == 0) ? d.py + perp * rdy : d.px + perp * rdx;
    wx -= floorf(wx);
    int tx = (int)(wx * 16.0f) & 15;
    int lineH = (int)(DM_H / perp);
    if (lineH < 1)
      lineH = 1;
    int top = DM_H / 2 - lineH / 2;
    int bot = top + lineH;
    int sh = 255 - (int)(perp * 26.0f);
    if (sh < 30)
      sh = 30;
    if (lado == 1)
      sh = sh * 3 / 4;

    int y0 = top < 0 ? 0 : top;
    int y1 = bot > DM_H ? DM_H : bot;
    for (int y = 0; y < y0; y++)
      d.col[y] = d.techo[y];
    uint32_t step = (16u << 16) / (uint32_t)lineH;
    uint32_t tp = (uint32_t)(y0 - top) * step;
    const uint8_t *tex = d.tex[tipo - 1];
    const uint16_t *pl = d.pal[tipo - 1];
    for (int y = y0; y < y1; y++)
    {
      int lv = (tex[((tp >> 16) & 15) * 16 + tx] * sh) >> 9;
      tp += step;
      if (lv > 63)
        lv = 63;
      uint32_t cc = pl[lv];
      d.col[y] = cc | (cc << 16);
    }
    for (int y = y1; y < DM_H; y++)
      d.col[y] = d.suelo[y];

    // Demonios por delante de la pared
    for (int k = 0; k < ns; k++)
    {
      DmSpr &s = sp[k];
      if (c < s.cl || c >= s.cr || s.dist >= perp)
        continue;
      int ux = ((c - s.cl) * 32) / (s.cr - s.cl);
      int ys = s.top < 0 ? 0 : s.top;
      int ye = s.top + s.h;
      if (ye > DM_H)
        ye = DM_H;
      int vstep = (32 << 8) / s.h;
      int va = (ys - s.top) * vstep;
      for (int y = ys; y < ye; y++, va += vstep)
      {
        int vy = va >> 8;
        uint16_t cc = dmSprPix(s.tipo, ux, vy > 31 ? 31 : vy, s.sombra, s.blanco, s.sangre);
        if (cc)
          d.col[y] = cc | ((uint32_t)cc << 16);
      }
    }

    // Arma abajo en el centro, con fogonazo al disparar
    int gx = c - DM_COLS / 2;
    if (gx > -13 && gx < 13)
    {
      int ax = gx < 0 ? -gx : gx;
      for (int y = gTop; y < DM_H; y++)
      {
        int mitad = 2 + (y - gTop) / 7;
        if (ax <= mitad)
        {
          int g = 60 + (13 - ax) * 6 - ((y - gTop) < 3 ? 25 : 0);
          if (ax == mitad)
            g = 28;
          uint16_t cc = DM_RGB(g, g, g + 12);
          d.col[y] = cc | ((uint32_t)cc << 16);
        }
      }
      if (fuego)
        for (int k = 1; k < 24; k++)
        {
          int hw = (k < 24 - k ? k : 24 - k) * 10 / 12;
          int y = gTop - k;
          if (y >= 0 && ax <= hw)
          {
            uint16_t cc = (ax <= hw / 2) ? DM_RGB(255, 235, 90) : DM_RGB(255, 140, 20);
            d.col[y] = cc | ((uint32_t)cc << 16);
          }
        }
    }

    tft.setAddrWindow(c * DM_COLW, 0, DM_COLW, DM_H);
    tft.pushColors((uint16_t *)d.col, DM_H * DM_COLW, true);
  }
  tft.endWrite();
}
// <<< DOOM MOTOR

void esp32_2432S028R_DoomScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!dmM)
  {
    liberaPantallasMem();
    dmM = (DmMem *)malloc(sizeof(DmMem));
    if (!dmM)
    {
      Serial.println("M8AX - Doom: No Hay RAM Libre");
      delay(1000);
      return;
    }
    dmInit();
    redraw = true;
  }
  const int dmMiPantalla = currentDisplayDriver->current_cyclic_screen;
  if (redraw)
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;

  char hashStr[16];
  snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
  char izq[24], der[24];
  char lastIzq[24] = "", lastDer[24] = "";

  unsigned long start = millis();
  unsigned long tFps = start;
  unsigned long lastHud = 0;
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  unsigned long ledApagarEn = 0;
  uint32_t frames = 0;
  static int fps = 0;
  dmM->ultimo = start;
  pongLeds(false);

  while (millis() - start < DM_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil (misma lógica que el Pong) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    // ---- LEDs: apagado del destello que toque ----
    if (ledApagarEn && m8axPlazoVencido(now, ledApagarEn))
    {
      pongLeds(false);
      ledApagarEn = 0;
    }

    // ---- La CPU juega un paso ----
    float dt = (now - dmM->ultimo) / 1000.0f;
    if (dt > 0.1f)
      dt = 0.1f;
    dmM->ultimo = now;
    dmUpdate(now, dt);

    // ---- LEDs: blanco al matar, verde al llegar a un punto, rojo al disparar ----
    if (dmM->evKill)
    {
      pongLeds(true);
      ledApagarEn = now + 90;
    }
    else if (dmM->evWp)
    {
      digitalWrite(LED_PIN, HIGH);
      digitalWrite(LED_PIN_G, LOW);
      digitalWrite(LED_PIN_B, HIGH);
      ledApagarEn = now + 70;
    }
    else if (dmM->evDisparo)
    {
      digitalWrite(LED_PIN, LOW);
      digitalWrite(LED_PIN_G, HIGH);
      digitalWrite(LED_PIN_B, HIGH);
      ledApagarEn = now + 35;
    }
    dmM->evKill = dmM->evWp = dmM->evDisparo = 0;

    dmRender(now);
    frames++;

    now = millis();
    if (now - tFps >= 1000)
    {
      fps = (int)(frames * 1000UL / (now - tFps));
      frames = 0;
      tFps = now;
    }

    // ---- Hashrate (cada segundo) ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
    }

    // ---- Textos de abajo ----
    if (now - lastHud >= 200)
    {
      lastHud = now;
      snprintf(izq, sizeof(izq), "M8AX.DOOM %dFPS K:%u", fps, (unsigned)dmM->kills);
      snprintf(der, sizeof(der), "%s KH/s", hashStr);
      if (strcmp(izq, lastIzq) != 0 || strcmp(der, lastDer) != 0)
      {
        tft.setFreeFont(NULL);
        tft.setTextFont(1);
        tft.setTextSize(1);
        tft.setTextColor(TFT_WHITE, TFT_BLACK);
        tft.setTextPadding(150);
        tft.setTextDatum(TL_DATUM);
        tft.drawString(izq, 4, 158);
        tft.setTextDatum(TR_DATUM);
        tft.drawString(der, 316, 158);
        tft.setTextPadding(0);
        tft.setTextDatum(TL_DATUM);
        tft.setTextSize(2);
        strcpy(lastIzq, izq);
        strcpy(lastDer, der);
      }
    }
    webAtender();
    delay(1);
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  if (currentDisplayDriver->current_cyclic_screen != dmMiPantalla)
  {
    free(dmM);
    dmM = NULL;
  }

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: ASTEROIDES M8AX - Los asteroides de toda la vida, pero jugados por la CPU del ESP32 para ESP32_2432S028R
 *   --------------------------------------------------------------------------------------------------------------------
 *
 *   La nave se pilota sola. Cada pocos fotogramas el ESP32 se inventa 144 futuros distintos para los próximos
 *   segundos ( gira a un lado, gira al otro, acelera, deja de acelerar, durante más o menos tiempo y encadenando
 *   dos maniobras ), los simula uno por uno con todas las rocas moviéndose, y se queda con el que menos
 *   choca y mejor deja la puntería. Al disparar no apunta a donde está la roca, sino a donde va a estar cuando
 *   llegue la bala. Si la cosa se pone fea y tarda mucho en pensar, se toma más fotogramas entre una decisión y
 *   otra para que la animación no se arrastre.
 *
 *   La pantalla se pinta entera cada fotograma en un buffer de 4 bits por píxel ( 16 colores ) y se manda de
 *   golpe al TFT, así que no parpadea. Antes de pintar, todo lo que había se apaga un escalón en su rampa de
 *   color, por eso las balas, las llamas y las explosiones dejan estela como en las pantallas vectoriales
 *   de las recreativas. Hay estrellas en tres capas que se mueven al revés de la nave, partículas, ondas
 *   de choque y temblor de pantalla cuando revienta algo grande.
 *
 *   LEDs: destello ROJO corto al disparar, VERDE al romper una roca y los TRES a la vez si destruyen la nave.
 *   Abajo van los puntos, la ola y las vidas. Si la nave pierde las tres vidas, empieza otra partida sola.
 *
 *   Memoria: unos 22 KB en el heap ( casi todo es el buffer de pantalla ), que se piden al entrar en la pantalla
 *   y se liberan al salir a otra, como el ajedrez y el Doom. Si no hay RAM, se salta la pantalla sin pintar nada.
 *
 *   Para activarla: pegar este bloque justo antes de analiCadaSegundo, meter esp32_2432S028R_AsteroidesScreen en el
 *   array esp32_2432S028RCyclicScreens[] y añadir en analiCadaSegundo, debajo del if de galM, este otro:
 *   if (astM && pantallaActual != esp32_2432S028R_AsteroidesScreen) { free(astM); astM = NULL; }
 *
 ****************************************************************************************************************/

// >>> ASTEROIDES MOTOR
#define AST_W 320
#define AST_H 120
#define AST_Y0 28 // el HUD de arriba ocupa hasta la 26 y el de abajo empieza en la 150
#define AST_FRAME_MS 20
#define AST_SLICE_MS 5000
#define AST_MAXA 20
#define AST_MAXB 5
#define AST_MAXP 64
#define AST_NSTAR 32
#define AST_NV 9
#define AST_HORIZ 36 // fotogramas que mira hacia delante al pensar
#define AST_ROT 0.13f
#define AST_EMPUJE 0.19f
#define AST_ROZA 0.992f
#define AST_VMAX 3.4f
#define AST_BVEL 6.2f
#define AST_BVIDA 32
#define AST_RANGO2 22500.0f
#define AST_PI 3.14159265f
#define AST_RGB(r, g, b) ((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)))

// 0 negro | 1-2 estrellas | 3-6 blanco y sus grises | 7-10 fuego | 11-13 cian | 14-15 verde
static const uint16_t AST_PAL[16] = {
    AST_RGB(0, 0, 0), AST_RGB(24, 28, 64), AST_RGB(80, 90, 140), AST_RGB(255, 255, 255),
    AST_RGB(205, 205, 215), AST_RGB(135, 135, 155), AST_RGB(62, 62, 78), AST_RGB(255, 240, 120),
    AST_RGB(255, 150, 30), AST_RGB(230, 50, 20), AST_RGB(110, 20, 10), AST_RGB(120, 255, 255),
    AST_RGB(40, 170, 200), AST_RGB(10, 70, 100), AST_RGB(80, 255, 120), AST_RGB(20, 110, 50)};
// a qué color pasa cada uno en el siguiente fotograma
static const uint8_t AST_DEC[16] = {0, 0, 1, 4, 5, 6, 0, 8, 9, 10, 0, 12, 13, 0, 15, 0};
static const float AST_RAD[4] = {0.0f, 5.0f, 9.5f, 16.0f};
static const uint16_t AST_PTS[4] = {0, 100, 50, 20};
static const float AST_VAL[4] = {0.0f, 1.4f, 1.1f, 0.9f};

struct AstRoca
{
  float x, y, vx, vy, ang, vang;
  uint8_t tam, seed, flash; // tam: 0 libre, 1 chica, 2 media, 3 grande
};

struct AstBala
{
  float x, y, vx, vy;
  uint8_t vida;
};

struct AstPart
{
  float x, y, vx, vy;
  uint8_t vida, tipo; // 0 fuego, 1 blanca, 2 cian
};

struct AstOnda
{
  float x, y;
  uint8_t r, vida;
};

struct AstEstr
{
  float x, y;
  uint8_t capa;
};

struct AstMem
{
  uint8_t fb[AST_W * AST_H / 2];
  uint16_t linea[AST_W];
  AstRoca ro[AST_MAXA];
  AstBala ba[AST_MAXB];
  AstPart pt[AST_MAXP];
  AstOnda on[3];
  AstEstr es[AST_NSTAR];
  float nx, ny, nvx, nvy, nang;
  int8_t ctlRot, shx, shy, shk;
  uint8_t ctlEmp, empuje, viva, vidas, cadencia, planCnt, planCada, ipt;
  uint16_t inmune, reaparece, pausaOla, finTimer, ola;
  uint32_t puntos, mejor, frame, ledOff;
  uint8_t ledPrio;
  char tIzq[16], tCen[12], tDer[12];
};
static AstMem *astM = NULL;
static uint32_t astRecord = 0;

struct AstCtx
{
  int n;
  float nx, ny, nvx, nvy, hx, hy, cs, sn;
  float x[AST_MAXA], y[AST_MAXA], vx[AST_MAXA], vy[AST_MAXA];
  float lim2[AST_MAXA], cer2[AST_MAXA], aim2[AST_MAXA], val[AST_MAXA];
};

static inline uint32_t astRnd(uint32_t n) { return esp_random() % n; }
static inline float astRf() { return (esp_random() & 0xFFFF) * (1.0f / 65535.0f); }

static inline float astDel(float d, float L)
{
  if (d > L * 0.5f)
    d -= L;
  else if (d < -L * 0.5f)
    d += L;
  return d;
}

static inline void astPix(int x, int y, uint8_t c)
{
  if ((unsigned)x >= AST_W || (unsigned)y >= AST_H)
    return;
  uint8_t *p = &astM->fb[y * (AST_W / 2) + (x >> 1)];
  if (x & 1)
    *p = (*p & 0x0F) | (c << 4);
  else
    *p = (*p & 0xF0) | c;
}

static void astLinea(int x0, int y0, int x1, int y1, uint8_t c)
{
  int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
  int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
  int err = dx + dy;
  for (;;)
  {
    astPix(x0, y0, c);
    if (x0 == x1 && y0 == y1)
      break;
    int e2 = 2 * err;
    if (e2 >= dy)
    {
      err += dy;
      x0 += sx;
    }
    if (e2 <= dx)
    {
      err += dx;
      y0 += sy;
    }
  }
}

static void astCirculo(int cx, int cy, int r, uint8_t c)
{
  int x = r, y = 0, d = 1 - r;
  while (x >= y)
  {
    astPix(cx + x, cy + y, c);
    astPix(cx - x, cy + y, c);
    astPix(cx + x, cy - y, c);
    astPix(cx - x, cy - y, c);
    astPix(cx + y, cy + x, c);
    astPix(cx - y, cy + x, c);
    astPix(cx + y, cy - x, c);
    astPix(cx - y, cy - x, c);
    y++;
    if (d < 0)
      d += 2 * y + 1;
    else
    {
      x--;
      d += 2 * (y - x) + 1;
    }
  }
}

// copias del dibujo que hacen falta cuando algo se sale por un borde y entra por el contrario
static int astOffs(float x, float y, float R, float *ox, float *oy)
{
  float xs[2] = {0, 0}, ys[2] = {0, 0};
  int nx = 1, ny = 1, n = 0;
  if (x - R < 0)
    xs[nx++] = AST_W;
  else if (x + R >= AST_W)
    xs[nx++] = -AST_W;
  if (y - R < 0)
    ys[ny++] = AST_H;
  else if (y + R >= AST_H)
    ys[ny++] = -AST_H;
  for (int a = 0; a < nx; a++)
    for (int b = 0; b < ny; b++)
    {
      ox[n] = xs[a];
      oy[n] = ys[b];
      n++;
    }
  return n;
}

static inline float astRadioV(uint8_t seed, int i)
{
  uint32_t h = (uint32_t)(seed + 7) * 2654435761u;
  h ^= (uint32_t)(i + 3) * 40503u;
  h *= 2246822519u;
  h ^= h >> 15;
  return 0.68f + ((h >> 4) & 255) * (0.40f / 255.0f);
}

static void astDibRoca(const AstRoca &r, uint8_t col)
{
  float R = AST_RAD[r.tam];
  float lx[AST_NV], ly[AST_NV], ox[4], oy[4];
  for (int i = 0; i < AST_NV; i++)
  {
    float a = r.ang + i * (2.0f * AST_PI / AST_NV);
    float rr = R * astRadioV(r.seed, i);
    lx[i] = cosf(a) * rr;
    ly[i] = sinf(a) * rr;
  }
  int n = astOffs(r.x, r.y, R + 1.0f, ox, oy);
  for (int k = 0; k < n; k++)
  {
    float cx = r.x + ox[k] + astM->shx, cy = r.y + oy[k] + astM->shy;
    for (int i = 0; i < AST_NV; i++)
    {
      int j = (i + 1) % AST_NV;
      astLinea((int)(cx + lx[i] + 0.5f), (int)(cy + ly[i] + 0.5f), (int)(cx + lx[j] + 0.5f), (int)(cy + ly[j] + 0.5f), col);
    }
  }
}

static void astDibNave(float x, float y, float ang, uint8_t col, bool llama, bool escudo)
{
  static const float P[4][2] = {{9.0f, 0.0f}, {-6.0f, -5.5f}, {-3.0f, 0.0f}, {-6.0f, 5.5f}};
  float ca = cosf(ang), sa = sinf(ang), ox[4], oy[4];
  int n = astOffs(x, y, 14.0f, ox, oy);
  for (int k = 0; k < n; k++)
  {
    float cx = x + ox[k] + astM->shx, cy = y + oy[k] + astM->shy;
    int X[4], Y[4];
    for (int i = 0; i < 4; i++)
    {
      X[i] = (int)(cx + P[i][0] * ca - P[i][1] * sa + 0.5f);
      Y[i] = (int)(cy + P[i][0] * sa + P[i][1] * ca + 0.5f);
    }
    for (int i = 0; i < 4; i++)
    {
      int j = (i + 1) & 3;
      astLinea(X[i], Y[i], X[j], Y[j], col);
    }
    if (llama)
    {
      float L = 5.0f + astRnd(8), s = (astRf() - 0.5f) * 3.0f;
      float fx = -3.0f - L, fy = s;
      astLinea((int)(cx - 3.0f * ca + 0.5f), (int)(cy - 3.0f * sa + 0.5f),
               (int)(cx + fx * ca - fy * sa + 0.5f), (int)(cy + fx * sa + fy * ca + 0.5f), 8);
      fx = -3.0f - L * 0.55f;
      fy = s * 0.4f;
      astLinea((int)(cx - 3.0f * ca + 0.5f), (int)(cy - 3.0f * sa + 0.5f),
               (int)(cx + fx * ca - fy * sa + 0.5f), (int)(cy + fx * sa + fy * ca + 0.5f), 7);
    }
    if (escudo)
      astCirculo((int)(cx + 0.5f), (int)(cy + 0.5f), 11 + (astM->frame & 3), 14);
  }
}

static void astLed(uint8_t prio, bool r, bool g, bool b, uint16_t ms, uint32_t now)
{
  if (astM->ledOff && prio < astM->ledPrio)
    return;
  digitalWrite(LED_PIN, r ? LOW : HIGH);
  digitalWrite(LED_PIN_G, g ? LOW : HIGH);
  digitalWrite(LED_PIN_B, b ? LOW : HIGH);
  astM->ledOff = now + ms;
  astM->ledPrio = prio;
}

static void astChispas(float x, float y, int n, float vel, uint8_t tipo)
{
  AstMem &m = *astM;
  for (int k = 0; k < n; k++)
  {
    int idx = -1;
    for (int i = 0; i < AST_MAXP; i++)
    {
      uint8_t j = (m.ipt + i) % AST_MAXP;
      if (!m.pt[j].vida)
      {
        idx = j;
        m.ipt = (j + 1) % AST_MAXP;
        break;
      }
    }
    if (idx < 0)
      return;
    float a = astRf() * 2.0f * AST_PI, v = vel * (0.25f + astRf());
    AstPart &p = m.pt[idx];
    p.x = x;
    p.y = y;
    p.vx = cosf(a) * v;
    p.vy = sinf(a) * v;
    p.vida = 14 + astRnd(24);
    p.tipo = tipo;
  }
}

static void astOnda(float x, float y)
{
  AstMem &m = *astM;
  for (int i = 0; i < 3; i++)
    if (!m.on[i].vida)
    {
      m.on[i].x = x;
      m.on[i].y = y;
      m.on[i].r = 2;
      m.on[i].vida = 18;
      return;
    }
}

static void astNave()
{
  AstMem &m = *astM;
  m.nx = AST_W / 2;
  m.ny = AST_H / 2;
  m.nvx = m.nvy = 0;
  m.nang = -AST_PI / 2;
  m.ctlRot = 0;
  m.ctlEmp = 0;
  m.empuje = 0;
  m.cadencia = 0;
  m.planCnt = 0;
  m.viva = 1;
  m.inmune = 110;
}

static void astNuevaOla()
{
  AstMem &m = *astM;
  m.ola++;
  int n = 3 + m.ola;
  if (n > 10)
    n = 10;
  float sf = 1.0f + 0.10f * m.ola;
  if (sf > 2.2f)
    sf = 2.2f;
  for (int k = 0; k < n; k++)
  {
    int idx = -1;
    for (int i = 0; i < AST_MAXA; i++)
      if (!m.ro[i].tam)
      {
        idx = i;
        break;
      }
    if (idx < 0)
      break;
    AstRoca &r = m.ro[idx];
    for (int t = 0; t < 24; t++)
    {
      r.x = astRnd(AST_W);
      r.y = astRnd(AST_H);
      float dx = astDel(r.x - m.nx, AST_W), dy = astDel(r.y - m.ny, AST_H);
      if (dx * dx + dy * dy > 3600.0f)
        break;
    }
    float a = astRf() * 2.0f * AST_PI, v = (0.35f + astRf() * 0.4f) * sf;
    r.vx = cosf(a) * v;
    r.vy = sinf(a) * v;
    r.ang = astRf() * 6.28f;
    r.vang = (astRf() - 0.5f) * 0.08f;
    r.tam = 3;
    r.seed = astRnd(256);
    r.flash = 0;
  }
  astOnda(m.nx, m.ny);
}

static void astNuevaPartida()
{
  AstMem &m = *astM;
  memset(m.ro, 0, sizeof(m.ro));
  memset(m.ba, 0, sizeof(m.ba));
  memset(m.pt, 0, sizeof(m.pt));
  memset(m.on, 0, sizeof(m.on));
  m.puntos = 0;
  m.ola = 0;
  m.vidas = 3;
  m.pausaOla = 0;
  m.finTimer = 0;
  m.reaparece = 0;
  astNave();
  astNuevaOla();
}

static void astInit()
{
  AstMem &m = *astM;
  memset(m.fb, 0, sizeof(m.fb));
  m.planCada = 4;
  m.frame = 0;
  m.ledOff = 0;
  m.ledPrio = 0;
  m.shk = m.shx = m.shy = 0;
  m.tIzq[0] = m.tCen[0] = m.tDer[0] = 0;
  for (int i = 0; i < AST_NSTAR; i++)
  {
    m.es[i].x = astRnd(AST_W);
    m.es[i].y = astRnd(AST_H);
    m.es[i].capa = i % 3;
  }
  astNuevaPartida();
}

// rompe la roca i: puntos, chispas y los dos trozos en que se parte
static void astRomper(int i, uint32_t now)
{
  AstMem &m = *astM;
  AstRoca r = m.ro[i];
  m.ro[i].tam = 0;
  m.puntos += AST_PTS[r.tam];
  if (m.puntos > astRecord)
    astRecord = m.puntos;
  astChispas(r.x, r.y, 6 + r.tam * 6, 1.0f + r.tam * 0.5f, 0);
  astChispas(r.x, r.y, 3 + r.tam * 2, 1.6f, 1);
  if (r.tam == 3)
  {
    astOnda(r.x, r.y);
    if (m.shk < 3)
      m.shk = 3;
  }
  astLed(2, false, true, false, 40, now);
  if (r.tam > 1)
  {
    for (int h = 0; h < 2; h++)
    {
      int idx = -1;
      for (int k = 0; k < AST_MAXA; k++)
        if (!m.ro[k].tam)
        {
          idx = k;
          break;
        }
      if (idx < 0)
        return;
      AstRoca &c = m.ro[idx];
      float a = astRf() * 2.0f * AST_PI, v = 0.5f + astRf() * 0.7f;
      c.x = r.x;
      c.y = r.y;
      c.vx = r.vx * 0.5f + cosf(a) * v;
      c.vy = r.vy * 0.5f + sinf(a) * v;
      c.ang = astRf() * 6.28f;
      c.vang = (astRf() - 0.5f) * 0.14f;
      c.tam = r.tam - 1;
      c.seed = astRnd(256);
      c.flash = 6;
    }
  }
}

static void astMuereNave(uint32_t now)
{
  AstMem &m = *astM;
  m.viva = 0;
  m.empuje = 0;
  astChispas(m.nx, m.ny, 22, 2.6f, 2);
  astChispas(m.nx, m.ny, 26, 2.2f, 0);
  astChispas(m.nx, m.ny, 14, 3.0f, 1);
  astOnda(m.nx, m.ny);
  m.shk = 7;
  astLed(3, true, true, true, 140, now);
  if (m.vidas)
    m.vidas--;
  if (m.vidas)
    m.reaparece = 60;
  else
    m.finTimer = 110;
}

// simula un futuro de la nave: dos maniobras seguidas y luego dejarse llevar. Cuanto mayor, mejor
static float astSimular(const AstCtx &C, int r1, int e1, int h1, int r2, int e2, int h2)
{
  float x = C.nx, y = C.ny, vx = C.nvx, vy = C.nvy, hx = C.hx, hy = C.hy;
  float px[AST_MAXA], py[AST_MAXA], sc = 0.0f;
  const int n = C.n;
  for (int i = 0; i < n; i++)
  {
    px[i] = C.x[i];
    py[i] = C.y[i];
  }
  for (int t = 1; t <= AST_HORIZ; t++)
  {
    int rot, emp;
    if (t <= h1)
    {
      rot = r1;
      emp = e1;
    }
    else if (t <= h1 + h2)
    {
      rot = r2;
      emp = e2;
    }
    else
    {
      rot = 0;
      emp = 0;
    }
    if (rot)
    {
      float nhx = hx * C.cs - rot * C.sn * hy;
      float nhy = hy * C.cs + rot * C.sn * hx;
      hx = nhx;
      hy = nhy;
    }
    if (emp)
    {
      vx += hx * AST_EMPUJE;
      vy += hy * AST_EMPUJE;
    }
    vx *= AST_ROZA;
    vy *= AST_ROZA;
    float v2 = vx * vx + vy * vy;
    if (v2 > AST_VMAX * AST_VMAX)
    {
      float k = AST_VMAX / sqrtf(v2);
      vx *= k;
      vy *= k;
    }
    x += vx;
    y += vy;
    if (x < 0)
      x += AST_W;
    else if (x >= AST_W)
      x -= AST_W;
    if (y < 0)
      y += AST_H;
    else if (y >= AST_H)
      y -= AST_H;
    const bool mirar = (t % 3) == 0;
    for (int i = 0; i < n; i++)
    {
      float ax = px[i] + C.vx[i], ay = py[i] + C.vy[i];
      if (ax < 0)
        ax += AST_W;
      else if (ax >= AST_W)
        ax -= AST_W;
      if (ay < 0)
        ay += AST_H;
      else if (ay >= AST_H)
        ay -= AST_H;
      px[i] = ax;
      py[i] = ay;
      float dx = ax - x, dy = ay - y;
      if (dx > AST_W * 0.5f)
        dx -= AST_W;
      else if (dx < -AST_W * 0.5f)
        dx += AST_W;
      if (dy > AST_H * 0.5f)
        dy -= AST_H;
      else if (dy < -AST_H * 0.5f)
        dy += AST_H;
      float d2 = dx * dx + dy * dy;
      if (d2 < C.lim2[i])
        return sc - 1000.0f - 25.0f * (AST_HORIZ - t);
      if (d2 < C.cer2[i])
        sc -= (C.cer2[i] - d2) * 0.01f;
      if (mirar && d2 < AST_RANGO2)
      {
        float tau = (fabsf(dx) + fabsf(dy)) * 0.12f;
        float lx = dx + (C.vx[i] - vx) * tau, ly = dy + (C.vy[i] - vy) * tau;
        if (hx * lx + hy * ly > 0)
        {
          float cr = hx * ly - hy * lx;
          if (cr * cr < C.aim2[i])
            sc += C.val[i] * 3.0f * (1.0f - d2 * (1.0f / AST_RANGO2));
        }
      }
    }
  }
  sc -= (vx * vx + vy * vy) * 0.5f;
  return sc;
}

static void astPlanear()
{
  AstMem &m = *astM;
  AstCtx C;
  C.n = 0;
  for (int i = 0; i < AST_MAXA; i++)
  {
    const AstRoca &r = m.ro[i];
    if (!r.tam)
      continue;
    int k = C.n++;
    float R = AST_RAD[r.tam];
    C.x[k] = r.x;
    C.y[k] = r.y;
    C.vx[k] = r.vx;
    C.vy[k] = r.vy;
    float l = R * 0.85f + 5.0f + 0.5f;
    C.lim2[k] = l * l;
    l += 10.0f;
    C.cer2[k] = l * l;
    l = R * 0.9f + 1.5f;
    C.aim2[k] = l * l;
    C.val[k] = AST_VAL[r.tam];
  }
  if (!C.n)
  {
    m.ctlRot = 0;
    m.ctlEmp = 0;
    return;
  }
  C.nx = m.nx;
  C.ny = m.ny;
  C.nvx = m.nvx;
  C.nvy = m.nvy;
  C.hx = cosf(m.nang);
  C.hy = sinf(m.nang);
  C.cs = cosf(AST_ROT);
  C.sn = sinf(AST_ROT);
  static const int8_t RR[3] = {-1, 0, 1};
  static const uint8_t HH[2] = {3, 9};
  float mejor = -1e30f;
  int mr = 0, me = 0;
  for (int r1 = 0; r1 < 3; r1++)
    for (int e1 = 0; e1 < 2; e1++)
      for (int a = 0; a < 2; a++)
        for (int r2 = 0; r2 < 3; r2++)
          for (int e2 = 0; e2 < 2; e2++)
            for (int b = 0; b < 2; b++)
            {
              float s = astSimular(C, RR[r1], e1, HH[a], RR[r2], e2, HH[b]);
              if (s > mejor)
              {
                mejor = s;
                mr = RR[r1];
                me = e1;
              }
            }
  m.ctlRot = mr;
  m.ctlEmp = me;
}

// dispara si la bala, sumando la velocidad de la nave, va a pillar a alguna roca antes de que se apague
static bool astQuieroDisparar()
{
  AstMem &m = *astM;
  float hx = cosf(m.nang), hy = sinf(m.nang);
  const float B2 = AST_BVEL * AST_BVEL;
  for (int i = 0; i < AST_MAXA; i++)
  {
    const AstRoca &r = m.ro[i];
    if (!r.tam)
      continue;
    float dx = astDel(r.x - m.nx, AST_W), dy = astDel(r.y - m.ny, AST_H);
    float ux = r.vx - m.nvx, uy = r.vy - m.nvy;
    float A = ux * ux + uy * uy - B2, Bq = dx * ux + dy * uy, Cq = dx * dx + dy * dy;
    float t;
    if (fabsf(A) < 1e-4f)
    {
      if (fabsf(Bq) < 1e-6f)
        continue;
      t = -Cq / (2.0f * Bq);
    }
    else
    {
      float disc = Bq * Bq - A * Cq;
      if (disc < 0)
        continue;
      float sq = sqrtf(disc);
      float t1 = (-Bq - sq) / A, t2 = (-Bq + sq) / A;
      t = (t1 > 0 && (t1 < t2 || t2 <= 0)) ? t1 : t2;
    }
    if (t <= 0 || t > AST_BVIDA - 2)
      continue;
    float ix = dx + ux * t, iy = dy + uy * t;
    if (hx * ix + hy * iy <= 0)
      continue;
    float cr = hx * iy - hy * ix, R = AST_RAD[r.tam] * 0.8f + 1.0f;
    if (cr * cr < R * R)
      return true;
  }
  return false;
}

static void astActualizar(uint32_t now)
{
  AstMem &m = *astM;

  // ---- La nave ----
  if (m.viva)
  {
    if (m.planCnt == 0)
    {
      uint32_t t0 = micros();
      astPlanear();
      uint32_t dt = micros() - t0;
      uint32_t c = dt / 4000UL;
      m.planCada = c < 3 ? 3 : (c > 8 ? 8 : c);
      m.planCnt = m.planCada;
    }
    m.planCnt--;
    m.nang += m.ctlRot * AST_ROT;
    m.empuje = m.ctlEmp;
    if (m.empuje)
    {
      m.nvx += cosf(m.nang) * AST_EMPUJE;
      m.nvy += sinf(m.nang) * AST_EMPUJE;
    }
    m.nvx *= AST_ROZA;
    m.nvy *= AST_ROZA;
    float v2 = m.nvx * m.nvx + m.nvy * m.nvy;
    if (v2 > AST_VMAX * AST_VMAX)
    {
      float k = AST_VMAX / sqrtf(v2);
      m.nvx *= k;
      m.nvy *= k;
    }
    m.nx += m.nvx;
    m.ny += m.nvy;
    if (m.nx < 0)
      m.nx += AST_W;
    else if (m.nx >= AST_W)
      m.nx -= AST_W;
    if (m.ny < 0)
      m.ny += AST_H;
    else if (m.ny >= AST_H)
      m.ny -= AST_H;
    if (m.inmune)
      m.inmune--;
    if (m.cadencia)
      m.cadencia--;
    else if (astQuieroDisparar())
    {
      for (int i = 0; i < AST_MAXB; i++)
        if (!m.ba[i].vida)
        {
          float hx = cosf(m.nang), hy = sinf(m.nang);
          m.ba[i].x = m.nx + hx * 9.0f;
          m.ba[i].y = m.ny + hy * 9.0f;
          m.ba[i].vx = m.nvx + hx * AST_BVEL;
          m.ba[i].vy = m.nvy + hy * AST_BVEL;
          m.ba[i].vida = AST_BVIDA;
          m.cadencia = 7;
          astLed(1, true, false, false, 25, now);
          break;
        }
    }
  }
  else
  {
    if (m.vidas)
    {
      if (m.reaparece)
        m.reaparece--;
      if (!m.reaparece)
      {
        bool libre = true;
        for (int i = 0; i < AST_MAXA; i++)
          if (m.ro[i].tam)
          {
            float dx = astDel(m.ro[i].x - AST_W / 2, AST_W), dy = astDel(m.ro[i].y - AST_H / 2, AST_H);
            float l = AST_RAD[m.ro[i].tam] + 38.0f;
            if (dx * dx + dy * dy < l * l)
              libre = false;
          }
        if (libre)
          astNave();
        else
          m.reaparece = 4;
      }
    }
    else if (m.finTimer)
    {
      if (--m.finTimer == 0)
        astNuevaPartida();
    }
  }

  // ---- Balas ----
  for (int i = 0; i < AST_MAXB; i++)
  {
    AstBala &b = m.ba[i];
    if (!b.vida)
      continue;
    b.vida--;
    b.x += b.vx;
    b.y += b.vy;
    if (b.x < 0)
      b.x += AST_W;
    else if (b.x >= AST_W)
      b.x -= AST_W;
    if (b.y < 0)
      b.y += AST_H;
    else if (b.y >= AST_H)
      b.y -= AST_H;
    for (int k = 0; k < AST_MAXA; k++)
    {
      if (!m.ro[k].tam)
        continue;
      float dx = astDel(m.ro[k].x - b.x, AST_W), dy = astDel(m.ro[k].y - b.y, AST_H);
      float l = AST_RAD[m.ro[k].tam] * 0.9f + 1.5f;
      if (dx * dx + dy * dy < l * l)
      {
        b.vida = 0;
        astRomper(k, now);
        break;
      }
    }
  }

  // ---- Rocas ----
  int vivas = 0;
  for (int i = 0; i < AST_MAXA; i++)
  {
    AstRoca &r = m.ro[i];
    if (!r.tam)
      continue;
    vivas++;
    r.x += r.vx;
    r.y += r.vy;
    r.ang += r.vang;
    if (r.flash)
      r.flash--;
    if (r.x < 0)
      r.x += AST_W;
    else if (r.x >= AST_W)
      r.x -= AST_W;
    if (r.y < 0)
      r.y += AST_H;
    else if (r.y >= AST_H)
      r.y -= AST_H;
    if (m.viva && !m.inmune)
    {
      float dx = astDel(r.x - m.nx, AST_W), dy = astDel(r.y - m.ny, AST_H);
      float l = AST_RAD[r.tam] * 0.82f + 4.0f;
      if (dx * dx + dy * dy < l * l)
        astMuereNave(now);
    }
  }
  if (!vivas)
  {
    if (!m.pausaOla)
      m.pausaOla = 45;
    else if (--m.pausaOla == 0)
      astNuevaOla();
  }

  // ---- Partículas, ondas y estrellas ----
  for (int i = 0; i < AST_MAXP; i++)
  {
    AstPart &p = m.pt[i];
    if (!p.vida)
      continue;
    p.vida--;
    p.x += p.vx;
    p.y += p.vy;
    p.vx *= 0.96f;
    p.vy *= 0.96f;
  }
  for (int i = 0; i < 3; i++)
    if (m.on[i].vida)
    {
      m.on[i].vida--;
      m.on[i].r += 3;
    }
  for (int i = 0; i < AST_NSTAR; i++)
  {
    static const float F[3] = {0.10f, 0.25f, 0.50f};
    AstEstr &e = m.es[i];
    e.x -= m.nvx * F[e.capa];
    e.y -= m.nvy * F[e.capa];
    if (e.x < 0)
      e.x += AST_W;
    else if (e.x >= AST_W)
      e.x -= AST_W;
    if (e.y < 0)
      e.y += AST_H;
    else if (e.y >= AST_H)
      e.y -= AST_H;
  }
}

static void astDibujar()
{
  AstMem &m = *astM;
  uint8_t *f = m.fb;
  for (int i = 0; i < AST_W * AST_H / 2; i++)
  {
    uint8_t b = f[i];
    f[i] = (AST_DEC[b >> 4] << 4) | AST_DEC[b & 15];
  }
  for (int i = 0; i < AST_NSTAR; i++)
  {
    const AstEstr &e = m.es[i];
    uint8_t c = e.capa == 0 ? 1 : 2;
    if (astRnd(60) == 0)
      c = 3;
    astPix((int)e.x + m.shx, (int)e.y + m.shy, c);
  }
  for (int i = 0; i < AST_MAXA; i++)
    if (m.ro[i].tam)
      astDibRoca(m.ro[i], m.ro[i].flash ? 3 : (m.ro[i].tam == 1 ? 3 : 4));
  for (int i = 0; i < AST_MAXB; i++)
    if (m.ba[i].vida)
    {
      const AstBala &b = m.ba[i];
      astLinea((int)b.x + m.shx, (int)b.y + m.shy, (int)(b.x - b.vx * 0.7f) + m.shx, (int)(b.y - b.vy * 0.7f) + m.shy, 14);
    }
  for (int i = 0; i < AST_MAXP; i++)
    if (m.pt[i].vida)
    {
      const AstPart &p = m.pt[i];
      uint8_t v = p.vida, c;
      if (p.tipo == 0)
        c = v > 24 ? 7 : (v > 14 ? 8 : (v > 6 ? 9 : 10));
      else if (p.tipo == 1)
        c = v > 20 ? 3 : (v > 12 ? 4 : (v > 5 ? 5 : 6));
      else
        c = v > 18 ? 11 : (v > 8 ? 12 : 13);
      int px = (int)p.x + m.shx, py = (int)p.y + m.shy;
      astPix(px, py, c);
      if (v > 16)
      {
        astPix(px + 1, py, c);
        astPix(px, py + 1, c);
      }
    }
  for (int i = 0; i < 3; i++)
    if (m.on[i].vida)
    {
      uint8_t v = m.on[i].vida;
      astCirculo((int)m.on[i].x + m.shx, (int)m.on[i].y + m.shy, m.on[i].r, v > 12 ? 3 : (v > 7 ? 4 : (v > 3 ? 5 : 6)));
    }
  if (m.viva)
  {
    bool visible = !m.inmune || (m.frame & 2);
    if (visible)
      astDibNave(m.nx, m.ny, m.nang, m.inmune ? 3 : 11, m.empuje, m.inmune > 0);
  }
}

static void astEmpujar()
{
  AstMem &m = *astM;
  tft.startWrite();
  tft.setAddrWindow(0, AST_Y0, AST_W, AST_H);
  for (int y = 0; y < AST_H; y++)
  {
    const uint8_t *s = &m.fb[y * (AST_W / 2)];
    uint16_t *d = m.linea;
    for (int x = 0; x < AST_W / 2; x++)
    {
      uint8_t b = s[x];
      d[0] = AST_PAL[b & 15];
      d[1] = AST_PAL[b >> 4];
      d += 2;
    }
    tft.pushColors(m.linea, AST_W, true);
  }
  tft.endWrite();
}

static void astFrame(uint32_t now)
{
  AstMem &m = *astM;
  m.frame++;
  if (m.shk > 0)
  {
    m.shx = (int8_t)astRnd(2 * m.shk + 1) - m.shk;
    m.shy = (int8_t)astRnd(2 * m.shk + 1) - m.shk;
    if ((m.frame & 1) == 0)
      m.shk--;
  }
  else
    m.shx = m.shy = 0;
  astActualizar(now);
  astDibujar();
  astEmpujar();
}

// los tres textos de abajo, solo se repintan si cambian
static void astTextos(bool forzar)
{
  AstMem &m = *astM;
  char izq[16], cen[12], der[12];
  snprintf(izq, sizeof(izq), "Pts %lu", (unsigned long)m.puntos);
  snprintf(cen, sizeof(cen), "Ola %u", (unsigned)m.ola);
  snprintf(der, sizeof(der), "Vidas %u", (unsigned)m.vidas);
  bool a = forzar || strcmp(izq, m.tIzq) != 0, b = forzar || strcmp(cen, m.tCen) != 0, c = forzar || strcmp(der, m.tDer) != 0;
  if (!a && !b && !c)
    return;
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  if (a)
  {
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.setTextPadding(120);
    tft.setTextDatum(TL_DATUM);
    tft.drawString(izq, 4, 151);
    strcpy(m.tIzq, izq);
  }
  if (b)
  {
    tft.setTextColor(TFT_CYAN, TFT_BLACK);
    tft.setTextPadding(72);
    tft.setTextDatum(TC_DATUM);
    tft.drawString(cen, 160, 151);
    strcpy(m.tCen, cen);
  }
  if (c)
  {
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.setTextPadding(110);
    tft.setTextDatum(TR_DATUM);
    tft.drawString(der, 316, 151);
    strcpy(m.tDer, der);
  }
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}
// <<< ASTEROIDES MOTOR

void esp32_2432S028R_AsteroidesScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!astM)
  {
    liberaPantallasMem();
    astM = (AstMem *)malloc(sizeof(AstMem));
    if (!astM)
    {
      Serial.println("M8AX - Asteroides: No Hay RAM Libre");
      delay(1000);
      return;
    }
    astInit();
    redraw = true;
  }
  const int astMiPantalla = currentDisplayDriver->current_cyclic_screen;
  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    astEmpujar();
    astTextos(true);
  }
  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;

  char horaStr[9] = "";
  char lastHora[9] = "";
  char hashStr[16];
  char lastHash[16] = "";

  unsigned long start = millis();
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  unsigned long siguiente = start;
  pongLeds(false);
  astM->ledOff = 0;

  while (millis() - start < AST_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil (misma lógica que el Pong) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }
    if (astM->ledOff && m8axPlazoVencido(now, astM->ledOff))
    {
      pongLeds(false);
      astM->ledOff = 0;
      astM->ledPrio = 0;
    }

    if (m8axPlazoVencido(now, siguiente))
    {
      astFrame(now);
      astTextos(false);
      siguiente = millis() + AST_FRAME_MS;
    }

    // ---- Hora (izquierda) y hashrate (derecha), arriba como en las demás ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
      uint32_t epoch = (uint32_t)timeClient.getEpochTime();
      struct tm ti_buf;
      m8axGmtime((uint32_t)epoch, &ti_buf);
      struct tm *ti = &ti_buf;
      snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d", ti->tm_hour, ti->tm_min, ti->tm_sec);
      if (strcmp(horaStr, lastHora) != 0 || strcmp(hashStr, lastHash) != 0)
      {
        pongDrawHud(hashStr, horaStr);
        strcpy(lastHora, horaStr);
        strcpy(lastHash, hashStr);
      }
    }
    webAtender();
    delay(2);
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  if (currentDisplayDriver->current_cyclic_screen != astMiPantalla)
  {
    free(astM);
    astM = NULL;
  }

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: ATRACTORES M8AX - Atractores extraños, matemáticas a lo bruto para ESP32_2432S028R
 *   --------------------------------------------------------------------------------------------------
 *
 *   Se coge un punto, se le aplica una fórmula con senos y cosenos, sale otro punto, se le aplica la misma
 *   fórmula... y así millones de veces. Cada punto se apunta en un mapa de densidad, y lo que va saliendo, si los
 *   parámetros tienen suerte, son figuras con una pinta increíble. Hay tres familias: Clifford, De Jong y
 *   Svensson. Los parámetros se sacan al azar, y como la mayoría no dan nada ( se quedan en un punto o en
 *   una vuelta que se repite ), cada atractor se comprueba contando cuántas casillas del mapa llena, y si
 *   sale pobre se tira y se prueba otro. Los buenos duran 24 segundos y se pasa al siguiente.
 *
 *   El ESP32 no hace otra cosa que iterar todo el tiempo que puede y repintar unas 6 veces por segundo. Abajo
 *   se ve el nombre del atractor, cuántos miles de puntos calcula por segundo y los millones que lleva. El
 *   color depende de cuántas veces ha pasado un punto por cada casilla, con escala logarítmica, y cada
 *   atractor cambia de tono. Cuando una casilla se llena, todo el mapa se divide a la mitad para no perder detalle.
 *
 *   LEDs: los tres destellan un momento cada vez que arranca un atractor nuevo.
 *
 *   Memoria: unos 10 KB en el heap ( casi todo es el mapa de densidad ), que se piden al entrar en la pantalla
 *   y se liberan al salir a otra. Si no hay RAM, se salta la pantalla sin pintar nada.
 *
 *   Para activarla: pegar este bloque justo antes de analiCadaSegundo, meter esp32_2432S028R_AtractoresScreen en el
 *   array esp32_2432S028RCyclicScreens[] y añadir en analiCadaSegundo, debajo del if de astM, este otro:
 *   if (atrM && pantallaActual != esp32_2432S028R_AtractoresScreen) { free(atrM); atrM = NULL; }
 *
 ****************************************************************************************************************/

// >>> ATRACTORES MOTOR
#define ATR_W 160
#define ATR_H 60
#define ATR_Y0 28 // el HUD de arriba ocupa hasta la 26 y el de abajo empieza en la 150
#define ATR_SLICE_MS 5000
#define ATR_REFRESCO_MS 160
#define ATR_CAMBIO_MS 24000
#define ATR_LOTE 256
#define ATR_MEDIDA 12000 // puntos que se miran para saber el tamaño del atractor
#define ATR_PRUEBA 30000 // puntos tras los cuales se decide si merece la pena
#define ATR_MIN_CASILLAS 450
#define ATR_ESTIRA 1.6f

struct AtrMem
{
  uint8_t d[ATR_W * ATR_H];
  uint16_t lut[256];
  uint16_t linea[ATR_W * 2];
  float x, y, a, b, c, e;
  float mnx, mxx, mny, mxy, sx, sy;
  uint8_t tipo, fase, llena, validado, nuevo;
  uint32_t nMed, nAcu, iter, iterPrev, tCambio, tPush, tSeg, vel, ledOff;
  char tNom[12], tVel[20], tIt[20];
};
static AtrMem *atrM = NULL;

static inline float atrRf() { return (esp_random() & 0xFFFF) * (1.0f / 65535.0f); }

static void atrColores(float tono)
{
  AtrMem &m = *atrM;
  for (int i = 0; i < 256; i++)
  {
    float t = logf(1.0f + i) / logf(256.0f);
    float h = tono + 70.0f * t, s = 1.0f - 0.85f * t * t * t, v = t * 1.5f;
    if (v > 1.0f)
      v = 1.0f;
    h = fmodf(h, 360.0f) / 60.0f;
    int k = (int)h;
    float f = h - k, p = v * (1.0f - s), q = v * (1.0f - s * f), u = v * (1.0f - s * (1.0f - f)), r, g, b;
    switch (k)
    {
    case 0:
      r = v;
      g = u;
      b = p;
      break;
    case 1:
      r = q;
      g = v;
      b = p;
      break;
    case 2:
      r = p;
      g = v;
      b = u;
      break;
    case 3:
      r = p;
      g = q;
      b = v;
      break;
    case 4:
      r = u;
      g = p;
      b = v;
      break;
    default:
      r = v;
      g = p;
      b = q;
      break;
    }
    m.lut[i] = (uint16_t)((((int)(r * 255) & 0xF8) << 8) | (((int)(g * 255) & 0xFC) << 3) | ((int)(b * 255) >> 3));
  }
}

// elige tipo y parámetros nuevos y vuelve a empezar desde cero
static void atrNuevo()
{
  AtrMem &m = *atrM;
  m.tipo = (m.tipo + 1 + esp_random() % 2) % 3;
  switch (m.tipo)
  {
  case 0: // Clifford
    m.a = (atrRf() - 0.5f) * 4.4f;
    m.b = (atrRf() - 0.5f) * 4.4f;
    m.c = (atrRf() - 0.5f) * 4.4f;
    m.e = (atrRf() - 0.5f) * 4.4f;
    strcpy(m.tNom, "Clifford");
    break;
  case 1: // De Jong
    m.a = (atrRf() - 0.5f) * 6.0f;
    m.b = (atrRf() - 0.5f) * 6.0f;
    m.c = (atrRf() - 0.5f) * 6.0f;
    m.e = (atrRf() - 0.5f) * 6.0f;
    strcpy(m.tNom, "De Jong");
    break;
  default: // Svensson
    m.a = (atrRf() - 0.5f) * 6.0f;
    m.b = (atrRf() - 0.5f) * 6.0f;
    m.c = 0.5f + atrRf();
    m.e = 0.5f + atrRf();
    strcpy(m.tNom, "Svensson");
    break;
  }
  m.x = atrRf() - 0.5f;
  m.y = atrRf() - 0.5f;
  m.mnx = m.mny = 1e9f;
  m.mxx = m.mxy = -1e9f;
  m.fase = 0;
  m.llena = 0;
  m.validado = 0;
  m.nMed = 0;
  m.nAcu = 0;
  m.iter = 0;
  m.iterPrev = 0;
  m.nuevo = 1;
  memset(m.d, 0, sizeof(m.d));
  atrColores(atrRf() * 360.0f);
  Serial.printf("M8AX - Atractor: %s A:%.3f B:%.3f C:%.3f D:%.3f\n", m.tNom, m.a, m.b, m.c, m.e);
}

static void atrInit()
{
  AtrMem &m = *atrM;
  memset(m.d, 0, sizeof(m.d));
  m.tipo = esp_random() % 3;
  m.tPush = 0;
  m.tSeg = 0;
  m.vel = 0;
  m.ledOff = 0;
  m.tNom[0] = m.tVel[0] = m.tIt[0] = 0;
  atrNuevo();
  m.tCambio = millis();
}

// aplica la fórmula del atractor a (x,y) y deja el resultado en (nx,ny)
#define ATR_PASO(nx, ny)                \
  if (t == 0)                           \
  {                                     \
    nx = sinf(a * y) + c * cosf(a * x); \
    ny = sinf(b * x) + e * cosf(b * y); \
  }                                     \
  else if (t == 1)                      \
  {                                     \
    nx = sinf(a * y) - cosf(b * x);     \
    ny = sinf(c * x) - cosf(e * y);     \
  }                                     \
  else                                  \
  {                                     \
    nx = e * sinf(a * x) - sinf(b * y); \
    ny = c * cosf(a * x) + cosf(b * y); \
  }

static void atrLote(int n)
{
  AtrMem &m = *atrM;
  float x = m.x, y = m.y, nx, ny;
  const float a = m.a, b = m.b, c = m.c, e = m.e;
  const int t = m.tipo;
  if (m.fase == 0)
  {
    for (int i = 0; i < n; i++)
    {
      ATR_PASO(nx, ny)
      x = nx;
      y = ny;
      if (m.nMed + i < 200) // los primeros puntos todavía no están en el atractor
        continue;
      if (x < m.mnx)
        m.mnx = x;
      if (x > m.mxx)
        m.mxx = x;
      if (y < m.mny)
        m.mny = y;
      if (y > m.mxy)
        m.mxy = y;
    }
    m.nMed += n;
  }
  else
  {
    const float mnx = m.mnx, mny = m.mny, sx = m.sx, sy = m.sy;
    uint8_t *d = m.d;
    for (int i = 0; i < n; i++)
    {
      ATR_PASO(nx, ny)
      x = nx;
      y = ny;
      int cx = (int)((x - mnx) * sx), cy = (int)((y - mny) * sy);
      if ((unsigned)cx < ATR_W && (unsigned)cy < ATR_H)
      {
        uint8_t *p = &d[cy * ATR_W + cx];
        if (*p < 255)
          (*p)++;
        else
          m.llena = 1;
      }
    }
    m.nAcu += n;
  }
  m.x = x;
  m.y = y;
  m.iter += n;
}

static void atrTrabajar(uint32_t us)
{
  AtrMem &m = *atrM;
  uint32_t t0 = micros();
  while (micros() - t0 < us)
  {
    atrLote(ATR_LOTE);
    if (m.fase == 0)
    {
      if (m.nMed >= ATR_MEDIDA)
      {
        float dx = m.mxx - m.mnx, dy = m.mxy - m.mny;
        if (!(dx > 0.3f && dy > 0.3f) || !(dx < 1e6f && dy < 1e6f))
        {
          atrNuevo();
          return;
        }
        // un poco de margen, y el eje x se estira para aprovechar que la pantalla es ancha
        float sy = (ATR_H - 2) / dy, sx = (ATR_W - 2) / dx;
        if (sx > sy * ATR_ESTIRA)
          sx = sy * ATR_ESTIRA;
        m.mnx -= ((ATR_W - 1) / sx - dx) * 0.5f;
        m.mny -= ((ATR_H - 1) / sy - dy) * 0.5f;
        m.sx = sx;
        m.sy = sy;
        memset(m.d, 0, sizeof(m.d));
        m.fase = 1;
      }
    }
    else
    {
      if (m.llena)
      {
        for (int i = 0; i < ATR_W * ATR_H; i++)
          m.d[i] >>= 1;
        m.llena = 0;
      }
      if (!m.validado && m.nAcu >= ATR_PRUEBA)
      {
        int casillas = 0;
        for (int i = 0; i < ATR_W * ATR_H; i++)
          if (m.d[i])
            casillas++;
        if (casillas < ATR_MIN_CASILLAS)
        {
          atrNuevo();
          return;
        }
        m.validado = 1;
        m.tCambio = millis();
      }
    }
  }
}

static void atrPintar()
{
  AtrMem &m = *atrM;
  tft.startWrite();
  tft.setAddrWindow(0, ATR_Y0, ATR_W * 2, ATR_H * 2);
  for (int y = 0; y < ATR_H; y++)
  {
    const uint8_t *s = &m.d[y * ATR_W];
    uint16_t *l = m.linea;
    for (int x = 0; x < ATR_W; x++)
    {
      uint16_t c = m.lut[s[x]];
      l[0] = c;
      l[1] = c;
      l += 2;
    }
    tft.pushColors(m.linea, ATR_W * 2, true);
    tft.pushColors(m.linea, ATR_W * 2, true);
  }
  tft.endWrite();
}

// los tres textos de abajo, solo se repintan si cambian
static void atrTextos(bool forzar)
{
  AtrMem &m = *atrM;
  char vel[20], it[20];
  snprintf(vel, sizeof(vel), "%lu K/s", (unsigned long)m.vel);
  snprintf(it, sizeof(it), "%lu.%02lu M", (unsigned long)(m.iter / 1000000UL), (unsigned long)((m.iter / 10000UL) % 100UL));
  bool a = forzar || m.nuevo, b = forzar || strcmp(vel, m.tVel) != 0, c = forzar || strcmp(it, m.tIt) != 0;
  if (!a && !b && !c)
    return;
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  if (a)
  {
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.setTextPadding(110);
    tft.setTextDatum(TL_DATUM);
    tft.drawString(m.tNom, 4, 151);
    m.nuevo = 0;
  }
  if (b)
  {
    tft.setTextColor(TFT_CYAN, TFT_BLACK);
    tft.setTextPadding(84);
    tft.setTextDatum(TC_DATUM);
    tft.drawString(vel, 160, 151);
    strcpy(m.tVel, vel);
  }
  if (c)
  {
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.setTextPadding(110);
    tft.setTextDatum(TR_DATUM);
    tft.drawString(it, 316, 151);
    strcpy(m.tIt, it);
  }
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}
// <<< ATRACTORES MOTOR

void esp32_2432S028R_AtractoresScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!atrM)
  {
    liberaPantallasMem();
    atrM = (AtrMem *)malloc(sizeof(AtrMem));
    if (!atrM)
    {
      Serial.println("M8AX - Atractores: No Hay RAM Libre");
      delay(1000);
      return;
    }
    atrInit();
    redraw = true;
  }
  const int atrMiPantalla = currentDisplayDriver->current_cyclic_screen;
  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    atrPintar();
    atrTextos(true);
  }
  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;

  char horaStr[9] = "";
  char lastHora[9] = "";
  char hashStr[16];
  char lastHash[16] = "";

  unsigned long start = millis();
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  pongLeds(false);
  atrM->ledOff = 0;

  while (millis() - start < ATR_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil (misma lógica que el Pong) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }
    if (atrM->ledOff && m8axPlazoVencido(now, atrM->ledOff))
    {
      pongLeds(false);
      atrM->ledOff = 0;
    }

    // ---- A calcular, que para eso estamos ----
    atrTrabajar(8000);
    if (atrM->validado && millis() - atrM->tCambio >= ATR_CAMBIO_MS)
    {
      atrNuevo();
      digitalWrite(LED_PIN, LOW);
      digitalWrite(LED_PIN_G, LOW);
      digitalWrite(LED_PIN_B, LOW);
      atrM->ledOff = now + 120;
    }
    if (now - atrM->tSeg >= 1000)
    {
      atrM->vel = (atrM->iter - atrM->iterPrev) / 1000UL;
      atrM->iterPrev = atrM->iter;
      atrM->tSeg = now;
    }
    if (now - atrM->tPush >= ATR_REFRESCO_MS)
    {
      atrM->tPush = now;
      atrPintar();
      atrTextos(false);
    }

    // ---- Hora (izquierda) y hashrate (derecha), arriba como en las demás ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
      uint32_t epoch = (uint32_t)timeClient.getEpochTime();
      struct tm ti_buf;
      m8axGmtime((uint32_t)epoch, &ti_buf);
      struct tm *ti = &ti_buf;
      snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d", ti->tm_hour, ti->tm_min, ti->tm_sec);
      if (strcmp(horaStr, lastHora) != 0 || strcmp(hashStr, lastHash) != 0)
      {
        pongDrawHud(hashStr, horaStr);
        strcpy(lastHora, horaStr);
        strcpy(lastHash, hashStr);
      }
    }
    webAtender();
    delay(1);
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  if (currentDisplayDriver->current_cyclic_screen != atrMiPantalla)
  {
    free(atrM);
    atrM = NULL;
  }

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: EL DADO Y LA MONEDA DE LA SUERTE - Pantalla para ESP32_2432S028R
 *   -------------------------------------------------------------------------------
 *
 *   La de siempre del T-Display, adaptada a la 2432S028R: cada vez que se pinta tira un dado ( 1 a 6 ) y una
 *   moneda ( cara o cruz ) y los dibuja encima de una imagen de fondo que cambia sola cada 30 segundos entre
 *   cuatro. También muestra el hashrate, la hora, la temperatura y el hashrate escrito con letras.
 *
 *   Es una pantalla de las antiguas: no tiene bucle propio. El táctil, el botón de abajo y el cambio automático
 *   cada minuto los hace esp32_2432S028R_DoLedStuff, así que ES LA MISMA para la versión normal y para la Auto.
 *
 *   Para activarla: pegar este bloque justo antes del array esp32_2432S028RCyclicScreens[] y meter
 *   esp32_2432S028R_monedaYdado en ese array.
 *
 ****************************************************************************************************************/

// Dado de 60x60 centrado en ( x, y ) con los puntos según el número
void dibujarDado(int numero, int x, int y)
{
  tft.drawRect(x - 30, y - 30, 60, 60, TFT_WHITE);
  int r = 5; // radio de los puntos
  switch (numero)
  {
  case 1:
    tft.fillCircle(x, y, r, TFT_WHITE);
    break;
  case 2:
    tft.fillCircle(x - 15, y - 15, r, TFT_WHITE);
    tft.fillCircle(x + 15, y + 15, r, TFT_WHITE);
    break;
  case 3:
    tft.fillCircle(x, y, r, TFT_WHITE);
    tft.fillCircle(x - 15, y - 15, r, TFT_WHITE);
    tft.fillCircle(x + 15, y + 15, r, TFT_WHITE);
    break;
  case 4:
    tft.fillCircle(x - 15, y - 15, r, TFT_WHITE);
    tft.fillCircle(x + 15, y - 15, r, TFT_WHITE);
    tft.fillCircle(x - 15, y + 15, r, TFT_WHITE);
    tft.fillCircle(x + 15, y + 15, r, TFT_WHITE);
    break;
  case 5:
    tft.fillCircle(x, y, r, TFT_WHITE);
    tft.fillCircle(x - 15, y - 15, r, TFT_WHITE);
    tft.fillCircle(x + 15, y - 15, r, TFT_WHITE);
    tft.fillCircle(x - 15, y + 15, r, TFT_WHITE);
    tft.fillCircle(x + 15, y + 15, r, TFT_WHITE);
    break;
  case 6:
    tft.fillCircle(x - 15, y - 15, r, TFT_WHITE);
    tft.fillCircle(x + 15, y - 15, r, TFT_WHITE);
    tft.fillCircle(x - 15, y, r, TFT_WHITE);
    tft.fillCircle(x + 15, y, r, TFT_WHITE);
    tft.fillCircle(x - 15, y + 15, r, TFT_WHITE);
    tft.fillCircle(x + 15, y + 15, r, TFT_WHITE);
    break;
  }
}

// Moneda de radio 45 centrada en ( x, y ): 0 = cara ( C verde ), 1 = cruz ( X roja )
void dibujarMoneda(int moneda, int x, int y)
{
  int radio = 45;
  tft.drawCircle(x, y, radio, TFT_WHITE);

  tft.setFreeFont(NULL); // por si otra pantalla dejó una fuente libre puesta
  tft.setTextFont(1);    // la fuente 1 siempre está cargada
  tft.setTextSize(7);    // celda 42x56, pero la letra real ocupa 35x49

  // La letra mide 35x49 px, así que la colocamos a mano desde la esquina
  // superior izquierda para que quede exactamente en el centro del círculo
  tft.setCursor(x - 17, y - 24);

  if (moneda == 0)
  {
    tft.setTextColor(TFT_GREEN);
    tft.print("C");
  }
  else
  {
    tft.setTextColor(TFT_RED);
    tft.print("X");
  }

  tft.setTextSize(1);
}

void esp32_2432S028R_monedaYdado(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  unsigned long epochTime = timeClient.getEpochTime();
  uint32_t epoch = (uint32_t)epochTime;
  struct tm timeinfo_buf;
  m8axGmtime((uint32_t)epoch, &timeinfo_buf);
  struct tm *timeinfo = &timeinfo_buf;
  char horaStr[9]; // HH:MM:SS
  snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d", timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
  int segundo = timeinfo->tm_sec;

  // Las pantallas antiguas se avisan entre sí para repetir lo que hacen una sola vez al entrar
  solounavez = 0;
  solouna = 0;

  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  // Imagen de fondo: al entrar la primera, y cada 30 segundos una al azar entre las cuatro
  static uint8_t fondoDado = 0;
  static int ultCambio = -1;
  bool repintaFondo = hasChangedScreen; // el fondo solo se pinta al entrar y cuando toca cambiarlo ( cada 30 s )
  if (hasChangedScreen)
    fondoDado = 0;
  if (segundo % 30 == 0)
  {
    if (segundo != ultCambio)
    {
      fondoDado = esp_random() % 4;
      ultCambio = segundo;
      repintaFondo = true;
    }
  }
  else
    ultCambio = -1;

  const uint16_t *imgDado;
  switch (fondoDado)
  {
  case 0:
    imgDado = ImagenM8AX;
    break;
  case 1:
    imgDado = M8AXRelojLunar;
    break;
  case 2:
    imgDado = M8AXQuote1;
    break;
  default:
    imgDado = M8AXQuote2;
    break;
  }
  if (repintaFondo)
  {
    tft.pushImage(0, 0, initWidth, initHeight, imgDado);
    m8Reset(imgDado);
  }
  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;

  int dado = esp_random() % 6 + 1; // del 1 al 6
  int moneda = esp_random() % 2;   // 0 cara, 1 cruz

  m8p.setFreeFont(NULL);
  m8p.setTextFont(1);
  m8p.setTextColor(TFT_WHITE);
  m8p.setTextSize(1);
  m8p.setCursor(108, 88);
  m8p.print(String("DADO - ") + String(dado));
  m8p.setCursor(108, 99);
  m8p.print(String("MONEDA - ") + (moneda == 0 ? "CARA" : "CRUZ"));
  m8p.setCursor(108, 110);
  m8p.print(horaStr);
  m8p.setCursor(108, 121);
  m8p.print(String("TEMP - ") + mineria.temp.c_str() + " G");
  m8p.setTextSize(2);
  m8p.setCursor(46, 4);
  m8p.print("EL DADO Y LA MONEDA");
  m8p.setCursor(46, 27);
  m8p.print("DE LA SUERTE");

  // Hashrate con decimales para escribirlo con letras: "987.12" -> parte entera 987 y decimales 12
  String cadena = mineria.currentHashRate;
  cadena.replace(',', '.');
  int punto = cadena.indexOf('.');
  int parteEntera = (punto < 0) ? cadena.toInt() : cadena.substring(0, punto).toInt();
  String decimales = (punto < 0) ? String("") : cadena.substring(punto + 1);
  int parteDecimal = decimales.toInt();
  if (decimales.length() == 1) // desde 1000 KH/s el monitor da un solo decimal ( "1003.4" = .40, no .04 )
    parteDecimal *= 10;

  if (dado != m8DadoPrev) // solo se borra el interior del dado y la letra de la moneda cuando CAMBIAN ( el contorno es siempre el mismo )
  {
    m8Borra(31, 56, 58, 58);
    m8DadoPrev = dado;
  }
  if (moneda != m8MonedaPrev)
  {
    m8Borra(250 - 18, 80 - 25, 44, 58);
    m8MonedaPrev = moneda;
  }
  dibujarDado(dado, 60, 85);
  dibujarMoneda(moneda, 250, 80);

  // Hashrate en letras: fuente 2 tamaño 1 ( más pequeña ) y 2 px más arriba ( y = 130 ) para no pisar la barra de abajo ( y = 186 )
  m8p.setFreeFont(NULL);
  m8p.setTextFont(2);
  m8p.setTextColor(TFT_WHITE);
  m8p.setTextSize(1);
  m8p.setCursor(0, 130);
  m8p.print(quitarAcentos(numeroAEscrito(parteEntera, false)) + " Con " + quitarAcentos(numeroAEscrito(parteDecimal, true)) + " KH/s.");

  // Hashrate numérico ( igual que antes )
  m8p.setTextFont(1);
  m8p.setTextSize(2);
  m8p.setCursor(115, 50);
  m8p.print(cadena);
  m8p.setCursor(114, 69);
  m8p.print(" KH/s");
  m8p.setTextSize(1);
  tft.setTextDatum(TL_DATUM);

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
  manejandoLeds(mineria.currentHashRate.toFloat());
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: DEMOSCENE M8AX - Siete efectos a lo bruto calculados pixel a pixel por la CPU del ESP32
 *   ----------------------------------------------------------------------------------------------------
 *
 *   Como las demos de los 90, pero en un chip que además está minando Bitcoin. Cada 15 segundos cambia el
 *   efecto, y todos se calculan de verdad, nada de imágenes ni vídeos guardados:
 *
 *     1. PLASMA      - cuatro ondas de seno sumadas pixel a pixel y pintadas con una paleta que gira.
 *     2. TUNEL       - para cada pixel se calcula su distancia y su ángulo al centro, y de ahí sale la
 *                      profundidad y la textura: un túnel infinito que avanza y gira.
 *     3. ROTOZOOM    - una textura XOR que rota y hace zoom, con matriz de rotación por cada pixel.
 *     4. FUEGO       - autómata de calor: cada celda es la media de las de abajo menos un poco de enfriamiento.
 *     5. METABOLAS   - cinco gotas que se atraen como lava: se suma el campo 1/d2 de todas en cada pixel.
 *     6. TESERACTO   - un hipercubo de 4 dimensiones girando en 4 planos a la vez, con doble proyección
 *                      ( 4D a 3D y 3D a 2D ), 16 vértices y 32 aristas, borrando y pintando solo lo que cambia.
 *     7. WARP        - un campo de 90 estrellas en 3D que se viene encima con estela y un giro de cámara.
 *
 *   Encima de los cinco primeros va un scroller con las letras ondulando, dibujado a mano con la misma
 *   fuente 5x7 del banner, con sombra para que se lea sobre cualquier fondo.
 *
 *   Los efectos de pixeles se pintan fila a fila directamente al TFT ( sin buffer de pantalla ), así que no
 *   parpadean. Abajo sale el nombre del efecto con sus fotogramas por segundo, y a la derecha el hashrate.
 *
 *   LEDs: destello blanco al cambiar de efecto y latido corto de un color distinto para cada efecto.
 *
 *   Memoria: unos 6,5 KB en el heap ( paleta, tabla de senos, fuego, estrellas ), que se piden al entrar en la
 *   pantalla y se liberan al salir a otra, como el ajedrez y el Doom. Si no hay RAM, se salta la pantalla.
 *
 ****************************************************************************************************************/

// >>> DEMOSCENE MOTOR
#define DEM_NEF 7
#define DEM_SLICE_MS 5000
#define DEM_EFECTO_MS 15000
#define DEM_FW 80
#define DEM_FH 38
#define DEM_NSTAR 90
#define DEM_TY 108 // altura del scroller
#define DEM_ALTO 152

struct DemMem
{
  int16_t sn[256]; // seno * 127
  uint16_t pal[256];
  uint16_t lr[160]; // fila logica
  uint16_t ln[320]; // fila de pantalla
  uint8_t fire[DEM_FW * (DEM_FH + 2)];
  uint8_t cols[110];
  int16_t mbx[5], mby[5];
  int16_t tpx[16], tpy[16];
  int16_t ex[DEM_NSTAR], ey[DEM_NSTAR], ez[DEM_NSTAR];
  int16_t q1x[DEM_NSTAR], q1y[DEM_NSTAR], q2x[DEM_NSTAR], q2y[DEM_NSTAR];
  int scroll, c0, msgCols;
  uint8_t efecto;
  bool tpOk;
  uint32_t t;
  unsigned long desde;
};
static DemMem *demM = NULL;
static int demFps = 0;

static const char DEM_MSG[] = "M8AX - YOUTUBE.COM/M8AX - OPENSEA.IO/M8AX - PAYPAL.ME/M8AX/5 - GRACIAS - ";
static const char *const DEM_NOM[DEM_NEF] = {"PLASMA", "TUNEL", "ROTOZOOM", "FUEGO", "METABOLAS", "TESERACTO", "WARP"};
static const uint16_t DEM_COLB[4] = {TFT_CYAN, TFT_MAGENTA, TFT_YELLOW, TFT_GREEN};
static const bool DEM_LEDC[DEM_NEF][3] = {{1, 0, 1}, {0, 1, 1}, {1, 1, 0}, {1, 0, 0}, {0, 1, 0}, {1, 1, 1}, {0, 0, 1}};

static void demPaleta(int tipo)
{
  DemMem &d = *demM;
  for (int i = 0; i < 256; i++)
  {
    int r, g, b;
    if (tipo == 0) // arcoiris
    {
      r = 128 + d.sn[i];
      g = 128 + d.sn[(i + 85) & 255];
      b = 128 + d.sn[(i + 170) & 255];
    }
    else if (tipo == 1) // fuego
    {
      if (i < 64)
      {
        r = i * 4;
        g = 0;
        b = 0;
      }
      else if (i < 128)
      {
        r = 255;
        g = (i - 64) * 4;
        b = 0;
      }
      else if (i < 192)
      {
        r = 255;
        g = 255;
        b = (i - 128) * 4;
      }
      else
        r = g = b = 255;
    }
    else // electrico
    {
      r = (i * i) >> 8;
      g = (i >> 1) + ((i * i) >> 9);
      b = i;
    }
    if (r > 255)
      r = 255;
    if (g > 255)
      g = 255;
    if (b > 255)
      b = 255;
    d.pal[i] = (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
  }
}

// Angulo aproximado en 0..255 por vuelta ( puede salir negativo, se usa con & 255 )
static inline int demAng(int y, int x)
{
  int ax = abs(x), ay = abs(y);
  if (!ax && !ay)
    return 0;
  float a = (ax >= ay) ? (float)ay / (float)ax : (float)ax / (float)ay;
  float r = a * (0.7853982f + 0.273f * (1.0f - a));
  if (ax < ay)
    r = 1.5707963f - r;
  if (x < 0)
    r = 3.1415927f - r;
  if (y < 0)
    r = -r;
  return (int)(r * 40.7437f);
}

static void demEstrella(int i, bool lejos)
{
  DemMem &d = *demM;
  d.ex[i] = (int16_t)((int)(esp_random() % 2400) - 1200);
  d.ey[i] = (int16_t)((int)(esp_random() % 1200) - 600);
  d.ez[i] = (int16_t)(lejos ? 100 + (int)(esp_random() % 924) : 900 + (int)(esp_random() % 124));
  d.q1x[i] = -1;
  d.q2x[i] = -1;
}

static void demEntra(int ef)
{
  DemMem &d = *demM;
  d.efecto = ef;
  d.desde = millis();
  d.tpOk = false;
  if (ef == 3)
  {
    demPaleta(1);
    memset(d.fire, 0, sizeof(d.fire));
  }
  else if (ef == 4)
    demPaleta(2);
  else if (ef < 3)
    demPaleta(0);
  if (ef >= 5)
  {
    tft.fillRect(0, 0, 320, DEM_ALTO, TFT_BLACK);
    for (int i = 0; i < DEM_NSTAR; i++)
      demEstrella(i, true);
  }
}

static void demInit()
{
  DemMem &d = *demM;
  memset(&d, 0, sizeof(DemMem));
  for (int i = 0; i < 256; i++)
    d.sn[i] = (int16_t)(sinf(i * 6.2831853f / 256.0f) * 127.0f);
  d.msgCols = (int)(sizeof(DEM_MSG) - 1) * 6;
  d.efecto = esp_random() % DEM_NEF;
}

// ---- Efectos de pixeles: cada uno rellena la fila logica d.lr ( 160 pixeles, o 80 en el fuego ) ----
static void demPlasma(int ly)
{
  DemMem &d = *demM;
  int t = (int)d.t;
  int dy = ly - 38, dy2 = dy * dy;
  int yv = d.sn[(ly * 4 + t * 2) & 255];
  int ys = ly * 2 + t * 3;
  for (int x = 0; x < 160; x++)
  {
    int dx = x - 80;
    int v = d.sn[(x * 3 + t) & 255] + yv + d.sn[(x * 2 + ys) & 255] + d.sn[(((dx * dx + dy2) >> 4) + t) & 255];
    d.lr[x] = d.pal[(((v + 508) >> 2) + t) & 255];
  }
}

static void demTunel(int ly)
{
  DemMem &d = *demM;
  int t = (int)d.t;
  int dy = ly - 38;
  for (int x = 0; x < 160; x++)
  {
    int dx = x - 80;
    float dist = sqrtf((float)(dx * dx + dy * dy)) + 0.5f;
    if (dist < 4.0f)
    {
      d.lr[x] = 0;
      continue;
    }
    int di = (int)(2600.0f / dist) + t * 3;
    int ai = demAng(dy, dx) + (t >> 1) + (d.sn[(di >> 1) & 255] >> 4);
    int chk = ((di >> 3) ^ (ai >> 3)) & 1;
    int idx = ((di * 3 + ai) & 127) + chk * 128;
    d.lr[x] = d.pal[(idx + t) & 255];
  }
}

static void demRotozoom(int ly)
{
  DemMem &d = *demM;
  int t = (int)d.t;
  int a = t * 2;
  int ca = d.sn[(a + 64) & 255], sa = d.sn[a & 255];
  int z = 160 + d.sn[(t * 2) & 255];
  int dy = ly - 38;
  int bu = -dy * sa, bv = dy * ca;
  for (int x = 0; x < 160; x++)
  {
    int dx = x - 80;
    int u = ((dx * ca + bu) * z) >> 12;
    int v = ((dx * sa + bv) * z) >> 12;
    d.lr[x] = d.pal[(((u ^ v) << 2) + t) & 255];
  }
}

static void demFuegoUpd()
{
  DemMem &d = *demM;
  for (int x = 0; x < DEM_FW; x++)
  {
    uint32_t r = esp_random();
    uint8_t v = (r & 7) ? (uint8_t)(255 - ((r >> 3) & 63)) : 0;
    d.fire[DEM_FH * DEM_FW + x] = v;
    d.fire[(DEM_FH + 1) * DEM_FW + x] = v;
  }
  for (int y = 0; y < DEM_FH; y++)
  {
    const uint8_t *r1 = &d.fire[(y + 1) * DEM_FW];
    const uint8_t *r2 = &d.fire[(y + 2) * DEM_FW];
    uint8_t *o = &d.fire[y * DEM_FW];
    for (int x = 0; x < DEM_FW; x++)
    {
      int xl = x > 0 ? x - 1 : x, xr = x < DEM_FW - 1 ? x + 1 : x;
      int s = r1[xl] + r1[x] + r1[xr] + r2[x];
      o[x] = (uint8_t)((s * 120) >> 9);
    }
  }
}

static void demFuegoFila(int fy)
{
  DemMem &d = *demM;
  const uint8_t *f = &d.fire[fy * DEM_FW];
  for (int x = 0; x < DEM_FW; x++)
    d.lr[x] = d.pal[f[x]];
}

static void demMetabolas(int ly)
{
  DemMem &d = *demM;
  int t = (int)d.t;
  int d2y[5];
  for (int k = 0; k < 5; k++)
  {
    int dyy = ly - d.mby[k];
    d2y[k] = dyy * dyy + 1;
  }
  for (int x = 0; x < 160; x++)
  {
    int f = 0;
    for (int k = 0; k < 5; k++)
    {
      int dxx = x - d.mbx[k];
      f += 30000 / (dxx * dxx + d2y[k]);
    }
    int v = f > 255 ? 255 : f;
    d.lr[x] = (v < 40) ? 0 : d.pal[(v * 2 + t) & 255];
  }
}

// ---- Scroller con letras ondulantes ----
static uint8_t demCol(int ca)
{
  char ch = DEM_MSG[ca / 6];
  int k = ca % 6;
  if (k == 5)
    return 0;
  for (unsigned i = 0; i < sizeof(BAN_FONT) / sizeof(BAN_FONT[0]); i++)
    if (BAN_FONT[i][0] == (uint8_t)ch)
      return BAN_FONT[i][1 + k];
  return 0;
}

static inline int demBit(int x, int y)
{
  if (x < 0)
    return 0;
  DemMem &d = *demM;
  int wob = (d.sn[(x + (int)d.t * 3) & 255] * 8) >> 7;
  int ry = y - DEM_TY - wob;
  if (ry < 0 || ry >= 21)
    return 0;
  int ci = ((x + d.scroll) / 3) - d.c0;
  return (d.cols[ci] >> (ry / 3)) & 1;
}

static void demTexto(int y)
{
  DemMem &d = *demM;
  for (int x = 0; x < 320; x++)
  {
    if (demBit(x, y))
      d.ln[x] = 0xFFFF;
    else if (demBit(x - 2, y - 2))
      d.ln[x] = 0x0000;
  }
}

static void demPixeles(int ef)
{
  DemMem &d = *demM;
  int t = (int)d.t;
  if (ef == 3)
    demFuegoUpd();
  if (ef == 4)
    for (int k = 0; k < 5; k++)
    {
      d.mbx[k] = 80 + ((d.sn[(t * 3 + k * 51) & 255] * 55) >> 7);
      d.mby[k] = 38 + ((d.sn[(t * 2 + k * 37 + 64) & 255] * 26) >> 7);
    }
  d.scroll = (t * 4) % (d.msgCols * 3);
  d.c0 = d.scroll / 3;
  for (int ci = 0; ci < 110; ci++)
    d.cols[ci] = demCol((d.c0 + ci) % d.msgCols);

  const int xs = (ef == 3) ? 2 : 1;
  const int ys = (ef == 3) ? 4 : 2;
  const int filas = (ef == 3) ? DEM_FH : 76;

  tft.startWrite();
  tft.setAddrWindow(0, 0, 320, DEM_ALTO);
  int y = 0;
  for (int ly = 0; ly < filas; ly++)
  {
    switch (ef)
    {
    case 0:
      demPlasma(ly);
      break;
    case 1:
      demTunel(ly);
      break;
    case 2:
      demRotozoom(ly);
      break;
    case 3:
      demFuegoFila(ly);
      break;
    default:
      demMetabolas(ly);
      break;
    }
    for (int k = 0; k < ys; k++, y++)
    {
      for (int x = 0; x < 320; x++)
        d.ln[x] = d.lr[x >> xs];
      if (y >= DEM_TY - 8 && y <= DEM_TY + 30)
        demTexto(y);
      tft.pushColors(d.ln, 320, true);
    }
  }
  tft.endWrite();
}

// ---- Teseracto: hipercubo 4D girando en 4 planos ----
static void demTeseracto()
{
  DemMem &d = *demM;
  float tt = d.t * 0.022f;
  float c1 = cosf(tt), s1 = sinf(tt);
  float c2 = cosf(tt * 0.73f), s2 = sinf(tt * 0.73f);
  float c3 = cosf(tt * 1.31f), s3 = sinf(tt * 1.31f);
  float c4 = cosf(tt * 0.47f), s4 = sinf(tt * 0.47f);
  int16_t nx[16], ny[16];
  for (int i = 0; i < 16; i++)
  {
    float x = (i & 1) ? 1.0f : -1.0f, y = (i & 2) ? 1.0f : -1.0f;
    float z = (i & 4) ? 1.0f : -1.0f, w = (i & 8) ? 1.0f : -1.0f;
    float a;
    a = x * c1 - w * s1;
    w = x * s1 + w * c1;
    x = a;
    a = y * c2 - z * s2;
    z = y * s2 + z * c2;
    y = a;
    a = z * c3 - w * s3;
    w = z * s3 + w * c3;
    z = a;
    a = x * c4 - y * s4;
    y = x * s4 + y * c4;
    x = a;
    float k = 1.0f / (2.6f - w);
    float m = 1.0f / (3.2f - z * k);
    int sx = 160 + (int)(x * k * m * 150.0f);
    int sy = 75 + (int)(y * k * m * 150.0f);
    nx[i] = (int16_t)constrain(sx, 3, 316);
    ny[i] = (int16_t)constrain(sy, 3, 147);
  }
  if (d.tpOk)
  {
    for (int i = 0; i < 16; i++)
      for (int b = 0; b < 4; b++)
        if (!(i & (1 << b)))
        {
          int j = i | (1 << b);
          tft.drawLine(d.tpx[i], d.tpy[i], d.tpx[j], d.tpy[j], TFT_BLACK);
        }
    for (int i = 0; i < 16; i++)
      tft.fillCircle(d.tpx[i], d.tpy[i], 2, TFT_BLACK);
  }
  for (int i = 0; i < 16; i++)
    for (int b = 0; b < 4; b++)
      if (!(i & (1 << b)))
      {
        int j = i | (1 << b);
        tft.drawLine(nx[i], ny[i], nx[j], ny[j], DEM_COLB[b]);
      }
  for (int i = 0; i < 16; i++)
  {
    tft.fillCircle(nx[i], ny[i], 2, TFT_WHITE);
    d.tpx[i] = nx[i];
    d.tpy[i] = ny[i];
  }
  d.tpOk = true;
}

// ---- Warp: estrellas en 3D con estela y giro de camara ----
static void demWarp()
{
  DemMem &d = *demM;
  int t = (int)d.t;
  int rot = d.sn[(t >> 1) & 255] >> 3;
  int vel = 10 + ((d.sn[t & 255] + 127) >> 4);
  for (int i = 0; i < DEM_NSTAR; i++)
  {
    if (d.q2x[i] >= 0 && d.q1x[i] >= 0)
      tft.drawLine(d.q2x[i], d.q2y[i], d.q1x[i], d.q1y[i], TFT_BLACK);
    int x = d.ex[i], y = d.ey[i], z = d.ez[i] - vel;
    int nx = x + ((y * rot) >> 10);
    int ny = y - ((x * rot) >> 10);
    d.ex[i] = (int16_t)nx;
    d.ey[i] = (int16_t)ny;
    d.ez[i] = (int16_t)z;
    if (z < 24)
    {
      demEstrella(i, false);
      continue;
    }
    int sx = 160 + (nx * 128) / z;
    int sy = 75 + (ny * 128) / z;
    if (sx < 1 || sx > 318 || sy < 1 || sy > 148)
    {
      demEstrella(i, false);
      continue;
    }
    uint16_t col = z > 640 ? 0x7BEF : (z > 320 ? 0x07FF : 0xFFFF);
    if (d.q1x[i] >= 0)
      tft.drawLine(d.q1x[i], d.q1y[i], sx, sy, col);
    else
      tft.drawPixel(sx, sy, col);
    if (z < 200)
      tft.drawPixel(sx + 1, sy, col);
    d.q2x[i] = d.q1x[i];
    d.q2y[i] = d.q1y[i];
    d.q1x[i] = (int16_t)sx;
    d.q1y[i] = (int16_t)sy;
  }
}

static void demFrame()
{
  DemMem &d = *demM;
  d.t++;
  if (d.efecto == 5)
    demTeseracto();
  else if (d.efecto == 6)
    demWarp();
  else
    demPixeles(d.efecto);
}

static void demHud(const char *izq, const char *der)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextPadding(160);
  tft.setTextDatum(TL_DATUM);
  tft.drawString(izq, 4, 153);
  tft.setTextPadding(150);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(der, 316, 153);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}
// <<< DEMOSCENE MOTOR

void esp32_2432S028R_DemoScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!demM)
  {
    liberaPantallasMem();
    demM = (DemMem *)malloc(sizeof(DemMem));
    if (!demM)
    {
      Serial.println("M8AX - Demoscene: No Hay RAM Libre");
      delay(1000);
      return;
    }
    demInit();
    redraw = true;
  }
  const int demMiPantalla = currentDisplayDriver->current_cyclic_screen;
  if (redraw)
  {
    ledsLibres();
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    demEntra(demM->efecto);
  }
  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;

  char hashStr[16];
  snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
  char izq[24], der[24];
  char lastIzq[24] = "", lastDer[24] = "";

  unsigned long start = millis();
  unsigned long tFps = start;
  unsigned long lastHud = 0;
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  unsigned long ledApagarEn = 0;
  unsigned long ledSigue = 0;
  uint32_t frames = 0;
  pongLeds(false);

  while (millis() - start < DEM_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil (misma lógica que el Pong) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    // ---- LEDs: latido del color de cada efecto ----
    if (ledApagarEn && m8axPlazoVencido(now, ledApagarEn))
    {
      pongLeds(false);
      ledApagarEn = 0;
    }
    if (!ledApagarEn && m8axPlazoVencido(now, ledSigue))
    {
      digitalWrite(LED_PIN, DEM_LEDC[demM->efecto][0] ? LOW : HIGH);
      digitalWrite(LED_PIN_G, DEM_LEDC[demM->efecto][1] ? LOW : HIGH);
      digitalWrite(LED_PIN_B, DEM_LEDC[demM->efecto][2] ? LOW : HIGH);
      ledApagarEn = now + 50;
      ledSigue = now + 150;
    }

    // ---- Siguiente efecto ----
    if (now - demM->desde >= DEM_EFECTO_MS)
    {
      demEntra((demM->efecto + 1) % DEM_NEF);
      pongLeds(true); // destello blanco
      ledApagarEn = now + 120;
    }

    // ---- Un fotograma ----
    demFrame();
    frames++;
    if (ledApagarEn && m8axPlazoVencido(millis(), ledApagarEn)) // apagar sin esperar a la siguiente vuelta
    {
      pongLeds(false);
      ledApagarEn = 0;
    }

    now = millis();
    if (now - tFps >= 1000)
    {
      demFps = (int)(frames * 1000UL / (now - tFps));
      frames = 0;
      tFps = now;
    }

    // ---- Hashrate (cada segundo) ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
    }

    // ---- Textos de abajo ----
    if (now - lastHud >= 250)
    {
      lastHud = now;
      snprintf(izq, sizeof(izq), "%s %dF", DEM_NOM[demM->efecto], demFps);
      snprintf(der, sizeof(der), "%s KH/s", hashStr);
      if (strcmp(izq, lastIzq) != 0 || strcmp(der, lastDer) != 0)
      {
        demHud(izq, der);
        strcpy(lastIzq, izq);
        strcpy(lastDer, der);
      }
    }
    webAtender();
    delay(1);
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  if (currentDisplayDriver->current_cyclic_screen != demMiPantalla)
  {
    free(demM);
    demM = NULL;
  }

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: CALCULADORA M8AX - Pantalla táctil para ESP32_2432S028R ( versión -pa, pantallas automáticas )
 *   -----------------------------------------------------------------------------------------------------------
 *
 *   Calculadora de verdad con teclado táctil de 5x5 teclas a pantalla completa ( 320x240, sin barra de criptos
 *   para que las teclas sean grandes ). Entiende expresiones enteras, no va tecla a tecla:
 *
 *       +  -  *  /  ^ ( potencia )  % ( porcentaje, 50% = 0.5 )  paréntesis  sqrt( )  y ANS ( último resultado )
 *
 *   Mientras escribes sale en gris el resultado provisional, y al pulsar = sale en verde. Si falta cerrar
 *   paréntesis, se cierran solos. Si pulsas un operador justo después de un resultado, sigue la cuenta con él.
 *   División por cero, raíz de negativo o expresión rara = ERROR en rojo.
 *
 *   LEDs: cada tecla = destello ROJO corto. Resultado correcto con = destello VERDE largo. ERROR = rojo largo.
 *
 *   Arriba: [<] pantalla anterior, [>] pantalla siguiente, el hashrate en el centro y [LUZ] apaga/enciende la
 *   luz de la pantalla. Todo lo demás son teclas. Al tocar cualquier cosa se detiene el cambio automático.
 *
 *   Memoria: no pide nada al heap. El estado ( unos 100 bytes ) es estático y la cuenta se conserva al salir y
 *   volver a la pantalla.
 *
 *   Para activarla: pegar este bloque justo antes de analiCadaSegundo y meter esp32_2432S028R_CalcScreen en el
 *   array esp32_2432S028RCyclicScreens[].
 *
 ****************************************************************************************************************/

#define CAL_SLICE_MS 5000
#define CAL_MAXLEN 60
#define CAL_HH 20 // alto de la cabecera
#define CAL_KY 78 // y donde empiezan las teclas
#define CAL_KW 64
#define CAL_KH 32

#define CAL_C_NUM 0x2965
#define CAL_C_OP 0xFD20
#define CAL_C_FN 0x0416
#define CAL_C_CLR 0xF800
#define CAL_C_EQ 0x07E0

struct CalEstado
{
  bool init, done, err;
  int len;
  char expr[CAL_MAXLEN + 1];
  char ans[24];
};
static CalEstado calS = {false};

struct CalTecla
{
  const char *lab;
  const char *ins;
  uint16_t bg, fg;
};

static const CalTecla CAL_T[5][5] = {
    {{"C", "C", CAL_C_CLR, TFT_WHITE}, {"DEL", "DEL", CAL_C_FN, TFT_WHITE}, {"(", "(", CAL_C_FN, TFT_WHITE}, {")", ")", CAL_C_FN, TFT_WHITE}, {"/", "/", CAL_C_OP, TFT_BLACK}},
    {{"7", "7", CAL_C_NUM, TFT_WHITE}, {"8", "8", CAL_C_NUM, TFT_WHITE}, {"9", "9", CAL_C_NUM, TFT_WHITE}, {"x^2", "^2", CAL_C_FN, TFT_WHITE}, {"x", "*", CAL_C_OP, TFT_BLACK}},
    {{"4", "4", CAL_C_NUM, TFT_WHITE}, {"5", "5", CAL_C_NUM, TFT_WHITE}, {"6", "6", CAL_C_NUM, TFT_WHITE}, {"sqrt", "sqrt(", CAL_C_FN, TFT_WHITE}, {"-", "-", CAL_C_OP, TFT_BLACK}},
    {{"1", "1", CAL_C_NUM, TFT_WHITE}, {"2", "2", CAL_C_NUM, TFT_WHITE}, {"3", "3", CAL_C_NUM, TFT_WHITE}, {"%", "%", CAL_C_FN, TFT_WHITE}, {"+", "+", CAL_C_OP, TFT_BLACK}},
    {{"^", "^", CAL_C_FN, TFT_WHITE}, {"0", "0", CAL_C_NUM, TFT_WHITE}, {".", ".", CAL_C_NUM, TFT_WHITE}, {"ANS", "ANS", CAL_C_FN, TFT_WHITE}, {"=", "=", CAL_C_EQ, TFT_BLACK}}};

// ---- Intérprete: + - * / ^ % ( ) sqrt( ) y menos unario ----
static const char *calP;
static bool calErr;
static double calExpr();

static double calPri()
{
  if (*calP == '(')
  {
    calP++;
    double v = calExpr();
    if (*calP == ')')
      calP++;
    else if (*calP)
      calErr = true; // si se acaba la cuenta, el paréntesis se cierra solo
    return v;
  }
  if (!strncmp(calP, "sqrt(", 5))
  {
    calP += 5;
    double v = calExpr();
    if (*calP == ')')
      calP++;
    else if (*calP)
      calErr = true;
    if (v < 0)
      calErr = true;
    return calErr ? 0 : sqrt(v);
  }
  if ((*calP >= '0' && *calP <= '9') || *calP == '.')
  {
    char *e;
    double v = strtod(calP, &e);
    if (e == calP)
    {
      calErr = true;
      return 0;
    }
    calP = e;
    return v;
  }
  calErr = true;
  return 0;
}

static double calPost()
{
  double v = calPri();
  while (*calP == '%')
  {
    calP++;
    v /= 100.0;
  }
  return v;
}

static double calUna();

static double calPot()
{
  double b = calPost();
  if (*calP == '^')
  {
    calP++;
    return pow(b, calUna());
  }
  return b;
}

static double calUna()
{
  if (*calP == '-')
  {
    calP++;
    return -calUna();
  }
  if (*calP == '+')
  {
    calP++;
    return calUna();
  }
  return calPot();
}

static double calTer()
{
  double v = calUna();
  while (*calP == '*' || *calP == '/')
  {
    char o = *calP++;
    double w = calUna();
    if (o == '*')
      v *= w;
    else
    {
      if (w == 0)
      {
        calErr = true;
        return 0;
      }
      v /= w;
    }
  }
  return v;
}

static double calExpr()
{
  double v = calTer();
  while (*calP == '+' || *calP == '-')
  {
    char o = *calP++;
    double w = calTer();
    v = (o == '+') ? v + w : v - w;
  }
  return v;
}

static bool calEval(const char *s, double &out)
{
  if (!*s)
    return false;
  calP = s;
  calErr = false;
  double v = calExpr();
  if (calErr || *calP || isnan(v) || isinf(v))
    return false;
  out = v;
  return true;
}

static void calFmt(double v, char *o, size_t n)
{
  if (fabs(v) < 1e-12)
    v = 0;
  snprintf(o, n, "%.10g", v);
}

static bool calEsOp(char c)
{
  return c == '+' || c == '-' || c == '*' || c == '/' || c == '^' || c == '%';
}

static void calBorra()
{
  calS.len = 0;
  calS.expr[0] = 0;
  calS.done = false;
  calS.err = false;
}

// Devuelve 0 = tecla normal, 1 = resultado correcto, 2 = error
static int calPulsa(const char *ins)
{
  CalEstado &s = calS;
  if (!strcmp(ins, "C"))
  {
    calBorra();
    return 0;
  }
  if (!strcmp(ins, "DEL"))
  {
    if (s.done || s.err)
      calBorra();
    else if (s.len >= 5 && !strcmp(s.expr + s.len - 5, "sqrt("))
    {
      s.len -= 5;
      s.expr[s.len] = 0;
    }
    else if (s.len > 0)
      s.expr[--s.len] = 0;
    return 0;
  }
  if (!strcmp(ins, "="))
  {
    double v;
    if (s.len == 0)
      return 0;
    if (calEval(s.expr, v))
    {
      calFmt(v, s.ans, sizeof(s.ans));
      s.done = true;
      s.err = false;
      return 1;
    }
    s.err = true;
    s.done = false;
    return 2;
  }
  bool esAns = !strcmp(ins, "ANS");
  if (esAns)
  {
    if (!s.ans[0])
      return 0;
    ins = s.ans;
  }
  if (s.err)
    calBorra();
  if (s.done)
  {
    if (!esAns && calEsOp(ins[0]))
    {
      strcpy(s.expr, s.ans);
      s.len = strlen(s.expr);
    }
    else
    {
      s.len = 0;
      s.expr[0] = 0;
    }
    s.done = false;
  }
  if (!strcmp(ins, "."))
  {
    int i = s.len - 1;
    bool hay = false;
    while (i >= 0 && ((s.expr[i] >= '0' && s.expr[i] <= '9') || s.expr[i] == '.'))
    {
      if (s.expr[i] == '.')
        hay = true;
      i--;
    }
    if (hay)
      return 0;
    if (s.len == 0 || !(s.expr[s.len - 1] >= '0' && s.expr[s.len - 1] <= '9'))
      ins = "0.";
  }
  int l = strlen(ins);
  if (s.len + l > CAL_MAXLEN)
    return 0;
  memcpy(s.expr + s.len, ins, l + 1);
  s.len += l;
  return 0;
}

// ---- Dibujo ----
static void calPintaTecla(int r, int c, bool pulsada)
{
  const CalTecla &k = CAL_T[r][c];
  int x = c * CAL_KW, y = CAL_KY + r * CAL_KH;
  uint16_t bg = pulsada ? TFT_WHITE : k.bg, fg = pulsada ? TFT_BLACK : k.fg;
  tft.fillRect(x, y, CAL_KW, CAL_KH, TFT_BLACK);
  tft.fillRoundRect(x + 2, y + 2, CAL_KW - 4, CAL_KH - 4, 6, bg);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextPadding(0);
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(strlen(k.lab) == 1 ? 3 : 2);
  tft.setTextColor(fg, bg);
  tft.drawString(k.lab, x + CAL_KW / 2, y + CAL_KH / 2);
  tft.setTextDatum(TL_DATUM);
}

static void calPintaPantalla()
{
  CalEstado &s = calS;
  char vis[28], res[28];
  uint16_t colRes = TFT_WHITE;
  tft.fillRect(1, 23, 318, 50, TFT_BLACK);

  int n = s.len;
  const char *p = s.expr;
  if (n > 25)
  {
    p += n - 25;
    n = 25;
  }
  memcpy(vis, p, n);
  vis[n] = 0;
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextPadding(0);
  tft.setTextDatum(TR_DATUM);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString(vis, 314, 26);

  double v;
  if (s.err)
  {
    strcpy(res, "ERROR");
    colRes = TFT_RED;
  }
  else if (s.done)
  {
    strcpy(res, s.ans);
    colRes = TFT_GREEN;
  }
  else if (s.len == 0)
  {
    strcpy(res, "0");
    colRes = 0x4208;
  }
  else if (calEval(s.expr, v))
  {
    calFmt(v, res, sizeof(res));
    colRes = 0xBDF7;
  }
  else
    res[0] = 0;
  tft.setTextSize(strlen(res) <= 16 ? 3 : 2);
  tft.setTextColor(colRes, TFT_BLACK);
  tft.drawString(res, 314, 46);
  tft.setTextDatum(TL_DATUM);
}

static void calHud(const char *hash)
{
  char b[24];
  snprintf(b, sizeof(b), "%s KH/s", hash);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextPadding(150);
  tft.setTextDatum(TC_DATUM);
  tft.drawString(b, 175, 7);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

static void calPintaTodo()
{
  tft.fillRect(0, 0, 320, 240, TFT_BLACK);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextPadding(0);
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(2);
  tft.fillRoundRect(2, 1, 44, 18, 4, CAL_C_FN);
  tft.setTextColor(TFT_WHITE, CAL_C_FN);
  tft.drawString("<", 24, 10);
  tft.fillRoundRect(50, 1, 44, 18, 4, CAL_C_FN);
  tft.drawString(">", 72, 10);
  tft.fillRoundRect(256, 1, 62, 18, 4, 0x4208);
  tft.setTextColor(TFT_WHITE, 0x4208);
  tft.drawString("LUZ", 287, 10);
  tft.setTextDatum(TL_DATUM);
  tft.drawRect(0, 22, 320, 52, TFT_DARKCYAN);
  for (int r = 0; r < 5; r++)
    for (int c = 0; c < 5; c++)
      calPintaTecla(r, c, false);
  calPintaPantalla();
}

void esp32_2432S028R_CalcScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!calS.init)
  {
    memset(&calS, 0, sizeof(calS));
    calS.init = true;
    redraw = true;
  }
  hasChangedScreen = false;
  if (redraw)
    calPintaTodo();

  char hashStr[16];
  char lastHash[16] = "";
  snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
  calHud(hashStr);
  strcpy(lastHash, hashStr);

  int16_t t_x, t_y;
  bool wasDown = touch.getXY(t_x, t_y); // si venimos de un toque, no cuenta como tecla
  bool salir = false;
  unsigned long start = millis();
  unsigned long lastTouchChk = 0;
  unsigned long lastMiningUpdate = 0;
  pongLeds(false);

  while (!salir && millis() - start < CAL_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil: solo cuenta al pulsar ( flanco ), no mientras se mantiene ----
    if (now - lastTouchChk >= 15)
    {
      lastTouchChk = now;
      bool down = touch.getXY(t_x, t_y);
      if (down && !wasDown)
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (t_y < CAL_HH)
        {
          if (t_x < 48)
          {
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
            if (currentDisplayDriver->current_cyclic_screen < 0)
              currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
            salir = true;
          }
          else if (t_x < 96)
          {
            currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
            salir = true;
          }
          else if (t_x >= 250)
          {
            esp32_2432S028R_AlternateScreenState();
          }
        }
        else if (t_x >= 0 && t_y >= CAL_KY && t_y < CAL_KY + 5 * CAL_KH)
        {
          int c = t_x / CAL_KW;
          int r = (t_y - CAL_KY) / CAL_KH;
          if (c > 4)
            c = 4;
          calPintaTecla(r, c, true);
          int res = calPulsa(CAL_T[r][c].ins);
          calPintaPantalla();
          if (res == 1)
            ledFlash(false, true, false, 180); // resultado: verde
          else if (res == 2)
            ledFlash(true, false, false, 180); // error: rojo largo
          else
            ledFlash(true, false, false, 35); // tecla: rojo corto
          calPintaTecla(r, c, false);
        }
      }
      wasDown = down;
    }

    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    // ---- Hashrate arriba, cada segundo ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
      if (strcmp(hashStr, lastHash) != 0)
      {
        calHud(hashStr);
        strcpy(lastHash, hashStr);
      }
    }
    webAtender();
    delay(8);
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
  previousTouchMillis = millis(); // que DoLedStuff no se coma un toque justo entre tandas

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   FLAPPY HASH - El Flappy Bird que juega la CPU sola, y el pajaro ... ES TU HASHRATE ( ESP32_2432S028R )
 *
 *   El "pajaro" es una moneda dorada con alas que lleva escrito el hashrate REAL del minero ( se actualiza cada
 *   segundo ). Los tubos son RACKS de ASICs con ranuras y LEDs parpadeando, con una abertura por la que hay que
 *   pasar. Detras hay dos capas de rascacielos con ventanas ( parallax ), estrellas, y abajo una CADENA DE
 *   BLOQUES con un nonce dorado en cada uno.
 *
 *   La CPU juega sola y cada poco "se despista", se la pega y explota. Con la puntuacion el juego se acelera y
 *   las aberturas se estrechan. Tras el golpe empieza otra partida sola. El record se conserva mientras el
 *   minero siga encendido.
 *
 *   Memoria: sin buffer de pantalla, unos 1,5 KB en el heap. Se piden al entrar y se devuelven al salir a otra.
 *   Si no hay RAM, se salta la pantalla sin pintar nada.
 *
 *   Arriba la hora y el hashrate ( pongDrawHud ), abajo puntos, record y numero de partida, y la barra de
 *   cripto de siempre ( printPoolData ).
 *
 *   Lleva lo de las pantallas automaticas: al tocar se para el cambio y cada minuto salta a la siguiente.
 *
 *   Para activarla: pegar este bloque justo antes de analiCadaSegundo ( detras de la ultima pantalla ) y meter
 *   esp32_2432S028R_FlappyHashScreen en el array esp32_2432S028RCyclicScreens[]. No hace falta tocar nada mas.
 *
 ****************************************************************************************************************/

// >>> FLAPPYHASH MOTOR
#define FH_W 320
#define FH_H 120
#define FH_Y0 28 // el HUD de arriba ocupa hasta la 26 y el de abajo empieza en la 150
#define FH_FRAME_MS 30
#define FH_SLICE_MS 5000 // tandas de 5 s, como en las demas
#define FH_NR 4          // racks vivos a la vez
#define FH_NP 32         // particulas
#define FH_NS 18         // estrellas
#define FH_PW 28         // ancho del rack
#define FH_CAPH 6        // alto de la tapa del rack
#define FH_ESP 112       // distancia entre racks
#define FH_SUELO 10      // alto de la cadena de bloques
#define FH_BX 72         // x fija del pajaro
#define FH_BH 14         // alto del pajaro
#define FH_SEGF 18       // ancho de los edificios lejanos
#define FH_SEGN 30       // ancho de los edificios cercanos
#define FH_G 0.30f
#define FH_SALTO (-3.3f)
#define FH_RGB(r, g, b) ((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)))

// Digitos 3x5 ( 3 bits por fila, de arriba a abajo )
static const uint16_t FH_DIG[10] = {0x7B6F, 0x2C97, 0x73E7, 0x73CF, 0x5BC9, 0x79CF, 0x79EF, 0x7249, 0x7BEF, 0x7BCF};
// Cuanto se recorta cada fila del pajaro por los lados para que quede en forma de pastilla
static const uint8_t FH_PILL[FH_BH] = {4, 3, 2, 1, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4};
// Colores de las particulas segun lo que les queda de vida ( 4 niveles )
static const uint16_t FH_PCOL[4][4] = {
    {FH_RGB(90, 30, 0), FH_RGB(200, 90, 0), FH_RGB(255, 170, 20), FH_RGB(255, 230, 120)},
    {FH_RGB(60, 60, 80), FH_RGB(120, 120, 150), FH_RGB(190, 190, 210), FH_RGB(255, 255, 255)},
    {FH_RGB(110, 20, 10), FH_RGB(230, 50, 20), FH_RGB(255, 150, 30), FH_RGB(255, 240, 120)},
    {FH_RGB(10, 80, 40), FH_RGB(30, 170, 80), FH_RGB(80, 255, 120), FH_RGB(200, 255, 220)}};

struct FhRack
{
  float x;
  int16_t gy; // centro de la abertura
  uint8_t gap, flash, vivo, pasado;
  uint16_t id;
};

struct FhPart
{
  float x, y, vx, vy;
  uint8_t vida, tipo; // 0 dorada, 1 blanca, 2 explosion, 3 verde
};

struct FhStar
{
  float x;
  uint8_t y, capa;
};

struct FhMem
{
  uint16_t linea[FH_W]; // la primera: alineada a 4 para rellenar de 2 en 2 pixeles
  FhRack rk[FH_NR];
  FhPart pt[FH_NP];
  FhStar es[FH_NS];
  float y, vy, vel, scF, scN, scS, sigX;
  int16_t ultGy;
  uint8_t nd, dg[4], estado, aleteo, flash, ipt, record;
  uint16_t despiste, finTimer, sigId;
  uint32_t puntos, frame;
  char tIzq[16], tCen[14], tDer[16];
};
static FhMem *fhM = NULL;
static uint32_t fhMejor = 0; // record ( fuera del heap: sobrevive a salir de la pantalla )
static uint32_t fhPartidas = 0;

static inline uint32_t fhRnd(uint32_t n) { return esp_random() % n; }
static inline float fhRf() { return (esp_random() & 0xFFFF) * (1.0f / 65535.0f); }

static inline uint32_t fhHash(uint32_t v)
{
  v ^= v >> 16;
  v *= 0x7feb352dU;
  v ^= v >> 15;
  v *= 0x846ca68bU;
  v ^= v >> 16;
  return v;
}

static inline void fhSpan(uint16_t *L, int xa, int xb, uint16_t c)
{
  if (xa < 0)
    xa = 0;
  if (xb > FH_W)
    xb = FH_W;
  while (xa < xb)
    L[xa++] = c;
}

static inline void fhPx(uint16_t *L, int x, uint16_t c)
{
  if ((unsigned)x < FH_W)
    L[x] = c;
}

// El hashrate pasa a ser el numero que lleva el pajaro ( de 1 a 4 cifras )
static void fhPonHash(int v)
{
  FhMem &m = *fhM;
  if (v < 0)
    v = 0;
  if (v > 9999)
    v = 9999;
  char b[8];
  int n = snprintf(b, sizeof(b), "%d", v);
  if (n < 1)
    n = 1;
  if (n > 4)
    n = 4;
  m.nd = (uint8_t)n;
  for (int i = 0; i < n; i++)
    m.dg[i] = (uint8_t)(b[i] - '0');
}

static inline int fhAncho() { return 8 * fhM->nd + 6; }

static void fhChispa(float x, float y, float vx, float vy, uint8_t vida, uint8_t tipo)
{
  FhMem &m = *fhM;
  for (int k = 0; k < FH_NP; k++)
  {
    FhPart &p = m.pt[m.ipt];
    m.ipt = (m.ipt + 1) % FH_NP;
    if (!p.vida)
    {
      p.x = x;
      p.y = y;
      p.vx = vx;
      p.vy = vy;
      p.vida = vida;
      p.tipo = tipo;
      return;
    }
  }
}

static void fhNuevoRack()
{
  FhMem &m = *fhM;
  for (int i = 0; i < FH_NR; i++)
  {
    FhRack &r = m.rk[i];
    if (r.vivo)
      continue;
    int gap = 56 - (int)(m.puntos / 2);
    if (gap < 44)
      gap = 44;
    int lo = gap / 2 + 6, hi = FH_H - FH_SUELO - gap / 2 - 6;
    int gy = m.ultGy + (int)fhRnd(89) - 44; // cambia como mucho 44 px respecto al anterior
    if (gy < lo)
      gy = lo;
    if (gy > hi)
      gy = hi;
    r.x = m.sigX;
    r.gy = gy;
    r.gap = (uint8_t)gap;
    r.flash = 0;
    r.vivo = 1;
    r.pasado = 0;
    r.id = m.sigId++;
    m.ultGy = gy;
    return;
  }
}

static void fhNuevaPartida()
{
  FhMem &m = *fhM;
  m.y = 52.0f;
  m.vy = 0;
  m.vel = 1.9f;
  m.estado = 0;
  m.aleteo = 0;
  m.flash = 0;
  m.despiste = 0;
  m.finTimer = 0;
  m.record = 0;
  m.puntos = 0;
  m.ultGy = 58;
  m.sigX = 250.0f;
  for (int i = 0; i < FH_NR; i++)
    m.rk[i].vivo = 0;
  for (int i = 0; i < FH_NP; i++)
    m.pt[i].vida = 0;
  fhPartidas++;
}

static void fhInit()
{
  FhMem &m = *fhM;
  memset(&m, 0, sizeof(FhMem));
  m.nd = 3;
  m.dg[0] = 3;
  m.dg[1] = 9;
  m.dg[2] = 0;
  for (int i = 0; i < FH_NS; i++)
  {
    m.es[i].x = (float)fhRnd(FH_W);
    m.es[i].y = (uint8_t)fhRnd(70);
    m.es[i].capa = (uint8_t)fhRnd(3);
  }
  m.scF = (float)fhRnd(500);
  m.scN = (float)fhRnd(500);
  fhNuevaPartida();
}

// La CPU decide si aletea: se mantiene rebotando en la parte baja de la abertura del siguiente rack
static bool fhIA()
{
  FhMem &m = *fhM;
  if (m.despiste)
  {
    m.despiste--;
    return false;
  }
  int izq = FH_BX - fhAncho() / 2;
  int tgy = 58;
  float mx = 1e9f;
  for (int i = 0; i < FH_NR; i++)
    if (m.rk[i].vivo && m.rk[i].x + FH_PW + 2 > izq && m.rk[i].x < mx)
    {
      mx = m.rk[i].x;
      tgy = m.rk[i].gy;
    }
  return (m.y + m.vy + 0.15f) > (float)(tgy + 9);
}

static bool fhChoca()
{
  FhMem &m = *fhM;
  int bw = fhAncho();
  int l = FH_BX - bw / 2 + 3, rr = FH_BX + bw / 2 - 3;
  int t = (int)m.y - 6, b = (int)m.y + 6;
  if (b >= FH_H - FH_SUELO)
    return true;
  for (int i = 0; i < FH_NR; i++)
  {
    const FhRack &r = m.rk[i];
    if (!r.vivo)
      continue;
    int x0 = (int)r.x, gt = r.gy - r.gap / 2, gb = r.gy + r.gap / 2;
    bool cuerpo = rr > x0 && l < x0 + FH_PW;
    bool tapa = rr > x0 - 2 && l < x0 + FH_PW + 2;
    if (t < gt && (cuerpo || (b > gt - FH_CAPH && tapa)))
      return true;
    if (b > gb && (cuerpo || (t < gb + FH_CAPH && tapa)))
      return true;
  }
  return false;
}

static void fhExplota()
{
  FhMem &m = *fhM;
  m.estado = 1;
  m.finTimer = 75;
  m.flash = 3;
  for (int i = 0; i < 36; i++)
  {
    float a = fhRf() * 6.2832f, v = 0.4f + fhRf() * 2.8f;
    fhChispa((float)FH_BX, m.y, cosf(a) * v, sinf(a) * v, 14 + fhRnd(18), 2);
  }
  for (int i = 0; i < 8; i++)
    fhChispa((float)FH_BX, m.y, (fhRf() - 0.5f) * 2.0f, -1.0f - fhRf() * 2.0f, 20 + fhRnd(10), 1);
  if (m.puntos > fhMejor)
  {
    fhMejor = m.puntos;
    m.record = 1;
  }
  Serial.printf("M8AX - FlappyHash: Partida %lu | Racks %lu | Record %lu\n",
                (unsigned long)fhPartidas, (unsigned long)m.puntos, (unsigned long)fhMejor);
}

static void fhActualizar()
{
  FhMem &m = *fhM;
  m.frame++;
  if (m.aleteo)
    m.aleteo--;
  if (m.flash)
    m.flash--;

  // Parallax y estrellas
  m.scF += m.vel * 0.25f;
  m.scN += m.vel * 0.5f;
  m.scS += m.vel;
  for (int i = 0; i < FH_NS; i++)
  {
    FhStar &s = m.es[i];
    s.x -= (0.1f + 0.1f * s.capa) * (m.vel + 0.3f);
    if (s.x < 0)
    {
      s.x += FH_W;
      s.y = (uint8_t)fhRnd(70);
    }
  }

  if (m.estado == 0)
  {
    int pt = m.puntos > 40 ? 40 : (int)m.puntos;
    m.vel += ((1.9f + pt * 0.03f) - m.vel) * 0.05f;

    // Se despista cada tanto ( mas a menudo cuanto mas lejos llega )
    if (!m.despiste && fhRnd(100000) < 60 + m.puntos * 4)
      m.despiste = 10 + fhRnd(18);

    if (fhIA())
    {
      m.vy = FH_SALTO;
      m.aleteo = 6;
      for (int i = 0; i < 3; i++)
        fhChispa((float)FH_BX - 4 + fhRnd(9), m.y + 7, -m.vel * 0.6f + (fhRf() - 0.5f), 0.5f + fhRf() * 0.8f, 8 + fhRnd(6), 1);
    }
    m.vy += FH_G;
    m.y += m.vy;
    if (m.y < 7.0f)
    {
      m.y = 7.0f;
      if (m.vy < 0)
        m.vy = 0;
    }

    // Estela dorada
    fhChispa((float)(FH_BX - fhAncho() / 2), m.y + (fhRf() - 0.5f) * 6.0f, -m.vel - 0.3f, (fhRf() - 0.5f) * 0.3f, 12 + fhRnd(10), 0);

    // Racks
    m.sigX -= m.vel;
    if (m.sigX <= FH_W + 2)
    {
      fhNuevoRack();
      m.sigX += FH_ESP;
    }
    int izq = FH_BX - fhAncho() / 2;
    for (int i = 0; i < FH_NR; i++)
    {
      FhRack &r = m.rk[i];
      if (!r.vivo)
        continue;
      r.x -= m.vel;
      if (r.flash)
        r.flash--;
      if (r.x + FH_PW + 4 < 0)
      {
        r.vivo = 0;
        continue;
      }
      if (!r.pasado && r.x + FH_PW + 2 < izq + 2)
      {
        r.pasado = 1;
        r.flash = 12;
        m.puntos++;
        for (int k = 0; k < 10; k++)
        {
          float a = k * 0.6283f, v = 0.8f + fhRf() * 1.2f;
          fhChispa(r.x + FH_PW / 2, (float)r.gy, cosf(a) * v - m.vel * 0.5f, sinf(a) * v, 14 + fhRnd(10), 3);
        }
      }
    }

    if (fhChoca())
      fhExplota();
  }
  else
  {
    m.vel *= 0.9f;
    if (m.finTimer && --m.finTimer == 0)
      fhNuevaPartida();
  }

  // Particulas
  for (int i = 0; i < FH_NP; i++)
  {
    FhPart &p = m.pt[i];
    if (!p.vida)
      continue;
    p.x += p.vx;
    p.y += p.vy;
    if (p.tipo == 2)
      p.vy += 0.05f;
    p.vida--;
    if (p.x < -2 || p.x > FH_W + 2 || p.y < -2 || p.y > FH_H)
      p.vida = 0;
  }
}

// ---- Pintado: una linea cada vez ----

static void fhRackLinea(uint16_t *L, int y, const FhRack &r, uint32_t frame)
{
  int gt = r.gy - r.gap / 2, gb = r.gy + r.gap / 2, x0 = (int)r.x;
  bool arriba = y < gt, abajo = (y >= gb) && (y < FH_H - FH_SUELO);
  if (!arriba && !abajo)
    return;
  bool tapa = arriba ? (y >= gt - FH_CAPH) : (y < gb + FH_CAPH);
  bool filoGap = arriba ? (y == gt - 1) : (y == gb);
  bool filoExt = tapa && (arriba ? (y == gt - FH_CAPH) : (y == gb + FH_CAPH - 1));
  int xa = tapa ? x0 - 2 : x0, xb = tapa ? x0 + FH_PW + 2 : x0 + FH_PW;
  if (xb <= 0 || xa >= FH_W)
    return;
  uint16_t borde = r.flash ? FH_RGB(110, 255, 150) : (tapa ? FH_RGB(140, 170, 230) : FH_RGB(96, 120, 170));
  uint16_t cuerpo = r.flash ? FH_RGB(40, 90, 66) : (tapa ? FH_RGB(52, 64, 96) : FH_RGB(34, 42, 64));
  if (filoGap || filoExt)
  {
    fhSpan(L, xa, xb, borde);
    return;
  }
  fhSpan(L, xa, xb, borde);
  fhSpan(L, xa + 1, xb - 1, cuerpo);
  if (tapa)
    return;
  int f = y & 7;
  if (f == 0)
    fhSpan(L, xa + 1, xb - 1, FH_RGB(16, 20, 34)); // ranura entre servidores
  else if (f == 3 || f == 4)
  {
    int row = y >> 3;
    for (int k = 0; k < 2; k++)
    {
      uint32_t s = (r.id * 5 + row * 7 + k * 3 + (frame >> 4) * (k + 2)) & 7;
      uint16_t c = s < 5 ? FH_RGB(40, 255, 100) : (s < 7 ? FH_RGB(255, 170, 30) : FH_RGB(255, 50, 40));
      int lx = x0 + 5 + k * 5;
      fhSpan(L, lx, lx + 2, c);
    }
    if (f == 3)
      for (int vx = x0 + 17; vx < x0 + FH_PW - 4; vx += 2)
        fhPx(L, vx, FH_RGB(70, 84, 118)); // rejilla de ventilacion
  }
}

static void fhPajaroLinea(uint16_t *L, int y)
{
  FhMem &m = *fhM;
  if (m.estado)
    return;
  int bw = fhAncho(), izq = FH_BX - bw / 2, top = (int)(m.y + 0.5f) - FH_BH / 2;
  int r = y - top;
  if (r >= -4 && r < 0 && m.aleteo)
  {
    static const uint8_t wd[4] = {1, 3, 5, 6};
    fhSpan(L, izq + 4, izq + 4 + wd[r + 4], FH_RGB(215, 240, 255));
  }
  if (r >= FH_BH && r < FH_BH + 4 && !m.aleteo)
  {
    static const uint8_t wd[4] = {6, 5, 3, 1};
    fhSpan(L, izq + 4, izq + 4 + wd[r - FH_BH], FH_RGB(215, 240, 255));
  }
  if (r < 0 || r >= FH_BH)
    return;
  int ins = FH_PILL[r], a = izq + ins, b = izq + bw - ins;
  uint16_t borde = FH_RGB(140, 60, 0);
  uint16_t cuerpo = r < 4 ? FH_RGB(255, 225, 90) : (r < 10 ? FH_RGB(255, 190, 25) : FH_RGB(235, 135, 10));
  if (r == 0 || r == FH_BH - 1)
    fhSpan(L, a, b, borde);
  else
  {
    fhSpan(L, a, b, cuerpo);
    fhPx(L, a, borde);
    fhPx(L, b - 1, borde);
  }
  if (r >= 2 && r < 12)
  {
    int dr = (r - 2) >> 1, dx = izq + 4;
    for (int k = 0; k < m.nd; k++)
    {
      uint16_t g = FH_DIG[m.dg[k]];
      for (int c = 0; c < 3; c++)
        if ((g >> ((4 - dr) * 3 + (2 - c))) & 1)
          fhSpan(L, dx + k * 8 + c * 2, dx + k * 8 + c * 2 + 2, FH_RGB(70, 25, 0));
    }
  }
}

static void fhLinea(int y, int offF, int offN, int offS, const uint8_t *hF, const uint8_t *hN)
{
  FhMem &m = *fhM;
  uint16_t *L = m.linea;
  const int suelo = FH_H - FH_SUELO;

  // Cielo nocturno con degradado
  uint16_t cielo = m.flash ? FH_RGB(200, 200, 225) : FH_RGB(6 + y * 50 / 110, 8 + y * 14 / 110, 30 + y * 50 / 110);
  uint32_t cc = ((uint32_t)cielo << 16) | cielo;
  uint32_t *d = (uint32_t *)L;
  for (int i = 0; i < FH_W / 2; i++)
    d[i] = cc;

  // Estrellas
  if (!m.flash)
    for (int i = 0; i < FH_NS; i++)
      if (m.es[i].y == y)
      {
        uint16_t c = m.es[i].capa == 0 ? FH_RGB(60, 70, 130) : (m.es[i].capa == 1 ? FH_RGB(130, 140, 190) : FH_RGB(255, 255, 255));
        if (m.es[i].capa == 2 && ((m.frame + i * 7) & 31) < 3)
          c = FH_RGB(120, 120, 160);
        fhPx(L, (int)m.es[i].x, c);
      }

  // Rascacielos lejanos
  {
    int base = -(offF % FH_SEGF);
    for (int s = 0; s < 24 && base + s * FH_SEGF < FH_W; s++)
      if (y >= suelo - hF[s] && y < suelo)
        fhSpan(L, base + s * FH_SEGF, base + (s + 1) * FH_SEGF - 1, FH_RGB(28, 22, 62));
  }

  // Rascacielos cercanos con ventanas
  {
    int base = -(offN % FH_SEGN), s0 = offN / FH_SEGN;
    for (int s = 0; s < 24 && base + s * FH_SEGN < FH_W; s++)
    {
      int t = suelo - hN[s];
      if (y < t || y >= suelo)
        continue;
      int x0 = base + s * FH_SEGN;
      fhSpan(L, x0, x0 + FH_SEGN - 2, FH_RGB(13, 11, 34));
      int ry = y - t;
      if (ry >= 4 && (ry % 7) < 2)
        for (int k = 0; k < 3; k++)
          if ((fhHash((s0 + s) * 5 + k + (ry / 7) * 131) & 3) == 0)
            fhSpan(L, x0 + 4 + k * 8, x0 + 8 + k * 8, FH_RGB(255, 210, 110));
    }
  }

  // Cadena de bloques
  if (y >= suelo)
  {
    int gr = y - suelo, u = offS % 28;
    for (int x = 0; x < FH_W; x++)
    {
      uint16_t c;
      if (u < 24)
      {
        if (gr == 0)
          c = FH_RGB(110, 140, 220);
        else if (gr == 1)
          c = FH_RGB(70, 95, 170);
        else if (gr == FH_SUELO - 1)
          c = FH_RGB(20, 26, 60);
        else if ((gr == 4 || gr == 5) && u >= 5 && u < 10)
          c = FH_RGB(255, 190, 20); // el nonce
        else
          c = FH_RGB(36, 48, 96);
      }
      else
        c = (gr == 4 || gr == 5) ? FH_RGB(90, 120, 200) : FH_RGB(8, 8, 20);
      L[x] = c;
      if (++u == 28)
        u = 0;
    }
  }

  // Racks
  for (int i = 0; i < FH_NR; i++)
    if (m.rk[i].vivo)
      fhRackLinea(L, y, m.rk[i], m.frame);

  // Particulas
  for (int i = 0; i < FH_NP; i++)
  {
    const FhPart &p = m.pt[i];
    if (!p.vida)
      continue;
    int py = (int)p.y;
    bool grande = p.tipo == 2 && p.vida > 16;
    if (py == y || (grande && py + 1 == y))
    {
      uint16_t c = FH_PCOL[p.tipo][p.vida >> 3];
      fhPx(L, (int)p.x, c);
      if (grande)
        fhPx(L, (int)p.x + 1, c);
    }
  }

  fhPajaroLinea(L, y);
}

static void fhPintar()
{
  FhMem &m = *fhM;
  int offF = (int)m.scF, offN = (int)m.scN, offS = (int)m.scS;
  uint8_t hF[24], hN[24];
  int sF = offF / FH_SEGF, sN = offN / FH_SEGN;
  for (int s = 0; s < 24; s++)
  {
    hF[s] = (uint8_t)(14 + fhHash(sF + s) % 34);
    hN[s] = (uint8_t)(10 + fhHash((sN + s) * 3 + 1) % 30);
  }
  tft.startWrite();
  tft.setAddrWindow(0, FH_Y0, FH_W, FH_H);
  for (int y = 0; y < FH_H; y++)
  {
    fhLinea(y, offF, offN, offS, hF, hN);
    tft.pushColors(m.linea, FH_W, true);
  }
  tft.endWrite();
}

static void fhFrame()
{
  fhActualizar();
  fhPintar();
}

// los tres textos de abajo, solo se repintan si cambian
static void fhTextos(bool forzar)
{
  FhMem &m = *fhM;
  char izq[16], cen[14], der[16];
  snprintf(izq, sizeof(izq), "Pts %lu", (unsigned long)m.puntos);
  if (m.estado && m.record)
    snprintf(cen, sizeof(cen), "RECORD!");
  else if (m.estado)
    snprintf(cen, sizeof(cen), "CRASH!");
  else
    snprintf(cen, sizeof(cen), "Rec %lu", (unsigned long)fhMejor);
  snprintf(der, sizeof(der), "Part %lu", (unsigned long)fhPartidas);
  bool a = forzar || strcmp(izq, m.tIzq) != 0, b = forzar || strcmp(cen, m.tCen) != 0, c = forzar || strcmp(der, m.tDer) != 0;
  if (!a && !b && !c)
    return;
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  if (a)
  {
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.setTextPadding(100);
    tft.setTextDatum(TL_DATUM);
    tft.drawString(izq, 4, 151);
    strcpy(m.tIzq, izq);
  }
  if (b)
  {
    tft.setTextColor(m.estado ? TFT_ORANGE : TFT_CYAN, TFT_BLACK);
    tft.setTextPadding(90);
    tft.setTextDatum(TC_DATUM);
    tft.drawString(cen, 160, 151);
    strcpy(m.tCen, cen);
  }
  if (c)
  {
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.setTextPadding(96);
    tft.setTextDatum(TR_DATUM);
    tft.drawString(der, 316, 151);
    strcpy(m.tDer, der);
  }
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}
// <<< FLAPPYHASH MOTOR

void esp32_2432S028R_FlappyHashScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!fhM)
  {
    liberaPantallasMem();
    fhM = (FhMem *)malloc(sizeof(FhMem));
    if (!fhM)
    {
      Serial.println("M8AX - FlappyHash: No Hay RAM Libre");
      delay(1000);
      return;
    }
    fhInit();
    redraw = true;
  }
  const int fhMiPantalla = currentDisplayDriver->current_cyclic_screen;
  fhPonHash((int)(mineria.currentHashRate.toFloat() + 0.5f));
  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    fhTextos(true);
  }
  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;

  char horaStr[9] = "";
  char lastHora[9] = "";
  char hashStr[16];
  char lastHash[16] = "";

  unsigned long start = millis();
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  unsigned long siguiente = start;
  pongLeds(false);
  unsigned long ledApagarEn = 0;

  while (millis() - start < FH_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- LEDs: se apagan solos tras el destello ----
    if (ledApagarEn && m8axPlazoVencido(now, ledApagarEn))
    {
      pongLeds(false);
      ledApagarEn = 0;
    }

    // ---- Táctil (misma lógica que el Pong) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }
    if (m8axPlazoVencido(now, siguiente))
    {
      uint32_t ptsAntes = fhM->puntos;
      uint8_t estAntes = fhM->estado;
      fhFrame();

      if (estAntes == 0 && fhM->estado == 1) // muerte: LED rojo
      {
        pongLeds(false);
        digitalWrite(LED_PIN, LOW);
        ledApagarEn = millis() + 300;
      }
      else if (fhM->puntos > ptsAntes) // pasa un edificio: LED verde
      {
        pongLeds(false);
        digitalWrite(LED_PIN_G, LOW);
        ledApagarEn = millis() + 80;
      }

      fhTextos(false);
      siguiente = millis() + FH_FRAME_MS;
    }

    // ---- Hora (izquierda) y hashrate (derecha), arriba como en las demás ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
      fhPonHash((int)(mineria.currentHashRate.toFloat() + 0.5f)); // el pajaro ES el hashrate
      uint32_t epoch = (uint32_t)timeClient.getEpochTime();
      struct tm ti_buf;
      m8axGmtime((uint32_t)epoch, &ti_buf);
      struct tm *ti = &ti_buf;
      snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d", ti->tm_hour, ti->tm_min, ti->tm_sec);
      if (strcmp(horaStr, lastHora) != 0 || strcmp(hashStr, lastHash) != 0)
      {
        pongDrawHud(hashStr, horaStr);
        strcpy(lastHora, horaStr);
        strcpy(lastHash, hashStr);
      }
    }
    webAtender();
    delay(2);
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  if (currentDisplayDriver->current_cyclic_screen != fhMiPantalla)
  {
    free(fhM);
    fhM = NULL;
  }

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: ECG HASHRATE - Pantalla para ESP32_2432S028R ( Pant. Auto )
 *   -----------------------------------------------------------------------
 *
 *   Un electrocardiograma con los últimos 30 minutos de hashrate. Cada píxel de ancho es una muestra
 *   ( 294 muestras x 6,122 s = 30 min ) y el trazo entra por la derecha y se va desplazando a la izquierda.
 *
 *   - Rejilla de papel de ECG: una línea vertical cada 5 minutos y líneas horizontales con su escala en KH/s
 *     ( la escala se ajusta sola a lo que haya minado en los últimos 30 minutos ).
 *   - Línea ámbar discontinua en ECG_UMBRAL ( 900 KH/s ). Por debajo es zona roja.
 *   - Trazo verde por encima del umbral y rojo por debajo, con relleno degradado debajo.
 *   - Barrido tipo monitor: un destello blanco con cola recorre el trazo de izquierda a derecha.
 *   - Punto en la última muestra que late, y un corazón arriba con los BPM ( BPM = KH/s x ECG_BPM_K,
 *     así que 1000 KH/s son 70 BPM ).
 *   - Diagnóstico abajo: RITMO SINUSAL ( > umbral ), ARRITMIA! ( por debajo ) o ASISTOLIA!! ( 0 KH/s ).
 *   - Máximo y mínimo de los últimos 30 minutos.
 *
 *   LEDs: verde, un parpadeo cada segundo, mientras el hashrate esté por encima de ECG_UMBRAL. Por debajo,
 *   rojo con doble latido "lub-dub" cada segundo. Con 0 KH/s, rojo fijo ( electro plano, pitido continuo ).
 *
 *   El historial se guarda en ecgMuestrea(), que mide solo cada ECG_MS. Si además la llamas desde
 *   analiCadaSegundo, el historial se sigue llenando aunque estés en otra pantalla.
 *
 *   Para activarla hay que pegar este bloque antes de analiCadaSegundo y meter
 *   esp32_2432S028R_ECGScreen en el array esp32_2432S028RCyclicScreens[].
 *
 *   Ajustes: ECG_UMBRAL, ECG_BPM_K, ECG_SWEEP_MS ( velocidad del barrido ) y los colores ECG_C_*.
 *
 ****************************************************************************************************************/

#define ECG_N 294         // muestras en pantalla = columnas del trazo ( 294 = 6 bloques de 49 px, 5 min cada uno )
#define ECG_MS 6122       // ms entre muestras ( 294 x 6,122 s = 30 min )
#define ECG_UMBRAL 900.0f // KH/s: por encima es "sano" ( verde ), por debajo "arritmia" ( rojo )
#define ECG_BPM_K 0.07f   // BPM = KH/s x esto ( 1000 KH/s -> 70 BPM )
#define ECG_PX 26         // x donde empieza el trazo ( a la izquierda va la escala )
#define ECG_PY 20         // y donde empieza el trazo ( encima va la cabecera )
#define ECG_PH 124        // alto del trazo
#define ECG_SLICE_MS 5000 // tandas largas, como en las demás
#define ECG_SWEEP_MS 25   // ms entre pasos del barrido
#define ECG_SWEEP_PASO 3  // píxeles que avanza el barrido en cada paso
#define ECG_COLA 8        // largo de la cola del barrido

#define ECG_C_VERDE 0x5FEA // trazo bueno ( verde fósforo )
#define ECG_C_ROJO 0xFA28  // trazo malo
#define ECG_C_AMBAR 0xFD20 // línea del umbral
#define ECG_C_GRIDH 0x01A0 // rejilla horizontal
#define ECG_C_GRIDV 0x0260 // rejilla vertical ( cada 5 min )
#define ECG_C_ZONA 0x1800  // fondo de la zona por debajo del umbral
#define ECG_C_GRIS 0x7BEF  // textos pequeños

static float ecgH[ECG_N];        // historial ( anillo ), KH/s
static uint16_t ecgHead = 0;     // donde se escribe la próxima muestra
static uint16_t ecgCount = 0;    // cuántas muestras hay ( máx. ECG_N )
static uint32_t ecgSeq = 0;      // sube con cada muestra nueva
static unsigned long ecgUlt = 0; // cuándo se tomó la última
static bool ecgInit = false;
static uint32_t ecgSeqVisto = 0;

static int16_t ecgY[ECG_N]; // fila de cada columna ( 0 = arriba ), -1 si todavía no hay muestra
static bool ecgOk[ECG_N];   // true si esa muestra supera el umbral
static int16_t ecgYUmb = 0; // fila del umbral
static int16_t ecgGY[10];   // filas de la rejilla horizontal
static float ecgGV[10];     // valor ( KH/s ) de cada fila
static uint8_t ecgNG = 0;
static float ecgMin = 0, ecgMax = 0;
static int ecgSw = 0;       // columna del barrido ( negativo = en pausa )
static bool ecgLat = false; // el punto de la última muestra está "latiendo"

// Toma una muestra cada ECG_MS. Se puede llamar todo lo seguido que se quiera.
static void ecgMuestrea()
{
  unsigned long ahora = millis();
  if (ecgUlt != 0 && ahora - ecgUlt < ECG_MS)
    return;
  if (mineria.currentHashRate.length() == 0)
    return;
  float h = mineria.currentHashRate.toFloat();
  if (h <= 0 && ecgCount == 0)
    return; // el historial empieza con el primer hashrate real
  ecgUlt = ahora;
  ecgH[ecgHead] = h;
  ecgHead = (ecgHead + 1) % ECG_N;
  if (ecgCount < ECG_N)
    ecgCount++;
  ecgSeq++;
}

// Muestra de la columna c ( 0 = la más vieja, ECG_N - 1 = la más nueva ). -1 si todavía no hay.
static float ecgMuestra(int c)
{
  int edad = ECG_N - 1 - c;
  if (edad >= ecgCount)
    return -1.0f;
  return ecgH[((int)ecgHead - 1 - edad + 2 * ECG_N) % ECG_N];
}

static uint16_t ecgMezcla(uint16_t a, uint16_t b, uint8_t t) // t = 0 -> a, 255 -> b
{
  int ra = (a >> 11) & 31, ga = (a >> 5) & 63, ba = a & 31;
  int rb = (b >> 11) & 31, gb = (b >> 5) & 63, bb = b & 31;
  int r = ra + ((rb - ra) * t) / 255;
  int g = ga + ((gb - ga) * t) / 255;
  int bl = ba + ((bb - ba) * t) / 255;
  return (uint16_t)((r << 11) | (g << 5) | bl);
}

static int ecgFila(float v, float lo, float hi)
{
  int y = (int)lroundf((ECG_PH - 1) - (v - lo) / (hi - lo) * (ECG_PH - 1));
  return y < 0 ? 0 : (y > ECG_PH - 1 ? ECG_PH - 1 : y);
}

// Calcula la escala ( redondeada para que las etiquetas no bailen ), la rejilla y la fila de cada columna
static void ecgEscala()
{
  float dmin = 1e9f, dmax = -1e9f;
  for (int c = 0; c < ECG_N; c++)
  {
    float v = ecgMuestra(c);
    if (v < 0)
      continue;
    if (v < dmin)
      dmin = v;
    if (v > dmax)
      dmax = v;
  }
  bool hay = (dmax >= 0);
  ecgMin = hay ? dmin : 0;
  ecgMax = hay ? dmax : 0;
  if (!hay)
  {
    dmin = ECG_UMBRAL - 50;
    dmax = ECG_UMBRAL + 50;
  }

  float lo = dmin < ECG_UMBRAL ? dmin : ECG_UMBRAL; // el umbral siempre se ve
  float hi = dmax > ECG_UMBRAL ? dmax : ECG_UMBRAL;
  if (hi - lo < 30)
  {
    float m = (lo + hi) / 2;
    lo = m - 15;
    hi = m + 15;
  }
  float margen = (hi - lo) * 0.12f;
  lo -= margen;
  hi += margen;
  if (lo < 0)
    lo = 0;

  static const float pasos[] = {1, 2, 5, 10, 20, 25, 50, 100, 200, 500, 1000, 2000, 5000};
  float paso = 5000;
  for (unsigned i = 0; i < sizeof(pasos) / sizeof(pasos[0]); i++)
    if ((hi - lo) / pasos[i] <= 6)
    {
      paso = pasos[i];
      break;
    }
  lo = floorf(lo / paso) * paso;
  hi = ceilf(hi / paso) * paso;
  if (hi - lo < paso)
    hi = lo + paso;

  ecgNG = 0;
  for (float g = lo; g <= hi + 0.01f && ecgNG < 10; g += paso)
  {
    ecgGV[ecgNG] = g;
    ecgGY[ecgNG] = ecgFila(g, lo, hi);
    ecgNG++;
  }
  ecgYUmb = ecgFila(ECG_UMBRAL, lo, hi);

  for (int c = 0; c < ECG_N; c++)
  {
    float v = ecgMuestra(c);
    ecgY[c] = (v >= 0) ? ecgFila(v, lo, hi) : -1;
    ecgOk[c] = (v >= ECG_UMBRAL);
  }
}

// Pinta una columna entera ( fondo, relleno, rejilla, umbral, trazo y punto ) y la manda de un golpe
static void ecgPintaCol(int c)
{
  uint16_t col[ECG_PH];
  const int yc = ecgY[c];
  const int dist = ecgSw - c; // distancia al barrido ( 0 = justo debajo )

  for (int i = 0; i < ECG_PH; i++)
    col[i] = (dist >= 0 && dist <= 1) ? 0x0220 : ((i > ecgYUmb) ? ECG_C_ZONA : 0x0000);

  if (yc >= 0) // relleno degradado debajo del trazo
  {
    uint16_t A, B, C;
    if (ecgOk[c])
    {
      A = 0x03A0;
      B = 0x0240;
      C = 0x0120;
    }
    else
    {
      A = 0x4800;
      B = 0x3000;
      C = 0x1800;
    }
    for (int i = yc; i < ECG_PH; i++)
      col[i] = (i - yc < 8) ? A : ((i - yc < 28) ? B : C);
  }

  if ((c % 3) == 0)
    for (int g = 0; g < ecgNG; g++)
      col[ecgGY[g]] = ECG_C_GRIDH;
  if ((c % 49) == 0)
    for (int i = 0; i < ECG_PH; i += 3)
      col[i] = ECG_C_GRIDV;
  if ((c % 6) < 3)
    col[ecgYUmb] = ECG_C_AMBAR; // umbral discontinuo

  if (yc >= 0) // trazo: tramo vertical que une con las columnas vecinas, así la línea no tiene huecos
  {
    int y0 = yc, y1 = yc;
    if (c > 0 && ecgY[c - 1] >= 0)
      y0 = (ecgY[c - 1] + yc) / 2;
    if (c < ECG_N - 1 && ecgY[c + 1] >= 0)
      y1 = (yc + ecgY[c + 1]) / 2;
    int a = y0 < y1 ? y0 : y1;
    int b = y0 > y1 ? y0 : y1;
    if (yc < a)
      a = yc;
    if (yc > b)
      b = yc;
    uint16_t core = ecgOk[c] ? ECG_C_VERDE : ECG_C_ROJO;
    int hl = (dist >= 0 && dist <= ECG_COLA) ? ECG_COLA - dist : 0; // destello del barrido
    if (hl)
      core = ecgMezcla(core, 0xFFFF, hl * 28);
    uint16_t brillo = ecgMezcla(core, 0x0000, 170);
    if (hl >= 3)
    {
      a--;
      b++;
    }
    for (int i = a - 1; i <= b + 1; i++)
      if (i >= 0 && i < ECG_PH)
        col[i] = (i >= a && i <= b) ? core : brillo;
  }

  const int hy = ecgY[ECG_N - 1]; // punto de la última muestra ( late con los BPM )
  if (hy >= 0 && c >= ECG_N - 7)
  {
    const int R = ecgLat ? 4 : 2;
    const int dx = c - (ECG_N - 1);
    uint16_t halo = ecgMezcla(ecgOk[ECG_N - 1] ? ECG_C_VERDE : ECG_C_ROJO, 0x0000, 110);
    for (int i = hy - 6; i <= hy + 6; i++)
    {
      if (i < 0 || i >= ECG_PH)
        continue;
      int d2 = dx * dx + (i - hy) * (i - hy);
      if (d2 <= R * R)
        col[i] = 0xFFFF;
      else if (ecgLat && d2 <= (R + 2) * (R + 2))
        col[i] = halo;
    }
  }

  tft.startWrite();
  tft.setAddrWindow(ECG_PX + c, ECG_PY, 1, ECG_PH);
  tft.pushColors(col, ECG_PH, true);
  tft.endWrite();
}

// Escala a la izquierda, marcas de tiempo y máx / mín debajo del trazo
static void ecgEjes()
{
  char b[16];
  tft.fillRect(0, ECG_PY, ECG_PX, ECG_PH, TFT_BLACK);
  tft.fillRect(0, ECG_PY + ECG_PH + 1, 320, 8, TFT_BLACK);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextPadding(0);

  tft.setTextDatum(MR_DATUM);
  tft.setTextColor(ECG_C_GRIS, TFT_BLACK);
  for (int g = 0; g < ecgNG; g++)
  {
    int y = ECG_PY + ecgGY[g];
    if (abs(y - (ECG_PY + ecgYUmb)) < 8)
      continue; // no pisar la etiqueta del umbral
    snprintf(b, sizeof(b), "%d", (int)(ecgGV[g] + 0.5f));
    tft.drawString(b, ECG_PX - 1, y);
  }
  snprintf(b, sizeof(b), "%d", (int)ECG_UMBRAL);
  tft.setTextColor(ECG_C_AMBAR, TFT_BLACK);
  tft.drawString(b, ECG_PX - 1, ECG_PY + ecgYUmb);

  const int yT = ECG_PY + ECG_PH + 1;
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(ECG_C_GRIS, TFT_BLACK);
  tft.drawString("-30m", ECG_PX, yT);
  tft.drawString("-15m", ECG_PX + (ECG_N / 2) - 12, yT);

  tft.setTextDatum(TR_DATUM);
  if (ecgCount > 0)
  {
    snprintf(b, sizeof(b), "MIN %d", (int)(ecgMin + 0.5f));
    tft.setTextColor(ECG_C_ROJO, TFT_BLACK);
    tft.drawString(b, 319, yT);
    int w = 6 * (int)strlen(b) + 8;
    snprintf(b, sizeof(b), "MAX %d", (int)(ecgMax + 0.5f));
    tft.setTextColor(ECG_C_VERDE, TFT_BLACK);
    tft.drawString(b, 319 - w, yT);
  }
  else
  {
    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(ECG_C_AMBAR, TFT_BLACK);
    tft.drawString("ESPERANDO HASHRATE...", ECG_PX + ECG_N / 2, ECG_PY + ECG_PH / 2);
  }
  tft.setTextDatum(TL_DATUM);
}

// Repinta todo el trazo ( cuando llega una muestra nueva o al entrar en la pantalla )
static void ecgPintaTodo()
{
  ecgEscala();
  for (int c = 0; c < ECG_N; c++)
    ecgPintaCol(c);
  ecgEjes();
}

static void ecgCorazon(bool grande, uint16_t color)
{
  const int cx = 214;
  const int r = grande ? 5 : 4;
  const int base = 6 + (r >> 1);
  tft.fillRect(cx - 13, 0, 26, 19, TFT_BLACK);
  tft.fillCircle(cx - r, 6, r, color);
  tft.fillCircle(cx + r, 6, r, color);
  tft.fillTriangle(cx - 2 * r, base, cx + 2 * r, base, cx, base + 2 * r, color);
}

static void ecgCabecera(const char *bpm, uint16_t col)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.drawString("ECG HASHRATE 30M", 4, 2);
  tft.setTextDatum(TR_DATUM);
  tft.setTextColor(col, TFT_BLACK);
  tft.setTextPadding(84);
  tft.drawString(bpm, 316, 2);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
  tft.drawFastHLine(0, 19, 320, 0x0410);
}

static void ecgHud(const char *izq, uint16_t colIzq, const char *der)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextPadding(150);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(colIzq, TFT_BLACK);
  tft.drawString(izq, 4, 153);
  tft.setTextDatum(TR_DATUM);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString(der, 316, 153);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

// bit0 = rojo, bit1 = verde. fase = ms dentro del segundo actual
static uint8_t ecgLedMask(int clase, unsigned long fase)
{
  if (clase == 2) // sinusal: un destello verde cada segundo
    return (fase < 120) ? 2 : 0;
  if (clase == 1) // arritmia: rojo, doble latido lub-dub
    return (fase < 70 || (fase >= 170 && fase < 240)) ? 1 : 0;
  return 1; // asistolia: rojo fijo
}

void esp32_2432S028R_ECGScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!ecgInit)
  {
    ecgInit = true;
    redraw = true;
  }

  ecgMuestrea();
  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    ecgSw = 0;
    ecgLat = false;
    ecgSeqVisto = ecgSeq;
    ecgPintaTodo();
  }
  printPoolData(); // pie de las criptos (solo se repinta cuando toca)
  hasChangedScreen = false;

  float hash = mineria.currentHashRate.toFloat();
  char hashStr[16];
  snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
  char izq[24], der[24], bpmS[16];
  char lastIzq[24] = "", lastDer[24] = "", lastBpm[16] = "";
  int lastClase = -1, lastBeat = -1;
  uint8_t lastLed = 255;

  unsigned long start = millis();
  unsigned long lastTxt = 0;
  unsigned long lastSweep = 0;
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  pongLeds(false); // LEDs apagados para empezar

  while (millis() - start < ECG_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Tactil (misma logica que esp32_2432S028R_DoLedStuff) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    // ---- Muestra nueva: el trazo se desplaza un paso a la izquierda ----
    ecgMuestrea();
    if (ecgSeqVisto != ecgSeq)
    {
      ecgSeqVisto = ecgSeq;
      ecgPintaTodo();
    }

    // ---- Hashrate (cada segundo) ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      hash = mineria.currentHashRate.toFloat();
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
    }
    const int clase = (hash > ECG_UMBRAL) ? 2 : ((hash > 0) ? 1 : 0); // 2 sinusal, 1 arritmia, 0 asistolia
    const uint16_t colEstado = (clase == 2) ? ECG_C_VERDE : ECG_C_ROJO;

    // ---- LEDs: verde cada segundo si > umbral, si no rojo ----
    uint8_t led = ecgLedMask(clase, now % 1000);
    if (led != lastLed)
    {
      lastLed = led;
      digitalWrite(LED_PIN, (led & 1) ? LOW : HIGH);
      digitalWrite(LED_PIN_G, (led & 2) ? LOW : HIGH);
      digitalWrite(LED_PIN_B, HIGH);
    }

    // ---- Latido: corazón de la cabecera y punto de la última muestra ----
    int bpm = 0;
    if (hash > 0)
    {
      bpm = (int)(hash * ECG_BPM_K + 0.5f);
      bpm = bpm < 20 ? 20 : (bpm > 220 ? 220 : bpm);
    }
    int beat = 0;
    if (bpm > 0)
    {
      unsigned long per = 60000UL / bpm;
      unsigned long ph = (now - start) % per;
      beat = (ph < 100) || (ph >= 170 && ph < 240);
    }
    if (beat != lastBeat)
    {
      lastBeat = beat;
      ecgLat = beat;
      ecgCorazon(beat, bpm > 0 ? 0xF800 : 0x4208);
      if (ecgCount > 0)
        for (int c = ECG_N - 8; c < ECG_N; c++)
          ecgPintaCol(c);
    }

    // ---- Barrido: destello con cola que recorre el trazo ----
    if (ecgCount > 0 && now - lastSweep >= ECG_SWEEP_MS)
    {
      lastSweep = now;
      int desde = ecgSw - ECG_COLA;
      ecgSw += ECG_SWEEP_PASO;
      int hasta = ecgSw;
      if (ecgSw > ECG_N + ECG_COLA)
      {
        ecgSw = -20; // pequeña pausa y vuelta a empezar
        hasta = ECG_N - 1;
      }
      desde = desde < 0 ? 0 : desde;
      hasta = hasta > ECG_N - 1 ? ECG_N - 1 : hasta;
      for (int c = desde; c <= hasta; c++)
        ecgPintaCol(c);
    }

    // ---- Textos ( 5 veces por segundo, solo si cambian ) ----
    if (now - lastTxt >= 200)
    {
      lastTxt = now;
      snprintf(izq, sizeof(izq), "%s", clase == 2 ? "RITMO SINUSAL" : (clase == 1 ? "ARRITMIA!" : "ASISTOLIA!!"));
      snprintf(der, sizeof(der), "%s KH/s", hashStr);
      snprintf(bpmS, sizeof(bpmS), "%d BPM", bpm);
      if (clase != lastClase || strcmp(izq, lastIzq) != 0 || strcmp(der, lastDer) != 0)
      {
        ecgHud(izq, colEstado, der);
        strcpy(lastIzq, izq);
        strcpy(lastDer, der);
      }
      if (clase != lastClase || strcmp(bpmS, lastBpm) != 0)
      {
        ecgCabecera(bpmS, colEstado);
        strcpy(lastBpm, bpmS);
      }
      lastClase = clase;
    }

    webAtender();
    delay(5);
  }

  pongLeds(false); // por si salimos con los LEDs encendidos
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: FRACTAL 3D M8AX - Fractales en tres dimensiones trazados rayo a rayo por el ESP32_2432S028R
 *   --------------------------------------------------------------------------------------------------------
 *
 *   Para cada punto de la pantalla se lanza un rayo desde una cámara que da vueltas alrededor de un fractal
 *   que no existe en ningún sitio: solo hay una fórmula que dice a qué distancia está la superficie desde
 *   cualquier punto del espacio. El rayo avanza esa distancia, vuelve a preguntar, avanza otra vez... y así
 *   hasta que se pega a la superficie o se pierde. Con eso se calcula la normal ( cuatro preguntas más ), la
 *   luz, una oclusión ambiental gratis sacada de cuántos pasos ha costado llegar y un brillo de neón alrededor
 *   para los rayos que pasan rozando. Los colores salen de la órbita que ha hecho el punto dentro de la fórmula.
 *
 *   Hay cuatro vistas, de 26 segundos cada una: el Mandelbulb de potencia 8 en magenta y en oro ( con la fórmula
 *   sin trigonometría, que va unas cuatro veces más rápida ) y la esponja de Menger en azul hielo y en verde.
 *   Se pinta de arriba abajo, fila a fila, directamente a la pantalla: no hay framebuffer, ni una sola imagen
 *   en memoria, así que cada fotograma se ve como se va calculando. Ojo, que esto es tiempo real a lo bruto, no
 *   esperes 60 fps: cada fotograma son unos 10.000 rayos con decenas de evaluaciones cada uno.
 *
 *   Abajo: nombre de la vista, miles de evaluaciones de la fórmula por segundo y los millones que lleva.
 *
 *   LEDs: un destello al acabar cada fotograma con el color de la vista, y los tres a la vez al cambiar de vista.
 *
 *   Memoria: menos de 1 KB en el heap ( la línea que se manda a la pantalla y cuatro variables ), que se pide al
 *   entrar en la pantalla y se libera al salir. Si no hay RAM, se salta la pantalla sin pintar nada.
 *
 *   Para activarla: pegar este bloque justo antes de analiCadaSegundo, meter esp32_2432S028R_Fractal3DScreen en el
 *   array esp32_2432S028RCyclicScreens[] y añadir en analiCadaSegundo, debajo del if de atrM, este otro:
 *   if (f3M && pantallaActual != esp32_2432S028R_Fractal3DScreen) { free(f3M); f3M = NULL; }
 *
 ****************************************************************************************************************/

// >>> FRACTAL 3D MOTOR
#define F3_W 160
#define F3_H 60
#define F3_Y0 28 // el HUD de arriba ocupa hasta la 26 y el de abajo empieza en la 150
#define F3_SLICE_MS 5000
#define F3_VISTA_MS 26000
#define F3_MAXPASOS 56

struct F3Mem
{
  uint16_t linea[F3_W * 2];
  float ox, oy, oz, fx, fy, fz, rx, ry, rz, ux, uy, uz, lx, ly, lz;
  float ang, elev;
  uint8_t vista, nuevo;
  int fila;
  uint32_t fotograma, pasos, pasosPrev, vel, tVista, tSeg, ledOff;
  char tNom[12], tVel[20], tIt[20];
};
static F3Mem *f3M = NULL;

// por vista: escena ( 0 bulbo, 1 esponja ), paleta, nombre
static const uint8_t F3_ESC[4] = {0, 1, 0, 1};
static const uint8_t F3_PAL[4] = {0, 1, 2, 0};
static const char *const F3_NOM[4] = {"Bulbo 3D", "Menger 3D", "Bulbo Oro", "Esponja"};
// por escena: distancia de la cámara y radio de la esfera que lo envuelve
static const float F3_RCAM[2] = {3.7f, 4.9f};
static const float F3_RBOL[2] = {1.35f, 1.85f};
static const float F3_PO[3][3] = {{0.00f, 0.33f, 0.67f}, {0.00f, 0.12f, 0.25f}, {0.55f, 0.40f, 0.20f}};

static inline float f3Min(float a, float b) { return a < b ? a : b; }
static inline float f3Max(float a, float b) { return a > b ? a : b; }
static inline float f3Cl(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }

// Mandelbulb de potencia 8 sin senos ni cosenos ( el polinomio ya desarrollado ), devuelve la distancia estimada
static float f3Bulbo(float px, float py, float pz, float *trap)
{
  float wx = px, wy = py, wz = pz;
  float m = wx * wx + wy * wy + wz * wz;
  float dz = 1.0f, tr = m;
  for (int i = 0; i < 4; i++)
  {
    dz = 8.0f * m * m * m * sqrtf(m) * dz + 1.0f;
    float x = wx, y = wy, z = wz;
    float x2 = x * x, y2 = y * y, z2 = z * z;
    float x4 = x2 * x2, y4 = y2 * y2, z4 = z2 * z2;
    float k3 = x2 + z2;
    float k2 = 1.0f / sqrtf(k3 * k3 * k3 * k3 * k3 * k3 * k3);
    float k1 = x4 + y4 + z4 - 6.0f * y2 * z2 - 6.0f * x2 * y2 + 2.0f * z2 * x2;
    float k4 = x2 - y2 + z2;
    wx = px + 64.0f * x * y * z * (x2 - z2) * k4 * (x4 - 6.0f * x2 * z2 + z4) * k1 * k2;
    wy = py - 16.0f * y2 * k3 * k4 * k4 + k1 * k1;
    wz = pz - 8.0f * y * k4 * (x4 * x4 - 28.0f * x4 * x2 * z2 + 70.0f * x4 * z4 - 28.0f * x2 * z2 * z4 + z4 * z4) * k1 * k2;
    m = wx * wx + wy * wy + wz * wz;
    if (m < tr)
      tr = m;
    if (m > 256.0f)
      break;
  }
  *trap = tr;
  return 0.25f * logf(m) * sqrtf(m) / dz;
}

static float f3Menger(float px, float py, float pz, float *trap)
{
  float ax = fabsf(px) - 1.0f, ay = fabsf(py) - 1.0f, az = fabsf(pz) - 1.0f;
  float ox = f3Max(ax, 0.0f), oy = f3Max(ay, 0.0f), oz = f3Max(az, 0.0f);
  float d = sqrtf(ox * ox + oy * oy + oz * oz) + f3Min(f3Max(ax, f3Max(ay, az)), 0.0f);
  float s = 1.0f, tr = 1e9f;
  for (int i = 0; i < 4; i++)
  {
    float qx = px * s, qy = py * s, qz = pz * s;
    qx = qx - 2.0f * floorf(qx * 0.5f) - 1.0f;
    qy = qy - 2.0f * floorf(qy * 0.5f) - 1.0f;
    qz = qz - 2.0f * floorf(qz * 0.5f) - 1.0f;
    s *= 3.0f;
    float rx = fabsf(1.0f - 3.0f * fabsf(qx)), ry = fabsf(1.0f - 3.0f * fabsf(qy)), rz = fabsf(1.0f - 3.0f * fabsf(qz));
    float da = f3Max(rx, ry), db = f3Max(ry, rz), dc = f3Max(rz, rx);
    float c = (f3Min(da, f3Min(db, dc)) - 1.0f) / s;
    if (c > d)
      d = c;
    float q2 = qx * qx + qy * qy + qz * qz;
    if (q2 < tr)
      tr = q2;
  }
  *trap = tr;
  return d;
}

static inline float f3DE(int esc, float x, float y, float z, float *trap)
{
  return esc == 0 ? f3Bulbo(x, y, z, trap) : f3Menger(x, y, z, trap);
}

static void f3Pal(float t, int p, float *r, float *g, float *b)
{
  const float DOSPI = 6.2831853f;
  *r = 0.5f + 0.5f * cosf(DOSPI * (t + F3_PO[p][0]));
  *g = 0.5f + 0.5f * cosf(DOSPI * (t + F3_PO[p][1]));
  *b = 0.5f + 0.5f * cosf(DOSPI * (t + F3_PO[p][2]));
}

static inline uint16_t f3Rgb(float r, float g, float b)
{
  r = f3Cl(r, 0.0f, 1.0f);
  g = f3Cl(g, 0.0f, 1.0f);
  b = f3Cl(b, 0.0f, 1.0f);
  return ((int)(r * 31.0f) << 11) | ((int)(g * 63.0f) << 5) | (int)(b * 31.0f);
}

// pone la cámara en órbita y deja calculada su base y la luz ( que viaja con la cámara )
static void f3Camara()
{
  F3Mem &m = *f3M;
  const float R = F3_RCAM[F3_ESC[m.vista]];
  float ce = cosf(m.elev);
  m.ox = R * ce * sinf(m.ang);
  m.oy = R * sinf(m.elev);
  m.oz = R * ce * cosf(m.ang);
  float l = 1.0f / sqrtf(m.ox * m.ox + m.oy * m.oy + m.oz * m.oz);
  m.fx = -m.ox * l;
  m.fy = -m.oy * l;
  m.fz = -m.oz * l;
  l = 1.0f / sqrtf(m.fx * m.fx + m.fz * m.fz);
  m.rx = -m.fz * l;
  m.ry = 0.0f;
  m.rz = m.fx * l;
  m.ux = m.ry * m.fz - m.rz * m.fy;
  m.uy = m.rz * m.fx - m.rx * m.fz;
  m.uz = m.rx * m.fy - m.ry * m.fx;
  float lx = -0.5f * m.rx + 0.8f * m.ux - 0.6f * m.fx;
  float ly = -0.5f * m.ry + 0.8f * m.uy - 0.6f * m.fy;
  float lz = -0.5f * m.rz + 0.8f * m.uz - 0.6f * m.fz;
  l = 1.0f / sqrtf(lx * lx + ly * ly + lz * lz);
  m.lx = lx * l;
  m.ly = ly * l;
  m.lz = lz * l;
}

// una fila entera: traza los rayos, la deja en linea[] y la manda dos veces a la pantalla ( cada punto es 2x2 )
static void f3Fila(int j)
{
  F3Mem &m = *f3M;
  const int esc = F3_ESC[m.vista], pal = F3_PAL[m.vista];
  const float rb2 = F3_RBOL[esc] * F3_RBOL[esc];
  const float c0 = m.ox * m.ox + m.oy * m.oy + m.oz * m.oz - rb2;
  const float sy = -((j + 0.5f) / F3_H * 2.0f - 1.0f) * 0.5f;
  const float foc = 1.7f;
  uint32_t pasos = 0;
  uint16_t *l = m.linea;
  for (int i = 0; i < F3_W; i++)
  {
    float sx = ((i + 0.5f) / F3_W * 2.0f - 1.0f) * 1.3333f;
    float dx = m.fx * foc + m.rx * sx + m.ux * sy;
    float dy = m.fy * foc + m.ry * sx + m.uy * sy;
    float dz = m.fz * foc + m.rz * sx + m.uz * sy;
    float il = 1.0f / sqrtf(dx * dx + dy * dy + dz * dz);
    dx *= il;
    dy *= il;
    dz *= il;
    float fondo = 0.5f + 0.5f * dy;
    float r = 0.02f + 0.05f * fondo, g = 0.02f, b = 0.06f + 0.10f * fondo;
    float bq = m.ox * dx + m.oy * dy + m.oz * dz;
    float h = bq * bq - c0;
    if (h > 0.0f)
    {
      h = sqrtf(h);
      float t = -bq - h, tmax = -bq + h;
      if (t < 0.0f)
        t = 0.0f;
      float minD = 1e9f, trap = 0.0f, px = 0.0f, py = 0.0f, pz = 0.0f;
      int n, hit = 0;
      for (n = 0; n < F3_MAXPASOS; n++)
      {
        px = m.ox + dx * t;
        py = m.oy + dy * t;
        pz = m.oz + dz * t;
        float d = f3DE(esc, px, py, pz, &trap);
        if (d < 0.0012f * t)
        {
          hit = 1;
          break;
        }
        if (d < minD)
          minD = d;
        t += d;
        if (t > tmax)
          break;
      }
      pasos += n + 1;
      if (hit)
      {
        // la normal sale de cuatro preguntas alrededor del punto ( tetraedro )
        static const float K[4][3] = {{1, -1, -1}, {-1, -1, 1}, {-1, 1, -1}, {1, 1, 1}};
        float e = 0.002f * t + 0.0004f, tt, nx = 0.0f, ny = 0.0f, nz = 0.0f;
        for (int q = 0; q < 4; q++)
        {
          float dd = f3DE(esc, px + K[q][0] * e, py + K[q][1] * e, pz + K[q][2] * e, &tt);
          nx += K[q][0] * dd;
          ny += K[q][1] * dd;
          nz += K[q][2] * dd;
        }
        pasos += 4;
        float nl = 1.0f / (sqrtf(nx * nx + ny * ny + nz * nz) + 1e-9f);
        nx *= nl;
        ny *= nl;
        nz *= nl;
        float nd = nx * m.lx + ny * m.ly + nz * m.lz;
        float dif = f3Max(nd, 0.0f);
        float ao = 1.0f - (float)n / F3_MAXPASOS;
        ao *= ao;
        float luz = (0.35f + 0.25f * ny) * ao + 0.9f * dif * (0.4f + 0.6f * ao);
        float sp = f3Max(2.0f * nd * (nx * dx + ny * dy + nz * dz) - (dx * m.lx + dy * m.ly + dz * m.lz), 0.0f);
        sp *= sp;
        sp *= sp;
        sp *= sp;
        float tc = esc == 1 ? 0.52f + 0.22f * ny + 0.12f * nx + 0.04f * t : sqrtf(trap) * 0.9f + 0.15f * t;
        float cr, cg, cb;
        f3Pal(tc, pal, &cr, &cg, &cb);
        float brillo = 0.35f * sp * ao;
        r = cr * luz + brillo;
        g = cg * luz + brillo;
        b = cb * luz + brillo;
      }
      else
      {
        // el rayo se ha ido, pero si ha pasado cerca del fractal se lleva un poco de neón
        float glow = expf(-minD * 14.0f) * 0.9f, gr, gg, gb;
        f3Pal(0.1f, pal, &gr, &gg, &gb);
        r += gr * glow;
        g += gg * glow;
        b += gb * glow;
      }
    }
    uint16_t c = f3Rgb(r, g, b);
    l[0] = c;
    l[1] = c;
    l += 2;
  }
  m.pasos += pasos;
  tft.startWrite();
  tft.setAddrWindow(0, F3_Y0 + j * 2, F3_W * 2, 2);
  tft.pushColors(m.linea, F3_W * 2, true);
  tft.pushColors(m.linea, F3_W * 2, true);
  tft.endWrite();
}

static void f3Init()
{
  F3Mem &m = *f3M;
  memset(m.linea, 0, sizeof(m.linea));
  m.vista = esp_random() % 4;
  m.ang = (esp_random() % 628) / 100.0f;
  m.elev = 0.3f;
  m.fila = 0;
  m.fotograma = 0;
  m.pasos = m.pasosPrev = m.vel = m.tSeg = m.ledOff = 0;
  m.nuevo = 1;
  m.tVel[0] = m.tIt[0] = 0;
  strcpy(m.tNom, F3_NOM[m.vista]);
  m.tVista = millis();
  f3Camara();
}

// destello de los LEDs, los pines son activos en LOW
static void f3Led(uint8_t vista, bool todos)
{
  static const uint8_t RGB[4][3] = {{1, 0, 1}, {0, 1, 1}, {1, 1, 0}, {0, 1, 0}};
  digitalWrite(LED_PIN, (todos || RGB[vista][0]) ? LOW : HIGH);
  digitalWrite(LED_PIN_G, (todos || RGB[vista][1]) ? LOW : HIGH);
  digitalWrite(LED_PIN_B, (todos || RGB[vista][2]) ? LOW : HIGH);
  f3M->ledOff = millis() + (todos ? 220 : 60);
}

// avanza la cámara cuando se acaba un fotograma y cambia de vista si ya toca
static void f3Siguiente()
{
  F3Mem &m = *f3M;
  m.fila = 0;
  m.fotograma++;
  m.ang += 0.045f;
  m.elev = 0.12f + 0.32f * sinf(m.fotograma * 0.037f);
  if (millis() - m.tVista >= F3_VISTA_MS)
  {
    m.vista = (m.vista + 1) % 4;
    m.tVista = millis();
    m.nuevo = 1;
    strcpy(m.tNom, F3_NOM[m.vista]);
    Serial.printf("M8AX - Fractal 3D: %s\n", m.tNom);
    f3Led(m.vista, true);
  }
  else
    f3Led(m.vista, false);
  f3Camara();
}

// los tres textos de abajo, solo se repintan si cambian
static void f3Textos(bool forzar)
{
  F3Mem &m = *f3M;
  char vel[20], it[20];
  snprintf(vel, sizeof(vel), "%lu K/s", (unsigned long)m.vel);
  snprintf(it, sizeof(it), "%lu.%02lu M", (unsigned long)(m.pasos / 1000000UL), (unsigned long)((m.pasos / 10000UL) % 100UL));
  bool a = forzar || m.nuevo, b = forzar || strcmp(vel, m.tVel) != 0, c = forzar || strcmp(it, m.tIt) != 0;
  if (!a && !b && !c)
    return;
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  if (a)
  {
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.setTextPadding(110);
    tft.setTextDatum(TL_DATUM);
    tft.drawString(m.tNom, 4, 151);
    m.nuevo = 0;
  }
  if (b)
  {
    tft.setTextColor(TFT_CYAN, TFT_BLACK);
    tft.setTextPadding(84);
    tft.setTextDatum(TC_DATUM);
    tft.drawString(vel, 160, 151);
    strcpy(m.tVel, vel);
  }
  if (c)
  {
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.setTextPadding(110);
    tft.setTextDatum(TR_DATUM);
    tft.drawString(it, 316, 151);
    strcpy(m.tIt, it);
  }
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}
// <<< FRACTAL 3D MOTOR

void esp32_2432S028R_Fractal3DScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!f3M)
  {
    liberaPantallasMem();
    f3M = (F3Mem *)malloc(sizeof(F3Mem));
    if (!f3M)
    {
      Serial.println("M8AX - Fractal 3D: No Hay RAM Libre");
      delay(1000);
      return;
    }
    f3Init();
    redraw = true;
  }
  const int f3MiPantalla = currentDisplayDriver->current_cyclic_screen;
  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    f3Textos(true);
  }
  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;

  char horaStr[9] = "";
  char lastHora[9] = "";
  char hashStr[16];
  char lastHash[16] = "";

  unsigned long start = millis();
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  pongLeds(false);
  f3M->ledOff = 0;

  while (millis() - start < F3_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil (misma lógica que el Pong) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }
    if (f3M->ledOff && m8axPlazoVencido(now, f3M->ledOff))
    {
      pongLeds(false);
      f3M->ledOff = 0;
    }

    // ---- A trazar rayos, una fila por vuelta ----
    f3Fila(f3M->fila);
    f3M->fila++;
    if (f3M->fila >= F3_H)
      f3Siguiente();
    if (now - f3M->tSeg >= 1000)
    {
      f3M->vel = (f3M->pasos - f3M->pasosPrev) / 1000UL;
      f3M->pasosPrev = f3M->pasos;
      f3M->tSeg = now;
      f3Textos(false);
    }

    // ---- Hora (izquierda) y hashrate (derecha), arriba como en las demás ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
      uint32_t epoch = (uint32_t)timeClient.getEpochTime();
      struct tm ti_buf;
      m8axGmtime((uint32_t)epoch, &ti_buf);
      struct tm *ti = &ti_buf;
      snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d", ti->tm_hour, ti->tm_min, ti->tm_sec);
      if (strcmp(horaStr, lastHora) != 0 || strcmp(hashStr, lastHash) != 0)
      {
        pongDrawHud(hashStr, horaStr);
        strcpy(lastHora, horaStr);
        strcpy(lastHash, hashStr);
      }
    }
    webAtender();
    delay(1);
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  if (currentDisplayDriver->current_cyclic_screen != f3MiPantalla)
  {
    free(f3M);
    f3M = NULL;
  }

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/********************************************************************************************
 *  PANTALLA ESTACION METEOROLOGICA - El tiempo de donde esta el minero + todo el hashrate
 *
 *  La localidad se saca sola de la IP publica (ip-api.com, sin clave) y el tiempo de
 *  Open-Meteo (https://open-meteo.com, gratis y sin clave). Se pide cada 10 minutos y la
 *  localizacion cada 6 horas, asi que si mueves el minero de sitio se entera solo.
 *
 *  Izquierda: icono dibujado con formas ( sol, luna, nubes, lluvia, nieve, tormenta, niebla ),
 *  temperatura, estado del cielo, sensacion, presion, punto de rocio, nubes, viento y rachas
 *  con direccion, lluvia y probabilidad, UV maximo, salida y puesta del sol y prevision de
 *  hoy y de los 2 dias siguientes ( max / min / prob. de lluvia ). Abajo a la izquierda va la luna
 *  con el mismo dibujo que las otras pantallas ( dibujarPorcentajeLunar ), su fase y el porcentaje
 *  iluminado con 3 decimales. La luna se calcula en local, funciona aunque no haya internet.
 *  La salida y la puesta del sol van en la cabecera, entre la localidad y la hora.
 *
 *  Derecha: hashrate actual en grande ( verde > 900, amarillo > 0, rojo = 0 ), maximo, minimo,
 *  media de los ultimos minutos, shares, bloques validos, mejor dificultad, total de KH,
 *  plantillas, temperatura de la CPU, tiempo minando y una grafica con el hashrate de los
 *  ultimos 10 minutos ( se sigue rellenando aunque estes en otra pantalla ).
 *
 *  Abajo se mantiene la barra de precios de criptos como en el resto de pantallas normales.
 *
 *  LEDs: igual que en la pantalla del minero ( manejandoLeds ), con todo su comportamiento:
 *  hashrate, noche, fin de semana, bloque minado y 10 de marzo.
 *
 *  RAM: nada de sprites. Se pinta directo con tft y solo se repinta cada linea si cambia su
 *  texto. Estado fijo total unos 450 bytes. La peticion HTTPS solo se lanza si hay memoria
 *  contigua suficiente ( WX_HEAP_MIN ) y todo lo temporal se libera al terminar.
 *
 *  Ajustes: WX_REFRESCO_MS, WX_GEO_REFRESCO_MS y, si la IP te sitúa mal ( pasa con algunos
 *  operadores ), WX_LAT_FIJA / WX_LON_FIJA / WX_CIUDAD_FIJA para fijar la localidad a mano.
 ********************************************************************************************/

#define WX_REFRESCO_MS 600000UL       // tiempo cada 10 minutos
#define WX_REINTENTO_MS 60000UL       // si falla, reintenta al minuto
#define WX_GEO_REFRESCO_MS 21600000UL // localidad cada 6 horas
#define WX_HEAP_MIN 36000             // bytes contiguos minimos para lanzar la peticion HTTPS
#define WX_HN 77                      // muestras de la grafica ( 2 px cada una )
#define WX_HIST_SEG 8                 // segundos entre muestras ( 77 x 8 s = unos 10 min )
#define WX_LAT_FIJA 999.0f            // 999 = automatico por IP. Pon tu latitud para fijarla
#define WX_LON_FIJA 999.0f
#define WX_CIUDAD_FIJA ""

struct WxDia
{
  int8_t tmax, tmin;
  uint8_t pp, code;
};

struct WxDatos
{
  bool ok;
  bool dia;
  uint8_t hum, nubes, code;
  int16_t wdir;
  float t, sens, pres, viento, racha, lluvia, uv;
  char sale[6], pone[6];
  WxDia d[3];
  unsigned long tFetch;
};

static WxDatos wxd = {};
static float wxLat = 0, wxLon = 0;
static char wxCiudad[24] = "";
static bool wxGeoOk = false, wxFalloUlt = false, wxPintadoOk = false, wxForce = false;
static unsigned long wxTGeo = 0, wxTIntento = 0;
static uint16_t wxHist[WX_HN]; // KH/s x 10
static uint8_t wxHead = 0, wxCount = 0;
static uint16_t wxSeq = 0, wxSeqPint = 0xFFFF;
static uint32_t wxHsh[32];
static char wxLunaTxt[12] = "";
static uint8_t wxIconKey = 255;

// Se llama cada segundo desde analiCadaSegundo(), asi la grafica se llena en cualquier pantalla
void wxHistMuestrea(void)
{
  static unsigned long ult = 0;
  unsigned long ahora = millis();
  if (ahora - ult < WX_HIST_SEG * 1000UL)
    return;
  ult = ahora;
  float h = mineria.currentHashRate.toFloat() * 10.0f;
  if (h < 0)
    h = 0;
  if (h > 65535)
    h = 65535;
  wxHist[wxHead] = (uint16_t)h;
  wxHead = (wxHead + 1) % WX_HN;
  if (wxCount < WX_HN)
    wxCount++;
  wxSeq++;
}

static void wxStats(uint16_t &lo, uint16_t &hi, float &avg)
{
  lo = 65535;
  hi = 0;
  uint32_t s = 0;
  for (uint8_t i = 0; i < wxCount; i++)
  {
    uint16_t v = wxHist[(wxHead + WX_HN - wxCount + i) % WX_HN];
    if (v < lo)
      lo = v;
    if (v > hi)
      hi = v;
    s += v;
  }
  if (wxCount)
    avg = s / (10.0f * wxCount);
  else
  {
    lo = 0;
    avg = 0;
  }
}

// UTF-8 a ASCII ( la fuente de la pantalla no tiene acentos )
static void wxAscii(char *dst, size_t n, const char *src)
{
  static const char up[] = "AAAAAAACEEEEIIIIDNOOOOOxOUUUUYTs";
  static const char lo[] = "aaaaaaaceeeeiiiidnooooo/ouuuuyty";
  size_t k = 0;
  for (size_t i = 0; src[i] && k < n - 1; i++)
  {
    uint8_t c = (uint8_t)src[i];
    if (c == 0xC3 && src[i + 1])
    {
      uint8_t d = (uint8_t)src[++i];
      c = (d >= 0x80 && d <= 0x9F) ? up[d - 0x80] : ((d >= 0xA0 && d <= 0xBF) ? lo[d - 0xA0] : '?');
    }
    else if (c >= 0x80)
      continue;
    dst[k++] = (char)toupper(c);
  }
  dst[k] = 0;
}

static bool wxGeo()
{
  if (WX_LAT_FIJA < 900.0f)
  {
    wxLat = WX_LAT_FIJA;
    wxLon = WX_LON_FIJA;
    wxAscii(wxCiudad, sizeof(wxCiudad), WX_CIUDAD_FIJA);
    wxGeoOk = true;
    wxTGeo = millis();
    return true;
  }
  bool ok = false;
  HTTPClient http;
  http.setConnectTimeout(5000);
  http.setTimeout(5000);
  http.begin("http://ip-api.com/json/?fields=status,city,lat,lon&lang=es"); // sin IP = la del que pregunta
  int code = http.GET();
  if (code == HTTP_CODE_OK)
  {
    StaticJsonDocument<384> doc;
    DeserializationError e = deserializeJson(doc, http.getString());
    if (!e && strcmp(doc["status"] | "", "success") == 0 && !doc["lat"].isNull() && !doc["lon"].isNull())
    {
      wxLat = doc["lat"].as<float>();
      wxLon = doc["lon"].as<float>();
      wxAscii(wxCiudad, sizeof(wxCiudad), doc["city"] | "");
      wxGeoOk = true;
      wxTGeo = millis();
      ok = true;
      Serial.printf("M8AX - Tiempo: Localidad %s ( %.3f, %.3f )\n", wxCiudad, wxLat, wxLon);
    }
  }
  else
    Serial.printf("M8AX - Tiempo: Error Geolocalizacion HTTP %d\n", code);
  http.end();
  return ok;
}

static int wxGet(const char *url, bool seguro, String &body)
{
  int code = -1;
  if (seguro)
  {
    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient http;
    http.setConnectTimeout(6000);
    http.setTimeout(6000);
    if (!http.begin(client, url))
      return -1;
    code = http.GET();
    if (code == HTTP_CODE_OK)
      body = http.getString();
    http.end();
  }
  else
  {
    WiFiClient client;
    HTTPClient http;
    http.setConnectTimeout(6000);
    http.setTimeout(6000);
    if (!http.begin(client, url))
      return -1;
    code = http.GET();
    if (code == HTTP_CODE_OK)
      body = http.getString();
    http.end();
  }
  return code;
}

static bool wxFetch()
{
  String body;
  bool obtenido = false;
  char url[480];

  for (uint8_t intento = 0; intento < 2 && !obtenido; intento++)
  {
    bool seguro = (intento == 1);
    if (seguro && ESP.getMaxAllocHeap() < WX_HEAP_MIN)
    {
      Serial.printf("M8AX - Tiempo: Poca RAM Contigua ( %u ) Para HTTPS\n", (unsigned)ESP.getMaxAllocHeap());
      break;
    }
    snprintf(url, sizeof(url),
             "%s://api.open-meteo.com/v1/forecast?latitude=%.4f&longitude=%.4f"
             "&current=temperature_2m,relative_humidity_2m,apparent_temperature,is_day,precipitation,"
             "weather_code,cloud_cover,surface_pressure,wind_speed_10m,wind_direction_10m,wind_gusts_10m"
             "&daily=weather_code,temperature_2m_max,temperature_2m_min,precipitation_probability_max,"
             "uv_index_max,sunrise,sunset&timezone=auto&forecast_days=3",
             seguro ? "https" : "http", wxLat, wxLon);
    body = "";
    int code = wxGet(url, seguro, body);
    if (code == HTTP_CODE_OK && body.length() > 50)
      obtenido = true;
    else
      Serial.printf("M8AX - Tiempo: Error Open-Meteo %s HTTP %d\n", seguro ? "HTTPS" : "HTTP", code);
  }
  if (!obtenido)
    return false;

  StaticJsonDocument<96> filtro;
  filtro["current"] = true;
  filtro["daily"] = true;
  DynamicJsonDocument doc(2560);
  DeserializationError e = deserializeJson(doc, body, DeserializationOption::Filter(filtro));
  body = "";
  if (e)
  {
    Serial.printf("M8AX - Tiempo: Error Al Parsear JSON ( %s )\n", e.c_str());
    return false;
  }
  JsonObject c = doc["current"];
  JsonObject d = doc["daily"];
  if (c.isNull() || d.isNull())
    return false;
  wxd.t = c["temperature_2m"] | 0.0f;
  wxd.sens = c["apparent_temperature"] | 0.0f;
  wxd.hum = c["relative_humidity_2m"] | 0;
  wxd.dia = (c["is_day"] | 1) != 0;
  wxd.lluvia = c["precipitation"] | 0.0f;
  wxd.code = c["weather_code"] | 0;
  wxd.nubes = c["cloud_cover"] | 0;
  wxd.pres = c["surface_pressure"] | 0.0f;
  wxd.viento = c["wind_speed_10m"] | 0.0f;
  wxd.wdir = c["wind_direction_10m"] | 0;
  wxd.racha = c["wind_gusts_10m"] | 0.0f;
  wxd.uv = d["uv_index_max"][0] | 0.0f;
  for (int i = 0; i < 3; i++)
  {
    wxd.d[i].code = d["weather_code"][i] | 0;
    wxd.d[i].tmax = (int8_t)lroundf(d["temperature_2m_max"][i] | 0.0f);
    wxd.d[i].tmin = (int8_t)lroundf(d["temperature_2m_min"][i] | 0.0f);
    wxd.d[i].pp = d["precipitation_probability_max"][i] | 0;
  }
  const char *sr = d["sunrise"][0] | "";
  const char *ss = d["sunset"][0] | "";
  strlcpy(wxd.sale, strlen(sr) >= 16 ? sr + 11 : "--:--", sizeof(wxd.sale));
  strlcpy(wxd.pone, strlen(ss) >= 16 ? ss + 11 : "--:--", sizeof(wxd.pone));
  wxd.ok = true;
  wxd.tFetch = millis();
  Serial.printf("M8AX - Tiempo: %s %.1fC Hum %d%% Viento %.0f km/h Pres %.0f hPa\n", wxCiudad, wxd.t, wxd.hum, wxd.viento, wxd.pres);
  return true;
}

static uint8_t wxKind(uint8_t c)
{
  if (c == 0)
    return 0; // despejado
  if (c <= 2)
    return 1; // poco nuboso
  if (c == 3)
    return 2; // nublado
  if (c == 45 || c == 48)
    return 3; // niebla
  if ((c >= 51 && c <= 67) || (c >= 80 && c <= 82))
    return 4; // lluvia
  if ((c >= 71 && c <= 77) || c == 85 || c == 86)
    return 5; // nieve
  if (c >= 95)
    return 6; // tormenta
  return 2;
}

static const char *wxTxt(uint8_t c)
{
  switch (c)
  {
  case 0:
    return "DESPEJADO";
  case 1:
    return "POCO NUBOSO";
  case 2:
    return "PARC. NUBOSO";
  case 3:
    return "NUBLADO";
  case 45:
  case 48:
    return "NIEBLA";
  case 51:
  case 53:
  case 55:
    return "LLOVIZNA";
  case 56:
  case 57:
    return "LLOV. HELADA";
  case 61:
    return "LLUVIA DEBIL";
  case 63:
    return "LLUVIA";
  case 65:
    return "LLUVIA FUERTE";
  case 66:
  case 67:
    return "LLUVIA HELADA";
  case 71:
    return "NIEVE DEBIL";
  case 73:
    return "NIEVE";
  case 75:
    return "NIEVE FUERTE";
  case 77:
    return "GRANIZO FINO";
  case 80:
    return "CHUBASCOS";
  case 81:
  case 82:
    return "CHUBASC FUERT";
  case 85:
  case 86:
    return "CHUBASC NIEVE";
  case 95:
    return "TORMENTA";
  case 96:
  case 99:
    return "TORM+GRANIZO";
  }
  return "---";
}

static void wxNube(int x, int y, uint16_t c)
{
  tft.fillCircle(x + 14, y + 30, 8, c);
  tft.fillCircle(x + 25, y + 24, 11, c);
  tft.fillCircle(x + 36, y + 31, 7, c);
  tft.fillRect(x + 14, y + 31, 22, 8, c);
}

static void wxIcono(int x, int y, uint8_t kind, bool dia)
{
  tft.fillRect(x, y, 50, 48, TFT_BLACK);
  switch (kind)
  {
  case 0: // sol o luna
    if (dia)
    {
      tft.fillCircle(x + 24, y + 24, 10, TFT_YELLOW);
      for (int k = 0; k < 8; k++)
      {
        float a = k * 0.785398f;
        tft.drawLine(x + 24 + (int)(15 * cosf(a)), y + 24 + (int)(15 * sinf(a)),
                     x + 24 + (int)(21 * cosf(a)), y + 24 + (int)(21 * sinf(a)), TFT_YELLOW);
      }
    }
    else
    {
      tft.fillCircle(x + 24, y + 24, 13, TFT_LIGHTGREY);
      tft.fillCircle(x + 31, y + 18, 11, TFT_BLACK);
    }
    break;
  case 1: // sol/luna con nube
    if (dia)
      tft.fillCircle(x + 17, y + 15, 9, TFT_YELLOW);
    else
    {
      tft.fillCircle(x + 17, y + 15, 9, TFT_LIGHTGREY);
      tft.fillCircle(x + 22, y + 11, 8, TFT_BLACK);
    }
    wxNube(x + 4, y + 8, TFT_WHITE);
    break;
  case 2: // nublado
    wxNube(x, y + 4, TFT_LIGHTGREY);
    break;
  case 3: // niebla
    wxNube(x, y - 4, TFT_LIGHTGREY);
    for (int i = 0; i < 3; i++)
      tft.drawFastHLine(x + 6 + (i % 2) * 4, y + 36 + i * 4, 32, TFT_LIGHTGREY);
    break;
  case 4: // lluvia
    wxNube(x, y - 4, TFT_LIGHTGREY);
    for (int i = 0; i < 3; i++)
      tft.drawLine(x + 15 + i * 10, y + 37, x + 12 + i * 10, y + 46, TFT_CYAN);
    break;
  case 5: // nieve
    wxNube(x, y - 4, TFT_LIGHTGREY);
    for (int i = 0; i < 3; i++)
      tft.fillCircle(x + 14 + i * 10, y + 41 + (i % 2) * 4, 2, TFT_WHITE);
    break;
  default: // tormenta
    wxNube(x, y - 6, TFT_DARKGREY);
    tft.fillTriangle(x + 28, y + 28, x + 19, y + 40, x + 26, y + 40, TFT_YELLOW);
    tft.fillTriangle(x + 26, y + 40, x + 22, y + 47, x + 32, y + 33, TFT_YELLOW);
    break;
  }
}

static uint16_t wxColorT(float t)
{
  if (t < 5)
    return TFT_CYAN;
  if (t < 12)
    return TFT_SKYBLUE;
  if (t < 20)
    return TFT_GREENYELLOW;
  if (t < 28)
    return TFT_YELLOW;
  if (t < 35)
    return TFT_ORANGE;
  return TFT_RED;
}

// Fase de la luna a partir del % iluminado y de si esta creciendo o menguando
static const char *wxFase(double p, bool crece)
{
  if (p < 2.0)
    return "NUEVA";
  if (p >= 98.0)
    return "LLENA";
  if (p >= 45.0 && p <= 55.0)
    return crece ? "CUARTO CREC." : "CUARTO MENG.";
  if (p < 45.0)
    return crece ? "CRECIENTE" : "MENGUANTE";
  return crece ? "GIB.CRECIENTE" : "GIB.MENGUANTE";
}

// Pinta una linea solo si ha cambiado ( hash del texto ), sin parpadeo gracias al padding
static void wxPut(uint8_t i, int x, int y, int w, uint8_t sz, uint16_t col, const char *s, uint8_t datum = TL_DATUM)
{
  uint32_t h = 2166136261u ^ col ^ ((uint32_t)sz << 16);
  for (const char *p = s; *p; p++)
  {
    h ^= (uint8_t)*p;
    h *= 16777619u;
  }
  if (!wxForce && h == wxHsh[i])
    return;
  wxHsh[i] = h;
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(sz);
  tft.setTextColor(col, TFT_BLACK);
  tft.setTextPadding(w);
  tft.setTextDatum(datum);
  tft.drawString(s, x, y);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

void esp32_2432S028R_WeatherScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  if (hasChangedScreen)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    tft.drawFastHLine(0, 17, 320, TFT_DARKGREY);
    tft.drawFastHLine(0, 155, 320, TFT_DARKGREY);
    tft.drawFastVLine(162, 18, 137, TFT_DARKGREY);
    wxForce = true;
    wxPintadoOk = false;
    wxIconKey = 255;
    wxSeqPint = 0xFFFF;
  }
  printPoolData();
  hasChangedScreen = false;

  unsigned long ahora = millis();
  uint32_t epoch = (uint32_t)timeClient.getEpochTime();
  struct tm ti;
  m8axGmtime((uint32_t)epoch, &ti);
  char b[40];

  // Cabecera: localidad, antiguedad del dato y hora
  snprintf(b, sizeof(b), "%.10s", wxGeoOk ? wxCiudad : "BUSCANDO...");
  wxPut(0, 2, 1, 120, 2, TFT_YELLOW, b);
  if (wxd.ok)
    snprintf(b, sizeof(b), "SOL^%s v%s", wxd.sale, wxd.pone);
  else
    snprintf(b, sizeof(b), "SOL^--:-- v--:--");
  wxPut(27, 124, 0, 96, 1, TFT_GOLD, b);
  if ((ti.tm_sec / 5) % 2)
    snprintf(b, sizeof(b), "OPEN-METEO.COM");
  else if (wxd.ok)
    snprintf(b, sizeof(b), "ACT %lum", (ahora - wxd.tFetch) / 60000UL);
  else
    snprintf(b, sizeof(b), "ACT --");
  wxPut(1, 126, 8, 90, 1, TFT_DARKGREY, b);
  snprintf(b, sizeof(b), "%02d:%02d:%02d", ti.tm_hour, ti.tm_min, ti.tm_sec);
  wxPut(2, 318, 1, 96, 2, TFT_WHITE, b, TR_DATUM);

  // Descarga: bloquea 2-4 s cada 10 minutos, se avisa en pantalla
  bool conectado = (WiFi.status() == WL_CONNECTED);
  unsigned long espera = (wxd.ok && !wxFalloUlt) ? WX_REFRESCO_MS : WX_REINTENTO_MS;
  if (conectado && (wxTIntento == 0 || ahora - wxTIntento >= espera))
  {
    wxPut(3, 2, 30, 156, 1, TFT_ORANGE, "ACTUALIZANDO TIEMPO...");
    wxTIntento = ahora;
    if (!wxGeoOk || ahora - wxTGeo >= WX_GEO_REFRESCO_MS)
      wxGeo();
    wxFalloUlt = !(wxGeoOk && wxFetch());
    wxHsh[3] = 0;
    wxPintadoOk = false; // el aviso tapo el icono: se repinta todo el panel del tiempo
  }

  if (!wxd.ok)
  {
    wxPut(3, 2, 30, 156, 1, TFT_ORANGE, conectado ? (wxTIntento ? "SIN DATOS DEL TIEMPO" : "CONECTANDO...") : "SIN WIFI");
  }
  else
  {
    if (!wxPintadoOk)
    {
      tft.fillRect(0, 18, 162, 137, TFT_BLACK);
      wxPintadoOk = true;
      wxForce = true;
      wxIconKey = 255;
    }
    uint8_t key = wxKind(wxd.code) | (wxd.dia ? 0x10 : 0);
    if (key != wxIconKey)
    {
      wxIcono(2, 18, wxKind(wxd.code), wxd.dia);
      wxIconKey = key;
    }
    snprintf(b, sizeof(b), "%.1fC", wxd.t);
    wxPut(4, 52, 22, 108, 3, wxColorT(wxd.t), b);
    snprintf(b, sizeof(b), "HUM %d%%", wxd.hum);
    wxPut(5, 52, 49, 108, 2, TFT_CYAN, b);
    wxPut(6, 2, 66, 156, 2, TFT_YELLOW, wxTxt(wxd.code));

    static const char *rosa[] = {"N", "NE", "E", "SE", "S", "SO", "O", "NO"};
    float tr = wxd.t, hr = wxd.hum > 0 ? wxd.hum : 1;
    float g = logf(hr / 100.0f) + 17.62f * tr / (243.12f + tr);
    float rocio = 243.12f * g / (17.62f - g);
    snprintf(b, sizeof(b), "SENS %.1fC  PRES %.0fhPa", wxd.sens, wxd.pres);
    wxPut(7, 2, 84, 156, 1, TFT_WHITE, b);
    snprintf(b, sizeof(b), "ROCIO %.1fC  NUBES %d%%", rocio, wxd.nubes);
    wxPut(8, 2, 94, 156, 1, TFT_WHITE, b);
    snprintf(b, sizeof(b), "VIENTO %.0f R%.0f km/h %s", wxd.viento, wxd.racha, rosa[((int)((wxd.wdir + 22.5f) / 45.0f)) & 7]);
    wxPut(9, 2, 104, 156, 1, TFT_GREENYELLOW, b);
    snprintf(b, sizeof(b), "LLUVIA %.1fmm %d%% UV %.1f", wxd.lluvia, wxd.d[0].pp, wxd.uv);
    wxPut(10, 2, 114, 156, 1, wxd.uv >= 6 ? TFT_ORANGE : TFT_CYAN, b);

    static const char *dias[] = {"DOM", "LUN", "MAR", "MIE", "JUE", "VIE", "SAB"};
    for (int i = 0; i < 3; i++)
    {
      snprintf(b, sizeof(b), "%s %d/%dC LL:%d%%", i == 0 ? "HOY" : dias[(ti.tm_wday + i) % 7], wxd.d[i].tmax, wxd.d[i].tmin, wxd.d[i].pp);
      if (strlen(b) * 6 > 104) // no cabe (negativas o 100 % con 2 digitos): version corta
        snprintf(b, sizeof(b), "%s %d/%d %d%%", i == 0 ? "HOY" : dias[(ti.tm_wday + i) % 7], wxd.d[i].tmax, wxd.d[i].tmin, wxd.d[i].pp);
      wxPut(14 + i, 2 + i * 106, 160, 104, 1, wxd.d[i].pp >= 50 ? TFT_CYAN : TFT_WHITE, b);
    }
  }

  // Luna: calculo local, no necesita internet. Mismo dibujo que en las otras pantallas
  {
    moonData_t luna = m8axFaseLuna(epoch - (uint32_t)(3600L * Settings.Timezone));
    moonData_t luna2 = m8axFaseLuna(epoch - (uint32_t)(3600L * Settings.Timezone) + 3600); // dentro de 1 hora: sirve para saber si crece
    double pl = luna.percentLit * 100.0;
    bool crece = luna2.percentLit > luna.percentLit;
    char pct[12];
    snprintf(pct, sizeof(pct), "%.3f%%", pl);
    if (wxForce || strcmp(pct, wxLunaTxt) != 0)
    {
      strlcpy(wxLunaTxt, pct, sizeof(wxLunaTxt));
      tft.fillRect(0, 124, 33, 30, TFT_BLACK);
      auto ciGuardado = colorIndex;
      colorIndex = 14; // plateado, y se devuelve como estaba
      dibujarPorcentajeLunar(16, 139, 14, pl);
      colorIndex = ciGuardado;
    }
    snprintf(b, sizeof(b), "LUNA %s", wxFase(pl, crece));
    wxPut(28, 36, 125, 124, 1, TFT_SKYBLUE, b);
    wxPut(29, 36, 136, 124, 2, TFT_WHITE, pct);
  }

  // Columna del minero
  float hash = mineria.currentHashRate.toFloat();
  uint16_t chash = hash > 900 ? TFT_GREEN : (hash > 0 ? TFT_YELLOW : TFT_RED);
  snprintf(b, sizeof(b), "%.1f", hash);
  wxPut(17, 166, 20, 102, hash >= 1000 ? 2 : 3, chash, b);
  wxPut(18, 318, 28, 48, 2, TFT_WHITE, "KH/s", TR_DATUM);

  uint16_t lo, hi;
  float avg;
  wxStats(lo, hi, avg);
  char mn[12];
  if (minkh >= 100000.0f) // todavía sin muestra ( valor inicial de minkh )
    strcpy(mn, "--");
  else
    snprintf(mn, sizeof(mn), "%.1f", minkh);
  snprintf(b, sizeof(b), "MAX %.1f  MIN %s", maxkh, mn);
  wxPut(19, 166, 48, 152, 1, TFT_WHITE, b);
  if (wxCount)
    snprintf(b, sizeof(b), "MEDIA %.1f (%dm)", avg, wxCount * WX_HIST_SEG / 60);
  else
    snprintf(b, sizeof(b), "MEDIA --");
  wxPut(20, 166, 58, 152, 1, TFT_WHITE, b);
  snprintf(b, sizeof(b), "SHARES %.8s  VALIDOS %.5s", mineria.completedShares.c_str(), mineria.valids.c_str());
  wxPut(21, 166, 68, 152, 1, TFT_CYAN, b);
  snprintf(b, sizeof(b), "MEJOR DIF %.14s", mineria.bestDiff.c_str());
  wxPut(22, 166, 78, 152, 1, TFT_GOLD, b);
  snprintf(b, sizeof(b), "TOTAL %.14s KH", mineria.totalKHashes.c_str());
  wxPut(23, 166, 88, 152, 1, TFT_WHITE, b);
  snprintf(b, sizeof(b), "PLANT %.6s  CPU %.4sC", mineria.templates.c_str(), mineria.temp.c_str());
  wxPut(24, 166, 98, 152, 1, TFT_ORANGE, b);
  snprintf(b, sizeof(b), "TIEMPO %.16s", mineria.timeMining.c_str());
  wxPut(25, 166, 108, 152, 1, TFT_GREENYELLOW, b);

  // Grafica de los ultimos minutos
  if (wxCount)
    snprintf(b, sizeof(b), "ULT %dm ^%.0f v%.0f", (wxCount * WX_HIST_SEG + 59) / 60, hi / 10.0f, lo / 10.0f);
  else
    snprintf(b, sizeof(b), "RECOGIENDO HASHRATE...");
  wxPut(26, 166, 118, 152, 1, TFT_SKYBLUE, b);
  if (wxForce || wxSeq != wxSeqPint)
  {
    wxSeqPint = wxSeq;
    tft.fillRect(166, 128, 154, 26, TFT_BLACK);
    uint32_t rango = hi > lo ? (uint32_t)(hi - lo) : 1;
    for (uint8_t i = 0; i < wxCount; i++)
    {
      uint16_t v = wxHist[(wxHead + WX_HN - wxCount + i) % WX_HN];
      int h = 2 + (int)(((uint32_t)(v - lo) * 22) / rango);
      int x = 166 + (WX_HN - wxCount + i) * 2;
      uint16_t col = (i == wxCount - 1) ? TFT_WHITE : ((v / 10.0f >= avg) ? TFT_GREEN : TFT_YELLOW);
      tft.fillRect(x, 154 - h, 2, h, col);
    }
  }

  wxForce = false;
  manejandoLeds(hash); // LEDs exactamente igual que en la pantalla del minero
#ifdef DEBUG_MEMORY
  printheap();
#endif
}

/********************************************************************************************
 *  PANTALLA ASTRONOMIA - La Luna tal cual esta ahora mismo + todos sus datos
 *
 *  Izquierda: la luna dibujada pixel a pixel con la fase real ( terminador curvo, borde suave,
 *  mares y oscurecimiento del limbo ) y con la inclinacion que tiene ahora en el cielo del
 *  lugar: la vertical de la pantalla es la vertical del cielo, asi que una creciente tumbada
 *  sale tumbada y en el hemisferio sur sale girada, sin hacer nada especial. Sin lugar
 *  ( wxGeoOk falso ) se dibuja derecha, como en un atlas. Lleva la libracion optica de Meeus
 *  ( cap. 53 ): los mares se desplazan segun el lado de la luna que mira a la tierra ( hasta
 *  unos 7 grados ), y el eje de la luna se orienta con su angulo de posicion exacto. No lleva
 *  la libracion fisica ( menos de 0.05 grados ) ni la diurna ( hasta 1 grado ).
 *  Debajo: nombre de la fase, % iluminado con 3 decimales y edad. Abajo del todo a la derecha
 *  va el hashrate del minero ( mineria.currentHashRate, en KH/s, como en la pantalla del minero ).
 *
 *  Derecha: elongacion, distancia, tamano aparente, paralaje, ascension recta y declinacion,
 *  longitud y latitud ecliptica, altura y azimut ahora, salida / puesta / culminacion de la
 *  luna ( con azimut y altura ), salida y puesta del sol, duracion del dia y los proximos
 *  cuartos, luna nueva y llena con fecha y hora.
 *
 *  Todo se calcula en local con la teoria lunar de Meeus que ya hay arriba ( m8axLunaPos,
 *  m8axSolPos, m8axFaseLunaJDE ), asi que no gasta internet. Solo el lugar sale de la IP
 *  ( wxGeo, el mismo de la pantalla del tiempo, y comparten WX_LAT_FIJA / WX_LON_FIJA ).
 *
 *  RAM: nada de sprites ni malloc. Unos 370 bytes estaticos y una fila de 90 pixeles en la
 *  pila mientras se dibuja la luna. Reutiliza wxPut / wxHsh de la pantalla del tiempo.
 *  Todo se recalcula cada 5 segundos: los valores en vivo, las salidas y puestas de luna y sol,
 *  y las fases. Los tres trabajos pesados ( luna, sol, fases ) se turnan de uno en uno por
 *  vuelta, para no bloquear al minero. Los tiempos estan en AST_CALC_MS, AST_EVENTOS_MS y
 *  AST_FASES_MS. La busqueda del lugar por IP ( internet ) sigue con su propio refresco.
 ********************************************************************************************/

#define AST_R 44
#define AST_CX 55
#define AST_CY 70
#define AST_CALC_MS 5000UL    // valores en vivo y repintado de la luna
#define AST_EVENTOS_MS 5000UL // salidas, puestas y culminacion de luna y sol
#define AST_FASES_MS 5000UL   // proximas fases y edad
#define AST_SINODICO 29.530588853

typedef double (*AstAltFn)(double, double, double, double &, double &);

struct AstRS
{
  uint32_t sale, pone, cul; // epoch UTC, 0 = no ocurre ese dia
  int16_t azS, azP;
  int8_t altC;
};

struct AstDatos
{
  bool ok;
  bool crece;
  float elong, pl, dist, lon, lat, ra, dec, alt, az, edad;
  float rotL, rotS; // giro ( grados, sentido horario, 0 a 360 ) de los mares y del lado iluminado
  float libL, libB; // libracion: longitud y latitud lunares del punto que mira a la tierra
};

static AstDatos ast = {};
static AstRS astL = {}, astS = {};
static uint32_t astDia = 0;
static float astLatC = 0, astLonC = 0;
static uint32_t astFase[4] = {0, 0, 0, 0}; // proximas: 0 nueva, 1 cuarto creciente, 2 llena, 3 cuarto menguante
static uint32_t astNuevaPrev = 0, astFin = 0;
static unsigned long astTCalc = 0, astTGeo = 0;
static unsigned long astTLuna = 0, astTSol = 0, astTFases = 0; // 0 = toca calcular
static char astHashTxt[16] = "";                               // ultimo hashrate pintado

static double astJdeUtc(double utc)
{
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
  return jd + dT / 86400.0;
}

static double astElong(double jde)
{
  double lm, bm, dm, ls, R;
  m8axLunaPos(jde, lm, bm, dm);
  m8axSolPos(jde, ls, R);
  ls -= 0.0056916 / R;
  double d = fmod(lm - ls, 360.0);
  if (d < 0)
    d += 360.0;
  return d;
}

// Instante ( epoch UTC ) en que la elongacion vale "objetivo", partiendo de una estimacion
static uint32_t astFaseT(double t, double objetivo)
{
  for (int i = 0; i < 8; i++)
  {
    double e = astElong(astJdeUtc(t)) - objetivo;
    while (e > 180.0)
      e -= 360.0;
    while (e < -180.0)
      e += 360.0;
    t -= e / 12.1907 * 86400.0;
  }
  return t < 0 ? 0 : (uint32_t)(t + 0.5);
}

static void astCalcFases(uint32_t utc)
{
  const double d = astElong(astJdeUtc((double)utc));
  astFin = 0xFFFFFFFFUL;
  for (int k = 0; k < 4; k++)
  {
    double falta = k * 90.0 - d;
    while (falta <= 0.0)
      falta += 360.0;
    astFase[k] = astFaseT((double)utc + falta / 12.1907 * 86400.0, k * 90.0);
    if (astFase[k] < astFin)
      astFin = astFase[k];
  }
  astNuevaPrev = astFaseT((double)utc - d / 12.1907 * 86400.0, 0.0);
}

static void astEcl2Eq(double lon, double lat, double jde, double &ra, double &dec)
{
  const double T = (jde - 2451545.0) / 36525.0;
  const double eps = (23.439291 - 0.0130042 * T) * DEG_TO_RAD;
  const double l = lon * DEG_TO_RAD, b = lat * DEG_TO_RAD;
  ra = atan2(sin(l) * cos(eps) - tan(b) * sin(eps), cos(l)) / DEG_TO_RAD;
  if (ra < 0)
    ra += 360.0;
  dec = asin(sin(b) * cos(eps) + cos(b) * sin(eps) * sin(l)) / DEG_TO_RAD;
}

// Altura y azimut ( desde el norte, hacia el este ) de un punto ecuatorial. lon positiva al este
static void astAltAz(double utc, double ra, double dec, double la, double lo, double &alt, double &az)
{
  const double jdu = utc / 86400.0 + 2440587.5;
  const double T = (jdu - 2451545.0) / 36525.0;
  double gmst = fmod(280.46061837 + 360.98564736629 * (jdu - 2451545.0) + 0.000387933 * T * T, 360.0);
  if (gmst < 0)
    gmst += 360.0;
  const double H = (gmst + lo - ra) * DEG_TO_RAD;
  const double p = la * DEG_TO_RAD, d = dec * DEG_TO_RAD;
  double sa = sin(p) * sin(d) + cos(p) * cos(d) * cos(H);
  if (sa > 1.0)
    sa = 1.0;
  if (sa < -1.0)
    sa = -1.0;
  alt = asin(sa) / DEG_TO_RAD;
  az = fmod(atan2(sin(H), cos(H) * sin(p) - tan(d) * cos(p)) / DEG_TO_RAD + 180.0, 360.0);
  if (az < 0)
    az += 360.0;
}

// Angulo ( grados, desde la vertical del cielo hacia la derecha ) con que se ve el punto 2 desde el punto 1.
// Cada punto es ( altura, azimut ). Con el sol da la direccion del lado iluminado de la luna
static double astRumbo(double h1, double z1, double h2, double z2)
{
  const double a = h1 * DEG_TO_RAD, b = h2 * DEG_TO_RAD, dz = (z2 - z1) * DEG_TO_RAD;
  return atan2(sin(dz) * cos(b), cos(a) * sin(b) - sin(a) * cos(b) * cos(dz)) / DEG_TO_RAD;
}

static float astNorm360(double a)
{
  a = fmod(a, 360.0);
  if (a < 0)
    a += 360.0;
  return (float)a;
}

// Devuelven altura menos la altura del horizonte aparente: cruza 0 al salir y al ponerse
static double astFnLuna(double utc, double la, double lo, double &alt, double &az)
{
  double jde = astJdeUtc(utc), lon, lat, dist, ra, dec;
  m8axLunaPos(jde, lon, lat, dist);
  astEcl2Eq(lon, lat, jde, ra, dec);
  astAltAz(utc, ra, dec, la, lo, alt, az);
  return alt - (0.7275 * asin(6378.14 / dist) / DEG_TO_RAD - 0.5667);
}

static double astFnSol(double utc, double la, double lo, double &alt, double &az)
{
  double jde = astJdeUtc(utc), ls, R, ra, dec;
  m8axSolPos(jde, ls, R);
  astEcl2Eq(ls, 0.0, jde, ra, dec);
  astAltAz(utc, ra, dec, la, lo, alt, az);
  return alt + 0.8333;
}

static double astRefina(AstAltFn fn, double ta, double tb, double fa, double la, double lo, double &az)
{
  double alt;
  for (int k = 0; k < 7; k++)
  {
    const double tm = 0.5 * (ta + tb);
    const double fm = fn(tm, la, lo, alt, az);
    if ((fm < 0) == (fa < 0))
    {
      ta = tm;
      fa = fm;
    }
    else
      tb = tm;
  }
  const double tm = 0.5 * (ta + tb);
  fn(tm, la, lo, alt, az);
  return tm;
}

// Salida, puesta y culminacion dentro de las 24 h que empiezan en "ini" ( UTC ). Muestrea cada 30 min
static void astEventos(AstAltFn fn, double ini, double la, double lo, AstRS &o, bool conCul)
{
  memset(&o, 0, sizeof(o));
  const double paso = 1800.0;
  double alt, az;
  double f0 = fn(ini, la, lo, alt, az);
  double t0 = ini, aPP = -999.0, aP = alt;
  for (int i = 1; i <= 48; i++)
  {
    const double t1 = ini + i * paso;
    const double f1 = fn(t1, la, lo, alt, az);
    const double aC = alt;
    if (f0 < 0 && f1 >= 0 && !o.sale)
    {
      double a;
      o.sale = (uint32_t)(astRefina(fn, t0, t1, f0, la, lo, a) + 0.5);
      o.azS = (int16_t)lround(a);
    }
    else if (f0 >= 0 && f1 < 0 && !o.pone)
    {
      double a;
      o.pone = (uint32_t)(astRefina(fn, t0, t1, f0, la, lo, a) + 0.5);
      o.azP = (int16_t)lround(a);
    }
    if (conCul && !o.cul && i >= 2 && aP > aPP && aP >= aC)
    {
      const double den = aPP - 2.0 * aP + aC;
      const double off = (den != 0.0) ? 0.5 * (aPP - aC) / den : 0.0;
      o.cul = (uint32_t)(ini + (i - 1) * paso + off * paso + 0.5);
      o.altC = (int8_t)lround(den != 0.0 ? aP - (aC - aPP) * (aC - aPP) / (8.0 * den) : aP);
    }
    aPP = aP;
    aP = aC;
    f0 = f1;
    t0 = t1;
  }
}

// Inicio ( UTC ) del dia local que contiene "epochLocal"
static double astIniDia(uint32_t epochLocal)
{
  return (double)((epochLocal / 86400UL) * 86400UL) - (double)(3600L * Settings.Timezone);
}

static void astCalcLuna(uint32_t epochLocal)
{
  astDia = epochLocal / 86400UL;
  astLatC = wxLat;
  astLonC = wxLon;
  astEventos(astFnLuna, astIniDia(epochLocal), wxLat, wxLon, astL, true);
}

static void astCalcSol(uint32_t epochLocal)
{
  astEventos(astFnSol, astIniDia(epochLocal), wxLat, wxLon, astS, false);
}

// Libracion optica de Meeus ( cap. 53 ): longitud l y latitud b del punto de la luna que mira a la tierra
// ( l positiva al este lunar, b positiva al norte ) y angulo de posicion "pa" del eje de la luna, medido
// desde el norte celeste hacia el este. lon y lat son ecliptica de la luna, ra su ascension recta
static void astLibracion(double jde, double lon, double lat, double ra, double &l, double &b, double &pa)
{
  const double T = (jde - 2451545.0) / 36525.0;
  const double I = 1.54242 * DEG_TO_RAD;
  const double eps = (23.439291 - 0.0130042 * T) * DEG_TO_RAD;
  const double Om = 125.0445479 - 1934.1362891 * T + 0.0020754 * T * T + T * T * T / 467441.0 - T * T * T * T / 60616000.0;
  const double F = fmod(93.2720950 + 483202.0175233 * T - 0.0036539 * T * T - T * T * T / 3526000.0 + T * T * T * T / 863310000.0, 360.0);
  const double W = (lon - Om) * DEG_TO_RAD, be = lat * DEG_TO_RAD;
  const double A = atan2(sin(W) * cos(be) * cos(I) - sin(be) * sin(I), cos(W) * cos(be)) / DEG_TO_RAD;
  l = fmod(A - F + 540.0, 360.0) - 180.0;
  double sb = -sin(W) * cos(be) * sin(I) - sin(be) * cos(I);
  if (sb > 1.0)
    sb = 1.0;
  if (sb < -1.0)
    sb = -1.0;
  b = asin(sb) / DEG_TO_RAD;
  const double V = Om * DEG_TO_RAD;
  const double X = sin(I) * sin(V);
  const double Y = sin(I) * cos(V) * cos(eps) - cos(I) * sin(eps);
  double sp = sqrt(X * X + Y * Y) * cos(ra * DEG_TO_RAD - atan2(X, Y)) / cos(b * DEG_TO_RAD);
  if (sp > 1.0)
    sp = 1.0;
  if (sp < -1.0)
    sp = -1.0;
  pa = asin(sp) / DEG_TO_RAD;
}

static void astCalcVivo(uint32_t utc)
{
  const double jde = astJdeUtc((double)utc);
  const moonData_t m = m8axFaseLunaJDE(jde);
  double lm, bm, dm, ls, R, ra, dec;
  m8axLunaPos(jde, lm, bm, dm);
  m8axSolPos(jde, ls, R);
  ls -= 0.0056916 / R;
  double d = fmod(lm - ls, 360.0);
  if (d < 0)
    d += 360.0;
  astEcl2Eq(lm, bm, jde, ra, dec);
  ast.elong = (float)d;
  ast.pl = (float)(m.percentLit * 100.0);
  ast.crece = d < 180.0;
  ast.dist = (float)dm;
  ast.lon = (float)lm;
  ast.lat = (float)bm;
  ast.ra = (float)ra;
  ast.dec = (float)dec;
  double libl, libb, pa;
  astLibracion(jde, lm, bm, ra, libl, libb, pa);
  ast.libL = (float)libl;
  ast.libB = (float)libb;
  ast.alt = ast.az = 0;
  ast.rotL = ast.rotS = 0;
  if (wxGeoOk)
  {
    double a, z;
    astAltAz((double)utc, ra, dec, wxLat, wxLon, a, z);
    const double aGeo = a;                                      // altura sin paralaje, para orientar el eje lunar
    a -= asin(6378.14 / dm) / DEG_TO_RAD * cos(a * DEG_TO_RAD); // paralaje: altura vista desde tu casa
    ast.alt = (float)a;
    ast.az = (float)z;

    // Inclinacion. Los mares se orientan con el eje de la luna ( angulo de posicion "pa", desde el norte
    // celeste hacia el este ) y el lado iluminado con la direccion al sol. Se miden por separado porque
    // cerca de la llena la direccion al sol da vueltas y los mares no
    double rs, ds, hs, zs, hp, zp;
    astEcl2Eq(ls, 0.0, jde, rs, ds);
    astAltAz((double)utc, rs, ds, wxLat, wxLon, hs, zs);
    const double dd = 0.5 * DEG_TO_RAD, th = pa * DEG_TO_RAD, de = dec * DEG_TO_RAD; // punto a 0.5 grados siguiendo el eje
    const double dpol = asin(sin(de) * cos(dd) + cos(de) * sin(dd) * cos(th));
    const double rpol = ra + atan2(sin(th) * sin(dd) * cos(de), cos(dd) - sin(de) * sin(dpol)) / DEG_TO_RAD;
    astAltAz((double)utc, rpol, dpol / DEG_TO_RAD, wxLat, wxLon, hp, zp);
    ast.rotL = astNorm360(astRumbo(aGeo, z, hp, zp));
    // la imagen base lleva el lado iluminado a la derecha ( crece ) o a la izquierda ( mengua )
    ast.rotS = astNorm360(astRumbo(a, z, hs, zs) - (ast.crece ? 90.0 : -90.0));
  }
  ast.edad = astNuevaPrev ? (float)(((double)utc - (double)astNuevaPrev) / 86400.0) : (float)(d / 360.0 * AST_SINODICO);
  ast.ok = true;
}

static const char *astFaseNombre(float e)
{
  static const char *const n[8] = {"LUNA NUEVA", "CRECIENTE", "CUARTO CRECIENTE", "GIBOSA CRECIENTE",
                                   "LUNA LLENA", "GIBOSA MENGUANTE", "CUARTO MENGUANTE", "MENGUANTE"};
  return n[((int)((e + 22.5f) / 45.0f)) % 8];
}

static void astHM(char *o, size_t n, uint32_t utc)
{
  if (!utc)
  {
    snprintf(o, n, "--:--");
    return;
  }
  struct tm t;
  m8axGmtime(utc + (uint32_t)(3600L * Settings.Timezone), &t);
  snprintf(o, n, "%02d:%02d", t.tm_hour, t.tm_min);
}

static void astFecha(char *o, size_t n, uint32_t utc)
{
  if (!utc)
  {
    snprintf(o, n, "--/-- --:--");
    return;
  }
  struct tm t;
  m8axGmtime(utc + (uint32_t)(3600L * Settings.Timezone), &t);
  snprintf(o, n, "%02d/%02d %02d:%02d", t.tm_mday, t.tm_mon + 1, t.tm_hour, t.tm_min);
}

static const char *astPunto(float az)
{
  static const char *const p[8] = {"N", "NE", "E", "SE", "S", "SO", "O", "NO"};
  return p[((int)((az + 22.5f) / 45.0f)) % 8];
}

// Dibuja la luna con la fraccion iluminada "frac" ( 0 a 1 ). Una fila en la pila, sin sprites.
// rotL gira los mares y rotS el lado iluminado ( grados, sentido horario ). Con 0 y 0 sale como en un atlas.
// libL y libB ( grados ) son la libracion: longitud y latitud del punto de la luna que mira a la tierra
static void astDibujaLuna(float frac, bool crece, float rotL, float rotS, float libL, float libB)
{
  static const int8_t MAR[8][3] = {{-60, -8, 24}, {-30, -48, 20}, {20, -42, 13}, {38, -10, 14}, {70, -24, 8}, {62, 18, 10}, {-22, 40, 14}, {-52, 38, 9}};
  const int R = AST_R;
  const float c = 1.0f - 2.0f * frac; // 1 = nueva, 0 = cuarto, -1 = llena
  const float sL = sinf(rotL * DEG_TO_RAD), cL = cosf(rotL * DEG_TO_RAD);
  const float sS = sinf(rotS * DEG_TO_RAD), cS = cosf(rotS * DEG_TO_RAD);
  // Libracion: cada mar se pasa a longitud y latitud lunares y se vuelve a proyectar mirando desde ( libL, libB )
  float mx[8], my[8];
  const float lL = libL * DEG_TO_RAD, sB = sinf(libB * DEG_TO_RAD), cB = cosf(libB * DEG_TO_RAD);
  for (int k = 0; k < 8; k++)
  {
    const float x0 = MAR[k][0] / 100.0f, y0 = -MAR[k][1] / 100.0f; // y0 positiva hacia el norte
    const float lon = atan2f(x0, sqrtf(fmaxf(0.0f, 1.0f - x0 * x0 - y0 * y0)));
    const float lat = asinf(y0);
    const float cl = cosf(lat), sl = sinf(lat), dl = lon - lL;
    mx[k] = cl * sinf(dl);
    my[k] = -(cB * sl - sB * cl * cosf(dl));
    if (sB * sl + cB * cl * cosf(dl) < 0.0f)
      mx[k] = 9.0f; // detras del borde: no se ve
  }
  uint16_t fila[2 * AST_R + 1];
  tft.startWrite();
  tft.setAddrWindow(AST_CX - R, AST_CY - R, 2 * R + 1, 2 * R + 1);
  for (int dy = -R; dy <= R; dy++)
  {
    for (int dx = -R; dx <= R; dx++)
    {
      uint16_t col = 0;
      const int rr = dx * dx + dy * dy;
      if (rr <= R * R)
      {
        // sistema girado del sol: el eje x apunta al lado iluminado
        const float xs = dx * cS + dy * sS;
        const float ys = dy * cS - dx * sS;
        const float xt = c * sqrtf(fmaxf(0.0f, (float)(R * R) - ys * ys));
        const float s = crece ? (xs - xt) : (-xt - xs);
        float luz = s <= 0.0f ? 0.0f : (s >= 3.0f ? 1.0f : s / 3.0f);
        if (c < -0.99f)
          luz = 1.0f;
        float mar = 0.0f;
        // sistema girado de la luna: el norte lunar queda donde toca en el cielo
        const float nx = (dx * cL + dy * sL) / R, ny = (dy * cL - dx * sL) / R;
        for (int k = 0; k < 8; k++)
        {
          const float ddx = nx - mx[k], ddy = ny - my[k];
          const float rad = MAR[k][2] / 100.0f;
          const float d2 = ddx * ddx + ddy * ddy;
          if (d2 < rad * rad)
          {
            float m = (1.0f - sqrtf(d2) / rad) * 4.0f;
            if (m > 1.0f)
              m = 1.0f;
            if (m > mar)
              mar = m;
          }
        }
        const float g = 238.0f - 45.0f * ((float)rr / (float)(R * R)) - 75.0f * mar;
        col = tft.color565((uint8_t)(g * luz + 14.0f * (1.0f - luz)),
                           (uint8_t)(g * 0.97f * luz + 17.0f * (1.0f - luz)),
                           (uint8_t)(g * 0.88f * luz + 27.0f * (1.0f - luz)));
      }
      fila[dx + R] = col;
    }
    tft.pushColors(fila, 2 * R + 1, true);
  }
  tft.endWrite();
}

// Hashrate del minero abajo del todo a la derecha. Solo se repinta si cambia el texto ( o al entrar en la pantalla )
static void astPintaHash(const char *hr)
{
  char b[16];
  snprintf(b, sizeof(b), "%.9s KH/s", hr);
  if (!wxForce && strcmp(b, astHashTxt) == 0)
    return;
  strcpy(astHashTxt, b);
  tft.fillRect(232, 157, 88, 13, TFT_BLACK);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setCursor(318 - 6 * (int)strlen(b), 159);
  tft.print(b);
}

void esp32_2432S028R_AstroScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  if (hasChangedScreen)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    tft.drawFastHLine(0, 17, 320, TFT_DARKGREY);
    tft.drawFastHLine(0, 155, 320, TFT_DARKGREY);
    tft.drawFastVLine(112, 18, 137, TFT_DARKGREY);
    wxForce = true;
    astTCalc = 0;
    astTLuna = astTSol = astTFases = 0;
  }
  printPoolData();
  hasChangedScreen = false;

  const unsigned long ahora = millis();
  const uint32_t epoch = (uint32_t)timeClient.getEpochTime();
  const uint32_t utc = epoch - (uint32_t)(3600L * Settings.Timezone);
  struct tm ti;
  m8axGmtime(epoch, &ti);
  char b[48], c1[16], c2[16];
  const float hash = mineria.currentHashRate.toFloat();

  snprintf(b, sizeof(b), "%.10s", wxGeoOk ? wxCiudad : "BUSCANDO...");
  wxPut(0, 2, 1, 120, 2, TFT_YELLOW, b);
  wxPut(1, 124, 0, 96, 1, TFT_GOLD, "LUNA ASTRONOMIA");
  if (wxGeoOk)
    snprintf(b, sizeof(b), "%.2f %.2f", wxLat, wxLon);
  else
    snprintf(b, sizeof(b), "SIN LUGAR");
  wxPut(2, 126, 8, 90, 1, TFT_DARKGREY, b);
  snprintf(b, sizeof(b), "%02d:%02d:%02d", ti.tm_hour, ti.tm_min, ti.tm_sec);
  wxPut(3, 318, 1, 96, 2, TFT_WHITE, b, TR_DATUM);

  if (epoch < 1700000000UL) // la hora de internet aun no ha llegado
  {
    wxPut(4, 2, 159, 228, 1, TFT_ORANGE, "ESPERANDO LA HORA DE INTERNET...");
    astPintaHash(mineria.currentHashRate.c_str());
    wxForce = false;
    manejandoLeds(hash);
    return;
  }

  // Un solo trabajo pesado por vuelta, para no bloquear al minero ni a la pantalla
  bool pesado = false;
  if (WiFi.status() == WL_CONNECTED && (!wxGeoOk || ahora - wxTGeo >= WX_GEO_REFRESCO_MS) && (astTGeo == 0 || ahora - astTGeo >= 60000UL))
  {
    astTGeo = ahora ? ahora : 1;
    wxPut(4, 2, 159, 228, 1, TFT_ORANGE, "BUSCANDO LUGAR...");
    wxGeo();
    pesado = true;
  }
  const bool cambioDia = wxGeoOk && (astDia != epoch / 86400UL || fabsf(astLatC - wxLat) > 0.01f || fabsf(astLonC - wxLon) > 0.01f);
  if (!pesado && wxGeoOk && (cambioDia || astTLuna == 0 || ahora - astTLuna >= AST_EVENTOS_MS))
  {
    if (cambioDia)
      astTSol = 0; // cambio el dia o el lugar: el sol se recalcula en la vuelta siguiente
    astCalcLuna(epoch);
    astTLuna = ahora ? ahora : 1;
    pesado = true;
  }
  if (!pesado && wxGeoOk && (astTSol == 0 || ahora - astTSol >= AST_EVENTOS_MS))
  {
    astCalcSol(epoch);
    astTSol = ahora ? ahora : 1;
    pesado = true;
  }
  if (!pesado && (astFase[0] == 0 || utc >= astFin || astTFases == 0 || ahora - astTFases >= AST_FASES_MS))
  {
    if (astFase[0] == 0 || utc >= astFin)
      astTCalc = 0; // paso una fase: la edad cambia, se recalcula lo vivo ya
    astCalcFases(utc);
    astTFases = ahora ? ahora : 1;
    pesado = true;
  }
  bool vivo = false;
  if (!ast.ok || astTCalc == 0 || ahora - astTCalc >= AST_CALC_MS)
  {
    astCalcVivo(utc);
    astTCalc = ahora ? ahora : 1;
    vivo = true;
  }

  // Luna
  // Se repinta en cada recalculo ( cada 5 s ): fase, terminador e inclinacion siguen al cielo sin saltos
  if (wxForce || vivo)
    astDibujaLuna(ast.pl / 100.0f, ast.crece, ast.rotL, ast.rotS, ast.libL, ast.libB);
  wxPut(5, 2, 118, 108, 1, TFT_SKYBLUE, astFaseNombre(ast.elong));
  snprintf(b, sizeof(b), "%.3f%%", ast.pl);
  wxPut(6, 2, 128, 108, 2, TFT_WHITE, b);
  snprintf(b, sizeof(b), "EDAD %.2f DIAS", ast.edad);
  wxPut(7, 2, 146, 108, 1, TFT_ORANGE, b);

  // Datos
  snprintf(b, sizeof(b), "ELONGACION %.2f", ast.elong);
  wxPut(8, 116, 20, 204, 1, TFT_WHITE, b);
  snprintf(b, sizeof(b), "DIST %.0f KM %s", ast.dist, ast.dist < 370000.0f ? "(CERCA)" : (ast.dist > 400000.0f ? "(LEJOS)" : ""));
  wxPut(9, 116, 30, 204, 1, ast.dist < 370000.0f ? TFT_ORANGE : TFT_WHITE, b);
  snprintf(b, sizeof(b), "TAM %.2f'  PARAL %.3f", 2.0 * asin(1737.4 / ast.dist) / DEG_TO_RAD * 60.0, asin(6378.14 / ast.dist) / DEG_TO_RAD);
  wxPut(10, 116, 40, 204, 1, TFT_WHITE, b);
  const int raM = (int)(ast.ra / 15.0f * 60.0f + 0.5f);
  snprintf(b, sizeof(b), "RA %02dh%02dm  DEC %+.2f", (raM / 60) % 24, raM % 60, ast.dec);
  wxPut(11, 116, 50, 204, 1, TFT_WHITE, b);
  snprintf(b, sizeof(b), "ECL LON %.2f LAT %+.2f", ast.lon, ast.lat);
  wxPut(12, 116, 60, 204, 1, TFT_WHITE, b);
  if (wxGeoOk)
    snprintf(b, sizeof(b), "ALT %+.1f  AZ %.0f %s", ast.alt, ast.az, astPunto(ast.az));
  else
    snprintf(b, sizeof(b), "ALT/AZ: SIN LUGAR");
  wxPut(13, 116, 70, 204, 1, ast.alt > 0 && wxGeoOk ? TFT_GREEN : TFT_DARKGREY, b);

  const bool dia = wxGeoOk && astDia == epoch / 86400UL;
  astHM(c1, sizeof(c1), dia ? astL.sale : 0);
  snprintf(b, sizeof(b), "LUNA SALE %s  AZ %03d", c1, dia && astL.sale ? astL.azS : 0);
  if (!(dia && astL.sale))
    snprintf(b, sizeof(b), "LUNA SALE --:--  AZ ---");
  wxPut(14, 116, 80, 204, 1, TFT_YELLOW, b);
  astHM(c1, sizeof(c1), dia ? astL.pone : 0);
  snprintf(b, sizeof(b), "LUNA PONE %s  AZ %03d", c1, dia && astL.pone ? astL.azP : 0);
  if (!(dia && astL.pone))
    snprintf(b, sizeof(b), "LUNA PONE --:--  AZ ---");
  wxPut(15, 116, 90, 204, 1, TFT_ORANGE, b);
  astHM(c1, sizeof(c1), dia ? astL.cul : 0);
  if (dia && astL.cul)
    snprintf(b, sizeof(b), "CULMINA %s  ALT %d", c1, astL.altC);
  else
    snprintf(b, sizeof(b), "CULMINA --:--  ALT --");
  wxPut(16, 116, 100, 204, 1, TFT_CYAN, b);
  astHM(c1, sizeof(c1), dia ? astS.sale : 0);
  astHM(c2, sizeof(c2), dia ? astS.pone : 0);
  snprintf(b, sizeof(b), "SOL SALE %s  PONE %s", c1, c2);
  wxPut(17, 116, 110, 204, 1, TFT_GOLD, b);
  astFecha(c1, sizeof(c1), astFase[0]);
  snprintf(b, sizeof(b), "NUEVA  %s", c1);
  wxPut(18, 116, 120, 204, 1, TFT_SKYBLUE, b);
  astFecha(c1, sizeof(c1), astFase[2]);
  snprintf(b, sizeof(b), "LLENA  %s", c1);
  wxPut(19, 116, 130, 204, 1, TFT_WHITE, b);
  if (dia && astS.sale && astS.pone && astS.pone > astS.sale)
  {
    const uint32_t m = (astS.pone - astS.sale) / 60UL;
    snprintf(b, sizeof(b), "DIA SOLAR %uh%02um", (unsigned)(m / 60), (unsigned)(m % 60));
  }
  else
    snprintf(b, sizeof(b), "DIA SOLAR --");
  wxPut(20, 116, 140, 204, 1, TFT_GREENYELLOW, b);
  astFecha(c1, sizeof(c1), astFase[1]);
  astFecha(c2, sizeof(c2), astFase[3]);
  snprintf(b, sizeof(b), "C.CREC %s  C.MENG %s", c1, c2);
  wxPut(4, 2, 159, 228, 1, TFT_SKYBLUE, b);
  astPintaHash(mineria.currentHashRate.c_str());

  wxForce = false;
  manejandoLeds(hash);
#ifdef DEBUG_MEMORY
  printheap();
#endif
}

/********************************************************************************************
 *  PANTALLA HANOI - Torres de Hanoi con 4 postes que se resuelven solas, en bucle, mientras
 *  el minero sigue
 *
 *  Con 4 postes ya no vale la regla de siempre: para cada tamano hay que calcular donde
 *  partir la torre (Frame-Stewart) y ese calculo se hace de verdad en cada partida. Poste de
 *  salida, de llegada y orden de los auxiliares salen al azar, asi que no se repite nunca el
 *  mismo baile. Empieza con 4 discos y sube de uno en uno hasta 32, luego vuelve a 4.
 *  Con 32 discos son 1281 movimientos (con 3 postes serian mas de 4000 millones).
 *
 *  Cada disco sube, se desliza y baja, y al aterrizar destella el LED con un color distinto.
 *  Arriba la hora y el hashrate, abajo los movimientos y los discos, y mas abajo se mantiene
 *  la barra de precios. Tactil igual que Pong: zona central inferior saca el cartel "No Toques",
 *  esquina superior derecha alterna pantalla y los laterales pasan a la siguiente o a la
 *  anterior.
 *
 *  Memoria: la lista de movimientos ( 1,4 KB ) se pide con malloc al entrar y se libera al salir; el resto es estatico.
 *
 *  Ajustes: HN_MIN_DISCOS y HN_MAX_DISCOS (no pasar de 32, la lista de movimientos esta
 *  hecha para eso), HN_PAUSA_MS (lo que se queda el RESUELTO) y HN_SLICE_MS (cada tanda).
 ********************************************************************************************/

#define HN_MIN_DISCOS 5
#define HN_MAX_DISCOS 32
#define HN_MAX_MOVS 1400
#define HN_SLICE_MS 5000
#define HN_PAUSA_MS 2500
#define HN_BASE_Y 138
#define HN_POSTE_Y 50
#define HN_VUELO_Y 34
#define HN_ALEATORIO (HN_MIN_DISCOS + esp_random() % (HN_MAX_DISCOS - HN_MIN_DISCOS + 1))

struct HanoiState
{
  bool init;
  int n;
  uint8_t peg[4][HN_MAX_DISCOS];
  uint8_t cnt[4];
  uint32_t mov, total;
  uint8_t fase; // 0 elegir, 1 subir, 2 deslizar, 3 bajar, 4 pausa final
  int from, to, disco;
  int x, y;
  int paso, alto;
  unsigned long hasta;
  uint8_t ancho[HN_MAX_DISCOS];
  uint16_t col[HN_MAX_DISCOS];
  uint8_t *lista; // se reserva al entrar en la pantalla y se libera al salir
};
static HanoiState hn = {false};

static const int HN_PX[4] = {40, 120, 200, 280};
static uint16_t hnT[HN_MAX_DISCOS + 1];
static uint8_t hnK[HN_MAX_DISCOS + 1];
static int hnW = 0;

static inline int hnYNivel(int nivel)
{
  return HN_BASE_Y - hn.paso * (nivel + 1) + 1;
}

static uint16_t hnColor(int d, int n)
{
  int h = (d * 360 / n) % 360;
  int s = h / 60, f = (h % 60) * 255 / 60;
  uint8_t r = 0, g = 0, b = 0;
  switch (s)
  {
  case 0:
    r = 255;
    g = f;
    break;
  case 1:
    r = 255 - f;
    g = 255;
    break;
  case 2:
    g = 255;
    b = f;
    break;
  case 3:
    g = 255 - f;
    b = 255;
    break;
  case 4:
    r = f;
    b = 255;
    break;
  default:
    r = 255;
    b = 255 - f;
    break;
  }
  return tft.color565(r, g, b);
}

static void hnDisco(int cx, int y, int d)
{
  tft.fillRoundRect(cx - hn.ancho[d] / 2, y, hn.ancho[d], hn.alto, hn.alto / 3, hn.col[d]);
}

static void hnMov(int a, int b)
{
  if (hnW < HN_MAX_MOVS)
    hn.lista[hnW++] = (a << 2) | b;
}

static void hnH3(int k, int s, int d, int x)
{
  if (k == 0)
    return;
  hnH3(k - 1, s, x, d);
  hnMov(s, d);
  hnH3(k - 1, x, d, s);
}

static void hnH4(int n, int s, int d, int a, int b)
{
  if (n == 0)
    return;
  if (n == 1)
  {
    hnMov(s, d);
    return;
  }
  int k = hnK[n];
  hnH4(n - k, s, a, d, b);
  hnH3(k, s, d, b);
  hnH4(n - k, a, d, s, b);
}

static void hnNueva(int n)
{
  hn.n = n;
  hn.paso = min(10, 80 / n);
  hn.alto = hn.paso - 1;
  for (int d = 0; d < n; d++)
  {
    hn.ancho[d] = 10 + d * 62 / (n - 1);
    hn.col[d] = hnColor(d, n);
  }

  hnT[0] = 0;
  hnT[1] = 1;
  for (int m = 2; m <= n; m++)
  {
    uint32_t mejor = 0xFFFFFFFF;
    for (int k = 1; k < m; k++)
    {
      uint32_t c = 2 * hnT[m - k] + (1UL << k) - 1;
      if (c < mejor)
      {
        mejor = c;
        hnK[m] = k;
      }
    }
    hnT[m] = mejor;
  }

  int s = esp_random() % 4;
  int d = (s + 1 + esp_random() % 3) % 4;
  int ax[2], j = 0;
  for (int p = 0; p < 4; p++)
    if (p != s && p != d)
      ax[j++] = p;
  if (esp_random() & 1)
  {
    int t = ax[0];
    ax[0] = ax[1];
    ax[1] = t;
  }

  hnW = 0;
  hnH4(n, s, d, ax[0], ax[1]);
  hn.total = hnW;

  for (int p = 0; p < 4; p++)
    hn.cnt[p] = 0;
  for (int i = n - 1; i >= 0; i--)
    hn.peg[s][hn.cnt[s]++] = i;
  hn.mov = 0;
  hn.fase = 0;
}

static void hnCampo()
{
  tft.fillRect(0, 0, 320, 170, TFT_BLACK);
  tft.fillRect(4, HN_BASE_Y, 312, 4, TFT_WHITE);
  for (int p = 0; p < 4; p++)
  {
    tft.fillRect(HN_PX[p] - 2, HN_POSTE_Y, 4, HN_BASE_Y - HN_POSTE_Y, TFT_LIGHTGREY);
    for (int i = 0; i < hn.cnt[p]; i++)
      hnDisco(HN_PX[p], hnYNivel(i), hn.peg[p][i]);
  }
  if (hn.fase >= 1 && hn.fase <= 3)
    hnDisco(hn.x, hn.y, hn.disco);
}

// Borra el disco en vuelo y repone solo el trozo de poste que tapaba
static void hnMueve(int nx, int ny)
{
  int w = hn.ancho[hn.disco];
  int x0 = hn.x - w / 2, x1 = x0 + w;
  tft.fillRect(x0, hn.y, w, hn.alto, TFT_BLACK);
  int yA = max(HN_POSTE_Y, hn.y), yB = min(HN_BASE_Y, hn.y + hn.alto);
  for (int p = 0; p < 4; p++)
    if (HN_PX[p] + 2 > x0 && HN_PX[p] - 2 < x1 && yB > yA)
      tft.fillRect(HN_PX[p] - 2, yA, 4, yB - yA, TFT_LIGHTGREY);
  hn.x = nx;
  hn.y = ny;
  hnDisco(hn.x, hn.y, hn.disco);
}

static void hnTextos()
{
  char b[16];
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextPadding(144);
  tft.setTextDatum(TL_DATUM);
  snprintf(b, sizeof(b), "MOV %03u/%03u", (unsigned)hn.mov, (unsigned)hn.total);
  tft.drawString(b, 4, 153);
  tft.setTextDatum(TR_DATUM);
  snprintf(b, sizeof(b), "DISCOS %d", hn.n);
  tft.drawString(b, 316, 153);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

static void hnHud(const char *hash, const char *hora)
{
  char b[24];
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextPadding(100);
  tft.setTextDatum(TL_DATUM);
  tft.drawString(hora, 4, 9);
  snprintf(b, sizeof(b), "%s KH/s", hash);
  tft.setTextPadding(150);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(b, 316, 9);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

// Un paso de animacion. Devuelve true si el disco acaba de aterrizar
static bool hnPaso(unsigned long now)
{
  int vy = 3 + hn.n, vx = 6 + 3 * hn.n;
  switch (hn.fase)
  {
  case 0:
  {
    hn.from = hn.lista[hn.mov] >> 2;
    hn.to = hn.lista[hn.mov] & 3;
    hn.disco = hn.peg[hn.from][--hn.cnt[hn.from]];
    hn.x = HN_PX[hn.from];
    hn.y = hnYNivel(hn.cnt[hn.from]);
    hn.fase = 1;
    break;
  }
  case 1:
  {
    int ny = hn.y - vy;
    if (ny <= HN_VUELO_Y)
    {
      ny = HN_VUELO_Y;
      hn.fase = 2;
    }
    hnMueve(hn.x, ny);
    break;
  }
  case 2:
  {
    int dest = HN_PX[hn.to];
    int nx = (dest > hn.x) ? min(hn.x + vx, dest) : max(hn.x - vx, dest);
    if (nx == dest)
      hn.fase = 3;
    hnMueve(nx, hn.y);
    break;
  }
  case 3:
  {
    int dest = hnYNivel(hn.cnt[hn.to]);
    int ny = hn.y + vy;
    bool aterriza = (ny >= dest);
    if (aterriza)
      ny = dest;
    hnMueve(hn.x, ny);
    if (aterriza)
    {
      hn.peg[hn.to][hn.cnt[hn.to]++] = hn.disco;
      hn.mov++;
      if (hn.mov >= hn.total)
      {
        hn.fase = 4;
        hn.hasta = now + HN_PAUSA_MS;
      }
      else
        hn.fase = 0;
      return true;
    }
    break;
  }
  }
  return false;
}

void esp32_2432S028R_HanoiScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!hn.lista)
  {
    liberaPantallasMem();
    hn.lista = (uint8_t *)malloc(HN_MAX_MOVS);
    if (!hn.lista)
    {
      Serial.println("M8AX - Hanoi: No Hay RAM Libre");
      delay(1000);
      return;
    }
    hnNueva(HN_ALEATORIO);
    redraw = true;
  }
  const int hnMiPantalla = currentDisplayDriver->current_cyclic_screen;

  if (redraw)
    hnCampo();
  printPoolData();
  hasChangedScreen = false;

  char horaStr[9] = "";
  char lastHora[9] = "";
  char hashStr[16];
  char lastHash[16] = "";
  uint32_t lastMov = redraw ? 0xFFFFFFFF : hn.mov;
  int lastN = redraw ? -1 : hn.n;

  unsigned long start = millis();
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;

  while (millis() - start < HN_SLICE_MS)
  {
    unsigned long now = millis();

    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    if (hn.fase == 4)
    {
      if (m8axPlazoVencido(now, hn.hasta))
      {
        hnNueva(HN_ALEATORIO);
        hnCampo();
        lastMov = 0xFFFFFFFF;
      }
    }
    else if (hnPaso(now))
    {
      int c = hn.disco % 7 + 1;
      ledFlash(c & 1, c & 2, c & 4, LED_FLASH_MS);
      if (hn.fase == 4)
      {
        tft.setTextFont(1);
        tft.setTextSize(2);
        tft.setTextColor(TFT_GREEN, TFT_BLACK);
        tft.setTextDatum(TC_DATUM);
        tft.drawString("RESUELTO!", 160, 28);
        tft.setTextDatum(TL_DATUM);
      }
    }

    if (hn.mov != lastMov || hn.n != lastN)
    {
      hnTextos();
      lastMov = hn.mov;
      lastN = hn.n;
    }

    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());

      uint32_t epoch = (uint32_t)timeClient.getEpochTime();
      struct tm ti_buf;
      m8axGmtime((uint32_t)epoch, &ti_buf);
      struct tm *ti = &ti_buf;
      snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d", ti->tm_hour, ti->tm_min, ti->tm_sec);

      if (strcmp(horaStr, lastHora) != 0 || strcmp(hashStr, lastHash) != 0)
      {
        hnHud(hashStr, horaStr);
        strcpy(lastHora, horaStr);
        strcpy(lastHash, hashStr);
      }
    }
    webAtender();
    delay(10);
  }

  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  if (currentDisplayDriver->current_cyclic_screen != hnMiPantalla)
  {
    free(hn.lista);
    hn.lista = NULL;
  }

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: NEMESIS ( GRADIUS ) - Pantalla para ESP32_2432S028R
 *   ----------------------------------------------------------------
 *
 *   Un matamarcianos de scroll horizontal como el Nemesis del MSX, jugado por la CPU. La nave ( Vic Viper )
 *   esquiva balas y paredes, recoge las capsulas naranjas y las gasta en la barra de abajo: SPEED, MISSL, DOUBL,
 *   LASER, OPTION y ?. Cada vez que coge una capsula se ilumina la siguiente casilla, y la CPU decide si la
 *   activa o espera a la siguiente, como haria un jugador. El ultimo bicho de cada oleada es naranja y suelta
 *   la capsula, asi que la CPU le da prioridad.
 *
 *   Enemigos: FANs en serpiente, GARUNs en onda, RUGALs que te persiguen y CANONES pegados al terreno ( suelo
 *   y techo ). Montañas y estalactitas con scroll y estrellas en tres capas. Al final de cada fase sale el
 *   BIG CORE: solo se le hace daño cuando abre el nucleo ( parpadea rojo y amarillo ). Cada fase cambia los
 *   colores del terreno y es un poco mas dificil. Si te matan pierdes todos los power-ups, igual que en el
 *   original. Tiene 10 vidas; al perder la ultima sale GAME OVER y empieza otra partida.
 *
 *   Arriba a la izquierda la hora y arriba a la derecha el hashrate, como en las demas. Abajo van los puntos,
 *   la fase, las vidas, el record y la barra de power-ups.
 *
 *   LED: capsula = azul, enemigo destruido = verde, y si matan a la nave se encienden los tres a la vez.
 *
 *   Memoria: al arrancar el minero no ocupa NADA. Unos 22 KB ( casi todo el buffer de pantalla de 4 bits ) se
 *   piden con malloc al entrar en la pantalla y se liberan al salir a otra, como el Asteroides. Si no hubiera
 *   RAM, se salta la pantalla sin pintar nada.
 *
 *   Para activarla: pegar este bloque justo antes de analiCadaSegundo, meter esp32_2432S028R_NemesisScreen en el
 *   array esp32_2432S028RCyclicScreens[] y añadir en analiCadaSegundo, debajo del if de galM, este otro:
 *   if (nemM && pantallaActual != esp32_2432S028R_NemesisScreen) { free(nemM); nemM = NULL; }
 *
 ****************************************************************************************************************/

// >>> NEMESIS MOTOR
#define NEM_W 320
#define NEM_H 112
#define NEM_Y0 28 // el HUD de arriba ocupa hasta la 26
#define NEM_FRAME_MS 30
#define NEM_SLICE_MS 5000
#define NEM_FIN_MS 3500
#define NEM_VIDAS 10
#define NEM_MAXE 18
#define NEM_MAXEB 16
#define NEM_MAXPB 28
#define NEM_MAXX 14
#define NEM_MAXC 3
#define NEM_NST 40
#define NEM_HIST 40
#define NEM_ESC 2        // pixeles que avanza el scroll por fotograma
#define NEM_FASE_PX 2600 // distancia hasta el jefe
#define NEM_BW 46
#define NEM_BH 36
#define NEM_BOSS_HP 50
#define NEM_RGB(r, g, b) ((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)))

#define NEM_T_FAN 1
#define NEM_T_GARUN 2
#define NEM_T_RUGAL 3
#define NEM_T_DUCKER 4

// 0 negro | 1-2 estrellas | 3 blanco | 4 gris nave | 5 cian | 6 azul | 7 rojo | 8 naranja | 9 amarillo | 10 verde
// 11-13 terreno ( cambia por fase ) | 14 magenta | 15 rojo oscuro
static const uint16_t NEM_PAL0[16] = {
    NEM_RGB(0, 0, 0), NEM_RGB(30, 34, 80), NEM_RGB(110, 120, 190), NEM_RGB(255, 255, 255),
    NEM_RGB(185, 195, 225), NEM_RGB(60, 230, 255), NEM_RGB(40, 100, 255), NEM_RGB(255, 50, 40),
    NEM_RGB(255, 150, 30), NEM_RGB(255, 240, 80), NEM_RGB(60, 255, 100), NEM_RGB(90, 50, 30),
    NEM_RGB(150, 90, 40), NEM_RGB(215, 150, 70), NEM_RGB(230, 60, 220), NEM_RGB(130, 20, 20)};

static const uint16_t NEM_TER[4][3] = {
    {NEM_RGB(90, 50, 30), NEM_RGB(150, 90, 40), NEM_RGB(215, 150, 70)},
    {NEM_RGB(20, 60, 90), NEM_RGB(40, 110, 150), NEM_RGB(110, 200, 230)},
    {NEM_RGB(60, 20, 70), NEM_RGB(120, 40, 130), NEM_RGB(210, 110, 220)},
    {NEM_RGB(20, 70, 30), NEM_RGB(50, 130, 60), NEM_RGB(140, 230, 110)}};

// Sprites: cada caracter es un color de la paleta ( 0-9, a-f ), el punto es transparente
static const char *const NEM_SP_VIC[7] = {
    "..77............",
    "..4777..........",
    "...444444444....",
    "8644444455533339",
    "...444444444....",
    "..4777..........",
    "..77............"};
static const char *const NEM_SP_OPC[5] = {
    ".999.",
    "98889",
    "98389",
    "98889",
    ".999."};
static const char *const NEM_SP_CAP[7] = {
    ".88888.",
    "8899988",
    "8999998",
    "8999998",
    "8999998",
    "8899988",
    ".88888."};
static const char *const NEM_SP_FAN[7] = {
    "..66666..",
    ".6655566.",
    "665555566",
    "655333556",
    "665555566",
    ".6655566.",
    "..66666.."};
static const char *const NEM_SP_FAN2[7] = {
    "..66666..",
    ".6633366.",
    "663555366",
    "655555556",
    "663555366",
    ".6633366.",
    "..66666.."};
static const char *const NEM_SP_GAR[5] = {
    "7.......7",
    ".77...77.",
    "..77777..",
    "...797...",
    "....7...."};
static const char *const NEM_SP_RUG[5] = {
    "....e....",
    "..eeeee..",
    "eeeee9eee",
    "..eeeee..",
    "....e...."};
static const char *const NEM_SP_DUC[5] = {
    "...4...",
    "..444..",
    ".44744.",
    "4444444",
    "3.....3"};

struct NemEn
{
  int16_t x, y, yb;
  uint16_t t, ret;
  uint8_t tipo, hp, cap, flip;
};

struct NemBala
{
  float x, y, vx, vy;
  bool on;
};

// tipo: 0 normal, 1 diagonal ( DOUBLE ), 2 laser, 3 misil cayendo, 4 misil pegado al suelo
struct NemPb
{
  int16_t x, y;
  int8_t vx, vy;
  uint8_t tipo;
  bool on;
};

struct NemExp
{
  int16_t x, y;
  uint8_t t, tmax, r, on;
};

struct NemEst
{
  int16_t x;
  uint8_t y, capa;
};

struct NemCap
{
  float x, y;
  bool on;
};

struct NemJefe
{
  bool on;
  int16_t x, y, hp, fin;
  uint16_t t;
  uint8_t abierto;
};

struct NemMem
{
  uint8_t fb[NEM_W * NEM_H / 2];
  uint16_t linea[NEM_W];
  uint16_t pal[16];
  uint8_t techo[NEM_W], suelo[NEM_W];
  NemEn en[NEM_MAXE];
  NemBala eb[NEM_MAXEB];
  NemPb pb[NEM_MAXPB];
  NemExp ex[NEM_MAXX];
  NemEst es[NEM_NST];
  NemCap ca[NEM_MAXC];
  NemJefe jf;
  int16_t hx[NEM_HIST], hy[NEM_HIST];
  float sx, sy;
  int32_t dist, proxOla, mundo;
  int16_t tRest, tgT, tgS, curT, curS;
  uint16_t inmune, muerteT, cad, cadMis, retardoAct;
  uint8_t hi, estado, vidas, fase, vel, miss, doble, laser, opciones, escudo, meterPos, ola;
  bool sucio, sucioMeter;
  uint32_t puntos, fr, ledOff;
  uint8_t ledPrio;
  unsigned long finAt;
  char tTxt[64];
};
static NemMem *nemM = NULL;
static uint32_t nemRecord = 0;
static uint32_t nemPartidas = 0;

// la dificultad deja de subir a partir de la fase 10
static inline int nemDif() { return (nemM->fase > 10) ? 10 : nemM->fase; }

static inline int nemRnd(int n) { return (int)(esp_random() % (uint32_t)n); }

static inline void nemPx(int x, int y, uint8_t c)
{
  if ((unsigned)x >= (unsigned)NEM_W || (unsigned)y >= (unsigned)NEM_H)
    return;
  uint8_t *p = &nemM->fb[y * (NEM_W / 2) + (x >> 1)];
  if (x & 1)
    *p = (uint8_t)((*p & 0x0F) | (c << 4));
  else
    *p = (uint8_t)((*p & 0xF0) | c);
}

static void nemRect(int x, int y, int w, int h, uint8_t c)
{
  for (int j = 0; j < h; j++)
    for (int i = 0; i < w; i++)
      nemPx(x + i, y + j, c);
}

static void nemDisco(int cx, int cy, int r, uint8_t c)
{
  for (int dy = -r; dy <= r; dy++)
  {
    int dx = (int)sqrtf((float)(r * r - dy * dy) + 0.5f);
    for (int i = -dx; i <= dx; i++)
      nemPx(cx + i, cy + dy, c);
  }
}

static void nemSpr(const char *const *sp, int w, int h, int x, int y, bool flipY)
{
  for (int r = 0; r < h; r++)
  {
    const char *fila = sp[flipY ? h - 1 - r : r];
    for (int i = 0; i < w; i++)
    {
      char ch = fila[i];
      if (ch == '.')
        continue;
      nemPx(x + i, y + r, (uint8_t)((ch <= '9') ? (ch - '0') : (ch - 'a' + 10)));
    }
  }
}

static inline bool nemSolapa(int ax, int ay, int aw, int ah, int bx, int by, int bw, int bh)
{
  return ax < bx + bw && ax + aw > bx && ay < by + bh && ay + ah > by;
}

static void nemLed(bool r, bool g, bool b, uint16_t ms, uint8_t prio)
{
  unsigned long now = millis();
  if (nemM->ledOff && !m8axPlazoVencido(now, nemM->ledOff) && prio < nemM->ledPrio)
    return;
  digitalWrite(LED_PIN, r ? LOW : HIGH);
  digitalWrite(LED_PIN_G, g ? LOW : HIGH);
  digitalWrite(LED_PIN_B, b ? LOW : HIGH);
  nemM->ledOff = now + ms;
  nemM->ledPrio = prio;
}

static void nemPaleta()
{
  NemMem &m = *nemM;
  memcpy(m.pal, NEM_PAL0, sizeof(m.pal));
  int t = (m.fase > 0 ? m.fase - 1 : 0) & 3;
  m.pal[11] = NEM_TER[t][0];
  m.pal[12] = NEM_TER[t][1];
  m.pal[13] = NEM_TER[t][2];
}

// ---------------------------------------------------------------- terreno
static void nemColumna(int x)
{
  NemMem &m = *nemM;
  if (m.tRest <= 0)
  {
    m.tRest = 30 + nemRnd(60);
    int modo = (m.jf.on || m.dist > NEM_FASE_PX - 220) ? 0 : nemRnd(5);
    int ext = 16 + nemDif() * 2;
    if (ext > 28)
      ext = 28;
    switch (modo)
    {
    case 1: // montañas
      m.tgS = 16 + nemRnd(ext);
      m.tgT = 2 + nemRnd(6);
      break;
    case 2: // estalactitas
      m.tgT = 16 + nemRnd(ext);
      m.tgS = 2 + nemRnd(6);
      break;
    case 3: // tunel
      m.tgT = 18 + nemRnd(12);
      m.tgS = 18 + nemRnd(12);
      break;
    default: // abierto
      m.tgT = 2 + nemRnd(8);
      m.tgS = 2 + nemRnd(8);
      break;
    }
  }
  m.tRest--;
  if (m.curT < m.tgT)
    m.curT++;
  else if (m.curT > m.tgT)
    m.curT--;
  if (m.curS < m.tgS)
    m.curS++;
  else if (m.curS > m.tgS)
    m.curS--;
  m.techo[x] = (uint8_t)m.curT;
  m.suelo[x] = (uint8_t)m.curS;
}

static void nemScroll()
{
  NemMem &m = *nemM;
  memmove(m.techo, m.techo + NEM_ESC, NEM_W - NEM_ESC);
  memmove(m.suelo, m.suelo + NEM_ESC, NEM_W - NEM_ESC);
  for (int i = 0; i < NEM_ESC; i++)
    nemColumna(NEM_W - NEM_ESC + i);
  m.dist += NEM_ESC;
  m.mundo += NEM_ESC;
}

// ---------------------------------------------------------------- explosiones y disparos
static void nemExplota(int x, int y, int r)
{
  NemMem &m = *nemM;
  for (int i = 0; i < NEM_MAXX; i++)
    if (!m.ex[i].on)
    {
      m.ex[i].x = (int16_t)x;
      m.ex[i].y = (int16_t)y;
      m.ex[i].t = 0;
      m.ex[i].tmax = (uint8_t)(6 + r / 2);
      m.ex[i].r = (uint8_t)r;
      m.ex[i].on = 1;
      return;
    }
}

static void nemPb(int x, int y, int vx, int vy, uint8_t tipo)
{
  NemMem &m = *nemM;
  for (int i = 0; i < NEM_MAXPB; i++)
    if (!m.pb[i].on)
    {
      m.pb[i].x = (int16_t)x;
      m.pb[i].y = (int16_t)y;
      m.pb[i].vx = (int8_t)vx;
      m.pb[i].vy = (int8_t)vy;
      m.pb[i].tipo = tipo;
      m.pb[i].on = true;
      return;
    }
}

// disparo desde la nave o desde una opcion
static void nemDispara(int x, int y)
{
  NemMem &m = *nemM;
  if (m.laser)
    nemPb(x + 15, y + 3, 9, 0, 2);
  else
    nemPb(x + 15, y + 3, 6, 0, 0);
  if (m.doble)
    nemPb(x + 9, y + 1, 5, -3, 1);
}

static void nemDisparoEn(float x, float y)
{
  NemMem &m = *nemM;
  if (m.estado != 0)
    return;
  float dx = (m.sx + 8.0f) - x, dy = (m.sy + 3.0f) - y;
  float len = sqrtf(dx * dx + dy * dy);
  if (len < 1.0f || dx > -20.0f)
    return;
  float v = 1.5f + nemDif() * 0.2f;
  if (v > 3.0f)
    v = 3.0f;
  for (int i = 0; i < NEM_MAXEB; i++)
    if (!m.eb[i].on)
    {
      m.eb[i].x = x;
      m.eb[i].y = y;
      m.eb[i].vx = dx / len * v;
      m.eb[i].vy = dy / len * v;
      m.eb[i].on = true;
      return;
    }
}

static void nemCapsula(float x, float y)
{
  NemMem &m = *nemM;
  for (int i = 0; i < NEM_MAXC; i++)
    if (!m.ca[i].on)
    {
      m.ca[i].x = x;
      m.ca[i].y = y;
      m.ca[i].on = true;
      return;
    }
}

// ---------------------------------------------------------------- enemigos
static NemEn *nemNuevoEn(uint8_t tipo, int x, int y, int ret)
{
  NemMem &m = *nemM;
  for (int i = 0; i < NEM_MAXE; i++)
    if (m.en[i].hp == 0)
    {
      NemEn &e = m.en[i];
      e.x = (int16_t)x;
      e.y = (int16_t)y;
      e.yb = (int16_t)y;
      e.t = 0;
      e.ret = (uint16_t)ret;
      e.tipo = tipo;
      e.hp = (tipo == NEM_T_DUCKER) ? 2 : 1;
      e.cap = 0;
      e.flip = 0;
      return &e;
    }
  return NULL;
}

// el cañon se pone sobre el terreno que hay justo al entrar en pantalla
static void nemColocaDucker(NemEn &e)
{
  NemMem &m = *nemM;
  int x0 = NEM_W - 8;
  int maxS = 0, maxT = 0;
  for (int i = 0; i < 7; i++)
  {
    if (m.suelo[x0 + i] > maxS)
      maxS = m.suelo[x0 + i];
    if (m.techo[x0 + i] > maxT)
      maxT = m.techo[x0 + i];
  }
  e.x = (int16_t)x0;
  if (maxS >= maxT)
  {
    e.flip = 0;
    e.y = (int16_t)(NEM_H - maxS - 5);
  }
  else
  {
    e.flip = 1;
    e.y = (int16_t)maxT;
  }
}

static void nemOla()
{
  NemMem &m = *nemM;
  int tipo = m.ola % 6;
  m.ola++;
  switch (tipo)
  {
  case 0:
  case 3:
  {
    int yb = 34 + nemRnd(NEM_H - 70);
    for (int i = 0; i < 6; i++)
    {
      NemEn *e = nemNuevoEn(NEM_T_FAN, NEM_W + 6, yb, i * 9);
      if (e && i == 5)
        e->cap = 1;
    }
    break;
  }
  case 1:
  {
    int yb = 36 + nemRnd(NEM_H - 72);
    for (int i = 0; i < 5; i++)
    {
      NemEn *e = nemNuevoEn(NEM_T_GARUN, NEM_W + 6, yb, i * 7);
      if (e && i == 4)
        e->cap = 1;
    }
    break;
  }
  case 2:
    for (int i = 0; i < 3; i++)
      nemNuevoEn(NEM_T_RUGAL, NEM_W + 6, 12 + nemRnd(NEM_H - 30), i * 16);
    break;
  case 4:
  {
    NemEn *a = nemNuevoEn(NEM_T_DUCKER, NEM_W - 8, 0, 1);
    NemEn *b = nemNuevoEn(NEM_T_DUCKER, NEM_W - 8, 0, 40);
    if (b)
      b->cap = 1;
    (void)a;
    break;
  }
  default:
  {
    int yb = 34 + nemRnd(NEM_H - 70);
    for (int i = 0; i < 4; i++)
    {
      NemEn *e = nemNuevoEn(NEM_T_FAN, NEM_W + 6, yb, i * 9);
      if (e && i == 3)
        e->cap = 1;
    }
    nemNuevoEn(NEM_T_RUGAL, NEM_W + 6, 12 + nemRnd(NEM_H - 30), 20);
    nemNuevoEn(NEM_T_RUGAL, NEM_W + 6, 12 + nemRnd(NEM_H - 30), 40);
    break;
  }
  }
}

static void nemMataEn(NemEn &e)
{
  NemMem &m = *nemM;
  static const uint16_t pts[5] = {0, 100, 150, 200, 200};
  e.hp = 0;
  m.puntos += pts[e.tipo] * m.fase;
  m.sucio = true;
  nemExplota(e.x + 4, e.y + 3, 7);
  nemLed(false, true, false, 70, 1);
  if (e.cap)
    nemCapsula(e.x, e.y);
}

static void nemEnemigos()
{
  NemMem &m = *nemM;
  for (int i = 0; i < NEM_MAXE; i++)
  {
    NemEn &e = m.en[i];
    if (!e.hp)
      continue;
    if (e.ret)
    {
      e.ret--;
      if (e.ret == 0 && e.tipo == NEM_T_DUCKER)
        nemColocaDucker(e);
      continue;
    }
    e.t++;
    switch (e.tipo)
    {
    case NEM_T_FAN:
      e.x -= 2;
      e.y = (int16_t)(e.yb + (int)(sinf(e.t * 0.11f) * 22.0f));
      break;
    case NEM_T_GARUN:
      e.x -= 3;
      e.y = (int16_t)(e.yb + (int)(sinf(e.t * 0.18f) * 26.0f));
      if (nemRnd(100 - nemDif() * 6) == 0)
        nemDisparoEn(e.x + 4, e.y + 2);
      break;
    case NEM_T_RUGAL:
      e.x -= 4;
      if (m.estado == 0 && e.x > m.sx + 40)
      {
        int dy = (int)(m.sy + 3.0f) - (e.y + 2);
        e.y += (dy > 0) - (dy < 0);
      }
      break;
    default: // cañon
      e.x -= NEM_ESC;
      if (e.x > m.sx + 40 && e.x < NEM_W - 10 && nemRnd(80 - nemDif() * 6) == 0)
        nemDisparoEn(e.x + 3, e.y + (e.flip ? 4 : 0));
      break;
    }
    if (e.x < -14)
      e.hp = 0;
  }
}

// ---------------------------------------------------------------- jefe
static void nemJefeEntra()
{
  NemMem &m = *nemM;
  m.jf.on = true;
  m.jf.x = NEM_W + 4;
  m.jf.y = (NEM_H - NEM_BH) / 2;
  m.jf.hp = (int16_t)(NEM_BOSS_HP + nemDif() * 10);
  m.jf.t = 0;
  m.jf.abierto = 0;
  m.jf.fin = 0;
}

static void nemJefeMuere()
{
  NemMem &m = *nemM;
  m.jf.fin = 80;
  m.puntos += 3000UL * m.fase;
  m.sucio = true;
  for (int i = 0; i < NEM_MAXEB; i++)
    m.eb[i].on = false;
  nemLed(true, true, true, 500, 2);
}

static void nemJefe()
{
  NemMem &m = *nemM;
  NemJefe &j = m.jf;
  if (!j.on)
    return;
  if (j.fin > 0)
  {
    j.fin--;
    if ((j.fin & 3) == 0)
      nemExplota(j.x + nemRnd(NEM_BW), j.y + nemRnd(NEM_BH), 8 + nemRnd(8));
    if (j.fin == 0)
    {
      j.on = false;
      m.fase++;
      if (m.fase > 99)
        m.fase = 99;
      m.dist = 0;
      m.proxOla = 160;
      nemPaleta();
      nemCapsula(j.x + 10, j.y + 4);
      nemCapsula(j.x + 10, j.y + 24);
      m.sucio = true;
    }
    return;
  }
  j.t++;
  if (j.x > 232)
  {
    j.x -= 2;
    return;
  }
  j.y = (int16_t)((NEM_H - NEM_BH) / 2 + (int)(sinf(j.t * 0.045f) * 30.0f));
  j.abierto = (j.t % 100) < 55;
  if (j.t % 45 == 0 && m.estado == 0)
  {
    float ox = (float)j.x, oy = (float)(j.y + NEM_BH / 2);
    float ang = atan2f((m.sy + 3.0f) - oy, (m.sx + 8.0f) - ox);
    float v = 1.7f + nemDif() * 0.2f;
    if (v > 3.0f)
      v = 3.0f;
    int n = (m.fase >= 3) ? 5 : 3;
    for (int k = 0; k < n; k++)
    {
      float a = ang + (k - n / 2) * 0.3f;
      for (int i = 0; i < NEM_MAXEB; i++)
        if (!m.eb[i].on)
        {
          m.eb[i].x = ox;
          m.eb[i].y = oy;
          m.eb[i].vx = cosf(a) * v;
          m.eb[i].vy = sinf(a) * v;
          m.eb[i].on = true;
          break;
        }
    }
  }
}

// ---------------------------------------------------------------- nave
static void nemNaveMuere()
{
  NemMem &m = *nemM;
  nemExplota((int)m.sx + 8, (int)m.sy + 3, 14);
  nemExplota((int)m.sx + 2, (int)m.sy + 2, 9);
  nemExplota((int)m.sx + 14, (int)m.sy + 4, 9);
  m.estado = 1;
  m.muerteT = 0;
  if (m.vidas)
    m.vidas--;
  m.vel = m.miss = m.doble = m.laser = m.opciones = m.escudo = m.meterPos = 0;
  m.sucio = true;
  m.sucioMeter = true;
  nemLed(true, true, true, 450, 2);
}

// Que casilla le interesa a la CPU ahora mismo, en este orden: SPEED, LASER, OPTION, MISSL, OPTION, DOUBL, SPEED, OPTION, ?
static int nemObjetivoPower()
{
  NemMem &m = *nemM;
  if (m.vel < 1)
    return 0;
  if (!m.laser)
    return 3;
  if (m.opciones < 1)
    return 4;
  if (!m.miss)
    return 1;
  if (m.opciones < 2)
    return 4;
  if (!m.doble)
    return 2;
  if (m.vel < 3)
    return 0;
  if (m.opciones < 3)
    return 4;
  if (!m.escudo)
    return 5;
  return -1;
}

static void nemActivaPower()
{
  NemMem &m = *nemM;
  if (m.meterPos == 0)
    return;
  if (m.retardoAct)
  {
    m.retardoAct--;
    return;
  }
  int s = m.meterPos - 1;
  if (s != nemObjetivoPower())
    return;
  switch (s)
  {
  case 0:
    m.vel++;
    break;
  case 1:
    m.miss = 1;
    break;
  case 2:
    m.doble = 1;
    break;
  case 3:
    m.laser = 1;
    break;
  case 4:
    m.opciones++;
    break;
  default:
    m.escudo = 6;
    break;
  }
  m.meterPos = 0;
  m.sucioMeter = true;
}

// Un peligro previsto: dentro de t fotogramas habra algo a la altura y, a menos de thr pixeles de la nave
struct NemPeligro
{
  float t, y, thr;
};

// Donde estara un enemigo dentro de dt fotogramas
static float nemEnY(const NemEn &e, float dt)
{
  switch (e.tipo)
  {
  case NEM_T_FAN:
    return e.yb + sinf((e.t + dt) * 0.11f) * 22.0f + 3.0f;
  case NEM_T_GARUN:
    return e.yb + sinf((e.t + dt) * 0.18f) * 26.0f + 2.0f;
  case NEM_T_RUGAL:
  {
    float d = (nemM->sy + 3.0f) - (e.y + 2.0f);
    if (d > dt)
      d = dt;
    if (d < -dt)
      d = -dt;
    return e.y + 2.0f + d;
  }
  default:
    return e.y + 2.5f;
  }
}

// Lista de peligros vistos desde una nave puesta en la columna sxc: cada bala o enemigo se mira cuando entra,
// a mitad de camino y cuando sale de la nave
static int nemPeligros(float sxc, NemPeligro *pel)
{
  NemMem &m = *nemM;
  int np = 0;
  for (int i = 0; i < NEM_MAXEB; i++)
  {
    NemBala &b = m.eb[i];
    if (!b.on || b.vx > -0.1f)
      continue;
    float tIn = (b.x - (sxc + 13.0f)) / -b.vx;
    float tOut = (b.x - (sxc + 3.0f)) / -b.vx;
    if (tOut < 0.0f || tIn > 45.0f)
      continue;
    if (tIn < 0.0f)
      tIn = 0.0f;
    float tm = (tIn + tOut) * 0.5f;
    pel[np++] = {tIn, b.y + b.vy * tIn, 8.0f};
    pel[np++] = {tm, b.y + b.vy * tm, 8.0f};
    pel[np++] = {tOut, b.y + b.vy * tOut, 8.0f};
  }
  for (int i = 0; i < NEM_MAXE; i++)
  {
    NemEn &e = m.en[i];
    if (!e.hp || e.ret)
      continue;
    float sp = (e.tipo == NEM_T_GARUN) ? 3.0f : (e.tipo == NEM_T_RUGAL ? 4.0f : 2.0f);
    float tIn = (e.x - (sxc + 13.0f)) / sp;
    float tOut = (e.x + 9.0f - (sxc + 3.0f)) / sp;
    if (tOut < 0.0f || tIn > 45.0f)
      continue;
    if (tIn < 0.0f)
      tIn = 0.0f;
    float tm = (tIn + tOut) * 0.5f;
    float thr = (e.tipo == NEM_T_FAN) ? 9.5f : 8.5f;
    pel[np++] = {tIn, nemEnY(e, tIn), thr};
    pel[np++] = {tm, nemEnY(e, tm), thr};
    pel[np++] = {tOut, nemEnY(e, tOut), thr};
  }
  return np;
}

// Aqui decide la CPU: elige la altura mas segura y que mejor apunta, y se mueve hacia ella.
// Los peligros se miran en el momento en que llegarian a la nave, con la nave ya movida hacia esa altura.
static void nemIA()
{
  NemMem &m = *nemM;
  int vel = 2 + m.vel;
  int sxi = (int)m.sx, syi = (int)m.sy;
  int tx = 18, ty = NEM_H / 2;

  int cap = -1;
  float cd = 1e9f;
  for (int c = 0; c < NEM_MAXC; c++)
    if (m.ca[c].on && m.ca[c].x > sxi - 4 && m.ca[c].x < 250 && m.ca[c].x < cd)
    {
      cd = m.ca[c].x;
      cap = c;
    }
  if (cap >= 0)
  {
    tx = (int)m.ca[cap].x - 6;
    if (tx > 170)
      tx = 170;
    ty = (int)m.ca[cap].y + 3;
  }
  else if (m.jf.on && m.jf.fin == 0)
  {
    // el jefe sube y baja: se apunta a donde estara cuando llegue la bala
    float vuelo = (m.jf.x - m.sx) / 6.0f;
    ty = (NEM_H - NEM_BH) / 2 + (int)(sinf((m.jf.t + vuelo) * 0.045f) * 30.0f) + NEM_BH / 2;
    tx = 100;
  }
  else
  {
    int best = -1, bd = 9999;
    for (int i = 0; i < NEM_MAXE; i++)
    {
      NemEn &e = m.en[i];
      if (e.hp && !e.ret && e.x > sxi + 14 && e.x < NEM_W)
      {
        int d = e.x - sxi - (e.cap ? 70 : 0);
        if (d < bd)
        {
          bd = d;
          best = i;
        }
      }
    }
    if (best >= 0)
      ty = (int)nemEnY(m.en[best], (m.en[best].x - sxi) / 8.0f);
  }

  NemPeligro pel[NEM_MAXEB * 3 + NEM_MAXE * 3];
  int mejorY = syi, mejorX = sxi;
  long mejorC = 2000000000L;
  int tope = (m.jf.on ? m.jf.x - 40 : 190);
  if (tope > 190)
    tope = 190;
  // tres columnas posibles: la actual, un paso atras y un paso adelante ( retroceder da tiempo para esquivar )
  for (int k = 0; k < 2; k++)
  {
    int cx = sxi + (k == 1 ? -14 : 0);
    if (cx < 4 || cx > tope)
      continue;
    int np = nemPeligros((float)cx, pel);
    for (int cy = 2; cy <= NEM_H - 9; cy += 3)
    {
      long c = 0;
      // terreno: lo de justo debajo y lo que viene
      for (int col = cx; col < cx + 46 && col < NEM_W; col += 3)
        if (cy < m.techo[col] + 3 || cy + 7 > NEM_H - m.suelo[col] - 3)
          c += 6000 - (col - cx) * 40;
      int dyc = cy - syi;
      for (int j = 0; j < np; j++)
      {
        int mov = vel * (int)pel[j].t;
        int ye = syi + (dyc > mov ? mov : (dyc < -mov ? -mov : dyc));
        float d = fabsf(pel[j].y - (ye + 3.5f));
        if (d < pel[j].thr)
          c += (long)((pel[j].thr - d) * 90.0f) + (long)((45.0f - pel[j].t) * 8.0f);
      }
      c += (long)abs(cy + 3 - ty) * 4;
      c += abs(cy - syi);
      c += (long)abs(cx - tx) * 2 + (k ? 6 : 0);
      if (c < mejorC)
      {
        mejorC = c;
        mejorY = cy;
        mejorX = cx;
      }
    }
  }
  int dy = mejorY - syi;
  if (dy > vel)
    dy = vel;
  if (dy < -vel)
    dy = -vel;
  m.sy += dy;
  int dx = mejorX - sxi;
  if (dx > vel)
    dx = vel;
  if (dx < -vel)
    dx = -vel;
  m.sx += dx;
  if (m.sx < 4)
    m.sx = 4;
  if (m.sx > 190)
    m.sx = 190;
  if (m.jf.on && m.sx > m.jf.x - 40)
    m.sx = (float)(m.jf.x - 40);
}

static void nemOpcion(int i, int &ox, int &oy)
{
  NemMem &m = *nemM;
  int idx = (m.hi + NEM_HIST - (i + 1) * 7) % NEM_HIST;
  ox = m.hx[idx];
  oy = m.hy[idx];
}

static void nemNueva()
{
  NemMem &m = *nemM;
  memset(&m, 0, sizeof(NemMem));
  m.vidas = NEM_VIDAS;
  m.fase = 1;
  nemPaleta();
  m.curT = m.tgT = 4;
  m.curS = m.tgS = 4;
  for (int x = 0; x < NEM_W; x++)
    nemColumna(x);
  m.dist = 0;
  m.proxOla = 200;
  for (int i = 0; i < NEM_NST; i++)
  {
    m.es[i].x = (int16_t)nemRnd(NEM_W);
    m.es[i].y = (uint8_t)nemRnd(NEM_H);
    m.es[i].capa = (uint8_t)nemRnd(3);
  }
  m.sx = 30;
  m.sy = NEM_H / 2 - 3;
  for (int i = 0; i < NEM_HIST; i++)
  {
    m.hx[i] = (int16_t)m.sx;
    m.hy[i] = (int16_t)m.sy;
  }
  m.inmune = 60;
  m.sucio = true;
  m.sucioMeter = true;
  m.tTxt[0] = 0;
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(LED_PIN_G, HIGH);
  digitalWrite(LED_PIN_B, HIGH);
}

static void nemFin(unsigned long now)
{
  NemMem &m = *nemM;
  m.estado = 2;
  m.finAt = now;
  if (m.puntos > nemRecord)
    nemRecord = m.puntos;
  nemPartidas++;
  Serial.printf("M8AX - Nemesis: Partida %lu | Puntos %lu | Fase %u | Record %lu\n",
                (unsigned long)nemPartidas, (unsigned long)m.puntos, (unsigned)m.fase, (unsigned long)nemRecord);
}

// ---------------------------------------------------------------- un fotograma de logica
static void nemActualiza(unsigned long now)
{
  NemMem &m = *nemM;
  nemScroll();

  for (int i = 0; i < NEM_NST; i++)
  {
    m.es[i].x -= m.es[i].capa + 1;
    if (m.es[i].x < 0)
    {
      m.es[i].x = NEM_W - 1;
      m.es[i].y = (uint8_t)nemRnd(NEM_H);
    }
  }

  // oleadas y jefe
  if (!m.jf.on)
  {
    if (m.dist < NEM_FASE_PX)
    {
      if (m.dist >= m.proxOla)
      {
        nemOla();
        int gap = 190 - nemDif() * 18;
        if (gap < 90)
          gap = 90;
        m.proxOla = m.dist + gap + nemRnd(80);
      }
    }
    else
    {
      bool libre = true;
      for (int i = 0; i < NEM_MAXE; i++)
        if (m.en[i].hp)
          libre = false;
      if (libre)
        nemJefeEntra();
    }
  }

  // nave
  if (m.estado == 0)
  {
    nemIA();
    nemActivaPower();
    m.hi = (uint8_t)((m.hi + 1) % NEM_HIST);
    m.hx[m.hi] = (int16_t)m.sx;
    m.hy[m.hi] = (int16_t)m.sy;
    if (m.cad)
      m.cad--;
    else
    {
      m.cad = 7;
      nemDispara((int)m.sx, (int)m.sy);
      nemLed(true, false, false, 45, 0); // destello rojo al disparar
      for (int i = 0; i < m.opciones; i++)
      {
        int ox, oy;
        nemOpcion(i, ox, oy);
        nemDispara(ox, oy);
      }
    }
    if (m.miss)
    {
      if (m.cadMis)
        m.cadMis--;
      else
      {
        m.cadMis = 24;
        nemPb((int)m.sx + 6, (int)m.sy + 6, 2, 2, 3);
        for (int i = 0; i < m.opciones; i++)
        {
          int ox, oy;
          nemOpcion(i, ox, oy);
          nemPb(ox + 6, oy + 6, 2, 2, 3);
        }
      }
    }
    if (m.inmune)
      m.inmune--;
    else
    {
      for (int col = (int)m.sx + 2; col <= (int)m.sx + 14; col += 2)
        if ((int)m.sy + 1 < m.techo[col] || (int)m.sy + 6 >= NEM_H - m.suelo[col])
        {
          nemNaveMuere();
          break;
        }
    }
  }
  else if (m.estado == 1)
  {
    if (++m.muerteT >= 50)
    {
      if (m.vidas > 0)
      {
        m.estado = 0;
        m.sx = 30;
        m.sy = NEM_H / 2 - 3;
        for (int i = 0; i < NEM_HIST; i++)
        {
          m.hx[i] = (int16_t)m.sx;
          m.hy[i] = (int16_t)m.sy;
        }
        m.inmune = 80;
        for (int i = 0; i < NEM_MAXEB; i++)
          m.eb[i].on = false;
      }
      else
        nemFin(now);
    }
  }

  // balas de la nave
  for (int i = 0; i < NEM_MAXPB; i++)
  {
    NemPb &b = m.pb[i];
    if (!b.on)
      continue;
    if (b.tipo == 3)
    {
      b.x += b.vx;
      b.y += b.vy;
      int col = b.x < 0 ? 0 : (b.x >= NEM_W ? NEM_W - 1 : b.x);
      if (b.y + 3 >= NEM_H - m.suelo[col])
      {
        b.tipo = 4;
        b.vx = 3;
        b.vy = 0;
      }
    }
    else if (b.tipo == 4)
    {
      b.x += b.vx;
      int col = b.x < 0 ? 0 : (b.x >= NEM_W ? NEM_W - 1 : b.x);
      b.y = (int16_t)(NEM_H - m.suelo[col] - 3);
    }
    else
    {
      b.x += b.vx;
      b.y += b.vy;
    }
    if (b.x > NEM_W + 24 || b.y < -4 || b.y > NEM_H)
      b.on = false;
  }

  nemEnemigos();
  nemJefe();

  // balas de los enemigos
  for (int i = 0; i < NEM_MAXEB; i++)
  {
    NemBala &b = m.eb[i];
    if (!b.on)
      continue;
    b.x += b.vx;
    b.y += b.vy;
    if (b.x < -4 || b.x > NEM_W + 4 || b.y < -4 || b.y > NEM_H + 4)
      b.on = false;
  }

  // capsulas
  for (int i = 0; i < NEM_MAXC; i++)
  {
    NemCap &c = m.ca[i];
    if (!c.on)
      continue;
    c.x -= 1.5f;
    if (c.x < -8)
    {
      c.on = false;
      continue;
    }
    if (m.estado == 0 && nemSolapa((int)c.x, (int)c.y, 7, 7, (int)m.sx, (int)m.sy, 16, 7))
    {
      c.on = false;
      m.meterPos = (uint8_t)(m.meterPos % 6 + 1);
      m.retardoAct = 14;
      m.puntos += 50;
      m.sucio = true;
      m.sucioMeter = true;
      nemLed(false, false, true, 120, 1);
    }
  }

  // balas de la nave contra enemigos y jefe
  for (int i = 0; i < NEM_MAXPB; i++)
  {
    NemPb &b = m.pb[i];
    if (!b.on)
      continue;
    int rx, ry, rw, rh;
    if (b.tipo == 2)
    {
      rx = b.x - 20;
      ry = b.y - 1;
      rw = 21;
      rh = 3;
    }
    else if (b.tipo == 1)
    {
      rx = b.x - 1;
      ry = b.y - 1;
      rw = 3;
      rh = 3;
    }
    else
    {
      rx = b.x - 3;
      ry = b.y - 1;
      rw = 4;
      rh = 3;
    }
    bool gastada = false;
    for (int k = 0; k < NEM_MAXE && !gastada; k++)
    {
      NemEn &e = m.en[k];
      if (!e.hp || e.ret)
        continue;
      int ew = (e.tipo == NEM_T_DUCKER) ? 7 : 9;
      int eh = (e.tipo == NEM_T_FAN) ? 7 : 5;
      if (nemSolapa(rx, ry, rw, rh, e.x, e.y, ew, eh))
      {
        e.hp--;
        if (e.hp == 0)
          nemMataEn(e);
        if (b.tipo != 2)
          gastada = true;
      }
    }
    if (!gastada && m.jf.on && m.jf.fin == 0 && nemSolapa(rx, ry, rw, rh, m.jf.x, m.jf.y, NEM_BW, NEM_BH))
    {
      int cy = ry + rh / 2;
      if (m.jf.abierto && cy >= m.jf.y + 11 && cy < m.jf.y + 25)
      {
        m.jf.hp--;
        m.puntos += 10;
        m.sucio = true;
        nemExplota(rx + 2, ry, 5);
        if (m.jf.hp <= 0)
          nemJefeMuere();
      }
      gastada = true;
    }
    if (gastada)
      b.on = false;
  }

  // la nave contra balas, enemigos y jefe
  if (m.estado == 0 && !m.inmune)
  {
    bool muere = false;
    for (int i = 0; i < NEM_MAXEB && !muere; i++)
    {
      NemBala &b = m.eb[i];
      if (!b.on)
        continue;
      if (m.escudo && nemSolapa((int)b.x - 1, (int)b.y - 1, 3, 3, (int)m.sx + 15, (int)m.sy - 3, 5, 13))
      {
        b.on = false;
        m.escudo--;
        m.sucioMeter = true;
        continue;
      }
      if (nemSolapa((int)b.x - 1, (int)b.y - 1, 3, 3, (int)m.sx + 3, (int)m.sy + 1, 10, 5))
      {
        b.on = false;
        muere = true;
      }
    }
    for (int k = 0; k < NEM_MAXE && !muere; k++)
    {
      NemEn &e = m.en[k];
      if (!e.hp || e.ret)
        continue;
      int ew = (e.tipo == NEM_T_DUCKER) ? 7 : 9;
      int eh = (e.tipo == NEM_T_FAN) ? 7 : 5;
      bool toca = nemSolapa(e.x, e.y, ew, eh, (int)m.sx + 3, (int)m.sy + 1, 10, 5);
      bool tocaEsc = m.escudo && nemSolapa(e.x, e.y, ew, eh, (int)m.sx + 15, (int)m.sy - 3, 5, 13);
      if (tocaEsc && !toca)
      {
        m.escudo--;
        m.sucioMeter = true;
        nemMataEn(e);
      }
      else if (toca)
        muere = true;
    }
    if (!muere && m.jf.on && m.jf.fin == 0 && nemSolapa(m.jf.x, m.jf.y - 5, NEM_BW, NEM_BH + 10, (int)m.sx + 3, (int)m.sy + 1, 10, 5))
      muere = true;
    if (muere)
      nemNaveMuere();
  }

  // explosiones
  for (int i = 0; i < NEM_MAXX; i++)
    if (m.ex[i].on && ++m.ex[i].t >= m.ex[i].tmax)
      m.ex[i].on = 0;
}

// ---------------------------------------------------------------- dibujo
static void nemJefeDib()
{
  NemMem &m = *nemM;
  NemJefe &j = m.jf;
  if (!j.on)
    return;
  int x = j.x, y = j.y;
  nemRect(x + NEM_BW, y + 8, 3 + (m.fr & 3), 4, 8);
  nemRect(x + NEM_BW, y + NEM_BH - 12, 3 + ((m.fr >> 1) & 3), 4, 8);
  nemRect(x + 14, y - 5, 26, 5, 4);
  nemRect(x + 14, y + NEM_BH, 26, 5, 4);
  nemRect(x + 6, y, NEM_BW - 6, NEM_BH, 4);
  nemRect(x + 6, y, NEM_BW - 6, 2, 3);
  nemRect(x + 6, y + NEM_BH - 2, NEM_BW - 6, 2, 3);
  nemRect(x + 20, y + 4, 4, NEM_BH - 8, 6);
  nemRect(x + 30, y + 4, 4, NEM_BH - 8, 6);
  nemRect(x, y, 8, 11, 6);
  nemRect(x, y + 25, 8, 11, 6);
  nemRect(x + 1, y + 1, 6, 2, 5);
  nemRect(x + 1, y + 26, 6, 2, 5);
  if (j.abierto && j.fin == 0)
  {
    nemRect(x + 2, y + 11, 12, 14, 15);
    nemRect(x + 4, y + 14, 8, 8, (m.fr & 2) ? 9 : 7);
  }
  else
  {
    nemRect(x, y + 11, 8, 14, 6);
    nemRect(x + 2, y + 13, 4, 10, 5);
  }
  if (j.fin > 0 && (m.fr & 2))
    nemRect(x + 10, y + 6, 22, 12, 7);
}

static void nemDibuja()
{
  NemMem &m = *nemM;
  memset(m.fb, 0, sizeof(m.fb));

  // estrellas
  for (int i = 0; i < NEM_NST; i++)
    nemPx(m.es[i].x, m.es[i].y, (uint8_t)(1 + m.es[i].capa));

  // terreno
  for (int x = 0; x < NEM_W; x++)
  {
    int t = m.techo[x], s = m.suelo[x];
    int w = x + m.mundo;
    for (int y = 0; y < t; y++)
      nemPx(x, y, (y == t - 1) ? 13 : (y == t - 2 ? 12 : ((((w * 7) + y * 13) & 15) == 0 ? 12 : 11)));
    for (int y = NEM_H - s; y < NEM_H; y++)
    {
      int d = y - (NEM_H - s);
      nemPx(x, y, (d == 0) ? 13 : (d == 1 ? 12 : ((((w * 7) + y * 13) & 15) == 0 ? 12 : 11)));
    }
  }

  // enemigos
  for (int i = 0; i < NEM_MAXE; i++)
  {
    NemEn &e = m.en[i];
    if (!e.hp || e.ret)
      continue;
    switch (e.tipo)
    {
    case NEM_T_FAN:
      nemSpr((m.fr & 4) ? NEM_SP_FAN : NEM_SP_FAN2, 9, 7, e.x, e.y, false);
      break;
    case NEM_T_GARUN:
      nemSpr(NEM_SP_GAR, 9, 5, e.x, e.y, false);
      break;
    case NEM_T_RUGAL:
      nemSpr(NEM_SP_RUG, 9, 5, e.x, e.y, false);
      break;
    default:
      nemSpr(NEM_SP_DUC, 7, 5, e.x, e.y, e.flip != 0);
      break;
    }
    if (e.cap && (m.fr & 4)) // el portador de capsula parpadea en naranja
      nemRect(e.x + 3, e.y + 1, 3, 2, 8);
  }

  nemJefeDib();

  // capsulas
  for (int i = 0; i < NEM_MAXC; i++)
    if (m.ca[i].on)
      nemSpr(NEM_SP_CAP, 7, 7, (int)m.ca[i].x, (int)m.ca[i].y, false);

  // balas enemigas
  for (int i = 0; i < NEM_MAXEB; i++)
    if (m.eb[i].on)
    {
      int bx = (int)m.eb[i].x, by = (int)m.eb[i].y;
      nemRect(bx - 1, by - 1, 3, 3, 8);
      nemPx(bx, by, 9);
    }

  // balas de la nave
  for (int i = 0; i < NEM_MAXPB; i++)
  {
    NemPb &b = m.pb[i];
    if (!b.on)
      continue;
    if (b.tipo == 2)
    {
      nemRect(b.x - 20, b.y - 1, 21, 3, 5);
      nemRect(b.x - 20, b.y, 21, 1, 3);
    }
    else if (b.tipo == 1)
      nemRect(b.x - 1, b.y - 1, 3, 3, 9);
    else if (b.tipo == 0)
      nemRect(b.x - 3, b.y - 1, 4, 2, 3);
    else
    {
      nemRect(b.x - 3, b.y - 1, 4, 3, 8);
      nemPx(b.x, b.y, 9);
    }
  }

  // opciones y nave
  if (m.estado == 0)
  {
    for (int i = 0; i < m.opciones; i++)
    {
      int ox, oy;
      nemOpcion(i, ox, oy);
      nemSpr(NEM_SP_OPC, 5, 5, ox + 5, oy + 1, false);
    }
    if (!m.inmune || (m.fr & 2))
    {
      nemSpr(NEM_SP_VIC, 16, 7, (int)m.sx, (int)m.sy, false);
      if (m.fr & 1)
        nemPx((int)m.sx - 1, (int)m.sy + 3, 8);
    }
    if (m.escudo && (m.escudo > 1 || (m.fr & 2)))
    {
      int ex = (int)m.sx + 17, ey = (int)m.sy;
      nemRect(ex, ey - 2, 2, 11, 5);
      nemRect(ex + 1, ey, 1, 7, 3);
      nemRect(ex - 2, ey - 3, 3, 1, 5);
      nemRect(ex - 2, ey + 9, 3, 1, 5);
    }
  }

  // explosiones
  for (int i = 0; i < NEM_MAXX; i++)
  {
    NemExp &x = m.ex[i];
    if (!x.on)
      continue;
    int rr = 2 + (int)x.t * x.r / x.tmax;
    uint8_t col = (x.t * 3 < x.tmax) ? 9 : ((x.t * 3 < x.tmax * 2) ? 8 : 7);
    nemDisco(x.x, x.y, rr, col);
    if (x.t * 3 < x.tmax)
      nemDisco(x.x, x.y, rr / 2, 3);
  }
}

// vuelca el buffer de 4 bits a la pantalla pasando por la paleta
static void nemEmpuja()
{
  NemMem &m = *nemM;
  tft.startWrite();
  tft.setAddrWindow(0, NEM_Y0, NEM_W, NEM_H);
  for (int y = 0; y < NEM_H; y++)
  {
    const uint8_t *s = &m.fb[y * (NEM_W / 2)];
    uint16_t *d = m.linea;
    for (int x = 0; x < NEM_W / 2; x++)
    {
      uint8_t b = s[x];
      d[0] = m.pal[b & 15];
      d[1] = m.pal[b >> 4];
      d += 2;
    }
    tft.pushColors(m.linea, NEM_W, true);
  }
  tft.endWrite();
}

static void nemTexto(bool forzar)
{
  NemMem &m = *nemM;
  char b[64];
  uint32_t rec = (m.puntos > nemRecord) ? m.puntos : nemRecord;
  snprintf(b, sizeof(b), "PTS %06lu   FASE %02u   VIDAS %u   REC %06lu",
           (unsigned long)m.puntos, (unsigned)m.fase, (unsigned)m.vidas, (unsigned long)rec);
  if (!forzar && strcmp(b, m.tTxt) == 0)
    return;
  strcpy(m.tTxt, b);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextDatum(TC_DATUM);
  tft.setTextPadding(312);
  tft.drawString(b, 160, 142);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

// la barra de power-ups de abajo: SPEED, MISSL, DOUBL, LASER, OPTION, ?
static void nemMeter()
{
  NemMem &m = *nemM;
  static const char *const nom[6] = {"SPEED", "MISSL", "DOUBL", "LASER", "OPTION", "  ?  "};
  bool tiene[6] = {m.vel > 0, m.miss != 0, m.doble != 0, m.laser != 0, m.opciones > 0, m.escudo > 0};
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextPadding(0);
  tft.setTextDatum(MC_DATUM);
  for (int i = 0; i < 6; i++)
  {
    int x = 4 + i * 52;
    bool sel = (m.meterPos == i + 1);
    uint16_t fondo = sel ? TFT_YELLOW : TFT_NAVY;
    uint16_t txt = sel ? TFT_BLACK : (tiene[i] ? TFT_GREEN : TFT_WHITE);
    tft.fillRect(x, 153, 50, 14, fondo);
    tft.drawRect(x, 153, 50, 14, sel ? TFT_WHITE : TFT_BLUE);
    tft.setTextColor(txt, fondo);
    tft.drawString(nom[i], x + 25, 160);
  }
  tft.setTextDatum(TL_DATUM);
}

static void nemTextoFin()
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(3);
  tft.setTextColor(TFT_RED, TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("GAME OVER", 160, NEM_Y0 + 56);
  tft.setTextDatum(TL_DATUM);
  tft.setTextSize(1);
}

static void nemPintaTodo()
{
  nemDibuja();
  nemEmpuja();
  nemTexto(true);
  nemMeter();
  nemM->sucioMeter = false;
  if (nemM->estado == 2)
    nemTextoFin();
}

static void nemFrame(unsigned long now)
{
  NemMem &m = *nemM;
  m.fr++;
  if (m.estado == 2)
  {
    if (now - m.finAt >= NEM_FIN_MS)
    {
      nemNueva();
      nemPintaTodo();
    }
    return;
  }
  nemActualiza(now);
  nemDibuja();
  nemEmpuja();
  nemTexto(false);
  if (m.sucioMeter)
  {
    nemMeter();
    m.sucioMeter = false;
  }
  if (m.estado == 2)
    nemTextoFin();
}
// <<< NEMESIS MOTOR

void esp32_2432S028R_NemesisScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!nemM)
  {
    liberaPantallasMem();
    nemM = (NemMem *)malloc(sizeof(NemMem));
    if (!nemM)
    {
      Serial.println("M8AX - Nemesis: No Hay RAM Libre");
      delay(1000);
      return;
    }
    nemNueva();
    redraw = true;
  }
  const int nemMiPantalla = currentDisplayDriver->current_cyclic_screen;
  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    nemPintaTodo();
  }
  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;

  char horaStr[9] = "";
  char lastHora[9] = "";
  char hashStr[16];
  char lastHash[16] = "";

  unsigned long start = millis();
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  unsigned long siguiente = start;
  pongLeds(false);
  nemM->ledOff = 0;

  while (millis() - start < NEM_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil (misma lógica que el Pong) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }
    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }
    if (nemM->ledOff && m8axPlazoVencido(now, nemM->ledOff))
    {
      pongLeds(false);
      nemM->ledOff = 0;
      nemM->ledPrio = 0;
    }

    if (m8axPlazoVencido(now, siguiente))
    {
      nemFrame(now);
      siguiente += NEM_FRAME_MS; // paso fijo: si un fotograma tarda, el siguiente no espera 30 ms mas
      if (m8axPlazoVencido(millis(), siguiente + NEM_FRAME_MS))
        siguiente = millis(); // si va muy atrasado no acumula
    }

    // ---- Hora (izquierda) y hashrate (derecha), arriba como en las demás ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
      uint32_t epoch = (uint32_t)timeClient.getEpochTime();
      struct tm ti_buf;
      m8axGmtime((uint32_t)epoch, &ti_buf);
      struct tm *ti = &ti_buf;
      snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d", ti->tm_hour, ti->tm_min, ti->tm_sec);
      if (strcmp(horaStr, lastHora) != 0 || strcmp(hashStr, lastHash) != 0)
      {
        pongDrawHud(hashStr, horaStr);
        strcpy(lastHora, horaStr);
        strcpy(lastHash, hashStr);
      }
    }
    webAtender();
    delay(2);
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  if (currentDisplayDriver->current_cyclic_screen != nemMiPantalla)
  {
    free(nemM);
    nemM = NULL;
  }

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: CONECTA 4 M8AX - El 4 en raya de toda la vida, tú contra la CPU, para ESP32_2432S028R
 *   --------------------------------------------------------------------------------------------------
 *
 *   Tablero de 7 columnas por 6 filas. Tú juegas con las fichas rojas y la CPU con las amarillas. Tocas la
 *   columna donde quieres soltar la ficha y cae hasta el fondo. Gana el primero que junte cuatro seguidas,
 *   en horizontal, en vertical o en diagonal, y esas cuatro fichas parpadean. Si el tablero se llena sin
 *   que nadie gane, tablas. La primera partida la abres tú y después se van alternando.
 *
 *   A la derecha están los marcadores ( tú, CPU y tablas ) y dos botones: Nivel, que va rotando entre Facil,
 *   Normal y Dificil, y Nueva, para empezar otra partida cuando quieras. Cuando una partida ha terminado,
 *   tocar el tablero también empieza la siguiente. Arriba, igual que en la calculadora: < y > para cambiar
 *   de pantalla, LUZ para apagar y encender la pantalla, y junto a ellos la hora y el hashrate.
 *
 *   La CPU piensa con minimax y poda alfa-beta sobre bitboards ( cada jugador cabe en un número de 64 bits ).
 *   Va mirando una jugada más por delante cada vuelta y se para cuando se le acaba el tiempo, así que siempre
 *   mueve: 0,1 segundos en Facil ( y una de cada cuatro veces tira al azar ), 0,6 en Normal y 1,5 en Dificil.
 *   Si ve que puede ganar ya, gana, y si tú tienes una línea a punto de cerrarse, la tapa.
 *
 *   LEDs: rojo corto al soltar tú la ficha, azul corto cuando la suelta la CPU, verde si ganas, rojo largo si
 *   gana la CPU y los tres a la vez en las tablas.
 *
 *   Memoria: nada de heap, solo unos 60 bytes con la partida. Si cambias de pantalla y vuelves, la partida
 *   sigue donde la dejaste ( mientras no se reinicie el minero ).
 *
 *   Para activarla: pegar este bloque justo antes del array esp32_2432S028RCyclicScreens[] y meter
 *   esp32_2432S028R_Conecta4Screen en ese array. En analiCadaSegundo no hay que añadir nada porque no pide memoria.
 *
 ****************************************************************************************************************/

#define C4_SLICE_MS 5000
#define C4_HH 20 // alto de la cabecera
#define C4_CS 30 // lado de cada casilla
#define C4_X0 4
#define C4_Y0 24
#define C4_PX 222 // donde empieza el panel de la derecha
#define C4_PW 96
#define C4_AZUL 0x0016
#define C4_MARCO 0x041F

struct C4Estado
{
  bool init;
  uint8_t turno;   // 0 = tú, 1 = CPU
  uint8_t fin;     // 0 jugando, 1 ganas tú, 2 gana la CPU, 3 tablas
  uint8_t nivel;   // 0 facil, 1 normal, 2 dificil
  uint8_t empieza; // quién abrió esta partida
  uint8_t jugadas;
  uint16_t marc[3]; // tú, CPU, tablas
  uint64_t fich[2];
  uint64_t cuatro; // casillas de la línea ganadora
};
static C4Estado c4 = {false};

// >>> CONECTA 4 MOTOR
#define C4_GANA 100000
#define C4_INF 1000000

static uint32_t c4Nodos;
static unsigned long c4Limite;
static bool c4Corte;
static const uint8_t C4_ORDEN[7] = {3, 2, 4, 1, 5, 0, 6};

static inline uint64_t c4Fondo(int c) { return 1ULL << (c * 7); }
static inline uint64_t c4Col(int c) { return 0x3FULL << (c * 7); }

static bool c4Cuatro(uint64_t p)
{
  uint64_t m = p & (p >> 7);
  if (m & (m >> 14))
    return true;
  m = p & (p >> 6);
  if (m & (m >> 12))
    return true;
  m = p & (p >> 8);
  if (m & (m >> 16))
    return true;
  m = p & (p >> 1);
  return (m & (m >> 2)) != 0;
}

// todas las casillas que forman alguna linea de 4 ( para hacerlas parpadear )
static uint64_t c4Linea(uint64_t p)
{
  static const uint8_t D[4] = {1, 6, 7, 8};
  uint64_t r = 0;
  for (int i = 0; i < 4; i++)
  {
    int d = D[i];
    uint64_t m = p & (p >> d) & (p >> (2 * d)) & (p >> (3 * d));
    r |= m | (m << d) | (m << (2 * d)) | (m << (3 * d));
  }
  return r;
}

// tres fichas de p y un hueco libre en la misma linea de 4
static int c4Treses(uint64_t p, uint64_t libre)
{
  static const uint8_t D[4] = {1, 6, 7, 8};
  int n = 0;
  for (int i = 0; i < 4; i++)
  {
    int d = D[i];
    uint64_t p1 = p >> d, p2 = p >> (2 * d), p3 = p >> (3 * d);
    uint64_t l1 = libre >> d, l2 = libre >> (2 * d), l3 = libre >> (3 * d);
    n += __builtin_popcountll((p & p1 & p2 & l3) | (libre & p1 & p2 & p3) | (p & l1 & p2 & p3) | (p & p1 & l2 & p3));
  }
  return n;
}

// valor para quien mueve ( yo = sus fichas, todo = fichas de los dos )
static int c4Eval(uint64_t yo, uint64_t todo)
{
  uint64_t el = yo ^ todo;
  uint64_t libre = 0;
  for (int c = 0; c < 7; c++)
    libre |= c4Col(c);
  libre &= ~todo;
  const uint64_t cen = c4Col(3), lat = c4Col(2) | c4Col(4);
  int s = 24 * (c4Treses(yo, libre) - c4Treses(el, libre));
  s += 3 * (__builtin_popcountll(yo & cen) - __builtin_popcountll(el & cen));
  s += __builtin_popcountll(yo & lat) - __builtin_popcountll(el & lat);
  return s;
}

static int c4Neg(uint64_t pos, uint64_t todo, int prof, int alfa, int beta, int ply)
{
  if ((++c4Nodos & 511) == 0 && m8axPlazoVencido(millis(), c4Limite))
    c4Corte = true;
  if (c4Corte)
    return 0;
  if (prof <= 0)
    return c4Eval(pos, todo);

  uint64_t el = pos ^ todo;
  uint64_t nb[7];
  uint64_t forzada = 0;
  int n = 0, nf = 0;
  for (int i = 0; i < 7; i++)
  {
    int c = C4_ORDEN[i];
    if (todo & (1ULL << (c * 7 + 5)))
      continue;
    uint64_t b = (todo + c4Fondo(c)) & c4Col(c);
    if (c4Cuatro(pos | b))
      return C4_GANA - ply;
    if (c4Cuatro(el | b))
    {
      forzada = b;
      nf++;
    }
    nb[n++] = b;
  }
  if (n == 0)
    return 0;
  if (nf >= 2)
    return -(C4_GANA - ply - 1);
  if (nf == 1)
  {
    nb[0] = forzada;
    n = 1;
  }

  int mejor = -C4_INF;
  for (int i = 0; i < n; i++)
  {
    int v = -c4Neg(el, todo | nb[i], prof - 1, -beta, -alfa, ply + 1);
    if (c4Corte)
      return 0;
    if (v > mejor)
    {
      mejor = v;
      if (v > alfa)
      {
        alfa = v;
        if (alfa >= beta)
          break;
      }
    }
  }
  return mejor;
}

// columna que juega la CPU. nivel 0 facil, 1 normal, 2 dificil
static int c4Piensa(uint64_t yo, uint64_t el, int nivel)
{
  static const uint8_t PROF[3] = {2, 5, 14};
  static const uint16_t MS[3] = {120, 600, 1500};
  uint64_t todo = yo | el;
  int libres[7], nl = 0;
  for (int i = 0; i < 7; i++)
    if (!(todo & (1ULL << (C4_ORDEN[i] * 7 + 5))))
      libres[nl++] = C4_ORDEN[i];
  if (nl <= 1)
    return nl ? libres[0] : 3;
  if (nivel == 0 && (esp_random() & 3) == 0)
    return libres[esp_random() % nl];

  c4Limite = millis() + MS[nivel];
  c4Nodos = 0;
  c4Corte = false;
  int mejor = libres[0];
  for (int prof = 1; prof <= PROF[nivel]; prof++)
  {
    int ord[7], no = 0;
    ord[no++] = mejor;
    for (int i = 0; i < nl; i++)
      if (libres[i] != mejor)
        ord[no++] = libres[i];
    int mc = -1, mv = -C4_INF, alfa = -C4_INF;
    for (int k = 0; k < no; k++)
    {
      int c = ord[k];
      uint64_t b = (todo + c4Fondo(c)) & c4Col(c);
      if (c4Cuatro(yo | b))
        return c;
      int v = -c4Neg(el, todo | b, prof - 1, -C4_INF, -alfa, 1);
      if (c4Corte)
        break;
      if (v > mv)
      {
        mv = v;
        mc = c;
        if (v > alfa)
          alfa = v;
      }
    }
    if (c4Corte)
      break;
    mejor = mc;
    if (mv >= C4_GANA - 100 || mv <= -C4_GANA + 100)
      break;
  }
  return mejor;
}

static void c4Celda(int c, int r, int quien, bool resalta)
{
  int x = C4_X0 + c * C4_CS, y = C4_Y0 + (5 - r) * C4_CS;
  int cx = x + C4_CS / 2, cy = y + C4_CS / 2;
  tft.fillRect(x, y, C4_CS, C4_CS, C4_AZUL);
  if (quien == 0)
  {
    tft.fillCircle(cx, cy, 12, TFT_BLACK);
    return;
  }
  uint16_t col = quien == 1 ? TFT_RED : TFT_YELLOW;
  uint16_t borde = quien == 1 ? 0xA000 : 0xBD80;
  tft.fillCircle(cx, cy, 12, borde);
  tft.fillCircle(cx, cy, 10, col);
  tft.fillCircle(cx - 3, cy - 3, 3, quien == 1 ? 0xFC10 : 0xFFF0);
  if (resalta)
  {
    tft.drawCircle(cx, cy, 13, TFT_WHITE);
    tft.drawCircle(cx, cy, 14, TFT_WHITE);
  }
}

static int c4Dueno(int c, int r)
{
  uint64_t b = 1ULL << (c * 7 + r);
  if (c4.fich[0] & b)
    return 1;
  if (c4.fich[1] & b)
    return 2;
  return 0;
}

static void c4PintaTablero()
{
  tft.fillRect(C4_X0 - 3, C4_Y0 - 3, 7 * C4_CS + 6, 6 * C4_CS + 6, C4_MARCO);
  for (int c = 0; c < 7; c++)
    for (int r = 0; r < 6; r++)
      c4Celda(c, r, c4Dueno(c, r), false);
}

static void c4Ganadoras(bool on)
{
  for (int c = 0; c < 7; c++)
    for (int r = 0; r < 6; r++)
      if (c4.cuatro & (1ULL << (c * 7 + r)))
        c4Celda(c, r, c4Dueno(c, r), on);
}

static void c4Mensaje(const char *t, uint16_t col)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextColor(col, TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.setTextPadding(320);
  tft.drawString(t, 160, 226);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

static void c4Marcadores()
{
  char b[20];
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(3);
  tft.setTextPadding(C4_PW - 8);
  snprintf(b, sizeof(b), "%u", c4.marc[0]);
  tft.drawString(b, C4_PX + 6, 44);
  snprintf(b, sizeof(b), "%u", c4.marc[1]);
  tft.drawString(b, C4_PX + 6, 94);
  tft.setTextSize(1);
  tft.setTextPadding(C4_PW);
  snprintf(b, sizeof(b), "Tablas: %u", c4.marc[2]);
  tft.drawString(b, C4_PX + 6, 126);
  tft.setTextPadding(0);
}

static void c4BotonNivel()
{
  static const char *const N[3] = {"Facil", "Normal", "Dificil"};
  static const uint16_t C[3] = {0x03E0, 0xFD20, 0xB000};
  tft.fillRoundRect(C4_PX, 140, C4_PW, 26, 5, C[c4.nivel]);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextPadding(0);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_WHITE, C[c4.nivel]);
  tft.drawString(N[c4.nivel], C4_PX + C4_PW / 2, 153);
  tft.setTextDatum(TL_DATUM);
}

static void c4Cab(const char *hash, const char *hora)
{
  char b[24];
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextPadding(56);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString(hora, 102, 7);
  snprintf(b, sizeof(b), "%s KH/s", hash);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextPadding(90);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(b, 250, 7);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

static void c4Hora(char *o)
{
  uint32_t epoch = (uint32_t)timeClient.getEpochTime();
  struct tm ti_buf;
  m8axGmtime((uint32_t)epoch, &ti_buf);
  struct tm *ti = &ti_buf;
  snprintf(o, 9, "%02d:%02d:%02d", ti->tm_hour, ti->tm_min, ti->tm_sec);
}

static void c4TextoTurno()
{
  if (c4.fin == 1)
    c4Mensaje("Has Ganado! Toca Nueva", TFT_GREEN);
  else if (c4.fin == 2)
    c4Mensaje("Gana La CPU! Toca Nueva", TFT_RED);
  else if (c4.fin == 3)
    c4Mensaje("Empate! Toca Nueva", TFT_WHITE);
  else if (c4.turno == 0)
    c4Mensaje("Tu Turno: Elige Columna", TFT_CYAN);
  else
    c4Mensaje("La CPU Piensa...", TFT_YELLOW);
}

static void c4PintaTodo()
{
  tft.fillRect(0, 0, 320, 240, TFT_BLACK);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextPadding(0);
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(2);
  tft.fillRoundRect(2, 1, 44, 18, 4, 0x0416);
  tft.setTextColor(TFT_WHITE, 0x0416);
  tft.drawString("<", 24, 10);
  tft.fillRoundRect(50, 1, 44, 18, 4, 0x0416);
  tft.drawString(">", 72, 10);
  tft.fillRoundRect(256, 1, 62, 18, 4, 0x4208);
  tft.setTextColor(TFT_WHITE, 0x4208);
  tft.drawString("LUZ", 287, 10);
  tft.setTextDatum(TL_DATUM);

  c4PintaTablero();

  tft.fillCircle(C4_PX + 10, 33, 8, TFT_RED);
  tft.fillCircle(C4_PX + 10, 83, 8, TFT_YELLOW);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.drawString("Tu", C4_PX + 26, 26);
  tft.drawString("CPU", C4_PX + 26, 76);
  c4Marcadores();
  c4BotonNivel();
  tft.fillRoundRect(C4_PX, 172, C4_PW, 26, 5, 0x0416);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_WHITE, 0x0416);
  tft.drawString("Nueva", C4_PX + C4_PW / 2, 185);
  tft.setTextDatum(TL_DATUM);
  c4TextoTurno();
}

static void c4Nueva()
{
  c4.fich[0] = c4.fich[1] = 0;
  c4.cuatro = 0;
  c4.fin = 0;
  c4.jugadas = 0;
  c4.empieza ^= 1;
  c4.turno = c4.empieza;
}

static void c4Cae(int c, int rFin, int quien)
{
  for (int r = 5; r > rFin; r--)
  {
    c4Celda(c, r, quien, false);
    delay(20);
    c4Celda(c, r, 0, false);
  }
  c4Celda(c, rFin, quien, false);
}

// quien: 1 = tú, 2 = CPU. La columna tiene que tener hueco
static void c4Suelta(int c, int quien)
{
  uint64_t todo = c4.fich[0] | c4.fich[1];
  uint64_t nb = (todo + c4Fondo(c)) & c4Col(c);
  int r = __builtin_ctzll(nb) - c * 7;
  c4Cae(c, r, quien);
  c4.fich[quien - 1] |= nb;
  c4.jugadas++;
  if (quien == 1)
    ledFlash(true, false, false, 30);
  else
    ledFlash(false, false, true, 30);

  if (c4Cuatro(c4.fich[quien - 1]))
  {
    c4.fin = quien;
    c4.cuatro = c4Linea(c4.fich[quien - 1]);
    if (c4.marc[quien - 1] < 999)
      c4.marc[quien - 1]++;
    c4Marcadores();
    c4TextoTurno();
    if (quien == 1)
      ledFlash(false, true, false, 400);
    else
      ledFlash(true, false, false, 400);
  }
  else if (c4.jugadas >= 42)
  {
    c4.fin = 3;
    if (c4.marc[2] < 999)
      c4.marc[2]++;
    c4Marcadores();
    c4TextoTurno();
    ledFlash(true, true, true, 300);
  }
  else
  {
    c4.turno = quien == 1 ? 1 : 0;
    c4TextoTurno();
  }
}

void esp32_2432S028R_Conecta4Screen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!c4.init)
  {
    memset(&c4, 0, sizeof(c4));
    c4.init = true;
    c4.nivel = 1;
    c4.empieza = 1; // c4Nueva lo da la vuelta y abres tú
    c4Nueva();
    redraw = true;
  }
  hasChangedScreen = false;
  if (redraw)
    c4PintaTodo();

  char hashStr[16], horaStr[9];
  char lastHash[16] = "";
  snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
  c4Hora(horaStr);
  c4Cab(hashStr, horaStr);
  strcpy(lastHash, hashStr);

  int16_t t_x, t_y;
  bool wasDown = touch.getXY(t_x, t_y); // si venimos de un toque, no cuenta
  bool salir = false, parp = false;
  unsigned long start = millis();
  unsigned long lastTouchChk = 0;
  unsigned long lastMiningUpdate = 0;
  unsigned long lastParp = 0;
  pongLeds(false);

  while (!salir && millis() - start < C4_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil: solo cuenta al pulsar, no mientras se mantiene ----
    if (now - lastTouchChk >= 15)
    {
      lastTouchChk = now;
      bool down = touch.getXY(t_x, t_y);
      if (down && !wasDown)
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (t_y < C4_HH)
        {
          if (t_x < 48)
          {
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
            if (currentDisplayDriver->current_cyclic_screen < 0)
              currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
            salir = true;
          }
          else if (t_x < 96)
          {
            currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
            salir = true;
          }
          else if (t_x >= 250)
          {
            esp32_2432S028R_AlternateScreenState();
          }
        }
        else if (t_x >= C4_PX && t_y >= 140 && t_y < 168)
        {
          c4.nivel = (c4.nivel + 1) % 3;
          c4BotonNivel();
        }
        else if (t_x >= C4_PX && t_y >= 170 && t_y < 200)
        {
          c4Nueva();
          c4PintaTablero();
          c4TextoTurno();
        }
        else if (t_x >= C4_X0 && t_x < C4_X0 + 7 * C4_CS && t_y >= C4_Y0 && t_y < C4_Y0 + 6 * C4_CS + 8)
        {
          if (c4.fin)
          {
            c4Nueva();
            c4PintaTablero();
            c4TextoTurno();
          }
          else if (c4.turno == 0)
          {
            int c = (t_x - C4_X0) / C4_CS;
            if (!((c4.fich[0] | c4.fich[1]) & (1ULL << (c * 7 + 5))))
              c4Suelta(c, 1);
            else
              ledFlash(true, false, false, 120); // columna llena
          }
        }
      }
      wasDown = down;
    }

    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    // ---- Le toca a la CPU ----
    if (!salir && c4.fin == 0 && c4.turno == 1)
    {
      unsigned long t0 = millis();
      int col = c4Piensa(c4.fich[1], c4.fich[0], c4.nivel);
      while (millis() - t0 < 450) // que no parezca instantáneo
      {
        webAtender();
        delay(5);
      }
      c4Suelta(col, 2);
      wasDown = touch.getXY(t_x, t_y); // lo que tocaras mientras pensaba no vale
    }

    // ---- Parpadeo de la línea ganadora ----
    if (c4.fin == 1 || c4.fin == 2)
    {
      if (now - lastParp >= 350)
      {
        lastParp = now;
        parp = !parp;
        c4Ganadoras(parp);
      }
    }

    // ---- Hora y hashrate, cada segundo ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
      c4Hora(horaStr);
      c4Cab(hashStr, horaStr);
    }
    webAtender();
    delay(8);
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
  previousTouchMillis = millis(); // que DoLedStuff no se coma un toque justo entre tandas

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

// ---------------------------------------------------------------------------------------------------------
//  ACUARIO
// ---------------------------------------------------------------------------------------------------------

#define AQ_TOP 28    // arriba quedan 28 px negros para la hora y el hashrate
#define AQ_BOT 170   // el agua llega hasta la barra de precios
#define AQ_SANDY 153 // altura media de la arena
#define AQ_CRABY 162 // por donde pasea el cangrejo
#define AQ_YMIN 48   // los peces nadan entre estas dos alturas
#define AQ_YMAX 126
#define AQ_NFISH 7  // peces ( baja a 5 si quieres aun mas fluidez )
#define AQ_NBUB 9   // burbujas
#define AQ_NPLANT 6 // algas
#define AQ_SLICE_MS 5000
#define AQ_FRAME_MS 33  // ms entre fotogramas de peces y burbujas
#define AQ_PLANT_MS 110 // ms entre fotogramas del vaiven de las algas

#define AQ_RGB(r, g, b) ((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)))

// a,b = semiejes del cuerpo | tl = largo de cola | th = media altura de la cola | fh = alto de aletas
struct AqSp
{
  uint8_t a, b, tl, th, fh;
  uint16_t body, belly, fin, tail;
  uint8_t style;
};
static const AqSp AQ_SP[5] = {
    {13, 8, 7, 5, 4, AQ_RGB(255, 140, 0), AQ_RGB(255, 180, 90), AQ_RGB(230, 100, 0), AQ_RGB(255, 140, 0), 0},  // payaso
    {15, 10, 8, 7, 6, AQ_RGB(0, 90, 255), AQ_RGB(0, 120, 255), AQ_RGB(255, 225, 0), AQ_RGB(255, 225, 0), 1},   // cirujano azul
    {12, 9, 6, 5, 5, AQ_RGB(255, 235, 0), AQ_RGB(255, 250, 190), AQ_RGB(255, 225, 0), AQ_RGB(255, 235, 0), 2}, // mariposa
    {8, 3, 4, 3, 2, AQ_RGB(90, 180, 255), AQ_RGB(190, 190, 190), AQ_RGB(230, 0, 0), AQ_RGB(230, 0, 0), 3},     // neon
    {10, 9, 6, 5, 4, AQ_RGB(255, 210, 0), AQ_RGB(255, 255, 255), AQ_RGB(255, 165, 0), AQ_RGB(255, 165, 0), 4}  // globo
};

struct AqFish
{
  float x, y, vx, ty, ph;
  int8_t dir, wag;
  uint8_t sp;
};
struct AqBub
{
  float x, y, sp, ph;
  int16_t cx, cy;
  uint8_t r;
  bool on;
  uint32_t wait;
};
struct AqCrab
{
  float x;
  int8_t dir;
  uint32_t pausa;
};
struct AqPlant
{
  int16_t x;
  uint8_t h;
  uint16_t c1, c2;
};
struct AqRect
{
  int16_t l, t, r, b;
};

static const AqPlant AQ_PL[AQ_NPLANT] = {
    {16, 56, AQ_RGB(0, 120, 40), AQ_RGB(40, 190, 70)},
    {58, 40, AQ_RGB(20, 140, 60), AQ_RGB(90, 210, 90)},
    {122, 62, AQ_RGB(0, 105, 55), AQ_RGB(30, 170, 100)},
    {196, 46, AQ_RGB(30, 150, 30), AQ_RGB(120, 215, 60)},
    {252, 58, AQ_RGB(0, 120, 40), AQ_RGB(40, 190, 70)},
    {298, 42, AQ_RGB(20, 140, 60), AQ_RGB(90, 210, 90)}};

struct AqState
{
  bool init;
  float ph; // fase del vaiven de las algas
  unsigned long lastPlant;
  AqFish fish[AQ_NFISH];
  AqBub bub[AQ_NBUB];
  AqCrab crab;
};
static AqState aq = {false};

static inline uint16_t aqC(int r, int g, int b)
{
  if (r < 0)
    r = 0;
  else if (r > 255)
    r = 255;
  if (g < 0)
    g = 0;
  else if (g > 255)
    g = 255;
  if (b < 0)
    b = 0;
  else if (b > 255)
    b = 255;
  return AQ_RGB(r, g, b);
}

// ---- Un pixel de un pez, calculado con matematicas ( nada de sprites ): ojo, cuerpo, aletas y cola ----
static bool aqFishPix(const AqFish &f, int fx, int fy, int px, int py, uint16_t &col)
{
  const AqSp &s = AQ_SP[f.sp];
  int dx = px - fx;
  int u = f.dir > 0 ? dx : -dx; // u > 0 hacia la cabeza
  int v = py - fy;
  int a = s.a, b = s.b;

  // Ojo
  int ex = (a * 5) / 9, ey = -(b / 4);
  int d2 = (u - ex) * (u - ex) + (v - ey) * (v - ey);
  if (a >= 10)
  {
    if (d2 <= 1)
    {
      col = 0x0000;
      return true;
    }
    if (d2 <= 5)
    {
      col = 0xFFFF;
      return true;
    }
  }
  else if (d2 <= 1)
  {
    col = 0x0000;
    return true;
  }

  // Cuerpo ( elipse )
  if (u * u * b * b + v * v * a * a <= a * a * b * b)
  {
    uint16_t c = s.body;
    switch (s.style)
    {
    case 0: // payaso: dos bandas blancas con borde negro
    {
      int d = abs(u - a / 4);
      int d3 = abs(u + a / 2);
      if (d3 < d)
        d = d3;
      if (d <= 1)
        c = 0xFFFF;
      else if (d == 2)
        c = 0x0000;
      else if (v > b / 2)
        c = s.belly;
      break;
    }
    case 1: // cirujano azul: franja oscura en el lomo
      if (v >= -(b / 2) - 1 && v <= -(b / 2) + 1 && u > -(a / 2) && u < a / 2 + 3)
        c = AQ_RGB(0, 10, 90);
      else if (v > b / 2)
        c = s.belly;
      break;
    case 2: // mariposa: barra negra que cruza el ojo
      if (abs(u - ex) <= 1 && v > -b + 1)
        c = 0x0000;
      else if (v > b / 2)
        c = s.belly;
      break;
    case 3: // neon: franja celeste arriba, roja abajo
      if (v >= -1 && v <= 0 && u > -a + 2 && u < a - 1)
        c = AQ_RGB(0, 255, 255);
      else if (v >= 1)
        c = AQ_RGB(230, 0, 0);
      break;
    default: // globo: barriga blanca y manchitas
      if (v > b / 3)
        c = s.belly;
      else if ((((u + 24) * 17 + (v + 24) * 29) % 13) == 0)
        c = AQ_RGB(200, 90, 0);
      break;
    }
    col = c;
    return true;
  }

  // Aleta dorsal ( triangulo apoyado en el lomo )
  int hw = a / 2, uc = -(a / 8);
  int du = abs(u - uc);
  if (du <= hw)
  {
    int base = (6 * b) / 10;
    int top = base + (((4 * b) / 10 + s.fh) * (hw - du)) / hw;
    int mv = -v;
    if (mv >= base && mv <= top)
    {
      col = s.fin;
      return true;
    }
  }
  // Aleta de la barriga ( mas pequeña )
  int hw2 = a / 3, uc2 = -(a / 4);
  du = abs(u - uc2);
  if (hw2 > 0 && du <= hw2)
  {
    int base = (6 * b) / 10;
    int top = base + (((4 * b) / 10 + s.fh / 2) * (hw2 - du)) / hw2;
    if (v >= base && v <= top)
    {
      col = s.fin;
      return true;
    }
  }

  // Cola con vaiven y muesca en la punta
  int n = (-a + 2) - u;
  int L = s.tl + 2;
  if (n >= 0 && n <= L)
  {
    int cv = (f.wag * n) / L;
    int hh = 1 + ((s.th - 1) * n) / L;
    int dv = abs(v - cv);
    if (dv <= hh && !(n >= s.tl + 1 && dv <= 1))
    {
      col = s.tail;
      return true;
    }
  }
  return false;
}

// ---- Cangrejo ----
static bool aqCrabPix(int cx, int step, int px, int py, uint16_t &col)
{
  int dx = px - cx, dy = py - AQ_CRABY;
  int ax = abs(dx);
  if (ax == 2 && dy >= -6 && dy <= -5) // ojos
  {
    col = (dy == -6) ? 0xFFFF : AQ_RGB(200, 30, 20);
    return true;
  }
  int sx = dx > 0 ? 8 : -8; // pinzas
  int pdx = dx - sx, pdy = dy + 4;
  if (pdx * pdx + pdy * pdy <= 5)
  {
    col = AQ_RGB(240, 70, 40);
    return true;
  }
  if (dx * dx * 16 + dy * dy * 36 <= 576) // caparazon
  {
    col = (dy < -1) ? AQ_RGB(235, 60, 35) : AQ_RGB(190, 35, 25);
    return true;
  }
  if ((ax == 3 || ax == 5) && dy >= 4 && dy <= 5 + (((ax >> 1) + step) & 1)) // patas
  {
    col = AQ_RGB(170, 30, 20);
    return true;
  }
  return false;
}

// ---- Una linea de w pixeles ya compuesta: fondo + algas + cangrejo + peces + burbujas ----
static void aqRow(int x0, int y, int w, uint16_t *buf)
{
  const int x1 = x0 + w;

  // Fondo: degradado de agua con rayos de luz que se apagan con la profundidad, y arena abajo
  {
    int t = ((y - AQ_TOP) * 256) / (AQ_SANDY - AQ_TOP);
    if (t > 256)
      t = 256;
    int r = 40 - ((40 * t) >> 8), g = 150 - ((115 * t) >> 8), b = 200 - ((100 * t) >> 8);
    uint16_t cn = aqC(r, g, b);
    int amt = 16 - (y - AQ_TOP) / 7;
    uint16_t cr = (amt > 0) ? aqC(r + amt / 2, g + amt, b + amt) : cn;
    for (int i = 0; i < w; i++)
    {
      int px = x0 + i;
      if (y >= AQ_SANDY - 1)
      {
        int tw = px & 63;
        if (tw > 31)
          tw = 63 - tw;
        if (y >= AQ_SANDY - 1 + (tw >> 3)) // arena
        {
          int k = y - (AQ_SANDY - 1);
          int n = (px * 37 + y * 91 + px * y) & 31;
          int sr = 214 - k * 4, sg = 190 - k * 4, sb = 128 - k * 3;
          if (n == 0)
          {
            sr -= 45;
            sg -= 45;
            sb -= 40;
          }
          else if (n == 1)
          {
            sr += 25;
            sg += 25;
            sb += 25;
          }
          buf[i] = aqC(sr, sg, sb);
        }
        else
          buf[i] = cn;
      }
      else
      {
        int ph = (px + ((y * 3) >> 2)) & 127;
        buf[i] = (ph < 20 || (ph >= 64 && ph < 78)) ? cr : cn;
      }
    }
  }

  // Algas ( dos hojas por mata, se mecen con aq.ph )
  for (int p = 0; p < AQ_NPLANT; p++)
  {
    const AqPlant &pl = AQ_PL[p];
    int hh = (AQ_SANDY + 3) - y;
    if (hh < 0 || hh >= pl.h)
      continue;
    if (x1 <= pl.x - 16 || x0 >= pl.x + 20)
      continue;
    for (int k = 0; k < 2; k++)
    {
      int H = k ? (pl.h * 3) / 4 : pl.h;
      if (hh >= H)
        continue;
      float cx = pl.x + (k ? 8 : 0) + sinf(aq.ph + hh * 0.085f + pl.x * 0.05f + k * 1.7f) * (hh * 0.11f);
      int ci = (int)cx;
      int th = 1 + ((H - hh) * 2) / H;
      int xa = ci - th, xb = ci + th;
      if (xa < x0)
        xa = x0;
      if (xb > x1 - 1)
        xb = x1 - 1;
      for (int xx = xa; xx <= xb; xx++)
        buf[xx - x0] = (xx >= ci) ? pl.c1 : pl.c2;
    }
  }

  // Cangrejo
  {
    int cx = (int)aq.crab.x;
    if (y >= AQ_CRABY - 9 && y <= AQ_CRABY + 8 && x1 > cx - 14 && x0 < cx + 15)
    {
      int step = (cx / 3) & 1;
      int xa = cx - 14 < x0 ? x0 : cx - 14, xb = cx + 14 > x1 - 1 ? x1 - 1 : cx + 14;
      uint16_t c;
      for (int xx = xa; xx <= xb; xx++)
        if (aqCrabPix(cx, step, xx, y, c))
          buf[xx - x0] = c;
    }
  }

  // Peces
  for (int i = 0; i < AQ_NFISH; i++)
  {
    const AqFish &f = aq.fish[i];
    const AqSp &s = AQ_SP[f.sp];
    int W = s.a + s.tl + 3, H = s.b + s.fh + 2;
    int fx = (int)f.x, fy = (int)f.y;
    if (y < fy - H || y > fy + H || x1 <= fx - W || x0 > fx + W)
      continue;
    int xa = fx - W < x0 ? x0 : fx - W, xb = fx + W > x1 - 1 ? x1 - 1 : fx + W;
    uint16_t c;
    for (int xx = xa; xx <= xb; xx++)
      if (aqFishPix(f, fx, fy, xx, y, c))
        buf[xx - x0] = c;
  }

  // Burbujas ( por encima de todo )
  for (int i = 0; i < AQ_NBUB; i++)
  {
    const AqBub &q = aq.bub[i];
    if (!q.on)
      continue;
    int r = q.r;
    if (y < q.cy - r - 1 || y > q.cy + r + 1 || x1 <= q.cx - r - 1 || x0 > q.cx + r + 1)
      continue;
    int xa = q.cx - r - 1 < x0 ? x0 : q.cx - r - 1, xb = q.cx + r + 1 > x1 - 1 ? x1 - 1 : q.cx + r + 1;
    for (int xx = xa; xx <= xb; xx++)
    {
      int dx = xx - q.cx, dy = y - q.cy, dd = dx * dx + dy * dy;
      if (r == 1)
      {
        if (dd <= 1)
          buf[xx - x0] = 0xFFFF;
      }
      else if (dx == -1 && dy == -1)
        buf[xx - x0] = 0xFFFF;
      else if (dd <= r * r + 1 && dd >= (r - 1) * (r - 1))
        buf[xx - x0] = AQ_RGB(190, 240, 255);
    }
  }
}

// Repinta un rectangulo [x0,x1) x [y0,y1) linea a linea. Cada pixel se escribe UNA vez con su color final,
// asi que no hay parpadeo y no hace falta ningun sprite: solo un buffer de 128 bytes en la pila.
static void aqRect(int x0, int y0, int x1, int y1)
{
  if (x0 < 0)
    x0 = 0;
  if (x1 > 320)
    x1 = 320;
  if (y0 < AQ_TOP)
    y0 = AQ_TOP;
  if (y1 > AQ_BOT)
    y1 = AQ_BOT;
  if (x0 >= x1 || y0 >= y1)
    return;
  uint16_t buf[64];
  tft.startWrite();
  for (int y = y0; y < y1; y++)
    for (int x = x0; x < x1; x += 64)
    {
      int w = x1 - x;
      if (w > 64)
        w = 64;
      aqRow(x, y, w, buf);
      tft.setAddrWindow(x, y, w, 1);
      tft.pushColors(buf, w, true);
    }
  tft.endWrite();
}

static inline void aqAdd(AqRect &d, int l, int t, int r, int b)
{
  if (d.l >= d.r)
  {
    d.l = l;
    d.t = t;
    d.r = r;
    d.b = b;
    return;
  }
  if (l < d.l)
    d.l = l;
  if (t < d.t)
    d.t = t;
  if (r > d.r)
    d.r = r;
  if (b > d.b)
    d.b = b;
}

static void aqFishBox(const AqFish &f, int &l, int &t, int &r, int &b)
{
  const AqSp &s = AQ_SP[f.sp];
  int W = s.a + s.tl + 3, H = s.b + s.fh + 2;
  l = (int)f.x - W;
  r = (int)f.x + W + 1;
  t = (int)f.y - H;
  b = (int)f.y + H + 1;
}

static void aqFishNew(AqFish &f, uint8_t sp, bool inicial)
{
  const AqSp &s = AQ_SP[sp];
  int W = s.a + s.tl + 3;
  f.sp = sp;
  f.dir = (esp_random() & 1) ? 1 : -1;
  f.vx = (sp == 3 ? 0.9f : 0.35f) + (esp_random() % 100) * (sp == 3 ? 0.007f : 0.008f);
  f.y = AQ_YMIN + esp_random() % (AQ_YMAX - AQ_YMIN);
  f.ty = f.y;
  f.ph = (esp_random() % 628) / 100.0f;
  f.wag = 0;
  if (inicial)
    f.x = esp_random() % 320;
  else
    f.x = f.dir > 0 ? -W - 2 : 320 + W + 2;
}

static void aqInit()
{
  for (int i = 0; i < AQ_NFISH; i++)
    aqFishNew(aq.fish[i], i < 5 ? i : (i == 5 ? 3 : 0), true);
  for (int i = 0; i < AQ_NBUB; i++)
  {
    aq.bub[i].on = false;
    aq.bub[i].wait = millis() + esp_random() % 4000;
  }
  aq.crab.x = 60 + esp_random() % 200;
  aq.crab.dir = (esp_random() & 1) ? 1 : -1;
  aq.crab.pausa = millis();
  aq.ph = 0;
  aq.lastPlant = 0;
  aq.init = true;
}

// Un fotograma: mueve todo y repinta solo lo que ha cambiado ( caja vieja + caja nueva de cada cosa )
static void aqFrame(unsigned long now)
{
  AqRect d[AQ_NFISH + AQ_NBUB + 1 + AQ_NPLANT];
  int nd = 0;

  // Peces
  for (int i = 0; i < AQ_NFISH; i++)
  {
    AqFish &f = aq.fish[i];
    AqRect r = {0, 0, 0, 0};
    int l, t, rr, b;
    aqFishBox(f, l, t, rr, b);
    aqAdd(r, l, t, rr, b);
    f.x += f.dir * f.vx;
    float dy = f.ty - f.y;
    f.y += constrain(dy * 0.04f, -0.3f, 0.3f);
    if (fabsf(dy) < 1.5f && (esp_random() % 400) == 0)
      f.ty = AQ_YMIN + esp_random() % (AQ_YMAX - AQ_YMIN);
    f.ph += 0.22f + f.vx * 0.3f;
    f.wag = (int)(sinf(f.ph) * 3.4f);
    const AqSp &s = AQ_SP[f.sp];
    int W = s.a + s.tl + 3;
    if ((f.dir > 0 && f.x > 320 + W + 6) || (f.dir < 0 && f.x < -W - 6))
      aqFishNew(f, f.sp, false);
    aqFishBox(f, l, t, rr, b);
    aqAdd(r, l, t, rr, b);
    d[nd++] = r;
  }

  // Burbujas
  for (int i = 0; i < AQ_NBUB; i++)
  {
    AqBub &q = aq.bub[i];
    AqRect r = {0, 0, 0, 0};
    if (q.on)
      aqAdd(r, q.cx - q.r - 1, q.cy - q.r - 1, q.cx + q.r + 2, q.cy + q.r + 2);
    if (!q.on)
    {
      if (m8axPlazoVencido(now, q.wait))
      {
        q.on = true;
        q.x = 8 + esp_random() % 304;
        q.y = AQ_SANDY - 3;
        q.r = 1 + esp_random() % 3;
        q.sp = 0.5f + (esp_random() % 100) * 0.009f;
        q.ph = (esp_random() % 628) / 100.0f;
        q.cx = (int)q.x;
        q.cy = (int)q.y;
      }
    }
    else
    {
      q.y -= q.sp;
      q.ph += 0.13f;
      q.cx = (int)(q.x + sinf(q.ph) * 3.0f);
      q.cy = (int)q.y;
      if (q.cy < AQ_TOP + q.r + 2)
      {
        q.on = false;
        q.wait = now + esp_random() % 3000;
      }
    }
    if (q.on)
      aqAdd(r, q.cx - q.r - 1, q.cy - q.r - 1, q.cx + q.r + 2, q.cy + q.r + 2);
    d[nd++] = r;
  }

  // Cangrejo
  {
    AqCrab &c = aq.crab;
    AqRect r = {0, 0, 0, 0};
    aqAdd(r, (int)c.x - 15, AQ_CRABY - 10, (int)c.x + 16, AQ_CRABY + 9);
    if (m8axPlazoVencido(now, c.pausa))
    {
      c.x += c.dir * 0.45f;
      if (c.x < 18)
      {
        c.x = 18;
        c.dir = 1;
      }
      else if (c.x > 302)
      {
        c.x = 302;
        c.dir = -1;
      }
      if ((esp_random() % 500) == 0)
        c.pausa = now + 800 + esp_random() % 2500;
      if ((esp_random() % 900) == 0)
        c.dir = -c.dir;
    }
    aqAdd(r, (int)c.x - 15, AQ_CRABY - 10, (int)c.x + 16, AQ_CRABY + 9);
    d[nd++] = r;
  }

  // Algas
  if (now - aq.lastPlant >= AQ_PLANT_MS)
  {
    aq.lastPlant = now;
    aq.ph += 0.10f;
    for (int p = 0; p < AQ_NPLANT; p++)
    {
      AqRect r = {0, 0, 0, 0};
      aqAdd(r, AQ_PL[p].x - 16, (AQ_SANDY + 3) - AQ_PL[p].h - 1, AQ_PL[p].x + 20, AQ_SANDY + 4);
      d[nd++] = r;
    }
  }

  // Ya esta todo movido: ahora se pinta
  for (int i = 0; i < nd; i++)
    if (d[i].l < d[i].r)
      aqRect(d[i].l, d[i].t, d[i].r, d[i].b);
}

#define AQ_LED_MS 4000 // duracion de una respiracion completa (sube y baja), en ms
#define AQ_LED_MAX 255 // brillo maximo del rojo (0-255); baja el numero si te molesta de noche

// Respiracion del LED rojo: sube y baja suave. El cuadrado del seno compensa que el ojo ve mal los tonos bajos
static uint8_t aqBrillo(unsigned long now)
{
  float t = (float)(now % AQ_LED_MS) / (float)AQ_LED_MS;
  float s = 0.5f - 0.5f * cosf(t * 6.2831853f);
  return (uint8_t)(s * s * AQ_LED_MAX);
}

void esp32_2432S028R_AcuarioScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!aq.init)
  {
    aqInit();
    redraw = true;
  }
  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    aqRect(0, AQ_TOP, 320, AQ_BOT);
  }
  printPoolData(); // barra de precios de abajo (solo se repinta cuando toca)
  hasChangedScreen = false;

  char horaStr[9] = "";
  char lastHora[9] = "";
  char hashStr[16];
  char lastHash[16] = "";
  snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());

  unsigned long start = millis();
  unsigned long lastMiningUpdate = 0;
  unsigned long lastTouchChk = 0;
  unsigned long lastFrame = 0;
  const int aqIdx = currentDisplayDriver->current_cyclic_screen;
  unsigned long lastLed = 0;
  ledSet(LED_PIN_G, 2, 0);
  ledSet(LED_PIN_B, 3, 0);

  while (millis() - start < AQ_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Tactil (igual que Pong / Life / Lluvia) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    // ---- Peces, burbujas, cangrejo y algas ----
    if (now - lastFrame >= AQ_FRAME_MS)
    {
      lastFrame = now;
      aqFrame(now);
    }

    // ---- LED rojo respirando ----
    if (now - lastLed >= 20)
    {
      lastLed = now;
      ledSet(LED_PIN, 1, aqBrillo(now));
    }

    // ---- Hora (izquierda) y hashrate (derecha), arriba como en las demas ----
    if (now - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = now;
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
      uint32_t epoch = (uint32_t)timeClient.getEpochTime();
      struct tm ti_buf;
      m8axGmtime((uint32_t)epoch, &ti_buf);
      struct tm *ti = &ti_buf;
      snprintf(horaStr, sizeof(horaStr), "%02d:%02d:%02d", ti->tm_hour, ti->tm_min, ti->tm_sec);
      if (strcmp(horaStr, lastHora) != 0 || strcmp(hashStr, lastHash) != 0)
      {
        pongDrawHud(hashStr, horaStr);
        strcpy(lastHora, horaStr);
        strcpy(lastHash, hashStr);
      }
    }
    webAtender();
    delay(2);
  }

  if (currentDisplayDriver->current_cyclic_screen != aqIdx)
    ledsLibres(); // si nos vamos a otra pantalla, se sueltan y apagan los LEDs; si seguimos aqui, sigue respirando
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

// ---------------------------------------------------------------------------------------------------------
//  SIMON ( repite la secuencia de colores )
// ---------------------------------------------------------------------------------------------------------
//  Pulsa JUGAR, mira la secuencia y repitela tocando los colores. Cada acierto añade un color mas.
//  Tienes 10 segundos para cada toque. Arriba: < y > cambian de pantalla y LUZ apaga o enciende.
//  Memoria: nada de heap, unos 110 bytes fijos. El record dura hasta que se reinicie el minero.
// ---------------------------------------------------------------------------------------------------------

#define SMN_SLICE_MS 5000
#define SMN_MAX 100      // colores como mucho
#define SMN_TIEMPO 10000 // ms para pulsar cada color
#define SMN_W 110        // ancho de cada boton de color
#define SMN_H 106        // alto de cada boton de color
#define SMN_PX 230       // donde empieza el panel de la derecha
#define SMN_PW 88

enum
{
  SMN_PARADO,
  SMN_PAUSA,
  SMN_MUESTRA,
  SMN_TURNO,
  SMN_BIEN,
  SMN_FIN
};

struct SmnEstado
{
  uint8_t fase;
  uint8_t largo;    // colores de la secuencia actual
  uint8_t paso;     // por cual vamos
  uint8_t record;   // secuencia mas larga completada
  uint8_t motivo;   // 0 fallo, 1 sin tiempo, 2 completado
  uint8_t correcto; // el color que tocaba, para ensenarlo al fallar
  uint8_t luz;      // 0 = ninguno encendido, 1 a 4 = color encendido
  uint8_t parpadeos;
  uint32_t t; // millis del ultimo cambio
  uint8_t sec[SMN_MAX];
};
static SmnEstado smn; // empieza todo a cero = SMN_PARADO

//                                    verde   rojo    amarillo azul
static const uint16_t SMN_OFF[4] = {0x0320, 0x6800, 0x7BC0, 0x000E};
static const uint16_t SMN_ON[4] = {0x07E0, 0xF800, 0xFFE0, 0x3CDF};

static void smnLed(int p) // LED RGB del mismo color que el boton
{
  digitalWrite(LED_PIN, (p == 1 || p == 2) ? LOW : HIGH);
  digitalWrite(LED_PIN_G, (p == 0 || p == 2) ? LOW : HIGH);
  digitalWrite(LED_PIN_B, (p == 3) ? LOW : HIGH);
}

static void smnPad(int p, bool encendido)
{
  int x = 2 + (p & 1) * (SMN_W + 4);
  int y = 23 + (p >> 1) * (SMN_H + 3);
  tft.fillRoundRect(x, y, SMN_W, SMN_H, 14, encendido ? SMN_ON[p] : SMN_OFF[p]);
  tft.drawRoundRect(x, y, SMN_W, SMN_H, 14, encendido ? TFT_WHITE : TFT_DARKGREY);
  if (encendido)
    tft.drawRoundRect(x + 1, y + 1, SMN_W - 2, SMN_H - 2, 13, TFT_WHITE);
}

static void smnApaga()
{
  if (smn.luz)
  {
    smnPad(smn.luz - 1, false);
    smn.luz = 0;
  }
  pongLeds(false);
}

static void smnEnciende(int p)
{
  smnApaga();
  smn.luz = p + 1;
  smnPad(p, true);
  smnLed(p);
}

static void smnPanel(const char *texto, int y, uint8_t tam, uint16_t color)
{
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(tam);
  tft.setTextPadding(SMN_PW);
  tft.setTextColor(color, TFT_BLACK);
  tft.drawString(texto, SMN_PX + SMN_PW / 2, y);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

static void smnMarcadores()
{
  char b[8];
  snprintf(b, sizeof(b), "%u", (unsigned)smn.largo);
  smnPanel(b, 70, 3, TFT_WHITE);
  snprintf(b, sizeof(b), "%u", (unsigned)smn.record);
  smnPanel(b, 122, 3, TFT_YELLOW);
}

static void smnMensaje()
{
  char b[16];
  const char *l1 = "Pulsa", *l2 = "JUGAR";
  uint16_t color = TFT_CYAN;
  if (smn.fase == SMN_PAUSA || smn.fase == SMN_MUESTRA)
  {
    l1 = "Atento...";
    l2 = "Mira";
    color = TFT_YELLOW;
  }
  else if (smn.fase == SMN_TURNO)
  {
    snprintf(b, sizeof(b), "%u de %u", (unsigned)smn.paso, (unsigned)smn.largo);
    l1 = "Tu Turno";
    l2 = b;
    color = TFT_GREEN;
  }
  else if (smn.fase == SMN_BIEN)
  {
    l1 = "Muy Bien!";
    l2 = "";
    color = TFT_GREEN;
  }
  else if (smn.fase == SMN_FIN)
  {
    l1 = smn.motivo == 0 ? "Fallaste!" : (smn.motivo == 1 ? "Sin Tiempo!" : "Perfecto!");
    l2 = "Pulsa JUGAR";
    color = smn.motivo == 2 ? TFT_GREEN : TFT_RED;
  }
  smnPanel(l1, 154, 1, color);
  smnPanel(l2, 170, 1, color);
}

static void smnPintaTodo()
{
  tft.fillRect(0, 0, 320, 240, TFT_BLACK);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextPadding(0);
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(2);
  tft.fillRoundRect(2, 1, 44, 18, 4, 0x0416);
  tft.setTextColor(TFT_WHITE, 0x0416);
  tft.drawString("<", 24, 10);
  tft.fillRoundRect(50, 1, 44, 18, 4, 0x0416);
  tft.drawString(">", 72, 10);
  tft.fillRoundRect(256, 1, 62, 18, 4, 0x4208);
  tft.setTextColor(TFT_WHITE, 0x4208);
  tft.drawString("LUZ", 287, 10);

  for (int p = 0; p < 4; p++)
    smnPad(p, false);
  smn.luz = 0;

  smnPanel("SIMON", 32, 2, TFT_MAGENTA);
  smnPanel("Nivel", 50, 1, TFT_LIGHTGREY);
  smnPanel("Record", 102, 1, TFT_LIGHTGREY);
  smnMarcadores();
  smnMensaje();

  tft.fillRoundRect(SMN_PX, 190, SMN_PW, 46, 8, 0x0416);
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, 0x0416);
  tft.drawString("JUGAR", SMN_PX + SMN_PW / 2, 213);
  tft.setTextDatum(TL_DATUM);
}

// anade un color a la secuencia y la vuelve a ensenar
static void smnSiguiente()
{
  smn.sec[smn.largo++] = esp_random() & 3;
  smn.paso = 0;
  smn.fase = SMN_PAUSA;
  smnMarcadores();
  smnMensaje();
  smn.t = millis();
}

static void smnNueva()
{
  smnApaga();
  smn.largo = 0;
  smnSiguiente();
}

static void smnTermina(uint8_t motivo)
{
  smnApaga();
  smn.fase = SMN_FIN;
  smn.motivo = motivo;
  smn.parpadeos = motivo == 2 ? 6 : 0;
  smnMensaje();
  if (motivo == 2)
    ledFlash(false, true, false, 600);
  else
    ledFlash(true, false, false, 400);
  smn.t = millis();
}

static void smnPulsa(int p)
{
  if (smn.fase != SMN_TURNO)
    return;
  if (p != smn.sec[smn.paso])
  {
    smn.correcto = smn.sec[smn.paso];
    smnTermina(0);
    return;
  }
  smnEnciende(p);
  smn.t = millis();
  smn.paso++;
  if (smn.paso < smn.largo)
  {
    smnMensaje();
    return;
  }
  if (smn.largo > smn.record)
  {
    smn.record = smn.largo;
    smnMarcadores();
  }
  if (smn.largo >= SMN_MAX)
    smnTermina(2);
  else
  {
    smn.fase = SMN_BIEN;
    smnMensaje();
  }
}

// lo que pasa solo con el tiempo
static void smnAvanza()
{
  uint32_t dt = millis() - smn.t;
  uint32_t on = smn.largo <= 5 ? 420 : (smn.largo <= 12 ? 320 : 230); // cada vez mas rapido
  uint32_t off = on / 3 + 40;

  switch (smn.fase)
  {
  case SMN_PAUSA:
    if (dt >= 800)
    {
      smn.fase = SMN_MUESTRA;
      smn.paso = 0;
      smnEnciende(smn.sec[0]);
      smn.t = millis();
    }
    break;

  case SMN_MUESTRA:
    if (smn.luz && dt >= on)
    {
      smnApaga();
      smn.paso++;
      smn.t = millis();
    }
    else if (!smn.luz && dt >= off)
    {
      if (smn.paso < smn.largo)
        smnEnciende(smn.sec[smn.paso]);
      else
      {
        smn.paso = 0;
        smn.fase = SMN_TURNO;
        smnMensaje();
      }
      smn.t = millis();
    }
    break;

  case SMN_TURNO:
    if (smn.luz && dt >= 250)
      smnApaga();
    if (dt >= SMN_TIEMPO)
    {
      smn.correcto = smn.sec[smn.paso];
      smnTermina(1);
    }
    break;

  case SMN_BIEN:
    if (dt >= 350)
    {
      smnApaga();
      smnSiguiente();
    }
    break;

  case SMN_FIN: // parpadea tres veces el color que tocaba
    if (smn.parpadeos < 6 && dt >= 280)
    {
      if (smn.parpadeos & 1)
        smnApaga();
      else
        smnEnciende(smn.correcto);
      smn.parpadeos++;
      smn.t = millis();
    }
    break;
  }
}

void esp32_2432S028R_SimonScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  ledsLibres(); // suelta el PWM de los LEDs para poder usarlos aqui

  bool redraw = hasChangedScreen;
  hasChangedScreen = false;
  if (redraw)
  {
    // si volvemos con una partida a medias, se ensena otra vez la secuencia
    if (smn.fase == SMN_BIEN)
    {
      smn.sec[smn.largo++] = esp_random() & 3;
      smn.fase = SMN_PAUSA;
    }
    else if (smn.fase == SMN_MUESTRA || smn.fase == SMN_TURNO)
      smn.fase = SMN_PAUSA;
    smn.paso = 0;
    smn.parpadeos = 6;
    smnPintaTodo();
    smn.t = millis();
  }
  else if (smn.luz)
    smnLed(smn.luz - 1);

  char hashStr[16], horaStr[9];
  snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
  c4Hora(horaStr);
  c4Cab(hashStr, horaStr);

  int16_t t_x, t_y;
  unsigned long start = millis();
  unsigned long ultimoAbajo = touch.getXY(t_x, t_y) ? start : start - 1000; // si venimos de un toque, no cuenta
  unsigned long lastTouchChk = 0;
  unsigned long lastMiningUpdate = start;
  bool salir = false;

  while (!salir)
  {
    unsigned long now = millis();

    // fin de la tanda, pero sin cortar una luz ni mientras estas pulsando seguido
    bool ocupado = smn.luz || (smn.fase == SMN_TURNO && now - smn.t < 2000);
    if (now - start >= SMN_SLICE_MS && (!ocupado || now - start >= 4 * SMN_SLICE_MS))
      break;

    // ---- Tactil: solo cuenta al pulsar ( con antirrebote ) ----
    if (now - lastTouchChk >= 15)
    {
      lastTouchChk = now;
      if (touch.getXY(t_x, t_y))
      {
        bool nuevo = now - ultimoAbajo > 60;
        ultimoAbajo = now;
        if (nuevo)
        {
          previousTouchMillis = now;
          autoPantallas = false;
          bloqueAvisoActivo = false;
          if (t_y < 21)
          {
            if (t_x < 48)
            {
              currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
              if (currentDisplayDriver->current_cyclic_screen < 0)
                currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
              salir = true;
            }
            else if (t_x < 96)
            {
              currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
              salir = true;
            }
            else if (t_x >= 250)
            {
              esp32_2432S028R_AlternateScreenState();
            }
          }
          else if (t_x >= SMN_PX - 2)
          {
            if (t_y >= 188)
              smnNueva();
          }
          else
            smnPulsa((t_x >= 114 ? 1 : 0) + (t_y >= 130 ? 2 : 0));
        }
      }
    }

    if (!salir && autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }

    if (!salir)
      smnAvanza();

    // ---- Hora y hashrate, cada segundo ----
    if (millis() - lastMiningUpdate >= 1000)
    {
      lastMiningUpdate = millis();
      mineria = getMiningData(mElapsed);
      snprintf(hashStr, sizeof(hashStr), "%s", mineria.currentHashRate.c_str());
      c4Hora(horaStr);
      c4Cab(hashStr, horaStr);
      tft.setTextDatum(TL_DATUM);
    }
    webAtender();
    delay(8);
  }

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
  previousTouchMillis = millis(); // que DoLedStuff no se coma un toque justo entre tandas

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: BLOC DE NOTAS M8AX - Pantalla táctil para ESP32_2432S028R ( vale para la versión normal y la -pa )
 *   --------------------------------------------------------------------------------------------------------------
 *
 *   Un bloc de notas con teclado táctil siempre visible. La nota ( hasta NTA_MAX caracteres ) se guarda en la
 *   memoria interna ( NVS, con Preferences ) y sigue ahí aunque se reinicie el minero.
 *
 *   Teclado: números, letras ( MAY = mayúsculas ), SIM = símbolos, cursores ◄ ► ▲ ▼, ESPACIO, ENTER y DEL.
 *   DEL y los cursores se repiten si los mantienes pulsados. Tocando en el texto, el cursor salta ahí.
 *   No hay ñ ni acentos ( la fuente de la pantalla no los tiene ).
 *
 *   Arriba: [<] pantalla anterior, [>] siguiente, [BORRAR] ( hay que pulsarlo 2 veces en 3 s ), el contador
 *   y el estado ( GUARDADO / SIN GUARDAR / ERROR NVS ) y [LUZ] que apaga y enciende la pantalla.
 *
 *   Se graba 3 s después de dejar de escribir y al salir de la pantalla.
 *
 *   Memoria: nada de heap. Estado estático de unos 3 KB.
 *
 *   Para activarla:
 *     1) Pegar este bloque justo antes del array esp32_2432S028RCyclicScreens[].
 *     2) Meter esp32_2432S028R_NotasScreen en ese array ( por ejemplo justo antes de la calculadora ).
 *     3) SOLO en el fichero -pa: poner  #define NOTAS_PA  justo antes de este bloque.
 *
 ****************************************************************************************************************/

#include <Preferences.h>

#define NTA_MAX 1000
#define NTA_COLS 52 // 52 columnas x 6 px = 312
#define NTA_ROWS 8  // 8 filas x 9 px = 72
#define NTA_TX 4
#define NTA_TY 25
#define NTA_LH 9
#define NTA_KY 100 // donde empieza el teclado
#define NTA_KH 28
#define NTA_SLICE_MS 5000

#define NTA_C_TEC 0x31A6
#define NTA_C_NUM 0x2965
#define NTA_C_FN 0x0416
#define NTA_C_DEL 0xB000
#define NTA_C_ENT 0x07E0
#define NOTAS_PA

enum
{
  NTA_MAY = 256,
  NTA_SIM,
  NTA_IZQ,
  NTA_DER,
  NTA_ARR,
  NTA_ABA
};

struct NtaEstado
{
  bool init, mayus, sim, dirty, cursor;
  uint8_t estado; // 0 guardado, 1 sin guardar, 2 error
  uint8_t ultEstado;
  int len, pos, top, ultLen;
  unsigned long tCambio;
  char txt[NTA_MAX + 1];
};
static NtaEstado nta;
static uint16_t *ntaIni = NULL; // donde empieza cada línea visual ( se reserva al entrar y se libera al salir )
static int ntaN = 1;
static unsigned long ntaBorraT = 0;
static unsigned long ntaCurT = 0;

static const char NTA_L0[4][11] = {"1234567890", "qwertyuiop", "asdfghjkl-", "zxcvbnm,.\b"};
static const char NTA_L1[4][11] = {"1234567890", "!\"#$%&/()=", "?'+-*:;_@~", "<>[]{}\\^|\b"};

struct NtaTec
{
  int16_t x, w, code;
};
static const NtaTec NTA_B[8] = {{0, 32, NTA_MAY}, {32, 32, NTA_SIM}, {64, 28, NTA_IZQ}, {92, 28, NTA_DER}, {120, 28, NTA_ARR}, {148, 28, NTA_ABA}, {176, 96, 32}, {272, 48, 10}};

static bool ntaTouch(int16_t &x, int16_t &y)
{
#ifdef NOTAS_PA
  return touch.getXY(x, y);
#else
  return toqueXY(x, y);
#endif
}

// ---------------------------------------------------------------- memoria interna
static bool ntaGuarda()
{
  Preferences p;
  if (!p.begin("m8axnota", false))
  {
    nta.estado = 2;
    Serial.println("M8AX - Notas: Error Al Abrir La Memoria Interna");
    return false;
  }
  size_t n = p.putString("t", nta.txt);
  p.putUShort("p", (uint16_t)nta.pos);
  p.end();
  if (nta.len > 0 && n == 0)
  {
    nta.estado = 2;
    Serial.println("M8AX - Notas: Error Al Guardar");
    return false;
  }
  nta.estado = 0;
  nta.dirty = false;
  Serial.printf("M8AX - Notas: Guardadas ( %d Caracteres )\n", nta.len);
  return true;
}

static void ntaCarga()
{
  Preferences p;
  nta.txt[0] = 0;
  nta.len = nta.pos = nta.top = 0;
  if (!p.begin("m8axnota", false))
  {
    nta.estado = 2;
    return;
  }
  String s = p.getString("t", "");
  int pp = p.getUShort("p", 0);
  p.end();
  strlcpy(nta.txt, s.c_str(), NTA_MAX + 1);
  nta.len = strlen(nta.txt);
  nta.pos = pp > nta.len ? nta.len : pp;
  nta.estado = 0;
  nta.dirty = false;
}

// ---------------------------------------------------------------- líneas y cursor
static void ntaLineas()
{
  ntaN = 1;
  ntaIni[0] = 0;
  int col = 0;
  for (int i = 0; i < nta.len; i++)
  {
    if (nta.txt[i] == '\n')
    {
      ntaIni[ntaN++] = i + 1;
      col = 0;
    }
    else if (++col >= NTA_COLS)
    {
      ntaIni[ntaN++] = i + 1;
      col = 0;
    }
  }
}

static void ntaPosAFila(int pos, int &f, int &c)
{
  f = 0;
  for (int k = ntaN - 1; k >= 0; k--)
    if (ntaIni[k] <= pos)
    {
      f = k;
      break;
    }
  c = pos - ntaIni[f];
}

static int ntaLongLinea(int k)
{
  int j = ntaIni[k], m = 0;
  while (j < nta.len && nta.txt[j] != '\n' && m < NTA_COLS)
  {
    j++;
    m++;
  }
  return m;
}

static void ntaAjustaTop()
{
  ntaLineas();
  int f, c;
  ntaPosAFila(nta.pos, f, c);
  if (f < nta.top)
    nta.top = f;
  else if (f >= nta.top + NTA_ROWS)
    nta.top = f - NTA_ROWS + 1;
  if (nta.top < 0)
    nta.top = 0;
}

static void ntaCursor(bool on)
{
  int f, c;
  ntaPosAFila(nta.pos, f, c);
  int r = f - nta.top;
  if (r < 0 || r >= NTA_ROWS)
    return;
  if (c >= NTA_COLS)
    c = NTA_COLS - 1;
  char cc = ' ';
  if (nta.pos < nta.len && nta.txt[nta.pos] != '\n')
    cc = nta.txt[nta.pos];
  tft.drawChar(NTA_TX + c * 6, NTA_TY + r * NTA_LH, cc, on ? TFT_BLACK : TFT_WHITE, on ? TFT_WHITE : TFT_BLACK, 1);
}

static void ntaPintaTexto()
{
  ntaAjustaTop();
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextDatum(TL_DATUM);
  tft.setTextPadding(NTA_COLS * 6);
  char b[NTA_COLS + 1];
  for (int r = 0; r < NTA_ROWS; r++)
  {
    int k = nta.top + r, m = 0;
    if (k < ntaN)
      for (int j = ntaIni[k]; j < nta.len && m < NTA_COLS && nta.txt[j] != '\n'; j++)
        b[m++] = nta.txt[j];
    b[m] = 0;
    tft.drawString(b, NTA_TX, NTA_TY + r * NTA_LH);
  }
  tft.setTextPadding(0);
  // barrita de scroll
  tft.fillRect(316, 24, 3, 74, TFT_BLACK);
  if (ntaN > NTA_ROWS)
  {
    int h = 74 * NTA_ROWS / ntaN;
    if (h < 6)
      h = 6;
    int y = 24 + (74 - h) * nta.top / (ntaN - NTA_ROWS);
    tft.fillRect(316, y, 3, h, TFT_DARKGREY);
  }
  nta.cursor = true;
  ntaCurT = millis();
  ntaCursor(true);
}

// ---------------------------------------------------------------- teclado
static int ntaCodigoDe(int r, int i)
{
  if (r < 4)
  {
    const char (*L)[11] = nta.sim ? NTA_L1 : NTA_L0;
    char cc = L[r][i];
    if (!nta.sim && nta.mayus && cc >= 'a' && cc <= 'z')
      cc -= 32;
    return cc;
  }
  return NTA_B[i].code;
}

static bool ntaLocaliza(int x, int y, int &r, int &i)
{
  if (y < NTA_KY || y >= NTA_KY + 5 * NTA_KH)
    return false;
  r = (y - NTA_KY) / NTA_KH;
  if (r < 4)
  {
    i = x / 32;
    if (i > 9)
      i = 9;
    if (i < 0)
      i = 0;
    return true;
  }
  for (i = 0; i < 8; i++)
    if (x >= NTA_B[i].x && x < NTA_B[i].x + NTA_B[i].w)
      return true;
  i = 7;
  return true;
}

static void ntaDibujaTecla(int r, int i, bool pulsada)
{
  int code = ntaCodigoDe(r, i);
  int x, w;
  if (r < 4)
  {
    x = i * 32;
    w = 32;
  }
  else
  {
    x = NTA_B[i].x;
    w = NTA_B[i].w;
  }
  int y = NTA_KY + r * NTA_KH;
  uint16_t bg = NTA_C_TEC, fg = TFT_WHITE;
  if (r == 0)
    bg = NTA_C_NUM;
  if (code == 8)
    bg = NTA_C_DEL;
  else if (r == 4)
  {
    if (code == NTA_MAY)
    {
      bg = nta.mayus ? TFT_YELLOW : NTA_C_FN;
      fg = nta.mayus ? TFT_BLACK : TFT_WHITE;
    }
    else if (code == NTA_SIM)
    {
      bg = nta.sim ? TFT_ORANGE : NTA_C_FN;
      fg = nta.sim ? TFT_BLACK : TFT_WHITE;
    }
    else if (code == 10)
    {
      bg = NTA_C_ENT;
      fg = TFT_BLACK;
    }
    else if (code != 32)
      bg = NTA_C_FN;
  }
  if (pulsada)
  {
    bg = TFT_WHITE;
    fg = TFT_BLACK;
  }
  tft.fillRect(x, y, w, NTA_KH, TFT_BLACK);
  tft.fillRoundRect(x + 1, y + 1, w - 2, NTA_KH - 2, 5, bg);
  int cx = x + w / 2, cy = y + NTA_KH / 2;
  if (code >= NTA_IZQ && code <= NTA_ABA)
  {
    if (code == NTA_IZQ)
      tft.fillTriangle(cx + 6, cy - 7, cx + 6, cy + 7, cx - 6, cy, fg);
    else if (code == NTA_DER)
      tft.fillTriangle(cx - 6, cy - 7, cx - 6, cy + 7, cx + 6, cy, fg);
    else if (code == NTA_ARR)
      tft.fillTriangle(cx - 7, cy + 5, cx + 7, cy + 5, cx, cy - 6, fg);
    else
      tft.fillTriangle(cx - 7, cy - 5, cx + 7, cy - 5, cx, cy + 6, fg);
    return;
  }
  char b[10];
  uint8_t tam = 1;
  if (code == 8)
    strcpy(b, "DEL");
  else if (code == NTA_MAY)
    strcpy(b, "MAY");
  else if (code == NTA_SIM)
    strcpy(b, nta.sim ? "abc" : "SIM");
  else if (code == 10)
    strcpy(b, "ENT");
  else if (code == 32)
    strcpy(b, "ESPACIO");
  else
  {
    b[0] = (char)code;
    b[1] = 0;
    tam = 2;
  }
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextPadding(0);
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(tam);
  tft.setTextColor(fg, bg);
  tft.drawString(b, cx, cy);
  tft.setTextDatum(TL_DATUM);
}

static void ntaPintaTeclado()
{
  for (int r = 0; r < 4; r++)
    for (int i = 0; i < 10; i++)
      ntaDibujaTecla(r, i, false);
  for (int i = 0; i < 8; i++)
    ntaDibujaTecla(4, i, false);
}

// ---------------------------------------------------------------- cabecera
static void ntaBtnBorrar(bool seguro)
{
  tft.fillRoundRect(98, 1, 70, 18, 4, seguro ? TFT_RED : NTA_C_DEL);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextPadding(0);
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE, seguro ? TFT_RED : NTA_C_DEL);
  tft.drawString(seguro ? "SEGURO?" : "BORRAR", 133, 10);
  tft.setTextDatum(TL_DATUM);
}

static void ntaEstado(bool forzar)
{
  if (!forzar && nta.ultLen == nta.len && nta.ultEstado == nta.estado)
    return;
  nta.ultLen = nta.len;
  nta.ultEstado = nta.estado;
  char b[16];
  snprintf(b, sizeof(b), "%d/%d", nta.len, NTA_MAX);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextDatum(TL_DATUM);
  tft.setTextPadding(76);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString(b, 172, 2);
  const char *s = nta.estado == 0 ? "GUARDADO" : (nta.estado == 1 ? "SIN GUARDAR" : "ERROR NVS");
  uint16_t c = nta.estado == 0 ? TFT_GREEN : (nta.estado == 1 ? TFT_ORANGE : TFT_RED);
  tft.setTextColor(c, TFT_BLACK);
  tft.drawString(s, 172, 12);
  tft.setTextPadding(0);
}

static void ntaPintaTodo()
{
  tft.fillRect(0, 0, 320, 240, TFT_BLACK);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextPadding(0);
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(2);
  tft.fillRoundRect(2, 1, 44, 18, 4, NTA_C_FN);
  tft.setTextColor(TFT_WHITE, NTA_C_FN);
  tft.drawString("<", 24, 10);
  tft.fillRoundRect(50, 1, 44, 18, 4, NTA_C_FN);
  tft.drawString(">", 72, 10);
  tft.fillRoundRect(256, 1, 62, 18, 4, 0x4208);
  tft.setTextColor(TFT_WHITE, 0x4208);
  tft.drawString("LUZ", 287, 10);
  tft.setTextDatum(TL_DATUM);
  ntaBtnBorrar(false);
  ntaEstado(true);
  tft.drawRect(0, 22, 320, 78, TFT_DARKCYAN);
  ntaPintaTexto();
  ntaPintaTeclado();
}

// ---------------------------------------------------------------- edición
// Devuelve: 0 texto cambiado, 1 lleno, 2 cambió el teclado, 3 solo se movió el cursor
static int ntaPulsa(int code)
{
  switch (code)
  {
  case NTA_MAY:
    nta.mayus = !nta.mayus;
    return 2;
  case NTA_SIM:
    nta.sim = !nta.sim;
    return 2;
  case NTA_IZQ:
    if (nta.pos > 0)
      nta.pos--;
    return 3;
  case NTA_DER:
    if (nta.pos < nta.len)
      nta.pos++;
    return 3;
  case NTA_ARR:
  case NTA_ABA:
  {
    ntaLineas();
    int f, c;
    ntaPosAFila(nta.pos, f, c);
    int nf = (code == NTA_ARR) ? f - 1 : f + 1;
    if (nf >= 0 && nf < ntaN)
    {
      int ll = ntaLongLinea(nf);
      nta.pos = ntaIni[nf] + (c < ll ? c : ll);
    }
    return 3;
  }
  case 8:
    if (nta.pos > 0)
    {
      memmove(nta.txt + nta.pos - 1, nta.txt + nta.pos, nta.len - nta.pos + 1);
      nta.len--;
      nta.pos--;
    }
    return 0;
  default:
    if (nta.len >= NTA_MAX)
      return 1;
    memmove(nta.txt + nta.pos + 1, nta.txt + nta.pos, nta.len - nta.pos + 1);
    nta.txt[nta.pos] = (char)code;
    nta.len++;
    nta.pos++;
    return 0;
  }
}

static void ntaTecla(int r, int i, unsigned long now)
{
  int code = ntaCodigoDe(r, i);
  ntaDibujaTecla(r, i, true);
  int res = ntaPulsa(code);
  if (res == 1)
    ledFlash(true, false, false, 120); // lleno
  else
    ledFlash(true, false, false, LED_FLASH_MS);
  if (res == 2)
    ntaPintaTeclado();
  else
    ntaDibujaTecla(r, i, false);
  if (res == 0 || res == 3)
    ntaPintaTexto();
  if (res == 0)
  {
    nta.dirty = true;
    nta.estado = 1;
    nta.tCambio = now;
  }
}

void esp32_2432S028R_NotasScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!nta.init)
  {
    memset(&nta, 0, sizeof(nta));
    nta.init = true;
    ntaCarga();
    redraw = true;
  }
  if (!ntaIni)
  {
    liberaPantallasMem();
    ntaIni = (uint16_t *)malloc((NTA_MAX + 2) * sizeof(uint16_t));
    if (!ntaIni)
    {
      Serial.println("M8AX - Notas: No Hay RAM Libre");
      delay(1000);
      return;
    }
    ntaLineas();
    redraw = true;
  }
  hasChangedScreen = false;
  const int miPantalla = currentDisplayDriver->current_cyclic_screen;
  if (redraw)
    ntaPintaTodo();

  int16_t t_x, t_y;
  bool wasDown = ntaTouch(t_x, t_y); // si venimos de un toque, no cuenta
  bool salir = false;
  unsigned long start = millis();
  unsigned long lastTouchChk = 0;
  unsigned long ultimoToque = 0;
  unsigned long heldDesde = 0, ultRep = 0;
  int held = -1;
  pongLeds(false);

  while (!salir)
  {
    unsigned long now = millis();

    // fin de la tanda, pero sin cortar mientras se escribe ( con tope de 4 tandas )
    bool ocupado = wasDown || (now - ultimoToque < 1500);
    if (now - start >= NTA_SLICE_MS && (!ocupado || now - start >= 4 * NTA_SLICE_MS))
      break;

    // ---- Táctil ----
    if (now - lastTouchChk >= 15)
    {
      lastTouchChk = now;
      bool down = ntaTouch(t_x, t_y);
      if (down)
      {
        ultimoToque = now;
        int r = 0, i = 0;
        bool sobre = ntaLocaliza(t_x, t_y, r, i);
        int id = sobre ? r * 16 + i : -1;
        if (!wasDown)
        {
          previousTouchMillis = now;
#ifdef NOTAS_PA
          autoPantallas = false;
          bloqueAvisoActivo = false;
#endif
          held = id;
          heldDesde = now;
          ultRep = now;
          if (t_y < 21)
          {
            if (t_x < 48)
            {
              currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
              if (currentDisplayDriver->current_cyclic_screen < 0)
                currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
              salir = true;
            }
            else if (t_x < 96)
            {
              currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
              salir = true;
            }
            else if (t_x >= 98 && t_x < 170)
            {
              if (ntaBorraT && now - ntaBorraT < 3000)
              {
                nta.txt[0] = 0;
                nta.len = nta.pos = nta.top = 0;
                nta.dirty = true;
                nta.estado = 1;
                nta.tCambio = now;
                ntaBorraT = 0;
                ntaBtnBorrar(false);
                ntaPintaTexto();
              }
              else
              {
                ntaBorraT = now;
                ntaBtnBorrar(true);
              }
            }
            else if (t_x >= 250)
            {
              esp32_2432S028R_AlternateScreenState();
            }
          }
          else if (t_y < NTA_KY)
          {
            // tocar en el texto: el cursor salta ahí
            if (t_y >= 24 && t_y < NTA_TY + NTA_ROWS * NTA_LH)
            {
              ntaLineas();
              int fila = nta.top + (t_y - NTA_TY) / NTA_LH;
              if (fila < 0)
                fila = 0;
              if (fila >= ntaN)
                fila = ntaN - 1;
              int col = (t_x - NTA_TX) / 6;
              if (col < 0)
                col = 0;
              int ll = ntaLongLinea(fila);
              nta.pos = ntaIni[fila] + (col < ll ? col : ll);
              ntaPintaTexto();
            }
          }
          else if (sobre)
          {
            ntaTecla(r, i, now);
          }
        }
        else if (sobre && id == held && now - heldDesde > 450 && now - ultRep > 80)
        {
          int code = ntaCodigoDe(r, i);
          if (code == 8 || (code >= NTA_IZQ && code <= NTA_ABA))
          {
            ultRep = now;
            ntaTecla(r, i, now);
          }
        }
      }
      else
        held = -1;
      wasDown = down;
    }

#ifdef NOTAS_PA
    if (!salir && autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }
#endif

    // ---- Se acaba el aviso de BORRAR ----
    if (ntaBorraT && now - ntaBorraT >= 3000)
    {
      ntaBorraT = 0;
      ntaBtnBorrar(false);
    }

    // ---- Cursor parpadeando ----
    if (now - ntaCurT >= 500)
    {
      ntaCurT = now;
      nta.cursor = !nta.cursor;
      ntaCursor(nta.cursor);
    }

    // ---- Guardado 3 s después de dejar de escribir ----
    if (nta.dirty && now - nta.tCambio > 3000)
      ntaGuarda();

    ntaEstado(false);
    webAtender();
    delay(8);
  }

  if (nta.dirty)
    ntaGuarda();
  ntaEstado(false);

  pongLeds(false);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
  previousTouchMillis = millis(); // que DoLedStuff no se coma un toque justo entre tandas
  (void)miPantalla;

  if (currentDisplayDriver->current_cyclic_screen != miPantalla)
  {
    free(ntaIni);
    ntaIni = NULL;
  }

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Descripción: HALVING + FUEGOS ARTIFICIALES - Pantalla 45 para ESP32_2432S028R
 *   ------------------------------------------------------------------------------
 *
 *   Arriba: cuenta atrás del próximo halving de Bitcoin ( bloque actual, bloques que faltan, días, fecha
 *   estimada, premio actual y premio después del halving ) con una barra de progreso del ciclo de 210.000 bloques.
 *
 *   Abajo: un cielo con fuegos artificiales ( explosión normal, anillo y CORAZÓN ).
 *     - Cada SHARE nuevo que envía tu minero lanza 3 cohetes y un destello de LED.
 *     - Cada BLOQUE VÁLIDO nuevo lanza una tanda de 12 cohetes ( con corazones ).
 *     - Si no pasa nada, sale un cohete suelto cada 1-3 segundos.
 *
 *   Memoria: las partículas y cohetes ( ~2 KB ) se piden con malloc al entrar y se liberan al salir. Nada de sprites.
 *
 *   Para activarla:
 *     1) Pegar este bloque justo antes del array esp32_2432S028RCyclicScreens[].
 *     2) Añadir esp32_2432S028R_HalvingScreen al FINAL de ese array ( será la 45, posición 44 ).
 *     3) Añadir al final de WEB_PANT[]  ( ojo con la coma de la línea anterior ):
 *          "Halving - Cuenta Atrás Del Halving Y Fuegos Artificiales Con Cada Share"
 *
 *   VERSIÓN PA / NO PA: es el mismo código. Solo cambia la línea M45_AUTO de abajo:
 *     1 = versión PA ( con cambio automático de pantalla cada minuto )
 *     0 = versión no PA ( sin esa parte )
 *
 ****************************************************************************************************************/

#define M45_AUTO 1 // <<< 1 = PA, 0 = no PA

#define M45_SLICE_MS 5000
#define M45_CIELO_Y0 74  // el cielo empieza aquí
#define M45_CIELO_Y1 148 // y acaba aquí ( el HUD de abajo empieza en 153 )
#define M45_MAX_PART 90
#define M45_MAX_COH 4
#define M45_FRAME_MS 25
#define M45_L 48
#define M45_HALVING 210000L

struct M45Part
{
  float x, y, vx, vy;
  uint8_t vida; // 0 = libre
  uint16_t col;
};

struct M45Cohete
{
  float x, y, vy;
  int16_t objetivoY;
  uint16_t col;
  uint8_t forma; // 0 = explosión, 1 = anillo, 2 = corazón
  bool activo;
};

static M45Part *m45P = NULL; // se reservan al entrar en la pantalla y se liberan al salir
static M45Cohete *m45C = NULL;

static const uint16_t M45_PAL[] = {TFT_RED, TFT_GREEN, TFT_YELLOW, TFT_CYAN, TFT_MAGENTA, TFT_ORANGE, TFT_WHITE, TFT_GOLD, TFT_SKYBLUE, TFT_PINK};
#define M45_NPAL ((int)(sizeof(M45_PAL) / sizeof(M45_PAL[0])))

static float m45Rnd()
{
  return (esp_random() & 0xFFFF) / 65535.0f;
}

// Oscurece un color RGB565: v = 255 igual, v = 0 negro
static uint16_t m45Fade(uint16_t c, uint8_t v)
{
  uint16_t r = (((c >> 11) & 31) * v) >> 8;
  uint16_t g = (((c >> 5) & 63) * v) >> 8;
  uint16_t b = ((c & 31) * v) >> 8;
  return (r << 11) | (g << 5) | b;
}

static bool m45Lanzar(uint8_t forma, uint16_t col)
{
  for (int i = 0; i < M45_MAX_COH; i++)
  {
    if (!m45C[i].activo)
    {
      M45Cohete &c = m45C[i];
      c.x = 40 + m45Rnd() * 240;
      c.y = M45_CIELO_Y1 - 6;
      c.vy = -(1.8f + m45Rnd() * 0.6f);
      c.objetivoY = 104 + (int)(m45Rnd() * 16);
      c.col = col;
      c.forma = forma;
      c.activo = true;
      return true;
    }
  }
  return false;
}

static void m45Explotar(float x, float y, uint16_t col, uint8_t forma)
{
  int n = (forma == 0) ? 34 : 30;
  for (int k = 0; k < n; k++)
  {
    int j = -1;
    for (int i = 0; i < M45_MAX_PART; i++)
    {
      if (m45P[i].vida == 0)
      {
        j = i;
        break;
      }
    }
    if (j < 0)
      return;

    float ang = k * 6.2831853f / n;
    float vx, vy;
    uint16_t pc = col;
    if (forma == 0) // explosión: velocidades al azar
    {
      float v = 0.4f + m45Rnd() * 1.0f;
      float a = m45Rnd() * 6.2831853f;
      vx = cosf(a) * v;
      vy = sinf(a) * v;
    }
    else if (forma == 1) // anillo: todas igual, alternando con blanco
    {
      vx = cosf(ang) * 1.2f;
      vy = sinf(ang) * 1.2f;
      if (k & 1)
        pc = TFT_WHITE;
    }
    else // corazón
    {
      float s = sinf(ang);
      float hx = 16.0f * s * s * s;
      float hy = -(13.0f * cosf(ang) - 5.0f * cosf(2 * ang) - 2.0f * cosf(3 * ang) - cosf(4 * ang));
      vx = hx * 0.07f;
      vy = hy * 0.07f;
    }
    m45P[j].x = x;
    m45P[j].y = y;
    m45P[j].vx = vx;
    m45P[j].vy = vy;
    m45P[j].vida = 255;
    m45P[j].col = pc;
  }
}

// Un fotograma: borra, mueve y pinta. Devuelve true si algún cohete ha explotado en este fotograma.
static bool m45Paso()
{
  bool exploto = false;
  tft.startWrite();

  // ---- Cohetes ----
  for (int i = 0; i < M45_MAX_COH; i++)
  {
    M45Cohete &c = m45C[i];
    if (!c.activo)
      continue;
    tft.fillRect((int)c.x, (int)c.y, 2, 8, TFT_BLACK);
    c.y += c.vy;
    if (c.y <= c.objetivoY)
    {
      m45Explotar(c.x, c.y, c.col, c.forma);
      c.activo = false;
      exploto = true;
      continue;
    }
    tft.fillRect((int)c.x, (int)c.y, 2, 3, TFT_WHITE);
    tft.fillRect((int)c.x, (int)c.y + 4, 2, 2, m45Fade(c.col, 140));
  }

  // ---- Partículas ----
  for (int i = 0; i < M45_MAX_PART; i++)
  {
    M45Part &p = m45P[i];
    if (p.vida == 0)
      continue;
    tft.fillRect((int)p.x, (int)p.y, 2, 2, TFT_BLACK);
    p.vx *= 0.96f;
    p.vy = p.vy * 0.96f + 0.025f;
    p.x += p.vx;
    p.y += p.vy;
    if (p.vida <= 3 || p.x < 0 || p.x > 317 || p.y < M45_CIELO_Y0 || p.y > M45_CIELO_Y1 - 2)
    {
      p.vida = 0;
      continue;
    }
    p.vida -= 3;
    uint16_t col = m45Fade(p.col, p.vida);
    if (p.vida > 110)
      tft.fillRect((int)p.x, (int)p.y, 2, 2, col);
    else
      tft.drawPixel((int)p.x, (int)p.y, col);
  }

  tft.endWrite();
  return exploto;
}

static void m45Texto(int y, int tam, uint16_t col, const char *txt, char *ultimo)
{
  if (strncmp(ultimo, txt, M45_L - 1) == 0)
    return;
  strlcpy(ultimo, txt, M45_L);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(tam);
  tft.setTextColor(col, TFT_BLACK);
  tft.setTextPadding(320);
  tft.setTextDatum(TC_DATUM);
  tft.drawString(txt, 160, y);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

static void m45Barra(int p, int &ant)
{
  if (p < 0)
    p = 0;
  if (p > 310)
    p = 310;
  if (p == ant)
    return;
  ant = p;
  tft.drawRect(4, 60, 312, 9, TFT_WHITE);
  if (p > 0)
    tft.fillRect(5, 61, p, 7, TFT_GOLD);
  tft.fillRect(5 + p, 61, 310 - p, 7, TFT_DARKGREY);
}

void esp32_2432S028R_HalvingScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  static char ult1[M45_L], ult2[M45_L], ult3[M45_L], ult4[M45_L];
  static char shAnt[16], vaAnt[16];
  static int barAnt = -1;
  static unsigned long ultAltura = 0;
  static int pend = 0;
  static uint8_t pendForma = 0;
  static unsigned long ultPend = 0;
  static unsigned long proxAmbiente = 0;

  bool redraw = hasChangedScreen;
  if (!m45P)
  {
    liberaPantallasMem();
    m45P = (M45Part *)calloc(M45_MAX_PART, sizeof(M45Part));
    m45C = (M45Cohete *)calloc(M45_MAX_COH, sizeof(M45Cohete));
    if (!m45P || !m45C)
    {
      free(m45P);
      free(m45C);
      m45P = NULL;
      m45C = NULL;
      Serial.println("M8AX - Halving: No Hay RAM Libre");
      delay(1000);
      return;
    }
    redraw = true;
  }
  const int m45MiPantalla = currentDisplayDriver->current_cyclic_screen;

  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    memset(m45P, 0, M45_MAX_PART * sizeof(M45Part));
    memset(m45C, 0, M45_MAX_COH * sizeof(M45Cohete));
    ult1[0] = ult2[0] = ult3[0] = ult4[0] = 1;
    ult1[1] = ult2[1] = ult3[1] = ult4[1] = 0;
    barAnt = -1;
    pend = 0;
    // Para que no salgan fuegos por los shares que ya había al entrar
    snprintf(shAnt, sizeof(shAnt), "%s", mineria.completedShares.c_str());
    snprintf(vaAnt, sizeof(vaAnt), "%s", mineria.valids.c_str());
  }
  printPoolData(); // pie de las criptos ( solo se repinta cuando toca )
  hasChangedScreen = false;

  // La altura de bloque: si no la tenemos, la pedimos; luego, cada 5 minutos
  if (alturabloque.toInt() <= 0 || (millis() - ultAltura > 300000UL))
  {
    String nueva = alturab();
    if (nueva.toInt() > 0)
      alturabloque = nueva;
    ultAltura = millis();
  }

  unsigned long start = millis();
  unsigned long lastSec = 0;
  unsigned long lastFrame = 0;
  unsigned long lastTouchChk = 0;
  unsigned long ledApagarEn = 0;
  pongLeds(false);

  while (millis() - start < M45_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Tactil ( misma logica que esp32_2432S028R_DoLedStuff ) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
#if M45_AUTO
        autoPantallas = false;
#endif
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

#if M45_AUTO
    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }
#endif

    if (ledApagarEn && m8axPlazoVencido(now, ledApagarEn))
    {
      pongLeds(false);
      ledApagarEn = 0;
    }

    // ---- Cada segundo: minería, eventos y textos ----
    if (lastSec == 0 || now - lastSec >= 1000)
    {
      lastSec = now;
      mineria = getMiningData(mElapsed);

      char shAct[16], vaAct[16];
      snprintf(shAct, sizeof(shAct), "%s", mineria.completedShares.c_str());
      snprintf(vaAct, sizeof(vaAct), "%s", mineria.valids.c_str());
      if (strcmp(vaAct, vaAnt) != 0)
      {
        strcpy(vaAnt, vaAct);
        strcpy(shAnt, shAct);
        pend += 12; // ¡BLOQUE VÁLIDO!
        pendForma = 2;
      }
      else if (strcmp(shAct, shAnt) != 0)
      {
        strcpy(shAnt, shAct);
        pend += 3; // share nuevo
        pendForma = 255;
      }

      char t1[M45_L], t2[M45_L], t3[M45_L], t4[M45_L], izq[24], der[24];
      long altura = alturabloque.toInt();
      int px = 0;
      if (altura > 0)
      {
        long hechos = altura % M45_HALVING;
        long faltan = M45_HALVING - hechos;
        long dias = faltan / 144; // ~144 bloques al día
        float pct = hechos * 100.0f / M45_HALVING;
        int epocas = (int)(altura / M45_HALVING);
        float premio = 50.0f;
        for (int i = 0; i < epocas && i < 33; i++)
          premio /= 2;

        uint32_t epoch = (uint32_t)timeClient.getEpochTime();
        struct tm th;
        m8axGmtime(epoch + (uint32_t)faltan * 600UL, &th);

        snprintf(t2, sizeof(t2), "Bloque %ld", altura);
        snprintf(t3, sizeof(t3), "Faltan %ld Bloques - %ld Dias", faltan, dias);
        snprintf(t4, sizeof(t4), "Halving: %02d/%02d/%04d | %g > %g BTC", th.tm_mday, th.tm_mon + 1, th.tm_year + 1900, premio, premio / 2);
        snprintf(izq, sizeof(izq), "HALVING %.1f%%", pct);
        px = (int)(pct * 310.0f / 100.0f);
      }
      else
      {
        snprintf(t2, sizeof(t2), "Bloque ---");
        snprintf(t3, sizeof(t3), "Esperando La Altura De Bloque...");
        t4[0] = ' ';
        t4[1] = 0;
        snprintf(izq, sizeof(izq), "HALVING --");
      }
      snprintf(t1, sizeof(t1), "HALVING BITCOIN");
      snprintf(der, sizeof(der), "%s KH/s", mineria.currentHashRate.c_str());

      m45Texto(2, 2, TFT_GOLD, t1, ult1);
      m45Texto(21, 2, TFT_WHITE, t2, ult2);
      m45Texto(39, 1, TFT_CYAN, t3, ult3);
      m45Texto(50, 1, TFT_ORANGE, t4, ult4);
      m45Barra(px, barAnt);

      static char hudIzq[24] = "", hudDer[24] = "";
      if (redraw || strcmp(izq, hudIzq) != 0 || strcmp(der, hudDer) != 0)
      {
        lifeDrawHud(izq, der);
        strcpy(hudIzq, izq);
        strcpy(hudDer, der);
        redraw = false;
      }
    }

    // ---- Fuegos: lanzamientos ----
    if (now - lastFrame >= M45_FRAME_MS)
    {
      lastFrame = now;

      if (pend > 0)
      {
        if (now - ultPend >= 220)
        {
          uint8_t f = (pendForma == 255) ? (esp_random() % 3) : pendForma;
          if (f == 2 && pendForma == 255)
            f = 1; // en los shares sueltos el corazón se reserva para los bloques
          uint16_t col = (f == 2) ? ((esp_random() & 1) ? TFT_RED : TFT_PINK) : M45_PAL[esp_random() % M45_NPAL];
          if (m45Lanzar(f, col))
          {
            pend--;
            ultPend = now;
          }
        }
      }
      else if (m8axPlazoVencido(now, proxAmbiente))
      {
        uint8_t r = esp_random() % 10;
        uint8_t f = (r < 5) ? 0 : ((r < 8) ? 1 : 2);
        uint16_t col = (f == 2) ? ((esp_random() & 1) ? TFT_RED : TFT_PINK) : M45_PAL[esp_random() % M45_NPAL];
        m45Lanzar(f, col);
        proxAmbiente = now + 1200 + (esp_random() % 1800);
      }

      if (m45Paso())
      {
        pongLeds(false);
        switch (esp_random() % 3)
        {
        case 0:
          digitalWrite(LED_PIN, LOW);
          break;
        case 1:
          digitalWrite(LED_PIN_G, LOW);
          break;
        default:
          digitalWrite(LED_PIN_B, LOW);
          break;
        }
        ledApagarEn = now + 60;
      }
    }

    webAtender();
    delay(10);
  }

  pongLeds(false); // por si salimos con los LEDs encendidos
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  if (currentDisplayDriver->current_cyclic_screen != m45MiPantalla)
  {
    free(m45P);
    free(m45C);
    m45P = NULL;
    m45C = NULL;
  }

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    liberaPantallasMem();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

static void liberaPantallasMem()
{
  if (nbd)
  {
    free(nbd);
    nbd = NULL;
  }
  if (nemM)
  {
    free(nemM);
    nemM = NULL;
  }
  if (galM)
  {
    free(galM);
    galM = NULL;
  }
  if (astM)
  {
    free(astM);
    astM = NULL;
  }
  if (atrM)
  {
    free(atrM);
    atrM = NULL;
  }
  if (demM)
  {
    free(demM);
    demM = NULL;
  }
  if (f3M)
  {
    free(f3M);
    f3M = NULL;
  }
  if (snkM)
  {
    free(snkM);
    snkM = NULL;
  }
  if (banM)
  {
    free(banM);
    banM = NULL;
  }
  if (dmM)
  {
    free(dmM);
    dmM = NULL;
  }
  if (fhM)
  {
    free(fhM);
    fhM = NULL;
  }
  if (lifeBuf)
  {
    free(lifeBuf);
    lifeBuf = NULL;
    lf.age = lf.shown = lf.nx = NULL;
  }
  if (hn.lista)
  {
    free(hn.lista);
    hn.lista = NULL;
  }
  if (m45P || m45C)
  {
    free(m45P);
    free(m45C);
    m45P = NULL;
    m45C = NULL;
  }
  if (ntaIni)
  {
    free(ntaIni);
    ntaIni = NULL;
  }
  if (chMem)
    chMemLibera();
}

// ---- Envío de Telegram en pantallas pesadas ----
// Pantallas ligeras entre las que se elige al aparcar para enviar el Telegram
static const int TG_PANTALLAS_LIGERAS[] = {46, 45, 10, 6, 13, 38, 5, 27, 47, 22}; // Gracias, QR Bitcoin, Reloj Rico/No Rico, Astronomía, Calendario, Acuario, Estación Meteorológica, Pong, Cine MSX, Tetris
#define TG_NUM_LIGERAS ((int)(sizeof(TG_PANTALLAS_LIGERAS) / sizeof(TG_PANTALLAS_LIGERAS[0])))
static int tgPantallaLigera = 46;   // la elegida en cada envío
#define TG_ESPERA_VUELTA_MS 10000UL // espera tras enviar, antes de volver a la pesada
static bool tgEsperandoVuelta = false;
static unsigned long tgVueltaMs = 0;
#define TG_ESPERA_LIGERA_MS 15000UL     // espera en la pantalla ligera antes de enviar
static int tgPantallaVuelta = -1;       // pantalla a la que volver tras enviar (-1 = ninguna)
static unsigned long tgDesdeLigera = 0; // cuándo se puso la pantalla ligera

extern CyclicScreenFunction esp32_2432S028RCyclicScreens[];

// true si la pantalla p es una de las 8 pantallas pesadas
static bool esPesada(CyclicScreenFunction p)
{
  return p == esp32_2432S028R_AjedrezScreen || p == esp32_2432S028R_NemesisScreen ||
         p == esp32_2432S028R_AsteroidesScreen || p == esp32_2432S028R_AtractoresScreen ||
         p == esp32_2432S028R_GalaxiasScreen ||
         p == esp32_2432S028R_MinerScreen || p == esp32_2432S028R_BTCprice ||
         p == esp32_2432S028R_ClockScreen;
}

// true si la pantalla actual es pesada
static bool pantallaPesadaActiva()
{
  return esPesada(esp32_2432S028RCyclicScreens[currentDisplayDriver->current_cyclic_screen]);
}

// true si la SIGUIENTE pantalla del ciclo es pesada
static bool siguientePesada()
{
  int sig = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
  return esPesada(esp32_2432S028RCyclicScreens[sig]);
}

// true si las pantallas cambian solas
static bool tgAutoActivo()
{
  return autoPantallas;
}

void analiCadaSegundo(unsigned long frame)
{
  unsigned long epochTime = timeClient.getEpochTime(); // Obtener segundos desde 1970
  uint32_t epoch = (uint32_t)epochTime;                // Epoch sin signo ( aguanta hasta 2106 )
  struct tm timeinfo_buf;
  m8axGmtime((uint32_t)epoch, &timeinfo_buf);
  struct tm *timeinfo = &timeinfo_buf; // Convertir a una estructura de fecha y hora
  int dia = timeinfo->tm_mday;         // Día del mes (1 a 31)
  int mes = timeinfo->tm_mon + 1;      // Mes (1 a 12)
  int anio = timeinfo->tm_year + 1900; // Año (por defecto es desde 1900)
  int horita = timeinfo->tm_hour;      // Hora
  int minutitos = timeinfo->tm_min;    // Minutos
  int segundos = timeinfo->tm_sec;     // Segundos

  extern CyclicScreenFunction esp32_2432S028RCyclicScreens[];
  CyclicScreenFunction pantallaActual = esp32_2432S028RCyclicScreens[currentDisplayDriver->current_cyclic_screen];

  if (nbd && pantallaActual != esp32_2432S028R_GalaxiasScreen)
  {
    free(nbd);
    nbd = NULL;
  }

  if (nemM && pantallaActual != esp32_2432S028R_NemesisScreen)
  {
    free(nemM);
    nemM = NULL;
  }

  if (galM && pantallaActual != esp32_2432S028R_GalaxianScreen)
  {
    free(galM);
    galM = NULL;
  }

  if (astM && pantallaActual != esp32_2432S028R_AsteroidesScreen)
  {
    free(astM);
    astM = NULL;
  }

  if (atrM && pantallaActual != esp32_2432S028R_AtractoresScreen)
  {
    free(atrM);
    atrM = NULL;
  }

  if (demM && pantallaActual != esp32_2432S028R_DemoScreen)
  {
    free(demM);
    demM = NULL;
  }

  if (f3M && pantallaActual != esp32_2432S028R_Fractal3DScreen)
  {
    free(f3M);
    f3M = NULL;
  }

  if (snkM && pantallaActual != esp32_2432S028R_SnakeScreen)
  {
    free(snkM);
    snkM = NULL;
  }

  if (banM && pantallaActual != esp32_2432S028R_BannerScreen)
  {
    free(banM);
    banM = NULL;
  }

  if (dmM && pantallaActual != esp32_2432S028R_DoomScreen)
  {
    free(dmM);
    dmM = NULL;
  }

  if (fhM && pantallaActual != esp32_2432S028R_FlappyHashScreen)
  {
    free(fhM);
    fhM = NULL;
  }

  if (chMem && pantallaActual != esp32_2432S028R_AjedrezScreen)
    chMemLibera();

  if (lifeBuf && pantallaActual != esp32_2432S028R_LifeScreen)
  {
    free(lifeBuf);
    lifeBuf = NULL;
    lf.age = lf.shown = lf.nx = NULL;
  }

  if (hn.lista && pantallaActual != esp32_2432S028R_HanoiScreen)
  {
    free(hn.lista);
    hn.lista = NULL;
  }

  if (m45P && pantallaActual != esp32_2432S028R_HalvingScreen)
  {
    free(m45P);
    free(m45C);
    m45P = NULL;
    m45C = NULL;
  }

  if (ntaIni && pantallaActual != esp32_2432S028R_NotasScreen)
  {
    free(ntaIni);
    ntaIni = NULL;
  }

  ecgMuestrea();

  wxHistMuestrea();

  // Felicitar La Navidad O El Año Nuevo ( 20 dic - 6 ene ), tambien nada mas arrancar
  {
    static long navUltima = -1;
    static bool navArranque = false;
    bool horaValida = (epochTime > 1700000000UL);
    bool epocaNavidad = horaValida && ((mes == 12 && dia >= 20) || (mes == 1 && dia <= 6));
    bool toca = false;
    long clave = ((long)mes * 32 + dia) * 24 + horita;

    if (horaValida && !navArranque)
    {
      navArranque = true;
      if (epocaNavidad)
        toca = true;
    }
    else if (epocaNavidad && minutitos == 30 && (horita % 2 == 0) &&
             ((horita >= 8 && horita <= 15) || (horita >= 19 && horita <= 23) || (horita <= 2)) &&
             dia % 2 == 0 && clave != navUltima)
    {
      toca = true;
    }

    if (toca)
    {
      navUltima = clave;
      if (mes == 12)
      {
        Serial.println("M8AX - Felicitando La Navidad...");
        nevarFelicita("FELIZ NAVIDAD", 100, 35);
      }
      else
      {
        Serial.println("M8AX - Felicitando El Año Nuevo...");
        nevarFelicita("HAPPY NEW YEAR", 200, 25);
      }
    }
  }

  // Dando Esperanzas Al Dueño Del NerdminerV2: Lo Conseguirás... Ostia!!! xD
  rndnumero = esp_random();
  if (rndnumero <= 10031977 && segundos <= 20 && segundos % 2 == 0 && dia % 2 == 0)
  {
    Serial.printf("M8AX - >>> NerdMinerV2 Dando Ánimos Y Esperanza Al Usuario...\n");
    mensajeAnimo(rndnumero);
    hasChangedScreen = true; // repinta la pantalla actual y la barra de abajo
  }

  // Bloque minado: aviso parpadeante cada 5 s ( ES / EN ) hasta que se toque la pantalla
  if (bloqueAvisoActivo && millis() - bloqueAvisoUltimo >= BLOQUE_AVISO_CICLO_MS)
  {
    bloqueAvisoUltimo = millis();
    bool tocado = mensajeBloque(bloqueAvisoIngles);
    bloqueAvisoIngles = !bloqueAvisoIngles;
    hasChangedScreen = true; // repinta la pantalla actual y la barra de abajo
    if (tocado)
      bloqueAvisoActivo = false;
  }

  if (startTime == 0)
  {
    BOT_TOKEN = Settings.botTelegram;    // Bot De Telegram
    CHAT_ID = Settings.ChanelIDTelegram; // ID Del Canal De Telegram
    BOT_TOKEN.trim();
    CHAT_ID.trim();
    if (BOT_TOKEN.length() == 0)
      BOT_TOKEN = "NO CONFIGURADO";
    if (CHAT_ID.length() == 0)
      CHAT_ID = "NO CONFIGURADO";
    zonilla = Settings.Timezone;
    startTime = (epochTime > 1700000000UL) ? epochTime : 0; // Guardar el tiempo de inicio cuando el dispositivo arranca
  }

  if (startTime > 0 && uncontadormas > 50)
  {
    float currentHashRate = mineria.currentHashRate.toFloat();
    int currentTemp = mineria.temp.toInt();

    if (currentHashRate > maxkh)
    {
      maxkh = currentHashRate; // Actualiza el máximo de kh/s
    }

    if (currentHashRate < minkh)
    {
      minkh = currentHashRate; // Actualiza el mínimo de kh/s
    }

    if (currentTemp > maxtemp)
    {
      maxtemp = currentTemp; // Actualiza el máximo de temperatura
    }

    if (currentTemp < mintemp)
    {
      mintemp = currentTemp; // Actualiza el mínimo de temperatura
    }
  }

  // ---- Al arrancar, recupera si el automático se había parado desde la web ----

  static bool autoRestaurado = false;
  if (!autoRestaurado)
  {
    autoRestaurado = true;
    Preferences pp;
    if (pp.begin("m8axpant", true))
    {
      autoPantallas = pp.getBool("auto", true);
      pp.end();
      lastAutoChange = millis();
    }
  }

  migaPantalla = (uint8_t)currentDisplayDriver->current_cyclic_screen;

  // Intervalo cambiado desde la web: la cuenta empieza de nuevo desde ahora
  if (tgIntervaloCambiado)
  {
    tgIntervaloCambiado = false;
    interval = tgMinutos * 60UL;
    lastTelegramEpochTime = epochTime;
    fallosSeguidos = 0;
    sdGuardadoCiclo = false;
    if (tgPantallaVuelta >= 0 && !tgEsperandoVuelta) // estaba aparcado para enviar: vuelve a su pantalla
    {
      tgEsperandoVuelta = true;
      tgVueltaMs = millis();
    }
    Serial.printf("M8AX - Telegram / SD Ahora Cada %u Minutos\n", (unsigned)tgMinutos);
  }

  // En los meses de cambio de hora se comprueba la zona horaria de madrugada ( 0 a 5 h ) cada 2 horas, se envíe o no
  static uint32_t tzMs = 0;
  if ((mes == 3 || mes == 4 || mes == 9 || mes == 10 || mes == 11) && millis() - tzMs >= 7200000UL && horita >= 0 && horita <= 5)
  {
    tzMs = millis();
    ajustarZonaHoraria();
    epochTime = timeClient.getEpochTime();
  }

  // Se envía cuando ha pasado el intervalo elegido desde el arranque y desde el último mensaje

  bool tocaEnviar = startTime > 0 && epochTime - startTime >= interval && epochTime - lastTelegramEpochTime >= interval;

  // Que hay que hacer en este ciclo: Telegram si el bot esta configurado y/o grabar en la SD si hay tarjeta puesta.
  // La tarjeta se comprueba una sola vez por ciclo, sin montarla. Si no hay ninguna de las dos cosas no se hace nada.
  static long tgCicloSd = -1;
  static bool tgSdPuesta = false;
  const bool tgBotOk = (BOT_TOKEN != "NO CONFIGURADO" && CHAT_ID != "NO CONFIGURADO");
  if (tocaEnviar && tgCicloSd != (long)lastTelegramEpochTime)
  {
    tgCicloSd = (long)lastTelegramEpochTime;
    tgSdPuesta = sdPresencia();
  }
  if (tocaEnviar && !tgBotOk && !tgSdPuesta)
  {
    tocaEnviar = false;                // ni Telegram ni SD: no hay nada que enviar ni que grabar
    lastTelegramEpochTime = epochTime; // se vuelve a comprobar en el proximo ciclo
    if (!pantallaPesadaActiva())       // la RAM se libera igual en cada ciclo ( evita fragmentacion ); en una pesada no, porque la esta usando
      liberaPantallasMem();
    Serial.println("M8AX - Sin Telegram Ni SD: No Hay Nada Que Enviar Ni Grabar");
  }
  if (tocaEnviar)
  {
    int pantallaAhora = currentDisplayDriver->current_cyclic_screen;
    if (tgPantallaVuelta >= 0 && pantallaAhora != tgPantallaLigera)
      tgPantallaVuelta = -1; // el usuario cambió de pantalla mientras se esperaba: se cancela la vuelta
    if (tgPantallaVuelta >= 0)
    {
      if (millis() - tgDesdeLigera < TG_ESPERA_LIGERA_MS)
        tocaEnviar = false; // todavía no han pasado los 15 s en la pantalla ligera
    }
    else if (pantallaPesadaActiva())
    {
      tocaEnviar = false; // pantalla pesada: no se envía ahora
      if (!tgAutoActivo())
      {
        tgPantallaVuelta = pantallaAhora; // se aparca en la ligera y se vuelve después
        tgDesdeLigera = millis();
        tgPantallaLigera = TG_PANTALLAS_LIGERAS[esp_random() % TG_NUM_LIGERAS];
        currentDisplayDriver->current_cyclic_screen = tgPantallaLigera;
        liberaPantallasMem(); // la gorda ya se dejo: se libera YA, antes de que dibuje la ligera
        hasChangedScreen = true;
        Serial.printf("M8AX - Pantalla Pesada: Voy A La Pantalla Ligera %d Para Enviar\n", tgPantallaLigera);
      }
    }
    else if (autoPantallas && siguientePesada())
    {
      tocaEnviar = false; // la siguiente es gorda: no se envía
    }
    else if (millis() - lastAutoChange < TG_ESPERA_LIGERA_MS)
    {
      tocaEnviar = false; // pantalla recién cambiada: espera a que se pinte y suelte la RAM de la anterior
    }
  }
  if (tocaEnviar)
  {
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
    // Verificar si los datos de Telegram están configurados
    // libera la RAM de la pantalla actual antes de la conexión segura
    liberaPantallasMem();
    migaEnvio = 1;
    bool enviado = recopilaTelegram(); // Monta el mensaje, lo envía a Telegram si hay bot y lo guarda en la SD
    migaEnvio = 0;

    if (tgPantallaVuelta >= 0)
    {
      tgEsperandoVuelta = true; // la vuelta se hace más abajo, pasados 10 s
      tgVueltaMs = millis();
      Serial.println("M8AX - Telegram Hecho: Espero 10 s Antes De Volver");
    }
    if (enviado)
    {
      fallosSeguidos = 0;
      sdGuardadoCiclo = false;
      lastTelegramEpochTime = epochTime; // Actualiza el tiempo de la última ejecución
    }
    else if (++fallosSeguidos < 4)
    {
      lastTelegramEpochTime = epochTime - interval + ((interval > 300UL) ? 300UL : interval);
    }
    else
    {
      fallosSeguidos = 0;
      sdGuardadoCiclo = false;
      lastTelegramEpochTime = epochTime; // 4 fallos seguidos: espera el intervalo normal
    }
  }

  if (tgEsperandoVuelta)
  {
    if (currentDisplayDriver->current_cyclic_screen != tgPantallaLigera)
    {
      // el usuario cambió de pantalla durante la espera: se cancela la vuelta
      tgEsperandoVuelta = false;
      tgPantallaVuelta = -1;
    }
    else if (millis() - tgVueltaMs >= TG_ESPERA_VUELTA_MS)
    {
      currentDisplayDriver->current_cyclic_screen = tgPantallaVuelta;
      hasChangedScreen = true;
      tgEsperandoVuelta = false;
      tgPantallaVuelta = -1;
      Serial.println("M8AX - Vuelvo A La Pantalla Anterior");
    }
  }

  if (sdColaN && !sdSinTarjeta && !pantallaPesadaActiva() && millis() - sdColaUltimo >= 60000UL) // tarjeta puesta: cada minuto. Ranura vacía: se prueba una vez en cada ciclo de Telegram
  {
    sdColaUltimo = millis(), sdVuelcaCola();
  }
}

void esp32_2432S028R_AnimateCurrentScreen(unsigned long frame)
{
  if (giroPendiente)
  {
    giroPendiente = false;
    tft.setRotation(flipRotation(tft.getRotation()));
    tft.fillScreen(TFT_BLACK); // fuera los restos de antes
    hasChangedScreen = true;   // repinta todo
  }
  webAtender();
  m46Vigila();
  if (sosSonando && currentDisplayDriver->current_cyclic_screen != SOS_IDX)
  {
    sosSonando = false;
    sndNota(0, 0); // se salió de la S O S a mitad de un pitido
  }
  migaPantalla = (uint8_t)currentDisplayDriver->current_cyclic_screen;
  uncontadormas++;
  if (uncontadormas % 5 == 0)
  {
    analiCadaSegundo(frame);
    if (uncontadormas > 1000000)
      uncontadormas = 50;
  }
}

// Variables para controlar el parpadeo con millis()

unsigned long previousMillis = 0;
unsigned long previousTouchMillis = 0;
char currentScreen = 0;

void esp32_2432S028R_DoLedStuff(unsigned long frame)
{
  m8axParpadeoTick();
  unsigned long currentMillis = millis();

  // Check the touch coordinates 110x185 210x240

  if (currentMillis - previousTouchMillis >= 500)
  {
    int16_t t_x, t_y; // To store the touch coordinates
    bool pressed = touch.getXY(t_x, t_y);
    if (pressed)
    {
      autoPantallas = false;
      bloqueAvisoActivo = false;
      if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
      {
        cartelNoToques();
        hasChangedScreen = true;
      }
      else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
      {

        // Touching the top right corner of the screen, roughly in the gray status label.
        // Disabling the screen backlight.

        esp32_2432S028R_AlternateScreenState();
      }
      else if (t_x > 160)
      {

        // next screen
        // Serial.printf("Next Screen Touch( X:%d Y:%d )\n", t_x, t_y);

        currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      }
      else if (t_x < 160)
      {

        // Previus screen
        // Serial.printf("Previus Screen Touch( X:%d Y:%d )\n", t_x, t_y);
        /* Serial.println(currentDisplayDriver->current_cyclic_screen); */

        currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
        if (currentDisplayDriver->current_cyclic_screen < 0)
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
      }
    }
    previousTouchMillis = currentMillis;
  }
  // Simulaciones no: pasa sola cuando acaba el ciclo entero y ha pasado el minuto
  if (autoPantallas && currentDisplayDriver->current_cyclic_screen != SIM_IDX && currentMillis - lastAutoChange >= 60000UL)
  {
    lastAutoChange = currentMillis;
    currentDisplayDriver->current_cyclic_screen =
        (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
  }

  if (currentScreen != currentDisplayDriver->current_cyclic_screen)
  {
    if (currentScreen == SIM_IDX)
      simLibera();
    // Al cambiar de pantalla dejo la fuente como al arrancar, que si no la nueva hereda la de la anterior
    tft.setFreeFont(NULL);
    tft.setTextFont(1);
    tft.setTextSize(1);
    tft.setTextDatum(TL_DATUM);
    hasChangedScreen = true, lastAutoChange = currentMillis, ledsLibres(), ledUltimoManejo = 0;
  }
  currentScreen = currentDisplayDriver->current_cyclic_screen;
  bool minando = (mMonitor.NerdStatus == NM_hashing) || (ledUltimoManejo != 0 && ledHashRate > 0);
  if (minando)
  {
    actualizaLeds();
  }
  else if (mMonitor.NerdStatus == NM_waitingConfig)
  {
    digitalWrite(LED_PIN, LOW);
  }
  else if (mMonitor.NerdStatus == NM_Connecting)
  {
    if (currentMillis - previousMillis >= 500)
    {
      previousMillis = currentMillis;
      digitalWrite(LED_PIN, HIGH);                      // rojo apagado
      digitalWrite(LED_PIN_B, !digitalRead(LED_PIN_B)); // azul parpadea
    }
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: GRÁFICA BTC 24H - Pantalla para ESP32_2432S028R
 *   -----------------------------------------------------------------------
 *
 *   La gráfica del precio de Bitcoin de las últimas 24 horas ( 96 velas de 15 minutos de Binance ).
 *   Línea verde si en 24 h ha subido, roja si ha bajado, con relleno degradado debajo, rejilla con la escala
 *   en USDT, una raya cada 6 horas y un punto blanco en el último precio.
 *
 *   Abajo: variación en 24 h ( % ) y el rango ( mínimo - máximo ) en miles.
 *
 *   Memoria: casi nada. Un array fijo de 96 precios ( 384 bytes ) y nada en el heap: la respuesta de Binance
 *   ( unos 13 KB de texto ) NO se guarda, se lee en trocitos de 128 bytes y solo se apunta el precio de cierre
 *   de cada vela. Sin sprites: se pinta columna a columna directo a la pantalla, como la del ECG.
 *   La petición es la misma de siempre ( HTTPS a Binance ), así que el pico de RAM es el mismo que el de los
 *   precios de la barra de abajo. Se pide al entrar en la pantalla y como mucho cada 5 minutos.
 *
 *   Para activarla:
 *     1) Pegar este bloque justo antes del array esp32_2432S028RCyclicScreens[].
 *     2) Añadir esp32_2432S028R_BTCGraficaScreen al array ( antes de esp32_2432S028R_MensajeScreen, que tiene
 *        que seguir siendo la última ).
 *     3) Añadir a WEB_PANT[], en esa misma posición:
 *          "Gráfica BTC - Precio De Bitcoin De Las Últimas 24 Horas"
 *
 *   VERSIÓN PA / NO PA: es el mismo código. Solo cambia la línea M47_AUTO de abajo:
 *     1 = versión PA ( con cambio automático de pantalla cada minuto )
 *     0 = versión no PA ( sin esa parte )
 *
 ****************************************************************************************************************/

#define M47_AUTO 1 // <<< 1 = PA, 0 = no PA

#define BTCG_N 96                 // velas = 24 h de 15 min
#define BTCG_PX 38                // x donde empieza el trazo ( a la izquierda va la escala )
#define BTCG_PW 280               // ancho del trazo
#define BTCG_PY 22                // y donde empieza el trazo ( encima va la cabecera )
#define BTCG_PH 110               // alto del trazo
#define BTCG_SLICE_MS 5000        // tandas largas, como en las demás
#define BTCG_REFRESCO_MS 300000UL // cada cuánto se piden velas nuevas ( 5 min )
#define BTCG_REINTENTO_MS 20000UL // si falla, reintenta a los 20 s

#define BTCG_HASH_X 94      // x del hashrate ( justo despues de "BTC 24H", que acaba en x = 88 )
#define BTCG_HASH_W 114     // ancho reservado al hashrate ( x 92..205 )
#define BTCG_PREC_W 108     // ancho reservado al precio ( 9 caracteres a 12 px: "$20000000" ), desde x = 208
#define BTCG_C_VERDE 0x5FEA // sube
#define BTCG_C_ROJO 0xFA28  // baja
#define BTCG_C_AMBAR 0xFD20 // textos destacados
#define BTCG_C_GRIDH 0x0140 // rejilla horizontal
#define BTCG_C_GRIDV 0x0260 // rejilla vertical ( cada 6 h )
#define BTCG_C_GRIS 0x7BEF  // textos pequeños

static float btcgC[BTCG_N]; // precios de cierre, de la más vieja a la más nueva
static uint8_t btcgNum = 0; // cuántas velas hay ( 0 = todavía nada )
static unsigned long btcgUltIntento = 0;
static bool btcgInit = false;

static int16_t btcgY[BTCG_PW]; // fila de cada columna ( 0 = arriba )
static int16_t btcgYUlt = 0;   // fila del último precio
static int16_t btcgGY[8];      // filas de la rejilla horizontal
static float btcgGV[8];        // valor de cada fila
static uint8_t btcgNG = 0;
static float btcgMin = 0, btcgMax = 0;
static bool btcgSube = true;

// Pide las velas a Binance y apunta solo el cierre de cada una ( 5º campo ). No guarda la respuesta.
// Formato: [[tiempo,"abre","max","min","cierra","vol",tiempo,"vol",n,"v","v","0"],[...],...]
static bool btcgPide()
{
  if (WiFi.status() != WL_CONNECTED)
    return false;

  const char *hosts[] = {"https://api.binance.com", "https://data-api.binance.vision"};
  for (int h = 0; h < 2; h++)
  {
    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient http;
    http.useHTTP10(true); // sin "chunked": el cuerpo llega tal cual
    http.setTimeout(4000);
    http.setConnectTimeout(3000);
    String url = String(hosts[h]) + "/api/v3/klines?symbol=BTCUSDT&interval=15m&limit=" + String(BTCG_N);
    if (!http.begin(client, url))
      continue;
    Serial.printf("M8AX - Gráfica BTC: Pidiendo Velas ( Heap Libre %u | Max Bloque %u )\n", (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMaxAllocHeap());
    int code = http.GET();
    if (code != HTTP_CODE_OK)
    {
      Serial.printf("M8AX - Error HTTP Binance ( Gráfica BTC, %s ): %d\n", hosts[h], code);
      http.end();
      continue;
    }

    WiFiClient *s = http.getStreamPtr();
    float nuevo[BTCG_N];
    int n = 0, prof = 0, campo = 0;
    bool comillas = false;
    char num[24];
    int nl = 0;
    unsigned long ultDato = millis();
    uint8_t buf[128];
    while (n < BTCG_N && (http.connected() || s->available()) && millis() - ultDato < 4000)
    {
      int disp = s->available();
      if (disp <= 0)
      {
        delay(2);
        continue;
      }
      int leidos = s->readBytes(buf, disp > (int)sizeof(buf) ? (int)sizeof(buf) : disp);
      if (leidos <= 0)
        continue;
      ultDato = millis();
      for (int i = 0; i < leidos && n < BTCG_N; i++)
      {
        char c = (char)buf[i];
        if (comillas)
        {
          if (c == '"')
          {
            comillas = false;
            if (campo == 4 && prof == 2 && nl > 0)
            {
              num[nl] = 0;
              nuevo[n++] = (float)atof(num);
            }
          }
          else if (campo == 4 && prof == 2 && nl < (int)sizeof(num) - 1)
            num[nl++] = c;
          continue;
        }
        if (c == '"')
        {
          comillas = true;
          nl = 0;
        }
        else if (c == '[')
        {
          prof++;
          if (prof == 2)
            campo = 0;
        }
        else if (c == ']')
          prof--;
        else if (c == ',' && prof == 2)
          campo++;
      }
    }
    http.end();

    if (n >= 60) // con menos de 60 velas algo ha ido mal
    {
      for (int i = 0; i < n; i++)
        btcgC[i] = nuevo[i];
      btcgNum = (uint8_t)n;
      Serial.printf("M8AX - Gráfica BTC: %d Velas, Último Cierre %.2f ( Heap Libre %u )\n", n, btcgC[n - 1], (unsigned)ESP.getFreeHeap());
      return true;
    }
    Serial.printf("M8AX - Gráfica BTC: Respuesta Incompleta ( %d Velas )\n", n);
  }
  return false;
}

static int btcgFila(float v, float lo, float hi)
{
  int y = (int)lroundf((BTCG_PH - 1) - (v - lo) / (hi - lo) * (BTCG_PH - 1));
  return y < 0 ? 0 : (y > BTCG_PH - 1 ? BTCG_PH - 1 : y);
}

static uint16_t btcgMezcla(uint16_t a, uint16_t b, uint8_t t) // t = 0 -> a, 255 -> b
{
  int ra = (a >> 11) & 31, ga = (a >> 5) & 63, ba = a & 31;
  int rb = (b >> 11) & 31, gb = (b >> 5) & 63, bb = b & 31;
  int r = ra + ((rb - ra) * t) / 255;
  int g = ga + ((gb - ga) * t) / 255;
  int bl = ba + ((bb - ba) * t) / 255;
  return (uint16_t)((r << 11) | (g << 5) | bl);
}

// Escala ( redondeada para que las etiquetas no bailen ), rejilla y fila de cada columna
static void btcgEscala()
{
  float dmin = btcgC[0], dmax = btcgC[0];
  for (int i = 1; i < btcgNum; i++)
  {
    if (btcgC[i] < dmin)
      dmin = btcgC[i];
    if (btcgC[i] > dmax)
      dmax = btcgC[i];
  }
  btcgMin = dmin;
  btcgMax = dmax;
  btcgSube = (btcgC[btcgNum - 1] >= btcgC[0]);

  float lo = dmin, hi = dmax;
  if (hi - lo < 20)
  {
    float m = (lo + hi) / 2;
    lo = m - 10;
    hi = m + 10;
  }
  float margen = (hi - lo) * 0.08f;
  lo -= margen;
  hi += margen;
  if (lo < 0)
    lo = 0;

  static const float pasos[] = {10, 20, 25, 50, 100, 200, 250, 500, 1000, 2000, 2500, 5000, 10000, 20000, 50000};
  float paso = 50000;
  for (unsigned i = 0; i < sizeof(pasos) / sizeof(pasos[0]); i++)
    if ((hi - lo) / pasos[i] <= 5)
    {
      paso = pasos[i];
      break;
    }

  btcgNG = 0; // el rango se ajusta a los datos; solo las rayas de la rejilla van en números redondos
  for (float g = ceilf(lo / paso) * paso; g <= hi && btcgNG < 8; g += paso)
  {
    btcgGV[btcgNG] = g;
    btcgGY[btcgNG] = btcgFila(g, lo, hi);
    btcgNG++;
  }

  for (int c = 0; c < BTCG_PW; c++) // cada columna interpola entre dos velas
  {
    float pos = (float)c * (btcgNum - 1) / (BTCG_PW - 1);
    int i = (int)pos;
    if (i >= btcgNum - 1)
      i = btcgNum - 2;
    float f = pos - i;
    float v = btcgC[i] + (btcgC[i + 1] - btcgC[i]) * f;
    btcgY[c] = btcgFila(v, lo, hi);
  }
  btcgYUlt = btcgFila(btcgC[btcgNum - 1], lo, hi);
}

// Pinta una columna entera ( fondo, relleno, rejilla, trazo y punto ) y la manda de un golpe
static void btcgPintaCol(int c)
{
  uint16_t col[BTCG_PH];
  const int yc = btcgY[c];
  const uint16_t core = btcgSube ? BTCG_C_VERDE : BTCG_C_ROJO;
  const uint16_t A = btcgSube ? 0x03A0 : 0x4800;
  const uint16_t B = btcgSube ? 0x0240 : 0x3000;
  const uint16_t C = btcgSube ? 0x0120 : 0x1800;

  for (int i = 0; i < BTCG_PH; i++)
    col[i] = 0x0000;
  for (int i = yc; i < BTCG_PH; i++) // relleno degradado debajo del trazo
    col[i] = (i - yc < 8) ? A : ((i - yc < 28) ? B : C);

  if ((c % 3) == 0)
    for (int g = 0; g < btcgNG; g++)
      col[btcgGY[g]] = BTCG_C_GRIDH;
  for (int k = 0; k < 4; k++) // una raya cada 6 h
    if (c == (k * 24 * (BTCG_PW - 1)) / (BTCG_N - 1))
      for (int i = 0; i < BTCG_PH; i += 3)
        col[i] = BTCG_C_GRIDV;
  if ((c % 6) < 3)
    col[btcgYUlt] = btcgMezcla(core, 0x0000, 140); // línea tenue al último precio

  int y0 = yc, y1 = yc; // trazo: tramo vertical que une con las columnas vecinas, sin huecos
  if (c > 0)
    y0 = (btcgY[c - 1] + yc) / 2;
  if (c < BTCG_PW - 1)
    y1 = (yc + btcgY[c + 1]) / 2;
  int a = y0 < y1 ? y0 : y1;
  int b = y0 > y1 ? y0 : y1;
  if (yc < a)
    a = yc;
  if (yc > b)
    b = yc;
  uint16_t brillo = btcgMezcla(core, 0x0000, 170);
  for (int i = a - 1; i <= b + 1; i++)
    if (i >= 0 && i < BTCG_PH)
      col[i] = (i >= a && i <= b) ? core : brillo;

  if (c >= BTCG_PW - 6) // punto blanco en el último precio
  {
    const int dx = c - (BTCG_PW - 1);
    for (int i = btcgYUlt - 4; i <= btcgYUlt + 4; i++)
      if (i >= 0 && i < BTCG_PH && dx * dx + (i - btcgYUlt) * (i - btcgYUlt) <= 9)
        col[i] = 0xFFFF;
  }

  tft.startWrite();
  tft.setAddrWindow(BTCG_PX + c, BTCG_PY, 1, BTCG_PH);
  tft.pushColors(col, BTCG_PH, true);
  tft.endWrite();
}

// Escala a la izquierda y marcas de tiempo debajo del trazo
static void btcgEjes()
{
  char b[16];
  tft.fillRect(0, BTCG_PY, BTCG_PX, BTCG_PH, TFT_BLACK);
  tft.fillRect(0, BTCG_PY + BTCG_PH + 1, 320, 8, TFT_BLACK);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextPadding(0);

  tft.setTextDatum(MR_DATUM);
  tft.setTextColor(BTCG_C_GRIS, TFT_BLACK);
  for (int g = 0; g < btcgNG; g++)
  {
    snprintf(b, sizeof(b), "%d", (int)(btcgGV[g] + 0.5f));
    tft.drawString(b, BTCG_PX - 2, BTCG_PY + btcgGY[g]);
  }

  const int yT = BTCG_PY + BTCG_PH + 1;
  tft.setTextDatum(TL_DATUM);
  tft.drawString("-24h", BTCG_PX, yT);
  tft.drawString("-12h", BTCG_PX + (BTCG_PW / 2) - 12, yT);
  tft.setTextDatum(TR_DATUM);
  tft.drawString("AHORA", BTCG_PX + BTCG_PW, yT);
  tft.setTextDatum(TL_DATUM);
}

// Hashrate del minero justo detras de "BTC 24H". Solo se repinta si cambia el texto.
static char btcgHashTxt[12] = "";
static void btcgHash(bool forzar)
{
  float h = mineria.currentHashRate.toFloat();
  char t[12];
  if (h < 1000.0f)
    snprintf(t, sizeof(t), "%.2f", h);
  else
    snprintf(t, sizeof(t), "%.1f", h);
  if (!forzar && strcmp(t, btcgHashTxt) == 0)
    return;
  strncpy(btcgHashTxt, t, sizeof(btcgHashTxt) - 1);
  btcgHashTxt[sizeof(btcgHashTxt) - 1] = 0;

  tft.fillRect(BTCG_HASH_X - 2, 0, BTCG_HASH_W, 19, TFT_BLACK);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
  tft.setTextSize(2);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.drawString(t, BTCG_HASH_X, 2);
  int w = tft.textWidth(t);
  tft.setTextSize(1);
  tft.setTextColor(BTCG_C_GRIS, TFT_BLACK);
  tft.drawString("KH/s", BTCG_HASH_X + w + 2, 9);
  tft.setTextSize(2);
}

static void btcgCabecera(const char *precio, uint16_t col)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.drawString("BTC 24H", 4, 2);
  tft.setTextDatum(TR_DATUM);
  tft.setTextColor(col, TFT_BLACK);
  tft.setTextPadding(BTCG_PREC_W);
  tft.drawString(precio, 316, 2);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
  tft.drawFastHLine(0, 19, 320, 0x0410);
  btcgHash(true);
}

static void btcgHud(const char *izq, uint16_t colIzq, const char *der)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextPadding(150);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(colIzq, TFT_BLACK);
  tft.drawString(izq, 4, 153);
  tft.setTextDatum(TR_DATUM);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString(der, 316, 153);
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

static void btcgMensaje(const char *txt)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextPadding(0);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(BTCG_C_AMBAR, TFT_BLACK);
  tft.drawString(txt, 160, BTCG_PY + BTCG_PH / 2);
  tft.setTextDatum(TL_DATUM);
}

// Repinta todo: trazo, ejes, cabecera y textos de abajo
static void btcgPintaTodo()
{
  if (btcgNum < 2)
  {
    btcgCabecera("---", BTCG_C_GRIS);
    btcgMensaje("SIN DATOS DE BINANCE");
    return;
  }
  btcgEscala();
  for (int c = 0; c < BTCG_PW; c++)
    btcgPintaCol(c);
  btcgEjes();

  const uint16_t col = btcgSube ? BTCG_C_VERDE : BTCG_C_ROJO;
  const float ult = btcgC[btcgNum - 1];
  char p[24], izq[24], der[24];
  snprintf(p, sizeof(p), "$%d", (int)(ult + 0.5f));
  btcgCabecera(p, col);
  float var = (btcgC[0] > 0) ? (ult - btcgC[0]) * 100.0f / btcgC[0] : 0;
  snprintf(izq, sizeof(izq), "24H %+.2f%%", var);
  snprintf(der, sizeof(der), "%.1fk-%.1fk", btcgMin / 1000.0f, btcgMax / 1000.0f);
  btcgHud(izq, col, der);
}

void esp32_2432S028R_BTCGraficaScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  Serial.printf("M8AX - %s >>> Completados %s Share(s), %s Khashes, Prom. Hashrate %s KH/s %s°\n",
                mineria.currentTime.c_str(), mineria.completedShares.c_str(), mineria.totalKHashes.c_str(), mineria.currentHashRate.c_str(), mineria.temp.c_str());

  bool redraw = hasChangedScreen;
  if (!btcgInit)
  {
    btcgInit = true;
    redraw = true;
  }
  if (redraw)
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);

  // Velas nuevas: al entrar si no hay ( o si son viejas ) y luego como mucho cada 5 min
  const unsigned long espera = (btcgNum > 0) ? BTCG_REFRESCO_MS : BTCG_REINTENTO_MS;
  if (btcgUltIntento == 0 || millis() - btcgUltIntento >= espera)
  {
    if (btcgNum == 0)
    {
      btcgMensaje("CARGANDO...");
    }
    btcgUltIntento = millis();
    btcgPide();
    redraw = true;
  }
  if (redraw)
  {
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    btcgPintaTodo();
  }
  printPoolData(); // pie de las criptos ( solo se repinta cuando toca )
  hasChangedScreen = false;

  unsigned long start = millis();
  unsigned long lastTouchChk = 0;
  manejandoLeds(mineria.currentHashRate.toFloat());

  while (millis() - start < BTCG_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Tactil ( misma logica que esp32_2432S028R_DoLedStuff ) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
#if M47_AUTO
        autoPantallas = false;
#endif
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

#if M47_AUTO
    // Cambio automático cada 1 minuto
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }
#endif

    // ---- Hashrate (cada segundo) ----
    static unsigned long btcgUltHash = 0;
    if (now - btcgUltHash >= 1000)
    {
      btcgUltHash = now;
      mineria = getMiningData(mElapsed);
      btcgHash(false);
    }

    manejandoLeds(mineria.currentHashRate.toFloat());
    actualizaLeds();
    webAtender();
    delay(10);
  }
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  cuentita++;
  if (cuentita == 15)
  {
    ajustarZonaHoraria();
    obtenerLocYTemp();
    obtenerVariacionesBTC(variacion1dia, variacion1semana);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: PRECIOS CRIPTO - Pantalla para ESP32_2432S028R
 *   -----------------------------------------------------------------------
 *
 *   Los 18 precios de Binance de la barra de abajo, todos a la vez: 3 columnas x 6 filas, una celda por moneda
 *   con el símbolo, el precio en USDT y una flecha verde si ha subido o naranja si ha bajado en la última
 *   petición ( el marco de la celda toma el mismo color ). Arriba, a la izquierda, va el título ( si todavía no ha
 *   llegado ningún precio desde el arranque avisa con "ESPERANDO PRECIOS..." ), después la hora con segundos y,
 *   pegado a la derecha, el hashrate.
 *
 *   No pide nada a Binance por su cuenta: usa los mismos criptos[] que rellena printPoolData() ( la barra de
 *   abajo ) como mucho cada 5 minutos, así que no gasta red ni RAM extra. Sin sprites y sin heap: pinta directo
 *   en la pantalla y solo repinta las celdas cuyo precio o flecha han cambiado.
 *
 *   LEDs: igual que en la pantalla del minero ( manejandoLeds() con el hashrate; el parpadeo lo hace
 *   actualizaLeds() desde DoLedStuff ).
 *
 *   Para activarla:
 *     1) Pegar este bloque justo antes del array esp32_2432S028RCyclicScreens[].
 *     2) Añadir esp32_2432S028R_PreciosScreen al array, justo antes de esp32_2432S028R_BannerScreen.
 *     3) Añadir a WEB_PANT[], en esa misma posición:
 *          "Precios Cripto - Los 18 Precios De Binance A La Vez, Con Flechas De Sube Y Baja"
 *     4) Repasar TG_PANTALLAS_LIGERAS[]: lleva números de pantalla fijos y, al meter o mover una pantalla,
 *        se mueven todos los números de las que van detrás.
 *
 *   VERSIÓN PA / NO PA: es el mismo código, no hay nada que cambiar.
 *
 ****************************************************************************************************************/

#define PRC_COLS 3 // columnas ( 18 monedas = 3 columnas x 6 filas )
#define PRC_X0 2   // x de la primera columna
#define PRC_Y0 22  // y de la primera fila ( arriba va el título )
#define PRC_CW 104 // ancho de cada celda
#define PRC_CH 22  // alto de cada celda
#define PRC_PX 106 // paso horizontal entre celdas
#define PRC_PY 24  // paso vertical entre celdas

static float prcPrecio[NUM_CRIPTOS]; // último precio pintado en cada celda
static int8_t prcTend[NUM_CRIPTOS];  // última flecha pintada en cada celda
static int8_t prcOkAnt = -1;         // estado del título que se pintó ( -1 = nada )
static bool prcInit = false;         // false hasta la primera vez que se pinta la pantalla

static char prcHoraUlt[10] = ""; // últimos textos pintados en la cabecera ( solo se repinta lo que cambia )
static char prcHashUlt[12] = "";
static int16_t prcXHora = 0, prcWHora = 0;  // dónde va la hora y el ancho que se le reserva
static int16_t prcXHashD = 0, prcWHash = 0; // borde derecho de las cifras del hashrate y ancho que se les reserva
static bool prcUnidad = true;               // "KH/s" pequeño detrás del hashrate ( solo se quita si no cabe )

// Cabecera: a la izquierda el título ( normal, o aviso si todavía no ha llegado ningún precio ), después la hora con
// segundos y el hashrate pegado a la derecha. Si no caben los tres, el título pasa a "PRECIOS CRIPTO" y, si aun así
// no cabe, se quita el "KH/s". Los anchos se miden con el peor caso de cada texto, así el diseño no baila.
static void prcTitulo(bool ok)
{
  const char *tit = ok ? "PRECIOS CRIPTO - USDT" : "ESPERANDO PRECIOS...";
  tft.setFreeFont(NULL);
  tft.setTextSize(1);
  tft.setTextPadding(0);

  tft.setTextFont(1);
  const int wUni = tft.textWidth("KH/s");
  tft.setTextFont(2);
  int wTit = tft.textWidth(tit);
  const int wHora = tft.textWidth("88:88:88");
  const int wH1 = tft.textWidth("888.88"), wH2 = tft.textWidth("8888.8");
  const int wHash = wH1 > wH2 ? wH1 : wH2;
  const int hueco = 6; // mínimo entre bloques

  prcUnidad = true;
  int necesita = 2 + wTit + hueco + wHora + hueco + wHash + 3 + wUni + 2;
  if (necesita > 320 && ok)
  {
    tit = "PRECIOS CRIPTO";
    wTit = tft.textWidth(tit);
    necesita = 2 + wTit + hueco + wHora + hueco + wHash + 3 + wUni + 2;
  }
  if (necesita > 320)
    prcUnidad = false;

  const int derecha = 318 - (prcUnidad ? wUni + 3 : 0); // borde derecho de las cifras del hashrate
  const int izqHash = derecha - wHash;
  const int finTit = 2 + wTit;
  prcWHora = wHora;
  prcXHora = finTit + ((izqHash - finTit) - wHora) / 2; // la hora centrada en el hueco que deja el título
  prcXHashD = derecha;
  prcWHash = wHash;

  tft.fillRect(0, 0, 320, 21, TFT_BLACK);
  tft.setTextFont(2);
  tft.setTextDatum(ML_DATUM);
  tft.setTextColor(ok ? 0xFEA0 : TFT_ORANGE, TFT_BLACK);
  tft.drawString(tit, 2, 10);
  if (prcUnidad)
  {
    tft.setTextFont(1);
    tft.setTextDatum(TR_DATUM);
    tft.setTextColor(0x7BEF, TFT_BLACK);
    tft.drawString("KH/s", 318, 8);
  }
  tft.drawFastHLine(0, 20, 320, 0x4208);
  prcHoraUlt[0] = 0; // obliga a pintar la hora y el hashrate
  prcHashUlt[0] = 0;
}

// Hora con segundos y hashrate de la cabecera. Solo se repinta el texto que ha cambiado.
static void prcCabecera()
{
  char hora[10], hash[12];
  const uint32_t epoch = (uint32_t)timeClient.getEpochTime();
  if (epoch > 1700000000UL)
  {
    struct tm ti;
    m8axGmtime(epoch, &ti);
    snprintf(hora, sizeof(hora), "%02d:%02d:%02d", ti.tm_hour, ti.tm_min, ti.tm_sec);
  }
  else
    snprintf(hora, sizeof(hora), "--:--:--"); // la hora de internet todavía no ha llegado
  snprintf(hash, sizeof(hash), "%s", mineria.currentHashRate.length() > 0 ? mineria.currentHashRate.c_str() : "---");

  tft.setFreeFont(NULL);
  tft.setTextFont(2);
  tft.setTextSize(1);
  if (strcmp(hora, prcHoraUlt) != 0)
  {
    snprintf(prcHoraUlt, sizeof(prcHoraUlt), "%s", hora);
    tft.setTextDatum(ML_DATUM);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextPadding(prcWHora);
    tft.drawString(hora, prcXHora, 10);
  }
  if (strcmp(hash, prcHashUlt) != 0)
  {
    snprintf(prcHashUlt, sizeof(prcHashUlt), "%s", hash);
    tft.setTextDatum(MR_DATUM);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.setTextPadding(prcWHash);
    tft.drawString(hash, prcXHashD, 10);
  }
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

// Una celda: marco del color de la tendencia, símbolo a la izquierda, precio a la derecha y flecha en el borde
static void prcCelda(int i)
{
  const int x = PRC_X0 + (i % PRC_COLS) * PRC_PX;
  const int y = PRC_Y0 + (i / PRC_COLS) * PRC_PY;
  const int cy = y + PRC_CH / 2;
  const uint16_t fondo = 0x10A2;
  const uint16_t colorT = criptos[i].tendencia > 0 ? BARRA_COLOR_SUBE : (criptos[i].tendencia < 0 ? BARRA_COLOR_BAJA : (uint16_t)0x4208);

  tft.fillRoundRect(x, y, PRC_CW, PRC_CH, 4, fondo);
  tft.drawRoundRect(x, y, PRC_CW, PRC_CH, 4, colorT);
  tft.setTextFont(2);
  tft.setTextSize(1);
  tft.setTextPadding(0);
  tft.setTextDatum(ML_DATUM);
  tft.setTextColor(TFT_CYAN, fondo);
  tft.drawString(criptos[i].simbolo, x + 5, cy);
  tft.setTextDatum(MR_DATUM);
  tft.setTextColor(criptos[i].precio > 0 ? TFT_WHITE : (uint16_t)0x8410, fondo);
  tft.drawString(formatoPrecio(criptos[i].precio), x + PRC_CW - 15, cy);

  const int fx = x + PRC_CW - 9; // centro de la flecha
  if (criptos[i].tendencia > 0)
    tft.fillTriangle(fx - 4, cy + 3, fx + 4, cy + 3, fx, cy - 4, BARRA_COLOR_SUBE);
  else if (criptos[i].tendencia < 0)
    tft.fillTriangle(fx - 4, cy - 3, fx + 4, cy - 3, fx, cy + 4, BARRA_COLOR_BAJA);
}

void esp32_2432S028R_PreciosScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);

  const bool redraw = hasChangedScreen || !prcInit;
  const bool ok = (ultimoOkCriptos != 0);
  if (redraw)
  {
    prcInit = true;
    tft.fillRect(0, 0, 320, 170, TFT_BLACK);
    prcOkAnt = -1;
    for (int i = 0; i < NUM_CRIPTOS; i++)
      prcTend[i] = 99; // valor imposible: obliga a pintar todas las celdas
  }
  if (prcOkAnt != (int8_t)ok)
  {
    prcTitulo(ok);
    prcOkAnt = (int8_t)ok;
  }
  for (int i = 0; i < NUM_CRIPTOS; i++)
  {
    if (prcTend[i] != criptos[i].tendencia || prcPrecio[i] != criptos[i].precio)
    {
      prcCelda(i);
      prcTend[i] = criptos[i].tendencia;
      prcPrecio[i] = criptos[i].precio;
    }
  }
  prcCabecera(); // hora con segundos y hashrate de la cabecera ( solo repinta lo que cambia )
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);

  printPoolData(); // barra de abajo, solo se repinta cuando toca
  hasChangedScreen = false;
  manejandoLeds(mineria.currentHashRate.toFloat());
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: CINE MSX - "El Minero De M8AX" ( película de 1 minuto en bucle )
 *   ------------------------------------------------------------------------------
 *
 *   Arriba: fecha y hora a la izquierda y hashrate a la derecha. Debajo, la película a 160x112 puntos ampliados x2.
 *
 *   RAM: nada de TFT_eSprite ni malloc. Los dibujos están en flash y la imagen se compone LÍNEA A LÍNEA en dos
 *   buffers pequeños en la pila ( 960 bytes ), así no hay parpadeo ni hacen falta bloques grandes de RAM.
 *
 ****************************************************************************************************************/

#define CINE_W 160
#define CINE_H 112
#define CINE_Y0 16         // primera fila de la película en la pantalla
#define CINE_DUR 60000UL   // duración total
#define CINE_FRAME_MS 90UL // ~11 fotogramas por segundo
#define CINE_SLICE_MS 1000UL

// Paleta MSX ( TMS9918 ) en RGB565
#define CN_NEG 0x0000
#define CN_VER 0x2648
#define CN_VERC 0x5EEF
#define CN_AZU 0x52BD
#define CN_AZUC 0x7BBF
#define CN_ROJO 0xD28A
#define CN_ROJC 0xFBCF
#define CN_CIAN 0x475E
#define CN_AMA 0xD60A
#define CN_AMAC 0xE670
#define CN_VERO 0x2584
#define CN_MAG 0xCAD7
#define CN_GRIS 0xCE59
#define CN_BLA 0xFFFF
#define CN_PIEL 0xFE52
#define CN_MARR 0x8A22
#define CN_NARA 0xFC60
#define CN_NOCHE 0x0009

static uint16_t *cineL = NULL; // línea que se está componiendo ( apunta a un buffer de la pila )
static int cineFila = 0, cineOx = 0, cineOy = 0;
static unsigned long cineT0 = 0, cineVisto = 0;
static char cineHoraUlt[40] = "", cineHashUlt[20] = "";

// ---- Sprites ( en flash ) ----
static const char *const CINE_CABEZA[9] = {
    "...hhhhhh...", "..hhhhhhhh..", "..hhsssssh..", "..hsssssss..", "..sskssks...",
    "..ssssssss..", "..ssssssss..", "...ssrrss...", "....ssss...."};
static const char *const CINE_QUIETO[7] = {
    "..cccccccc..", ".cccccccccc.", ".sccccccccs.", ".s.cccccc.s.", "...nnnnnn...", "...nn..nn...", "..kkk..kkk.."};
static const char *const CINE_ANDA1[7] = {
    "..cccccccc..", ".cccccccccc.", "sccccccccccs", "...cccccc...", "...nnnnnn...", "..nn....nn..", ".kkk....kkk."};
static const char *const CINE_ANDA2[7] = {
    "..cccccccc..", "..cccccccc..", "..csccccsc..", "...cccccc...", "....nnnn....", "....nnnn....", "....kkkkk..."};
static const char *const CINE_FIESTA[7] = {
    "cccccccccccc", "..cccccccc..", "..cccccccc..", "...cccccc...", "...nnnnnn...", "..nn....nn..", ".kk......kk."};
static const char *const CINE_GATO[8] = {
    "o.o.......", "ooo.......", "kok.....o.", "ooo.....o.", ".ooooooo..", ".oooooooo.", ".oooooooo.", ".o.o..o.o."};
static const char *const CINE_MONEDA[8] = {
    "..yyyy..", ".ykkkyy.", "yykyykyy", "yykkkyyy", "yykyykyy", "yykyykyy", ".ykkkyy.", "..yyyy.."};

// ---- Primitivas: cada una solo pinta su trozo de la línea actual ----
static void cineR(int x, int y, int w, int h, uint16_t c)
{
  x += cineOx;
  y += cineOy;
  if (cineFila < y || cineFila >= y + h)
    return;
  int a = x < 0 ? 0 : x, b = x + w > CINE_W ? CINE_W : x + w;
  for (; a < b; a++)
    cineL[a] = c;
}

static void cineS(const char *const *d, int filas, int x, int y, int esc, bool flip, uint16_t camisa)
{
  const int rel = cineFila - (y + cineOy);
  if (rel < 0 || rel >= filas * esc)
    return;
  const char *f = d[rel / esc];
  const int an = strlen(f);
  for (int i = 0; i < an; i++)
  {
    uint16_t c;
    switch (f[flip ? an - 1 - i : i])
    {
    case 'h':
      c = CN_MARR;
      break;
    case 's':
      c = CN_PIEL;
      break;
    case 'k':
      c = CN_NEG;
      break;
    case 'r':
      c = CN_ROJO;
      break;
    case 'c':
      c = camisa;
      break;
    case 'n':
      c = CN_AZU;
      break;
    case 'o':
      c = CN_NARA;
      break;
    case 'y':
      c = CN_AMA;
      break;
    default:
      continue;
    }
    cineR(x + i * esc, y + rel / esc * esc, esc, esc, c);
  }
}

// Letra 3x5: cada dígito octal es una fila
static uint16_t cineGlifo(char c)
{
  static const uint16_t L[26] = {025755, 065656, 034443, 065556, 074647, 074644, 034553, 055755, 072227,
                                 011152, 055655, 044447, 057755, 065555, 025552, 065644, 025563, 065655,
                                 034216, 072222, 055557, 055552, 055775, 055255, 055222, 071247};
  static const uint16_t N[10] = {075557, 026227, 061247, 061216, 055711, 074616, 034652, 071222, 025252, 025316};
  if (c >= 'A' && c <= 'Z')
    return L[c - 'A'];
  if (c >= '0' && c <= '9')
    return N[c - '0'];
  switch (c)
  {
  case '!':
    return 022202;
  case '?':
    return 061202;
  case '.':
    return 000002;
  case ',':
    return 000024;
  case ':':
    return 002020;
  case '-':
    return 000700;
  case '+':
    return 002720;
  case '~':
    return 070655; // Ñ
  }
  return 0;
}

static void cineTxt(const char *s, int x, int y, uint16_t col, int esc)
{
  const int rel = cineFila - (y + cineOy);
  if (rel < 0 || rel >= 5 * esc)
    return;
  const int f = rel / esc;
  for (; *s; s++, x += 4 * esc)
  {
    const int bits = (cineGlifo(*s) >> (3 * (4 - f))) & 7;
    for (int i = 0; i < 3; i++)
      if (bits & (4 >> i))
        cineR(x + i * esc, y + f * esc, esc, esc, col);
  }
}

static void cineCentro(const char *s, int y, uint16_t col, int esc)
{
  cineTxt(s, (CINE_W - ((int)strlen(s) * 4 - 1) * esc) / 2, y, col, esc);
}

static void cineRotulo(const char *s, uint16_t col)
{
  cineR(0, 96, CINE_W, 16, CN_NEG);
  cineR(2, 97, CINE_W - 4, 1, CN_AZUC);
  cineR(2, 110, CINE_W - 4, 1, CN_AZUC);
  cineCentro(s, 101, col, 1);
}

// M de 5 columnas, para que en grande se lea bien
static void cineM(int x, int y, int esc, uint16_t col)
{
  static const uint8_t M5[5] = {17, 27, 21, 17, 17};
  for (int f = 0; f < 5; f++)
    for (int i = 0; i < 5; i++)
      if (M5[f] & (16 >> i))
        cineR(x + i * esc, y + f * esc, esc, esc, col);
}

// Premio del bloque en satoshis: empieza en 50 BTC y se divide entre 2 cada 210000 bloques ( halving )
static uint64_t cinePremio()
{
  const long altura = alturabloque.toInt(); // la que ya tenga el minero, no se pide nada a internet
  long n;
  if (altura > 0)
    n = altura / 210000L;
  else // todavía sin altura: se calcula por la fecha ( el próximo halving cae hacia abril de 2028 )
    n = ((uint32_t)timeClient.getEpochTime() < 1838000000UL) ? 4 : 5;
  return n >= 33 ? 0 : (5000000000ULL >> n); // a partir del halving 33 ya no hay subsidio
}

// "BOOM!" gigante
static void cineBoom(int y, uint16_t col)
{
  cineTxt("BOO", 17, y, col, 6);
  cineM(89, y, 6, col);
  cineTxt("!", 125, y, col, 6);
}

static inline uint32_t cineAzar(uint32_t i) { return (i * 2654435761UL) >> 8; }

static void cineEstrellas(uint32_t t, int alto)
{
  for (int i = 0; i < 26; i++)
  {
    const uint32_t a = cineAzar(i + 7);
    if (((t / 300) + i) % 7)
      cineR(a % CINE_W, (a >> 8) % alto, 1, 1, (i % 3) ? CN_BLA : CN_AMAC);
  }
}

// M8AX: pose 0 quieto, 1 andando, 2 de fiesta. cara 0 normal, 1 dormido, 2 boca abierta
static void cineTipo(int x, int y, int pose, uint32_t t, bool flip, uint16_t camisa, int cara)
{
  const char *const *cuerpo = CINE_QUIETO;
  if (pose == 1)
    cuerpo = ((t / 180) & 1) ? CINE_ANDA1 : CINE_ANDA2;
  if (pose == 2)
  {
    cuerpo = CINE_FIESTA;
    const int sube = ((t / 200) & 1) * 4;
    cineR(x, y + 6 + sube, 2, 14 - sube, CN_PIEL); // brazos arriba
    cineR(x + 22, y + 10 - sube, 2, 10 + sube, CN_PIEL);
  }
  cineS(CINE_CABEZA, 9, x, y, 2, flip, camisa);
  cineS(cuerpo, 7, x, y + 18, 2, flip, camisa);
  const int ox = flip ? 2 : 0;
  if (cara == 1)
  {
    cineR(x + 8 - ox, y + 8, 8, 2, CN_PIEL);
    cineR(x + 8 - ox, y + 9, 3, 1, CN_NEG);
    cineR(x + 14 - ox, y + 9, 3, 1, CN_NEG);
  }
  if (cara == 2)
    cineR(x + 10, y + 13, 4, 4, CN_NEG);
}

// El minero: una CYD con pantalla y led
static void cineMinero(int x, int y, uint32_t t, int estado) // 0 apagado, 1 minando, 2 ¡bloque!
{
  cineR(x, y, 22, 16, CN_AMA); // placa amarilla de la CYD
  cineR(x, y, 1, 1, CN_NEG);   // agujeros de las esquinas
  cineR(x + 21, y, 1, 1, CN_NEG);
  cineR(x, y + 15, 1, 1, CN_NEG);
  cineR(x + 21, y + 15, 1, 1, CN_NEG);
  cineR(x - 2, y + 6, 2, 4, CN_GRIS); // USB
  cineR(x + 2, y + 2, 18, 10, CN_NEG);
  if (estado == 1)
    for (int i = 0; i < 4; i++)
      cineR(x + 3, y + 3 + i * 2, 3 + cineAzar(t / 180 + i) % 13, 1, CN_VER);
  if (estado == 2)
  {
    cineR(x + 2, y + 2, 18, 10, ((t / 150) & 1) ? CN_VERC : CN_BLA);
    cineTxt("OK!", x + 6, y + 4, CN_NEG, 1);
  }
  if (estado)
    cineR(x + 17, y + 13, 2, 2, ((t / 400) & 1) ? CN_ROJC : CN_VERC);
}

// Habitación: pared, ventana ( día o noche ), mesa y suelo
static void cineCuarto(uint32_t t, bool noche)
{
  cineR(0, 0, CINE_W, 92, noche ? 0x2109 : 0x9CD6);
  cineR(0, 92, CINE_W, 4, CN_MARR);
  cineR(10, 12, 40, 32, CN_BLA);
  cineR(12, 14, 36, 28, noche ? CN_NOCHE : CN_CIAN);
  if (noche)
  {
    cineR(38, 18, 6, 8, CN_AMAC);
    cineR(37, 19, 8, 6, CN_AMAC);
    cineR(17, 20, 1, 1, CN_BLA);
    cineR(27, 34, 1, 1, CN_BLA);
  }
  else
  {
    cineR(36, 18, 8, 8, CN_AMA);
    cineR(16 + (t / 500) % 14, 30, 12, 4, CN_BLA);
  }
  cineR(29, 14, 2, 28, CN_BLA);
  cineR(98, 68, 52, 4, CN_NARA); // mesa
  cineR(102, 72, 4, 20, CN_MARR);
  cineR(142, 72, 4, 20, CN_MARR);
}

static void cineCalle(uint32_t t, int scroll)
{
  cineR(0, 0, CINE_W, 80, CN_CIAN);
  cineR(20 + (t / 300) % 120, 8, 22, 5, CN_BLA);
  cineR(26 + (t / 300) % 120, 5, 10, 3, CN_BLA);
  for (int i = 0; i < 6; i++)
  {
    const int x = ((i * 36 - scroll) % 216 + 216) % 216 - 36;
    const int h = 24 + cineAzar(i + 3) % 26;
    cineR(x, 80 - h, 30, h, (i & 1) ? CN_ROJO : CN_AZUC);
    for (int v = 0; v < 6; v++)
      cineR(x + 5 + (v % 3) * 8, 84 - h + (v / 3) * 9, 4, 5, CN_AMAC);
  }
  cineR(0, 80, CINE_W, 12, CN_GRIS);
  cineR(0, 92, CINE_W, 4, CN_VERO);
}

// ---- La película. Se llama una vez por cada línea; t = milisegundos desde el principio ----
static void cineEscena(uint32_t t)
{
  char b[44];
  if (t < 6000) // TÍTULOS
  {
    cineEstrellas(t, 96);
    cineCentro("M8AX PRESENTA", 8, CN_AZUC, 1);
    if (t > 800)
    {
      cineTxt("EL", 24, 22, CN_AMA, 3);
      cineM(60, 22, 3, CN_AMA);
      cineTxt("INERO", 78, 22, CN_AMA, 3);
    }
    if (t > 1600)
    {
      cineTxt("DE", 36, 42, CN_AMA, 3);
      cineM(72, 42, 3, CN_AMA);
      cineTxt("8AX", 90, 42, CN_AMA, 3);
    }
    if (t > 2600)
      cineS(CINE_MONEDA, 8, 68, 66, 3, ((t / 300) & 1), 0);
    cineRotulo("UNA PELICULA DE ESPERAR MUCHO", CN_BLA);
  }
  else if (t < 14000) // LA COMPRA
  {
    const uint32_t s = t - 6000;
    cineCalle(t, 0);
    cineR(100, 38, 50, 54, CN_MARR); // puesto
    for (int i = 0; i < 7; i++)
      cineR(96 + i * 8, 34, 8, 10, (i & 1) ? CN_BLA : CN_ROJO);
    cineTxt("MINEROS CYD", 103, 47, CN_AMAC, 1);
    cineTipo(116, 52, 0, t, true, CN_VERO, 0); // vendedor
    cineR(98, 74, 54, 18, CN_NARA);
    const int x = s < 2800 ? -24 + (int)(s * 94 / 2800) : 70;
    cineTipo(x, 60, s < 2800 ? 1 : 0, t, false, CN_ROJO, 0);
    if (s > 3000 && s < 4600) // va la moneda...
      cineS(CINE_MONEDA, 8, 90 + (s - 3000) * 30 / 1600, 56 - ((s / 200) & 1) * 3, 1, false, 0);
    if (s > 4800) // ...y viene el minero
      cineMinero(s < 6200 ? 112 - (int)((s - 4800) * 42 / 1400) : 70, 58, t, 0);
    cineRotulo(s < 3000 ? "UN DIA, M8AX SE ANIMA..." : (s < 5800 ? "COMPRA UN MINERO CYD M8AX" : "Y SALE MAS CONTENTO QUE NADA!"), CN_BLA);
  }
  else if (t < 20000) // A CASA Y ENCHUFAR
  {
    const uint32_t s = t - 14000;
    if (s < 3000)
    {
      cineCalle(t, s / 30);
      cineTipo(68, 60, 1, t, false, CN_ROJO, 0);
      cineMinero(69, 43, t, 0);
      cineRotulo("SE VA A CASA CONTENTISIMO", CN_BLA);
    }
    else
    {
      cineCuarto(t, false);
      cineTipo(68, 60, 0, t, false, CN_ROJO, 0);
      cineR(122, 60, 2, 8, CN_NEG);
      cineMinero(112, 52, t, s > 4200 ? 1 : 0);
      cineRotulo(s > 4200 ? "Y A MINAR!" : "LO ENCHUFA...", CN_AMAC);
    }
  }
  else if (t < 28000) // MIRA Y MIRA
  {
    const uint32_t s = t - 20000;
    cineCuarto(t, false);
    cineMinero(112, 52, t, 1);
    cineR(70, 68, 3, 24, CN_MARR); // silla
    cineR(70, 84, 16, 3, CN_MARR);
    cineTipo(74, 60, 0, t, false, CN_ROJO, (s % 2200) > 2000 ? 1 : 0);
    cineR(72, 12, 17, 17, CN_BLA); // reloj de pared
    cineR(80, 20, 1, 1, CN_NEG);
    const int p = (s / 150) % 4;
    static const int8_t DX[4] = {0, 1, 0, -1}, DY[4] = {-1, 0, 1, 0};
    for (int i = 1; i < 7; i++)
      cineR(80 + DX[p] * i, 20 + DY[p] * i, 1, 1, CN_NEG);
    cineRotulo(s < 2600 ? "LO MIRA..." : (s < 5200 ? "Y LO MIRA..." : "Y LO VUELVE A MIRAR..."), CN_BLA);
  }
  else if (t < 37000) // PASAN LOS DÍAS
  {
    const uint32_t s = t - 28000;
    const int dia = 1 + (int)((uint64_t)s * s / 222000UL); // cada vez más deprisa
    const bool noche = (s / 600) & 1;
    cineCuarto(t, noche);
    cineMinero(112, 52, t, 1);
    cineTipo(74, 60, 0, t, false, CN_ROJO, s > 5000 ? 1 : 0);
    const int barba = s / 1100; // la barba crece
    cineR(80, 74, 12, barba > 4 ? 4 : barba, CN_GRIS);
    if (barba > 4)
      cineR(82, 78, 8, barba - 4, CN_GRIS);
    cineR(104, 10, 46, 24, CN_BLA); // calendario
    cineR(104, 10, 46, 7, CN_ROJO);
    cineTxt("DIA", 121, 11, CN_BLA, 1);
    snprintf(b, sizeof(b), "%d", dia);
    cineTxt(b, 127 - (int)strlen(b) * 4, 21, CN_NEG, 2);
    if (s > 6000) // telaraña
      for (int i = 0; i < 18; i++)
      {
        cineR(159 - i, i, 1, 1, CN_BLA);
        cineR(159 - i, 8, 1, 1, CN_GRIS);
        cineR(150, i, 1, 1, CN_GRIS);
      }
    cineRotulo(s < 3000 ? "Y NADA." : (s < 6000 ? "NADA DE NADA..." : "NI UN MISERO BLOQUE"), CN_BLA);
  }
  else if (t < 42500) // LA NOCHE TRANQUILA
  {
    const uint32_t s = t - 37000;
    cineCuarto(t, true);
    cineMinero(112, 52, t, s > 4200 ? 2 : 1);
    cineTipo(74, 60, 0, t, false, CN_ROJO, s > 4700 ? 2 : 1);
    cineR(80, 74, 12, 4, CN_GRIS);
    cineR(82, 78, 8, 4, CN_GRIS);
    cineS(CINE_GATO, 8, 30, 76, 2, false, 0);
    if (s < 4600)
      for (int i = 0; i < 3; i++)
      {
        const int f = (s / 80 + i * 10) % 30;
        cineTxt("Z", 96 + f / 3 + i * 2, 58 - f, CN_BLA, 1);
      }
    else
      cineCentro("!!", 40, CN_AMA, 3);
    cineRotulo(s < 2500 ? "HASTA QUE UNA NOCHE..." : (s < 4200 ? "MIENTRAS RONCABA..." : "PIII! PIII! PIII!"), s < 4200 ? CN_BLA : CN_VERC);
  }
  else if (t < 47000) // ¡¡BOOM!!
  {
    const uint32_t s = t - 42500;
    cineR(0, 0, CINE_W, CINE_H, (s < 600 && ((s / 100) & 1) == 0) ? CN_BLA : CN_NOCHE);
    for (int i = 0; i < 48; i++) // explosión de chispas
    {
      static const int8_t VX[12] = {10, 9, 5, 0, -5, -9, -10, -9, -5, 0, 5, 9};
      static const int8_t VY[12] = {0, 5, 9, 10, 9, 5, 0, -5, -9, -10, -9, -5};
      const int r = ((s / 14) + i * 9) % 100;
      cineR(80 + VX[i % 12] * r / 9, 40 + VY[i % 12] * r / 13, 3, 3, (i % 3 == 0) ? CN_ROJC : ((i % 3 == 1) ? CN_AMA : CN_NARA));
    }
    cineBoom(22, CN_NEG);
    cineBoom(20, ((s / 200) & 1) ? CN_AMAC : CN_BLA);
    if (s > 1500)
      cineCentro("BLOQUE VALIDO!", 64, CN_VERC, 2);
    if (s > 2600)
    {
      const uint64_t sats = cinePremio();
      if (sats == 0)
        cineCentro("SOLO COMISIONES!", 80, CN_AMA, 2);
      else
      {
        int n = snprintf(b, sizeof(b), "+%lu.%08lu", (unsigned long)(sats / 100000000ULL), (unsigned long)(sats % 100000000ULL));
        while (b[n - 1] == '0') // fuera los ceros de la derecha
          n--;
        if (b[n - 1] == '.')
          n--;
        strcpy(b + n, " BTC");
        cineCentro(b, 80, CN_AMA, 2);
      }
    }
    cineRotulo("EL MINERO LO HA CLAVADO!", CN_BLA);
  }
  else if (t < 55500) // FIESTA
  {
    const uint32_t s = t - 47000;
    static const uint16_t LUZ[6] = {CN_MAG, CN_AZU, CN_VERO, CN_ROJO, CN_AMA, CN_CIAN};
    cineR(0, 0, CINE_W, 70, CN_NOCHE);
    for (int i = 0; i < 16; i++) // pista de baile
      cineR((i % 8) * 20, 70 + (i / 8) * 13, 20, 13, LUZ[(i + i / 8 + s / 250) % 6]);
    cineR(79, 0, 2, 6, CN_GRIS); // bola de discoteca
    cineR(73, 6, 14, 12, CN_GRIS);
    for (int i = 0; i < 6; i++)
      cineR(74 + (cineAzar(i + s / 150) % 12), 7 + (cineAzar(i * 5 + s / 150) % 10), 2, 2, CN_BLA);
    cineCentro("FIESTA!", 26, LUZ[(s / 200) % 6], 4);
    const int salto = ((s / 250) & 1) * 4;
    cineTipo(68, 58 - salto, 2, t, false, CN_ROJO, 2);
    cineTipo(22, 54 + salto, 2, t + 200, false, CN_AZUC, 0);
    cineTipo(114, 54 + salto, 2, t + 200, true, CN_VERC, 0);
    cineS(CINE_GATO, 8, 144, 78 - salto * 2, 1, true, 0);
    cineS(CINE_GATO, 8, 4, 70 + salto * 2, 2, false, 0);
    for (int i = 0; i < 40; i++) // confeti
    {
      const uint32_t a = cineAzar(i + 11);
      cineR((a + s / 90 * (i & 1)) % CINE_W, ((a >> 8) + s / (30 + i % 25)) % 96, 2, 2, LUZ[i % 6]);
    }
    cineRotulo(s < 4200 ? "M8AX ES EL REY DEL BARRIO!" : "HASTA EL GATO ES RICO!", CN_AMAC);
  }
  else // FINAL
  {
    const uint32_t s = t - 55500;
    cineEstrellas(t, 96);
    if (s < 2500)
    {
      cineTipo(68, 46, 0, t, false, CN_AMA, 0);
      cineR(72, 52, 16, 3, CN_NEG); // gafas de sol
      cineMinero(96, 56, t, 1);
      cineCentro("Y AL DIA SIGUIENTE...", 14, CN_BLA, 1);
      cineRotulo("SE COMPRO OTRA CYD M8AX", CN_AMAC);
    }
    else
    {
      cineCentro("FIN", 30, CN_AMA, 8);
      cineRotulo("NO DEJES DE MINAR - BY M8AX", CN_BLA);
    }
  }
}

static void cinePinta(uint32_t t)
{
  uint16_t linea[CINE_W], doble[CINE_W * 2];
  cineL = linea;
  cineOx = cineOy = 0;
  if (t >= 42500 && t < 44300) // temblor del BOOM
  {
    cineOx = (int)(cineAzar(t / 70) % 7) - 3;
    cineOy = (int)(cineAzar(t / 70 + 99) % 5) - 2;
  }
  const bool swapAnt = tft.getSwapBytes();
  tft.setSwapBytes(true);
  tft.startWrite();
  tft.setAddrWindow(0, CINE_Y0, CINE_W * 2, CINE_H * 2);
  for (cineFila = 0; cineFila < CINE_H; cineFila++)
  {
    memset(linea, 0, sizeof(linea));
    cineEscena(t);
    for (int x = 0; x < CINE_W; x++)
      doble[x * 2] = doble[x * 2 + 1] = linea[x];
    tft.pushPixels(doble, CINE_W * 2);
    tft.pushPixels(doble, CINE_W * 2);
  }
  tft.endWrite();
  tft.setSwapBytes(swapAnt);
  cineL = NULL;
}

// Fecha y hora a la izquierda, hashrate a la derecha. Solo repinta lo que cambia
static void cineCabecera()
{
  char hora[40], hash[20];
  const uint32_t epoch = (uint32_t)timeClient.getEpochTime();
  if (epoch > 1700000000UL)
  {
    struct tm ti;
    m8axGmtime(epoch, &ti);
    snprintf(hora, sizeof(hora), "%02d/%02d/%04d  %02d:%02d:%02d", ti.tm_mday, ti.tm_mon + 1, ti.tm_year + 1900, ti.tm_hour, ti.tm_min, ti.tm_sec);
  }
  else
    snprintf(hora, sizeof(hora), "--/--/----  --:--:--");
  snprintf(hash, sizeof(hash), "%s KH/s", mineria.currentHashRate.length() > 0 ? mineria.currentHashRate.c_str() : "---");

  tft.setFreeFont(NULL);
  tft.setTextFont(2);
  tft.setTextSize(1);
  if (strcmp(hora, cineHoraUlt) != 0)
  {
    strcpy(cineHoraUlt, hora);
    tft.setTextDatum(TL_DATUM);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextPadding(170);
    tft.drawString(hora, 2, 0);
  }
  if (strcmp(hash, cineHashUlt) != 0)
  {
    strcpy(cineHashUlt, hash);
    tft.setTextDatum(TR_DATUM);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.setTextPadding(100);
    tft.drawString(hash, 318, 0);
  }
  tft.setTextPadding(0);
  tft.setTextDatum(TL_DATUM);
}

void esp32_2432S028R_CineScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  const unsigned long entrada = millis();
  if (cineVisto == 0 || (hasChangedScreen && entrada - cineVisto > 1500))
    cineT0 = entrada; // al entrar, la película empieza desde el principio
  if (hasChangedScreen || cineVisto == 0)
  {
    tft.fillRect(0, 0, 320, CINE_Y0, TFT_BLACK);
    cineHoraUlt[0] = cineHashUlt[0] = 0;
  }
  hasChangedScreen = false;

  unsigned long ultFoto = 0, ultDatos = entrada, lastTouchChk = 0;
  bool enFiesta = false;

  while (millis() - entrada < CINE_SLICE_MS)
  {
    unsigned long now = millis();

    // ---- Táctil ( misma lógica que las demás pantallas ) ----
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
#if M46_AUTO
        autoPantallas = false;
#endif
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
        {
          esp32_2432S028R_AlternateScreenState();
        }
        else if (t_x > 160)
        {
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        }
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        break;
      }
    }

#if M46_AUTO
    // Cambio automático cada 1 minuto ( justo lo que dura la película )
    if (autoPantallas && millis() - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen =
          (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = millis();
      break;
    }
#endif

    if (now - ultDatos >= 1000)
    {
      ultDatos = now;
      mineria = getMiningData(mElapsed);
    }

    if (ultFoto == 0 || now - ultFoto >= CINE_FRAME_MS)
    {
      ultFoto = now;
      const uint32_t t = (millis() - cineT0) % CINE_DUR;
      cineCabecera();
      cinePinta(t);

      // LEDs: de colores durante el BOOM y la fiesta; el resto, como en las demás pantallas
      if (t >= 42500 && t < 55500)
      {
        if (!enFiesta)
          ledsLibres();
        enFiesta = true;
        const int c = (t / 200) % 6 + 1;
        digitalWrite(LED_PIN, (c & 1) ? LOW : HIGH);
        digitalWrite(LED_PIN_G, (c & 2) ? LOW : HIGH);
        digitalWrite(LED_PIN_B, (c & 4) ? LOW : HIGH);
      }
      else
      {
        if (enFiesta)
          pongLeds(false);
        enFiesta = false;
        manejandoLeds(mineria.currentHashRate.toFloat());
        actualizaLeds();
      }
    }
    webAtender();
    delay(5);
  }
  if (enFiesta)
    pongLeds(false);
  cineVisto = millis();
}

/****************************************************************************************************************
 *  SIMULACIONES - Mis simulaciones una detras de otra, con mi hashrate, tras el Cine.
 *  En automatico el primer ciclo entero siempre: si acaba antes del minuto repite y al minuto paso.
 *  Repinto solo lo que cambia, que si no el hashrate se resiente.
 ****************************************************************************************************************/
// Mi estado de Simulaciones vive solo mientras estoy en la pantalla: lo pido al entrar y lo suelto al salir,
// que reservado siempre me comia RAM en todas las demas pantallas para nada.
struct SimEstado
{
  int idx;
  unsigned long desde;
  unsigned long entrada;
  bool acabada;
  bool primeraHecha; // el primer ciclo entero ya acabo: si repite, al minuto paso
  char ultTxt[3][96];
  int barraW;
  uint16_t barraCol;
  int pintadaIdx;
  int prevX, prevY;
  int gotaY[28];
  int txtAncho[4];
  int piscinaAlto;
  char ultHora[16], ultHash[48], ultPie[96];
};
static SimEstado *sim = NULL;

static void simLibera()
{
  simDentro = false;
  free(sim);
  sim = NULL;
}

static void simDuraciones(double kh, double dur[10])
{
  double kmS = kh * 1000.0 * 64.0 * 2.5 / 1e6;
  double litrosS = (kh * 1000.0 * 64.0) * 0.00005;
  for (int i = 0; i < 10; i++)
    dur[i] = 8.0;
  double real[10] = {0, kmS > 0 ? 384400.0 / kmS : 0, kmS > 0 ? 10921.0 / kmS : 0,
                     kmS > 0 ? 149600000.0 / kmS : 0, kmS > 0 ? 1390900.0 / kmS : 0, 0,
                     litrosS > 0 ? 2500000.0 / litrosS : 0, 0, 0, 0};
  for (int i = 0; i < 10; i++)
    if (real[i] > 0)
      dur[i] = real[i] < 6.0 ? 6.0 : (real[i] > 15.0 ? 15.0 : real[i]);
}

// Sin String en caliente: todo a buffers char, que asignar memoria 5 veces por segundo se nota.
static void simTiempo(char *b, size_t n, double segundos)
{
  uint32_t s = !(segundos > 0) ? 0 : (segundos > 4294967000.0 ? 4294967000UL : (uint32_t)segundos);
  snprintf(b, n, "%02ud %02uh %02um %02us", s / 86400, (s / 3600) % 24, (s / 60) % 60, s % 60);
}

static void simNum(char *b, size_t n, double v, int dec = 2)
{
  snprintf(b, n, "%.*f", dec, v);
}

static void simTexto(int y, const char *s, uint8_t tam, uint16_t col)
{
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.setTextSize(tam);
  tft.setTextDatum(TC_DATUM);
  tft.setTextColor(col);
  tft.drawString(s, 160, y);
  tft.setTextDatum(TL_DATUM);
  tft.setTextSize(1);
}

static void simLinea(int slot, int y, const char *s, uint8_t tam, uint16_t col, uint16_t bg, bool fondo)
{
  if (!fondo && strcmp(sim->ultTxt[slot], s) == 0)
    return;
  int anchoViejo = (int)strlen(sim->ultTxt[slot]) * 6 * tam;
  int anchoNuevo = (int)strlen(s) * 6 * tam;
  int ancho = anchoViejo > anchoNuevo ? anchoViejo : anchoNuevo;
  tft.fillRect(160 - ancho / 2 - 2, y - 2, ancho + 4, tam * 8 + 4, bg);
  strncpy(sim->ultTxt[slot], s, sizeof(sim->ultTxt[slot]) - 1);
  sim->ultTxt[slot][sizeof(sim->ultTxt[slot]) - 1] = 0;
  simTexto(y, s, tam, col);
}

static void simBarra(double frac, uint16_t col, uint16_t bg, bool fondo)
{
  if (frac < 0)
    frac = 0;
  if (frac > 1)
    frac = 1;
  int w = (int)(278 * frac);
  if (fondo)
  {
    tft.drawRect(20, 196, 280, 12, TFT_DARKGREY);
    tft.fillRect(21, 197, 278, 10, bg);
    if (w > 0)
      tft.fillRect(21, 197, w, 10, col);
  }
  else if (col != sim->barraCol)
  {
    if (w > 0)
      tft.fillRect(21, 197, w, 10, col);
    if (w < sim->barraW)
      tft.fillRect(21 + w, 197, sim->barraW - w, 10, bg);
  }
  else if (w > sim->barraW)
    tft.fillRect(21 + sim->barraW, 197, w - sim->barraW, 10, col);
  else if (w < sim->barraW)
    tft.fillRect(21 + w, 197, sim->barraW - w, 10, bg);
  sim->barraW = w;
  sim->barraCol = col;
}

static void simPinta(double kh, double frac, unsigned long ahora, bool fondo)
{
  const uint16_t bg = tft.color565(4, 6, 20);
  double kmS = kh * 1000.0 * 64.0 * 2.5 / 1e6;
  double t = ahora / 1000.0;
  char buf[96], num[48];
  static const char *const titulos[10] = {"Texto En Linea Recta", "A La Luna", "Circunferencia De La Luna",
                                          "Al Sol", "Diametro Del Sol", "Gotas De Agua", "Piscina Olimpica",
                                          "Andando A Pasos", "Libros Del Quijote", "Hashes En TxT"};
  static const double objetivo[10] = {0, 384400.0, 10921.0, 149600000.0, 1390900.0, 0, 2500000.0, 0, 0, 0};

  if (fondo)
  {
    sim->prevX = sim->prevY = -1;
    sim->piscinaAlto = 0;
    memset(sim->gotaY, -1, sizeof(sim->gotaY));
    memset(sim->txtAncho, 0, sizeof(sim->txtAncho));
    memset(sim->ultTxt, 0, sizeof(sim->ultTxt));
    tft.fillScreen(bg);
    for (int i = 0; i < 60; i++)
    {
      uint32_t r = (uint32_t)(i + 7) * 2654435761u;
      tft.drawPixel(r % 320, (r >> 9) % 240, (i % 3 == 0) ? TFT_WHITE : TFT_DARKGREY);
    }
    tft.fillRect(0, 0, 320, 22, TFT_NAVY);
    tft.setFreeFont(NULL);
    tft.setTextFont(1);
    tft.setTextSize(2);
    tft.setTextColor(TFT_YELLOW);
    tft.setCursor(6, 3);
    tft.print("M8AX");
    tft.setTextSize(1);
    tft.setTextColor(TFT_CYAN);
    tft.setCursor(58, 7);
    tft.print("Simulaciones");
    simTexto(28, titulos[sim->idx], 2, TFT_YELLOW);
  }
  if (fondo || strcmp(sim->ultHora, mineria.currentTime.c_str()) != 0)
  {
    strncpy(sim->ultHora, mineria.currentTime.c_str(), sizeof(sim->ultHora) - 1);
    sim->ultHora[sizeof(sim->ultHora) - 1] = 0;
    tft.fillRect(220, 0, 100, 22, TFT_NAVY);
    tft.setFreeFont(NULL);
    tft.setTextFont(1);
    tft.setTextSize(1);
    tft.setTextColor(TFT_WHITE);
    tft.setTextDatum(TR_DATUM);
    tft.drawString(mineria.currentTime, 314, 7);
    tft.setTextDatum(TL_DATUM);
  }
  snprintf(buf, sizeof(buf), "%s KH/s", mineria.currentHashRate.c_str());
  if (fondo || strcmp(sim->ultHash, buf) != 0)
  {
    strncpy(sim->ultHash, buf, sizeof(sim->ultHash) - 1);
    sim->ultHash[sizeof(sim->ultHash) - 1] = 0;
    tft.fillRect(0, 46, 320, 12, bg);
    simTexto(48, buf, 1, TFT_DARKGREY);
  }

  switch (sim->idx)
  {
  case 0:
  {
    if (fondo)
    {
      simTexto(66, "Si Cada Hash (64 Caracteres) Se Escribiera", 1, TFT_WHITE);
      simTexto(80, "En Linea Recta, Letra De Libro De 2,5 mm", 1, TFT_WHITE);
    }
    tft.setFreeFont(NULL);
    tft.setTextFont(1);
    tft.setTextSize(1);
    tft.setTextDatum(TC_DATUM);
    tft.setTextColor(TFT_GREEN, bg);
    for (int fila = 0; fila < 4; fila++)
    {
      char s[37];
      int despl = (int)(t * 30 + fila * 17) % 16;
      const char *hex = "0123456789abcdef";
      for (int i = 0; i < 36; i++)
        s[i] = hex[(i + despl + fila * 5) % 16];
      s[36] = 0;
      tft.drawString(s, 160, 104 + fila * 14);
    }
    tft.setTextDatum(TL_DATUM);
    simNum(num, sizeof(num), kmS);
    snprintf(buf, sizeof(buf), "Generaria Texto A - %s km/s", num);
    simLinea(0, 170, buf, 1, TFT_CYAN, bg, fondo);
    simBarra(frac, TFT_GREEN, bg, fondo);
    break;
  }
  case 1:
  case 3:
  {
    bool luna = sim->idx == 1;
    int fin = luna ? 271 : 260;
    if (fondo)
    {
      tft.fillCircle(36, 128, 16, TFT_SKYBLUE);
      tft.setTextSize(1);
      tft.setTextColor(TFT_WHITE);
      tft.setTextDatum(TC_DATUM);
      tft.drawString("Tierra", 36, 150);
      if (luna)
      {
        tft.fillCircle(284, 128, 13, tft.color565(222, 230, 240));
        tft.fillCircle(279, 123, 3, TFT_DARKGREY);
        tft.drawString("Luna", 284, 150);
      }
      else
      {
        tft.fillCircle(284, 128, 24, TFT_YELLOW);
        tft.drawCircle(284, 128, 24, TFT_ORANGE);
        tft.drawString("Sol", 284, 158);
      }
      tft.setTextDatum(TL_DATUM);
      simTexto(66, luna ? "A La Luna Llegariamos En" : "Al Sol Llegariamos En", 1, TFT_WHITE);
      tft.drawLine(52, 128, fin, 128, TFT_DARKGREY);
    }
    int x = 52 + (int)(frac * (fin - 52));
    if (fondo || x != sim->prevX)
    {
      if (sim->prevX >= 0)
      {
        int ex = sim->prevX - 13;
        if (ex < 53)
          ex = 53;
        tft.fillRect(ex, 123, sim->prevX + 5 - ex, 11, bg);
        tft.drawLine(ex, 128, fin, 128, TFT_DARKGREY);
      }
      tft.fillCircle(x, 128, 4, TFT_RED);
      tft.drawLine(x - 12, 128, x - 4, 128, TFT_ORANGE);
      sim->prevX = x;
    }
    simTiempo(buf, sizeof(buf), kmS > 0 ? objetivo[sim->idx] / kmS : 0);
    simLinea(0, 84, buf, 2, TFT_CYAN, bg, fondo);
    snprintf(buf, sizeof(buf), "%s%ld km", luna ? "Distancia Luna - 384400 km   " : "Distancia Sol - 149600000 km   ",
             (long)(frac * objetivo[sim->idx] + 0.5));
    simLinea(1, 172, buf, 1, TFT_DARKGREY, bg, fondo);
    simBarra(frac, TFT_CYAN, bg, fondo);
    break;
  }
  case 2:
  {
    if (fondo)
    {
      tft.fillCircle(160, 134, 20, tft.color565(222, 230, 240));
      tft.fillCircle(153, 128, 4, TFT_DARKGREY);
      tft.fillCircle(167, 141, 3, TFT_DARKGREY);
      simTexto(66, "Recorreriamos La Circunferencia De La Luna En", 1, TFT_WHITE);
      tft.drawCircle(160, 134, 28, TFT_DARKGREY);
    }
    double ang = -1.5708 + frac * 6.28318;
    int x = 160 + (int)(cos(ang) * 28);
    int y = 134 + (int)(sin(ang) * 28);
    if (fondo || x != sim->prevX || y != sim->prevY)
    {
      if (sim->prevX >= 0)
      {
        tft.fillRect(sim->prevX - 5, sim->prevY - 5, 11, 11, bg);
        tft.drawCircle(160, 134, 28, TFT_DARKGREY);
      }
      sim->prevX = x;
      sim->prevY = y;
      tft.fillCircle(x, y, 4, TFT_RED);
    }
    simTiempo(buf, sizeof(buf), kmS > 0 ? objetivo[sim->idx] / kmS : 0);
    simLinea(0, 82, buf, 2, TFT_CYAN, bg, fondo);
    snprintf(buf, sizeof(buf), "Circunferencia Luna - 10921 km   %ld km", (long)(frac * objetivo[sim->idx] + 0.5));
    simLinea(1, 172, buf, 1, TFT_DARKGREY, bg, fondo);
    simBarra(frac, TFT_CYAN, bg, fondo);
    break;
  }
  case 4:
  {
    if (fondo)
    {
      tft.fillCircle(160, 136, 26, TFT_YELLOW);
      tft.drawCircle(160, 136, 26, TFT_ORANGE);
      simTexto(66, "Recorreriamos El Diametro Del Sol En", 1, TFT_WHITE);
    }
    int x = 134 + (int)(frac * 52);
    if (fondo || x != sim->prevX)
    {
      tft.fillRect(132, 131, 56, 11, TFT_YELLOW);
      tft.drawLine(134, 136, x, 136, TFT_RED);
      tft.fillCircle(x, 136, 4, TFT_RED);
      sim->prevX = x;
    }
    simTiempo(buf, sizeof(buf), kmS > 0 ? objetivo[sim->idx] / kmS : 0);
    simLinea(0, 82, buf, 2, TFT_CYAN, bg, fondo);
    snprintf(buf, sizeof(buf), "Diametro Sol - 1390900 km   %ld km", (long)(frac * objetivo[sim->idx] + 0.5));
    simLinea(1, 174, buf, 1, TFT_DARKGREY, bg, fondo);
    simBarra(frac, TFT_ORANGE, bg, fondo);
    break;
  }
  case 5:
  {
    double litrosS = (kh * 1000.0 * 64.0) * 0.00005;
    if (fondo)
    {
      simTexto(66, "Si Cada Caracter De Un Hash Fuera", 1, TFT_WHITE);
      simTexto(80, "Una Gota De Agua De 0,00005 Litros", 1, TFT_WHITE);
    }
    for (int i = 0; i < 28; i++)
    {
      int x = 24 + (i * 37) % 272;
      int y = 100 + (int)fmod(t * (40 + (i % 5) * 14) + i * 23, 62.0);
      if (sim->gotaY[i] >= 0 && sim->gotaY[i] != y)
        tft.fillRect(x, sim->gotaY[i], 2, 5, bg);
      if (sim->gotaY[i] != y)
        tft.fillRect(x, y, 2, 5, TFT_SKYBLUE);
      sim->gotaY[i] = y;
    }
    simNum(num, sizeof(num), litrosS);
    snprintf(buf, sizeof(buf), "%s Litros/s", num);
    simLinea(0, 168, buf, 2, TFT_CYAN, bg, fondo);
    simBarra(frac, TFT_SKYBLUE, bg, fondo);
    break;
  }
  case 6:
  {
    double litrosS = (kh * 1000.0 * 64.0) * 0.00005;
    if (fondo)
    {
      simTexto(64, "Llenariamos Una Piscina Olimpica En", 1, TFT_WHITE);
      tft.drawRect(30, 104, 260, 66, TFT_WHITE);
      for (int i = 1; i < 6; i++)
        tft.drawLine(30 + i * 43, 104, 30 + i * 43, 170, TFT_DARKGREY);
    }
    int alto = (int)(64 * frac);
    if (alto != sim->piscinaAlto)
    {
      int arriba = 169 - alto;
      int arribaViejo = 169 - sim->piscinaAlto;
      if (alto > sim->piscinaAlto)
        tft.fillRect(31, arriba, 258, arribaViejo - arriba, TFT_BLUE);
      else
        tft.fillRect(31, arribaViejo, 258, arriba - arribaViejo, bg);
      int y0 = arriba < arribaViejo ? arriba : arribaViejo;
      int y1 = arriba > arribaViejo ? arriba : arribaViejo;
      for (int i = 1; i < 6; i++)
        tft.drawLine(30 + i * 43, y0, 30 + i * 43, y1, TFT_DARKGREY);
      sim->piscinaAlto = alto;
    }
    simTiempo(buf, sizeof(buf), litrosS > 0 ? objetivo[sim->idx] / litrosS : 0);
    simLinea(0, 80, buf, 2, TFT_CYAN, bg, fondo);
    snprintf(buf, sizeof(buf), "Piscina Olimpica - 2500000 Litros   %ld Litros", (long)(frac * objetivo[sim->idx] + 0.5));
    simLinea(1, 176, buf, 1, TFT_DARKGREY, bg, fondo);
    simBarra(frac, TFT_BLUE, bg, fondo);
    break;
  }
  case 7:
  {
    double kmAndando = kh * 0.0007;
    if (fondo)
      simTexto(64, "Si Cada KH/s Fuera Un Paso De 0,0007 km", 1, TFT_WHITE);
    simNum(num, sizeof(num), kmAndando, 5);
    snprintf(buf, sizeof(buf), "Andarias A - %s km/s", num);
    simLinea(0, 80, buf, 2, TFT_CYAN, bg, fondo);
    simNum(num, sizeof(num), kmAndando * 3600.0, 5);
    snprintf(buf, sizeof(buf), "%s Km/h", num);
    simLinea(1, 98, buf, 2, TFT_CYAN, bg, fondo);
    int x = 30 + (int)(frac * 260);
    double paso = sin(t * 10.0);
    if (sim->prevX >= 0)
      tft.fillRect(sim->prevX - 16, 116, 33, 57, bg);
    tft.drawLine(10, 172, 310, 172, TFT_DARKGREY);
    tft.fillCircle(x, 126, 7, TFT_YELLOW);
    tft.drawLine(x, 133, x, 152, TFT_WHITE);
    tft.drawLine(x, 152, x + (int)(paso * 12), 172, TFT_WHITE);
    tft.drawLine(x, 152, x - (int)(paso * 12), 172, TFT_WHITE);
    tft.drawLine(x, 138, x - (int)(paso * 10), 150, TFT_WHITE);
    tft.drawLine(x, 138, x + (int)(paso * 10), 150, TFT_WHITE);
    sim->prevX = x;
    simBarra(frac, TFT_GREEN, bg, fondo);
    break;
  }
  case 8:
  {
    double quijotesS = (kh * 1000.0 * 64.0) / 2034611.0;
    if (fondo)
    {
      simTexto(64, "Libros Del Quijote Escritos", 1, TFT_WHITE);
      simTexto(80, "Quijote - 2034611 Caracteres", 1, TFT_DARKGREY);
      tft.drawRect(105, 100, 110, 66, TFT_BROWN);
      tft.fillRect(110, 105, 100, 56, tft.color565(240, 230, 200));
      tft.drawLine(160, 105, 160, 161, TFT_BROWN);
      for (int fila = 0; fila < 5; fila++)
      {
        tft.drawLine(116, 114 + fila * 10, 154, 114 + fila * 10, TFT_DARKGREY);
        tft.drawLine(166, 114 + fila * 10, 204, 114 + fila * 10, TFT_DARKGREY);
      }
    }
    simNum(num, sizeof(num), quijotesS);
    snprintf(buf, sizeof(buf), "%s QJS/s", num);
    simLinea(0, 174, buf, 2, TFT_CYAN, bg, fondo);
    simBarra(frac, TFT_BROWN, bg, fondo);
    break;
  }
  default:
  {
    double mbS = (kh * 1000.0 * 64.0) / 1048576.0;
    double tbDia = mbS * 86400.0 / 1024.0 / 1024.0;
    if (fondo)
    {
      simTexto(64, "Si Grabamos Hashes En TxT", 1, TFT_WHITE);
      simTexto(80, "La Velocidad Seria", 1, TFT_WHITE);
      tft.drawRect(110, 100, 100, 62, TFT_DARKGREY);
      tft.fillRect(115, 105, 90, 40, TFT_BLACK);
      simTexto(148, "TxT", 1, TFT_WHITE);
    }
    for (int fila = 0; fila < 4; fila++)
    {
      int ancho = 20 + (int)fmod(t * 60 + fila * 31, 62.0);
      if (ancho > sim->txtAncho[fila])
        tft.fillRect(120 + sim->txtAncho[fila], 110 + fila * 9, ancho - sim->txtAncho[fila], 4, TFT_GREEN);
      else if (ancho < sim->txtAncho[fila])
        tft.fillRect(120 + ancho, 110 + fila * 9, sim->txtAncho[fila] - ancho, 4, TFT_BLACK);
      sim->txtAncho[fila] = ancho;
    }
    char num2[48];
    simNum(num, sizeof(num), mbS);
    simNum(num2, sizeof(num2), tbDia);
    snprintf(buf, sizeof(buf), "%s MB/s - %s TB/Dia", num, num2);
    simLinea(0, 172, buf, 2, TFT_CYAN, bg, fondo);
    simBarra(frac, TFT_GREEN, bg, fondo);
    break;
  }
  }
  snprintf(buf, sizeof(buf), "%s KH/s  Shares %s/%lu%s", mineria.currentHashRate.c_str(),
           mineria.completedShares.c_str(), (unsigned long)sharesRejected,
#if M46_AUTO
           autoPantallas ? "  [MODO AUTO]" : ""
#else
           ""
#endif
  );
  if (fondo || strcmp(sim->ultPie, buf) != 0)
  {
    strncpy(sim->ultPie, buf, sizeof(sim->ultPie) - 1);
    sim->ultPie[sizeof(sim->ultPie) - 1] = 0;
    tft.fillRect(0, 224, 320, 16, TFT_NAVY);
    tft.setTextSize(1);
    tft.setTextColor(TFT_CYAN);
    tft.setCursor(6, 229);
    tft.print(buf);
  }
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextDatum(TL_DATUM);
}

void esp32_2432S028R_SimulacionesScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed);
  const unsigned long entrada = millis();
  if (!simDentro) // acabo de entrar, venga de donde venga: pido mi estado y ciclo y minuto desde cero
  {
    sim = (SimEstado *)calloc(1, sizeof(SimEstado));
    if (!sim) // sin RAM no entro: paso a la siguiente y ya volvere
    {
      currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      return;
    }
    simDentro = true;
    sim->idx = 0;
    sim->desde = entrada;
    sim->entrada = entrada;
    sim->acabada = false;
    sim->primeraHecha = false;
    sim->barraW = -1;
    sim->pintadaIdx = -1;
    sim->prevX = sim->prevY = -1;
  }
  if (hasChangedScreen) // un aviso encima solo repinta, no me reinicia las simulaciones
  {
    hasChangedScreen = false;
    sim->pintadaIdx = -1;
  }
  double kh = mineria.currentHashRate.toFloat();
  double dur[10];
  simDuraciones(kh, dur);
  unsigned long ultPinta = 0, ultDatos = entrada, ultLeds = 0, lastTouchChk = 0;
  while (millis() - entrada < 1000UL)
  {
    unsigned long now = millis();
    if (now - lastTouchChk >= 40 && now - previousTouchMillis >= 500)
    {
      lastTouchChk = now;
      int16_t t_x, t_y;
      if (touch.getXY(t_x, t_y))
      {
        previousTouchMillis = now;
#if M46_AUTO
        autoPantallas = false;
#endif
        bloqueAvisoActivo = false;
        if (((t_x > 109) && (t_x < 211)) && ((t_y > 185) && (t_y < 241)))
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if ((t_x > 235) && ((t_y > 0) && (t_y < 16)))
          esp32_2432S028R_AlternateScreenState();
        else if (t_x > 160)
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
        else
        {
          currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->current_cyclic_screen - 1;
          if (currentDisplayDriver->current_cyclic_screen < 0)
            currentDisplayDriver->current_cyclic_screen = currentDisplayDriver->num_cyclic_screens - 1;
        }
        if (currentDisplayDriver->current_cyclic_screen != SIM_IDX)
          simLibera();
        break;
      }
    }
    if (!sim->acabada && now - sim->desde >= (unsigned long)(dur[sim->idx] * 1000.0))
    {
      sim->desde += (unsigned long)(dur[sim->idx] * 1000.0);
      if (sim->idx == 9)
      {
        sim->acabada = true;
        sim->primeraHecha = true;
      }
      else
        sim->idx++;
    }
#if M46_AUTO
    if (autoPantallas && sim->primeraHecha && now - sim->entrada >= 60000UL) // primer ciclo hecho y minuto cumplido: paso, aunque la repeticion vaya a mitad
    {
      currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = now;
      simLibera();
      break;
    }
#endif
    if (sim->acabada)
    {
      sim->idx = 0;
      sim->desde = now;
      sim->acabada = false;
    }
    if (now - ultDatos >= 1000)
    {
      ultDatos = now;
      mineria = getMiningData(mElapsed);
      kh = mineria.currentHashRate.toFloat();
      simDuraciones(kh, dur);
    }
    if (ultPinta == 0 || now - ultPinta >= 200)
    {
      ultPinta = now;
      double frac = (now - sim->desde) / (dur[sim->idx] * 1000.0);
      simPinta(kh, frac > 1 ? 1 : frac, now, sim->pintadaIdx != sim->idx);
      sim->pintadaIdx = sim->idx;
      if (ultLeds == 0 || now - ultLeds >= 500)
      {
        ultLeds = now;
        manejandoLeds(kh);
        actualizaLeds();
      }
    }
    webAtender();
    if (currentDisplayDriver->current_cyclic_screen != SIM_IDX) // me han sacado desde la web o con un mensaje
    {
      simLibera();
      break;
    }
    delay(5);
  }
}

/****************************************************************************************************************
 *
 *   Escrito por: M8AX
 *
 *   Descripción: S O S - Pantalla 50 ( la última ) para ESP32_2432S028R
 *   -----------------------------------------------------------------------
 *
 *   Abajo a la izquierda: hora y fecha. Abajo a la derecha: el hashrate.
 *   Todo el resto de la pantalla: S O S en Morse, todo el rato y solo en blanco y negro. La zona entera PARPADEA
 *   en BLANCO: destello corto = punto, destello largo = raya, y negro en los silencios. En el centro queda
 *   siempre escrito "S O S" ( en el color contrario al fondo ) para que se vea que es la pantalla de S O S.
 *        S  · · ·     O  − − −     S  · · ·      ( tres cortos, tres largos, tres cortos )
 *
 *   Tiempos ( en milisegundos, se cambian arriba con los SOS_..._MS ):
 *     punto = 150 ms encendido, raya = 450 ms encendido ( 3 puntos ), pausa entre destellos = 150 ms,
 *     pausa entre letras = 300 ms ( el doble ) y, al acabar S O S, 900 ms antes de volver a empezar.
 *     S = . . .    O = - - -    S = . . .       Una vuelta completa son 4,65 s: Morse rápido.
 *   Las letras S O S del centro se dibujan con rectángulos ( no con el texto escalado, que tarda mucho ): así cada
 *   cambio de blanco a negro es casi instantáneo y los puntos cortos se ven limpios.
 *
 *   El altavoz ( SC8002B, GPIO26 ) también habla en Morse: pitido de 1000 Hz con cada destello blanco y
 *   silencio con el negro. Respeta el volumen de noche ( 20:00 a 08:00 ), no suena con la pantalla apagada, no
 *   pisa la hora en punto ni los avisos, y se calla en cuanto sales de la pantalla.
 *
 *   Memoria: cero heap. Solo se repinta cuando cambia algo ( blanco / negro, el segundo o el hashrate ), así que
 *   no parpadea ni gasta CPU. El táctil, el cambio automático y los LEDs son los de siempre.
 *
 *   En la versión PA el cambio automático se la salta ( igual que a Mensaje sin dibujo ): solo se ve entrando
 *   a mano, con el táctil o con el selector de la web.
 *
 *   Va en la última posición de esp32_2432S028RCyclicScreens[] ( detrás de Mensaje ) y en WEB_PANT[].
 *
 ****************************************************************************************************************/

#define SOS_PUNTO_MS 150 // punto: destello blanco corto
#define SOS_RAYA_MS 450  // raya: destello blanco largo ( 3 puntos )
#define SOS_PAUSA_MS 150 // negro entre dos destellos de la misma letra ( pausa pequeña )
#define SOS_LETRA_MS 300 // negro entre una letra y la siguiente ( el doble que la pequeña )
#define SOS_FIN_MS 900   // negro al acabar S O S, antes de volver a empezar
#define SOS_TONO_HZ 1000 // tono del pitido ( el altavoz de la CYD es pequeño: por debajo de 800 Hz casi no suena )
#define SOS_Y_BARRA 192  // y donde empieza la barra de abajo ( hora, fecha y hashrate )

// Milisegundos: positivo = encendido ( blanco ), negativo = apagado ( negro )
static const int16_t SOS_SEQ[] = {SOS_PUNTO_MS, -SOS_PAUSA_MS, SOS_PUNTO_MS, -SOS_PAUSA_MS, SOS_PUNTO_MS, -SOS_LETRA_MS, // S  . . .
                                  SOS_RAYA_MS, -SOS_PAUSA_MS, SOS_RAYA_MS, -SOS_PAUSA_MS, SOS_RAYA_MS, -SOS_LETRA_MS,    // O  - - -
                                  SOS_PUNTO_MS, -SOS_PAUSA_MS, SOS_PUNTO_MS, -SOS_PAUSA_MS, SOS_PUNTO_MS, -SOS_FIN_MS};  // S  . . .
#define SOS_NSEQ ((int)(sizeof(SOS_SEQ) / sizeof(SOS_SEQ[0])))

static unsigned long sosT0 = 0; // cuándo empezó la vuelta ( al entrar en la pantalla )
static int8_t sosEstado = -1;   // -1 = sin pintar, 0 = negro, 1 = blanco
static char sosHoraUlt[9] = "";
static char sosFechaUlt[11] = "";
static char sosHashUlt[16] = "";

// Letra S o O hecha con rectángulos ( 64 x 112 px, trazo de 16 ): se pinta en un suspiro, sin texto escalado
static void sosLetra(char c, int x, int y, uint16_t col)
{
  tft.fillRect(x, y, 64, 16, col);      // arriba
  tft.fillRect(x, y + 96, 64, 16, col); // abajo
  if (c == 'O')
  {
    tft.fillRect(x, y, 16, 112, col);      // izquierda
    tft.fillRect(x + 48, y, 16, 112, col); // derecha
  }
  else // S
  {
    tft.fillRect(x, y, 16, 64, col);           // izquierda, arriba
    tft.fillRect(x, y + 48, 64, 16, col);      // en medio
    tft.fillRect(x + 48, y + 48, 16, 64, col); // derecha, abajo
  }
}

// Pinta la zona de Morse en blanco ( encendido ) o en negro ( apagado ) con "S O S" en el centro, en el color contrario
static void sosPintaMorse(bool encendido)
{
  const uint16_t fondo = encendido ? TFT_WHITE : TFT_BLACK;
  const uint16_t letras = encendido ? TFT_BLACK : TFT_WHITE;
  const int y0 = (SOS_Y_BARRA - 112) / 2;
  tft.startWrite();
  tft.fillRect(0, 0, 320, SOS_Y_BARRA, fondo);
  sosLetra('S', 40, y0, letras);
  sosLetra('O', 128, y0, letras);
  sosLetra('S', 216, y0, letras);
  tft.endWrite();
}

// Barra de abajo: hora y fecha a la izquierda, hashrate a la derecha ( solo repinta lo que cambia )
static void sosBarra()
{
  // ---- Barra de abajo: hora y fecha a la izquierda, hashrate a la derecha ----
  uint32_t epoch = (uint32_t)timeClient.getEpochTime();
  struct tm ti;
  m8axGmtime(epoch, &ti);
  char hora[9], fecha[11], hash[16];
  snprintf(hora, sizeof(hora), "%02d:%02d:%02d", ti.tm_hour, ti.tm_min, ti.tm_sec);
  snprintf(fecha, sizeof(fecha), "%02d/%02d/%04d", ti.tm_mday, ti.tm_mon + 1, ti.tm_year + 1900);
  String hr = mineria.currentHashRate;
  if (hr.length() == 0 || hr.length() > 12)
    hr = "0";
  snprintf(hash, sizeof(hash), "%s", hr.c_str());

  const bool nuevaHora = strcmp(hora, sosHoraUlt) != 0;
  const bool nuevaFecha = strcmp(fecha, sosFechaUlt) != 0;
  const bool nuevoHash = strcmp(hash, sosHashUlt) != 0;
  if (nuevaHora || nuevaFecha || nuevoHash)
  {
    tft.startWrite();
    tft.setTextFont(1);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    if (nuevaHora)
    {
      strcpy(sosHoraUlt, hora);
      tft.setTextSize(3);
      tft.setTextDatum(TL_DATUM);
      tft.setTextPadding(152);
      tft.drawString(hora, 4, SOS_Y_BARRA + 3);
    }
    if (nuevaFecha)
    {
      strcpy(sosFechaUlt, fecha);
      tft.setTextSize(2);
      tft.setTextDatum(TL_DATUM);
      tft.setTextPadding(152);
      tft.drawString(fecha, 4, SOS_Y_BARRA + 30);
    }
    if (nuevoHash)
    {
      strcpy(sosHashUlt, hash);
      tft.setTextSize(strlen(hash) > 8 ? 2 : 3); // si es larguísimo, más pequeño para que quepa
      tft.setTextDatum(TR_DATUM);
      tft.setTextPadding(152);
      tft.drawString(hash, 316, SOS_Y_BARRA + 3);
      tft.setTextSize(2);
      tft.drawString("KH/s", 316, SOS_Y_BARRA + 30);
    }
    tft.setTextPadding(0);
    tft.setTextDatum(TL_DATUM);
    tft.setTextSize(1);
    tft.endWrite();
  }
}

void esp32_2432S028R_SosScreen(unsigned long mElapsed)
{
  mineria = getMiningData(mElapsed); // una sola vez por llamada, con su mElapsed ( si no, salen KH/s falsos )
#if M46_AUTO
  if (autoPantallas) // en automático se salta ( solo se ve entrando a mano: táctil o selector de la web )
  {
    currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
    return;
  }
#endif

  if (hasChangedScreen)
  {
    hasChangedScreen = false;
    tft.fillScreen(TFT_BLACK);
    sosT0 = millis(); // la vuelta empieza siempre por el primer punto
    sosEstado = -1;
    sosHoraUlt[0] = sosFechaUlt[0] = sosHashUlt[0] = 0;
  }

  // ---- S O S en Morse: en qué punto de la vuelta estamos ----
  // Se vigila durante un ratito sin soltar el control ( con unidades de 80 ms no vale mirar solo una vez por
  // fotograma ): así cada destello y cada pitido empiezan y acaban a su hora
  unsigned long total = 0; // ms que dura una vuelta
  for (int i = 0; i < SOS_NSEQ; i++)
    total += abs(SOS_SEQ[i]);
  const unsigned long ini = millis();
  unsigned long ultBarra = 0, ultTactil = 0;
  while (currentDisplayDriver->current_cyclic_screen == SOS_IDX && !hasChangedScreen && !giroPendiente)
  {
    unsigned long now = millis();
    unsigned long t = (now - sosT0) % total; // ms actuales dentro de la vuelta

    // Solo se devuelve el control en la pausa larga del final: así el corte no se ve
    if (now - ini >= 1000UL && t >= total - SOS_FIN_MS && t < total - SOS_FIN_MS / 2)
      break;

    // ---- Táctil ( igual que en el Pong ) ----
    if (now - ultTactil >= 40 && now - previousTouchMillis >= 500)
    {
      ultTactil = now;
      int16_t tx, ty;
      if (touch.getXY(tx, ty))
      {
        previousTouchMillis = now;
        autoPantallas = false;
        bloqueAvisoActivo = false;
        if (tx > 109 && tx < 211 && ty > 185 && ty < 241)
        {
          cartelNoToques();
          hasChangedScreen = true;
        }
        else if (tx > 235 && ty > 0 && ty < 16)
          esp32_2432S028R_AlternateScreenState();
        else
        {
          const int n = currentDisplayDriver->num_cyclic_screens;
          currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + (tx > 160 ? 1 : n - 1)) % n;
        }
        break;
      }
    }

    // ---- Cambio automático cada minuto ----
    if (autoPantallas && now - lastAutoChange >= 60000UL)
    {
      currentDisplayDriver->current_cyclic_screen = (currentDisplayDriver->current_cyclic_screen + 1) % currentDisplayDriver->num_cyclic_screens;
      lastAutoChange = now;
      break;
    }

    bool encendido = false;
    for (int i = 0; i < SOS_NSEQ; i++)
    {
      const int d = abs(SOS_SEQ[i]);
      if (t < (unsigned long)d)
      {
        encendido = SOS_SEQ[i] > 0;
        break;
      }
      t -= d;
    }
    if (sosEstado != (encendido ? 1 : 0))
    {
      sosEstado = encendido ? 1 : 0;
      sosPintaMorse(encendido);
      // Los 3 LEDs a la vez que la pantalla ( el pi pi de la hora en punto manda )
      if (!m8axPitidoOn)
      {
        const uint8_t br = encendido ? (sndEsNoche() ? LED_BRILLO_NOCHE : LED_BRILLO_DIA) : 0;
        ledSet(LED_PIN, 1, br);
        ledSet(LED_PIN_G, 2, br);
        ledSet(LED_PIN_B, 3, br);
      }
      // El altavoz habla en Morse a la vez que los destellos: pitido con el blanco, silencio con el negro
      if (encendido)
      {
        if (m8axPantallaOn && !sndCur && !m8axPitidoOn) // no pisa la hora en punto ni los avisos de bloque / Telegram
        {
          sndNota(SOS_TONO_HZ, sndEsNoche() ? SND_VOL_NOCHE : SND_VOL_DIA);
          sosSonando = true;
        }
      }
      else if (sosSonando)
      {
        sosSonando = false;
        if (!sndCur && !m8axPitidoOn) // si ha empezado otro aviso, no lo calla
          sndNota(0, 0);
      }
    }

    if (now - ultBarra >= 100UL)
    {
      ultBarra = now;
      sosBarra();
    }

    m8axParpadeoTick(); // hora en punto, avisos y brillo siguen funcionando
    webAtender();
    delay(5); // deja CPU libre: 5 ms no se notan en el Morse
  }

  if (currentDisplayDriver->current_cyclic_screen != SOS_IDX)
    ledsLibres(); // al salir, los 3 apagados y libres para la pantalla siguiente

  if (sosSonando && currentDisplayDriver->current_cyclic_screen != SOS_IDX)
  {
    sosSonando = false;
    sndNota(0, 0);
  }
}

CyclicScreenFunction esp32_2432S028RCyclicScreens[] = {esp32_2432S028R_MinerScreen, esp32_2432S028R_BTCprice, esp32_2432S028R_ClockScreen, esp32_2432S028R_BTCGraficaScreen, esp32_2432S028R_HalvingScreen, esp32_2432S028R_WeatherScreen, esp32_2432S028R_AstroScreen, esp32_2432S028R_ECGScreen, tDisplay_granHash, tDisplay_hashGigante, RelojDeNumeros, tDisplay_m8axScreen7, esp32_2432S028R_m8axScreen1, esp32_2432S028R_m8axScreen2, tDisplay_m8axScreenMegaNerd, tDisplay_m8axScreen5, tDisplay_m8axScreen6, esp32_2432S028R_PreciosScreen, esp32_2432S028R_BannerScreen, tDisplay_Primos, esp32_2432S028R_CifrasScreen, esp32_2432S028R_HanoiScreen, esp32_2432S028R_TetrisScreen, esp32_2432S028R_AjedrezScreen, esp32_2432S028R_GalaxianScreen, esp32_2432S028R_NemesisScreen, esp32_2432S028R_AsteroidesScreen, esp32_2432S028R_PongScreen, esp32_2432S028R_KrakoutScreen, esp32_2432S028R_SnakeScreen, esp32_2432S028R_FlappyHashScreen, esp32_2432S028R_DoomScreen, esp32_2432S028R_LifeScreen, esp32_2432S028R_FractalScreen, esp32_2432S028R_Fractal3DScreen, esp32_2432S028R_AtractoresScreen, esp32_2432S028R_GalaxiasScreen, esp32_2432S028R_RainScreen, esp32_2432S028R_AcuarioScreen, esp32_2432S028R_DemoScreen, esp32_2432S028R_monedaYdado, esp32_2432S028R_NotasScreen, esp32_2432S028R_CalcScreen, esp32_2432S028R_SimonScreen, esp32_2432S028R_Conecta4Screen, tDisplay_m8axScreen3, tDisplay_m8axScreen4, esp32_2432S028R_CineScreen, esp32_2432S028R_SimulacionesScreen, esp32_2432S028R_MensajeScreen, esp32_2432S028R_SosScreen};

// Si se añade una pantalla y se olvida la lista de la web ( o se mueve Mensaje ), que no compile
static_assert(sizeof(esp32_2432S028RCyclicScreens) / sizeof(esp32_2432S028RCyclicScreens[0]) == WEB_NPANT, "WEB_PANT[] Y El Array De Pantallas Tienen Que Tener Las Mismas Pantallas");
static_assert(M46_IDX == WEB_NPANT - 2, "Mensaje Tiene Que Ser La Penúltima: La Última Es S O S");

DisplayDriver esp32_2432S028RDriver = {
    esp32_2432S028R_Init,
    esp32_2432S028R_AlternateScreenState,
    esp32_2432S028R_AlternateRotation,
    esp32_2432S028R_LoadingScreen,
    esp32_2432S028R_SetupScreen,
    esp32_2432S028RCyclicScreens,
    esp32_2432S028R_AnimateCurrentScreen,
    esp32_2432S028R_DoLedStuff,
    SCREENS_ARRAY_SIZE(esp32_2432S028RCyclicScreens),
    0,
    WIDTH,
    HEIGHT};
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