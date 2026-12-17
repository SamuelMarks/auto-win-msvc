/**
 * @file posix-stdint.c
 * @brief Portability implementation for posix-stdint.c (posix-stdint).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
/* clang-format off */
#include "posix-stdint.h"
#include <stddef.h>
/* clang-format on */

/**
 * @brief Retrieves information on stdint polyfill availability.
 */
NO_DISCARD auto_win_msvc_error_t posix_stdint_get_info(int *out_available) {
  if (out_available == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_available = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_posix_stdint. */
typedef int make_iso_compilers_happy_tu_posix_stdint;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch3_18. */
typedef int make_iso_compilers_happy_mega_batch3_18;
