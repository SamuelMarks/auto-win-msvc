/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-wait.h> */
#ifndef POSIX_WAIT_H
#define POSIX_WAIT_H

/**
 * @file posix-wait.h
 * @brief POSIX sys/wait.h implementation and compatibility layer.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-wait.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#include <stddef.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
#if defined(_WIN32) || defined(_MSC_VER)
#include <process.h>
#elif defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)
#include <sys/types.h>
#endif
#if !defined(_WIN32) && !defined(__MSDOS__) && !defined(__DOS__) &&             \
    !defined(__WATCOMC__)
#ifndef _POSIX_C_SOURCE
/** @brief Macro _POSIX_C_SOURCE. */
#define _POSIX_C_SOURCE 200809L
#endif
#ifndef _DEFAULT_SOURCE
/** @brief Macro _DEFAULT_SOURCE. */
#define _DEFAULT_SOURCE 1
#endif
#ifndef _DARWIN_C_SOURCE
/** @brief Macro _DARWIN_C_SOURCE. */
#define _DARWIN_C_SOURCE 1
#endif
#include <signal.h>
#include <sys/resource.h>
#include <sys/types.h>
#include <sys/wait.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Retrieves information on posix-wait polyfill availability.
 * @param[out] out_available Pointer to integer receiving availability status
 * (1).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t posix_wait_get_info(int *out_available);

#if defined(_WIN32) || defined(__MSDOS__) || defined(__DOS__) ||               \
    defined(__WATCOMC__)

/**
 * @brief PID type definition for Windows.
 */
#if !defined(_PID_T_DEFINED) && !defined(_PID_T_) &&                           \
    (!defined(__MINGW32__) || defined(_MSC_VER)) && !defined(__WATCOMC__)
#define _PID_T_DEFINED
#define _PID_T_
typedef int pid_t;
#endif

/**
 * @brief ID type definition for Windows.
 */
#if !defined(_ID_T_DEFINED) && !defined(__WATCOMC__)
#define _ID_T_DEFINED
typedef int id_t;
#endif

/**
 * @brief ID type enumeration.
 */
#if !defined(_IDTYPE_T_DEFINED) && !defined(_IDTYPE_T_DECLARED)
#define _IDTYPE_T_DEFINED
#define _IDTYPE_T_DECLARED
typedef enum { P_ALL, P_PID, P_PGID } idtype_t;
#define P_ALL P_ALL
#define P_PID P_PID
#define P_PGID P_PGID
#endif

#if !defined(_UID_T_DEFINED) && !defined(__WATCOMC__)
#define _UID_T_DEFINED
/** @brief User ID type. */
typedef unsigned int uid_t;
#endif
#if !defined(_GID_T_DEFINED) && !defined(__WATCOMC__)
#define _GID_T_DEFINED
/** @brief Group ID type. */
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

/**
 * @brief Signal info structure for waitid and SA_SIGINFO.
 */
#ifndef _SIGINFO_T_DEFINED
#define _SIGINFO_T_DEFINED
typedef struct {
  int si_signo;          /**< Signal number */
  int si_code;           /**< Signal code */
  int si_errno;          /**< Errno value associated with this signal */
  pid_t si_pid;          /**< Sending process ID */
  uid_t si_uid;          /**< Real user ID of sending process */
  void *si_addr;         /**< Address of faulting instruction */
  int si_status;         /**< Exit value or signal */
  long si_band;          /**< Band event for SIGPOLL */
  union sigval si_value; /**< Signal value */
} siginfo_t;
#endif

/* Macros for waitpid */
#define WNOHANG 1
#define WUNTRACED 2
#define WCONTINUED 8

/* Macros for waitid */
#ifndef WEXITED
#define WEXITED 4
#endif
#ifndef WSTOPPED
#define WSTOPPED 2
#endif
#ifndef WNOWAIT
#define WNOWAIT 0x01000000
#endif

/* SIGCHLD si_code constants */
#ifndef CLD_EXITED
/** @brief Child has exited. */
#define CLD_EXITED 1
#endif
#ifndef CLD_KILLED
/** @brief Child was killed. */
#define CLD_KILLED 2
#endif
#ifndef CLD_DUMPED
/** @brief Child terminated abnormally and dumped core. */
#define CLD_DUMPED 3
#endif
#ifndef CLD_TRAPPED
/** @brief Traced child has trapped. */
#define CLD_TRAPPED 4
#endif
#ifndef CLD_STOPPED
/** @brief Child has stopped. */
#define CLD_STOPPED 5
#endif
#ifndef CLD_CONTINUED
/** @brief Stopped child has continued. */
#define CLD_CONTINUED 6
#endif

/* POSIX wait status macros */
#define WIFEXITED(status) (((status) & 0x7F) == 0)
#define WEXITSTATUS(status) (((status) & 0xFF00) >> 8)
#define WIFSIGNALED(status)                                                    \
  (((status) & 0x7F) != 0 && ((status) & 0x7F) != 0x7F)
#define WTERMSIG(status) ((status) & 0x7F)
#define WIFSTOPPED(status) (((status) & 0xFF) == 0x7F)
#define WSTOPSIG(status) (((status) & 0xFF00) >> 8)
#define WCOREDUMP(status) ((status) & 0x80)

/**
 * @brief Waits for a child process to terminate.
 *
 * @param stat_loc Pointer to an integer where status information is stored.
 * @return The process ID of the terminated child, or -1 on error.
 */
pid_t wait(int *stat_loc);

/**
 * @brief Waits for a specific process or process group to terminate.
 *
 * @param pid The process ID or process group ID to wait for.
 * @param stat_loc Pointer to an integer where status information is stored.
 * @param options Options modifying wait behavior.
 * @return The process ID of the terminated child, 0 if WNOHANG and child
 * running, or -1 on error.
 */
pid_t waitpid(pid_t pid, int *stat_loc, int options);

struct rusage;

/**
 * @brief Waits for any child process to terminate and retrieves resource usage.
 *
 * @param stat_loc Pointer to an integer where status information is stored.
 * @param options Options modifying wait behavior.
 * @param rusage Pointer to a struct rusage to store resource usage information.
 * @return The process ID of the terminated child, 0 if WNOHANG and child
 * running, or -1 on error.
 */
pid_t wait3(int *stat_loc, int options, struct rusage *rusage);

/**
 * @brief Waits for a specific child process and retrieves resource usage.
 *
 * @param pid The process ID or process group ID to wait for.
 * @param stat_loc Pointer to an integer where status information is stored.
 * @param options Options modifying wait behavior.
 * @param rusage Pointer to a struct rusage to store resource usage information.
 * @return The process ID of the terminated child, 0 if WNOHANG and child
 * running, or -1 on error.
 */
pid_t wait4(pid_t pid, int *stat_loc, int options, struct rusage *rusage);

/**
 * @brief Waits for a child process to change state.
 *
 * @param idtype The type of ID (P_ALL, P_PID, P_PGID).
 * @param id The ID to wait for.
 * @param infop Pointer to a siginfo_t structure where status information is
 * stored.
 * @param options Options modifying wait behavior.
 * @return 0 on success, or -1 on error.
 */
int waitid(idtype_t idtype, id_t id, siginfo_t *infop, int options);

/**
 * @brief Sends a signal to a process using OpenProcess and TerminateProcess.
 *
 * @param pid Process ID.
 * @param sig Signal number to send.
 * @return 0 on success, or -1 on failure with errno set.
 */
int posix_wait_kill(pid_t pid, int sig);

#ifndef _KILL_DECLARED
#define _KILL_DECLARED
#ifndef kill
#define kill posix_wait_kill
#endif
#endif

#else /* !defined(_WIN32) && !defined(__MSDOS__) && !defined(__WATCOMC__) */

#ifdef __CYGWIN__
#ifndef _IDTYPE_T_DECLARED
#define _IDTYPE_T_DECLARED
typedef enum { P_ALL, P_PID, P_PGID } idtype_t;
#endif
#ifndef WEXITED
#define WEXITED 4
#endif
#ifndef WSTOPPED
#define WSTOPPED 2
#endif
#ifndef WNOWAIT
#define WNOWAIT 0x01000000
#endif

/* SIGCHLD si_code constants */
#ifndef CLD_EXITED
/** @brief Child has exited. */
#define CLD_EXITED 1
#endif
#ifndef CLD_KILLED
/** @brief Child was killed. */
#define CLD_KILLED 2
#endif
#ifndef CLD_DUMPED
/** @brief Child terminated abnormally and dumped core. */
#define CLD_DUMPED 3
#endif
#ifndef CLD_TRAPPED
/** @brief Traced child has trapped. */
#define CLD_TRAPPED 4
#endif
#ifndef CLD_STOPPED
/** @brief Child has stopped. */
#define CLD_STOPPED 5
#endif
#ifndef CLD_CONTINUED
/** @brief Stopped child has continued. */
#define CLD_CONTINUED 6
#endif
int waitid(idtype_t idtype, id_t id, siginfo_t *infop, int options);
#endif

/**
 * @brief Sends a signal to a process using native kill.
 * @param pid Process ID.
 * @param sig Signal number.
 * @return 0 on success, or -1 on failure.
 */
int posix_wait_kill(pid_t pid, int sig);

#endif /* defined(_WIN32) || defined(__MSDOS__) || defined(__WATCOMC__) */

struct rusage;

/**
 * @brief Portable wait4 wrapper across Windows, DOS, and POSIX platforms.
 * @param pid The process ID or process group ID to wait for.
 * @param stat_loc Pointer to an integer where status information is stored.
 * @param options Options modifying wait behavior.
 * @param rusage Pointer to a struct rusage to store resource usage information.
 * @return The process ID of the terminated child, 0 if WNOHANG, or -1 on error.
 */
pid_t posix_wait4(pid_t pid, int *stat_loc, int options, struct rusage *rusage);

/**
 * @brief Microsoft-compatible cwait.
 * @param[out] termstat Termination status code.
 * @param[in] pid Process ID to wait for.
 * @param[in] action Action code (ignored).
 * @return Process ID on success, or -1 on failure.
 */
intptr_t posix_cwait(int *termstat, intptr_t pid, int action);
#if !defined(_WIN32) && !defined(_MSC_VER)
#ifndef _cwait
/** @brief Macro _cwait. */
#define _cwait posix_cwait
#endif
#endif
#ifndef cwait
/** @brief Macro cwait. */
#define cwait posix_cwait
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_WAIT_H */
