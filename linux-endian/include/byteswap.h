/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <byteswap.h> */
#ifndef BYTESWAP_H
#define BYTESWAP_H

/**
 * @file byteswap.h
 * @brief Polyfill for byteswap.h byte-swapping macros.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<byteswap.h>`).
 */

/* clang-format off */
#if defined(__has_include_next)
#if __has_include_next(<byteswap.h>)
#define AUTO_WIN_MSVC_HAS_NEXT_BYTESWAP_H 1
#endif
#elif (defined(__linux__) || defined(__CYGWIN__) || defined(__GLIBC__) ||      \
       defined(__EMSCRIPTEN__)) &&                                             \
    (defined(__GNUC__) || defined(__clang__))
#define AUTO_WIN_MSVC_HAS_NEXT_BYTESWAP_H 1
#endif

#if defined(AUTO_WIN_MSVC_HAS_NEXT_BYTESWAP_H)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#endif
#include_next <byteswap.h>
#elif defined(_MSC_VER)
#include <stdlib.h>
#else
#include "linux-endian.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(AUTO_WIN_MSVC_HAS_NEXT_BYTESWAP_H)
#if defined(_MSC_VER)
#undef bswap_16
#undef bswap_32
#undef bswap_64
/** @brief Reverses the byte order of a 16-bit unsigned integer. */
#define bswap_16(x) ((unsigned short)_byteswap_ushort((unsigned short)(x)))
/** @brief Reverses the byte order of a 32-bit unsigned integer. */
#define bswap_32(x) ((unsigned int)_byteswap_ulong((unsigned long)(x)))
/** @brief Reverses the byte order of a 64-bit unsigned integer. */
#define bswap_64(x) ((unsigned __int64)_byteswap_uint64((unsigned __int64)(x)))
#elif defined(__GNUC__) || defined(__clang__)
#ifndef bswap_16
/** @brief Reverses the byte order of a 16-bit unsigned integer. */
#define bswap_16(x) ((unsigned short)__builtin_bswap16((unsigned short)(x)))
#endif
#ifndef bswap_32
/** @brief Reverses the byte order of a 32-bit unsigned integer. */
#define bswap_32(x) ((unsigned int)__builtin_bswap32((unsigned int)(x)))
#endif
#ifndef bswap_64
/** @brief Reverses the byte order of a 64-bit unsigned integer. */
#define bswap_64(x)                                                            \
  ((__extension__ unsigned long long)(__extension__ __builtin_bswap64(         \
      (__extension__ unsigned long long)(x))))
#endif
#else
#ifndef bswap_16
/** @brief Reverses the byte order of a 16-bit unsigned integer. */
#define bswap_16(x)                                                            \
  ((unsigned short)((((unsigned short)(x) & 0x00ffU) << 8) |                   \
                    (((unsigned short)(x) & 0xff00U) >> 8)))
#endif
#ifndef bswap_32
#if defined(__I86__) || defined(_M_I86)
/** @brief Reverses the byte order of a 32-bit unsigned integer. */
#define bswap_32(x)                                                            \
  ((unsigned long)((((unsigned long)(x) & 0x000000ffUL) << 24) |               \
                   (((unsigned long)(x) & 0x0000ff00UL) << 8) |                \
                   (((unsigned long)(x) & 0x00ff0000UL) >> 8) |                \
                   (((unsigned long)(x) & 0xff000000UL) >> 24)))
#else
/** @brief Reverses the byte order of a 32-bit unsigned integer. */
#define bswap_32(x)                                                            \
  ((unsigned int)((((unsigned long)(x) & 0x000000ffUL) << 24) |                \
                  (((unsigned long)(x) & 0x0000ff00UL) << 8) |                 \
                  (((unsigned long)(x) & 0x00ff0000UL) >> 8) |                 \
                  (((unsigned long)(x) & 0xff000000UL) >> 24)))
#endif
#endif
#ifndef bswap_64
#if defined(__WATCOMC__)
/** @brief Reverses the byte order of a 64-bit unsigned integer. */
#define bswap_64(x)                                                            \
  (((unsigned __int64)bswap_32((unsigned long)(x)) << 32) |                    \
   (unsigned __int64)bswap_32((unsigned long)((unsigned __int64)(x) >> 32)))
#else
/** @brief Reverses the byte order of a 64-bit unsigned integer. */
#define bswap_64(x) bswap_32((x))
#endif
#endif
#endif
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BYTESWAP_H */
