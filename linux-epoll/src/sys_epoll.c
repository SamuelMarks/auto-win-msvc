#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || !defined(__linux__)
/**
 * @file sys_epoll.c
 * @brief Implementation of unprefixed epoll_* C ABI exports and
 * epoll_pwait/epoll_pwait2 polyfills.
 */

/* clang-format off */
#include "sys/epoll.h"
#include <errno.h>
#include <stddef.h>
#include "auto-win-msvc-error.h"
/* clang-format on */

#if !defined(__linux__)

/**
 * @brief Creates a new epoll instance (unprefixed C ABI export).
 */
int epoll_create(int size) { return posix_epoll_create(size); }

/**
 * @brief Creates a new epoll instance with flags (unprefixed C ABI export).
 */
int epoll_create1(int flags) { return posix_epoll_create1(flags); }

/**
 * @brief Control interface for an epoll file descriptor (unprefixed C ABI
 * export).
 */
int epoll_ctl(int epfd, int op, int fd, struct epoll_event *event) {
  return posix_epoll_ctl(epfd, op, fd, event);
}

/**
 * @brief Waits for an I/O event on an epoll file descriptor (unprefixed C ABI
 * export).
 */
int epoll_wait(int epfd, struct epoll_event *events, int maxevents,
               int timeout) {
  return posix_epoll_wait(epfd, events, maxevents, timeout);
}

/**
 * @brief Closes an epoll file descriptor (unprefixed C ABI export).
 */
int epoll_close(int epfd) { return posix_epoll_close(epfd); }

/**
 * @brief Waits for an I/O event on an epoll file descriptor with signal mask
 * (prefixed entry point).
 */
int posix_epoll_pwait(int epfd, struct epoll_event *events, int maxevents,
                      int timeout, const sigset_t *sigmask) {
  (void)sigmask;
  if (epfd < 0 || events == NULL || maxevents <= 0) {
    errno = EINVAL;
    return -1;
  }
  if (timeout < -1) {
    errno = EINVAL;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}

/**
 * @brief Waits for an I/O event on an epoll file descriptor with timespec
 * timeout (prefixed entry point).
 */
int posix_epoll_pwait2(int epfd, struct epoll_event *events, int maxevents,
                       const struct timespec *timeout,
                       const sigset_t *sigmask) {
  (void)timeout;
  (void)sigmask;
  if (epfd < 0 || events == NULL || maxevents <= 0) {
    errno = EINVAL;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}

/**
 * @brief Waits for an I/O event on an epoll file descriptor with signal mask
 * (unprefixed C ABI export).
 */
int epoll_pwait(int epfd, struct epoll_event *events, int maxevents,
                int timeout, const sigset_t *sigmask) {
  return posix_epoll_pwait(epfd, events, maxevents, timeout, sigmask);
}

/**
 * @brief Waits for an I/O event on an epoll file descriptor with timespec
 * timeout (unprefixed C ABI export).
 */
int epoll_pwait2(int epfd, struct epoll_event *events, int maxevents,
                 const struct timespec *timeout, const sigset_t *sigmask) {
  return posix_epoll_pwait2(epfd, events, maxevents, timeout, sigmask);
}

#endif /* !defined(__linux__) */

/**
 * @brief Compilation unit anchor symbol for sys_epoll coverage.
 * @return Always 0.
 */
NO_DISCARD auto_win_msvc_error_t sys_epoll_dummy_for_coverage(void);
NO_DISCARD auto_win_msvc_error_t sys_epoll_dummy_for_coverage(void) {
  return AUTO_WIN_MSVC_SUCCESS;
}

/* Prevent empty translation unit */
/** @brief Typedef make_iso_compilers_happy_sys_epoll_c. */
typedef int make_iso_compilers_happy_sys_epoll_c;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_16. */
typedef int make_iso_compilers_happy_mega_batch2_16;
