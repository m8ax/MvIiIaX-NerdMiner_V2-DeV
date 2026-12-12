/************************************************************************************
 *   written by: Bitmaker
 *   modified by: m8ax
 *   based on: Blockstream Jade shaLib
 *   thanks to @LarryBitcoin
 *
 *   Description:
 *
 *   NerdSha256plus is a custom C implementation of sha256d based on Blockstream Jade
 *   code https://github.com/Blockstream/Jade
 *
 *   The folowing file can be used on any ESP32 implementation using both cores
 *
 *************************************************************************************/

#ifndef nerdSHA256plus_H_
#define nerdSHA256plus_H_

#include "sdkconfig.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

struct nerdSHA256_context
{
    uint8_t buffer[64];
    uint32_t digest[8];
};

/* Calculate midstate ( una vez por trabajo ). En el ESP32 clásico vive en flash:
   la IRAM que usaba se la queda nerd_sha256d_prefilter(), el camino caliente. */
#if defined(CONFIG_IDF_TARGET_ESP32) && !defined(NERD_NO_SW_ASM)
#define NERD_MIDS_ATTR
#else
#define NERD_MIDS_ATTR IRAM_ATTR
#endif
NERD_MIDS_ATTR void nerd_mids(uint32_t *digest, const uint8_t *dataIn);

IRAM_ATTR bool nerd_sha256d(nerdSHA256_context *midstate, const uint8_t *dataIn, uint8_t *doubleHash);
IRAM_ATTR void nerd_sha256_bake(const uint32_t *digest, const uint8_t *dataIn, uint32_t *bake); // 15 words
IRAM_ATTR bool nerd_sha256d_baked(const uint32_t *digest, const uint8_t *dataIn, const uint32_t *bake, uint8_t *doubleHash);

// Prefiltro en ensamblador Xtensa ( src/sw_sha256d_prefilter.S ): ESP32 clásico
// ( LX6 ) y ESP32-S3 ( LX7 ). Mantener sincronizado con el #if del .S
#if (defined(CONFIG_IDF_TARGET_ESP32) || defined(CONFIG_IDF_TARGET_ESP32S3)) && !defined(NERD_NO_SW_ASM)
#define NERD_SW_ASM 1
#endif

#if defined(NERD_SW_ASM) && defined(__cplusplus)
// Versión en ensamblador de nerd_sha256d_baked() hasta su salida temprana de
// 16 bits: devuelve true exactamente cuando nerd_sha256d_baked() devolvería
// true, ~1.3x más rápida. No devuelve el hash: llamar a nerd_sha256d_baked()
// para obtenerlo ( 1 nonce de cada 65536 ).
extern "C" bool nerd_sha256d_prefilter(const uint32_t *digest, const uint8_t *dataIn, const uint32_t *bake);
#endif

void ByteReverseWords(uint32_t *out, const uint32_t *in, uint32_t byteCount);

#endif /* nerdSHA256plus_H_ */