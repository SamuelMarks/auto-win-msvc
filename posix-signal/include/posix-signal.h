/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-signal.h> */
/* posix-signal.h - Strict C89 Implementation */
#ifndef POSIX_SIGNAL_H
#define POSIX_SIGNAL_H

/**
 * @file posix-signal.h
 * @brief Strict C89 POSIX signal compatibility interface and types.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-signal.h>`).
 */

#if !defined(_WIN32) && !defined(_MSC_VER) && !defined(__APPLE__)
#ifndef _POSIX_C_SOURCE
/** @brief Macro _POSIX_C_SOURCE. */
#define _POSIX_C_SOURCE 200809L
#endif
#endif

/* clang-format off */
#include "auto-win-msvc-error.h"
#include <signal.h>
#include <stddef.h>
#if !defined(_WIN32) || defined(__MINGW32__) || defined(__WATCOMC__)
#include <sys/types.h>
#endif
#include "posix-signal-ext.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Retrieves information on posix-signal availability.
 * @param[out] out_available Pointer to integer receiving availability status
 * (1).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t posix_signal_get_info(int *out_available);

/**
 * @brief Initializes and validates the posix-signal module.
 * @param[out] out_status Pointer to an integer receiving the initialized
 * status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t posix_signal_init(int *out_status);

#if defined(_MSC_VER) && !defined(__clang__)
#define POSIX_SIGNAL_MSVC 1
#endif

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

#if (defined(POSIX_SIGNAL_MSVC) || defined(_WIN32) || defined(_MSC_VER) ||     \
     defined(__MSDOS__) || defined(__DOS__) || defined(__WATCOMC__)) &&        \
    !defined(AUTO_WIN_MSVC_NO_SIG_ATOMIC_MACRO) && !defined(__cplusplus)
#undef sig_atomic_t
/** @brief Widen sig_atomic_t to posix_sig_atomic_t so sizeof(sig_atomic_t) >=
 * sizeof(pid_t). */
#define sig_atomic_t posix_sig_atomic_t
#endif

#if defined(POSIX_SIGNAL_MSVC) || defined(_WIN32) || defined(__MSDOS__) ||     \
    defined(__WATCOMC__)

#ifndef _SIGSET_T_DEFINED
#define _SIGSET_T_DEFINED
#if !(defined(__MINGW32__) && !defined(_MSC_VER) && defined(_POSIX))
/** \brief Signal set bitmask type. */
typedef unsigned long sigset_t;
#endif
#endif

/* ABI_INCOMPATIBLE(CONSTANT_VALUE): Signal numbers follow Microsoft UCRT
 * <signal.h> (e.g. SIGABRT=22, SIGBREAK=21) with synthetic POSIX numbers for
 * non-UCRT signals, differing from Linux/BSD/Darwin signal numbers. */
#ifndef SIGHUP
/** \brief Hangup detected. */
#define SIGHUP 1
#endif
#ifndef SIGINT
/** \brief Interactive attention signal. */
#define SIGINT 2
#endif
#ifndef SIGQUIT
/** \brief Interactive termination signal. */
#define SIGQUIT 3
#endif
#ifndef SIGKILL
/** \brief Kill process signal. */
#define SIGKILL 9
#endif
#ifndef SIGUSR1
/** \brief User defined signal 1. */
#define SIGUSR1 10
#endif
#ifndef SIGUSR2
/** \brief User defined signal 2. */
#define SIGUSR2 12
#endif
#ifndef SIGPIPE
/** \brief Broken pipe signal. */
#define SIGPIPE 13
#endif
#ifndef SIGALRM
/** \brief Alarm clock signal. */
#define SIGALRM 14
#endif
#ifndef SIGBUS
/** \brief Bus error signal. */
#define SIGBUS 7
#endif
#ifndef SIGURG
/** \brief Urgent condition on socket. */
#define SIGURG 23
#endif
#ifndef SIGXCPU
/** \brief CPU time limit exceeded. */
#define SIGXCPU 24
#endif
#ifndef SIGXFSZ
/** \brief File size limit exceeded. */
#define SIGXFSZ 25
#endif
#ifndef SIGVTALRM
/** \brief Virtual timer expired. */
#define SIGVTALRM 26
#endif
#ifndef SIGPROF
/** \brief Profiling timer expired. */
#define SIGPROF 27
#endif
#ifndef SIGWINCH
/** \brief Window resize signal. */
#define SIGWINCH 28
#endif
#ifndef SIGIO
/** \brief I/O now possible. */
#define SIGIO 29
#endif
#ifndef SIGPOLL
/** \brief Pollable event. */
#define SIGPOLL 29
#endif
#ifndef SIGSYS
/** \brief Bad system call. */
#define SIGSYS 31
#endif

/** \brief Signal handler function pointer type. */
typedef void (*posix_sighandler_t)(int);
#ifndef _SIGHANDLER_T_DEFINED
#define _SIGHANDLER_T_DEFINED
typedef posix_sighandler_t sighandler_t;
typedef posix_sighandler_t __sighandler_t;
typedef posix_sighandler_t sig_t;
#endif

#if !defined(_PID_T_DEFINED) && !defined(_PID_T_) &&                           \
    (!defined(__MINGW32__) || defined(_MSC_VER)) && !defined(__WATCOMC__)
#define _PID_T_DEFINED
#define _PID_T_
/** \brief Process ID type. */
typedef int pid_t;
#endif

#if !defined(_UID_T_DEFINED) && !defined(__WATCOMC__)
#define _UID_T_DEFINED
/** \brief User ID type. */
typedef unsigned int uid_t;
#endif
#if !defined(_GID_T_DEFINED) && !defined(__WATCOMC__)
#define _GID_T_DEFINED
/** \brief Group ID type. */
typedef unsigned int gid_t;
#endif

#ifndef _SIGVAL_DEFINED
#define _SIGVAL_DEFINED
/** @brief Data passed with a signal notification. */
union sigval {
  /** @brief Integer signal value. */
  int sival_int;
  /** @brief Pointer signal value. */
  void *sival_ptr;
};
#endif

#ifndef _AWM_PTHREAD_ATTR_T_DEFINED
/** @brief Guard macro indicating pthread_attr_t is defined. */
#define _AWM_PTHREAD_ATTR_T_DEFINED 1
/** @brief POSIX thread creation attributes. */
typedef struct {
  void *ptr; /**< Pointer to internal attribute storage. */
} pthread_attr_t;
#endif

#ifndef SIGEV_NONE
/** @brief No asynchronous notification is delivered when the event occurs. */
#define SIGEV_NONE 0
#endif
#ifndef SIGEV_SIGNAL
/** @brief A queued signal with an application-defined value is generated. */
#define SIGEV_SIGNAL 1
#endif
#ifndef SIGEV_THREAD
/** @brief A notification function is called to perform notification. */
#define SIGEV_THREAD 2
#endif

#ifndef _SIGEVENT_DEFINED
/** @brief Guard macro indicating struct sigevent is defined. */
#define _SIGEVENT_DEFINED 1
/**
 * @brief Asynchronous event notification descriptor (POSIX.1-2017 <signal.h>).
 */
struct sigevent {
  /** @brief Notification mode (SIGEV_NONE, SIGEV_SIGNAL, SIGEV_THREAD). */
  int sigev_notify;
  /** @brief Signal number for SIGEV_SIGNAL. */
  int sigev_signo;
  /** @brief Application-defined signal value passed to handler or thread. */
  union sigval sigev_value;
  /** @brief Notification callback invoked for SIGEV_THREAD. */
  void (*sigev_notify_function)(union sigval);
  /** @brief Thread attributes pointer for SIGEV_THREAD. */
  pthread_attr_t *sigev_notify_attributes;
};
#endif

#ifndef _SIGINFO_T_DEFINED
#define _SIGINFO_T_DEFINED
/**
 * @brief Signal information structure.
 */
typedef struct {
  /** @brief Signal number. */
  int si_signo;
  /** @brief Signal code. */
  int si_code;
  /** @brief Errno value associated with this signal. */
  int si_errno;
  /** @brief Sending process ID. */
  pid_t si_pid;
  /** @brief Real user ID of sending process. */
  uid_t si_uid;
  /** @brief Address of faulting instruction. */
  void *si_addr;
  /** @brief Exit value or signal. */
  int si_status;
  /** @brief Band event for SIGPOLL. */
  long si_band;
  /** @brief Signal value. */
  union sigval si_value;
} siginfo_t;
#endif

#ifndef SA_SIGINFO
/** \brief Invoke signal-catching function with three arguments instead of one.
 */
#define SA_SIGINFO 0x00000004
#endif

/**
 * @brief Structure specifying a signal-handling action.
 */
struct sigaction {
  /** @brief Signal handling function pointer or SIG_DFL / SIG_IGN. */
  void (*sa_handler)(int);
  /** @brief Pointer to a 3-argument signal-handling action. */
  void (*sa_sigaction)(int, siginfo_t *, void *);
  /** @brief Additional set of signals to be blocked during handler execution.
   */
  sigset_t sa_mask;
  /** @brief Special flags affecting the signal behavior. */
  int sa_flags;
};

/**
 * @brief Initialize an empty signal set.
 * @param[out] set Pointer to the signal set to clear.
 * @return 0 on success, or -1 on error.
 */
int posix_signal_sigemptyset(sigset_t *set);

/**
 * @brief Initialize a full signal set containing all signals.
 * @param[out] set Pointer to the signal set to fill.
 * @return 0 on success, or -1 on error.
 */
int posix_signal_sigfillset(sigset_t *set);

/**
 * @brief Add a signal to a signal set.
 * @param[in,out] set Pointer to the signal set.
 * @param[in] signum Signal number to add.
 * @return 0 on success, or -1 on error.
 */
int posix_signal_sigaddset(sigset_t *set, int signum);

/**
 * @brief Examine and change a signal action.
 * @param[in] signum Signal number to modify.
 * @param[in] act New action to set, or NULL to query.
 * @param[out] oldact Pointer to receive previous action, or NULL.
 * @return 0 on success, or -1 on error.
 */
int posix_signal_sigaction(int signum, const struct sigaction *act,
                           struct sigaction *oldact);

/**
 * @brief Delete a signal from a signal set.
 * @param[in,out] set Pointer to the signal set.
 * @param[in] signum Signal number to remove.
 * @return 0 on success, or -1 on error.
 */
int posix_signal_sigdelset(sigset_t *set, int signum);

/**
 * @brief Test whether a signal is a member of a signal set.
 * @param[in] set Pointer to the signal set.
 * @param[in] signum Signal number to test.
 * @return 1 if member, 0 if not member, or -1 on error.
 */
int posix_signal_sigismember(const sigset_t *set, int signum);

/**
 * @brief Examine and change blocked signals.
 * @param[in] how Action to perform (SIG_BLOCK, SIG_UNBLOCK, SIG_SETMASK).
 * @param[in] set Signal set to apply, or NULL to query.
 * @param[out] oldset Pointer to receive previous mask, or NULL.
 * @return 0 on success, or -1 on error.
 */
int posix_signal_sigprocmask(int how, const sigset_t *set, sigset_t *oldset);

/**
 * @brief Examine pending signals.
 * @param[out] set Pointer to receive the set of pending signals.
 * @return 0 on success, or -1 on error.
 */
int posix_signal_sigpending(sigset_t *set);

/**
 * @brief Wait for a signal with a temporary mask.
 * @param[in] mask Temporary signal mask.
 * @return Always returns -1 with errno set to EINTR.
 */
int posix_signal_sigsuspend(const sigset_t *mask);

/**
 * @brief Send a signal to a process.
 * @param[in] pid Process ID of target process.
 * @param[in] sig Signal number to send.
 * @return 0 on success, or -1 on error.
 */
int posix_signal_kill(pid_t pid, int sig);

/**
 * @brief Send a signal to a process group.
 * @param[in] pgrp Process group ID of target process group.
 * @param[in] sig Signal number to send.
 * @return 0 on success, or -1 on error.
 */
int posix_signal_killpg(pid_t pgrp, int sig);

/**
 * @brief Sets the current signal mask.
 * @param[in] mask New signal mask.
 * @return Previous signal mask.
 */
int sigsetmask(int mask);

/**
 * @brief Adds signals to the current signal mask.
 * @param[in] mask Signal mask to add.
 * @return Previous signal mask.
 */
int sigblock(int mask);

/**
 * @brief Set a signal handling function.
 * @param[in] signum Signal number.
 * @param[in] handler Function pointer for signal handler.
 * @return Previous handler on success, or SIG_ERR on error.
 */
posix_sighandler_t posix_signal_signal(int signum, posix_sighandler_t handler);

#if defined(_MSC_VER) || defined(_WIN32)
/**
 * @brief Checks whether a signal is natively supported by the C runtime.
 * @param[in] signum Signal number to check.
 * @param[out] out_is_crt Pointer receiving 1 if native CRT signal, 0 otherwise.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t posix_signal_is_crt_signal(int signum,
                                                            int *out_is_crt);

/**
 * @brief Retrieves the current process ID.
 * @param[out] out_pid Pointer to pid_t receiving current PID.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t posix_signal_get_current_pid(pid_t *out_pid);

/**
 * @brief Simulates exception handling for posix-signal testing.
 * @param[in] code Exception code to simulate.
 * @param[out] out_result Pointer to receive the handler result.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t
posix_signal_simulate_exception(unsigned long code, long *out_result);

/**
 * @brief Simulates signal handling for posix-signal testing.
 * @param[in] signum Signal number to simulate.
 * @param[out] out_status Pointer to receive completion status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t posix_signal_simulate_signal(int signum,
                                                              int *out_status);

/**
 * @brief Resets all internal signal handler state.
 * @param[out] out_status Pointer to integer receiving status (1).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t posix_signal_reset(int *out_status);
#endif

#ifndef SIG_BLOCK
/** \brief Block signals. */
#define SIG_BLOCK 0
/** \brief Unblock signals. */
#define SIG_UNBLOCK 1
/** \brief Set mask of blocked signals. */
#define SIG_SETMASK 2
#endif

#if defined(_MSC_VER) || defined(__WATCOMC__)
/** @brief Portable C89 inline specifier for posix-signal wrappers. */
#define AWM_POSIX_SIGNAL_INLINE static __inline
#elif defined(__GNUC__) || defined(__clang__)
/** @brief Portable C89 inline specifier for posix-signal wrappers. */
#define AWM_POSIX_SIGNAL_INLINE static __inline__
#else
/** @brief Portable C89 inline specifier for posix-signal wrappers. */
#define AWM_POSIX_SIGNAL_INLINE static
#endif

#ifndef sigaction
/**
 * @brief Examine and change a signal action without clobbering struct
 * sigaction.
 * @param[in] sig Signal number to examine or modify.
 * @param[in] act New action to install, or NULL to query only.
 * @param[out] oact Pointer receiving previous action, or NULL.
 * @return 0 on success, or -1 on error with errno set.
 */
AWM_POSIX_SIGNAL_INLINE int sigaction(int sig, const struct sigaction *act,
                                      struct sigaction *oact) {
  return posix_signal_sigaction(sig, act, oact);
}
#endif

#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef sigemptyset
#define sigemptyset posix_signal_sigemptyset
#endif
#ifndef sigfillset
#define sigfillset posix_signal_sigfillset
#endif
#ifndef sigaddset
#define sigaddset posix_signal_sigaddset
#endif
#ifndef sigdelset
#define sigdelset posix_signal_sigdelset
#endif
#ifndef sigismember
#define sigismember posix_signal_sigismember
#endif
#ifndef sigprocmask
#define sigprocmask posix_signal_sigprocmask
#endif
#ifndef sigpending
#define sigpending posix_signal_sigpending
#endif
#ifndef sigsuspend
#define sigsuspend posix_signal_sigsuspend
#endif
#ifndef signal
#define signal posix_signal_signal
#endif
#ifndef kill
#define kill posix_signal_kill
#endif
#ifndef killpg
#define killpg posix_signal_killpg
#endif
#endif /* AUTO_WIN_MSVC_NO_FUNCTION_MACROS */

#elif defined(__EMSCRIPTEN__)

/**
 * @brief Temporarily replaces the signal mask and suspends until a signal.
 * @param[in] mask Pointer to the temporary signal mask.
 * @return Always -1 with errno set to EINVAL or EINTR on Emscripten.
 */
int sigsuspend(const sigset_t *mask);

#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SIGNAL_H */
