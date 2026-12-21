/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <bsd-machine-endian.h> */
#ifndef BSD_MACHINE_ENDIAN_H
#define BSD_MACHINE_ENDIAN_H

/**
 * @file bsd-machine-endian.h
 * @brief Polyfill for BSD <machine/endian.h>.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<bsd-machine-endian.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#if defined(_MSC_VER)
#include <linux-endian.h>
#elif defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
#include <machine/endian.h>
#elif defined(__linux__) || defined(__CYGWIN__) || defined(__GLIBC__)
#include <endian.h>
#else
#include <stdlib.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* ABI_INCOMPATIBLE(SYMBOL_LINKAGE): betoh* and letoh* byte-order conversions
 * expand as preprocessor macros over compiler intrinsics rather than symbols.
 */
#ifndef _LITTLE_ENDIAN
#if defined(__ORDER_LITTLE_ENDIAN__)
#define _LITTLE_ENDIAN __ORDER_LITTLE_ENDIAN__
#elif defined(__LITTLE_ENDIAN) && ((__LITTLE_ENDIAN + 0) != 0)
#define _LITTLE_ENDIAN __LITTLE_ENDIAN
#elif defined(LITTLE_ENDIAN) && ((LITTLE_ENDIAN + 0) != 0)
#define _LITTLE_ENDIAN LITTLE_ENDIAN
#else
/** @brief Macro _LITTLE_ENDIAN. */
#define _LITTLE_ENDIAN 1234
#endif
#endif

#ifndef _BIG_ENDIAN
#if defined(__ORDER_BIG_ENDIAN__)
#define _BIG_ENDIAN __ORDER_BIG_ENDIAN__
#elif defined(__BIG_ENDIAN) && ((__BIG_ENDIAN + 0) != 0)
#define _BIG_ENDIAN __BIG_ENDIAN
#elif defined(BIG_ENDIAN) && ((BIG_ENDIAN + 0) != 0)
#define _BIG_ENDIAN BIG_ENDIAN
#else
/** @brief Macro _BIG_ENDIAN. */
#define _BIG_ENDIAN 4321
#endif
#endif

#ifndef _PDP_ENDIAN
#if defined(__ORDER_PDP_ENDIAN__)
#define _PDP_ENDIAN __ORDER_PDP_ENDIAN__
#elif defined(__PDP_ENDIAN) && ((__PDP_ENDIAN + 0) != 0)
#define _PDP_ENDIAN __PDP_ENDIAN
#elif defined(PDP_ENDIAN) && ((PDP_ENDIAN + 0) != 0)
#define _PDP_ENDIAN PDP_ENDIAN
#else
/** @brief Macro _PDP_ENDIAN. */
#define _PDP_ENDIAN 3412
#endif
#endif

#ifndef _BYTE_ORDER
#if defined(__BYTE_ORDER__)
#define _BYTE_ORDER __BYTE_ORDER__
#elif defined(__BYTE_ORDER) && ((__BYTE_ORDER + 0) != 0)
#define _BYTE_ORDER __BYTE_ORDER
#elif defined(BYTE_ORDER) && ((BYTE_ORDER + 0) != 0)
#define _BYTE_ORDER BYTE_ORDER
#else
/** @brief Macro _BYTE_ORDER. */
#define _BYTE_ORDER _LITTLE_ENDIAN
#endif
#endif

#ifndef LITTLE_ENDIAN
/** @brief Macro LITTLE_ENDIAN. */
#define LITTLE_ENDIAN _LITTLE_ENDIAN
#endif
#ifndef BIG_ENDIAN
/** @brief Macro BIG_ENDIAN. */
#define BIG_ENDIAN _BIG_ENDIAN
#endif
#ifndef PDP_ENDIAN
/** @brief Macro PDP_ENDIAN. */
#define PDP_ENDIAN _PDP_ENDIAN
#endif
#ifndef BYTE_ORDER
/** @brief Macro BYTE_ORDER. */
#define BYTE_ORDER _BYTE_ORDER
#endif

#if defined(_MSC_VER)
/** @brief Internal 16-bit byte-swap helper for MSVC. */
#define AWM_BSD_ME_BSWAP16(x) _byteswap_ushort((unsigned short)(x))
/** @brief Internal 32-bit byte-swap helper for MSVC. */
#define AWM_BSD_ME_BSWAP32(x) _byteswap_ulong((unsigned long)(x))
/** @brief Internal 64-bit byte-swap helper for MSVC. */
#define AWM_BSD_ME_BSWAP64(x) _byteswap_uint64((unsigned __int64)(x))
#elif defined(__GNUC__) || defined(__clang__)
/** @brief Internal 16-bit byte-swap helper for GCC/Clang. */
#define AWM_BSD_ME_BSWAP16(x) __builtin_bswap16((unsigned short)(x))
/** @brief Internal 32-bit byte-swap helper for GCC/Clang. */
#define AWM_BSD_ME_BSWAP32(x) __builtin_bswap32((unsigned int)(x))
/** @brief Internal 64-bit byte-swap helper for GCC/Clang. */
#define AWM_BSD_ME_BSWAP64(x)                                                  \
  (__extension__ __builtin_bswap64((__extension__ unsigned long long)(x)))
#else
/** @brief Internal 16-bit byte-swap helper for C89 compilers. */
#define AWM_BSD_ME_BSWAP16(x)                                                  \
  ((unsigned short)((((unsigned short)(x) & 0x00ffU) << 8) |                   \
                    (((unsigned short)(x) & 0xff00U) >> 8)))
/** @brief Internal 32-bit byte-swap helper for C89 compilers. */
#define AWM_BSD_ME_BSWAP32(x)                                                  \
  ((unsigned long)((((unsigned long)(x) & 0x000000ffUL) << 24) |               \
                   (((unsigned long)(x) & 0x0000ff00UL) << 8) |                \
                   (((unsigned long)(x) & 0x00ff0000UL) >> 8) |                \
                   (((unsigned long)(x) & 0xff000000UL) >> 24)))
#if defined(__WATCOMC__)
/** @brief Internal 64-bit byte-swap helper for OpenWatcom. */
#define AWM_BSD_ME_BSWAP64(x)                                                  \
  (((unsigned __int64)AWM_BSD_ME_BSWAP32((unsigned long)(x)) << 32) |          \
   (unsigned __int64)AWM_BSD_ME_BSWAP32(                                       \
       (unsigned long)((unsigned __int64)(x) >> 32)))
#else
/** @brief Internal 64-bit byte-swap helper fallback. */
#define AWM_BSD_ME_BSWAP64(x) AWM_BSD_ME_BSWAP32((x))
#endif
#endif

#if _BYTE_ORDER == _BIG_ENDIAN
#ifndef betoh16
/** @brief Converts 16-bit integer from big-endian to host order. */
#define betoh16(x) (x)
#endif
#ifndef betoh32
/** @brief Converts 32-bit integer from big-endian to host order. */
#define betoh32(x) (x)
#endif
#ifndef betoh64
/** @brief Converts 64-bit integer from big-endian to host order. */
#define betoh64(x) (x)
#endif
#ifndef letoh16
/** @brief Converts 16-bit integer from little-endian to host order. */
#define letoh16(x) AWM_BSD_ME_BSWAP16((x))
#endif
#ifndef letoh32
/** @brief Converts 32-bit integer from little-endian to host order. */
#define letoh32(x) AWM_BSD_ME_BSWAP32((x))
#endif
#ifndef letoh64
/** @brief Converts 64-bit integer from little-endian to host order. */
#define letoh64(x) AWM_BSD_ME_BSWAP64((x))
#endif
#else
#ifndef betoh16
/** @brief Converts 16-bit integer from big-endian to host order. */
#define betoh16(x) AWM_BSD_ME_BSWAP16((x))
#endif
#ifndef betoh32
/** @brief Converts 32-bit integer from big-endian to host order. */
#define betoh32(x) AWM_BSD_ME_BSWAP32((x))
#endif
#ifndef betoh64
/** @brief Converts 64-bit integer from big-endian to host order. */
#define betoh64(x) AWM_BSD_ME_BSWAP64((x))
#endif
#ifndef letoh16
/** @brief Converts 16-bit integer from little-endian to host order. */
#define letoh16(x) (x)
#endif
#ifndef letoh32
/** @brief Converts 32-bit integer from little-endian to host order. */
#define letoh32(x) (x)
#endif
#ifndef letoh64
/** @brief Converts 64-bit integer from little-endian to host order. */
#define letoh64(x) (x)
#endif
#endif

/**
 * @brief Retrieves the current host byte order.
 * @param[out] out_byte_order Pointer to an integer that receives the byte
 * order.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t
bsd_machine_endian_get_byte_order(int *out_byte_order);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_MACHINE_ENDIAN_H */
