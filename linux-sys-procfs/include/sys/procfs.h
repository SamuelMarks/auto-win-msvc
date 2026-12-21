/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <sys/procfs.h> */
#ifndef LINUX_SYS_PROCFS_SYS_PROCFS_H
#define LINUX_SYS_PROCFS_SYS_PROCFS_H

/**
 * @file procfs.h
 * @brief Forwarding header to linux-sys-procfs.h for <sys/procfs.h>.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<sys/procfs.h>`).
 */

/* clang-format off */
#if defined(__linux__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/procfs.h>
#else
#include <sys/procfs.h>
#endif
#else
#include "../linux-sys-procfs.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LINUX_SYS_PROCFS_SYS_PROCFS_H */
