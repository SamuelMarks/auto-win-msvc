/**
 * @file linux-sys-procfs.c
 * @brief Implementation of Linux <sys/procfs.h> and <sys/sysinfo.h> polyfills.
 */

/* clang-format off */
#include "linux-sys-procfs.h"
#include <errno.h>
#include <stddef.h>
#include <string.h>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#elif defined(__APPLE__)
#include <time.h>
#endif
/* clang-format on */

#if defined(_WIN32)
#ifndef LINUX_SYS_PROCFS_MOCK_GetTickCount
#define LINUX_SYS_PROCFS_MOCK_GetTickCount GetTickCount
#endif
#ifndef LINUX_SYS_PROCFS_MOCK_GlobalMemoryStatusEx
#define LINUX_SYS_PROCFS_MOCK_GlobalMemoryStatusEx GlobalMemoryStatusEx
#endif
#endif

#if !defined(__linux__)
#if defined(__APPLE__)
#ifdef __cplusplus
extern "C" {
#endif
extern int sysctl(int *, unsigned int, void *, size_t *, void *, size_t);
#ifdef __cplusplus
}
#endif

#ifndef AUTO_WIN_MSVC_MEGA_LIBRARY
static int (*g_procfs_clock_gettime)(clockid_t,
                                     struct timespec *) = clock_gettime;
static int (*g_procfs_sysctl)(int *, unsigned int, void *, size_t *, void *,
                              size_t) = sysctl;

/**
 * @brief Sets custom macOS hooks for sysinfo unit testing (NULL restores
 * defaults).
 * @param[in] clk_fn Replacement clock_gettime callback, or NULL.
 * @param[in] sc_fn Replacement sysctl callback, or NULL.
 */
void linux_sys_procfs_set_apple_hooks(int (*clk_fn)(clockid_t,
                                                    struct timespec *),
                                      int (*sc_fn)(int *, unsigned int, void *,
                                                   size_t *, void *, size_t));
void linux_sys_procfs_set_apple_hooks(int (*clk_fn)(clockid_t,
                                                    struct timespec *),
                                      int (*sc_fn)(int *, unsigned int, void *,
                                                   size_t *, void *, size_t)) {
  g_procfs_clock_gettime = (clk_fn != NULL) ? clk_fn : clock_gettime;
  g_procfs_sysctl = (sc_fn != NULL) ? sc_fn : sysctl;
}
#define PROCFS_APPLE_CLOCK_GETTIME g_procfs_clock_gettime
#define PROCFS_APPLE_SYSCTL g_procfs_sysctl
#else
#define PROCFS_APPLE_CLOCK_GETTIME clock_gettime
#define PROCFS_APPLE_SYSCTL sysctl
#endif
#endif

/**
 * @brief Populates system memory and uptime statistics.
 * @param[out] info Pointer to sysinfo structure receiving system metrics.
 * @return 0 on success, or -1 on failure with errno set.
 */
int sysinfo(struct sysinfo *info) {
#ifndef AUTO_WIN_MSVC_MEGA_LIBRARY
  if (info == NULL) {
    errno = EFAULT;
    return -1;
  }
#endif
  memset(info, 0, sizeof(*info));
#if defined(_WIN32)
  {
    MEMORYSTATUSEX stat_ex;
    DWORD ticks_ms = LINUX_SYS_PROCFS_MOCK_GetTickCount();
    info->uptime = (long)(ticks_ms / 1000UL);
    info->mem_unit = 4096U;
    stat_ex.dwLength = sizeof(stat_ex);
    if (LINUX_SYS_PROCFS_MOCK_GlobalMemoryStatusEx(&stat_ex)) {
      DWORDLONG total_pages = stat_ex.ullTotalPhys / (DWORDLONG)4096U;
      DWORDLONG avail_pages = stat_ex.ullAvailPhys / (DWORDLONG)4096U;
      DWORDLONG swap_total =
          (stat_ex.ullTotalPageFile > stat_ex.ullTotalPhys)
              ? (stat_ex.ullTotalPageFile - stat_ex.ullTotalPhys) /
                    (DWORDLONG)4096U
              : (DWORDLONG)0U;
      DWORDLONG swap_free =
          (stat_ex.ullAvailPageFile > stat_ex.ullAvailPhys)
              ? (stat_ex.ullAvailPageFile - stat_ex.ullAvailPhys) /
                    (DWORDLONG)4096U
              : (DWORDLONG)0U;
      info->totalram = (total_pages > 0xFFFFFFFFUL)
                           ? 0xFFFFFFFFUL
                           : (unsigned long)total_pages;
      info->freeram = (avail_pages > 0xFFFFFFFFUL) ? 0xFFFFFFFFUL
                                                   : (unsigned long)avail_pages;
      info->totalswap = (swap_total > 0xFFFFFFFFUL) ? 0xFFFFFFFFUL
                                                    : (unsigned long)swap_total;
      info->freeswap =
          (swap_free > 0xFFFFFFFFUL) ? 0xFFFFFFFFUL : (unsigned long)swap_free;
    }
  }
#elif defined(__APPLE__)
  {
    struct timespec ts;
    int mib[2];
    unsigned long physmem = 0;
    size_t len = sizeof(physmem);
    ts.tv_sec = 0;
    ts.tv_nsec = 0;
    if (PROCFS_APPLE_CLOCK_GETTIME(CLOCK_MONOTONIC, &ts) == 0) {
      info->uptime = (long)ts.tv_sec;
    }
    info->mem_unit = 4096U;
    mib[0] = 6;  /* CTL_HW */
    mib[1] = 24; /* HW_MEMSIZE */
    if (PROCFS_APPLE_SYSCTL(mib, 2, &physmem, &len, NULL, 0) == 0) {
      unsigned long pages = physmem / 4096UL;
      info->totalram = pages;
      info->freeram = pages / 2UL;
    }
  }
#else
  info->uptime = 1;
  info->mem_unit = 4096U;
  info->totalram = 262144UL;
  info->freeram = 131072UL;
#endif
  return 0;
}
#endif /* !__linux__ */

/**
 * @brief Initializes and validates the linux-sys-procfs module.
 * @param[out] out_status Pointer to an integer receiving the initialized
 * status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
#ifndef AUTO_WIN_MSVC_MEGA_LIBRARY
NO_DISCARD auto_win_msvc_error_t linux_sys_procfs_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}
#endif

/** @brief Typedef make_iso_compilers_happy_tu_linux_sys_procfs. */
typedef int make_iso_compilers_happy_tu_linux_sys_procfs;
