// Bucle de minado SHA256d por hardware en pipeline para el ESP32 clásico
// (D0WD), con un único bloque de ensamblador en línea por bucle interno.
// Portado (licencia MIT, mismo upstream) desde
// axehub_hw_pipelined_mine_classic() de dwespl/nerdminer-axehub, que a su vez
// es un fork de BitMaker-hub/NerdMiner_v2 (el upstream de este proyecto).
//
// SUSTITUIDO por src/pipelined_hw_sha_classic_v2.S, que es ~37% más rápido y
// explica la corrupción que este fichero solo podía esquivar: no se trata de
// escrituras a TEXT en ventanas de ocupado como tal, sino de escrituras con
// menos de tres ciclos de separación, que se pierden cuando el otro núcleo
// está en el bus DPORT. Este bucle tiene escrituras así (rara vez fatales:
// ~1 hash erróneo cada pocos miles con el núcleo 0 ocupado), por lo que solo
// se conserva como último recurso para un chip en el que la temporización
// medida del nuevo bucle falle su autotest.
//
// Técnica frente a la ruta HW en C puro del ESP32 clásico en mining.cpp: la
// ruta en C rellena registros, dispara el motor SHA y luego espera en un
// bucle sin hacer nada hasta que termina. Esta versión aprovecha esa ventana
// de espera, por lo demás desperdiciada, para el relleno de registros del
// siguiente bloque, el incremento del nonce y el incremento del contador de
// hashes, de modo que el trabajo de la CPU sale "gratis" detrás de la latencia
// del hardware en vez de ir después. También evita volver a poner a cero
// TEXT[9..14] en el tercer bloque (el del digest), apoyándose en que esos
// registros siguen a cero desde el relleno del segundo bloque en lugar de
// reescribirlos.
//
// Mejoras adicionales sobre el original portado: el contador de hashes vive
// en un registro (a7) y solo se guarda en memoria al salir (el llamador lo
// lee únicamente después de que esta función retorne), el decremento del
// presupuesto y la carga del flag de minado se esconden en la ventana de
// cómputo del bloque 3 (solo trabajo de registros/DRAM, así que es seguro), y
// el relleno serie del bloque 1 agrupa los pares carga/escritura de dos en
// dos.
// NO intentes esconder escrituras a TEXT en ventanas de motor ocupado más
// allá de lo que ya hace el bucle: todas las variantes probadas corrompieron
// hashes de forma medible (perdiendo shares en silencio); mira la tabla de
// corrupción medida en el comentario del solape del bloque 3 dentro del
// bucle.
//
// Retorna en caso de candidato encontrado, agotamiento de iter_budget o caída
// del flag de minado; los dos últimos indican "sin hit" mediante
// *mining_flag para que el llamador no pueda confundir una parada por
// presupuesto con un candidato encontrado (importante: sin control del
// presupuesto, esto solía ejecutar ~65536 iteraciones de media antes de
// retornar, sobrepasando alegremente el rango de nonces que el llamador quería
// asignar a un fragmento de trabajo y volviendo a escanear terreno que cubriría
// más tarde otro fragmento en cola, redescubriendo y reenviando de forma
// determinista el mismo nonce dos veces en lugar de buscar en terreno nuevo).
//
// El llamador DEBE además tratar un "hit" como no verificado y volver a
// comprobarlo con la ruta software existente nerd_sha256d_baked() antes de
// fiarse de él o enviarlo: esta función solo comprueba en línea el rechazo
// temprano de 16 bits y no calcula ni devuelve el digest completo.
#ifdef PIPELINED_ASM_MINING

#include <Arduino.h>
#include <soc/dport_reg.h>
#include <soc/hwcrypto_reg.h>
#include <driver/periph_ctrl.h>

extern "C" IRAM_ATTR bool pipelined_hw_mine_classic(
    volatile uint32_t *sha_base,       // SHA_TEXT_BASE
    const uint32_t *header_swapped,    // 20 palabras, bytes 0..79 de la cabecera, ya con bswap
    uint32_t *nonce_swapped_inout,     // ENTRADA: nonce_swapped inicial. SALIDA: tras el incremento.
    volatile uint32_t *hash_count_low, // contador de intentos, incrementado en asm
    volatile bool *mining_flag,        // sondeo: salir cuando *mining_flag == false
    uint32_t iter_budget               // máx. de iteraciones de esta llamada; se aplica en asm (ver a6)
)
{
    // pad32 (0x80000000), len_blk2 (640) y len_blk3 (256) se pasaban antes
    // como operandos de registro, pero junto con el operando de presupuesto
    // añadido más abajo son más registros distintos de los que caben en la
    // ventana de Xtensa ("can't find a register in class 'RL_REGS'"). Ahora
    // se calculan en línea a partir de inmediatos (ver los usos de a3 más
    // abajo): un registro menos por llamada compensa 1-2 instrucciones
    // baratas de más.

    // Reinicio del periférico en cada llamada para limpiar cualquier estado
    // residual de un contexto anterior (TLS/mbedtls/otras tareas que
    // compartan el motor). Usa la API oficial periph_module_reset() (protegida
    // internamente con spinlock) en lugar de tocar directamente
    // DPORT_PERI_CLK_EN_REG/DPORT_PERI_RST_EN_REG: son registros compartidos
    // por muchos periféricos, y una lectura-modificación-escritura en bruto y
    // sin protección aquí puede competir con cualquier otra parte del sistema
    // que haga lo mismo (p. ej. el driver de la pantalla habilitando su propio
    // periférico SPI), corrompiendo un bit ajeno. Ese escenario de bit
    // corrompido por carrera es la principal hipótesis de un bloqueo
    // intermitente de la pantalla observado durante las pruebas de larga
    // duración.
    periph_module_reset(PERIPH_SHA_MODULE);

    __asm__ __volatile__(
        "l32i.n   a2,  %[nonce], 0  \n"         // a2 = nonce_swapped (nonce vivo, incrementado en cada iteración)
        "addi     a5,  %[sb], 0x90  \n"         // a5 = SHA_256_START_REG
                                                //      a5+0 = START, a5+4 = CONT, a5+8 = LOAD, a5+12 = BUSY
        "movi.n   a8,  0            \n"         // a8 = constante 0 para escrituras de ceros
        "or       a6,  %[budget], %[budget] \n" // a6 = presupuesto de iteraciones restantes (copia; el
                                                //      registro propio de %[budget] no es seguro para
                                                //      seguir modificándolo directamente)
        "l32i.n   a7,  %[hcnt], 0   \n"         // a7 = contador de hashes, mantenido en registro durante toda la llamada
                                                //      (el llamador solo lee *hash_count_low después de que
                                                //      retornemos; se guarda una vez en ml_end)

        "ml_start:                      \n"
        // ===== RELLENO del BLOQUE 1 (16 escrituras TEXT[0..15] = header_swapped[0..15]).
        // Esto DEBE seguir en la ruta serie: las mediciones en hardware (ver
        // el comentario de integridad en el solape del bloque 3 más abajo)
        // muestran que cualquier escritura a TEXT hecha mientras el motor
        // está OCUPADO (cómputo O carga) puede corromper los hashes o la
        // transferencia del digest. Los pares carga/escritura se agrupan de
        // dos en dos (a3+a4) para que la latencia de la segunda carga quede
        // oculta tras la primera escritura en vez de serializarse con ella.
        // a4 está libre aquí: la precarga del flag de minado que contiene se
        // consume en las comprobaciones de salida antes de que el bucle
        // vuelva a entrar. =====
        "l32i.n   a3,  %[in],  0    \n"
        "l32i.n   a4,  %[in],  4    \n"
        "s32i.n   a3,  %[sb],  0    \n"
        "s32i.n   a4,  %[sb],  4    \n"
        "l32i.n   a3,  %[in],  8    \n"
        "l32i.n   a4,  %[in], 12    \n"
        "s32i.n   a3,  %[sb],  8    \n"
        "s32i.n   a4,  %[sb], 12    \n"
        "l32i.n   a3,  %[in], 16    \n"
        "l32i.n   a4,  %[in], 20    \n"
        "s32i.n   a3,  %[sb], 16    \n"
        "s32i.n   a4,  %[sb], 20    \n"
        "l32i.n   a3,  %[in], 24    \n"
        "l32i.n   a4,  %[in], 28    \n"
        "s32i.n   a3,  %[sb], 24    \n"
        "s32i.n   a4,  %[sb], 28    \n"
        "l32i.n   a3,  %[in], 32    \n"
        "l32i.n   a4,  %[in], 36    \n"
        "s32i.n   a3,  %[sb], 32    \n"
        "s32i.n   a4,  %[sb], 36    \n"
        "l32i.n   a3,  %[in], 40    \n"
        "l32i.n   a4,  %[in], 44    \n"
        "s32i.n   a3,  %[sb], 40    \n"
        "s32i.n   a4,  %[sb], 44    \n"
        "l32i.n   a3,  %[in], 48    \n"
        "l32i.n   a4,  %[in], 52    \n"
        "s32i.n   a3,  %[sb], 48    \n"
        "s32i.n   a4,  %[sb], 52    \n"
        "l32i.n   a3,  %[in], 56    \n"
        "l32i.n   a4,  %[in], 60    \n"
        "s32i.n   a3,  %[sb], 56    \n"
        "s32i.n   a4,  %[sb], 60    \n"

        // START del bloque 1
        "movi.n   a3, 1             \n"
        "s32i.n   a3, a5, 0         \n"
        "memw                       \n"

        // ===== RELLENO del BLOQUE 2 SOLAPADO con el cómputo del bloque 1 =====
        // TEXT[0..2] = header_swapped[16..18] (bytes 64..75 de la cabecera)
        "l32i     a3,  %[in], 64    \n"
        "s32i.n   a3,  %[sb],  0    \n"
        "l32i     a3,  %[in], 68    \n"
        "s32i.n   a3,  %[sb],  4    \n"
        "l32i     a3,  %[in], 72    \n"
        "s32i.n   a3,  %[sb],  8    \n"
        // TEXT[3] = nonce_swapped (vivo en a2)
        "s32i.n   a2,  %[sb], 12    \n"
        // TEXT[4] = bit de relleno 0x80 (1 << 31, calculado: el inmediato de
        // movi no puede contener 0x80000000 directamente)
        "movi.n   a3, 1             \n"
        "slli     a3, a3, 31        \n"
        "s32i.n   a3, %[sb], 16     \n"
        // TEXT[5..14] = 0
        "s32i.n   a8,  %[sb], 20    \n"
        "s32i.n   a8,  %[sb], 24    \n"
        "s32i.n   a8,  %[sb], 28    \n"
        "s32i.n   a8,  %[sb], 32    \n"
        "s32i.n   a8,  %[sb], 36    \n"
        "s32i.n   a8,  %[sb], 40    \n"
        "s32i.n   a8,  %[sb], 44    \n"
        "s32i.n   a8,  %[sb], 48    \n"
        "s32i.n   a8,  %[sb], 52    \n"
        "s32i.n   a8,  %[sb], 56    \n"
        // TEXT[15] = 640 (longitud de la entrada en bits para el primer SHA)
        "movi     a3, 640           \n"
        "s32i.n   a3, %[sb], 60     \n"

        // ===== ESPERA a que termine el bloque 1 (sondeo de BUSY=0) =====
        "ml_w1:                         \n"
        "l32i.n   a3, a5, 12        \n"
        "bnez.n   a3, ml_w1         \n"

        // ===== CONTINUE del bloque 2 =====
        "movi.n   a3, 1             \n"
        "s32i.n   a3, a5, 4         \n"
        "memw                       \n"

        "ml_w2:                         \n"
        "l32i.n   a3, a5, 12        \n"
        "bnez.n   a3, ml_w2         \n"

        // ===== LOAD1 (digest1 -> TEXT[0..7]; conserva TEXT[8..15]) =====
        "movi.n   a3, 1             \n"
        "s32i.n   a3, a5, 8         \n"
        "memw                       \n"

        // SOLAPE: incrementar el nonce durante LOAD1
        "addi.n   a2, a2, 1         \n"

        "ml_w3:                         \n"
        "l32i.n   a3, a5, 12        \n"
        "bnez.n   a3, ml_w3         \n"

        // RELLENO del BLOQUE 3: solo TEXT[8] (relleno 0x80) y TEXT[15]
        // (longitud de 256 bits). TEXT[0..7] = digest1 de LOAD1; TEXT[9..14]
        // siguen a 0 desde el bloque 2.
        "movi.n   a3, 1             \n"
        "slli     a3, a3, 31        \n"
        "s32i.n   a3, %[sb], 32     \n"
        "movi     a3, 256           \n"
        "s32i.n   a3, %[sb], 60     \n"

        // ===== START del bloque 3 (segundo SHA sobre digest1) =====
        "movi.n   a3, 1             \n"
        "s32i.n   a3, a5, 0         \n"
        "memw                       \n"

        // SOLAPE (ventana de cómputo del bloque 3): trabajo del contador de
        // hashes / presupuesto / flag. Solo registros/DRAM: deliberadamente
        // SIN escrituras a TEXT aquí ni en ninguna otra ventana de motor
        // OCUPADO más allá de lo que ya hacía el bucle original. Medido en
        // hardware (contadores PLDBG, ejecuciones de 150 s cada una), todos
        // los intentos de esconder el relleno de TEXT[8..15] del siguiente
        // bloque 1 en ventanas de ocupado corrompieron hashes:
        //   - justo después de START-3:         discrepancias/hits = 119/1593 (~7.5%)
        //   - tras un retardo de 19 ciclos:     discrepancias/hits = 181/1671 (~10.8%)
        //   - durante la ventana de LOAD2:      hits reales/hits = 74/1554 (~5%!!)
        //   - línea base (sin relleno en ocupado): discrepancias 0/1431
        // Explicación consistente con las cuatro: el motor lee la palabra
        // TEXT t según la ronda de cómputo t la alcanza, y la transferencia
        // H->TEXT de un LOAD también puede alterarse a mitad de camino. El
        // relleno del bloque 2 durante el cómputo del bloque 1, que existe
        // desde hace tiempo, sobrevive solo porque empieza en TEXT[0],
        // *por detrás* del puntero de lectura del motor, y nunca lo
        // adelanta; un relleno que empieza a mitad del array, en TEXT[8],
        // empieza *por delante* del puntero y pierde la carrera por el jitter
        // del bus DPORT. Criterio de aceptación para tocar cualquier parte de
        // esta temporización: repetir con DEBUG_MINING y exigir
        // discrepancias=0 Y reales==hits.
        "addi.n   a7, a7, 1         \n" // contador de hashes (en registro)
        "addi     a6, a6, -1        \n" // decremento del presupuesto (se comprueba tras w5)
        "l8ui     a4, %[flag], 0    \n" // a4 = precarga de *mining_flag (se comprueba tras w5)

        "ml_w4:                         \n"
        "l32i.n   a3, a5, 12        \n"
        "bnez.n   a3, ml_w4         \n"

        // ===== LOAD2 final (digest2 -> TEXT[0..7]) =====
        "movi.n   a3, 1             \n"
        "s32i.n   a3, a5, 8         \n"
        "memw                       \n"

        "ml_w5:                         \n"
        "l32i.n   a3, a5, 12        \n"
        "bnez.n   a3, ml_w5         \n"

        // ===== Comprobación del presupuesto: parar tras iter_budget
        // iteraciones aunque no haya hit. Sin esto, una sola llamada se
        // ejecuta hasta que salta el rechazo temprano de ~1/65536 (decenas de
        // miles de iteraciones), lo que puede sobrepasar el rango de nonces
        // que el llamador asignó a este fragmento de trabajo y adentrarse en
        // un rango que otro fragmento en cola escaneará más tarde,
        // redescubriendo (y reenviando) de forma determinista el mismo nonce
        // dos veces en lugar de buscar en terreno nuevo. Al agotarse, señala
        // "sin hit" mediante *mining_flag, de forma distinta a un hit real,
        // para que el llamador no pueda confundir una parada por presupuesto
        // con un candidato encontrado.
        // (El decremento en sí se hizo en la ventana de solape del bloque 3 de arriba.) =====
        "bnez.n   a6, ml_budget_ok  \n"
        "s8i      a8, %[flag], 0    \n" // *mining_flag = 0 (false): señala "sin hit" al llamador
        "j        ml_end            \n"
        "ml_budget_ok:                  \n"

        // ===== Comprobar el flag de minado (precargado en a4 en la ventana de w2) =====
        "beqz.n   a4, ml_end        \n"

        // RECHAZO TEMPRANO: 16 bits bajos de TEXT[7] == 0 = HIT, != 0 = FALLO.
        "l16ui    a3, %[sb], 28     \n"
        "beqz.n   a3, ml_end        \n"

        // FALLO: continuar el bucle interno
        "j ml_start                 \n"

        "ml_end:                        \n"
        "s32i.n   a2, %[nonce], 0   \n" // guardar el nonce_swapped actual (post-incremento si hubo hit)
        "s32i.n   a7, %[hcnt], 0    \n" // volcar a memoria el contador de hashes en registro

        :
        : [sb] "r"(sha_base),
          [in] "r"(header_swapped),
          [hcnt] "r"(hash_count_low),
          [nonce] "r"(nonce_swapped_inout),
          [flag] "r"(mining_flag),
          [budget] "r"(iter_budget)
        : "a2", "a3", "a4", "a5", "a6", "a7", "a8", "memory");

    // Tres caminos de salida del asm, todos convergiendo en ml_end:
    //   1. Presupuesto agotado -> el propio asm pone *mining_flag=0 -> devuelve false.
    //   2. mining_flag pasó a false (comprobado, no puesto, por el asm) -> false.
    //   3. l16ui != 0 (hit) -> cae a ml_end. Devuelve true.
    return *mining_flag;
}

// Reinicio del periférico SHA (descarta cualquier estado H residual). Llamar
// tras cada candidato encontrado para evitar rechazos de share duplicado por
// estado obsoleto. Mira el comentario de pipelined_hw_mine_classic() más
// arriba para ver por qué esto pasa por periph_module_reset() en lugar de
// tocar directamente los registros DPORT.
extern "C" IRAM_ATTR void pipelined_hw_mine_classic_reinit(void)
{
    periph_module_reset(PERIPH_SHA_MODULE);
}

#endif // PIPELINED_ASM_MINING