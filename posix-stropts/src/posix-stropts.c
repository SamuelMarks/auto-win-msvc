#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/**
 * @file posix-stropts.c
 * @brief Implementation of POSIX STREAMS interface stubs.
 */

/* clang-format off */
#include "stropts.h"
#include <errno.h>
#include "auto-win-msvc-error.h"
/* clang-format on */

int posix_isastream(int fildes) {
  if (fildes < 0) {
    errno = EBADF;
    return -1;
  }
  /* STREAMS is not implemented on Windows */
  return 0;
}

NO_DISCARD auto_win_msvc_error_t dummy_posix_stropts(void);
/**
 * @brief Function dummy_posix_stropts.
 * @return Resulting status or value.
 */
NO_DISCARD auto_win_msvc_error_t dummy_posix_stropts(void) {
  return AUTO_WIN_MSVC_SUCCESS;
}

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch3_19. */
typedef int make_iso_compilers_happy_mega_batch3_19;
