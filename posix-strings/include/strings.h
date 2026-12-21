/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <strings.h>
 */
#ifndef POSIX_STRINGS_STRINGS_H
#define POSIX_STRINGS_STRINGS_H

/**
 * @file strings.h
 * @brief Compatibility header providing <strings.h> on Windows / MSVC.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<strings.h>`).
 */

#if defined(__GNUC__)
#endif

/* clang-format off */
#if !defined(_WIN32)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <strings.h>
#elif defined(__WATCOMC__)
#include <../h/strings.h>
#include "posix-strings.h"
#else
#include <strings.h>
#endif
#else
#if (defined(__GNUC__) || defined(__clang__)) && !defined(_MSC_VER)
#pragma GCC system_header
#include_next <strings.h>
#endif
#include "posix-strings.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_MSC_VER) || defined(_WIN32)
#ifndef strtok_r
/** @brief Thread-safe strtok_r mapping to strtok_s on Windows/MSVC. */
#define strtok_r strtok_s
#endif
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_STRINGS_STRINGS_H */
