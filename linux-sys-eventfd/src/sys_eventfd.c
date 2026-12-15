/**
 * @file sys_eventfd.c
 * @brief Portability implementation for sys_eventfd.c (linux-sys-eventfd).
 */
/* clang-format off */
#include "sys/eventfd.h"
#if defined(_MSC_VER) || defined(_WIN32)
#include <errno.h>
#endif
/* clang-format on */

#if defined(_MSC_VER) || defined(_WIN32)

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

#endif /* _MSC_VER || _WIN32 */

/* Prevent empty translation unit */
/** @brief Typedef make_iso_compilers_happy_sys_eventfd_c. */
typedef int make_iso_compilers_happy_sys_eventfd_c;
