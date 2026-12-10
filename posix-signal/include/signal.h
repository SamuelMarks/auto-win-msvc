/* signal.h - Strict C89 Header */
#ifndef POSIX_SIGNAL_SIGNAL_H
#define POSIX_SIGNAL_SIGNAL_H

/**
 * @file signal.h
 * @brief Standard POSIX signal.h header wrapper for MSVC, Windows, and DOS.
 */

/* clang-format off */
#if !defined(_WIN32)
#if defined(__WATCOMC__)
#include <../h/signal.h>
#include "posix-signal.h"
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <signal.h>
#if defined(__MSDOS__) || defined(__DOS__) || defined(__EMSCRIPTEN__)
#include "posix-signal.h"
#endif
#else
#include <signal.h>
#endif
#ifndef sigisemptyset
/** @brief Tests whether a signal set bitmask is empty. */
#define sigisemptyset(set) (*(const unsigned long *)(set) == 0)
#endif
#else
#if defined(_MSC_VER) && _MSC_VER >= 1900
#include <../ucrt/signal.h>
#elif defined(_MSC_VER)
#include <../include/signal.h>
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <signal.h>
#else
#include <signal.h>
#endif
#include "posix-signal.h"
#ifndef sigisemptyset
/** @brief Tests whether a signal set bitmask is empty. */
#define sigisemptyset(set) (*(const sigset_t *)(set) == 0)
#endif
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef POSIX_SIG_ATOMIC_T_DEFINED
#define POSIX_SIG_ATOMIC_T_DEFINED 1
#if defined(_WIN64)
/** @brief Width-safe atomic signal integer type (>= sizeof(pid_t) on 64-bit
 * Windows). */
typedef __int64 posix_sig_atomic_t;
#elif defined(_WIN32) || defined(_MSC_VER) || defined(__WATCOMC__) ||          \
    defined(__MSDOS__) || defined(__DOS__)
/** @brief Width-safe atomic signal integer type (>= sizeof(pid_t) on 32-bit
 * Windows and DOS). */
typedef long posix_sig_atomic_t;
#else
/** @brief Width-safe atomic signal integer type (>= sizeof(pid_t) on POSIX). */
typedef long posix_sig_atomic_t;
#endif
#endif

#if (defined(_WIN32) || defined(_MSC_VER) || defined(__MSDOS__) ||             \
     defined(__DOS__) || defined(__WATCOMC__)) &&                              \
    !defined(AUTO_WIN_MSVC_NO_SIG_ATOMIC_MACRO) && !defined(__cplusplus)
#undef sig_atomic_t
/** @brief Widen sig_atomic_t to posix_sig_atomic_t so sizeof(sig_atomic_t) >=
 * sizeof(pid_t). */
#define sig_atomic_t posix_sig_atomic_t
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SIGNAL_SIGNAL_H */
