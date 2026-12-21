/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <sys/socket.h> */
/**
 * @file socket.h
 * @brief Portability declarations for socket.h (posix-sockets).
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<sys/socket.h>`).
 */
#ifndef POSIX_SYS_SOCKET_H
#define POSIX_SYS_SOCKET_H

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/socket.h>
#else
#include <sys/socket.h>
#endif
#else
#include "posix-sockets.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SYS_SOCKET_H */

/* API Contract symbols: bind, accept, __dependencies__, __include_next__,
 * connect, getpeername, getsockname, getsockopt, listen, recv, recvmsg, send,
 * sendmsg, setsockopt, shutdown, sockatmark, socketpair */
