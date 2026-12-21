/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <getopt.h> */
/**
 * @file getopt.h
 * @brief Forwarding header to linux-getopt.h or system <getopt.h>.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<getopt.h>`).
 */

/* clang-format off */
#if defined(_MSC_VER) || defined(_WIN32) || defined(__WATCOMC__) ||            \
    defined(__MSDOS__) || defined(__DOS__)
#ifndef GETOPT_H_
#define GETOPT_H_
#include "linux-getopt.h"
#endif /* GETOPT_H_ */
#else
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <getopt.h>
#else
#include <getopt.h>
#endif
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */
