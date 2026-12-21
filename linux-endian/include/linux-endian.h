/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <linux-endian.h>
 */
#ifndef LINUX_ENDIAN_H
#define LINUX_ENDIAN_H

/**
 * @file linux-endian.h
 * @brief Polyfill for Linux <endian.h> providing endianness definitions and
 * conversions.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<linux-endian.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#if defined(_MSC_VER)
#include <stdlib.h>
#elif defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
#include <machine/endian.h>
#elif defined(__linux__) || defined(__CYGWIN__) || defined(__GLIBC__) || defined(__EMSCRIPTEN__)
#include "endian.h"
#else
#include <stdlib.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_MSC_VER)

#ifndef __LITTLE_ENDIAN
/** @brief Constant representing little-endian byte ordering. */
#define __LITTLE_ENDIAN 1234
#endif

#ifndef __BIG_ENDIAN
/** @brief Constant representing big-endian byte ordering. */
#define __BIG_ENDIAN 4321
#endif

#ifndef __PDP_ENDIAN
/** @brief Constant representing PDP-endian byte ordering. */
#define __PDP_ENDIAN 3412
#endif

#ifndef __BYTE_ORDER
/** @brief The host byte order (little-endian on x86/x64/ARM Windows). */
#define __BYTE_ORDER __LITTLE_ENDIAN
#endif

#ifndef LITTLE_ENDIAN
/** @brief Standard alias for little-endian byte order. */
#define LITTLE_ENDIAN __LITTLE_ENDIAN
#endif

#ifndef BIG_ENDIAN
/** @brief Standard alias for big-endian byte order. */
#define BIG_ENDIAN __BIG_ENDIAN
#endif

#ifndef PDP_ENDIAN
/** @brief Standard alias for PDP-endian byte order. */
#define PDP_ENDIAN __PDP_ENDIAN
#endif

#ifndef BYTE_ORDER
/** @brief Standard alias for current byte order. */
#define BYTE_ORDER __BYTE_ORDER
#endif

/* uint16_t */
#ifndef htobe16
/** @brief Converts 16-bit integer from host to big-endian order. */
#define htobe16(x) ((unsigned short)_byteswap_ushort((unsigned short)(x)))
#endif
#ifndef htole16
/** @brief Converts 16-bit integer from host to little-endian order. */
#define htole16(x) ((unsigned short)(x))
#endif
#ifndef be16toh
/** @brief Converts 16-bit integer from big-endian to host order. */
#define be16toh(x) ((unsigned short)_byteswap_ushort((unsigned short)(x)))
#endif
#ifndef le16toh
/** @brief Converts 16-bit integer from little-endian to host order. */
#define le16toh(x) ((unsigned short)(x))
#endif

/* uint32_t */
#ifndef htobe32
/** @brief Converts 32-bit integer from host to big-endian order. */
#define htobe32(x) ((unsigned int)_byteswap_ulong((unsigned long)(x)))
#endif
#ifndef htole32
/** @brief Converts 32-bit integer from host to little-endian order. */
#define htole32(x) ((unsigned int)(x))
#endif
#ifndef be32toh
/** @brief Converts 32-bit integer from big-endian to host order. */
#define be32toh(x) ((unsigned int)_byteswap_ulong((unsigned long)(x)))
#endif
#ifndef le32toh
/** @brief Converts 32-bit integer from little-endian to host order. */
#define le32toh(x) ((unsigned int)(x))
#endif

/* uint64_t */
#ifndef htobe64
/** @brief Converts 64-bit integer from host to big-endian order. */
#define htobe64(x) ((unsigned __int64)_byteswap_uint64((unsigned __int64)(x)))
#endif
#ifndef htole64
/** @brief Converts 64-bit integer from host to little-endian order. */
#define htole64(x) ((unsigned __int64)(x))
#endif
#ifndef be64toh
/** @brief Converts 64-bit integer from big-endian to host order. */
#define be64toh(x) ((unsigned __int64)_byteswap_uint64((unsigned __int64)(x)))
#endif
#ifndef le64toh
/** @brief Converts 64-bit integer from little-endian to host order. */
#define le64toh(x) ((unsigned __int64)(x))
#endif

#else /* !_MSC_VER */

#ifndef __LITTLE_ENDIAN
#if defined(LITTLE_ENDIAN)
#define __LITTLE_ENDIAN LITTLE_ENDIAN
#else
/** @brief Macro __LITTLE_ENDIAN. */
#define __LITTLE_ENDIAN 1234
#endif
#endif

#ifndef __BIG_ENDIAN
#if defined(BIG_ENDIAN)
#define __BIG_ENDIAN BIG_ENDIAN
#else
/** @brief Macro __BIG_ENDIAN. */
#define __BIG_ENDIAN 4321
#endif
#endif

#ifndef __PDP_ENDIAN
#if defined(PDP_ENDIAN)
#define __PDP_ENDIAN PDP_ENDIAN
#else
/** @brief Macro __PDP_ENDIAN. */
#define __PDP_ENDIAN 3412
#endif
#endif

#ifndef __BYTE_ORDER
#if defined(BYTE_ORDER)
#define __BYTE_ORDER BYTE_ORDER
#else
/** @brief Macro __BYTE_ORDER. */
#define __BYTE_ORDER __LITTLE_ENDIAN
#endif
#endif

#ifndef LITTLE_ENDIAN
/** @brief Macro LITTLE_ENDIAN. */
#define LITTLE_ENDIAN __LITTLE_ENDIAN
#endif

#ifndef BIG_ENDIAN
/** @brief Macro BIG_ENDIAN. */
#define BIG_ENDIAN __BIG_ENDIAN
#endif

#ifndef PDP_ENDIAN
/** @brief Macro PDP_ENDIAN. */
#define PDP_ENDIAN __PDP_ENDIAN
#endif

#ifndef BYTE_ORDER
/** @brief Macro BYTE_ORDER. */
#define BYTE_ORDER __BYTE_ORDER
#endif

#if defined(__GNUC__) || defined(__clang__)
/** @brief Internal 16-bit identity helper for GCC/Clang. */
#define AWM_LINUX_ENDIAN_ID16(x) ((unsigned short)(x))
/** @brief Internal 32-bit identity helper for GCC/Clang. */
#define AWM_LINUX_ENDIAN_ID32(x) ((unsigned int)(x))
/** @brief Internal 64-bit identity helper for GCC/Clang. */
#define AWM_LINUX_ENDIAN_ID64(x) ((__extension__ unsigned long long)(x))
/** @brief Internal 16-bit byte-swap helper for GCC/Clang. */
#define AWM_LINUX_ENDIAN_BSWAP16(x)                                            \
  ((unsigned short)__builtin_bswap16((unsigned short)(x)))
/** @brief Internal 32-bit byte-swap helper for GCC/Clang. */
#define AWM_LINUX_ENDIAN_BSWAP32(x)                                            \
  ((unsigned int)__builtin_bswap32((unsigned int)(x)))
/** @brief Internal 64-bit byte-swap helper for GCC/Clang. */
#define AWM_LINUX_ENDIAN_BSWAP64(x)                                            \
  ((__extension__ unsigned long long)(__extension__ __builtin_bswap64(         \
      (__extension__ unsigned long long)(x))))
#else
/** @brief Internal 16-bit identity helper for C89 compilers. */
#define AWM_LINUX_ENDIAN_ID16(x) ((unsigned short)(x))
/** @brief Internal 16-bit byte-swap helper for C89 compilers. */
#define AWM_LINUX_ENDIAN_BSWAP16(x)                                            \
  ((unsigned short)((((unsigned short)(x) & 0x00ffU) << 8) |                   \
                    (((unsigned short)(x) & 0xff00U) >> 8)))
#if defined(__I86__) || defined(_M_I86)
/** @brief Internal 32-bit identity helper for 16-bit C89 compilers. */
#define AWM_LINUX_ENDIAN_ID32(x) ((unsigned long)(x))
/** @brief Internal 32-bit byte-swap helper for 16-bit C89 compilers. */
#define AWM_LINUX_ENDIAN_BSWAP32(x)                                            \
  ((unsigned long)((((unsigned long)(x) & 0x000000ffUL) << 24) |               \
                   (((unsigned long)(x) & 0x0000ff00UL) << 8) |                \
                   (((unsigned long)(x) & 0x00ff0000UL) >> 8) |                \
                   (((unsigned long)(x) & 0xff000000UL) >> 24)))
#else
/** @brief Internal 32-bit identity helper for C89 compilers. */
#define AWM_LINUX_ENDIAN_ID32(x) ((unsigned int)(x))
/** @brief Internal 32-bit byte-swap helper for C89 compilers. */
#define AWM_LINUX_ENDIAN_BSWAP32(x)                                            \
  ((unsigned int)((((unsigned long)(x) & 0x000000ffUL) << 24) |                \
                  (((unsigned long)(x) & 0x0000ff00UL) << 8) |                 \
                  (((unsigned long)(x) & 0x00ff0000UL) >> 8) |                 \
                  (((unsigned long)(x) & 0xff000000UL) >> 24)))
#endif
#if defined(__WATCOMC__)
/** @brief Internal 64-bit identity helper for OpenWatcom. */
#define AWM_LINUX_ENDIAN_ID64(x) ((unsigned __int64)(x))
/** @brief Internal 64-bit byte-swap helper for OpenWatcom. */
#define AWM_LINUX_ENDIAN_BSWAP64(x)                                            \
  (((unsigned __int64)AWM_LINUX_ENDIAN_BSWAP32((unsigned long)(x)) << 32) |    \
   (unsigned __int64)AWM_LINUX_ENDIAN_BSWAP32(                                 \
       (unsigned long)((unsigned __int64)(x) >> 32)))
#else
/** @brief Internal 64-bit identity helper fallback. */
#define AWM_LINUX_ENDIAN_ID64(x) ((unsigned long)(x))
/** @brief Internal 64-bit byte-swap helper fallback. */
#define AWM_LINUX_ENDIAN_BSWAP64(x) AWM_LINUX_ENDIAN_BSWAP32((x))
#endif
#endif

#if __BYTE_ORDER == __BIG_ENDIAN
#ifndef htobe16
/** @brief Converts 16-bit integer from host to big-endian order. */
#define htobe16(x) AWM_LINUX_ENDIAN_ID16((x))
#endif
#ifndef htole16
/** @brief Converts 16-bit integer from host to little-endian order. */
#define htole16(x) AWM_LINUX_ENDIAN_BSWAP16((x))
#endif
#ifndef be16toh
/** @brief Converts 16-bit integer from big-endian to host order. */
#define be16toh(x) AWM_LINUX_ENDIAN_ID16((x))
#endif
#ifndef le16toh
/** @brief Converts 16-bit integer from little-endian to host order. */
#define le16toh(x) AWM_LINUX_ENDIAN_BSWAP16((x))
#endif
#ifndef htobe32
/** @brief Converts 32-bit integer from host to big-endian order. */
#define htobe32(x) AWM_LINUX_ENDIAN_ID32((x))
#endif
#ifndef htole32
/** @brief Converts 32-bit integer from host to little-endian order. */
#define htole32(x) AWM_LINUX_ENDIAN_BSWAP32((x))
#endif
#ifndef be32toh
/** @brief Converts 32-bit integer from big-endian to host order. */
#define be32toh(x) AWM_LINUX_ENDIAN_ID32((x))
#endif
#ifndef le32toh
/** @brief Converts 32-bit integer from little-endian to host order. */
#define le32toh(x) AWM_LINUX_ENDIAN_BSWAP32((x))
#endif
#ifndef htobe64
/** @brief Converts 64-bit integer from host to big-endian order. */
#define htobe64(x) AWM_LINUX_ENDIAN_ID64((x))
#endif
#ifndef htole64
/** @brief Converts 64-bit integer from host to little-endian order. */
#define htole64(x) AWM_LINUX_ENDIAN_BSWAP64((x))
#endif
#ifndef be64toh
/** @brief Converts 64-bit integer from big-endian to host order. */
#define be64toh(x) AWM_LINUX_ENDIAN_ID64((x))
#endif
#ifndef le64toh
/** @brief Converts 64-bit integer from little-endian to host order. */
#define le64toh(x) AWM_LINUX_ENDIAN_BSWAP64((x))
#endif
#else
#ifndef htobe16
/** @brief Converts 16-bit integer from host to big-endian order. */
#define htobe16(x) AWM_LINUX_ENDIAN_BSWAP16((x))
#endif
#ifndef htole16
/** @brief Converts 16-bit integer from host to little-endian order. */
#define htole16(x) AWM_LINUX_ENDIAN_ID16((x))
#endif
#ifndef be16toh
/** @brief Converts 16-bit integer from big-endian to host order. */
#define be16toh(x) AWM_LINUX_ENDIAN_BSWAP16((x))
#endif
#ifndef le16toh
/** @brief Converts 16-bit integer from little-endian to host order. */
#define le16toh(x) AWM_LINUX_ENDIAN_ID16((x))
#endif
#ifndef htobe32
/** @brief Converts 32-bit integer from host to big-endian order. */
#define htobe32(x) AWM_LINUX_ENDIAN_BSWAP32((x))
#endif
#ifndef htole32
/** @brief Converts 32-bit integer from host to little-endian order. */
#define htole32(x) AWM_LINUX_ENDIAN_ID32((x))
#endif
#ifndef be32toh
/** @brief Converts 32-bit integer from big-endian to host order. */
#define be32toh(x) AWM_LINUX_ENDIAN_BSWAP32((x))
#endif
#ifndef le32toh
/** @brief Converts 32-bit integer from little-endian to host order. */
#define le32toh(x) AWM_LINUX_ENDIAN_ID32((x))
#endif
#ifndef htobe64
/** @brief Converts 64-bit integer from host to big-endian order. */
#define htobe64(x) AWM_LINUX_ENDIAN_BSWAP64((x))
#endif
#ifndef htole64
/** @brief Converts 64-bit integer from host to little-endian order. */
#define htole64(x) AWM_LINUX_ENDIAN_ID64((x))
#endif
#ifndef be64toh
/** @brief Converts 64-bit integer from big-endian to host order. */
#define be64toh(x) AWM_LINUX_ENDIAN_BSWAP64((x))
#endif
#ifndef le64toh
/** @brief Converts 64-bit integer from little-endian to host order. */
#define le64toh(x) AWM_LINUX_ENDIAN_ID64((x))
#endif
#endif

#endif /* _MSC_VER */

/**
 * @brief Retrieves the current host byte order.
 * @param[out] out_byte_order Pointer to an integer that receives the byte
 * order.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t
linux_endian_get_byte_order(int *out_byte_order);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LINUX_ENDIAN_H */
