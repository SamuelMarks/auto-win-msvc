/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <sys/syscall.h> */
#ifndef LINUX_SYS_SYSCALL_SYS_SYSCALL_H
#define LINUX_SYS_SYSCALL_SYS_SYSCALL_H

/**
 * @file syscall.h
 * @brief Forwarding header to linux-sys-syscall.h for <sys/syscall.h>.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<sys/syscall.h>`).
 */

/* clang-format off */
#if defined(__linux__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/syscall.h>
#else
#include <sys/syscall.h>
#endif
#else
#include "../linux-sys-syscall.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LINUX_SYS_SYSCALL_SYS_SYSCALL_H */
