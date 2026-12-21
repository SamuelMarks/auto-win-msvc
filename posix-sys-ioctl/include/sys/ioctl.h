/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <sys/ioctl.h> */
#ifndef POSIX_SYS_IOCTL_SYS_IOCTL_H
#if defined(__GNUC__)
#endif
#define POSIX_SYS_IOCTL_SYS_IOCTL_H

/**
 * @file ioctl.h
 * @brief POSIX sys/ioctl.h redirection header.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<sys/ioctl.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/ioctl.h>
#else
#include <sys/ioctl.h>
#endif
#include "posix-sys-ioctl.h"
#else
#include "posix-sys-ioctl.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SYS_IOCTL_SYS_IOCTL_H */
