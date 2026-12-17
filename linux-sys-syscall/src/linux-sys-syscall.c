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
 * @brief Internal error-returning implementation for emulated syscalls.
 * @param[in] number System call number.
 * @param[out] out_result Output pointer receiving the result of syscall.
 * @return AUTO_WIN_MSVC_SUCCESS on success,
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if number < 0, or
 * AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED for unsupported syscalls.
 */
static NO_DISCARD auto_win_msvc_error_t syscall_win_impl(long number,
                                                         long *out_result) {
  if (number < 0) {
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

/**
 * @brief Invokes a system call by number.
 */
long syscall(long number, ...) {
  long result = -1L;
  auto_win_msvc_error_t rc;

  rc = syscall_win_impl(number, &result);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return -1L;
  }
  return result;
}
#endif

/**
 * @brief Initializes and validates the linux-sys-syscall module.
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
