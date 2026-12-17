/**
 * @file bsd-machine-endian.c
 * @brief Portability implementation for bsd-machine-endian.c
 * (bsd-machine-endian).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/* clang-format off */
#include "bsd-machine-endian.h"
#include <stddef.h>
/* clang-format on */

/**
 * @brief Retrieves the current host byte order.
 */
NO_DISCARD auto_win_msvc_error_t
bsd_machine_endian_get_byte_order(int *out_byte_order) {
  if (out_byte_order == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_byte_order = _BYTE_ORDER;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_bsd_machine_endian. */
typedef int make_iso_compilers_happy_tu_bsd_machine_endian;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_0. */
typedef int make_iso_compilers_happy_mega_batch2_0;
