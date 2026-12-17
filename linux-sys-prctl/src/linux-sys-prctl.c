/**
 * @file linux-sys-prctl.c
 * @brief Portability implementation for linux-sys-prctl.c (linux-sys-prctl).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/* clang-format off */
#include "linux-sys-prctl.h"
#include <errno.h>
#include <stdarg.h>
#include <stddef.h>
#include <string.h>
/* clang-format on */

#ifndef ENOSYS
/** @brief Macro ENOSYS. */
#define ENOSYS 38
#endif

#if defined(_MSC_VER) && !defined(__clang__)

typedef unsigned long DWORD;
typedef const char *LPCSTR;
typedef void *HANDLE;
typedef const wchar_t *PCWSTR;
typedef long HRESULT;
typedef struct HINSTANCE__ *HINSTANCE;
typedef HINSTANCE HMODULE;
typedef unsigned int UINT;
typedef int(__stdcall *FARPROC)(void);
typedef unsigned long ULONG_PTR;
typedef void *PVOID;
typedef unsigned long ULONG;
typedef long NTSTATUS;
typedef ULONG *PULONG;

#define CP_UTF8 65001
#define PROCESS_DUP_HANDLE 0x0040
#define SYNCHRONIZE 0x00100000L
#define DUPLICATE_SAME_ACCESS 0x00000002
#define JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE 0x00002000

#pragma pack(push, 8)
typedef struct tagTHREADNAME_INFO {
  DWORD dwType;
  LPCSTR szName;
  DWORD dwThreadID;
  DWORD dwFlags;
} THREADNAME_INFO;

typedef struct _PROCESS_BASIC_INFORMATION {
  PVOID Reserved1;
  PVOID PebBaseAddress;
  PVOID Reserved2[2];
  ULONG_PTR UniqueProcessId;
  ULONG_PTR InheritedFromUniqueProcessId;
} PROCESS_BASIC_INFORMATION;

#if defined(_MSC_VER)
typedef __int64 prctl_i64;
typedef unsigned __int64 prctl_u64;
#elif defined(__GNUC__) || defined(__clang__)
__extension__ typedef long long prctl_i64;
__extension__ typedef unsigned long long prctl_u64;
#else
typedef long prctl_i64;
typedef unsigned long prctl_u64;
#endif

typedef union _LARGE_INTEGER {
  struct {
    DWORD LowPart;
    long HighPart;
  } u;
  prctl_i64 QuadPart;
} LARGE_INTEGER;

typedef struct _JOBOBJECT_BASIC_LIMIT_INFORMATION {
  LARGE_INTEGER PerProcessUserTimeLimit;
  LARGE_INTEGER PerJobUserTimeLimit;
  DWORD LimitFlags;
  size_t MinimumWorkingSetSize;
  size_t MaximumWorkingSetSize;
  DWORD ActiveProcessLimit;
  ULONG_PTR Affinity;
  DWORD PriorityClass;
  DWORD SchedulingClass;
} JOBOBJECT_BASIC_LIMIT_INFORMATION;

typedef struct _IO_COUNTERS {
  prctl_u64 ReadOperationCount;
  prctl_u64 WriteOperationCount;
  prctl_u64 OtherOperationCount;
  prctl_u64 ReadTransferCount;
  prctl_u64 WriteTransferCount;
  prctl_u64 OtherTransferCount;
} IO_COUNTERS;

typedef struct _JOBOBJECT_EXTENDED_LIMIT_INFORMATION {
  JOBOBJECT_BASIC_LIMIT_INFORMATION BasicLimitInformation;
  IO_COUNTERS IoInfo;
  size_t ProcessMemoryLimit;
  size_t JobMemoryLimit;
  size_t PeakProcessMemoryUsed;
  size_t PeakJobMemoryUsed;
} JOBOBJECT_EXTENDED_LIMIT_INFORMATION;
#pragma pack(pop)

typedef enum _JOBOBJECTINFOCLASS {
  JobObjectExtendedLimitInformation = 9
} JOBOBJECTINFOCLASS;

typedef HRESULT(__stdcall *SetThreadDescription_t)(HANDLE, PCWSTR);
typedef NTSTATUS(__stdcall *NtQueryInformationProcess_t)(HANDLE, ULONG, PVOID,
                                                         ULONG, PULONG);
typedef HANDLE(__stdcall *OpenProcess_t)(DWORD, int, DWORD);
typedef HANDLE(__stdcall *CreateJobObjectA_t)(PVOID, LPCSTR);
typedef int(__stdcall *SetInformationJobObject_t)(HANDLE, JOBOBJECTINFOCLASS,
                                                  PVOID, DWORD);
typedef int(__stdcall *AssignProcessToJobObject_t)(HANDLE, HANDLE);
typedef int(__stdcall *DuplicateHandle_t)(HANDLE, HANDLE, HANDLE, HANDLE *,
                                          DWORD, int, DWORD);
typedef int(__stdcall *CloseHandle_t)(HANDLE);
typedef HANDLE(__stdcall *GetCurrentProcess_t)(void);

__declspec(dllimport) HMODULE __stdcall GetModuleHandleA(LPCSTR lpModuleName);
__declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE hModule,
                                                       LPCSTR lpProcName);
__declspec(dllimport) HANDLE __stdcall GetCurrentThread(void);
__declspec(dllimport) int __stdcall
MultiByteToWideChar(UINT CodePage, DWORD dwFlags, LPCSTR lpMultiByteStr,
                    int cbMultiByte, wchar_t *lpWideCharStr, int cchWideChar);
__declspec(dllimport) void __stdcall
RaiseException(DWORD dwExceptionCode, DWORD dwExceptionFlags,
               DWORD nNumberOfArguments, const ULONG_PTR *lpArguments);

/** @brief Internal state tracking whether pdeathsig job was assigned. */
static int g_pdeathsig_assigned = 0;
/** @brief Currently configured parent death signal number. */
static int g_pdeathsig_signum = 0;

/**
 * @brief Internal error-returning implementation of prctl on MSVC Windows.
 * @param[in] option The operation to perform.
 * @param[in] ap Variable argument list positioned after option.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code with errno set on
 *         failure.
 */
static NO_DISCARD auto_win_msvc_error_t prctl_win_va_impl(int option,
                                                          va_list ap) {
  if (option == PR_SET_NAME) {
    char *name;
    HMODULE hKernel32;
    name = va_arg(ap, char *);

    if (name == NULL) {
      errno = EINVAL;
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }

    hKernel32 = GetModuleHandleA("kernel32.dll");
    if (hKernel32) {
      SetThreadDescription_t pSetThreadDescription =
          (SetThreadDescription_t)(size_t)GetProcAddress(
              hKernel32, "SetThreadDescription");
      if (pSetThreadDescription) {
        wchar_t wname[1024];
        int mb_res = MultiByteToWideChar(CP_UTF8, 0, name, -1, wname, 1024);
        if (mb_res == 0) {
          errno = EINVAL;
          return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
        }
        if (pSetThreadDescription(GetCurrentThread(), wname) < 0) {
          errno = EINVAL;
          return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
        }
        return AUTO_WIN_MSVC_SUCCESS;
      }
    }

#if !defined(_WIN64) || defined(_MSC_VER)
    {
      THREADNAME_INFO info;
      info.dwType = 0x1000;
      info.szName = name;
      info.dwThreadID = (DWORD)-1;
      info.dwFlags = 0;
      __try {
        RaiseException(0x406D1388, 0, sizeof(info) / sizeof(ULONG_PTR),
                       (const ULONG_PTR *)&info);
      } __except (1) {
      }
    }
#endif
    return AUTO_WIN_MSVC_SUCCESS;
  }

  if (option == PR_SET_PDEATHSIG) {
    int sig;
    HMODULE hNtDll;
    HMODULE hKernel32;
    NtQueryInformationProcess_t pNtQueryInformationProcess;
    OpenProcess_t pOpenProcess;
    CreateJobObjectA_t pCreateJobObjectA;
    SetInformationJobObject_t pSetInformationJobObject;
    AssignProcessToJobObject_t pAssignProcessToJobObject;
    DuplicateHandle_t pDuplicateHandle;
    CloseHandle_t pCloseHandle;
    GetCurrentProcess_t pGetCurrentProcess;
    PROCESS_BASIC_INFORMATION pbi;
    ULONG retLen = 0;
    HANDLE hParent;
    HANDLE hJob;
    HANDLE hDup;
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION jeli;

    sig = va_arg(ap, int);

    g_pdeathsig_signum = sig;
    if (sig == 0) {
      return AUTO_WIN_MSVC_SUCCESS;
    }

    if (g_pdeathsig_assigned) {
      return AUTO_WIN_MSVC_SUCCESS;
    }

    hNtDll = GetModuleHandleA("ntdll.dll");
    hKernel32 = GetModuleHandleA("kernel32.dll");

    if (!hNtDll || !hKernel32) {
      errno = ENOSYS;
      return AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED;
    }

    pNtQueryInformationProcess =
        (NtQueryInformationProcess_t)(size_t)GetProcAddress(
            hNtDll, "NtQueryInformationProcess");
    pOpenProcess =
        (OpenProcess_t)(size_t)GetProcAddress(hKernel32, "OpenProcess");
    pCreateJobObjectA = (CreateJobObjectA_t)(size_t)GetProcAddress(
        hKernel32, "CreateJobObjectA");
    pSetInformationJobObject =
        (SetInformationJobObject_t)(size_t)GetProcAddress(
            hKernel32, "SetInformationJobObject");
    pAssignProcessToJobObject =
        (AssignProcessToJobObject_t)(size_t)GetProcAddress(
            hKernel32, "AssignProcessToJobObject");
    pDuplicateHandle =
        (DuplicateHandle_t)(size_t)GetProcAddress(hKernel32, "DuplicateHandle");
    pCloseHandle =
        (CloseHandle_t)(size_t)GetProcAddress(hKernel32, "CloseHandle");
    pGetCurrentProcess = (GetCurrentProcess_t)(size_t)GetProcAddress(
        hKernel32, "GetCurrentProcess");

    if (!pNtQueryInformationProcess || !pOpenProcess || !pCreateJobObjectA ||
        !pSetInformationJobObject || !pAssignProcessToJobObject ||
        !pDuplicateHandle || !pCloseHandle || !pGetCurrentProcess) {
      errno = ENOSYS;
      return AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED;
    }

    if (pNtQueryInformationProcess(pGetCurrentProcess(),
                                   0 /* ProcessBasicInformation */, &pbi,
                                   sizeof(pbi), &retLen) != 0) {
      errno = EINVAL;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }

    hParent = pOpenProcess(PROCESS_DUP_HANDLE | SYNCHRONIZE, 0,
                           (DWORD)pbi.InheritedFromUniqueProcessId);
    if (!hParent) {
      errno = EINVAL;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }

    hJob = pCreateJobObjectA(NULL, NULL);
    if (!hJob) {
      if (!pCloseHandle(hParent)) {
        /* Ignore secondary */
      }
      errno = ENOMEM;
      return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
    }

    memset(&jeli, 0, sizeof(jeli));
    jeli.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;

    if (!pSetInformationJobObject(hJob, JobObjectExtendedLimitInformation,
                                  &jeli, sizeof(jeli))) {
      if (!pCloseHandle(hJob)) { /* Ignore */
      }
      if (!pCloseHandle(hParent)) { /* Ignore */
      }
      errno = EINVAL;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }

    if (!pAssignProcessToJobObject(hJob, pGetCurrentProcess())) {
      if (!pCloseHandle(hJob)) { /* Ignore */
      }
      if (!pCloseHandle(hParent)) { /* Ignore */
      }
      errno = EINVAL;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }

    if (!pDuplicateHandle(pGetCurrentProcess(), hJob, hParent, &hDup, 0, 0,
                          DUPLICATE_SAME_ACCESS)) {
      if (!pCloseHandle(hJob)) { /* Ignore */
      }
      if (!pCloseHandle(hParent)) { /* Ignore */
      }
      errno = EINVAL;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }

    if (!pCloseHandle(hJob)) {
      if (!pCloseHandle(hParent)) { /* Ignore */
      }
      errno = EINVAL;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    if (!pCloseHandle(hParent)) {
      errno = EINVAL;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }

    g_pdeathsig_assigned = 1;
    return AUTO_WIN_MSVC_SUCCESS;
  }

  if (option == PR_GET_PDEATHSIG) {
    int *sig;
    sig = va_arg(ap, int *);

    if (!sig) {
      errno = EFAULT;
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }

    *sig = g_pdeathsig_signum;
    return AUTO_WIN_MSVC_SUCCESS;
  }

  errno = ENOSYS;
  return AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED;
}

/**
 * @brief Implements process control operations on MSVC Windows.
 */
int prctl(int option, ...) {
  va_list ap;
  auto_win_msvc_error_t rc;

  va_start(ap, option);
  rc = prctl_win_va_impl(option, ap);
  va_end(ap);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return -1;
  }
  return 0;
}

#elif defined(_WIN32)

/**
 * @brief Internal fallback prctl stub on non-MSVC Win32 toolchains.
 * @param[in] option The operation to perform.
 * @return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if option < 0, otherwise
 * AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED.
 */
static NO_DISCARD auto_win_msvc_error_t prctl_win_stub_impl(int option) {
  if (option < 0) {
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  errno = ENOSYS;
  return AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED;
}

/**
 * @brief Fallback process control stub on non-MSVC Win32 toolchains.
 */
int prctl(int option, ...) {
  auto_win_msvc_error_t rc;

  rc = prctl_win_stub_impl(option);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return -1;
  }
  return 0;
}

#endif

/**
 * @brief Initializes and validates the linux-sys-prctl module.
 */
NO_DISCARD auto_win_msvc_error_t linux_sys_prctl_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_linux_sys_prctl. */
typedef int make_iso_compilers_happy_tu_linux_sys_prctl;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_21. */
typedef int make_iso_compilers_happy_mega_batch2_21;
