/**
 * @file posix-mman.c
 * @brief Portability implementation for posix-mman.c (posix-mman).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__CYGWIN__)
/* posix-mman.c - Strict C89 Implementation */

/* clang-format off */
#include "posix-mman.h"
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#if !defined(_WIN32) && !defined(_MSC_VER)
#include <unistd.h>
#endif
#if defined(__linux__)
#include <sys/syscall.h>
#endif
#if defined(_WIN32) || defined(_WIN64)
#if defined(_MSC_VER) && _MSC_VER >= 1900
#include <../ucrt/io.h>
#else
#include <io.h>
#endif
#if defined(_MSC_VER)
#include <share.h>
#if _MSC_VER >= 1400
#include <crtdbg.h>
#endif
#endif
#elif defined(__MSDOS__) || defined(__WATCOMC__) || defined(__DOS__)
#include <io.h>
#include <sys/types.h>
#elif defined(__CYGWIN__)
#endif
/* clang-format on */

#if defined(_WIN32) || defined(_WIN64)

#ifndef SAFE_GET_OSFHANDLE
#define SAFE_GET_OSFHANDLE
#if defined(_MSC_VER) && _MSC_VER >= 1400
static void mman_null_invalid_param_handler(const wchar_t *expression,
                                            const wchar_t *function,
                                            const wchar_t *file,
                                            unsigned int line,
                                            uintptr_t pReserved) {
  if (expression || function || file || line || pReserved) {
  }
}
#endif
/**
 * @brief Safely retrieves the Win32 OS file handle for a CRT file descriptor.
 * @param[in] fd CRT file descriptor index.
 * @param[out] out_handle Receives the Win32 OS handle value on success.
 * @return AUTO_WIN_MSVC_SUCCESS on success,
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if fd is out of range, or
 * AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED if _get_osfhandle fails.
 */
static NO_DISCARD auto_win_msvc_error_t
safe_get_osfhandle(intptr_t fd, ptrdiff_t *out_handle) {
  ptrdiff_t h = -1;
  int saved_err = errno;
  if (fd < 0 || fd >= 2048) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
#if defined(_MSC_VER) && _MSC_VER >= 1400
  {
    _invalid_parameter_handler old =
        _set_invalid_parameter_handler(mman_null_invalid_param_handler);
    AUTO_WIN_MSVC_SUPPRESS_CRT_REPORT();
    h = (ptrdiff_t)_get_osfhandle((int)fd);
    _set_invalid_parameter_handler(old);
  }
#else
  h = (ptrdiff_t)_get_osfhandle((int)fd);
#endif
  errno = saved_err;
  if (h == (ptrdiff_t)-1) {
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }
  *out_handle = h;
  return AUTO_WIN_MSVC_SUCCESS;
}
#endif

/* Win32 Type Definitions without monolithic OS headers inflating binary size */
#if defined(_MSC_VER) && !defined(_WIN64)
#define WIN_STDCALL __stdcall
#else
#define WIN_STDCALL
#endif

typedef void *WIN_HANDLE;
typedef unsigned long WIN_DWORD;
typedef WIN_HANDLE WIN_LPVOID;
typedef const void *WIN_LPCVOID;
typedef unsigned int WIN_UINT;

/** \brief WIN_INVALID_HANDLE_VALUE macro. */
#define WIN_INVALID_HANDLE_VALUE ((WIN_HANDLE)(ptrdiff_t)-1)
#define WIN_PAGE_NOACCESS 0x01
#define WIN_PAGE_READONLY 0x02
#define WIN_PAGE_READWRITE 0x04
#define WIN_PAGE_WRITECOPY 0x08
#define WIN_PAGE_EXECUTE 0x10
#define WIN_PAGE_EXECUTE_READ 0x20
#define WIN_PAGE_EXECUTE_READWRITE 0x40
#define WIN_PAGE_EXECUTE_WRITECOPY 0x80
#define WIN_PAGE_GUARD 0x100

#define WIN_FILE_MAP_COPY 0x0001
#define WIN_FILE_MAP_WRITE 0x0002
#define WIN_FILE_MAP_READ 0x0004
#define WIN_FILE_MAP_EXECUTE 0x0020

#define WIN_MEM_COMMIT 0x1000

#define WIN_MAX_PATH 260

typedef struct _WIN_MEMORY_BASIC_INFORMATION {
  WIN_LPVOID BaseAddress;
  WIN_LPVOID AllocationBase;
  WIN_DWORD AllocationProtect;
  size_t RegionSize;
  WIN_DWORD State;
  WIN_DWORD Protect;
  WIN_DWORD Type;
} WIN_MEMORY_BASIC_INFORMATION;

typedef struct _WIN_SYSTEM_INFO {
  WIN_DWORD dwOemId;
  WIN_DWORD dwPageSize;
  WIN_LPVOID lpMinimumApplicationAddress;
  WIN_LPVOID lpMaximumApplicationAddress;
  size_t dwActiveProcessorMask;
  WIN_DWORD dwNumberOfProcessors;
  WIN_DWORD dwProcessorType;
  WIN_DWORD dwAllocationGranularity;
  unsigned short wProcessorLevel;
  unsigned short wProcessorRevision;
} WIN_SYSTEM_INFO;

typedef struct _WIN_MEMORY_RANGE_ENTRY {
  WIN_LPVOID VirtualAddress;
  size_t NumberOfBytes;
} WIN_MEMORY_RANGE_ENTRY;

typedef int(WIN_STDCALL *PrefetchVirtualMemory_t)(WIN_HANDLE, size_t,
                                                  WIN_MEMORY_RANGE_ENTRY *,
                                                  WIN_DWORD);

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(_WINBASE_)
#if defined(_MSC_VER)
__declspec(dllimport) void
    WIN_STDCALL GetSystemInfo(WIN_SYSTEM_INFO *lpSystemInfo);
__declspec(dllimport) size_t WIN_STDCALL
VirtualQuery(WIN_LPCVOID lpAddress, WIN_MEMORY_BASIC_INFORMATION *lpBuffer,
             size_t dwLength);
__declspec(dllimport) WIN_DWORD WIN_STDCALL
GetTempPathA(WIN_DWORD nBufferLength, char *lpBuffer);
__declspec(dllimport) WIN_DWORD WIN_STDCALL
GetTempFileNameA(const char *lpPathName, const char *lpPrefixString,
                 WIN_UINT uUnique, char *lpTempFileName);
__declspec(dllimport) WIN_HANDLE WIN_STDCALL
CreateFileMappingA(WIN_HANDLE hFile, WIN_LPVOID lpFileMappingAttributes,
                   WIN_DWORD flProtect, WIN_DWORD dwMaximumSizeHigh,
                   WIN_DWORD dwMaximumSizeLow, const char *lpName);
__declspec(dllimport) WIN_LPVOID WIN_STDCALL
MapViewOfFileEx(WIN_HANDLE hFileMappingObject, WIN_DWORD dwDesiredAccess,
                WIN_DWORD dwFileOffsetHigh, WIN_DWORD dwFileOffsetLow,
                size_t dwNumberOfBytesToMap, WIN_LPVOID lpBaseAddress);
__declspec(dllimport) int WIN_STDCALL
UnmapViewOfFile(WIN_LPCVOID lpBaseAddress);
__declspec(dllimport) int WIN_STDCALL
FlushViewOfFile(WIN_LPCVOID lpBaseAddress, size_t dwNumberOfBytesToFlush);
__declspec(dllimport) WIN_LPVOID WIN_STDCALL
VirtualAlloc(WIN_LPVOID lpAddress, size_t dwSize, WIN_DWORD flAllocationType,
             WIN_DWORD flProtect);
__declspec(dllimport) int WIN_STDCALL VirtualLock(WIN_LPVOID lpAddress,
                                                  size_t dwSize);
__declspec(dllimport) int WIN_STDCALL VirtualUnlock(WIN_LPVOID lpAddress,
                                                    size_t dwSize);
__declspec(dllimport) int WIN_STDCALL VirtualProtect(WIN_LPVOID lpAddress,
                                                     size_t dwSize,
                                                     WIN_DWORD flNewProtect,
                                                     WIN_DWORD *lpflOldProtect);
__declspec(dllimport) int WIN_STDCALL CloseHandle(WIN_HANDLE hObject);
__declspec(dllimport) void *WIN_STDCALL GetCurrentProcess(void);
__declspec(dllimport) void *WIN_STDCALL
GetModuleHandleA(const char *lpModuleName);
__declspec(dllimport) void *WIN_STDCALL GetProcAddress(void *hModule,
                                                       const char *lpProcName);
#else
/** \brief GetSystemInfo function. */
void WIN_STDCALL GetSystemInfo(WIN_SYSTEM_INFO *lpSystemInfo);
/** \brief VirtualQuery function. */
size_t WIN_STDCALL VirtualQuery(WIN_LPCVOID lpAddress,
                                WIN_MEMORY_BASIC_INFORMATION *lpBuffer,
                                size_t dwLength);
/** \brief GetTempPathA function. */
WIN_DWORD WIN_STDCALL GetTempPathA(WIN_DWORD nBufferLength, char *lpBuffer);
/** \brief GetTempFileNameA function. */
WIN_DWORD WIN_STDCALL GetTempFileNameA(const char *lpPathName,
                                       const char *lpPrefixString,
                                       WIN_UINT uUnique, char *lpTempFileName);
/** \brief CreateFileMappingA function. */
WIN_HANDLE WIN_STDCALL CreateFileMappingA(WIN_HANDLE hFile,
                                          WIN_LPVOID lpFileMappingAttributes,
                                          WIN_DWORD flProtect,
                                          WIN_DWORD dwMaximumSizeHigh,
                                          WIN_DWORD dwMaximumSizeLow,
                                          const char *lpName);
/** \brief MapViewOfFileEx function. */
WIN_LPVOID WIN_STDCALL MapViewOfFileEx(WIN_HANDLE hFileMappingObject,
                                       WIN_DWORD dwDesiredAccess,
                                       WIN_DWORD dwFileOffsetHigh,
                                       WIN_DWORD dwFileOffsetLow,
                                       size_t dwNumberOfBytesToMap,
                                       WIN_LPVOID lpBaseAddress);
/** \brief UnmapViewOfFile function. */
int WIN_STDCALL UnmapViewOfFile(WIN_LPCVOID lpBaseAddress);
/** \brief FlushViewOfFile function. */
int WIN_STDCALL FlushViewOfFile(WIN_LPCVOID lpBaseAddress,
                                size_t dwNumberOfBytesToFlush);
/** \brief VirtualAlloc function. */
WIN_LPVOID WIN_STDCALL VirtualAlloc(WIN_LPVOID lpAddress, size_t dwSize,
                                    WIN_DWORD flAllocationType,
                                    WIN_DWORD flProtect);
/** \brief VirtualLock function. */
int WIN_STDCALL VirtualLock(WIN_LPVOID lpAddress, size_t dwSize);
/** \brief VirtualUnlock function. */
int WIN_STDCALL VirtualUnlock(WIN_LPVOID lpAddress, size_t dwSize);
/** \brief VirtualProtect function. */
int WIN_STDCALL VirtualProtect(WIN_LPVOID lpAddress, size_t dwSize,
                               WIN_DWORD flNewProtect,
                               WIN_DWORD *lpflOldProtect);
/** \brief CloseHandle function. */
int WIN_STDCALL CloseHandle(WIN_HANDLE hObject);
/** \brief GetCurrentProcess function. */
void *WIN_STDCALL GetCurrentProcess(void);
/** \brief GetModuleHandleA function. */
void *WIN_STDCALL GetModuleHandleA(const char *lpModuleName);
/** \brief GetProcAddress function. */
void *WIN_STDCALL GetProcAddress(void *hModule, const char *lpProcName);
#endif
#endif /* !defined(_WINBASE_) */

#ifdef __cplusplus
}
#endif

/* Provide 64-bit int fallback for C89 */
#if defined(_MSC_VER) || defined(__WATCOMC__)
typedef unsigned __int64 posix_mman_uint64_t;
#elif defined(__GNUC__)
__extension__ typedef unsigned long long posix_mman_uint64_t;
#else
typedef unsigned long long posix_mman_uint64_t;
#endif

#if defined(_WINBASE_)
static void default_mman_sysinfo(WIN_SYSTEM_INFO *si) {
  GetSystemInfo((LPSYSTEM_INFO)(void *)si);
}
static size_t default_mman_vquery(WIN_LPCVOID addr,
                                  WIN_MEMORY_BASIC_INFORMATION *mbi,
                                  size_t len) {
  return (size_t)VirtualQuery(addr, (PMEMORY_BASIC_INFORMATION)(void *)mbi,
                              len);
}
static WIN_DWORD default_mman_temp_path(WIN_DWORD len, char *buf) {
  return (WIN_DWORD)GetTempPathA((DWORD)len, buf);
}
static WIN_DWORD default_mman_temp_file(const char *path, const char *pfx,
                                        WIN_UINT uniq, char *out) {
  return (WIN_DWORD)GetTempFileNameA(path, pfx, (UINT)uniq, out);
}
static WIN_HANDLE default_mman_create_map(WIN_HANDLE hFile, WIN_LPVOID attr,
                                          WIN_DWORD prot, WIN_DWORD hi,
                                          WIN_DWORD lo, const char *name) {
  return (WIN_HANDLE)CreateFileMappingA(
      (HANDLE)hFile, (LPSECURITY_ATTRIBUTES)attr, (DWORD)prot, (DWORD)hi,
      (DWORD)lo, name);
}
static WIN_LPVOID default_mman_map_view(WIN_HANDLE hMap, WIN_DWORD acc,
                                        WIN_DWORD hi, WIN_DWORD lo, size_t len,
                                        WIN_LPVOID addr) {
  return (WIN_LPVOID)MapViewOfFileEx((HANDLE)hMap, (DWORD)acc, (DWORD)hi,
                                     (DWORD)lo, len, addr);
}
static int default_mman_vprotect(WIN_LPVOID addr, size_t len, WIN_DWORD prot,
                                 WIN_DWORD *old_prot) {
  DWORD old_dw = 0;
  int rc = (int)VirtualProtect(addr, len, (DWORD)prot, &old_dw);
  if (old_prot != NULL) {
    *old_prot = (WIN_DWORD)old_dw;
  }
  return rc;
}
static int default_mman_vlock(WIN_LPVOID addr, size_t len) {
  return (int)VirtualLock(addr, len);
}
static int default_mman_vunlock(WIN_LPVOID addr, size_t len) {
  return (int)VirtualUnlock(addr, len);
}
static int default_mman_flush_view(WIN_LPCVOID addr, size_t len) {
  return (int)FlushViewOfFile(addr, len);
}
static int default_mman_unmap_view(WIN_LPCVOID addr) {
  return (int)UnmapViewOfFile(addr);
}
static void *default_mman_get_mod(const char *name) {
  return (void *)GetModuleHandleA(name);
}
static void *default_mman_get_proc(void *mod, const char *name) {
  return (void *)(uintptr_t)GetProcAddress((HMODULE)mod, name);
}
#else
static void default_mman_sysinfo(WIN_SYSTEM_INFO *si) { GetSystemInfo(si); }
static size_t default_mman_vquery(WIN_LPCVOID addr,
                                  WIN_MEMORY_BASIC_INFORMATION *mbi,
                                  size_t len) {
  return VirtualQuery(addr, mbi, len);
}
static WIN_DWORD default_mman_temp_path(WIN_DWORD len, char *buf) {
  return GetTempPathA(len, buf);
}
static WIN_DWORD default_mman_temp_file(const char *path, const char *pfx,
                                        WIN_UINT uniq, char *out) {
  return GetTempFileNameA(path, pfx, uniq, out);
}
static WIN_HANDLE default_mman_create_map(WIN_HANDLE hFile, WIN_LPVOID attr,
                                          WIN_DWORD prot, WIN_DWORD hi,
                                          WIN_DWORD lo, const char *name) {
  return CreateFileMappingA(hFile, attr, prot, hi, lo, name);
}
static WIN_LPVOID default_mman_map_view(WIN_HANDLE hMap, WIN_DWORD acc,
                                        WIN_DWORD hi, WIN_DWORD lo, size_t len,
                                        WIN_LPVOID addr) {
  return MapViewOfFileEx(hMap, acc, hi, lo, len, addr);
}
static int default_mman_vprotect(WIN_LPVOID addr, size_t len, WIN_DWORD prot,
                                 WIN_DWORD *old_prot) {
  return VirtualProtect(addr, len, prot, old_prot);
}
static int default_mman_vlock(WIN_LPVOID addr, size_t len) {
  return VirtualLock(addr, len);
}
static int default_mman_vunlock(WIN_LPVOID addr, size_t len) {
  return VirtualUnlock(addr, len);
}
static int default_mman_flush_view(WIN_LPCVOID addr, size_t len) {
  return FlushViewOfFile(addr, len);
}
static int default_mman_unmap_view(WIN_LPCVOID addr) {
  return UnmapViewOfFile(addr);
}
static void *default_mman_get_mod(const char *name) {
  return GetModuleHandleA(name);
}
static void *default_mman_get_proc(void *mod, const char *name) {
  return GetProcAddress(mod, name);
}
#endif
static int default_mman_open_file(const char *path, int oflags) {
#if defined(_MSC_VER)
  int fd = -1;
  if (_sopen_s(&fd, path, oflags, _SH_DENYNO, _S_IREAD | _S_IWRITE) != 0) {
    return -1;
  }
  return fd;
#else
  return _open(path, oflags, _S_IREAD | _S_IWRITE);
#endif
}

static void (*g_mman_sysinfo)(WIN_SYSTEM_INFO *) = default_mman_sysinfo;
static size_t (*g_mman_vquery)(WIN_LPCVOID, WIN_MEMORY_BASIC_INFORMATION *,
                               size_t) = default_mman_vquery;
static WIN_DWORD (*g_mman_temp_path)(WIN_DWORD,
                                     char *) = default_mman_temp_path;
static WIN_DWORD (*g_mman_temp_file)(const char *, const char *, WIN_UINT,
                                     char *) = default_mman_temp_file;
static WIN_HANDLE (*g_mman_create_map)(WIN_HANDLE, WIN_LPVOID, WIN_DWORD,
                                       WIN_DWORD, WIN_DWORD,
                                       const char *) = default_mman_create_map;
static WIN_LPVOID (*g_mman_map_view)(WIN_HANDLE, WIN_DWORD, WIN_DWORD,
                                     WIN_DWORD, size_t,
                                     WIN_LPVOID) = default_mman_map_view;
static int (*g_mman_vprotect)(WIN_LPVOID, size_t, WIN_DWORD,
                              WIN_DWORD *) = default_mman_vprotect;
static int (*g_mman_vlock)(WIN_LPVOID, size_t) = default_mman_vlock;
static int (*g_mman_vunlock)(WIN_LPVOID, size_t) = default_mman_vunlock;
static int (*g_mman_flush_view)(WIN_LPCVOID, size_t) = default_mman_flush_view;
static int (*g_mman_unmap_view)(WIN_LPCVOID) = default_mman_unmap_view;
static void *(*g_mman_get_mod)(const char *) = default_mman_get_mod;
static void *(*g_mman_get_proc)(void *, const char *) = default_mman_get_proc;
static int (*g_mman_open_file)(const char *, int) = default_mman_open_file;

/**
 * @brief Overrides lock, flush, and unmap hooks for posix-mman testing.
 */
void posix_mman_set_lock_hooks(int (*vlock_fn)(WIN_LPVOID, size_t),
                               int (*vunlock_fn)(WIN_LPVOID, size_t),
                               int (*flush_fn)(WIN_LPCVOID, size_t),
                               int (*unmap_fn)(WIN_LPCVOID));
void posix_mman_set_lock_hooks(int (*vlock_fn)(WIN_LPVOID, size_t),
                               int (*vunlock_fn)(WIN_LPVOID, size_t),
                               int (*flush_fn)(WIN_LPCVOID, size_t),
                               int (*unmap_fn)(WIN_LPCVOID)) {
  g_mman_vlock = vlock_fn;
  g_mman_vunlock = vunlock_fn;
  g_mman_flush_view = flush_fn;
  g_mman_unmap_view = unmap_fn;
}

/**
 * @brief Overrides Win32/CRT hooks used by posix-mman for unit testing.
 */
void posix_mman_set_win32_hooks(
    void (*sysinfo_fn)(WIN_SYSTEM_INFO *),
    size_t (*vquery_fn)(WIN_LPCVOID, WIN_MEMORY_BASIC_INFORMATION *, size_t),
    WIN_DWORD (*temp_path_fn)(WIN_DWORD, char *),
    WIN_DWORD (*temp_file_fn)(const char *, const char *, WIN_UINT, char *),
    WIN_HANDLE (*create_map_fn)(WIN_HANDLE, WIN_LPVOID, WIN_DWORD, WIN_DWORD,
                                WIN_DWORD, const char *),
    WIN_LPVOID (*map_view_fn)(WIN_HANDLE, WIN_DWORD, WIN_DWORD, WIN_DWORD,
                              size_t, WIN_LPVOID),
    int (*vprotect_fn)(WIN_LPVOID, size_t, WIN_DWORD, WIN_DWORD *),
    void *(*get_mod_fn)(const char *),
    void *(*get_proc_fn)(void *, const char *),
    int (*open_file_fn)(const char *, int));
void posix_mman_set_win32_hooks(
    void (*sysinfo_fn)(WIN_SYSTEM_INFO *),
    size_t (*vquery_fn)(WIN_LPCVOID, WIN_MEMORY_BASIC_INFORMATION *, size_t),
    WIN_DWORD (*temp_path_fn)(WIN_DWORD, char *),
    WIN_DWORD (*temp_file_fn)(const char *, const char *, WIN_UINT, char *),
    WIN_HANDLE (*create_map_fn)(WIN_HANDLE, WIN_LPVOID, WIN_DWORD, WIN_DWORD,
                                WIN_DWORD, const char *),
    WIN_LPVOID (*map_view_fn)(WIN_HANDLE, WIN_DWORD, WIN_DWORD, WIN_DWORD,
                              size_t, WIN_LPVOID),
    int (*vprotect_fn)(WIN_LPVOID, size_t, WIN_DWORD, WIN_DWORD *),
    void *(*get_mod_fn)(const char *),
    void *(*get_proc_fn)(void *, const char *),
    int (*open_file_fn)(const char *, int)) {
  g_mman_sysinfo = sysinfo_fn;
  g_mman_vquery = vquery_fn;
  g_mman_temp_path = temp_path_fn;
  g_mman_temp_file = temp_file_fn;
  g_mman_create_map = create_map_fn;
  g_mman_map_view = map_view_fn;
  g_mman_vprotect = vprotect_fn;
  g_mman_get_mod = get_mod_fn;
  g_mman_get_proc = get_proc_fn;
  g_mman_open_file = open_file_fn;
}

/**
 * @brief Resets Win32/CRT hooks used by posix-mman to defaults.
 */
void posix_mman_reset_win32_hooks(void);
void posix_mman_reset_win32_hooks(void) {
  g_mman_sysinfo = default_mman_sysinfo;
  g_mman_vquery = default_mman_vquery;
  g_mman_temp_path = default_mman_temp_path;
  g_mman_temp_file = default_mman_temp_file;
  g_mman_create_map = default_mman_create_map;
  g_mman_map_view = default_mman_map_view;
  g_mman_vprotect = default_mman_vprotect;
  g_mman_vlock = default_mman_vlock;
  g_mman_vunlock = default_mman_vunlock;
  g_mman_flush_view = default_mman_flush_view;
  g_mman_unmap_view = default_mman_unmap_view;
  g_mman_get_mod = default_mman_get_mod;
  g_mman_get_proc = default_mman_get_proc;
  g_mman_open_file = default_mman_open_file;
}

/*
 * madvise - give advice about use of memory
 */
int madvise(void *addr, size_t length, int advice) {
#if defined(_WIN32)
  void *hProcess;
  void *hKernel32;
  PrefetchVirtualMemory_t pPrefetchVirtualMemory = NULL;
  WIN_MEMORY_RANGE_ENTRY entry;

  if (!addr || length == 0) {
    errno = EINVAL;
    return -1;
  }

  if (advice == 4 /* MADV_DONTNEED */ || advice == 8 /* MADV_FREE */) {
    VirtualAlloc((WIN_LPVOID)(size_t)addr, length, 0x00080000 /* MEM_RESET */,
                 0x04 /* PAGE_READWRITE */);
    return 0;
  }

  if (advice != 3 /* MADV_WILLNEED */) {
    return 0;
  }

  hProcess = GetCurrentProcess();
  hKernel32 = g_mman_get_mod("kernel32.dll");

  if (hKernel32 != NULL) {
    pPrefetchVirtualMemory = (PrefetchVirtualMemory_t)(size_t)g_mman_get_proc(
        hKernel32, "PrefetchVirtualMemory");
  }

  if (pPrefetchVirtualMemory != NULL) {
    entry.VirtualAddress = addr;
    entry.NumberOfBytes = length;
    pPrefetchVirtualMemory(hProcess, (size_t)1, &entry, 0);
  }
  return 0;
#else
  if (!addr || length == 0) {
    errno = EINVAL;
    return -1;
  }
  errno = ENOSYS;
  return -1;
#endif
}

/*
 * mlock - lock a range of process address space
 */
int mlock(const void *addr, size_t len) {
  if (addr == NULL || len == 0) {
    errno = EINVAL;
    return -1;
  }
  if (g_mman_vlock((WIN_LPVOID)(size_t)addr, len) != 0) {
    return 0;
  }
  errno = ENOMEM;
  return -1;
}

/*
 * mlockall - lock all process address space
 */
int mlockall(int flags) {
  WIN_SYSTEM_INFO si;
  WIN_LPVOID addr = 0;
  WIN_MEMORY_BASIC_INFORMATION mbi;

  if (flags & ~(1 | 2)) {
    errno = EINVAL;
    return -1;
  }

  if (!(flags & 1 /* MCL_CURRENT */)) {
    return 0;
  }

  g_mman_sysinfo(&si);

  while (addr < si.lpMaximumApplicationAddress) {
    WIN_LPVOID next_addr;
    if (g_mman_vquery(addr, &mbi, sizeof(mbi)) == 0) {
      break;
    }

    if (mbi.State == WIN_MEM_COMMIT && !(mbi.Protect & WIN_PAGE_NOACCESS) &&
        !(mbi.Protect & WIN_PAGE_GUARD)) {
      g_mman_vlock(mbi.BaseAddress, mbi.RegionSize);
    }

    next_addr = (WIN_LPVOID)((char *)mbi.BaseAddress + mbi.RegionSize);
    if (next_addr <= addr) {
      break;
    }
    addr = next_addr;
  }

  return 0;
}

/*
 * mmap - map files or devices into memory
 */
void *mmap(void *addr, size_t length, int prot, int flags, int fd,
           off_t offset) {
  WIN_HANDLE hFile = WIN_INVALID_HANDLE_VALUE;
  WIN_HANDLE hMap = NULL;
  WIN_DWORD flProtect = 0;
  WIN_DWORD dwDesiredAccess = 0;
  WIN_DWORD dwMaximumSizeHigh = 0;
  WIN_DWORD dwMaximumSizeLow = 0;
  void *map = NULL;
  posix_mman_uint64_t off64;

  if (prot & PROT_EXEC) {
    if (prot & PROT_WRITE) {
      flProtect = WIN_PAGE_EXECUTE_READWRITE;
      dwDesiredAccess = WIN_FILE_MAP_WRITE | WIN_FILE_MAP_EXECUTE;
    } else {
      flProtect = WIN_PAGE_EXECUTE_READ;
      dwDesiredAccess = WIN_FILE_MAP_READ | WIN_FILE_MAP_EXECUTE;
    }
  } else {
    if (prot & PROT_WRITE) {
      flProtect = WIN_PAGE_READWRITE;
      dwDesiredAccess = WIN_FILE_MAP_WRITE;
    } else {
      flProtect = WIN_PAGE_READONLY;
      dwDesiredAccess = WIN_FILE_MAP_READ;
    }
  }

  if (flags & MAP_PRIVATE) {
    if ((prot & PROT_WRITE) && (prot & PROT_EXEC)) {
      flProtect = WIN_PAGE_EXECUTE_WRITECOPY;
      dwDesiredAccess = WIN_FILE_MAP_COPY | WIN_FILE_MAP_EXECUTE;
    } else if (prot & PROT_WRITE) {
      flProtect = WIN_PAGE_WRITECOPY;
      dwDesiredAccess = WIN_FILE_MAP_COPY;
    }
  }

  if (flags & MAP_ANONYMOUS) {
    posix_mman_uint64_t len64 = (posix_mman_uint64_t)length;
    dwDesiredAccess |= WIN_FILE_MAP_EXECUTE;
    dwMaximumSizeHigh = (WIN_DWORD)((len64 >> 32) & 0xFFFFFFFF);
    dwMaximumSizeLow = (WIN_DWORD)(len64 & 0xFFFFFFFF);
    hMap = g_mman_create_map(WIN_INVALID_HANDLE_VALUE, NULL,
                             WIN_PAGE_EXECUTE_READWRITE, dwMaximumSizeHigh,
                             dwMaximumSizeLow, NULL);
  } else {
    ptrdiff_t raw_handle = -1;
    if (fd == -1 || safe_get_osfhandle((intptr_t)fd, &raw_handle) !=
                        AUTO_WIN_MSVC_SUCCESS) {
      errno = EBADF;
      return MAP_FAILED;
    }
    hFile = (WIN_HANDLE)raw_handle;
    hMap = g_mman_create_map(hFile, NULL, flProtect, dwMaximumSizeHigh,
                             dwMaximumSizeLow, NULL);
  }

  if (hMap == NULL) {
    errno = EINVAL;
    return MAP_FAILED;
  }

  off64 = (posix_mman_uint64_t)offset;
  {
    size_t gran_delta =
        (!(flags & MAP_ANONYMOUS)) ? (size_t)(off64 & 0xFFFFU) : 0;
    posix_mman_uint64_t aligned_off64 = off64 - (posix_mman_uint64_t)gran_delta;
    size_t map_len = length + gran_delta;
    map = g_mman_map_view(
        hMap, dwDesiredAccess, (WIN_DWORD)((aligned_off64 >> 32) & 0xFFFFFFFF),
        (WIN_DWORD)(aligned_off64 & 0xFFFFFFFF), map_len, addr);
    if (map == NULL && !(flags & MAP_ANONYMOUS)) {
      map = g_mman_map_view(hMap, dwDesiredAccess,
                            (WIN_DWORD)((aligned_off64 >> 32) & 0xFFFFFFFF),
                            (WIN_DWORD)(aligned_off64 & 0xFFFFFFFF), 0, addr);
    }

    CloseHandle(hMap);

    if (map == NULL) {
      errno = EINVAL;
      return MAP_FAILED;
    }

    map = (void *)((char *)map + gran_delta);
  }

  if ((prot & (PROT_READ | PROT_WRITE | PROT_EXEC)) == 0) {
    WIN_DWORD oldProt = 0;
    g_mman_vprotect((WIN_LPVOID)map, length, WIN_PAGE_NOACCESS, &oldProt);
  }

  return map;
}

/*
 * mprotect - set protection on a region of memory
 */
int mprotect(void *addr, size_t len, int prot) {
  WIN_DWORD flProtect = 0;
  WIN_DWORD oldProtect = 0;

  if (addr == NULL || len == 0) {
    errno = EINVAL;
    return -1;
  }

  if (prot & PROT_EXEC) {
    if (prot & PROT_WRITE) {
      flProtect = WIN_PAGE_EXECUTE_READWRITE;
    } else if (prot & PROT_READ) {
      flProtect = WIN_PAGE_EXECUTE_READ;
    } else {
      flProtect = WIN_PAGE_EXECUTE;
    }
  } else {
    if (prot & PROT_WRITE) {
      flProtect = WIN_PAGE_READWRITE;
    } else if (prot & PROT_READ) {
      flProtect = WIN_PAGE_READONLY;
    } else {
      flProtect = WIN_PAGE_NOACCESS;
    }
  }

  if (g_mman_vprotect((WIN_LPVOID)(size_t)addr, len, flProtect, &oldProtect)) {
    return 0;
  }

  if (flProtect == WIN_PAGE_READWRITE) {
    if (g_mman_vprotect((WIN_LPVOID)(size_t)addr, len, WIN_PAGE_WRITECOPY,
                        &oldProtect)) {
      return 0;
    }
  } else if (flProtect == WIN_PAGE_EXECUTE_READWRITE) {
    if (g_mman_vprotect((WIN_LPVOID)(size_t)addr, len,
                        WIN_PAGE_EXECUTE_WRITECOPY, &oldProtect)) {
      return 0;
    }
  } else if (flProtect == WIN_PAGE_EXECUTE) {
    if (g_mman_vprotect((WIN_LPVOID)(size_t)addr, len, WIN_PAGE_EXECUTE_READ,
                        &oldProtect)) {
      return 0;
    }
  }

  errno = EINVAL;
  return -1;
}

/*
 * msync - synchronize a file with a memory map
 */
int msync(void *addr, size_t length, int flags) {
  (void)flags;
  if (addr == NULL || length == 0) {
    errno = EINVAL;
    return -1;
  }

  if (g_mman_flush_view((WIN_LPCVOID)addr, length) != 0) {
    return 0;
  }

  errno = EINVAL;
  return -1;
}

/*
 * munlock - unlock a range of process address space
 */
int munlock(const void *addr, size_t len) {
  if (addr == NULL || len == 0) {
    errno = EINVAL;
    return -1;
  }
  if (g_mman_vunlock((WIN_LPVOID)(size_t)addr, len) != 0) {
    return 0;
  }
  errno = ENOMEM;
  return -1;
}

/*
 * munlockall - unlock all process address space
 */
int munlockall(void) {
  WIN_SYSTEM_INFO si;
  WIN_LPVOID addr = 0;
  WIN_MEMORY_BASIC_INFORMATION mbi;

  g_mman_sysinfo(&si);

  while (addr < si.lpMaximumApplicationAddress) {
    WIN_LPVOID next_addr;
    if (g_mman_vquery(addr, &mbi, sizeof(mbi)) == 0) {
      break;
    }

    if (mbi.State == WIN_MEM_COMMIT && !(mbi.Protect & WIN_PAGE_NOACCESS) &&
        !(mbi.Protect & WIN_PAGE_GUARD)) {
      g_mman_vunlock(mbi.BaseAddress, mbi.RegionSize);
    }

    next_addr = (WIN_LPVOID)((char *)mbi.BaseAddress + mbi.RegionSize);
    if (next_addr <= addr) {
      break;
    }
    addr = next_addr;
  }

  return 0;
}

/*
 * munmap - unmap files or devices
 */
int munmap(void *addr, size_t length) {
  if (addr == NULL || length == 0) {
    errno = EINVAL;
    return -1;
  }
  if (g_mman_unmap_view((WIN_LPCVOID)addr)) {
    return 0;
  }
  {
    const void *aligned_addr = (const void *)((size_t)addr & ~(size_t)0xFFFFU);
    if (aligned_addr != addr && g_mman_unmap_view((WIN_LPCVOID)aligned_addr)) {
      return 0;
    }
  }
  errno = EINVAL;
  return -1;
}

/**
 * @brief Generates the backing temporary file path for a POSIX shared memory
 * object name.
 * @param[in] name Shared memory object name.
 * @param[out] file_path Destination buffer receiving the generated path.
 * @param[in] file_path_len Capacity of file_path in bytes.
 * @return AUTO_WIN_MSVC_SUCCESS on success,
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if name is NULL, or
 * AUTO_WIN_MSVC_ERROR_NOT_FOUND if the temporary directory cannot be queried.
 */
static NO_DISCARD auto_win_msvc_error_t
generate_shm_path(const char *name, char *file_path, size_t file_path_len) {
  char temp_path[WIN_MAX_PATH];
  size_t i;
  char buf[2];

  if (name == NULL) {
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  if (g_mman_temp_path(WIN_MAX_PATH, temp_path) == 0) {
    errno = ENOENT;
    return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
  }

#if defined(_MSC_VER)
  if (strncpy_s(file_path, file_path_len, temp_path, _TRUNCATE) != 0 ||
      strncat_s(file_path, file_path_len, "shm_", _TRUNCATE) != 0) {
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
#else
  strncpy(file_path, temp_path, file_path_len - 1);
  file_path[file_path_len - 1] = '\0';
  strncat(file_path, "shm_", file_path_len - strlen(file_path) - 1);
#endif

  buf[1] = '\0';
  for (i = 0; name[i] != '\0' && i < 200; ++i) {
    if (name[i] != '/') {
      buf[0] = name[i];
#if defined(_MSC_VER)
      if (strncat_s(file_path, file_path_len, buf, _TRUNCATE) != 0) {
        errno = EINVAL;
        return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
      }
#else
      strncat(file_path, buf, file_path_len - strlen(file_path) - 1);
#endif
    }
  }
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Opens a POSIX shared memory object backed by a temporary file.
 * @param[in] name Name of the shared memory object.
 * @param[in] oflag Open flags.
 * @param[in] mode File mode permissions.
 * @return File descriptor on success, or -1 on failure.
 */
int shm_open(const char *name, int oflag, mode_t mode) {
  char file_path[WIN_MAX_PATH];
  auto_win_msvc_error_t rc;

  (void)mode;

  rc = generate_shm_path(name, file_path, WIN_MAX_PATH);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return -1;
  }

  return g_mman_open_file(file_path, oflag | _O_BINARY);
}

/**
 * @brief Removes a POSIX shared memory object.
 * @param[in] name Name of the shared memory object.
 * @return 0 on success, or -1 on failure.
 */
int shm_unlink(const char *name) {
  char file_path[WIN_MAX_PATH];
  auto_win_msvc_error_t rc;

  rc = generate_shm_path(name, file_path, WIN_MAX_PATH);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return -1;
  }

  if (_unlink(file_path) == 0) {
    return 0;
  }
  return -1;
}

/**
 * \brief Create an anonymous file descriptor.
 * \param name Name associated with the file descriptor for debugging.
 * \param flags Bitmask of MFD_* flags.
 * \return Open file descriptor on success, or -1 on failure.
 */
int posix_memfd_create(const char *name, unsigned int flags) {
  char temp_path[WIN_MAX_PATH];
  char temp_file[WIN_MAX_PATH];
  int oflags;

  if (name == NULL) {
    errno = 14; /* EFAULT */
    return -1;
  }
  if (flags & ~(MFD_CLOEXEC | MFD_ALLOW_SEALING | MFD_HUGETLB)) {
    errno = EINVAL;
    return -1;
  }
  if (!g_mman_temp_path(WIN_MAX_PATH, temp_path)) {
    errno = ENOSYS;
    return -1;
  }
  if (!g_mman_temp_file(temp_path, "mfd", 0, temp_file)) {
    errno = ENOSYS;
    return -1;
  }
  oflags = _O_RDWR | _O_CREAT | _O_TEMPORARY | _O_BINARY;
  if (flags & MFD_CLOEXEC) {
    oflags |= _O_NOINHERIT;
  }
  return g_mman_open_file(temp_file, oflags);
}

#elif defined(__MSDOS__) || defined(__WATCOMC__) || defined(__DOS__)

#define DOS_MAX_MMAPS 32
static struct {
  void *ptr;
  size_t length;
  int fd;
  off_t offset;
  int is_shared;
} g_dos_mmaps[DOS_MAX_MMAPS];

int madvise(void *addr, size_t length, int advice) {
  (void)advice;
  if (!addr || length == 0) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}

int mlock(const void *addr, size_t len) {
  if (!addr || len == 0) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}

int mlockall(int flags) {
  if (flags == 0 || (flags & ~(MCL_CURRENT | MCL_FUTURE))) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}

void *mmap(void *addr, size_t length, int prot, int flags, int fd,
           off_t offset) {
  void *buf;
  int i;
  (void)addr;
  (void)prot;
#if defined(__I86__)
  if (length == 0 || length > 0xFFF0U) {
#else
  if (length == 0 || length > 0x1000000UL) {
#endif
    errno = ENOMEM;
    return MAP_FAILED;
  }
  if (!(flags & MAP_ANONYMOUS) && fd < 0) {
    errno = EBADF;
    return MAP_FAILED;
  }
  buf = calloc(1, length);
  if (!buf) {
    errno = ENOMEM;
    return MAP_FAILED;
  }
  if (!(flags & MAP_ANONYMOUS) && fd >= 0) {
    long old_pos = lseek(fd, 0L, SEEK_CUR);
    if (lseek(fd, (long)offset, SEEK_SET) != -1L) {
      if (read(fd, buf, (unsigned int)length) < 0) {
        if (old_pos != -1L && lseek(fd, old_pos, SEEK_SET) == -1L) {
          errno = EIO;
        }
        free(buf);
        return MAP_FAILED;
      }
    }
    if (old_pos != -1L && lseek(fd, old_pos, SEEK_SET) == -1L) {
      free(buf);
      return MAP_FAILED;
    }
  }
  for (i = 0; i < DOS_MAX_MMAPS; ++i) {
    if (g_dos_mmaps[i].ptr == NULL) {
      g_dos_mmaps[i].ptr = buf;
      g_dos_mmaps[i].length = length;
      g_dos_mmaps[i].fd = (flags & MAP_ANONYMOUS) ? -1 : fd;
      g_dos_mmaps[i].offset = offset;
      g_dos_mmaps[i].is_shared = (flags & MAP_SHARED) ? 1 : 0;
      break;
    }
  }
  return buf;
}

int mprotect(void *addr, size_t len, int prot) {
  int i;
  if (!addr || len == 0 || prot < 0) {
    errno = EINVAL;
    return -1;
  }
  for (i = 0; i < DOS_MAX_MMAPS; ++i) {
    if (g_dos_mmaps[i].ptr == addr) {
      return 0;
    }
  }
  errno = ENOMEM;
  return -1;
}

int msync(void *addr, size_t length, int flags) {
  int i;
  (void)flags;
  if (!addr || length == 0) {
    errno = EINVAL;
    return -1;
  }
  for (i = 0; i < DOS_MAX_MMAPS; ++i) {
    if (g_dos_mmaps[i].ptr == addr) {
      if (g_dos_mmaps[i].is_shared && g_dos_mmaps[i].fd >= 0) {
        int io_failed = 0;
        long old_pos = lseek(g_dos_mmaps[i].fd, 0L, SEEK_CUR);
        if (lseek(g_dos_mmaps[i].fd, (long)g_dos_mmaps[i].offset, SEEK_SET) !=
            -1L) {
          if (write(g_dos_mmaps[i].fd, addr, (unsigned int)length) < 0) {
            io_failed = 1;
          }
        } else {
          io_failed = 1;
        }
        if (old_pos != -1L &&
            lseek(g_dos_mmaps[i].fd, old_pos, SEEK_SET) == -1L) {
          io_failed = 1;
        }
        if (io_failed) {
          return -1;
        }
      }
      return 0;
    }
  }
  errno = EINVAL;
  return -1;
}

int munlock(const void *addr, size_t len) {
  if (!addr || len == 0) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}

int munlockall(void) { return 0; }

int munmap(void *addr, size_t length) {
  int i;
  if (!addr || length == 0) {
    errno = EINVAL;
    return -1;
  }
  for (i = 0; i < DOS_MAX_MMAPS; ++i) {
    if (g_dos_mmaps[i].ptr == addr) {
      if (g_dos_mmaps[i].is_shared && g_dos_mmaps[i].fd >= 0) {
        int io_failed = 0;
        long old_pos = lseek(g_dos_mmaps[i].fd, 0L, SEEK_CUR);
        if (lseek(g_dos_mmaps[i].fd, (long)g_dos_mmaps[i].offset, SEEK_SET) !=
            -1L) {
          if (write(g_dos_mmaps[i].fd, addr,
                    (unsigned int)g_dos_mmaps[i].length) < 0) {
            io_failed = 1;
          }
        } else {
          io_failed = 1;
        }
        if (old_pos != -1L &&
            lseek(g_dos_mmaps[i].fd, old_pos, SEEK_SET) == -1L) {
          io_failed = 1;
        }
        if (io_failed) {
          free(g_dos_mmaps[i].ptr);
          g_dos_mmaps[i].ptr = NULL;
          return -1;
        }
      }
      free(g_dos_mmaps[i].ptr);
      g_dos_mmaps[i].ptr = NULL;
      return 0;
    }
  }
  errno = EINVAL;
  return -1;
}

/**
 * @brief Formats a hashed 8.3 DOS temporary filename for a shared memory name.
 * @param[in] name Shared memory object name.
 * @param[out] out Destination filename buffer.
 * @param[in] out_cap Capacity of out in bytes.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or AUTO_WIN_MSVC_ERROR_IO if
 * formatting fails.
 */
static NO_DISCARD auto_win_msvc_error_t dos_shm_filename(const char *name,
                                                         char *out,
                                                         size_t out_cap) {
  unsigned int h = 5381U;
  const char *p = name;
  while (*p) {
    h = ((h << 5) + h) + (unsigned char)(*p++);
  }
#if defined(_MSC_VER)
  if (sprintf_s(out, out_cap, "shm%04x.tmp", h & 0xFFFFU) < 0) {
    return AUTO_WIN_MSVC_ERROR_IO;
  }
#else
  (void)out_cap;
  if (sprintf(out, "shm%04x.tmp", h & 0xFFFFU) < 0) {
    return AUTO_WIN_MSVC_ERROR_IO;
  }
#endif
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Opens a shared memory object on DOS using a hashed temporary file.
 * @param[in] name Shared memory object name.
 * @param[in] oflag Open flags.
 * @param[in] mode File mode permissions.
 * @return File descriptor on success, or -1 on failure.
 */
int shm_open(const char *name, int oflag, mode_t mode) {
  char fname[32];
  (void)mode;
  if (!name) {
    errno = EINVAL;
    return -1;
  }
  if (dos_shm_filename(name, fname, sizeof(fname)) != AUTO_WIN_MSVC_SUCCESS) {
    errno = EIO;
    return -1;
  }
  return open(fname, oflag | O_BINARY, S_IREAD | S_IWRITE);
}

/**
 * @brief Removes a shared memory object on DOS.
 * @param[in] name Shared memory object name.
 * @return 0 on success, or -1 on failure.
 */
int shm_unlink(const char *name) {
  char fname[32];
  if (!name) {
    errno = EINVAL;
    return -1;
  }
  if (dos_shm_filename(name, fname, sizeof(fname)) != AUTO_WIN_MSVC_SUCCESS) {
    errno = EIO;
    return -1;
  }
  return unlink(fname);
}

#endif

#if defined(__CYGWIN__)

#undef madvise
#undef mmap

/**
 * \brief Give advice about use of memory with POSIX NULL/MADV_FREE validation.
 * \param addr Starting address.
 * \param length Length of the memory region.
 * \param advice Advice to give.
 * \return 0 on success, -1 on failure.
 */
int posix_cygwin_madvise(void *addr, size_t length, int advice) {
  if (addr == NULL || length == 0) {
    errno = EINVAL;
    return -1;
  }
  if (advice == MADV_FREE) {
    return 0;
  }
  return madvise(addr, length, advice);
}

/**
 * \brief Map files or devices into memory with POSIX fd/length validation.
 * \param addr Starting address hint.
 * \param length Length of the mapping.
 * \param prot Memory protection flags.
 * \param flags Mapping flags.
 * \param fd File descriptor.
 * \param offset Offset within the file.
 * \return Mapped address on success, MAP_FAILED on failure.
 */
void *posix_cygwin_mmap(void *addr, size_t length, int prot, int flags, int fd,
                        off_t offset) {
  if (length == 0 || length > ((size_t)-1) - 65536U) {
    errno = ENOMEM;
    return MAP_FAILED;
  }
  if (!(flags & MAP_ANONYMOUS) && fd < 0) {
    errno = EBADF;
    return MAP_FAILED;
  }
  return mmap(addr, length, prot, flags, fd, offset);
}

/**
 * \brief Lock all pages mapped into the address space of the calling process.
 * \param flags Options for page locking.
 * \return 0 on success, -1 on failure.
 */
int mlockall(int flags) {
  if (flags == 0 || (flags & ~(MCL_CURRENT | MCL_FUTURE))) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}

/**
 * \brief Unlock all pages mapped into the address space of the calling process.
 * \return 0 on success, -1 on failure.
 */
int munlockall(void) { return 0; }

#endif

#if !defined(_WIN32) && !defined(_WIN64)
#if defined(__linux__)
int posix_memfd_create(const char *name, unsigned int flags) {
  if (name == NULL) {
    errno = EFAULT;
    return -1;
  }
#if defined(SYS_memfd_create)
  return (int)syscall(SYS_memfd_create, name, flags);
#else
  errno = ENOSYS;
  return -1;
#endif
}
#elif defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)
/**
 * @brief Creates an anonymous temporary file descriptor on DOS.
 */
int posix_memfd_create(const char *name, unsigned int flags) {
  static unsigned int s_dos_mfd_seq = 0;
  char temp_file[16];

  if (name == NULL) {
    errno = EFAULT;
    return -1;
  }
  if (flags & ~(MFD_CLOEXEC | MFD_ALLOW_SEALING | MFD_HUGETLB)) {
    errno = EINVAL;
    return -1;
  }
#if defined(_MSC_VER)
  if (sprintf_s(temp_file, sizeof(temp_file), "mfd%u.tmp",
                (s_dos_mfd_seq++) & 3U) < 0) {
    errno = EIO;
    return -1;
  }
#else
  if (sprintf(temp_file, "mfd%u.tmp", (s_dos_mfd_seq++) & 3U) < 0) {
    errno = EIO;
    return -1;
  }
#endif
  return open(temp_file, O_RDWR | O_CREAT | O_TRUNC, S_IREAD | S_IWRITE);
}
#else
/**
 * @brief Creates an unlinked temporary file descriptor on POSIX platforms
 * lacking native memfd_create.
 * @return Open file descriptor on success, or -1 on failure.
 */
int posix_memfd_create(const char *name, unsigned int flags) {
  char temp_file[256];
  int fd;
  int oflags;
  unsigned long pid_val;
  unsigned int rnd_val;
  char num_buf[32];
  size_t pos;
  size_t i;

  if (name == NULL) {
    errno = 14; /* EFAULT */
    return -1;
  }
  if (flags & ~(MFD_CLOEXEC | MFD_ALLOW_SEALING | MFD_HUGETLB)) {
    errno = EINVAL;
    return -1;
  }
  pid_val = (unsigned long)getpid();
  rnd_val = (unsigned int)rand();
#if defined(_MSC_VER)
  if (strcpy_s(temp_file, sizeof(temp_file), "/tmp/mfd_") != 0) {
    errno = EINVAL;
    return -1;
  }
  pos = 9;
#else
  (memcpy)(temp_file, "/tmp/mfd_", 9);
  pos = 9;
#endif
  i = 0;
  do {
    num_buf[i++] = (char)('0' + (pid_val % 10UL));
    pid_val /= 10UL;
  } while (pid_val > 0UL);
  while (i > 0) {
    temp_file[pos++] = num_buf[--i];
  }
  temp_file[pos++] = '_';
  i = 0;
  do {
    num_buf[i++] = (char)('0' + (rnd_val % 10U));
    rnd_val /= 10U;
  } while (rnd_val > 0U);
  while (i > 0) {
    temp_file[pos++] = num_buf[--i];
  }
  temp_file[pos] = '\0';

  oflags = O_RDWR | O_CREAT | O_EXCL;
#ifdef O_CLOEXEC
  if (flags & MFD_CLOEXEC) {
    oflags |= O_CLOEXEC;
  }
#endif
  fd = open(temp_file, oflags, 0600);
  if (fd >= 0) {
    unlink(temp_file);
  }
  return fd;
}
#endif
#endif

/* Ensure strict C compliance requires at least one declaration in translation
 * unit */
/** @brief Typedef make_iso_compilers_happy_tu_posix_mman. */
typedef int make_iso_compilers_happy_tu_posix_mman;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch3_7. */
typedef int make_iso_compilers_happy_mega_batch3_7;
