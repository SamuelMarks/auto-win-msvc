/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <sys/timerfd.h> */
/**
 * @file timerfd.h
 * @brief Portability declarations for timerfd.h (linux-sys-timerfd).
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<sys/timerfd.h>`).
 */

/* clang-format off */
#if !defined(SYS_TIMERFD_H_) && !defined(_WIN32) &&                            \
    !defined(DEFINED_WIN32_FOR_TEST) && !defined(DEFINED_MSC_VER_FOR_TEST)
#if defined(__has_include_next)
#if __has_include_next(<sys/timerfd.h>)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#endif
#include_next <sys/timerfd.h>
#ifndef SYS_TIMERFD_H_
/** @brief Indicates the host provides a native <sys/timerfd.h> header. */
#define AUTO_WIN_MSVC_HAS_NEXT_TIMERFD_H 1
#endif
#endif
#elif defined(__linux__) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC system_header
#include_next <sys/timerfd.h>
#ifndef SYS_TIMERFD_H_
/** @brief Indicates the host provides a native <sys/timerfd.h> header. */
#define AUTO_WIN_MSVC_HAS_NEXT_TIMERFD_H 1
#endif
#endif
#endif

#ifndef SYS_TIMERFD_H_
/** @brief Header guard for <sys/timerfd.h>. */
#define SYS_TIMERFD_H_

#if !defined(AUTO_WIN_MSVC_HAS_NEXT_TIMERFD_H)
#include <sys/types.h>
#include <time.h>
#if defined(__CYGWIN__)
#include <sys/timespec.h>
#endif
#endif
/* clang-format on */

#if !defined(AUTO_WIN_MSVC_HAS_NEXT_TIMERFD_H)
#if defined(_MSC_VER) && !defined(DEFINED_MSC_VER_FOR_TEST) &&                 \
    _MSC_VER < 1900 && !defined(_TIMESPEC_DEFINED) &&                          \
    !defined(HAVE_STRUCT_TIMESPEC) && !defined(__timespec_defined) &&          \
    !defined(_STRUCT_TIMESPEC)
#define _TIMESPEC_DEFINED
struct timespec {
  long tv_sec;
  long tv_nsec;
};
#endif
#if !defined(__linux__) && !defined(__MINGW32__) &&                            \
    !defined(__EMSCRIPTEN__) && !defined(__CYGWIN__) &&                        \
    !defined(__DEFINED_struct_itimerspec)
#ifndef _ITIMERSPEC_DEFINED
/** @brief Guard macro indicating struct itimerspec is defined. */
#define _ITIMERSPEC_DEFINED
/** @brief Type itimerspec. */
struct itimerspec {
  /** @brief Field it_interval. */
  struct timespec it_interval;
  /** @brief Field it_value. */
  struct timespec it_value;
};
#endif
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(AUTO_WIN_MSVC_HAS_NEXT_TIMERFD_H)

#ifndef TFD_CLOEXEC
/** @brief Set the close-on-exec (FD_CLOEXEC) flag on the new timerfd. */
#if defined(__I86__) || defined(_M_I86)
#define TFD_CLOEXEC 0x4000
#else
#define TFD_CLOEXEC 0x00080000
#endif
#endif
#ifndef TFD_NONBLOCK
/** @brief Set the O_NONBLOCK file status flag on the new timerfd. */
#define TFD_NONBLOCK 0x00000800
#endif
#ifndef TFD_TIMER_ABSTIME
/** @brief Interpret new_value.it_value as an absolute clock time. */
#define TFD_TIMER_ABSTIME 1
#endif
#ifndef TFD_TIMER_CANCEL_ON_SET
/** @brief Cancel absolute REALTIME timer if wall clock jumps discontinuously.
 */
#define TFD_TIMER_CANCEL_ON_SET 2
#endif

/**
 * @brief Creates a timer object delivering expiration notifications via an fd.
 * @param clockid Clock identifier (e.g. CLOCK_REALTIME, CLOCK_MONOTONIC).
 * @param flags Bitwise OR of TFD_CLOEXEC and TFD_NONBLOCK.
 * @return Non-negative file descriptor on success, or -1 on error.
 */
int timerfd_create(int clockid, int flags);

/**
 * @brief Retrieves the current setting of the timer referred to by fd.
 * @param fd Timerfd file descriptor.
 * @param curr_value Output structure receiving remaining time and interval.
 * @return 0 on success, or -1 on error.
 */
int timerfd_gettime(int fd, struct itimerspec *curr_value);

/**
 * @brief Arms or disarms the timer referred to by fd.
 * @param fd Timerfd file descriptor.
 * @param flags 0 or TFD_TIMER_ABSTIME / TFD_TIMER_CANCEL_ON_SET.
 * @param new_value New initial expiration and interval settings.
 * @param old_value Optional output receiving previous timer setting (or NULL).
 * @return 0 on success, or -1 on error.
 */
int timerfd_settime(int fd, int flags, const struct itimerspec *new_value,
                    struct itimerspec *old_value);

#endif /* !AUTO_WIN_MSVC_HAS_NEXT_TIMERFD_H */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_TIMERFD_H_ */

/* API Contract symbols: __dependencies__ */
