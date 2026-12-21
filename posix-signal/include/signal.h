/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <signal.h>
 */
/* signal.h - Strict C89 Header */
#ifndef POSIX_SIGNAL_SIGNAL_H
#define POSIX_SIGNAL_SIGNAL_H

/**
 * @file signal.h
 * @brief Standard POSIX signal.h header wrapper for MSVC, Windows, and DOS.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<signal.h>`).
 */

/* clang-format off */
#if defined(AUTO_WIN_MSVC_TARGET_CONSTANTS_ONLY) &&                            \
    (AUTO_WIN_MSVC_TARGET_CONSTANTS_ONLY != 0)
/* Cross-compiled host generator mode (e.g. dash mksignames): pre-include host
 * <stdlib.h> so a later #include <stdlib.h> cannot re-pull host <sys/signal.h>
 * and overwrite target Windows SIG* / NSIG constants, without calling
 * #include_next <signal.h>.
 */
#include <stdlib.h>
#elif !defined(_WIN32)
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
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if !(defined(AUTO_WIN_MSVC_TARGET_CONSTANTS_ONLY) &&                          \
      (AUTO_WIN_MSVC_TARGET_CONSTANTS_ONLY != 0))
#ifndef sigisemptyset
/** @brief Safely indexes 32-bit/int word idx within sigset_t without OOB read.
 */
#define AWM_SIGSET_WORD(set, idx)                                              \
  (((const unsigned int *)(const void *)(set))                                 \
       [(sizeof(*(set)) / sizeof(unsigned int) > (idx)) ? (idx) : 0U])
/** @brief Tests whether a signal set bitmask is empty across all signals. */
#define sigisemptyset(set)                                                     \
  (AWM_SIGSET_WORD((set), 0U) == 0U && AWM_SIGSET_WORD((set), 1U) == 0U &&     \
   AWM_SIGSET_WORD((set), 2U) == 0U && AWM_SIGSET_WORD((set), 3U) == 0U)
#endif
#endif

#if defined(AUTO_WIN_MSVC_TARGET_CONSTANTS_ONLY) &&                            \
    (AUTO_WIN_MSVC_TARGET_CONSTANTS_ONLY != 0)

/* Clear non-Windows host-only signal macros that may have entered via
 * <stdlib.h> -> <sys/wait.h> on BSD/macOS/Linux/Solaris/AIX hosts.
 */
#undef SIGEMT
#undef SIGINFO
#undef SIGLOST
#undef SIGPWR
#undef SIGSTKFLT
#undef SIGUNUSED
#undef SIGCLD
#undef SIGRTMIN
#undef SIGRTMAX
#undef SIGTHR
#undef SIGLWP
#undef SIGWAITING
#undef SIGFREEZE
#undef SIGTHAW
#undef SIGCANCEL
#undef SIGXRES
#undef SIGDANGER
#undef SIGMIGRATE
#undef SIGPRE
#undef SIGVIRT
#undef SIGALRM1
#undef SIGKAP
#undef SIGGRANT
#undef SIGRETRACT
#undef SIGSOUND
#undef SIGSAK

#undef SIGHUP
/** @brief Target Windows POSIX hangup signal number. */
#define SIGHUP 1
#undef SIGINT
/** @brief Target Windows CRT interrupt signal number. */
#define SIGINT 2
#undef SIGQUIT
/** @brief Target Windows POSIX quit signal number. */
#define SIGQUIT 3
#undef SIGILL
/** @brief Target Windows CRT illegal instruction signal number. */
#define SIGILL 4
#undef SIGTRAP
/** @brief Target Windows POSIX trace/breakpoint trap signal number. */
#define SIGTRAP 5
#undef SIGABRT_COMPAT
/** @brief Target Windows CRT legacy abort alias signal number. */
#define SIGABRT_COMPAT 6
#undef SIGBUS
/** @brief Target Windows POSIX bus error signal number. */
#define SIGBUS 7
#undef SIGFPE
/** @brief Target Windows CRT floating-point exception signal number. */
#define SIGFPE 8
#undef SIGKILL
/** @brief Target Windows POSIX kill signal number. */
#define SIGKILL 9
#undef SIGUSR1
/** @brief Target Windows POSIX user-defined signal 1. */
#define SIGUSR1 10
#undef SIGSEGV
/** @brief Target Windows CRT segmentation violation signal number. */
#define SIGSEGV 11
#undef SIGUSR2
/** @brief Target Windows POSIX user-defined signal 2. */
#define SIGUSR2 12
#undef SIGPIPE
/** @brief Target Windows POSIX broken pipe signal number. */
#define SIGPIPE 13
#undef SIGALRM
/** @brief Target Windows POSIX alarm clock signal number. */
#define SIGALRM 14
#undef SIGTERM
/** @brief Target Windows CRT termination signal number. */
#define SIGTERM 15
#undef SIGCHLD
/** @brief Target Windows POSIX child status signal number. */
#define SIGCHLD 17
#undef SIGCONT
/** @brief Target Windows POSIX continue signal number. */
#define SIGCONT 18
#undef SIGSTOP
/** @brief Target Windows POSIX stop signal number. */
#define SIGSTOP 19
#undef SIGTSTP
/** @brief Target Windows POSIX terminal stop signal number. */
#define SIGTSTP 20
#undef SIGBREAK
/** @brief Target Windows CRT Ctrl-Break signal number. */
#define SIGBREAK 21
#undef SIGTTIN
/** @brief Target Windows POSIX background terminal read signal number. */
#define SIGTTIN 21
#undef SIGABRT
/** @brief Target Windows CRT abnormal termination signal number. */
#define SIGABRT 22
#undef SIGIOT
/** @brief Target Windows IOT trap alias for SIGABRT. */
#define SIGIOT SIGABRT
#undef SIGTTOU
/** @brief Target Windows POSIX background terminal write signal number. */
#define SIGTTOU 22
#undef SIGURG
/** @brief Target Windows POSIX urgent socket condition signal number. */
#define SIGURG 23
#undef SIGXCPU
/** @brief Target Windows POSIX CPU limit exceeded signal number. */
#define SIGXCPU 24
#undef SIGXFSZ
/** @brief Target Windows POSIX file size limit exceeded signal number. */
#define SIGXFSZ 25
#undef SIGVTALRM
/** @brief Target Windows POSIX virtual timer signal number. */
#define SIGVTALRM 26
#undef SIGPROF
/** @brief Target Windows POSIX profiling timer signal number. */
#define SIGPROF 27
#undef SIGWINCH
/** @brief Target Windows POSIX window resize signal number. */
#define SIGWINCH 28
#undef SIGIO
/** @brief Target Windows POSIX asynchronous I/O signal number. */
#define SIGIO 29
#undef SIGPOLL
/** @brief Target Windows POSIX pollable event signal number. */
#define SIGPOLL 29
#undef SIGSYS
/** @brief Target Windows POSIX bad system call signal number. */
#define SIGSYS 31
#undef NSIG
/** @brief Target Windows signal table bound (signals 1..31 plus 0). */
#define NSIG 32

#ifndef SIG_DFL
/** @brief Default signal action constant. */
#define SIG_DFL ((void (*)(int))0)
#endif
#ifndef SIG_IGN
/** @brief Ignore signal action constant. */
#define SIG_IGN ((void (*)(int))1)
#endif
#ifndef SIG_ERR
/** @brief Error return signal action constant. */
#define SIG_ERR ((void (*)(int)) - 1)
#endif

#endif /* AUTO_WIN_MSVC_TARGET_CONSTANTS_ONLY */

#ifndef POSIX_SIG_ATOMIC_T_DEFINED
/** @brief Macro POSIX_SIG_ATOMIC_T_DEFINED. */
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
