/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-poll.h> */
#ifndef POSIX_POLL_H
#define POSIX_POLL_H

/**
 * @file posix-poll.h
 * @brief POSIX poll.h implementation for MSVC.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-poll.h>`).
 */

#if !defined(_WIN32) && !defined(_MSC_VER) && !defined(__APPLE__)
#ifndef _POSIX_C_SOURCE
/** @brief Macro _POSIX_C_SOURCE. */
#define _POSIX_C_SOURCE 200809L
#endif
#ifndef _XOPEN_SOURCE
/** @brief Macro _XOPEN_SOURCE. */
#define _XOPEN_SOURCE 700
#endif
#ifndef _DEFAULT_SOURCE
/** @brief Macro _DEFAULT_SOURCE. */
#define _DEFAULT_SOURCE 1
#endif
#endif

/* clang-format off */
#include "auto-win-msvc-error.h"
#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#elif defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)
#include <signal.h>
#else
#include <poll.h>
#include <signal.h>
#if defined(__GLIBC__) && !defined(__sigset_t_defined)
#include <bits/types/sigset_t.h>
#endif
#endif
#include <stddef.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) || defined(__WATCOMC__) || defined(__MSDOS__) ||           \
    defined(__DOS__)
#define pollfd posix_pollfd
/**
 * @brief Poll file descriptor structure for Windows.
 */
struct posix_pollfd {
  /** @brief File or socket descriptor. */
  int fd;
  /** @brief Requested event flags. */
  short events;
  /** @brief Returned event flags. */
  short revents;
};
#endif

#if defined(_WIN32) || defined(__WATCOMC__) || defined(__MSDOS__) ||           \
    defined(__DOS__)
#ifndef _NFDS_T_DEFINED
#define _NFDS_T_DEFINED
typedef unsigned long nfds_t;
#endif

#ifndef _SIGSET_T_DEFINED
#define _SIGSET_T_DEFINED
#if !(defined(__MINGW32__) && defined(_POSIX))
typedef unsigned long sigset_t;
#endif
#endif
#endif

#if defined(_WIN32)
#undef POLLIN
#undef POLLPRI
#undef POLLOUT
#undef POLLERR
#undef POLLHUP
#undef POLLNVAL
#endif

#ifndef POLLIN
/** @brief There is data to read. */
#define POLLIN 0x01
/** @brief There is urgent data to read. */
#define POLLPRI 0x02
/** @brief Writing now will not block. */
#define POLLOUT 0x04
/** @brief Error condition. */
#define POLLERR 0x08
/** @brief Hung up. */
#define POLLHUP 0x10
/** @brief Invalid request: fd not open. */
#define POLLNVAL 0x20
#endif

#ifndef POLLRDNORM
/** @brief Normal data may be read without blocking. */
#define POLLRDNORM 0x040
#endif
#ifndef POLLRDBAND
/** @brief Priority data may be read without blocking. */
#define POLLRDBAND 0x080
#endif
#ifndef POLLWRNORM
/** @brief Normal data may be written without blocking. */
#define POLLWRNORM 0x100
#endif
#ifndef POLLWRBAND
/** @brief Priority data may be written without blocking. */
#define POLLWRBAND 0x200
#endif

/**
 * @brief Retrieves information on posix-poll availability.
 * @param[out] out_available Pointer to integer receiving availability status
 * (1).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t posix_poll_get_info(int *out_available);

/**
 * @brief Poll a set of file descriptors for I/O readiness.
 * @return Number of ready descriptors, 0 on timeout, or -1 on error.
 * @param fds Parameter fds.
 * @param nfds Parameter nfds.
 * @param timeout Parameter timeout.
 */
int posix_poll(struct pollfd *fds, nfds_t nfds, int timeout);

struct timespec;

/**
 * @brief Poll a set of file descriptors for I/O readiness with timespec timeout
 * and signal mask.
 * @return Number of ready descriptors, 0 on timeout, or -1 on error.
 * @param fds Parameter fds.
 * @param nfds Parameter nfds.
 * @param tmo_p Parameter tmo_p.
 * @param sigmask Parameter sigmask.
 */
int posix_ppoll(struct pollfd *fds, nfds_t nfds, const struct timespec *tmo_p,
                const sigset_t *sigmask);

#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef poll
#define poll posix_poll
#endif
#ifndef WSAPoll
#define WSAPoll posix_poll
#endif
#ifndef ppoll
#define ppoll posix_ppoll
#endif
#elif defined(_WIN32) && !defined(__CYGWIN__)
/**
 * @brief Poll a set of file descriptors for I/O readiness.
 * @param fds Array of pollfd structures.
 * @param nfds Number of entries in fds.
 * @param timeout Timeout in milliseconds (-1 for infinite).
 * @return Number of ready descriptors, 0 on timeout, or -1 on error.
 */
static __inline int poll(struct pollfd *fds, nfds_t nfds, int timeout) {
  return posix_poll(fds, nfds, timeout);
}
/**
 * @brief Poll a set of file descriptors with timespec timeout and signal mask.
 * @param fds Array of pollfd structures.
 * @param nfds Number of entries in fds.
 * @param tmo_p Timeout specification (or NULL).
 * @param sigmask Signal mask during poll (or NULL).
 * @return Number of ready descriptors, 0 on timeout, or -1 on error.
 */
static __inline int ppoll(struct pollfd *fds, nfds_t nfds,
                          const struct timespec *tmo_p,
                          const sigset_t *sigmask) {
  return posix_ppoll(fds, nfds, tmo_p, sigmask);
}
#endif /* AUTO_WIN_MSVC_NO_FUNCTION_MACROS */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_POLL_H */
