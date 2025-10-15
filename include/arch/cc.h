#ifndef __ARCH_CC_H__
#define __ARCH_CC_H__

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Tipos padrão exigidos pelo lwIP
typedef uint8_t   u8_t;
typedef int8_t    s8_t;
typedef uint16_t  u16_t;
typedef int16_t   s16_t;
typedef uint32_t  u32_t;
typedef int32_t   s32_t;

// Alinhamento de memória
#define LWIP_CHKSUM_ALGORITHM 3
#define BYTE_ORDER LITTLE_ENDIAN

// Macros de debug e assert
#define LWIP_PLATFORM_ASSERT(x) do { printf("Assert: %s\n", x); abort(); } while(0)
#define LWIP_PLATFORM_DIAG(x)   do { printf x; } while(0)

#endif /* __ARCH_CC_H__ */
