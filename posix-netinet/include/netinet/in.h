/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <netinet/in.h> */
#ifndef POSIX_NETINET_IN_WRAPPER_H
#if defined(__GNUC__)
#endif
#define POSIX_NETINET_IN_WRAPPER_H

/**
 * @file in.h
 * @brief POSIX netinet/in.h redirection header.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<netinet/in.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <netinet/in.h>
#else
#include <netinet/in.h>
#endif
#if defined(__CYGWIN__) && !defined(ipi_spec_dst)
/** @brief Linux source-address alias for Cygwin/Winsock struct in_pktinfo. */
#define ipi_spec_dst ipi_addr
#endif
#else
#include "../posix-netinet-in.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_NETINET_IN_WRAPPER_H */
