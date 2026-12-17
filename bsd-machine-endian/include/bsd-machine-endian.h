#ifndef BSD_MACHINE_ENDIAN_H
#define BSD_MACHINE_ENDIAN_H

/**
 * @file bsd-machine-endian.h
 * @brief Polyfill for BSD <machine/endian.h>.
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

#ifndef _BYTE_ORDER
#if defined(BYTE_ORDER)
#define _BYTE_ORDER BYTE_ORDER
#elif defined(__BYTE_ORDER)
#define _BYTE_ORDER __BYTE_ORDER
#else
/** @brief Macro _BYTE_ORDER. */
#define _BYTE_ORDER 1234
#endif
#endif

#ifndef _LITTLE_ENDIAN
#if defined(LITTLE_ENDIAN)
#define _LITTLE_ENDIAN LITTLE_ENDIAN
#elif defined(__LITTLE_ENDIAN)
#define _LITTLE_ENDIAN __LITTLE_ENDIAN
#else
/** @brief Macro _LITTLE_ENDIAN. */
#define _LITTLE_ENDIAN 1234
#endif
#endif

#ifndef _BIG_ENDIAN
#if defined(BIG_ENDIAN)
#define _BIG_ENDIAN BIG_ENDIAN
#elif defined(__BIG_ENDIAN)
#define _BIG_ENDIAN __BIG_ENDIAN
#else
/** @brief Macro _BIG_ENDIAN. */
#define _BIG_ENDIAN 4321
#endif
#endif

#ifndef _PDP_ENDIAN
#if defined(PDP_ENDIAN)
#define _PDP_ENDIAN PDP_ENDIAN
#elif defined(__PDP_ENDIAN)
#define _PDP_ENDIAN __PDP_ENDIAN
#else
/** @brief Macro _PDP_ENDIAN. */
#define _PDP_ENDIAN 3412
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

#ifndef betoh16
/** @brief Converts 16-bit integer from big-endian to host order. */
#if defined(be16toh)
#define betoh16(x) be16toh(x)
#else
#define betoh16(x) (x)
#endif
#endif

#ifndef betoh32
/** @brief Converts 32-bit integer from big-endian to host order. */
#if defined(be32toh)
#define betoh32(x) be32toh(x)
#else
#define betoh32(x) (x)
#endif
#endif

#ifndef betoh64
/** @brief Converts 64-bit integer from big-endian to host order. */
#if defined(be64toh)
#define betoh64(x) be64toh(x)
#else
#define betoh64(x) (x)
#endif
#endif

#ifndef letoh16
/** @brief Converts 16-bit integer from little-endian to host order. */
#if defined(le16toh)
#define letoh16(x) le16toh(x)
#else
#define letoh16(x) (x)
#endif
#endif

#ifndef letoh32
/** @brief Converts 32-bit integer from little-endian to host order. */
#if defined(le32toh)
#define letoh32(x) le32toh(x)
#else
#define letoh32(x) (x)
#endif
#endif

#ifndef letoh64
/** @brief Converts 64-bit integer from little-endian to host order. */
#if defined(le64toh)
#define letoh64(x) le64toh(x)
#else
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
