#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/**
 * @file bsd-sys-cpuset.c
 * @brief Implementation of BSD <sys/cpuset.h> affinity polyfills.
 */

/* clang-format off */
#include "bsd-sys-cpuset.h"
#include <errno.h>
#include <stddef.h>
#if defined(_MSC_VER) || defined(__MINGW32__)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#endif
/* clang-format on */

#if defined(_MSC_VER) || defined(__MINGW32__)

#ifndef BSD_SYS_CPUSET_MOCK_GetCurrentProcess
#define BSD_SYS_CPUSET_MOCK_GetCurrentProcess GetCurrentProcess
#endif
#ifndef BSD_SYS_CPUSET_MOCK_GetCurrentThread
#define BSD_SYS_CPUSET_MOCK_GetCurrentThread GetCurrentThread
#endif
#ifndef BSD_SYS_CPUSET_MOCK_GetProcessAffinityMask
#define BSD_SYS_CPUSET_MOCK_GetProcessAffinityMask GetProcessAffinityMask
#endif
#ifndef BSD_SYS_CPUSET_MOCK_SetProcessAffinityMask
#define BSD_SYS_CPUSET_MOCK_SetProcessAffinityMask SetProcessAffinityMask
#endif
#ifndef BSD_SYS_CPUSET_MOCK_SetThreadAffinityMask
#define BSD_SYS_CPUSET_MOCK_SetThreadAffinityMask SetThreadAffinityMask
#endif
#ifndef BSD_SYS_CPUSET_MOCK_OpenProcess
#define BSD_SYS_CPUSET_MOCK_OpenProcess OpenProcess
#endif
#ifndef BSD_SYS_CPUSET_MOCK_OpenThread
#define BSD_SYS_CPUSET_MOCK_OpenThread OpenThread
#endif
#ifndef BSD_SYS_CPUSET_MOCK_CloseHandle
#define BSD_SYS_CPUSET_MOCK_CloseHandle CloseHandle
#endif

/**
 * @brief Helper to convert a Windows affinity mask to a cpuset_t.
 * @param mask The Windows affinity mask.
 * @param[out] set Pointer to the cpuset_t to populate.
 */
static void convert_mask_to_cpuset(DWORD_PTR mask, cpuset_t *set) {
  CPU_ZERO(set);
  set->__bits[0] = (unsigned long)mask;
#if defined(_WIN64)
  set->__bits[1] = (unsigned long)(mask >> 32);
#endif
}

/**
 * @brief Helper to convert a cpuset_t to a Windows affinity mask.
 * @param[in] set Pointer to the cpuset_t.
 * @param[out] out_mask Receives the constructed Windows affinity mask.
 * @return AUTO_WIN_MSVC_SUCCESS on non-zero mask, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if empty.
 */
static NO_DISCARD auto_win_msvc_error_t
convert_cpuset_to_mask(const cpuset_t *set, DWORD_PTR *out_mask) {
  DWORD_PTR m;
#if defined(_WIN64)
  m = ((DWORD_PTR)set->__bits[0]) | (((DWORD_PTR)set->__bits[1]) << 32);
#else
  m = (DWORD_PTR)set->__bits[0];
#endif
  *out_mask = m;
  return (m != 0) ? AUTO_WIN_MSVC_SUCCESS
                  : AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
}

/**
 * @brief Get CPU affinity mask on Windows.
 * @param[in] level The cpulevel_t selector.
 * @param[in] which The cpuwhich_t target selector.
 * @param[in] id The target id_t.
 * @param[in] setsize Size of mask in bytes.
 * @param[out] mask Pointer to cpuset_t receiving the affinity mask.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an auto_win_msvc_error_t code
 *         with errno set on failure.
 */
static NO_DISCARD auto_win_msvc_error_t
cpuset_getaffinity_impl(cpulevel_t level, cpuwhich_t which, id_t id,
                        size_t setsize, cpuset_t *mask) {
  HANDLE hProcess = NULL;
  HANDLE hThread = NULL;
  DWORD_PTR processAffinityMask = 0;
  DWORD_PTR systemAffinityMask = 0;
  auto_win_msvc_error_t rc;

  if (!mask || setsize < sizeof(cpuset_t)) {
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  if (level == CPU_LEVEL_ROOT) {
    if (BSD_SYS_CPUSET_MOCK_GetProcessAffinityMask(
            BSD_SYS_CPUSET_MOCK_GetCurrentProcess(), &processAffinityMask,
            &systemAffinityMask)) {
      convert_mask_to_cpuset(systemAffinityMask, mask);
      return AUTO_WIN_MSVC_SUCCESS;
    }
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }

  if (level == CPU_LEVEL_CPUSET || level == CPU_LEVEL_WHICH) {
    if (which == CPU_WHICH_PID || which == CPU_WHICH_CPUSET ||
        which == CPU_WHICH_JAIL || which == CPU_WHICH_DOMAIN) {
      if (id == -1 || id == 0) {
        hProcess = BSD_SYS_CPUSET_MOCK_GetCurrentProcess();
      } else {
        hProcess = BSD_SYS_CPUSET_MOCK_OpenProcess(PROCESS_QUERY_INFORMATION,
                                                   FALSE, (DWORD)id);
        if (!hProcess) {
          errno = ESRCH;
          return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
        }
      }

      if (BSD_SYS_CPUSET_MOCK_GetProcessAffinityMask(
              hProcess, &processAffinityMask, &systemAffinityMask)) {
        convert_mask_to_cpuset(processAffinityMask, mask);
        rc = AUTO_WIN_MSVC_SUCCESS;
      } else {
        errno = EINVAL;
        rc = AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
      }
      if (hProcess != BSD_SYS_CPUSET_MOCK_GetCurrentProcess()) {
        if (!BSD_SYS_CPUSET_MOCK_CloseHandle(hProcess)) {
          errno = EINVAL;
          rc = AUTO_WIN_MSVC_FIRST_ERR(rc, AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED);
        }
      }
      return rc;
    } else if (which == CPU_WHICH_TID || which == CPU_WHICH_ITHREAD ||
               which == CPU_WHICH_IRQ || which == CPU_WHICH_INTRHANDLER) {
      if (id == -1 || id == 0) {
        hThread = BSD_SYS_CPUSET_MOCK_GetCurrentThread();
      } else {
        hThread = BSD_SYS_CPUSET_MOCK_OpenThread(THREAD_QUERY_INFORMATION |
                                                     THREAD_SET_INFORMATION,
                                                 FALSE, (DWORD)id);
        if (!hThread) {
          errno = ESRCH;
          return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
        }
      }

      processAffinityMask =
          BSD_SYS_CPUSET_MOCK_SetThreadAffinityMask(hThread, 1);
      if (processAffinityMask == 0) {
        errno = EINVAL;
        rc = AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
      } else if (BSD_SYS_CPUSET_MOCK_SetThreadAffinityMask(
                     hThread, processAffinityMask) == 0) {
        errno = EINVAL;
        rc = AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
      } else {
        convert_mask_to_cpuset(processAffinityMask, mask);
        rc = AUTO_WIN_MSVC_SUCCESS;
      }

      if (hThread != BSD_SYS_CPUSET_MOCK_GetCurrentThread()) {
        if (!BSD_SYS_CPUSET_MOCK_CloseHandle(hThread)) {
          errno = EINVAL;
          rc = AUTO_WIN_MSVC_FIRST_ERR(rc, AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED);
        }
      }
      return rc;
    }
  }

  errno = ENOSYS;
  return AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED;
}

/**
 * @brief Set CPU affinity mask on Windows.
 * @param[in] level The cpulevel_t selector.
 * @param[in] which The cpuwhich_t target selector.
 * @param[in] id The target id_t.
 * @param[in] setsize Size of mask in bytes.
 * @param[in] mask Pointer to cpuset_t specifying the new affinity mask.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an auto_win_msvc_error_t code
 *         with errno set on failure.
 */
static NO_DISCARD auto_win_msvc_error_t
cpuset_setaffinity_impl(cpulevel_t level, cpuwhich_t which, id_t id,
                        size_t setsize, const cpuset_t *mask) {
  HANDLE hProcess = NULL;
  HANDLE hThread = NULL;
  DWORD_PTR newAffinity = 0;
  auto_win_msvc_error_t rc;

  if (!mask || setsize < sizeof(cpuset_t)) {
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  rc = convert_cpuset_to_mask(mask, &newAffinity);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = EINVAL;
    return rc;
  }

  if (level == CPU_LEVEL_ROOT) {
    errno = EPERM;
    return AUTO_WIN_MSVC_ERROR_PERMISSION_DENIED;
  }

  if (level == CPU_LEVEL_CPUSET || level == CPU_LEVEL_WHICH) {
    if (which == CPU_WHICH_PID || which == CPU_WHICH_CPUSET ||
        which == CPU_WHICH_JAIL || which == CPU_WHICH_DOMAIN) {
      if (id == -1 || id == 0) {
        hProcess = BSD_SYS_CPUSET_MOCK_GetCurrentProcess();
      } else {
        hProcess = BSD_SYS_CPUSET_MOCK_OpenProcess(PROCESS_SET_INFORMATION,
                                                   FALSE, (DWORD)id);
        if (!hProcess) {
          errno = ESRCH;
          return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
        }
      }

      if (BSD_SYS_CPUSET_MOCK_SetProcessAffinityMask(hProcess, newAffinity)) {
        rc = AUTO_WIN_MSVC_SUCCESS;
      } else {
        errno = EINVAL;
        rc = AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
      }
      if (hProcess != BSD_SYS_CPUSET_MOCK_GetCurrentProcess()) {
        if (!BSD_SYS_CPUSET_MOCK_CloseHandle(hProcess)) {
          errno = EINVAL;
          rc = AUTO_WIN_MSVC_FIRST_ERR(rc, AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED);
        }
      }
      return rc;
    } else if (which == CPU_WHICH_TID || which == CPU_WHICH_ITHREAD ||
               which == CPU_WHICH_IRQ || which == CPU_WHICH_INTRHANDLER) {
      if (id == -1 || id == 0) {
        hThread = BSD_SYS_CPUSET_MOCK_GetCurrentThread();
      } else {
        hThread = BSD_SYS_CPUSET_MOCK_OpenThread(THREAD_SET_INFORMATION |
                                                     THREAD_QUERY_INFORMATION,
                                                 FALSE, (DWORD)id);
        if (!hThread) {
          errno = ESRCH;
          return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
        }
      }

      if (BSD_SYS_CPUSET_MOCK_SetThreadAffinityMask(hThread, newAffinity) !=
          0) {
        rc = AUTO_WIN_MSVC_SUCCESS;
      } else {
        errno = EINVAL;
        rc = AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
      }
      if (hThread != BSD_SYS_CPUSET_MOCK_GetCurrentThread()) {
        if (!BSD_SYS_CPUSET_MOCK_CloseHandle(hThread)) {
          errno = EINVAL;
          rc = AUTO_WIN_MSVC_FIRST_ERR(rc, AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED);
        }
      }
      return rc;
    }
  }

  errno = ENOSYS;
  return AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED;
}

#else

/**
 * @brief Helper to convert a cpuset_t to a mask.
 * @param[in] set Pointer to cpuset_t.
 * @param[out] out_mask Receives the affinity mask.
 * @return AUTO_WIN_MSVC_SUCCESS on non-zero mask, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if empty.
 */
static NO_DISCARD auto_win_msvc_error_t
convert_cpuset_to_mask(const cpuset_t *set, unsigned long *out_mask) {
  *out_mask = set->__bits[0];
  return (*out_mask != 0UL) ? AUTO_WIN_MSVC_SUCCESS
                            : AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
}

/**
 * @brief Fallback cpuset_getaffinity implementation for non-Windows platforms.
 * @param[in] level The cpulevel_t selector.
 * @param[in] which The cpuwhich_t target selector.
 * @param[in] id The target id_t.
 * @param[in] setsize Size of mask in bytes.
 * @param[out] mask Pointer to cpuset_t receiving the affinity mask.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an auto_win_msvc_error_t code
 *         with errno set on failure.
 */
static NO_DISCARD auto_win_msvc_error_t
cpuset_getaffinity_impl(cpulevel_t level, cpuwhich_t which, id_t id,
                        size_t setsize, cpuset_t *mask) {
  if (which < 0 || id == (id_t)-2) {
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  if (!mask || setsize < sizeof(cpuset_t)) {
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  if (level == CPU_LEVEL_ROOT || level == CPU_LEVEL_CPUSET ||
      level == CPU_LEVEL_WHICH) {
    CPU_ZERO(mask);
    mask->__bits[0] |= 1UL;
    return AUTO_WIN_MSVC_SUCCESS;
  }
  errno = ENOSYS;
  return AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED;
}

/**
 * @brief Fallback cpuset_setaffinity implementation for non-Windows platforms.
 * @param[in] level The cpulevel_t selector.
 * @param[in] which The cpuwhich_t target selector.
 * @param[in] id The target id_t.
 * @param[in] setsize Size of mask in bytes.
 * @param[in] mask Pointer to cpuset_t specifying the new affinity mask.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an auto_win_msvc_error_t code
 *         with errno set on failure.
 */
static NO_DISCARD auto_win_msvc_error_t
cpuset_setaffinity_impl(cpulevel_t level, cpuwhich_t which, id_t id,
                        size_t setsize, const cpuset_t *mask) {
  unsigned long mask_val = 0UL;
  auto_win_msvc_error_t mrc;
  if (which < 0 || id == (id_t)-2) {
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  if (!mask || setsize < sizeof(cpuset_t)) {
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  mrc = convert_cpuset_to_mask(mask, &mask_val);
  if (mrc != AUTO_WIN_MSVC_SUCCESS) {
    errno = EINVAL;
    return mrc;
  }
  if (level == CPU_LEVEL_ROOT) {
    errno = EPERM;
    return AUTO_WIN_MSVC_ERROR_PERMISSION_DENIED;
  }
  if (level == CPU_LEVEL_CPUSET || level == CPU_LEVEL_WHICH) {
    return AUTO_WIN_MSVC_SUCCESS;
  }
  errno = ENOSYS;
  return AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED;
}

#endif

/**
 * @brief Get CPU affinity mask.
 */
int cpuset_getaffinity(cpulevel_t level, cpuwhich_t which, id_t id,
                       size_t setsize, cpuset_t *mask) {
  auto_win_msvc_error_t rc;

  rc = cpuset_getaffinity_impl(level, which, id, setsize, mask);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return -1;
  }
  return 0;
}

/**
 * @brief Set CPU affinity mask.
 */
int cpuset_setaffinity(cpulevel_t level, cpuwhich_t which, id_t id,
                       size_t setsize, const cpuset_t *mask) {
  auto_win_msvc_error_t rc;

  rc = cpuset_setaffinity_impl(level, which, id, setsize, mask);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return -1;
  }
  return 0;
}

/**
 * @brief Initializes and validates the bsd-sys-cpuset module.
 */
NO_DISCARD auto_win_msvc_error_t bsd_sys_cpuset_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_bsd_sys_cpuset. */
typedef auto_win_msvc_error_t make_iso_compilers_happy_tu_bsd_sys_cpuset;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_5. */
typedef int make_iso_compilers_happy_mega_batch2_5;
