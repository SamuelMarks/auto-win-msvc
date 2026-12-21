/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <fnmatch.h>
 */
#ifndef POSIX_GLOB_FNMATCH_H
#if defined(__GNUC__)
#endif
/** @brief Macro POSIX_GLOB_FNMATCH_H. */
#define POSIX_GLOB_FNMATCH_H

/**
 * @file fnmatch.h
 * @brief POSIX fnmatch.h redirection header.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<fnmatch.h>`).
 */

/* clang-format off */
#if !defined(_WIN32)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <fnmatch.h>
#elif defined(__WATCOMC__)
#include <../h/fnmatch.h>
#else
#include <fnmatch.h>
#endif
#else
#include "posix-glob.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef FNM_LEADING_DIR
/** @brief Macro FNM_LEADING_DIR. */
#define FNM_LEADING_DIR 0x08
#endif
#ifndef FNM_CASEFOLD
/** @brief Macro FNM_CASEFOLD. */
#define FNM_CASEFOLD 0x10
#endif
#ifndef FNM_IGNORECASE
/** @brief Macro FNM_IGNORECASE. */
#define FNM_IGNORECASE FNM_CASEFOLD
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_GLOB_FNMATCH_H */
