#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || !defined(__linux__)
/**
 * @file linux-epoll.c
 * @brief Implementation of Linux <sys/epoll.h> compatibility layer.
 */

/* clang-format off */
#include "sys/epoll.h"
#include "auto-win-msvc-error.h"
#include <errno.h>
#include <stddef.h>
#if defined(_WIN32)
#include <stdlib.h>
#if defined(_MSC_VER) && _MSC_VER >= 1900
#include <../ucrt/io.h>
#else
#include <io.h>
#endif
#if defined(_MSC_VER) && _MSC_VER >= 1400
#include <crtdbg.h>
#endif
#endif

#undef epoll_create
#undef epoll_create1
#undef epoll_ctl
#undef epoll_wait
#undef epoll_close

#if (defined(_MSC_VER) && _MSC_VER >= 1600) || defined(__MINGW32__) || defined(__MINGW64__)
#undef EPOLLIN
#undef EPOLLPRI
#undef EPOLLOUT
#undef EPOLLERR
#undef EPOLLHUP
#undef EPOLLRDNORM
#undef EPOLLRDBAND
#undef EPOLLWRNORM
#undef EPOLLWRBAND
#undef EPOLLMSG
#undef EPOLLRDHUP
#undef EPOLLEXCLUSIVE
#undef EPOLLWAKEUP
#undef EPOLLONESHOT
#undef EPOLLET
#undef EPOLL_CLOEXEC
#undef EPOLL_CTL_ADD
#undef EPOLL_CTL_DEL
#undef EPOLL_CTL_MOD

#undef epoll_data
#undef epoll_event
#undef epoll_data_t
#define epoll_data wepoll_epoll_data
#define epoll_event wepoll_epoll_event
#define epoll_data_t wepoll_epoll_data_t
#define epoll_create wepoll_raw_epoll_create
#define epoll_create1 wepoll_raw_epoll_create1
#define epoll_ctl wepoll_raw_epoll_ctl
#define epoll_wait wepoll_raw_epoll_wait
#define epoll_close wepoll_raw_epoll_close
#include <wepoll.h>
#undef epoll_data
#undef epoll_event
#undef epoll_data_t
#undef epoll_create
#undef epoll_create1
#undef epoll_ctl
#undef epoll_wait
#undef epoll_close

#include <winsock2.h>
#include <ws2tcpip.h>
#elif defined(_MSC_VER) && _MSC_VER < 1600
#ifndef _WINSOCK2API_
#include <winsock2.h>
#endif
#endif
/* clang-format on */

#ifndef LINUX_EPOLL_MOCK_get_osfhandle
/** @brief Macro LINUX_EPOLL_MOCK_get_osfhandle. */
#define LINUX_EPOLL_MOCK_get_osfhandle _get_osfhandle
#endif
#ifndef LINUX_EPOLL_MOCK_wepoll_create
/** @brief Macro LINUX_EPOLL_MOCK_wepoll_create. */
#define LINUX_EPOLL_MOCK_wepoll_create wepoll_raw_epoll_create
#endif
#ifndef LINUX_EPOLL_MOCK_wepoll_create1
/** @brief Macro LINUX_EPOLL_MOCK_wepoll_create1. */
#define LINUX_EPOLL_MOCK_wepoll_create1 wepoll_raw_epoll_create1
#endif
#ifndef LINUX_EPOLL_MOCK_wepoll_ctl
/** @brief Macro LINUX_EPOLL_MOCK_wepoll_ctl. */
#define LINUX_EPOLL_MOCK_wepoll_ctl wepoll_raw_epoll_ctl
#endif
#ifndef LINUX_EPOLL_MOCK_wepoll_wait
/** @brief Macro LINUX_EPOLL_MOCK_wepoll_wait. */
#define LINUX_EPOLL_MOCK_wepoll_wait wepoll_raw_epoll_wait
#endif
#ifndef LINUX_EPOLL_MOCK_wepoll_close
/** @brief Macro LINUX_EPOLL_MOCK_wepoll_close. */
#define LINUX_EPOLL_MOCK_wepoll_close wepoll_raw_epoll_close
#endif
#if (defined(_MSC_VER) && _MSC_VER >= 1600) || defined(__MINGW32__) ||         \
    defined(__MINGW64__)
#ifndef LINUX_EPOLL_MOCK_poll_linger
extern void posix_rw_poll_linger_sockets(void);
#if defined(_MSC_VER)
/** @brief Fallback stub for posix_rw_poll_linger_sockets when posix-core is
 * absent. */
void posix_rw_poll_linger_sockets_stub(void) {}
#if defined(_M_IX86)
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_posix_rw_poll_linger_sockets=_posix_rw_poll_linger_sockets_stub")
#else
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:posix_rw_poll_linger_sockets=posix_rw_poll_linger_sockets_stub")
#endif
#elif defined(__GNUC__) || defined(__clang__)
/** @brief Weak fallback stub for posix_rw_poll_linger_sockets when posix-core
 * is absent. */
void __attribute__((weak)) posix_rw_poll_linger_sockets(void) {}
#endif
/** @brief Macro LINUX_EPOLL_MOCK_poll_linger. */
#define LINUX_EPOLL_MOCK_poll_linger posix_rw_poll_linger_sockets
#endif
#endif

#ifndef SAFE_GET_OSFHANDLE
/** @brief Macro SAFE_GET_OSFHANDLE. */
#define SAFE_GET_OSFHANDLE
#if defined(_WIN32)
#if defined(_MSC_VER) && _MSC_VER >= 1400
/**
 * @brief Silent invalid parameter handler suppressing CRT abort during
 * _get_osfhandle probes.
 * @param[in] expression Wide string expression (unused).
 * @param[in] function Wide string function name (unused).
 * @param[in] file Wide string source file (unused).
 * @param[in] line Source line number (unused).
 * @param[in] pReserved Reserved parameter (unused).
 */
static void epoll_null_invalid_param_handler(const wchar_t *expression,
                                             const wchar_t *function,
                                             const wchar_t *file,
                                             unsigned int line,
                                             uintptr_t pReserved) {
  (void)expression;
  (void)function;
  (void)file;
  (void)line;
  (void)pReserved;
}
#endif
/**
 * @brief Safely resolves a CRT file descriptor to its OS handle without
 * aborting on invalid descriptors.
 * @param[in] fd CRT file descriptor or raw socket handle value.
 * @param[out] out_handle Pointer receiving the resolved OS handle (-1 on
 * failure).
 * @return AUTO_WIN_MSVC_SUCCESS on valid CRT handle resolution,
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if out_handle is NULL or fd is out of
 * CRT table range, or AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED if _get_osfhandle
 * fails.
 */
static NO_DISCARD auto_win_msvc_error_t
safe_get_osfhandle(intptr_t fd, ptrdiff_t *out_handle) {
  ptrdiff_t h = -1;
  int saved_err = errno;
  if (out_handle == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_handle = -1;
  if (fd < 0 || fd >= 2048) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
#if defined(_MSC_VER) && _MSC_VER >= 1400
  {
    _invalid_parameter_handler old =
        _set_invalid_parameter_handler(epoll_null_invalid_param_handler);
    AUTO_WIN_MSVC_SUPPRESS_CRT_REPORT();
    h = (ptrdiff_t)LINUX_EPOLL_MOCK_get_osfhandle((int)fd);
    _set_invalid_parameter_handler(old);
  }
#else
  h = (ptrdiff_t)LINUX_EPOLL_MOCK_get_osfhandle((int)fd);
#endif
  errno = saved_err;
  if (h == -1 || h == -2) {
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }
  *out_handle = h;
  return AUTO_WIN_MSVC_SUCCESS;
}
#endif
#endif

#if (defined(_MSC_VER) && _MSC_VER >= 1600) || defined(__MINGW32__) ||         \
    defined(__MINGW64__)
static HANDLE epoll_handles[1024];
static int next_epoll_fd = 100;

/**
 * @brief Creates a new epoll instance backed by wepoll.
 * @param[in] size Size hint (must be positive).
 * @return Non-negative epoll descriptor on success, or -1 on error.
 */
int posix_epoll_create(int size) {
  int fd;
  HANDLE h = LINUX_EPOLL_MOCK_wepoll_create(size);
  if (h == NULL) {
    return -1;
  }
  fd = next_epoll_fd++;
  epoll_handles[fd] = h;
  return fd;
}

/**
 * @brief Creates a new epoll instance with flags backed by wepoll.
 * @param[in] flags Creation flags bitmask.
 * @return Non-negative epoll descriptor on success, or -1 on error.
 */
int posix_epoll_create1(int flags) {
  int fd;
  HANDLE h = LINUX_EPOLL_MOCK_wepoll_create1(flags);
  if (h == NULL) {
    return -1;
  }
  fd = next_epoll_fd++;
  epoll_handles[fd] = h;
  return fd;
}

/**
 * @brief Controls an epoll descriptor registration on Windows.
 * @param[in] epfd Epoll descriptor.
 * @param[in] op Control operation (EPOLL_CTL_ADD, EPOLL_CTL_MOD,
 * EPOLL_CTL_DEL).
 * @param[in] fd Target file or socket descriptor.
 * @param[in] event Event configuration structure.
 * @return 0 on success, or -1 on error with errno set.
 */
int posix_epoll_ctl(int epfd, int op, int fd, struct epoll_event *event) {
  HANDLE hephnd;
  SOCKET s;
  ptrdiff_t h = -1;
  int wop = op;
  int res;
  struct wepoll_epoll_event local_ev;
  struct wepoll_epoll_event *ev_ptr = NULL;
  auto_win_msvc_error_t osf_rc;
  if (epfd < 100 || epfd >= 1024 || epoll_handles[epfd] == NULL || fd < 0) {
    errno = 9;
    return -1;
  }
  hephnd = epoll_handles[epfd];
  if (op == 2) {
    wop = 3;
  } else if (op == 3) {
    wop = 2;
  }
  if (event != NULL) {
    local_ev.events = event->events & ~(uint32_t)(1U << 31);
    local_ev.data.u64 = event->data.u64;
    if (event->events & (1U << 30)) {
      local_ev.events |= (1U << 31);
    }
    ev_ptr = &local_ev;
  }
  osf_rc = safe_get_osfhandle((intptr_t)fd, &h);
  s = (osf_rc == AUTO_WIN_MSVC_SUCCESS) ? (SOCKET)h : (SOCKET)(intptr_t)fd;
  res = LINUX_EPOLL_MOCK_wepoll_ctl(hephnd, wop, s, (void *)ev_ptr);
  if (res == -1 && s != (SOCKET)(intptr_t)fd) {
    res = LINUX_EPOLL_MOCK_wepoll_ctl(hephnd, wop, (SOCKET)(intptr_t)fd,
                                      (void *)ev_ptr);
  }
  return res;
}

/**
 * @brief Waits for events on a Windows epoll descriptor.
 * @param[in] epfd Epoll descriptor.
 * @param[out] events Output buffer receiving ready events.
 * @param[in] maxevents Maximum number of events to write.
 * @param[in] timeout Timeout in milliseconds.
 * @return Number of ready descriptors, or -1 on error.
 */
int posix_epoll_wait(int epfd, struct epoll_event *events, int maxevents,
                     int timeout) {
  HANDLE hephnd;
  int rc;
  struct wepoll_epoll_event wbuf[64];
  int cap;
  int i;
  LINUX_EPOLL_MOCK_poll_linger();
  if (epfd < 100 || epfd >= 1024) {
    errno = 9;
    return -1;
  }
  hephnd = epoll_handles[epfd];
  if (events == NULL || maxevents <= 0) {
    rc = LINUX_EPOLL_MOCK_wepoll_wait(hephnd, (void *)events, maxevents,
                                      timeout);
  } else {
    cap = (maxevents > 64) ? 64 : maxevents;
    rc = LINUX_EPOLL_MOCK_wepoll_wait(hephnd, (void *)wbuf, cap, timeout);
    for (i = 0; i < rc; ++i) {
      events[i].events = wbuf[i].events;
      events[i].data.u64 = wbuf[i].data.u64;
    }
  }
  LINUX_EPOLL_MOCK_poll_linger();
  return rc;
}

/**
 * @brief Closes a Windows epoll descriptor.
 */
int posix_epoll_close(int epfd) {
  HANDLE hephnd;
  int res;
  if (epfd < 100 || epfd >= 1024 || epoll_handles[epfd] == NULL) {
    return -2;
  }
  hephnd = epoll_handles[epfd];
  res = LINUX_EPOLL_MOCK_wepoll_close(hephnd);
  epoll_handles[epfd] = NULL;
  return res;
}
#endif

#if (defined(_MSC_VER) && _MSC_VER < 1600) ||                                  \
    (!defined(_WIN32) && !defined(__linux__)) ||                               \
    (defined(_WIN32) && !defined(_MSC_VER) && !defined(__MINGW32__) &&         \
     !defined(__MINGW64__))
/**
 * @brief Fallback epoll_create returning ENOSYS/EINVAL.
 */
int posix_epoll_create(int size) {
  if (size <= 0) {
    errno = EINVAL;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}

/**
 * @brief Fallback epoll_create1 returning ENOSYS/EINVAL.
 */
int posix_epoll_create1(int flags) {
  if (flags < 0) {
    errno = EINVAL;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}

/**
 * @brief Fallback epoll_ctl returning ENOSYS/EINVAL.
 */
int posix_epoll_ctl(int epfd, int op, int fd, struct epoll_event *event) {
  if (epfd < 0 || fd < 0 || event == NULL) {
    errno = EINVAL;
    return -1;
  }
  if (op != 1 && op != 2 && op != 3) {
    errno = EINVAL;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}

/**
 * @brief Fallback epoll_wait returning ENOSYS/EINVAL.
 */
int posix_epoll_wait(int epfd, struct epoll_event *events, int maxevents,
                     int timeout) {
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
 * @brief Fallback epoll_close returning ENOSYS/EBADF.
 * @return Always -1.
 */
int posix_epoll_close(int epfd) {
  if (epfd < 0) {
    errno = EBADF;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}
#endif

/**
 * @brief Initializes and validates the linux-epoll module.
 * @param[out] out_status Pointer to an integer receiving the initialized
 * status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t linux_epoll_init(int *out_status);
NO_DISCARD auto_win_msvc_error_t linux_epoll_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_linux_epoll. */
typedef int make_iso_compilers_happy_tu_linux_epoll;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_15. */
typedef int make_iso_compilers_happy_mega_batch2_15;
