/**
 * @file bsd-sys-event.c
 * @brief Portability implementation for bsd-sys-event.c (bsd-sys-event).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__WATCOMC__) || defined(__DOS__) || defined(__MSDOS__) ||          \
    defined(__linux__) || defined(__CYGWIN__)
/* clang-format off */
#include "bsd-sys-event.h"
#include <errno.h>
#include <stddef.h>
/* clang-format on */

#if !defined(__APPLE__) && !defined(__FreeBSD__) && !defined(__OpenBSD__) &&   \
    !defined(__NetBSD__)
/** @brief Creates a new kernel event queue stub. */
int kqueue(void) {
  errno = ENOSYS;
  return -1;
}

/** @brief Registers events with queue stub. */
int kevent(int kq, const struct kevent *changelist, int nchanges,
           struct kevent *eventlist, int nevents,
           const struct timespec *timeout) {
  if (kq || changelist || nchanges || eventlist || nevents || timeout) {
    /* parameters checked */
  }
  errno = ENOSYS;
  return -1;
}
#endif

/** @brief Retrieves whether kqueue is natively supported on the host platform.
 */
NO_DISCARD auto_win_msvc_error_t bsd_sys_event_get_support(int *out_supported) {
  if (out_supported == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) ||      \
    defined(__NetBSD__)
  *out_supported = 1;
#else
  *out_supported = 0;
#endif
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_bsd_sys_event. */
typedef int make_iso_compilers_happy_tu_bsd_sys_event;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_7. */
typedef int make_iso_compilers_happy_mega_batch2_7;
