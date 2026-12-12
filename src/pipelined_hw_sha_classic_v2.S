/* ╔════════════════════════════════════════════════════════════════════════════╗
   ║  BUCLE DE MINADO SHA256d SEGMENTADO (PIPELINED) POR HARDWARE               ║
   ║  ESP32 clásico · segunda generación                                        ║
   ╚════════════════════════════════════════════════════════════════════════════╝

   El esquema de tiempos sale de medir el motor SHA en el propio chip
   (src/sha_bench*.cpp, -D SHA_BENCH=1..3).

   ┌─ TIEMPOS DEL MOTOR (ciclos de CPU a 240 MHz) ────────────────────────────┐
   │ • START/CONTINUE mantienen el motor ocupado ~68 ciclos (una ronda por    │
   │   ciclo).                                                                │
   │ • El motor muestrea TEXT[i] unos i+1 ciclos después del disparo y ya no  │
   │   vuelve a mirar TEXT, así que TEXT se puede reescribir a partir de ~el  │
   │   ciclo 17.                                                              │
   │ • Un compute deja TEXT intacto; LOAD solo escribe TEXT[0..7], una        │
   │   palabra por ciclo, y un store de la CPU a TEXT mientras corre estropea │
   │   la transferencia.                                                      │
   └──────────────────────────────────────────────────────────────────────────┘

   El motor necesita ~3*68 + 2*12 ciclos por nonce, y el trabajo del bucle es
   no hacerlo esperar nunca. Todo, salvo el rellenado de la cabecera
   TEXT[0..7] tras el último LOAD, queda escondido detrás del tiempo en que
   el motor está ocupado:

     W1 (compute del bloque 1)  comprobaciones de hit/budget/run y relleno
                                completo del bloque 2
     W2 (compute del bloque 2)  relleno y longitud del bloque 3 en TEXT[8],
                                TEXT[15]
     W3 (compute del bloque 3)  relleno previo de TEXT[8..15] del siguiente
                                bloque 1

   ┌─ DOS REGLAS (aprendidas con hashes erróneos en hardware real) ───────────┐
   │ 1. Los stores a los registros SHA van separados al menos TRES ciclos (un │
   │    store y después otras dos instrucciones). Escritos más juntos, un     │
   │    store se pierde en silencio cada vez que el otro núcleo toca          │
   │    cualquier registro DPORT en ese momento: entre un 30 y un 60 % de     │
   │    hashes erróneos con dos ciclos de separación y carga DPORT en el      │
   │    núcleo 0, y ninguno con tres.                                         │
   │                                                                          │
   │ 2. El camino caliente NUNCA lee BUSY. Cada consulta cuesta ~10 ciclos    │
   │    por espera frente a lanzar el siguiente disparo en el momento justo,  │
   │    y no aporta seguridad: una variante con consultas completas siguió    │
   │    dando hashes erróneos en la mayoría de las pasadas del banco de       │
   │    pruebas con el núcleo 0 leyendo registros APB (no se llegó a          │
   │    averiguar por qué), y la de retardos contados no falló en ninguna.    │
   │    Los retardos contados son seguros como mínimos: las interrupciones y  │
   │    la contención del bus solo detienen a la CPU, nunca al motor, así que │
   │    un retardo que es suficiente cuando no corre nada más lo es siempre.  │
   └──────────────────────────────────────────────────────────────────────────┘

   ┌─ CONSTANTES DE RETARDO ──────────────────────────────────────────────────┐
   │ Son los umbrales medidos con el peor tráfico de bus posible en el núcleo │
   │ 0 (uno por encima de los umbrales en calma), sin ciclos de sobra: todo   │
   │ el tiempo aquí se cuenta en ciclos de reloj de un único chip síncrono, y │
   │ ese esquema pasó unos 23 millones de hashes de banco de pruebas bajo     │
   │ todos los modos de estrés sin un solo fallo.                             │
   │                                                                          │
   │ El esquema con dos ciclos más en cada retardo de disparo se conserva     │
   │ como primera alternativa de reserva.                                     │
   └──────────────────────────────────────────────────────────────────────────┘

   ⚠ CUALQUIER CAMBIO AQUÍ TIENE QUE VOLVER A PASAR POR EL BANCO DE PRUEBAS:
        SHA_BENCH=2 ejecuta todas las variantes de sha_bench_variants.inc
        contra el software, hash a hash, bajo cada modo de estrés. Un umbral
        que falle por un solo ciclo se ve ahí, no en un contador de hashrate.

   ┌─ FIRMA ──────────────────────────────────────────────────────────────────┐
   │ uint32_t fn(volatile uint32_t *sha_text_base, pl_ctx_t *ctx)             │
   │                                                                          │
   │ Devuelve:                                                                │
   │   1  hay un candidato (los 16 bits bajos de la última palabra del digest │
   │      son cero; el candidato es ctx->nonce - 1)                           │
   │   0  se agotó el budget o se puso ctx->run a 0                           │
   │                                                                          │
   │ Al volver se actualizan ctx->nonce y ctx->budget. El motor tiene que     │
   │ estar libre al entrar y vuelve a estarlo al salir.                       │
   └──────────────────────────────────────────────────────────────────────────┘ */
#include "sdkconfig.h"
#if defined(CONFIG_IDF_TARGET_ESP32) && (defined(PIPELINED_ASM_MINING) || defined(SHA_BENCH))

#define CTX_HDR16   64
#define CTX_NONCE   80
#define CTX_BUDGET  84
#define CTX_RUN     88
#define CTX_PAD     92
#define CTX_CHK     96

#define R_START 0x90
#define R_CONT  0x94
#define R_LOAD  0x98

    .macro NOPS n
    .rept \n
    nop.n
    .endr
    .endm

    // Al menos 84 ciclos: más que cualquier operación del motor.
    .macro ENGINE_SETTLE
    movi.n  a7, 28
1:  addi.n  a7, a7, -1
    bnez    a7, 1b
    .endm

    // TEXT[\dst / 4] = palabra del ctx en \src, espaciado para el siguiente store
    .macro COPY src, dst, wgap
    l32i    a7, a3, \src
    s32i.n  a7, a2, \dst
    NOPS    \wgap
    .endm

    // TEXT[\dst / 4] = 0, espaciado para el siguiente store
    .macro ZERO dst, wgap
    s32i.n  a8, a2, \dst
    nop.n
    NOPS    \wgap
    .endm

    /* ┌─ HDRW ───────────────────────────────────────────────────────────────────┐
       │ TEXT[\k] = palabra \k de la cabecera; la última palabra del digest se    │
       │ muestrea después de \lpos de ellas (hay que leerla antes de que se       │
       │ sobrescriba la palabra 7).                                               │
       └──────────────────────────────────────────────────────────────────────────┘ */
    .macro HDRW k, lpos, wgap
    COPY    \k * 4, \k * 4, \wgap
    .if \lpos == \k + 1
    l16ui   a6, a2, 28          // 16 bits bajos de la última palabra del digest: 0 = candidato
    .endif
    .endm

/* ┌─ PARÁMETROS (ciclos de nop salvo que se indique) ────────────────────────┐
   │ p1   después del relleno del bloque 2, antes de CONTINUE                 │
   │ d2   después de CONTINUE, antes de reescribir TEXT[8]/TEXT[15] para el   │
   │      bloque 3                                                            │
   │ p2   resto del compute del bloque 2, antes de LOAD                       │
   │ pl1  LOAD -> START del bloque 3                                          │
   │ d3   después de START del bloque 3, antes de reescribir TEXT[8..15] para │
   │      el bloque 1                                                         │
   │ p3   resto del compute del bloque 3, antes de LOAD                       │
   │ pl2  LOAD -> primer store de la cabecera                                 │
   │ lpos stores de cabecera hechos antes de muestrear la palabra del digest  │
   │      (1..7)                                                              │
   │ wgap instrucciones extra entre stores consecutivos a TEXT (regla 1: >=   │
   │      1)                                                                  │
   │ chk  builds de banco de pruebas: suma cada palabra de digest muestreada  │
   │      en ctx->chk                                                         │
   │                                                                          │
   │ Registros: a2 base de TEXT, a3 ctx, a4 nonce, a5 budget, a6 constante de │
   │ disparo / palabra de digest muestreada, a7 auxiliar, a8 cero.            │
   └──────────────────────────────────────────────────────────────────────────┘ */
    .macro PL_MINE name, sect, p1, d2, p2, pl1, d3, p3, pl2, lpos, wgap, chk
    .section \sect, "ax"
    .global \name
    .type   \name, @function
    .balign 4
\name:
    entry   a1, 32
    l32i    a4, a3, CTX_NONCE
    l32i    a5, a3, CTX_BUDGET
    movi.n  a8, 0
    ENGINE_SETTLE
    // arranque en frío: TEXT[0..15] = palabras 0..15 de la cabecera
    COPY    0, 0, \wgap
    COPY    4, 4, \wgap
    COPY    8, 8, \wgap
    COPY    12, 12, \wgap
    COPY    16, 16, \wgap
    COPY    20, 20, \wgap
    COPY    24, 24, \wgap
    COPY    28, 28, \wgap
    COPY    32, 32, \wgap
    COPY    36, 36, \wgap
    COPY    40, 40, \wgap
    COPY    44, 44, \wgap
    COPY    48, 48, \wgap
    COPY    52, 52, \wgap
    COPY    56, 56, \wgap
    COPY    60, 60, \wgap
    movi.n  a6, 1               // "el nonce anterior no era candidato"
    s32i    a6, a2, R_START     // START del bloque 1 del primer nonce
    j       .Lhead_\name

    .balign 4
.Lw2b_\name:
    // ===== W2, segunda mitad: esperar a que termine el bloque 2 =====
    NOPS    \p2
    s32i    a6, a2, R_LOAD      // ===== LOAD digest1 -> TEXT[0..7] =====
    NOPS    \pl1
    s32i    a6, a2, R_START     // ===== START bloque 3 =====

    // ===== W3: TEXT[8..15] del siguiente bloque 1, una vez que el motor ha leído el bloque 3 =====
    NOPS    \d3
    COPY    32, 32, \wgap
    COPY    36, 36, \wgap
    COPY    40, 40, \wgap
    COPY    44, 44, \wgap
    COPY    48, 48, \wgap
    COPY    52, 52, \wgap
    COPY    56, 56, \wgap
    COPY    60, 60, \wgap
    NOPS    \p3
    s32i    a6, a2, R_LOAD      // ===== LOAD digest2 -> TEXT[0..7] =====
    NOPS    \pl2

    // Único trabajo con el motor libre: TEXT[0..7] = palabras 0..7 de la cabecera.
    HDRW    0, \lpos, \wgap
    HDRW    1, \lpos, \wgap
    HDRW    2, \lpos, \wgap
    HDRW    3, \lpos, \wgap
    HDRW    4, \lpos, \wgap
    HDRW    5, \lpos, \wgap
    HDRW    6, \lpos, \wgap
    HDRW    7, \lpos, \wgap
    movi.n  a7, 1
    s32i    a7, a2, R_START     // ===== START bloque 1 (siguiente nonce) =====

.Lhead_\name:
    // ===== W1: decidir sobre el nonce que acaba de terminar... =====
    .if \chk
    l32i    a7, a3, CTX_CHK
    add.n   a7, a7, a6
    s32i    a7, a3, CTX_CHK
    .else
    NOPS    5                   // mismo tiempo que en la build de banco de pruebas (medido)
    .endif
    beqz    a6, .Lhit_\name
    beqz    a5, .Lstop_\name
    l32i    a7, a3, CTX_RUN
    beqz    a7, .Lstop_\name
    addi.n  a5, a5, -1
    movi.n  a6, 1

    // ===== ...y rellenar el bloque 2 por detrás del puntero de lectura del motor =====
    COPY    CTX_HDR16, 0, \wgap
    COPY    CTX_HDR16 + 4, 4, \wgap
    COPY    CTX_HDR16 + 8, 8, \wgap
    l32i    a7, a3, CTX_PAD
    s32i.n  a4, a2, 12          // nonce
    addi.n  a4, a4, 1
    NOPS    \wgap
    s32i.n  a7, a2, 16          // 0x80000000
    nop.n
    NOPS    \wgap
    ZERO    20, \wgap
    ZERO    24, \wgap
    ZERO    28, \wgap
    ZERO    32, \wgap
    ZERO    36, \wgap
    ZERO    40, \wgap
    ZERO    44, \wgap
    ZERO    48, \wgap
    ZERO    52, \wgap
    ZERO    56, \wgap
    movi    a7, 640
    s32i.n  a7, a2, 60          // longitud del mensaje, primer SHA
    NOPS    \p1
    s32i    a6, a2, R_CONT      // ===== CONTINUE bloque 2 =====

    // ===== W2, primera mitad: relleno y longitud del bloque 3, una vez que el motor ha leído el bloque 2 =====
    NOPS    \d2
    COPY    CTX_PAD, 32, \wgap  // TEXT[8] = 0x80000000 (TEXT[9..14] siguen a 0)
    movi    a7, 256
    s32i.n  a7, a2, 60          // TEXT[15] = 256
    j       .Lw2b_\name

.Lhit_\name:
    movi.n  a6, 1
    j       .Lout_\name
.Lstop_\name:
    movi.n  a6, 0
.Lout_\name:
    /* ┌─ SALIDA ─────────────────────────────────────────────────────────────────┐
       │ El compute del bloque 1 que acaba de empezar se abandona; se espera a    │
       │ que termine para que el motor quede libre para quien lo use después.     │
       └──────────────────────────────────────────────────────────────────────────┘ */
    ENGINE_SETTLE
    s32i    a4, a3, CTX_NONCE
    s32i    a5, a3, CTX_BUDGET
    mov.n   a2, a6
    retw.n
    .size   \name, . - \name
    .endm

    /* ┌─ UMBRALES MEDIDOS (en calma / con el peor tráfico de bus del núcleo 0) ──┐
       │ p1 3/4, p2 39/40, pl1 9/10, p3 26/27, pl2 9/10, d2 12, d3 8.             │
       │                                                                          │
       │ 247 ciclos por nonce.                                                    │
       └──────────────────────────────────────────────────────────────────────────┘ */
    PL_MINE pipelined_hw_mine_classic_v2,        .iram1.plmine2,   4, 16, 40, 10, 14, 27, 10, 2, 1, 0
    /* ┌─ VARIANTES DE RESERVA ───────────────────────────────────────────────────┐
       │ Lo mismo con 2 y con 14 ciclos más en cada retardo de disparo (257 y 317 │
       │ ciclos por nonce): son las alternativas de reserva si falla el autotest  │
       │ de arranque de la rápida, o si el software deja de confirmar sus         │
       │ candidatos (ver pl_selftest y pl_health en mining.cpp).                  │
       └──────────────────────────────────────────────────────────────────────────┘ */
    PL_MINE pipelined_hw_mine_classic_v2_margin, .iram1.plmine2m,  6, 16, 42, 12, 14, 29, 12, 2, 1, 0
    PL_MINE pipelined_hw_mine_classic_v2_wide,   .iram1.plmine2w, 18, 16, 54, 24, 14, 41, 24, 2, 1, 0

#if defined(SHA_BENCH) && SHA_BENCH == 2
#include "sha_bench_variants.inc"
#endif

#endif