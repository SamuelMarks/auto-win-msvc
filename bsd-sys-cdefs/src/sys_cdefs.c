/**
 * @file sys_cdefs.c
 * @brief Portability implementation for sys_cdefs.c (bsd-sys-cdefs).
 */
/* clang-format off */
#include "sys/cdefs.h"
#if defined(_MSC_VER) || defined(_WIN32)
#include <errno.h>
#endif /* _MSC_VER || _WIN32 */
#include "auto-win-msvc-error.h"
/* clang-format on */

/**
 * @brief Coverage helper for bsd-sys-cdefs.
 * @return AUTO_WIN_MSVC_SUCCESS.
 */
NO_DISCARD auto_win_msvc_error_t sys_cdefs_dummy_for_coverage(void);
NO_DISCARD auto_win_msvc_error_t sys_cdefs_dummy_for_coverage(void) {
  return AUTO_WIN_MSVC_SUCCESS;
}

/* Prevent empty translation unit */
/** @brief Typedef make_iso_compilers_happy_sys_cdefs_c. */
typedef int make_iso_compilers_happy_sys_cdefs_c;
