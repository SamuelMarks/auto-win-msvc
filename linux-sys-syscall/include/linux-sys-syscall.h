/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 |
 * <linux-sys-syscall.h> */
#ifndef LINUX_SYS_SYSCALL_H
#define LINUX_SYS_SYSCALL_H

/**
 * @file linux-sys-syscall.h
 * @brief Polyfill for Linux <sys/syscall.h> system call interface.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<linux-sys-syscall.h>`).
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

#if defined(_WIN32) && !defined(__CYGWIN__)

/* ABI_INCOMPATIBLE(CONSTANT_VALUE): SYS_gettid (178) uses Linux generic/ARM64
 * UAPI numbering rather than x86_64 __NR_gettid (186). */
/* ABI_INCOMPATIBLE(LLP64_WIDTH): syscall() uses 32-bit long on Win64 LLP64 vs
 * 64-bit register-width long on LP64 Linux. */
/** @brief System call number for gettid. */
#define SYS_gettid 178

/**
 * @brief Invokes a system call by number.
 * @param[in] number System call number.
 * @param[in] ... Additional arguments depending on system call.
 * @return System call result on success, or -1L on failure with errno set.
 */
long syscall(long number, ...);

#endif /* _WIN32 && !__CYGWIN__ */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LINUX_SYS_SYSCALL_H */
