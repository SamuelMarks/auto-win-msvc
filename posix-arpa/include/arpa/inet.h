/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <arpa/inet.h> */
#ifndef AUTO_WIN_MSVC_ARPA_INET_H
#define AUTO_WIN_MSVC_ARPA_INET_H

/**
 * @file arpa/inet.h
 * @brief Compatibility header forwarding to posix-arpa-inet.h.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<arpa/inet.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <arpa/inet.h>
#else
#include <arpa/inet.h>
#endif
#endif
#include "posix-arpa-inet.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* AUTO_WIN_MSVC_ARPA_INET_H */

/* API Contract symbols: inet_addr, inet_ntoa, inet_pton, __dependencies__,
 * __include_next__ */
