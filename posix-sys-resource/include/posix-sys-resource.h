/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-sys-resource.h> */
#ifndef POSIX_SYS_RESOURCE_H
#define POSIX_SYS_RESOURCE_H

/**
 * @file posix-sys-resource.h
 * @brief POSIX sys/resource.h implementation for MSVC
 *
 * This header maps getrusage, getrlimit, and setrlimit functions
 * using Windows process APIs.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-sys-resource.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#if defined(_MSC_VER) || defined(_WIN32)
#ifndef _TIMEVAL_DEFINED
#include <winsock2.h>
#endif
#elif defined(__MSDOS__) || defined(__DOS__) || defined(__WATCOMC__)
#if defined(__WATCOMC__)
#include <sys/types.h>
#endif
#ifndef _TIMEVAL_DEFINED
/**
 * @brief Time value structure.
 */
struct timeval {
  /** @brief Seconds. */
  long tv_sec;
  /** @brief Microseconds. */
  long tv_usec;
};
#define _TIMEVAL_DEFINED
#endif
#else
#include <sys/types.h>
#include <sys/resource.h>
#endif
#include <stddef.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_MSC_VER) || defined(_WIN32) || defined(__MSDOS__) ||              \
    defined(__DOS__) || defined(__WATCOMC__)

/** @brief Return resource usage for the calling process. */
#define RUSAGE_SELF 0
/** @brief Return resource usage for terminated children. */
#define RUSAGE_CHILDREN -1

/**
 * @brief Structure containing resource usage metrics.
 */
struct rusage {
  /** @brief user CPU time used */
  struct timeval ru_utime;
  /** @brief system CPU time used */
  struct timeval ru_stime;
  /** @brief maximum resident set size */
  long ru_maxrss;
  /** @brief integral shared memory size */
  long ru_ixrss;
  /** @brief integral unshared data size */
  long ru_idrss;
  /** @brief integral unshared stack size */
  long ru_isrss;
  /** @brief page reclaims (soft page faults) */
  long ru_minflt;
  /** @brief page faults (hard page faults) */
  long ru_majflt;
  /** @brief swaps */
  long ru_nswap;
  /** @brief block input operations */
  long ru_inblock;
  /** @brief block output operations */
  long ru_oublock;
  /** @brief IPC messages sent */
  long ru_msgsnd;
  /** @brief IPC messages received */
  long ru_msgrcv;
  /** @brief signals received */
  long ru_nsignals;
  /** @brief voluntary context switches */
  long ru_nvcsw;
  /** @brief involuntary context switches */
  long ru_nivcsw;
};

/** @brief CPU time limit in seconds. */
#define RLIMIT_CPU 0
/** @brief Maximum file size in bytes. */
#define RLIMIT_FSIZE 1
/** @brief Maximum size of data segment. */
#define RLIMIT_DATA 2
/** @brief Maximum size of process stack. */
#define RLIMIT_STACK 3
/** @brief Maximum size of core file. */
#define RLIMIT_CORE 4
/** @brief Maximum resident set size. */
#define RLIMIT_RSS 5
/** @brief Maximum number of open files. */
#define RLIMIT_NOFILE 7
/** @brief Maximum address space (virtual memory) size. */
#define RLIMIT_AS 9

/** @brief Resource limit scalar type. */
typedef unsigned long rlim_t;

/**
 * @brief Structure indicating soft and hard limits.
 */
struct rlimit {
  /** @brief Soft limit. */
  rlim_t rlim_cur;
  /** @brief Hard limit. */
  rlim_t rlim_max;
};

/** \brief RLIM_INFINITY macro. */
#define RLIM_INFINITY (~0UL)

#ifndef PRIO_PROCESS
/** @brief Process scheduling priority target selector. */
#define PRIO_PROCESS 0
#endif
#ifndef PRIO_PGRP
/** @brief Process group scheduling priority target selector. */
#define PRIO_PGRP 1
#endif
#ifndef PRIO_USER
/** @brief User scheduling priority target selector. */
#define PRIO_USER 2
#endif

/**
 * @brief Adjust process scheduling priority increment.
 * @param inc Priority delta to add to the calling process nice value.
 * @return Updated nice value on success, or -1 on error.
 */
int nice(int inc);

#endif /* defined(_MSC_VER) || defined(_WIN32) */

/**
 * @brief Retrieves system resource usage measures for the calling process.
 *
 * @param who Specifies whose resources should be measured (RUSAGE_SELF).
 * @param usage A pointer to the rusage struct to populate.
 * @return 0 on success, -1 on error.
 */
int posix_getrusage(int who, struct rusage *usage);

/**
 * @brief Gets resource limits.
 *
 * @param resource The resource to check limits for.
 * @param rlp The rlimit struct to populate.
 * @return 0 on success, -1 on error.
 */
int posix_getrlimit(int resource, struct rlimit *rlp);

/**
 * @brief Sets resource limits.
 *
 * @param resource The resource to set limits for.
 * @param rlp The new limits to apply.
 * @return 0 on success, -1 on error.
 */
int posix_setrlimit(int resource, const struct rlimit *rlp);

#ifndef getrusage
/** @brief Macro getrusage. */
#define getrusage posix_getrusage
#endif
#ifndef getrlimit
/** @brief Macro getrlimit. */
#define getrlimit posix_getrlimit
#endif
#ifndef setrlimit
/** @brief Macro setrlimit. */
#define setrlimit posix_setrlimit
#endif

#if (defined(_MSC_VER) || defined(_WIN32)) && !defined(_ID_T_DEFINED)
#define _ID_T_DEFINED
/** @brief POSIX general identifier type. */
typedef int id_t;
#endif

/**
 * @brief Gets program scheduling priority.
 * @param which One of PRIO_PROCESS, PRIO_PGRP, or PRIO_USER.
 * @param who Target identifier (0 for current process/group/user).
 * @return Priority in [-20, 19] on success, or -1 with errno set on error.
 */
int posix_getpriority(int which, id_t who);

/**
 * @brief Sets program scheduling priority.
 * @param which One of PRIO_PROCESS, PRIO_PGRP, or PRIO_USER.
 * @param who Target identifier (0 for current process/group/user).
 * @param prio Requested nice priority value (clamped to [-20, 19]).
 * @return 0 on success, or -1 with errno set on error.
 */
int posix_setpriority(int which, id_t who, int prio);

#ifndef getpriority
/** @brief POSIX getpriority macro alias. */
#define getpriority posix_getpriority
#endif
#ifndef setpriority
/** @brief POSIX setpriority macro alias. */
#define setpriority posix_setpriority
#endif

/**
 * @brief Retrieves information on posix-sys-resource availability.
 * @param[out] out_available Pointer to integer receiving availability status
 * (1).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t
posix_sys_resource_get_info(int *out_available);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SYS_RESOURCE_H */
