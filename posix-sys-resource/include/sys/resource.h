/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <sys/resource.h> */
#ifndef POSIX_SYS_RESOURCE_SYS_RESOURCE_H
#if defined(__GNUC__)
#endif
#define POSIX_SYS_RESOURCE_SYS_RESOURCE_H

/**
 * @file resource.h
 * @brief POSIX sys/resource.h redirection header.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<sys/resource.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/resource.h>
#else
#include <sys/resource.h>
#endif
#else
#include "../posix-sys-resource.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SYS_RESOURCE_SYS_RESOURCE_H */
