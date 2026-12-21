/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <linux-execinfo.h>
 */
#ifndef LINUX_EXECINFO_H
#define LINUX_EXECINFO_H

/**
 * @file linux-execinfo.h
 * @brief Polyfill for GNU <execinfo.h> backtrace utilities.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<linux-execinfo.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#include <stddef.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initializes and validates the linux-execinfo module.
 * @param[out] out_status Pointer to an integer receiving the initialized
 * status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t linux_execinfo_init(int *out_status);

/**
 * @brief Captures a stack backtrace.
 * @param[out] buffer Array of void pointers to receive addresses.
 * @param[in] size Maximum number of frames to capture.
 * @return Number of addresses returned in buffer, or 0 on error with errno set.
 */
int backtrace(void **buffer, int size);

/**
 * @brief Translates backtrace addresses into human-readable strings.
 * @param[in] buffer Array of backtrace addresses.
 * @param[in] size Number of addresses in buffer.
 * @return Array of string pointers allocated with malloc, or NULL on error.
 */
char **backtrace_symbols(void *const *buffer, int size);

/**
 * @brief Writes human-readable backtrace strings to a file descriptor.
 * @param[in] buffer Array of backtrace addresses.
 * @param[in] size Number of addresses in buffer.
 * @param[in] fd File descriptor to write to.
 */
void backtrace_symbols_fd(void *const *buffer, int size, int fd);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LINUX_EXECINFO_H */
