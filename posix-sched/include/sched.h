/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <sched.h>
 */
/* sched.h - Strict C89 Header */
#ifndef POSIX_SCHED_SCHED_H
#define POSIX_SCHED_SCHED_H

/**
 * @file sched.h
 * @brief Standard POSIX sched.h header wrapper for MSVC, Windows, and DOS.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<sched.h>`).
 */

/* clang-format off */
#if !defined(_WIN32)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sched.h>
#elif !defined(__WATCOMC__) && !defined(__MSDOS__) && !defined(__DOS__)
#include <sched.h>
#endif
#if defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)
#include "posix-sched.h"
#endif
#else
#if (defined(__MINGW32__) || defined(__MINGW64__)) &&                          \
    (defined(__GNUC__) || defined(__clang__))
#if defined(__has_include_next)
#if __has_include_next(<sched.h>)
#pragma GCC system_header
#include_next <sched.h>
#endif
#endif
#endif
#include "posix-sched.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SCHED_SCHED_H */
