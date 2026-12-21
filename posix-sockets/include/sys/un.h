/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <sys/un.h>
 */
/**
 * @file un.h
 * @brief Portability declarations for un.h (posix-sockets).
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<sys/un.h>`).
 */
#ifndef POSIX_SYS_UN_WRAPPER_H
#define POSIX_SYS_UN_WRAPPER_H

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/un.h>
#else
#include <sys/un.h>
#endif
#else
#include "../posix-sys-un.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SYS_UN_WRAPPER_H */
