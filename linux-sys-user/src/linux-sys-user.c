/**
 * @file linux-sys-user.c
 * @brief Portability implementation for linux-sys-user.c (linux-sys-user).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/* clang-format off */
#include "linux-sys-user.h"
#include <stddef.h>
/* clang-format on */

/**
 * @brief Initializes and validates the linux-sys-user module.
 * @param[out] out_status Pointer to an integer receiving the initialized
 * status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t linux_sys_user_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_linux_sys_user. */
typedef int make_iso_compilers_happy_tu_linux_sys_user;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_23. */
typedef int make_iso_compilers_happy_mega_batch2_23;
