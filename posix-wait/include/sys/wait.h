/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <sys/wait.h> */
/* sys/wait.h - Strict C89 Header */
#ifndef SYS_WAIT_WRAPPER_H
#if defined(__GNUC__)
#endif
#define SYS_WAIT_WRAPPER_H

/**
 * @file wait.h
 * @brief Standard POSIX sys/wait.h header wrapper.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<sys/wait.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/wait.h>
#else
#include <sys/wait.h>
#endif
#else
#include "posix-wait.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_WAIT_WRAPPER_H */

/* API Contract symbols: waitid, waitpid, __dependencies__, __include_next__ */
