/**
 * @file linux-features.c
 * @brief Portability implementation for linux-features.c (linux-features).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/* clang-format off */
#include "linux-features.h"
#include <stddef.h>
/* clang-format on */

/**
 * @brief Initializes and validates the features polyfill.
 */
NO_DISCARD auto_win_msvc_error_t linux_features_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_linux_features. */
typedef int make_iso_compilers_happy_tu_linux_features;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_18. */
typedef int make_iso_compilers_happy_mega_batch2_18;
