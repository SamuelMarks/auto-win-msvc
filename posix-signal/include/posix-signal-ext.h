/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-signal-ext.h> */
/* posix-signal-ext.h - Strict C89 Implementation */
#ifndef POSIX_SIGNAL_EXT_H
#define POSIX_SIGNAL_EXT_H

/**
 * @file posix-signal-ext.h
 * @brief Extended POSIX signal constants and definitions.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-signal-ext.h>`).
 */

/* clang-format off */
#include <signal.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(POSIX_SIGNAL_MSVC) || defined(_WIN32) || defined(_MSC_VER) ||      \
    defined(__MSDOS__) || defined(__WATCOMC__) || defined(__DOS__)

/** \brief Hangup detected on controlling terminal or death of controlling
 * process. */
#ifndef SIGHUP
#define SIGHUP 1
#endif

/** \brief Interrupt from keyboard. */
#ifndef SIGINT
#define SIGINT 2
#endif

/** \brief Quit from keyboard. */
#ifndef SIGQUIT
#define SIGQUIT 3
#endif

/** \brief Trace/breakpoint trap. */
#ifndef SIGTRAP
#define SIGTRAP 5
#endif

/** \brief User-defined signal 1. */
#ifndef SIGUSR1
#define SIGUSR1 10
#endif

/** \brief User-defined signal 2. */
#ifndef SIGUSR2
#define SIGUSR2 12
#endif

/** \brief Broken pipe: write to pipe with no readers. */
#ifndef SIGPIPE
#define SIGPIPE 13
#endif

/** \brief Timer signal from alarm. */
#ifndef SIGALRM
#define SIGALRM 14
#endif

/** \brief Termination signal. */
#ifndef SIGTERM
#define SIGTERM 15
#endif

/** \brief Child stopped or terminated. */
#ifndef SIGCHLD
#define SIGCHLD 17
#endif

/** \brief Continue execution, if stopped. */
#ifndef SIGCONT
#define SIGCONT 18
#endif

/** \brief Stop process (cannot be caught or ignored). */
#ifndef SIGSTOP
#define SIGSTOP 19
#endif

/** \brief Stop typed at terminal. */
#ifndef SIGTSTP
#define SIGTSTP 20
#endif

/** \brief Terminal input for background process. */
#ifndef SIGTTIN
#define SIGTTIN 21
#endif

/** \brief Terminal output for background process. */
#ifndef SIGTTOU
#define SIGTTOU 22
#endif

/** \brief Window resize signal. */
#ifndef SIGWINCH
#define SIGWINCH 28
#endif

/** \brief Do not generate SIGCHLD when children stop. */
#ifndef SA_NOCLDSTOP
#define SA_NOCLDSTOP 1
#endif

/** \brief Do not create zombie processes when child terminates. */
#ifndef SA_NOCLDWAIT
#define SA_NOCLDWAIT 2
#endif

/** \brief Invoke signal-catching function with three arguments instead of one.
 */
#ifndef SA_SIGINFO
#define SA_SIGINFO 4
#endif

/** \brief Call the signal handler on an alternate signal stack. */
#ifndef SA_ONSTACK
#define SA_ONSTACK 0x08000000
#endif

/** \brief Provide restartable behavior across signals. */
#ifndef SA_RESTART
#define SA_RESTART 0x10000000
#endif

/** \brief Do not prevent the signal from being received from within its
 * handler. */
#ifndef SA_NODEFER
#define SA_NODEFER 0x40000000
#endif

/** \brief Restore the signal action to default upon entry to handler. */
#ifndef SA_RESETHAND
#define SA_RESETHAND 0x80000000
#endif

/** \brief Number of POSIX signals (1..31 plus 0). */
#if !defined(NSIG) || (NSIG < 32)
#undef NSIG
#define NSIG 32
#endif

/** \brief Child has exited (siginfo_t si_code for SIGCHLD). */
#ifndef CLD_EXITED
#define CLD_EXITED 1
#endif

/** \brief Child was killed by a signal (siginfo_t si_code for SIGCHLD). */
#ifndef CLD_KILLED
#define CLD_KILLED 2
#endif

/** \brief Child terminated abnormally and dumped core. */
#ifndef CLD_DUMPED
#define CLD_DUMPED 3
#endif

/** \brief Traced child has trapped. */
#ifndef CLD_TRAPPED
#define CLD_TRAPPED 4
#endif

/** \brief Child has stopped. */
#ifndef CLD_STOPPED
#define CLD_STOPPED 5
#endif

/** \brief Stopped child has continued. */
#ifndef CLD_CONTINUED
#define CLD_CONTINUED 6
#endif

/** \brief Signal sent by kill, sigsend, or raise (siginfo_t si_code). */
#ifndef SI_USER
#define SI_USER 0
#endif

#endif /* defined(POSIX_SIGNAL_MSVC) || defined(_WIN32) || defined(_MSC_VER)   \
        */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SIGNAL_EXT_H */
