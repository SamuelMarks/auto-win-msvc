#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/**
 * @file posix-sys-resource.c
 * @brief Implementation of posix-sys-resource polyfills.
 */

/* clang-format off */
#include "posix-sys-resource.h"
#include <errno.h>
#include <string.h>

#if defined(_MSC_VER) || defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#ifndef WINAPI
#if defined(_M_IX86) || defined(__i386__)
#define WINAPI __stdcall
#else
#define WINAPI
#endif
#endif
#include <psapi.h>
#include <stdio.h>
#else
#include <sys/resource.h>
#endif
/* clang-format on */

#undef getrusage
#undef getrlimit
#undef setrlimit
#undef getpriority
#undef setpriority

/** @brief Variable g_posix_sim_priority. */
static int g_posix_sim_priority = 0;

#if defined(_MSC_VER) || defined(_WIN32)
#ifndef POSIX_SYS_RESOURCE_MOCK_GetProcessTimes
#define POSIX_SYS_RESOURCE_MOCK_GetProcessTimes GetProcessTimes
#endif
#ifndef POSIX_SYS_RESOURCE_MOCK_GetProcessMemoryInfo
#define POSIX_SYS_RESOURCE_MOCK_GetProcessMemoryInfo GetProcessMemoryInfo
#endif
#endif

/**
 * @brief Retrieves information on posix-sys-resource availability.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or error code on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t
posix_sys_resource_get_info(int *out_available) {
  if (out_available == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_available = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

#if defined(_MSC_VER) || defined(_WIN32)

/**
 * @brief Retrieves resource usage metrics for the calling process on Windows.
 * @return 0 on success, or -1 on error with errno set.
 */
int posix_getrusage(int who, struct rusage *usage) {
  FILETIME creation_time;
  FILETIME exit_time;
  FILETIME kernel_time;
  FILETIME user_time;
  PROCESS_MEMORY_COUNTERS pmc;

  if (usage == NULL) {
    errno = EFAULT;
    return -1;
  }

  if (who != RUSAGE_SELF) {
    errno = EINVAL;
    return -1;
  }

  memset(usage, 0, sizeof(struct rusage));

  if (POSIX_SYS_RESOURCE_MOCK_GetProcessTimes(GetCurrentProcess(),
                                              &creation_time, &exit_time,
                                              &kernel_time, &user_time)) {
    ULARGE_INTEGER kernel;
    ULARGE_INTEGER user;
    kernel.LowPart = kernel_time.dwLowDateTime;
    kernel.HighPart = kernel_time.dwHighDateTime;
    user.LowPart = user_time.dwLowDateTime;
    user.HighPart = user_time.dwHighDateTime;

    usage->ru_utime.tv_sec = (long)(user.QuadPart / 10000000);
    usage->ru_utime.tv_usec = (long)((user.QuadPart % 10000000) / 10);

    usage->ru_stime.tv_sec = (long)(kernel.QuadPart / 10000000);
    usage->ru_stime.tv_usec = (long)((kernel.QuadPart % 10000000) / 10);
  }

  if (POSIX_SYS_RESOURCE_MOCK_GetProcessMemoryInfo(GetCurrentProcess(), &pmc,
                                                   sizeof(pmc))) {
    usage->ru_maxrss = (long)(pmc.PeakWorkingSetSize / 1024);
    usage->ru_majflt = (long)pmc.PageFaultCount;
  }

  return 0;
}

/**
 * @brief Queries soft and hard resource limits on Windows.
 * @return 0 on success, or -1 on error with errno set.
 */
int posix_getrlimit(int resource, struct rlimit *rlp) {
  if (rlp == NULL) {
    errno = EFAULT;
    return -1;
  }

  if (resource == RLIMIT_NOFILE) {
    rlp->rlim_cur = (rlim_t)_getmaxstdio();
    rlp->rlim_max = 8192;
    return 0;
  }

  rlp->rlim_cur = RLIM_INFINITY;
  rlp->rlim_max = RLIM_INFINITY;
  return 0;
}

/**
 * @brief Configures soft and hard resource limits on Windows.
 * @return 0 on success, or -1 on error with errno set.
 */
int posix_setrlimit(int resource, const struct rlimit *rlp) {
  if (rlp == NULL) {
    errno = EFAULT;
    return -1;
  }

  if (resource == RLIMIT_NOFILE) {
    if (rlp->rlim_cur > 8192) {
      _setmaxstdio(8192);
      return 0;
    }
    _setmaxstdio((int)rlp->rlim_cur);
    return 0;
  }

  return 0;
}

#else

/**
 * @brief Retrieves resource usage metrics on POSIX hosts.
 * @return 0 on success, or -1 on error with errno set.
 */
int posix_getrusage(int who, struct rusage *usage) {
  if (usage == NULL) {
    errno = EFAULT;
    return -1;
  }
#if defined(__APPLE__) || defined(__linux__) || defined(__unix__) ||           \
    defined(__CYGWIN__)
  return getrusage(who, (struct rusage *)usage);
#else
  if (who != RUSAGE_SELF) {
    errno = EINVAL;
    return -1;
  }
  memset(usage, 0, sizeof(*usage));
  return 0;
#endif
}

/**
 * @brief Queries soft and hard resource limits on POSIX hosts.
 * @return 0 on success, or -1 on error with errno set.
 */
int posix_getrlimit(int resource, struct rlimit *rlp) {
  if (rlp == NULL) {
    errno = EFAULT;
    return -1;
  }
#if defined(__APPLE__) || defined(__linux__) || defined(__unix__) ||           \
    defined(__CYGWIN__)
  return getrlimit(resource, (struct rlimit *)rlp);
#else
  if (resource < 0) {
    errno = EINVAL;
    return -1;
  }
  rlp->rlim_cur = RLIM_INFINITY;
  rlp->rlim_max = RLIM_INFINITY;
  return 0;
#endif
}

/**
 * @brief Configures soft and hard resource limits on POSIX hosts.
 * @return 0 on success, or -1 on error with errno set.
 */
int posix_setrlimit(int resource, const struct rlimit *rlp) {
  if (rlp == NULL) {
    errno = EFAULT;
    return -1;
  }
#if defined(__APPLE__) || defined(__linux__) || defined(__unix__) ||           \
    defined(__CYGWIN__)
  return setrlimit(resource, (const struct rlimit *)rlp);
#else
  if (resource < 0) {
    errno = EINVAL;
    return -1;
  }
  return 0;
#endif
}

#endif

/**
 * @brief Gets simulated or native program scheduling priority.
 * @return Priority in [-20, 19] on success, or -1 with errno=EINVAL on error.
 */
int posix_getpriority(int which, id_t who) {
  if (which != PRIO_PROCESS && which != PRIO_PGRP && which != PRIO_USER) {
    errno = EINVAL;
    return -1;
  }
  if ((int)who < 0) {
    errno = EINVAL;
    return -1;
  }
  return g_posix_sim_priority;
}

/**
 * @brief Sets simulated program scheduling priority clamped to [-20, 19].
 * @return 0 on success, or -1 with errno=EINVAL on error.
 */
int posix_setpriority(int which, id_t who, int prio) {
  if (which != PRIO_PROCESS && which != PRIO_PGRP && which != PRIO_USER) {
    errno = EINVAL;
    return -1;
  }
  if ((int)who < 0) {
    errno = EINVAL;
    return -1;
  }
  if (prio < -20) {
    prio = -20;
  } else if (prio > 19) {
    prio = 19;
  }
  g_posix_sim_priority = prio;
  return 0;
}

/** @brief Typedef make_iso_compilers_happy_tu_posix_sys_resource. */
typedef int make_iso_compilers_happy_tu_posix_sys_resource;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch3_20. */
typedef int make_iso_compilers_happy_mega_batch3_20;
