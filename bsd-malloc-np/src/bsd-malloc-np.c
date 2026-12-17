#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/**
 * @file bsd-malloc-np.c
 * @brief Implementation of BSD/jemalloc malloc_np.h polyfills.
 */

/* clang-format off */
#include "bsd-malloc-np.h"
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
/* clang-format on */

#if defined(_WIN32) || defined(_WIN64)

typedef unsigned long WIN_DWORD;
typedef void *WIN_HANDLE;
typedef const char *WIN_LPCSTR;
typedef struct HINSTANCE__ *WIN_HINSTANCE;
typedef WIN_HINSTANCE WIN_HMODULE;
typedef int(__stdcall *WIN_FARPROC)(void);

#pragma pack(push, 8)
typedef struct _PROCESS_MEMORY_COUNTERS {
  WIN_DWORD cb;
  WIN_DWORD PageFaultCount;
  size_t PeakWorkingSetSize;
  size_t WorkingSetSize;
  size_t QuotaPeakPagedPoolUsage;
  size_t QuotaPagedPoolUsage;
  size_t QuotaPeakNonPagedPoolUsage;
  size_t QuotaNonPagedPoolUsage;
  size_t PagefileUsage;
  size_t PeakPagefileUsage;
} PROCESS_MEMORY_COUNTERS;
#pragma pack(pop)

#if defined(__GNUC__) || defined(__clang__)
__extension__ typedef unsigned long long bsd_malloc_u64;
#elif defined(_MSC_VER) || defined(__WATCOMC__)
typedef unsigned __int64 bsd_malloc_u64;
#else
typedef unsigned long long bsd_malloc_u64;
#endif

typedef struct _MEMORYSTATUSEX {
  WIN_DWORD dwLength;
  WIN_DWORD dwMemoryLoad;
  bsd_malloc_u64 ullTotalPhys;
  bsd_malloc_u64 ullAvailPhys;
  bsd_malloc_u64 ullTotalPageFile;
  bsd_malloc_u64 ullAvailPageFile;
  bsd_malloc_u64 ullTotalVirtual;
  bsd_malloc_u64 ullAvailVirtual;
  bsd_malloc_u64 ullAvailExtendedVirtual;
} MEMORYSTATUSEX;

#ifdef __cplusplus
extern "C" {
#endif

__declspec(dllimport) WIN_HANDLE __stdcall GetCurrentProcess(void);
__declspec(dllimport) int __stdcall
GlobalMemoryStatusEx(MEMORYSTATUSEX *lpBuffer);
__declspec(dllimport) WIN_HMODULE __stdcall
GetModuleHandleA(WIN_LPCSTR lpModuleName);
__declspec(dllimport) WIN_HMODULE __stdcall
LoadLibraryA(WIN_LPCSTR lpLibFileName);
__declspec(dllimport) WIN_FARPROC __stdcall
GetProcAddress(WIN_HMODULE hModule, WIN_LPCSTR lpProcName);

#ifdef __cplusplus
}
#endif

#ifndef BSD_MALLOC_NP_MOCK_GetCurrentProcess
#define BSD_MALLOC_NP_MOCK_GetCurrentProcess GetCurrentProcess
#endif
#ifndef BSD_MALLOC_NP_MOCK_GlobalMemoryStatusEx
#define BSD_MALLOC_NP_MOCK_GlobalMemoryStatusEx GlobalMemoryStatusEx
#endif
#ifndef BSD_MALLOC_NP_MOCK_GetModuleHandleA
#define BSD_MALLOC_NP_MOCK_GetModuleHandleA GetModuleHandleA
#endif
#ifndef BSD_MALLOC_NP_MOCK_LoadLibraryA
#define BSD_MALLOC_NP_MOCK_LoadLibraryA LoadLibraryA
#endif
#ifndef BSD_MALLOC_NP_MOCK_GetProcAddress
#define BSD_MALLOC_NP_MOCK_GetProcAddress GetProcAddress
#endif

#ifndef BSD_MALLOC_NP_MOCK_FMT_FAIL
/** @brief Test hook for simulating sprintf/sprintf_s formatting failures. */
#define BSD_MALLOC_NP_MOCK_FMT_FAIL 0
#endif

typedef int(__stdcall *GetProcessMemoryInfo_t)(WIN_HANDLE,
                                               PROCESS_MEMORY_COUNTERS *,
                                               WIN_DWORD);

/* Fallback macro for C89 64-bit int formatting */
#if defined(_MSC_VER)
#define U64_FMT "%I64u"
#define U64_CAST(x) ((bsd_malloc_u64)(x))
#else
#define U64_FMT "%.0f"
#define U64_CAST(x) ((double)(x))
#endif

/**
 * @brief Internal Windows implementation of je_malloc_stats_print.
 * @param[in] write_cb Callback function to write output strings, or NULL.
 * @param[in] cbopaque Opaque context pointer passed to write_cb.
 * @param[in] opts Formatting options string (optional).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 *         AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED on formatting failure.
 */
static NO_DISCARD auto_win_msvc_error_t je_malloc_stats_print_win_impl(
    void (*write_cb)(void *, const char *), void *cbopaque, const char *opts) {
  char buf[1024];
  int fmt_len;
  PROCESS_MEMORY_COUNTERS pmc;
  MEMORYSTATUSEX memex;
  WIN_HMODULE hPsapi;
  WIN_HMODULE hKernel32;
  GetProcessMemoryInfo_t pGetProcessMemoryInfo = NULL;

  (void)opts;

  if (!write_cb) {
    return AUTO_WIN_MSVC_SUCCESS;
  }

  write_cb(cbopaque, "___ Begin Windows Native Memory Stats ___\n");

  /* Try Kernel32 first (Windows 7+ K32GetProcessMemoryInfo), then fallback to
   * psapi.dll */
  hKernel32 = BSD_MALLOC_NP_MOCK_GetModuleHandleA("kernel32.dll");
  if (hKernel32) {
    pGetProcessMemoryInfo =
        (GetProcessMemoryInfo_t)(size_t)BSD_MALLOC_NP_MOCK_GetProcAddress(
            hKernel32, "K32GetProcessMemoryInfo");
  }
  if (!pGetProcessMemoryInfo) {
    hPsapi = BSD_MALLOC_NP_MOCK_GetModuleHandleA("psapi.dll");
    if (!hPsapi) {
      hPsapi = BSD_MALLOC_NP_MOCK_LoadLibraryA("psapi.dll");
    }
    if (hPsapi) {
      pGetProcessMemoryInfo =
          (GetProcessMemoryInfo_t)(size_t)BSD_MALLOC_NP_MOCK_GetProcAddress(
              hPsapi, "GetProcessMemoryInfo");
    }
  }

  if (pGetProcessMemoryInfo) {
    pmc.cb = sizeof(PROCESS_MEMORY_COUNTERS);
    if (pGetProcessMemoryInfo(BSD_MALLOC_NP_MOCK_GetCurrentProcess(), &pmc,
                              pmc.cb)) {
#if defined(_MSC_VER)
      fmt_len = sprintf_s(buf, sizeof(buf),
#else
      fmt_len = sprintf(buf,
#endif
                          "Process Memory:\n"
                          "  WorkingSetSize: %lu\n"
                          "  PeakWorkingSetSize: %lu\n"
                          "  PagefileUsage: %lu\n"
                          "  PeakPagefileUsage: %lu\n"
                          "  PageFaultCount: %lu\n",
                          (unsigned long)pmc.WorkingSetSize,
                          (unsigned long)pmc.PeakWorkingSetSize,
                          (unsigned long)pmc.PagefileUsage,
                          (unsigned long)pmc.PeakPagefileUsage,
                          (unsigned long)pmc.PageFaultCount);
      if (fmt_len < 0 || BSD_MALLOC_NP_MOCK_FMT_FAIL == 1) {
        return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
      }
      write_cb(cbopaque, buf);
    }
  }

  memex.dwLength = sizeof(memex);
  if (BSD_MALLOC_NP_MOCK_GlobalMemoryStatusEx(&memex)) {
#if defined(_MSC_VER)
    fmt_len = sprintf_s(
        buf, sizeof(buf),
#else
    fmt_len = sprintf(
        buf,
#endif
        "System Memory:\n"
        "  MemoryLoad: %lu%%\n"
        "  TotalPhys: " U64_FMT "\n"
        "  AvailPhys: " U64_FMT "\n"
        "  TotalPageFile: " U64_FMT "\n"
        "  AvailPageFile: " U64_FMT "\n"
        "  TotalVirtual: " U64_FMT "\n"
        "  AvailVirtual: " U64_FMT "\n",
        (unsigned long)memex.dwMemoryLoad, U64_CAST(memex.ullTotalPhys),
        U64_CAST(memex.ullAvailPhys), U64_CAST(memex.ullTotalPageFile),
        U64_CAST(memex.ullAvailPageFile), U64_CAST(memex.ullTotalVirtual),
        U64_CAST(memex.ullAvailVirtual));
    if (fmt_len < 0 || BSD_MALLOC_NP_MOCK_FMT_FAIL == 2) {
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    write_cb(cbopaque, buf);
  }

  write_cb(cbopaque, "___ End Windows Native Memory Stats ___\n");
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief jemalloc stats print polyfill function.
 */
void je_malloc_stats_print(void (*write_cb)(void *, const char *),
                           void *cbopaque, const char *opts) {
  auto_win_msvc_error_t rc;

  rc = je_malloc_stats_print_win_impl(write_cb, cbopaque, opts);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
  }
}
#else
/**
 * @brief jemalloc stats print fallback function for non-Windows platforms.
 */
void je_malloc_stats_print(void (*write_cb)(void *, const char *),
                           void *cbopaque, const char *opts) {
  (void)opts;

  if (!write_cb) {
    return;
  }

  write_cb(cbopaque, "___ Begin Fallback Memory Stats ___\n");
  write_cb(cbopaque, "Process Memory:\n  WorkingSetSize: 0\n");
  write_cb(cbopaque, "___ End Fallback Memory Stats ___\n");
}
#endif

/**
 * @brief Validates or initializes the bsd-malloc-np module.
 */
NO_DISCARD auto_win_msvc_error_t bsd_malloc_np_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_bsd_malloc_np. */
typedef int make_iso_compilers_happy_tu_bsd_malloc_np;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_1. */
typedef int make_iso_compilers_happy_mega_batch2_1;
