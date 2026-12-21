/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/endian.h> */
#ifndef SYS_ENDIAN_H
#define SYS_ENDIAN_H

/**
 * @file endian.h
 * @brief Polyfill forwarding header for BSD <sys/endian.h>.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/endian.h>`).
 */

/* clang-format off */
#if defined(__CYGWIN__) && (defined(__GNUC__) || defined(__clang__))
#if defined(__has_include_next)
#if __has_include_next(<sys/endian.h>)
#pragma GCC system_header
#include_next <sys/endian.h>
#endif
#endif
#endif
#include "../bsd-sys-endian.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_ENDIAN_H */
