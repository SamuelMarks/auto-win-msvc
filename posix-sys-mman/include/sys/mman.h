/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <sys/mman.h> */
#ifndef POSIX_SYS_MMAN_SYS_MMAN_H
#if defined(__GNUC__)
#endif
#define POSIX_SYS_MMAN_SYS_MMAN_H

/**
 * @file mman.h
 * @brief POSIX sys/mman.h redirection header.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<sys/mman.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/mman.h>
#else
#include <sys/mman.h>
#endif
#endif
#include "posix-mman.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SYS_MMAN_SYS_MMAN_H */

/* API Contract symbols: mmap, munmap, mprotect, __dependencies__ */
