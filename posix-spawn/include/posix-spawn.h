/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-spawn.h> */
/* posix-spawn.h - Strict C89 Header */
#ifndef POSIX_SPAWN_H
#define POSIX_SPAWN_H

/**
 * @file posix-spawn.h
 * @brief Strict C89 POSIX spawn implementation and error codes.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-spawn.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(_MSC_VER) && !defined(__APPLE__)
#ifndef _POSIX_C_SOURCE
/** @brief Macro _POSIX_C_SOURCE. */
#define _POSIX_C_SOURCE 200809L
#endif
#ifndef _DEFAULT_SOURCE
/** @brief Macro _DEFAULT_SOURCE. */
#define _DEFAULT_SOURCE 1
#endif
#endif
#include "auto-win-msvc-error.h"
#include <stddef.h>

#if defined(_MSC_VER)
#include <sys/types.h>

#ifndef _PID_T_DEFINED
typedef int pid_t;
#define _PID_T_DEFINED
#endif

#if !defined(_MODE_T_DEFINED) && !defined(_MODE_T_DEFINED_) && !defined(_MODE_T_) && !defined(__WATCOMC__)
#define _MODE_T_DEFINED
#define _MODE_T_DEFINED_
#define _MODE_T_
#if defined(__MINGW32__)
typedef unsigned short mode_t;
#else
typedef unsigned int mode_t;
#endif
#endif
#ifndef _SIGSET_T_DEFINED
typedef unsigned long sigset_t;
#define _SIGSET_T_DEFINED
#endif

#if !defined(_SCHED_PARAM_DEFINED) && !defined(SCHED_PARAM_DEFINED)
/** @brief Scheduling parameters structure. */
struct sched_param {
  int sched_priority;
};
#define _SCHED_PARAM_DEFINED
#define SCHED_PARAM_DEFINED
#endif

#elif defined(__MINGW32__)
#if !defined(_SCHED_PARAM_DEFINED) && !defined(SCHED_PARAM_DEFINED)
#include <sched.h>
#define _SCHED_PARAM_DEFINED
#define SCHED_PARAM_DEFINED
#endif
#include <signal.h>
#include <sys/types.h>

#ifndef _SIGSET_T_DEFINED
#define _SIGSET_T_DEFINED
#ifndef _POSIX
typedef unsigned long sigset_t;
#endif
#endif

#elif defined(__MSDOS__) || defined(__WATCOMC__)

#ifndef _PID_T_DEFINED
typedef int pid_t;
#define _PID_T_DEFINED
#endif

#if !defined(_MODE_T_DEFINED) && !defined(_MODE_T_DEFINED_) && !defined(_MODE_T_)
#define _MODE_T_DEFINED
#define _MODE_T_DEFINED_
#define _MODE_T_
typedef unsigned short mode_t;
#endif

#ifndef _SIGSET_T_DEFINED
typedef unsigned long sigset_t;
#define _SIGSET_T_DEFINED
#endif

#if !defined(_SCHED_PARAM_DEFINED) && !defined(SCHED_PARAM_DEFINED)
/** @brief Scheduling parameters structure. */
struct sched_param {
  int sched_priority;
};
#define _SCHED_PARAM_DEFINED
#define SCHED_PARAM_DEFINED
#endif

#else /* POSIX */

#include <sched.h>
#include <signal.h>
#include <sys/types.h>

#if !defined(__sigset_t_defined) && !defined(_SIGSET_T_DEFINED) &&             \
    !defined(_SIGSET_T) && !defined(_DEFINED_sigset_t) &&                      \
    !defined(__DEFINED_sigset_t) && !defined(__linux__) &&                     \
    !defined(__CYGWIN__) && !defined(__EMSCRIPTEN__)
/** @brief Macro _SIGSET_T_DEFINED. */
#define _SIGSET_T_DEFINED
/** @brief Macro _SIGSET_T. */
#define _SIGSET_T 1
/** @brief Macro __sigset_t_defined. */
#define __sigset_t_defined 1
/** @brief Macro _DEFINED_sigset_t. */
#define _DEFINED_sigset_t
/** @brief Typedef sigset_t. */
typedef unsigned long sigset_t;
#endif

#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initializes and validates the posix-spawn module.
 * @param[out] out_status Pointer to an integer that receives the initialized
 * status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t posix_spawn_init(int *out_status);

/** @brief Reset effective user/group IDs flag. */
#define POSIX_SPAWN_RESETIDS 0x01
/** @brief Set process group flag. */
#define POSIX_SPAWN_SETPGROUP 0x02
/** @brief Set signal default action flag. */
#define POSIX_SPAWN_SETSIGDEF 0x04
/** @brief Set signal mask flag. */
#define POSIX_SPAWN_SETSIGMASK 0x08
/** @brief Set scheduling parameters flag. */
#define POSIX_SPAWN_SETSCHEDPARAM 0x10
/** @brief Set scheduler policy flag. */
#define POSIX_SPAWN_SETSCHEDULER 0x20

/** @brief Opaque struct for file actions. */
typedef struct {
  /** @brief Pointer to internal actions linked list. */
  void *actions;
} posix_spawn_file_actions_t;

/** @brief Struct for spawn attributes. */
typedef struct {
  /** @brief Spawn flags. */
  short flags;
  /** @brief Process group ID. */
  pid_t pgroup;
  /** @brief Scheduling parameters. */
  struct sched_param schedparam;
  /** @brief Scheduling policy. */
  int schedpolicy;
  /** @brief Signal mask. */
  sigset_t sigmask;
  /** @brief Signals with default actions. */
  sigset_t sigdefault;
} posix_spawnattr_t;

/**
 * @brief Spawn a new process
 * @param pid Pointer to store the PID of the newly spawned process
 * @param path Path to the executable
 * @param file_actions File actions to perform
 * @param attrp Attributes for the spawned process
 * @param argv Argument list
 * @param envp Environment list
 * @return 0 on success, error code on failure
 */
int posix_spawn(pid_t *pid, const char *path,
                const posix_spawn_file_actions_t *file_actions,
                const posix_spawnattr_t *attrp, char *const argv[],
                char *const envp[]);

/**
 * @brief Spawn a new process using the PATH environment variable
 * @param pid Pointer to store the PID of the newly spawned process
 * @param file Path to the executable (searched in PATH)
 * @param file_actions File actions to perform
 * @param attrp Attributes for the spawned process
 * @param argv Argument list
 * @param envp Environment list
 * @return 0 on success, error code on failure
 */
int posix_spawnp(pid_t *pid, const char *file,
                 const posix_spawn_file_actions_t *file_actions,
                 const posix_spawnattr_t *attrp, char *const argv[],
                 char *const envp[]);

/**
 * @brief Initialize a file actions object
 * @param file_actions Pointer to the file actions object to initialize
 * @return 0 on success, error code on failure
 */
int posix_spawn_file_actions_init(posix_spawn_file_actions_t *file_actions);

/**
 * @brief Destroy a file actions object
 * @param file_actions Pointer to the file actions object to destroy
 * @return 0 on success, error code on failure
 */
int posix_spawn_file_actions_destroy(posix_spawn_file_actions_t *file_actions);

/**
 * @brief Add a close action to the file actions object
 * @param file_actions Pointer to the file actions object
 * @param fildes File descriptor to close
 * @return 0 on success, error code on failure
 */
int posix_spawn_file_actions_addclose(posix_spawn_file_actions_t *file_actions,
                                      int fildes);

/**
 * @brief Add a dup2 action to the file actions object
 * @param file_actions Pointer to the file actions object
 * @param fildes File descriptor to duplicate
 * @param newfildes Target file descriptor
 * @return 0 on success, error code on failure
 */
int posix_spawn_file_actions_adddup2(posix_spawn_file_actions_t *file_actions,
                                     int fildes, int newfildes);

/**
 * @brief Add an open action to the file actions object
 * @param file_actions Pointer to the file actions object
 * @param fildes Target file descriptor
 * @param path Path to open
 * @param oflag Open flags
 * @param mode Creation mode
 * @return 0 on success, error code on failure
 */
int posix_spawn_file_actions_addopen(posix_spawn_file_actions_t *file_actions,
                                     int fildes, const char *path, int oflag,
                                     mode_t mode);

/**
 * @brief Initialize a spawn attributes object
 * @param attr Pointer to the attributes object to initialize
 * @return 0 on success, error code on failure
 */
int posix_spawnattr_init(posix_spawnattr_t *attr);

/**
 * @brief Destroy a spawn attributes object
 * @param attr Pointer to the attributes object to destroy
 * @return 0 on success, error code on failure
 */
int posix_spawnattr_destroy(posix_spawnattr_t *attr);

/**
 * @brief Get the spawn flags from a spawn attributes object
 * @param attr Pointer to the attributes object
 * @param flags Pointer to store the flags
 * @return 0 on success, error code on failure
 */
int posix_spawnattr_getflags(const posix_spawnattr_t *attr, short *flags);

/**
 * @brief Set the spawn flags in a spawn attributes object
 * @param attr Pointer to the attributes object
 * @param flags The flags to set
 * @return 0 on success, error code on failure
 */
int posix_spawnattr_setflags(posix_spawnattr_t *attr, short flags);

/**
 * @brief Get the process group ID from a spawn attributes object
 * @param attr Pointer to the attributes object
 * @param pgroup Pointer to store the process group ID
 * @return 0 on success, error code on failure
 */
int posix_spawnattr_getpgroup(const posix_spawnattr_t *attr, pid_t *pgroup);

/**
 * @brief Set the process group ID in a spawn attributes object
 * @param attr Pointer to the attributes object
 * @param pgroup The process group ID to set
 * @return 0 on success, error code on failure
 */
int posix_spawnattr_setpgroup(posix_spawnattr_t *attr, pid_t pgroup);

/**
 * @brief Get the scheduling parameters from a spawn attributes object
 * @param attr Pointer to the attributes object
 * @param schedparam Pointer to store the scheduling parameters
 * @return 0 on success, error code on failure
 */
int posix_spawnattr_getschedparam(const posix_spawnattr_t *attr,
                                  struct sched_param *schedparam);

/**
 * @brief Set the scheduling parameters in a spawn attributes object
 * @param attr Pointer to the attributes object
 * @param schedparam Pointer to the scheduling parameters to set
 * @return 0 on success, error code on failure
 */
int posix_spawnattr_setschedparam(posix_spawnattr_t *attr,
                                  const struct sched_param *schedparam);

/**
 * @brief Get the scheduling policy from a spawn attributes object
 * @param attr Pointer to the attributes object
 * @param schedpolicy Pointer to store the scheduling policy
 * @return 0 on success, error code on failure
 */
int posix_spawnattr_getschedpolicy(const posix_spawnattr_t *attr,
                                   int *schedpolicy);

/**
 * @brief Set the scheduling policy in a spawn attributes object
 * @param attr Pointer to the attributes object
 * @param schedpolicy The scheduling policy to set
 * @return 0 on success, error code on failure
 */
int posix_spawnattr_setschedpolicy(posix_spawnattr_t *attr, int schedpolicy);

/**
 * @brief Get the default signal mask from a spawn attributes object
 * @param attr Pointer to the attributes object
 * @param sigdefault Pointer to store the default signal mask
 * @return 0 on success, error code on failure
 */
int posix_spawnattr_getsigdefault(const posix_spawnattr_t *attr,
                                  sigset_t *sigdefault);

/**
 * @brief Set the default signal mask in a spawn attributes object
 * @param attr Pointer to the attributes object
 * @param sigdefault Pointer to the default signal mask to set
 * @return 0 on success, error code on failure
 */
int posix_spawnattr_setsigdefault(posix_spawnattr_t *attr,
                                  const sigset_t *sigdefault);

/**
 * @brief Get the signal mask from a spawn attributes object
 * @param attr Pointer to the attributes object
 * @param sigmask Pointer to store the signal mask
 * @return 0 on success, error code on failure
 */
int posix_spawnattr_getsigmask(const posix_spawnattr_t *attr,
                               sigset_t *sigmask);

/**
 * @brief Set the signal mask in a spawn attributes object
 * @param attr Pointer to the attributes object
 * @param sigmask Pointer to the signal mask to set
 * @return 0 on success, error code on failure
 */
int posix_spawnattr_setsigmask(posix_spawnattr_t *attr,
                               const sigset_t *sigmask);

#if defined(_MSC_VER) || defined(__MINGW32__)
/**
 * @brief Overrides Win32 OS hooks used by posix-spawn for deterministic branch
 * testing.
 * @param[in] get_osfh_fn Custom CRT fd to OS handle hook, or NULL for default.
 * @param[in] mod_fname_fn Custom GetModuleFileNameA hook, or NULL for default.
 * @param[in] create_proc_fn Custom CreateProcessA hook, or NULL for default.
 * @param[in] close_handle_fn Custom CloseHandle hook, or NULL for default.
 */
void posix_spawn_set_win32_hooks(ptrdiff_t (*get_osfh_fn)(int),
                                 unsigned long (*mod_fname_fn)(char *,
                                                               unsigned long),
                                 int (*create_proc_fn)(const char *, char *,
                                                       unsigned long, void *,
                                                       void *, void *),
                                 int (*close_handle_fn)(void *));

/**
 * @brief Sets the tracked child process count and returns the previous count.
 * @param[in] new_count New child process table count.
 * @return Previous child process table count.
 */
int posix_spawn_set_child_count(int new_count);
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SPAWN_H */
