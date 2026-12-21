/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 |
 * <linux-sys-prctl.h> */
#ifndef LINUX_SYS_PRCTL_H
#define LINUX_SYS_PRCTL_H

/**
 * @file linux-sys-prctl.h
 * @brief Polyfill for Linux <sys/prctl.h> process control operations.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<linux-sys-prctl.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#include <stddef.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initializes and validates the linux-sys-prctl module.
 * @param[out] out_status Pointer to an integer receiving the initialized
 * status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t linux_sys_prctl_init(int *out_status);

/** @brief Option to set the name of the calling thread. */
#define PR_SET_NAME 15

/** @brief Option to receive a signal when the parent process dies. */
#define PR_SET_PDEATHSIG 1

/** @brief Option to get the current parent death signal. */
#define PR_GET_PDEATHSIG 2

#if defined(_WIN32) || defined(_MSC_VER)

/**
 * @brief Implements process control operations.
 *
 * Currently supports PR_SET_NAME to set the calling thread's name,
 * PR_SET_PDEATHSIG to terminate the child when the parent dies,
 * and PR_GET_PDEATHSIG to retrieve the parent death signal.
 *
 * @param[in] option The operation to perform.
 * @param[in] ... Variable arguments based on the option.
 * @return 0 on success, or -1 on failure with errno set.
 */
int prctl(int option, ...);

#endif /* _WIN32 || _MSC_VER */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LINUX_SYS_PRCTL_H */
