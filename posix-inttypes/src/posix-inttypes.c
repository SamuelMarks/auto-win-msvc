/**
 * @file posix-inttypes.c
 * @brief Portability implementation for posix-inttypes.c (posix-inttypes).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
/* clang-format off */
#include "posix-inttypes.h"
#include <stddef.h>
/* clang-format on */

/**
 * @brief Retrieves information on inttypes polyfill availability.
 */
NO_DISCARD auto_win_msvc_error_t posix_inttypes_get_info(int *out_available) {
  if (out_available == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_available = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_posix_inttypes. */
typedef int make_iso_compilers_happy_tu_posix_inttypes;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch3_3. */
typedef int make_iso_compilers_happy_mega_batch3_3;
