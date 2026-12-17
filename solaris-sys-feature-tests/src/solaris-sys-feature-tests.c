/**
 * @file solaris-sys-feature-tests.c
 * @brief Portability implementation for solaris-sys-feature-tests.c
 * (solaris-sys-feature-tests).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/* clang-format off */
#include "solaris-sys-feature-tests.h"
#include <stddef.h>
/* clang-format on */

/**
 * @brief Initializes and validates the feature tests polyfill.
 */
NO_DISCARD auto_win_msvc_error_t
solaris_sys_feature_tests_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_solaris_sys_feature_tests. */
typedef int make_iso_compilers_happy_tu_solaris_sys_feature_tests;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_27. */
typedef int make_iso_compilers_happy_mega_batch2_27;
