/**
 * @file linux-sys-syscall.c
 * @brief Portability implementation for linux-sys-syscall.c
 * (linux-sys-syscall).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/* clang-format off */
#include "linux-sys-syscall.h"
#include <errno.h>
#include <stdarg.h>
#include <stddef.h>
/* clang-format on */

#ifndef ENOSYS
/** @brief Macro ENOSYS. */
#define ENOSYS 38
#endif

#if defined(_MSC_VER) && !defined(__clang__)
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

/**
 * @brief Invokes a system call by number.
 * @param[in] number System call number.
 * @param[out] out_result Output pointer receiving the result of syscall.
 * @param[in] ... Additional arguments depending on system call.
 * @return AUTO_WIN_MSVC_SUCCESS on success,
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if out_result is NULL, or
 * AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED for unsupported syscalls.
 */
NO_DISCARD auto_win_msvc_error_t syscall(long number, long *out_result, ...) {
  if (out_result == NULL) {
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  if (number == SYS_gettid) {
    *out_result = (long)GetCurrentThreadId();
    return AUTO_WIN_MSVC_SUCCESS;
  }
  errno = ENOSYS;
  return AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED;
}
#endif

/**
 * @brief Initializes and validates the linux-sys-syscall module.
 * @param[out] out_status Pointer to an integer receiving the initialized
 * status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t linux_sys_syscall_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_linux_sys_syscall. */
typedef int make_iso_compilers_happy_tu_linux_sys_syscall;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_22. */
typedef int make_iso_compilers_happy_mega_batch2_22;
