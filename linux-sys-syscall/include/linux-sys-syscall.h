#ifndef LINUX_SYS_SYSCALL_H
#define LINUX_SYS_SYSCALL_H

/**
 * @file linux-sys-syscall.h
 * @brief Polyfill for Linux <sys/syscall.h> system call interface.
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#include <stddef.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initializes and validates the linux-sys-syscall module.
 * @param[out] out_status Pointer to an integer receiving the initialized
 * status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t linux_sys_syscall_init(int *out_status);

#if defined(_MSC_VER) && !defined(__clang__)

/** @brief System call number for gettid. */
#define SYS_gettid 178

/**
 * @brief Invokes a system call by number.
 * @param[in] number System call number.
 * @param[out] out_result Output pointer receiving the result of syscall.
 * @param[in] ... Additional arguments depending on system call.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t syscall(long number, long *out_result, ...);

#endif /* _MSC_VER && !__clang__ */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LINUX_SYS_SYSCALL_H */
