/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <glob.h> */
#ifndef POSIX_GLOB_GLOB_H
#if defined(__GNUC__)
#endif
/** @brief Macro POSIX_GLOB_GLOB_H. */
#define POSIX_GLOB_GLOB_H

/**
 * @file glob.h
 * @brief POSIX glob.h redirection header.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<glob.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <glob.h>
#else
#include <glob.h>
#endif
#else
#include "posix-glob.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef GLOB_BRACE
/** @brief Macro GLOB_BRACE. */
#define GLOB_BRACE 0x0080
#endif
#ifndef GLOB_TILDE
/** @brief Macro GLOB_TILDE. */
#define GLOB_TILDE 0x0100
#endif
#ifndef GLOB_NOMAGIC
/** @brief Macro GLOB_NOMAGIC. */
#define GLOB_NOMAGIC 0x0800
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_GLOB_GLOB_H */
