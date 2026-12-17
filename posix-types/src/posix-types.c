#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
/**
 * @file posix-types.c
 * @brief Implementation of posix-types polyfill.
 */

/* clang-format off */
#include "posix-types.h"
#include <stddef.h>
/* clang-format on */

/**
 * @brief Retrieves information on posix-types availability.
 */
NO_DISCARD auto_win_msvc_error_t posix_types_get_info(int *out_available) {
  if (out_available == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_available = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_posix_types. */
typedef int make_iso_compilers_happy_tu_posix_types;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch3_24. */
typedef int make_iso_compilers_happy_mega_batch3_24;
