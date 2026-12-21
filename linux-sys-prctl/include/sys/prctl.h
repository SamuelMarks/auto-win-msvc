/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <sys/prctl.h> */
#ifndef LINUX_SYS_PRCTL_SYS_PRCTL_H
#define LINUX_SYS_PRCTL_SYS_PRCTL_H

/**
 * @file prctl.h
 * @brief Forwarding header to linux-sys-prctl.h for <sys/prctl.h>.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<sys/prctl.h>`).
 */

/* clang-format off */
#if defined(__linux__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/prctl.h>
#else
#include <sys/prctl.h>
#endif
#else
#include "../linux-sys-prctl.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LINUX_SYS_PRCTL_SYS_PRCTL_H */
