/**
 * @file solaris-sys-byteorder.c
 * @brief Portability implementation for solaris-sys-byteorder.c
 * (solaris-sys-byteorder).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/* clang-format off */
#include "solaris-sys-byteorder.h"
#include <stddef.h>
/* clang-format on */

/**
 * @brief Retrieves the current host byte order.
 */
NO_DISCARD auto_win_msvc_error_t
solaris_sys_byteorder_get_byte_order(int *out_byte_order) {
  if (out_byte_order == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
#if defined(BYTE_ORDER)
  *out_byte_order = BYTE_ORDER;
#elif defined(_BYTE_ORDER)
  *out_byte_order = _BYTE_ORDER;
#elif defined(__BYTE_ORDER)
  *out_byte_order = __BYTE_ORDER;
#else
  *out_byte_order = 1234;
#endif
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_solaris_sys_byteorder. */
typedef int make_iso_compilers_happy_tu_solaris_sys_byteorder;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_26. */
typedef int make_iso_compilers_happy_mega_batch2_26;
