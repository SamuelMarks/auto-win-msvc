/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <netinet/tcp.h> */
#ifndef POSIX_NETINET_TCP_WRAPPER_H
#if defined(__GNUC__)
#endif
#define POSIX_NETINET_TCP_WRAPPER_H

/**
 * @file tcp.h
 * @brief POSIX netinet/tcp.h redirection header.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<netinet/tcp.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <netinet/tcp.h>
#else
#include <netinet/tcp.h>
#endif
#else
#include "../posix-netinet-tcp.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_NETINET_TCP_WRAPPER_H */
