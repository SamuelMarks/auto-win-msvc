/**
 * @file sys_eventfd.c
 * @brief Portability implementation for sys_eventfd.c (linux-sys-eventfd).
 */
/* clang-format off */
#include "sys/eventfd.h"
#if !defined(AUTO_WIN_MSVC_HAS_NEXT_EVENTFD_H)
#include <errno.h>
#include <stddef.h>
#endif
/* clang-format on */

#if !defined(AUTO_WIN_MSVC_HAS_NEXT_EVENTFD_H)

int eventfd(unsigned int initval, int flags) {
  if (flags < 0) {
    errno = EINVAL;
    return -1;
  }
  if (initval == ~0U) {
    errno = EINVAL;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}

int eventfd_read(int fd, eventfd_t *value) {
  if (fd < 0 || value == NULL) {
    errno = EINVAL;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}

int eventfd_write(int fd, eventfd_t value) {
  if (fd < 0 || value == ~(eventfd_t)0) {
    errno = EINVAL;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}

#endif /* !AUTO_WIN_MSVC_HAS_NEXT_EVENTFD_H */

/* Prevent empty translation unit */
/** @brief Typedef make_iso_compilers_happy_sys_eventfd_c. */
typedef int make_iso_compilers_happy_sys_eventfd_c;
