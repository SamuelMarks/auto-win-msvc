/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <sys/shm.h> */
#ifndef POSIX_IPC_SYS_SHM_H
#define POSIX_IPC_SYS_SHM_H

/**
 * @file shm.h
 * @brief POSIX <sys/shm.h> System V shared memory header wrapper.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<sys/shm.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/shm.h>
#else
#include <sys/shm.h>
#endif
#else
#include "../posix-ipc.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_IPC_SYS_SHM_H */
