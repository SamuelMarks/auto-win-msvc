/**
 * @file linux-sys-bitops.c
 * @brief Portability implementation for linux-sys-bitops.c (linux-sys-bitops).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/* clang-format off */
#include "linux-sys-bitops.h"
#include <stddef.h>
/* clang-format on */

/**
 * @brief Initializes and validates the bitops module.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if out_status is NULL.
 */
NO_DISCARD auto_win_msvc_error_t linux_sys_bitops_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_linux_sys_bitops. */
typedef int make_iso_compilers_happy_tu_linux_sys_bitops;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_20. */
typedef int make_iso_compilers_happy_mega_batch2_20;
