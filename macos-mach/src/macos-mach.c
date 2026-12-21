/**
 * @file macos-mach.c
 * @brief Portability implementation for macos-mach.c (macos-mach).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/* clang-format off */
#include "mach/mach.h"
#include <errno.h>
#include <stddef.h>

#ifndef ENOSYS
/** @brief Macro ENOSYS. */
#define ENOSYS 38
#endif

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#ifndef WINAPI
#if defined(_M_IX86) || defined(__i386__)
#define WINAPI __stdcall
#else
#define WINAPI
#endif
#endif
#include <psapi.h>

#ifndef MACOS_MACH_MOCK_QueryPerformanceFrequency
#define MACOS_MACH_MOCK_QueryPerformanceFrequency QueryPerformanceFrequency
#endif
#ifndef MACOS_MACH_MOCK_QueryPerformanceCounter
#define MACOS_MACH_MOCK_QueryPerformanceCounter QueryPerformanceCounter
#endif
#ifndef MACOS_MACH_MOCK_GetCurrentProcess
#define MACOS_MACH_MOCK_GetCurrentProcess GetCurrentProcess
#endif
#ifndef MACOS_MACH_MOCK_GetProcessMemoryInfo
#define MACOS_MACH_MOCK_GetProcessMemoryInfo GetProcessMemoryInfo
#endif
#ifndef MACOS_MACH_MOCK_GetProcessTimes
#define MACOS_MACH_MOCK_GetProcessTimes GetProcessTimes
#endif
#ifndef MACOS_MACH_MOCK_OpenProcess
#define MACOS_MACH_MOCK_OpenProcess OpenProcess
#endif
#endif
/* clang-format on */

/**
 * @brief Initializes and validates the macos-mach module.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if out_status is NULL.
 */
NO_DISCARD auto_win_msvc_error_t macos_mach_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

#if !defined(__APPLE__)
/**
 * @brief Polyfill for mach_absolute_time.
 */
uint64_t mach_absolute_time(void) {
#if defined(_WIN32)
  LARGE_INTEGER count;
  LARGE_INTEGER freq;
  if (MACOS_MACH_MOCK_QueryPerformanceFrequency(&freq) &&
      MACOS_MACH_MOCK_QueryPerformanceCounter(&count)) {
    uint64_t q = (uint64_t)(count.QuadPart / freq.QuadPart);
    uint64_t r = (uint64_t)(count.QuadPart % freq.QuadPart);
    return (q * (uint64_t)1000000000) +
           ((r * (uint64_t)1000000000) / (uint64_t)freq.QuadPart);
  }
  return 0;
#else
  return 0;
#endif
}

/**
 * @brief Polyfill for mach_timebase_info (1:1 nanosecond ticks).
 */
kern_return_t mach_timebase_info(mach_timebase_info_t info) {
  if (info == NULL) {
    errno = EINVAL;
    return -1;
  }
  info->numer = 1U;
  info->denom = 1U;
  return KERN_SUCCESS;
}

/**
 * @brief Polyfill for task_info querying process memory and CPU times.
 * @return KERN_SUCCESS on success, or -1 on error with errno set.
 */
kern_return_t task_info(task_t target_task, task_flavor_t flavor,
                        task_info_t task_info_out,
                        mach_msg_type_number_t *task_info_outCnt) {
#if defined(_WIN32)
  if (target_task == 0 || task_info_out == NULL || task_info_outCnt == NULL) {
    errno = EINVAL;
    return -1;
  }

  if ((flavor == TASK_BASIC_INFO &&
       *task_info_outCnt >= TASK_BASIC_INFO_COUNT) ||
      (flavor == MACH_TASK_BASIC_INFO &&
       *task_info_outCnt >= MACH_TASK_BASIC_INFO_COUNT)) {
    HANDLE hProcess;
    PROCESS_MEMORY_COUNTERS pmc;
    FILETIME creation_time, exit_time, kernel_time, user_time;
    uint64_t virt_bytes = 0;
    uint64_t res_bytes = 0;
    uint64_t res_max_bytes = 0;
    time_value_t utv;
    time_value_t stv;

    utv.seconds = 0;
    utv.microseconds = 0;
    stv.seconds = 0;
    stv.microseconds = 0;

    if (target_task == (task_t)-1) {
      hProcess = MACOS_MACH_MOCK_GetCurrentProcess();
    } else {
      hProcess = (HANDLE)(size_t)target_task;
    }

    if (MACOS_MACH_MOCK_GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc))) {
      res_bytes = (uint64_t)pmc.WorkingSetSize;
      res_max_bytes = (uint64_t)pmc.PeakWorkingSetSize;
      virt_bytes = (uint64_t)pmc.PagefileUsage;
    }

    if (MACOS_MACH_MOCK_GetProcessTimes(hProcess, &creation_time, &exit_time,
                                        &kernel_time, &user_time)) {
      ULARGE_INTEGER ku, uu;
      uint64_t k_usec, u_usec;
      ku.LowPart = kernel_time.dwLowDateTime;
      ku.HighPart = kernel_time.dwHighDateTime;
      uu.LowPart = user_time.dwLowDateTime;
      uu.HighPart = user_time.dwHighDateTime;
      k_usec = (uint64_t)(ku.QuadPart / (uint64_t)10);
      u_usec = (uint64_t)(uu.QuadPart / (uint64_t)10);
      stv.seconds = (integer_t)(k_usec / (uint64_t)1000000);
      stv.microseconds = (integer_t)(k_usec % (uint64_t)1000000);
      utv.seconds = (integer_t)(u_usec / (uint64_t)1000000);
      utv.microseconds = (integer_t)(u_usec % (uint64_t)1000000);
    }

    if (flavor == TASK_BASIC_INFO) {
      struct task_basic_info *info =
          (struct task_basic_info *)(void *)task_info_out;
      info->suspend_count = 0;
      info->virtual_size = (vm_size_t)virt_bytes;
      info->resident_size = (vm_size_t)res_bytes;
      info->user_time = utv;
      info->system_time = stv;
      info->policy = 0;
      *task_info_outCnt = TASK_BASIC_INFO_COUNT;
    } else {
      struct mach_task_basic_info *minfo =
          (struct mach_task_basic_info *)(void *)task_info_out;
      minfo->virtual_size = (mach_vm_size_t)virt_bytes;
      minfo->resident_size = (mach_vm_size_t)res_bytes;
      minfo->resident_size_max = (mach_vm_size_t)res_max_bytes;
      minfo->user_time = utv;
      minfo->system_time = stv;
      minfo->policy = 0;
      minfo->suspend_count = 0;
      *task_info_outCnt = MACH_TASK_BASIC_INFO_COUNT;
    }
    return KERN_SUCCESS;
  }
#else
  (void)target_task;
  (void)flavor;
  (void)task_info_out;
  (void)task_info_outCnt;
#endif
  errno = ENOSYS;
  return -1;
}

/**
 * @brief Polyfill for mach_task_self.
 */
task_t mach_task_self(void) {
#if defined(_WIN32)
  return (task_t)-1;
#else
  return 0;
#endif
}

/**
 * @brief Polyfill for task_for_pid opening a process handle by PID.
 * @return KERN_SUCCESS on success, or -1 on error with errno set.
 */
kern_return_t task_for_pid(mach_port_t target_tport, int pid, mach_port_t *t) {
#if defined(_WIN32)
  HANDLE hProcess;
  if (!t || target_tport == 0) {
    errno = EINVAL;
    return -1;
  }
  hProcess = MACOS_MACH_MOCK_OpenProcess(
      PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, 0, (DWORD)pid);
  if (hProcess) {
    *t = (mach_port_t)(size_t)hProcess;
    return KERN_SUCCESS;
  }
#else
  (void)target_tport;
  (void)pid;
  (void)t;
#endif
  errno = ENOSYS;
  return -1;
}

#endif /* !__APPLE__ */
/** @brief Typedef make_iso_compilers_happy_tu_macos_mach. */
typedef int make_iso_compilers_happy_tu_macos_mach;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_24. */
typedef int make_iso_compilers_happy_mega_batch2_24;
