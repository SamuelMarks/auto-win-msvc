/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <spawn.h>
 */
#ifndef POSIX_SPAWN_SPAWN_H
#if defined(__GNUC__)
#endif
#define POSIX_SPAWN_SPAWN_H

/**
 * @file spawn.h
 * @brief POSIX spawn.h redirection header.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<spawn.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <spawn.h>
#else
#include <spawn.h>
#endif
#else
#include "posix-spawn.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SPAWN_SPAWN_H */
