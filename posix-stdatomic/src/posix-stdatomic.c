/**
 * @file posix-stdatomic.c
 * @brief Portability implementation for posix-stdatomic.c (posix-stdatomic).
 */
/* clang-format off */
#include "posix-stdatomic.h"
#include <stddef.h>
/* clang-format on */

/**
 * @brief Retrieves information on stdatomic polyfill availability.
 */
NO_DISCARD auto_win_msvc_error_t posix_stdatomic_get_info(int *out_available) {
  if (out_available == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_available = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_posix_stdatomic. */
typedef int make_iso_compilers_happy_tu_posix_stdatomic;
