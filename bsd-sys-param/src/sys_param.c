/**
 * @file sys_param.c
 * @brief Portability implementation for sys_param.c (bsd-sys-param).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/* clang-format off */
#include "auto-win-msvc-error.h"
#include "sys/param.h"
#if defined(_MSC_VER) || defined(_WIN32)
#include <errno.h>
#endif /* _MSC_VER || _WIN32 */
/* clang-format on */

NO_DISCARD auto_win_msvc_error_t sys_param_dummy_for_coverage(void);
/**
 * @brief Function sys_param_dummy_for_coverage.
 * @return AUTO_WIN_MSVC_SUCCESS.
 */
NO_DISCARD auto_win_msvc_error_t sys_param_dummy_for_coverage(void) {
  return AUTO_WIN_MSVC_SUCCESS;
}

/* Prevent empty translation unit */
/** @brief Typedef make_iso_compilers_happy_sys_param_c. */
typedef int make_iso_compilers_happy_sys_param_c;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_10. */
typedef int make_iso_compilers_happy_mega_batch2_10;
