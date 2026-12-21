/**
 * @file sys_timerfd.c
 * @brief Portability implementation for sys_timerfd.c (linux-sys-timerfd).
 */
/* clang-format off */
#include "sys/timerfd.h"
#if !defined(AUTO_WIN_MSVC_HAS_NEXT_TIMERFD_H)
#include <errno.h>
#include <stddef.h>
#endif
/* clang-format on */

#if !defined(AUTO_WIN_MSVC_HAS_NEXT_TIMERFD_H)

int timerfd_create(int clockid, int flags) {
  if (clockid < 0 || flags < 0) {
    errno = EINVAL;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}

int timerfd_gettime(int fd, struct itimerspec *curr_value) {
  if (fd < 0 || curr_value == NULL) {
    errno = EINVAL;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}

int timerfd_settime(int fd, int flags, const struct itimerspec *new_value,
                    struct itimerspec *old_value) {
  if (fd < 0 || flags < 0 || new_value == NULL) {
    errno = EINVAL;
    return -1;
  }
  if (old_value != NULL) {
    /* old_value provided */
  }
  errno = ENOSYS;
  return -1;
}

#endif /* !AUTO_WIN_MSVC_HAS_NEXT_TIMERFD_H */

/* Prevent empty translation unit */
/** @brief Typedef make_iso_compilers_happy_sys_timerfd_c. */
typedef int make_iso_compilers_happy_sys_timerfd_c;
