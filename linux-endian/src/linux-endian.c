/**
 * @file linux-endian.c
 * @brief Portability implementation for linux-endian.c (linux-endian).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/* clang-format off */
#include "linux-endian.h"
#include <stddef.h>
/* clang-format on */

/**
 * @brief Retrieves the current host byte order.
 */
NO_DISCARD auto_win_msvc_error_t
linux_endian_get_byte_order(int *out_byte_order) {
  if (out_byte_order == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_byte_order = BYTE_ORDER;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_linux_endian. */
typedef int make_iso_compilers_happy_tu_linux_endian;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_14. */
typedef int make_iso_compilers_happy_mega_batch2_14;
