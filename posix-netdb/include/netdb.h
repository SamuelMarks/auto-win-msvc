/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <netdb.h>
 */
#ifndef POSIX_NETDB_NETDB_H
#if defined(__GNUC__) || defined(__clang__)
#endif
/** @brief Macro POSIX_NETDB_NETDB_H. */
#define POSIX_NETDB_NETDB_H

/**
 * @file netdb.h
 * @brief POSIX netdb.h redirection header.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<netdb.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <netdb.h>
#else
#include <netdb.h>
#endif
#else
#include "posix-netdb.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef EAI_SYSTEM
/** \brief System error returned in errno. */
#define EAI_SYSTEM 11
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_NETDB_NETDB_H */
