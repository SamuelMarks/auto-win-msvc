/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <features.h> */
/**
 * @file features.h
 * @brief Cross-platform <features.h> compatibility shim.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<features.h>`).
 */

/* clang-format off */
#if !defined(FEATURES_H_)
#if defined(__has_include_next)
#if __has_include_next(<features.h>)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#endif
#include_next <features.h>
#endif
#elif defined(__linux__) || defined(__GLIBC__) || defined(__EMSCRIPTEN__) ||   \
    defined(__CYGWIN__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <features.h>
#endif
#endif
#endif
/* clang-format on */

#ifndef FEATURES_H_
/** @brief Header guard for <features.h>. */
#define FEATURES_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* FEATURES_H_ */
