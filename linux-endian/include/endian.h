/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <endian.h> */
/**
 * @file endian.h
 * @brief Forwarding header to linux-endian.h.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<endian.h>`).
 */

/* clang-format off */
#if !defined(ENDIAN_H)
#if defined(__has_include_next)
#if __has_include_next(<endian.h>)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#endif
#include_next <endian.h>
#endif
#elif (defined(__linux__) || defined(__CYGWIN__) || defined(__GLIBC__) ||      \
       defined(__EMSCRIPTEN__) || defined(__OpenBSD__)) &&                     \
    (defined(__GNUC__) || defined(__clang__))
#pragma GCC system_header
#include_next <endian.h>
#endif
#endif

#ifndef ENDIAN_H
/** @brief Header guard for <endian.h>. */
#define ENDIAN_H

#include "linux-endian.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* ENDIAN_H */
