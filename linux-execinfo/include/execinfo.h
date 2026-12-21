/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <execinfo.h> */
#ifndef LINUX_EXECINFO_EXECINFO_H
#define LINUX_EXECINFO_EXECINFO_H

/**
 * @file execinfo.h
 * @brief Forwarding header to linux-execinfo.h for <execinfo.h>.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<execinfo.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(_MSC_VER) && !defined(__WATCOMC__) &&         \
    !defined(__MSDOS__) && !defined(__DOS__) && !defined(__CYGWIN__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <execinfo.h>
#else
#include <execinfo.h>
#endif
#else
#include "linux-execinfo.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LINUX_EXECINFO_EXECINFO_H */
