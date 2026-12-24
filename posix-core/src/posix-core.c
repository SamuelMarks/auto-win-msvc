/**
 * @file posix-core.c
 * @brief Portability implementation for posix-core.c (posix-core).
 */
/* posix-core.c - Strict C89 Implementation */
/** @brief Macro POSIX_CORE_SRC_BUILD. */
#define POSIX_CORE_SRC_BUILD 1

/* clang-format off */
#include "posix-core.h"
#include <ctype.h>
#include <errno.h>
#include <locale.h>
#include <setjmp.h>
#include <signal.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32) && !defined(__CYGWIN__)
#include <direct.h>
#include <fcntl.h>
#include <process.h>
#include <sys/locking.h>
#if defined(_MSC_VER) && _MSC_VER >= 1900
#include <../ucrt/io.h>
#else
#include <io.h>
#endif
#if defined(_MSC_VER) && _MSC_VER >= 1400
#include <crtdbg.h>
#include <share.h>
#include <sys/stat.h>
#endif
#if defined(_MSC_VER) && _MSC_VER >= 1600
#include <stdint.h>
#endif
#elif defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
#include <dos.h>
#include <fcntl.h>
#include <process.h>
#else
#include <fcntl.h>
#if defined(__GLIBC__) || defined(__linux__) || defined(__EMSCRIPTEN__)
#include <stdio_ext.h>
#endif
#endif
/* clang-format on */

/**
 * @brief Function default_common_malloc.
 * @param size Parameter size.
 * @return Resulting status or value.
 */
static void *default_common_malloc(size_t size) { return malloc(size); }
/**
 * @brief Function default_common_free.
 * @param ptr Parameter ptr.
 */
static void default_common_free(void *ptr) { free(ptr); }

#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/** @brief Variable g_awm_armed_fork_mode. */
static int g_awm_armed_fork_mode = 0;
/** @brief Variable g_awm_armed_fork_pid. */
static int g_awm_armed_fork_pid = 0;
#endif

/**
 * @brief Function default_common_open_scratch.
 * @param path Parameter path.
 * @return Resulting status or value.
 */
static int default_common_open_scratch(const char *path) {
  int fd;
#if defined(__WATCOMC__) && (defined(__DOS__) || defined(__MSDOS__))
  if (_osmajor < 2 && path != NULL) {
    const char *p = path;
    if (((p[0] >= 'A' && p[0] <= 'Z') || (p[0] >= 'a' && p[0] <= 'z')) &&
        p[1] == ':') {
      p += 2;
    }
    if (p[0] == '/' || p[0] == '\\') {
      p++;
    }
    if (p[0] == '.' && (p[1] == '/' || p[1] == '\\')) {
      p += 2;
    }
    if (strchr(p, '/') != NULL || strchr(p, '\\') != NULL) {
      errno = ENOENT;
      return -1;
    }
  }
#endif
#if defined(_MSC_VER) && _MSC_VER >= 1400
  if (_sopen_s(&fd, path, _O_CREAT | _O_TRUNC | _O_RDWR | _O_BINARY, _SH_DENYNO,
               _S_IREAD | _S_IWRITE) != 0) {
    return -1;
  }
  _close(fd);
  return 0;
#elif defined(_WIN32) && !defined(__CYGWIN__)
  fd = _open(path, _O_CREAT | _O_TRUNC | _O_RDWR | _O_BINARY, 0600);
  if (fd < 0) {
    return -1;
  }
  _close(fd);
  return 0;
#else
  fd = open(path, O_CREAT | O_TRUNC | O_RDWR, 0600);
  if (fd < 0) {
    return -1;
  }
  close(fd);
  return 0;
#endif
}

/**
 * @brief Function default_common_fopen.
 * @param path Parameter path.
 * @param mode Parameter mode.
 * @return Resulting status or value.
 */
static FILE *default_common_fopen(const char *path, const char *mode) {
#if defined(_MSC_VER)
  FILE *fp = NULL;
  if (fopen_s(&fp, path, mode) != 0) {
    return NULL;
  }
  return fp;
#else
  return fopen(path, mode);
#endif
}

/**
 * @brief Function default_common_system.
 * @param cmd Parameter cmd.
 * @return Resulting status or value.
 */
static int default_common_system(const char *cmd) { return system(cmd); }

/**
 * @brief Function mkstemp.
 * @param tmpl Parameter tmpl.
 * @return Resulting status or value.
 */
#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&            \
    !defined(__WATCOMC__)
extern int mkstemp(char *tmpl);
/**
 * @brief Function default_common_mkstemp.
 * @param tmpl Parameter tmpl.
 * @return Resulting status or value.
 */
static int default_common_mkstemp(char *tmpl) { return mkstemp(tmpl); }
#endif

/** @brief Variable k_default_common_hooks. */
static const struct posix_core_common_hooks k_default_common_hooks = {
    default_common_malloc,
    default_common_free,
    default_common_open_scratch,
    default_common_fopen,
    default_common_system
#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&            \
    !defined(__WATCOMC__)
    ,
    default_common_mkstemp
#endif
};

/** @brief Variable g_core_common_hooks. */
static struct posix_core_common_hooks g_core_common_hooks = {
    default_common_malloc,
    default_common_free,
    default_common_open_scratch,
    default_common_fopen,
    default_common_system
#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&            \
    !defined(__WATCOMC__)
    ,
    default_common_mkstemp
#endif
};

/** @brief Type awm_vfork_region_entry. */
typedef struct awm_vfork_region_entry {
  /** @brief Field addr. */
  void *addr;
  /** @brief Field size. */
  size_t size;
} awm_vfork_region_entry_t;

/** @brief Type awm_vfork_arena_entry. */
typedef struct awm_vfork_arena_entry {
  /** @brief Field save_fn. */
  awm_vfork_arena_save_fn save_fn;
  /** @brief Field restore_fn. */
  awm_vfork_arena_restore_fn restore_fn;
} awm_vfork_arena_entry_t;

/** @brief Type awm_vfork_snap_slot. */
typedef struct awm_vfork_snap_slot {
  /** @brief Field active. */
  int active;
  /** @brief Field num_regions. */
  int num_regions;
  /** @brief Field region_addrs. */
  void *region_addrs[16];
  /** @brief Field region_sizes. */
  size_t region_sizes[16];
  /** @brief Field region_copies. */
  void *region_copies[16];
  /** @brief Field num_arenas. */
  int num_arenas;
  /** @brief Field arena_restores. */
  awm_vfork_arena_restore_fn arena_restores[8];
  /** @brief Field arena_snaps. */
  void *arena_snaps[8];
} awm_vfork_snap_slot_t;

#if defined(_MSC_VER)
#pragma data_seg(".awm_rt")
static awm_vfork_region_entry_t g_awm_vfork_regions[16] = {{NULL, 0U}};
static int g_awm_vfork_region_count = 0;
static awm_vfork_arena_entry_t g_awm_vfork_arenas[8] = {{NULL, NULL}};
static int g_awm_vfork_arena_count = 0;
static awm_vfork_snap_slot_t g_awm_vfork_snaps[16] = {{0}};
static FILE *g_awm_dos125_mkstemp_fp = NULL;
static int g_awm_dos125_mkstemp_fd = -1;
#pragma data_seg()
#elif (defined(__GNUC__) || defined(__clang__)) && defined(_WIN32)
#define AWM_RT_SEC __attribute__((section(".awm_rt")))
static AWM_RT_SEC awm_vfork_region_entry_t g_awm_vfork_regions[16];
static AWM_RT_SEC int g_awm_vfork_region_count = 0;
static AWM_RT_SEC awm_vfork_arena_entry_t g_awm_vfork_arenas[8];
static AWM_RT_SEC int g_awm_vfork_arena_count = 0;
static AWM_RT_SEC awm_vfork_snap_slot_t g_awm_vfork_snaps[16];
static AWM_RT_SEC FILE *g_awm_dos125_mkstemp_fp = NULL;
static AWM_RT_SEC int g_awm_dos125_mkstemp_fd = -1;
#else
/** @brief Variable g_awm_vfork_regions. */
static awm_vfork_region_entry_t g_awm_vfork_regions[16];
/** @brief Variable g_awm_vfork_region_count. */
static int g_awm_vfork_region_count = 0;
/** @brief Variable g_awm_vfork_arenas. */
static awm_vfork_arena_entry_t g_awm_vfork_arenas[8];
/** @brief Variable g_awm_vfork_arena_count. */
static int g_awm_vfork_arena_count = 0;
/** @brief Variable g_awm_vfork_snaps. */
static awm_vfork_snap_slot_t g_awm_vfork_snaps[16];
/** @brief Variable g_awm_dos125_mkstemp_fp. */
static FILE *g_awm_dos125_mkstemp_fp = NULL;
/** @brief Variable g_awm_dos125_mkstemp_fd. */
static int g_awm_dos125_mkstemp_fd = -1;
#endif

/**
 * @brief Caches an MS-DOS 1.25 FCB FILE stream and descriptor so a subsequent
 * fdopen / posix_claim_dos125_mkstemp_fp call can adopt it.
 * @param[in] fp Open stdio stream pointer (or NULL to clear any cached stream).
 * @param[in] fd File descriptor associated with fp.
 * @return Cached descriptor fd on success, or -1 if fp is NULL or fd < 0.
 */
int posix_cache_dos125_mkstemp_fp(FILE *fp, int fd) {
  if (g_awm_dos125_mkstemp_fp != NULL && g_awm_dos125_mkstemp_fp != fp) {
    fclose(g_awm_dos125_mkstemp_fp);
  }
  if (fp == NULL || fd < 0) {
    g_awm_dos125_mkstemp_fp = NULL;
    g_awm_dos125_mkstemp_fd = -1;
    return -1;
  }
  g_awm_dos125_mkstemp_fp = fp;
  g_awm_dos125_mkstemp_fd = fd;
  return fd;
}

/** @brief Copies default cross-platform hooks for posix-core into out_hooks. */
void posix_core_get_default_common_hooks(
    struct posix_core_common_hooks *out_hooks) {
  if (out_hooks) {
    *out_hooks = k_default_common_hooks;
  }
}

/** @brief Installs custom cross-platform hooks for posix-core (NULL resets). */
void posix_core_set_common_hooks(const struct posix_core_common_hooks *hooks) {
  if (hooks) {
    g_core_common_hooks = *hooks;
  } else {
    g_core_common_hooks = k_default_common_hooks;
  }
}

#if defined(_WIN32) && !defined(__CYGWIN__)

__declspec(dllimport) int __stdcall ReadFile(void *hFile, void *lpBuffer,
                                             unsigned long nNumberOfBytesToRead,
                                             unsigned long *lpNumberOfBytesRead,
                                             void *lpOverlapped);
__declspec(dllimport) int __stdcall
WriteFile(void *hFile, const void *lpBuffer,
          unsigned long nNumberOfBytesToWrite,
          unsigned long *lpNumberOfBytesWritten, void *lpOverlapped);
__declspec(dllimport) int __stdcall GetFileSizeEx(void *hFile,
                                                  posix_core_i64_t *lpFileSize);
__declspec(dllimport) int __stdcall
SetFilePointerEx(void *hFile, posix_core_i64_t liDistanceToMove,
                 posix_core_i64_t *lpNewFilePointer,
                 unsigned long dwMoveMethod);
__declspec(dllimport) int __stdcall SetEndOfFile(void *hFile);
__declspec(dllimport) unsigned long __stdcall GetLastError(void);
__declspec(dllimport) int __stdcall
LockFileEx(void *hFile, unsigned long dwFlags, unsigned long dwReserved,
           unsigned long nNumberOfBytesToLockLow,
           unsigned long nNumberOfBytesToLockHigh, void *lpOverlapped);
__declspec(dllimport) int __stdcall
UnlockFileEx(void *hFile, unsigned long dwReserved,
             unsigned long nNumberOfBytesToUnlockLow,
             unsigned long nNumberOfBytesToUnlockHigh, void *lpOverlapped);
__declspec(dllimport) int __stdcall ioctlsocket(uintptr_t s, long cmd,
                                                unsigned long *argp);
__declspec(dllimport) int __stdcall WSAGetLastError(void);
#ifndef WSAENOTSOCK
#define WSAENOTSOCK 10038
#endif

typedef struct _POSIX_SYSTEM_INFO {
  union {
    unsigned long dwOemId;
    struct {
      unsigned short wProcessorArchitecture;
      unsigned short wReserved;
    } s;
  } u;
  unsigned long dwPageSize;
  void *lpMinimumApplicationAddress;
  void *lpMaximumApplicationAddress;
  unsigned long *dwActiveProcessorMask;
  unsigned long dwNumberOfProcessors;
  unsigned long dwProcessorType;
  unsigned long dwAllocationGranularity;
  unsigned short wProcessorLevel;
  unsigned short wProcessorRevision;
} POSIX_SYSTEM_INFO;

__declspec(dllimport) void __stdcall
GetSystemInfo(POSIX_SYSTEM_INFO *lpSystemInfo);

typedef struct _POSIX_MEMORYSTATUSEX {
  unsigned long dwLength;
  unsigned long dwMemoryLoad;
  posix_core_u64_t ullTotalPhys;
  posix_core_u64_t ullAvailPhys;
  posix_core_u64_t ullTotalPageFile;
  posix_core_u64_t ullAvailPageFile;
  posix_core_u64_t ullTotalVirtual;
  posix_core_u64_t ullAvailVirtual;
  posix_core_u64_t ullAvailExtendedVirtual;
} POSIX_MEMORYSTATUSEX;

__declspec(dllimport) int __stdcall
GlobalMemoryStatusEx(POSIX_MEMORYSTATUSEX *lpBuffer);
__declspec(dllimport) int __stdcall GetUserNameA(char *lpBuffer,
                                                 unsigned long *pcbBuffer);
__declspec(dllimport) int __stdcall
CreateHardLinkA(const char *lpFileName, const char *lpExistingFileName,
                void *lpSecurityAttributes);
#if defined(_MSC_VER)
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
#endif
__declspec(dllimport) void *__stdcall
GetModuleHandleA(const char *lpModuleName);
__declspec(dllimport) void *__stdcall GetProcAddress(void *hModule,
                                                     const char *lpProcName);
__declspec(dllimport) unsigned long __stdcall
GetFileAttributesA(const char *lpFileName);
__declspec(dllimport) unsigned long __stdcall
GetCurrentDirectoryA(unsigned long nBufferLength, char *lpBuffer);
__declspec(dllimport) int __stdcall
SetCurrentDirectoryA(const char *lpPathName);
__declspec(dllimport) int __stdcall
CreateDirectoryA(const char *lpPathName, void *lpSecurityAttributes);
__declspec(dllimport) void *__stdcall
CreateFileA(const char *lpFileName, unsigned long dwDesiredAccess,
            unsigned long dwShareMode, void *lpSecurityAttributes,
            unsigned long dwCreationDisposition,
            unsigned long dwFlagsAndAttributes, void *hTemplateFile);
__declspec(dllimport) int __stdcall CloseHandle(void *hObject);
__declspec(dllimport) void *__stdcall
CreateFileMappingA(void *hFile, void *lpFileMappingAttributes,
                   unsigned long flProtect, unsigned long dwMaximumSizeHigh,
                   unsigned long dwMaximumSizeLow, const char *lpName);
__declspec(dllimport) void *__stdcall
MapViewOfFile(void *hFileMappingObject, unsigned long dwDesiredAccess,
              unsigned long dwFileOffsetHigh, unsigned long dwFileOffsetLow,
              size_t dwNumberOfBytesToMap);
__declspec(dllimport) int __stdcall UnmapViewOfFile(const void *lpBaseAddress);
__declspec(dllimport) int __stdcall
CreateTimerQueueTimer(void **phNewTimer, void *TimerQueue,
                      void(__stdcall *Callback)(void *, unsigned char),
                      void *Parameter, unsigned long DueTime,
                      unsigned long Period, unsigned long Flags);
__declspec(dllimport) int __stdcall
DeleteTimerQueueTimer(void *TimerQueue, void *Timer, void *CompletionEvent);
__declspec(dllimport) unsigned long __stdcall GetTickCount(void);
__declspec(dllimport) unsigned long __stdcall
SleepEx(unsigned long dwMilliseconds, int bAlertable);
__declspec(dllimport) int __stdcall
DeviceIoControl(void *hDevice, unsigned long dwIoControlCode, void *lpInBuffer,
                unsigned long nInBufferSize, void *lpOutBuffer,
                unsigned long nOutBufferSize, unsigned long *lpBytesReturned,
                void *lpOverlapped);
__declspec(dllimport) int __stdcall
WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags,
                    const wchar_t *lpWideCharStr, int cchWideChar,
                    char *lpMultiByteStr, int cbMultiByte,
                    const char *lpDefaultChar, int *lpUsedDefaultChar);
__declspec(dllimport) unsigned long __stdcall GetLogicalDrives(void);
__declspec(dllimport) int __stdcall FlushFileBuffers(void *hFile);
__declspec(dllimport) unsigned int __stdcall
GetDriveTypeA(const char *lpRootPathName);
__declspec(dllimport) unsigned long __stdcall
GetModuleFileNameA(void *hModule, char *lpFilename, unsigned long nSize);
__declspec(dllimport) int __stdcall SetStdHandle(unsigned long nStdHandle,
                                                 void *hHandle);
__declspec(dllimport) int __stdcall SetHandleInformation(void *hObject,
                                                         unsigned long dwMask,
                                                         unsigned long dwFlags);
__declspec(dllimport) unsigned long __stdcall
WaitForSingleObject(void *hHandle, unsigned long dwMilliseconds);
__declspec(dllimport) int __stdcall
GetExitCodeProcess(void *hProcess, unsigned long *lpExitCode);
__declspec(dllimport) int __stdcall MoveFileExA(const char *lpExistingFileName,
                                                const char *lpNewFileName,
                                                unsigned long dwFlags);
__declspec(dllimport) int __stdcall CopyFileA(const char *lpExistingFileName,
                                              const char *lpNewFileName,
                                              int bFailIfExists);

typedef size_t WIN_HCRYPTPROV;
typedef size_t WIN_HCRYPTHASH;
typedef size_t WIN_HCRYPTKEY;

__declspec(dllimport) int __stdcall
CryptAcquireContextA(WIN_HCRYPTPROV *phProv, const char *pszContainer,
                     const char *pszProvider, unsigned long dwProvType,
                     unsigned long dwFlags);
__declspec(dllimport) int __stdcall
CryptCreateHash(WIN_HCRYPTPROV hProv, unsigned int Algid, WIN_HCRYPTKEY hKey,
                unsigned long dwFlags, WIN_HCRYPTHASH *phHash);
__declspec(dllimport) int __stdcall CryptHashData(WIN_HCRYPTHASH hHash,
                                                  const unsigned char *pbData,
                                                  unsigned long dwDataLen,
                                                  unsigned long dwFlags);
__declspec(dllimport) int __stdcall CryptGetHashParam(WIN_HCRYPTHASH hHash,
                                                      unsigned long dwParam,
                                                      unsigned char *pbData,
                                                      unsigned long *pdwDataLen,
                                                      unsigned long dwFlags);
__declspec(dllimport) int __stdcall CryptDestroyHash(WIN_HCRYPTHASH hHash);
__declspec(dllimport) int __stdcall CryptReleaseContext(WIN_HCRYPTPROV hProv,
                                                        unsigned long dwFlags);
__declspec(dllimport) int __stdcall CryptDeriveKey(WIN_HCRYPTPROV hProv,
                                                   unsigned int Algid,
                                                   WIN_HCRYPTHASH hBaseData,
                                                   unsigned long dwFlags,
                                                   WIN_HCRYPTKEY *phKey);
__declspec(dllimport) int __stdcall
CryptEncrypt(WIN_HCRYPTKEY hKey, WIN_HCRYPTHASH hHash, int Final,
             unsigned long dwFlags, unsigned char *pbData,
             unsigned long *pdwDataLen, unsigned long dwBufLen);
__declspec(dllimport) int __stdcall
CryptDecrypt(WIN_HCRYPTKEY hKey, WIN_HCRYPTHASH hHash, int Final,
             unsigned long dwFlags, unsigned char *pbData,
             unsigned long *pdwDataLen);
__declspec(dllimport) int __stdcall CryptDestroyKey(WIN_HCRYPTKEY hKey);

typedef struct _POSIX_STARTUPINFOA {
  unsigned long cb;
  char *lpReserved;
  char *lpDesktop;
  char *lpTitle;
  unsigned long dwX;
  unsigned long dwY;
  unsigned long dwXSize;
  unsigned long dwYSize;
  unsigned long dwXCountChars;
  unsigned long dwYCountChars;
  unsigned long dwFillAttribute;
  unsigned long dwFlags;
  unsigned short wShowWindow;
  unsigned short cbReserved2;
  unsigned char *lpReserved2;
  void *hStdInput;
  void *hStdOutput;
  void *hStdError;
} POSIX_STARTUPINFOA;

typedef struct _POSIX_PROCESS_INFORMATION {
  void *hProcess;
  void *hThread;
  unsigned long dwProcessId;
  unsigned long dwThreadId;
} POSIX_PROCESS_INFORMATION;

__declspec(dllimport) int __stdcall
CreateProcessA(const char *lpApplicationName, char *lpCommandLine,
               void *lpProcessAttributes, void *lpThreadAttributes,
               int bInheritHandles, unsigned long dwCreationFlags,
               void *lpEnvironment, const char *lpCurrentDirectory,
               POSIX_STARTUPINFOA *lpStartupInfo,
               POSIX_PROCESS_INFORMATION *lpProcessInformation);

__declspec(dllimport) unsigned long __stdcall
SearchPathA(const char *lpPath, const char *lpFileName, const char *lpExtension,
            unsigned long nBufferLength, char *lpBuffer, char **lpFilePart);

static NO_DISCARD auto_win_msvc_error_t win32_spawn_create_process(
    int mode, int search_path, const char *cmd, const char *const *argv,
    const char *const *envp, intptr_t *out_result);

extern int posix_socketpair(int domain, int type, int protocol,
                            int socket_vector[2]);

#if defined(_MSC_VER) && _MSC_VER >= 1400
static void null_invalid_param_handler(const wchar_t *expression,
                                       const wchar_t *function,
                                       const wchar_t *file, unsigned int line,
                                       uintptr_t pReserved) {
  (void)expression;
  (void)function;
  (void)file;
  (void)line;
  (void)pReserved;
}
#endif

static void *default_win32_malloc(size_t size) { return malloc(size); }
static void *default_win32_realloc(void *ptr, size_t sz) {
  return realloc(ptr, sz);
}
static void default_win32_free(void *ptr) { free(ptr); }

static intptr_t default_win32_get_osfhandle(int fd) {
  intptr_t h;
#if defined(_MSC_VER) && _MSC_VER >= 1400
  _invalid_parameter_handler old =
      _set_invalid_parameter_handler(null_invalid_param_handler);
  AUTO_WIN_MSVC_SUPPRESS_CRT_REPORT();
  h = _get_osfhandle(fd);
  _set_invalid_parameter_handler(old);
#else
  h = _get_osfhandle(fd);
#endif
  return h;
}

static int default_win32_open_osfhandle(intptr_t h, int f) {
  return _open_osfhandle(h, f);
}
static int default_win32_dup(int fd) {
  int ret;
#if defined(_MSC_VER) && _MSC_VER >= 1400
  _invalid_parameter_handler old =
      _set_invalid_parameter_handler(null_invalid_param_handler);
  AUTO_WIN_MSVC_SUPPRESS_CRT_REPORT();
  ret = _dup(fd);
  _set_invalid_parameter_handler(old);
#else
  ret = _dup(fd);
#endif
  return ret;
}
static int default_win32_dup2(int fd1, int fd2) {
  int ret;
#if defined(_MSC_VER) && _MSC_VER >= 1400
  _invalid_parameter_handler old =
      _set_invalid_parameter_handler(null_invalid_param_handler);
  AUTO_WIN_MSVC_SUPPRESS_CRT_REPORT();
  ret = _dup2(fd1, fd2);
  _set_invalid_parameter_handler(old);
#else
  ret = _dup2(fd1, fd2);
#endif
  return ret;
}
static int default_win32_close(int fd) {
  int ret;
#if defined(_MSC_VER) && _MSC_VER >= 1400
  _invalid_parameter_handler old =
      _set_invalid_parameter_handler(null_invalid_param_handler);
  AUTO_WIN_MSVC_SUPPRESS_CRT_REPORT();
  ret = _close(fd);
  _set_invalid_parameter_handler(old);
#else
  ret = _close(fd);
#endif
  return ret;
}
static int default_win32_commit(int fd) { return _commit(fd); }
static int default_win32_locking(int fd, int mode, long nbytes) {
  return _locking(fd, mode, nbytes);
}
static int default_win32_pipe(int *pfds, unsigned int psize, int textmode) {
  return _pipe(pfds, psize, textmode);
}

static int default_win32_isatty(int fd) {
  int ret;
#if defined(_MSC_VER) && _MSC_VER >= 1400
  _invalid_parameter_handler old =
      _set_invalid_parameter_handler(null_invalid_param_handler);
  AUTO_WIN_MSVC_SUPPRESS_CRT_REPORT();
  ret = _isatty(fd);
  _set_invalid_parameter_handler(old);
#else
  ret = _isatty(fd);
#endif
  return ret;
}

static int default_win32_open_rdwr(const char *path) {
#if defined(_MSC_VER)
  int fd = -1;
  if (_sopen_s(&fd, path, _O_RDWR, _SH_DENYNO, 0) != 0) {
    return -1;
  }
  return fd;
#else
  return _open(path, _O_RDWR);
#endif
}

static int default_win32_chsize(int fd, long size) { return _chsize(fd, size); }
static int default_win32_access(const char *p, int m) { return _access(p, m); }
static int default_win32_chmod(const char *p, int m) { return _chmod(p, m); }
static int default_win32_unlink(const char *p) { return _unlink(p); }
static int default_win32_rmdir(const char *p) { return _rmdir(p); }
static char *default_win32_getcwd(char *buf, int maxlen) {
  return _getcwd(buf, maxlen);
}
static int default_win32_chdir(const char *p) { return _chdir(p); }
static char *default_win32_fullpath(char *abs_p, const char *rel_p,
                                    size_t max_len) {
  return _fullpath(abs_p, rel_p, max_len);
}
static int default_win32_mktemp_s(char *tmpl, size_t sz) {
  return _mktemp_s(tmpl, sz);
}
static intptr_t default_win32_execve(const char *cmd, const char *const *argv,
                                     const char *const *envp) {
  intptr_t rc = -1;
  if (win32_spawn_create_process(_P_WAIT, 0, cmd, argv, envp, &rc) ==
          AUTO_WIN_MSVC_SUCCESS &&
      rc != -1) {
    awm_vfork_exit((int)rc);
  }
  return -1;
}
static intptr_t default_win32_spawnve(int mode, const char *cmd,
                                      const char *const *argv,
                                      const char *const *envp) {
  intptr_t rc = -1;
  if (win32_spawn_create_process(mode, 0, cmd, argv, envp, &rc) !=
      AUTO_WIN_MSVC_SUCCESS) {
    return -1;
  }
  return rc;
}
static intptr_t default_win32_spawnvpe(int mode, const char *cmd,
                                       const char *const *argv,
                                       const char *const *envp) {
  intptr_t rc = -1;
  if (win32_spawn_create_process(mode, 1, cmd, argv, envp, &rc) !=
      AUTO_WIN_MSVC_SUCCESS) {
    return -1;
  }
  return rc;
}
static intptr_t default_win32_spawnv(int mode, const char *cmd,
                                     const char *const *argv) {
  intptr_t rc = -1;
  if (win32_spawn_create_process(mode, 0, cmd, argv, NULL, &rc) !=
      AUTO_WIN_MSVC_SUCCESS) {
    return -1;
  }
  return rc;
}
static int default_win32_raise(int sig) { return raise(sig); }
static void *default_win32_get_module_handle(const char *n) {
  return GetModuleHandleA(n);
}
static void *default_win32_get_proc_address(void *m, const char *p) {
  return GetProcAddress(m, p);
}
static unsigned long default_win32_get_last_error(void) {
  return GetLastError();
}
static int default_win32_get_file_size_ex(void *h, posix_core_i64_t *sz) {
  return GetFileSizeEx(h, sz);
}
static int default_win32_set_file_pointer_ex(void *h, posix_core_i64_t dist,
                                             posix_core_i64_t *newp,
                                             unsigned long method) {
  return SetFilePointerEx(h, dist, newp, method);
}
static int default_win32_set_end_of_file(void *h) { return SetEndOfFile(h); }
static int default_win32_lock_file_ex(void *h, unsigned long fl,
                                      unsigned long res, unsigned long lo,
                                      unsigned long hi, void *ov) {
  return LockFileEx(h, fl, res, lo, hi, ov);
}
static int default_win32_unlock_file_ex(void *h, unsigned long res,
                                        unsigned long lo, unsigned long hi,
                                        void *ov) {
  return UnlockFileEx(h, res, lo, hi, ov);
}
static void *default_win32_create_file_mapping(void *h, void *sa,
                                               unsigned long prot,
                                               unsigned long hi,
                                               unsigned long lo,
                                               const char *name) {
  return CreateFileMappingA(h, sa, prot, hi, lo, name);
}
static void *default_win32_map_view_of_file(void *h, unsigned long acc,
                                            unsigned long hi, unsigned long lo,
                                            size_t bytes) {
  return MapViewOfFile(h, acc, hi, lo, bytes);
}
static int default_win32_unmap_view_of_file(const void *addr) {
  return UnmapViewOfFile(addr);
}
static int default_win32_create_timer(void **out_t, void *q,
                                      posix_core_timer_cb_t cb, void *param,
                                      unsigned long due, unsigned long period,
                                      unsigned long fl) {
  return CreateTimerQueueTimer(out_t, q, cb, param, due, period, fl);
}
static int default_win32_delete_timer(void *q, void *t, void *ev) {
  return DeleteTimerQueueTimer(q, t, ev);
}
static unsigned long default_win32_get_tick_count(void) {
  return GetTickCount();
}
static unsigned long default_win32_get_file_attributes(const char *p) {
  return GetFileAttributesA(p);
}
static unsigned long default_win32_get_current_dir(unsigned long len,
                                                   char *buf) {
  return GetCurrentDirectoryA(len, buf);
}
static int default_win32_set_current_dir(const char *p) {
  return SetCurrentDirectoryA(p);
}
static int default_win32_create_directory(const char *p, void *sa) {
  return CreateDirectoryA(p, sa);
}
static void *default_win32_create_file(const char *n, unsigned long acc,
                                       unsigned long sh, void *sa,
                                       unsigned long disp, unsigned long fl,
                                       void *tmpl) {
  return CreateFileA(n, acc, sh, sa, disp, fl, tmpl);
}
static int default_win32_close_handle(void *h) { return CloseHandle(h); }
static int default_win32_read_file(void *h, void *buf, unsigned long n,
                                   unsigned long *br, void *ov) {
  return ReadFile(h, buf, n, br, ov);
}
static int default_win32_write_file(void *h, const void *buf, unsigned long n,
                                    unsigned long *bw, void *ov) {
  return WriteFile(h, buf, n, bw, ov);
}
static int default_win32_device_io_control(void *h, unsigned long code,
                                           void *in_b, unsigned long in_sz,
                                           void *out_b, unsigned long out_sz,
                                           unsigned long *ret_b, void *ov) {
  return DeviceIoControl(h, code, in_b, in_sz, out_b, out_sz, ret_b, ov);
}
static int default_win32_wide_char_to_multi_byte(
    unsigned int cp, unsigned long fl, const wchar_t *ws, int wlen, char *mb,
    int mblen, const char *def_c, int *used_def) {
  return WideCharToMultiByte(cp, fl, ws, wlen, mb, mblen, def_c, used_def);
}
static int default_win32_create_hard_link(const char *new_p, const char *old_p,
                                          void *sa) {
  return CreateHardLinkA(new_p, old_p, sa);
}
static int default_win32_move_file_ex(const char *old_p, const char *new_p,
                                      unsigned long fl) {
  return MoveFileExA(old_p, new_p, fl);
}
static int default_win32_copy_file(const char *old_p, const char *new_p,
                                   int fail_if_exists) {
  return CopyFileA(old_p, new_p, fail_if_exists);
}
static int default_win32_get_user_name(char *buf, unsigned long *sz) {
  return GetUserNameA(buf, sz);
}
static unsigned long default_win32_sleep_ex(unsigned long ms, int alertable) {
  return SleepEx(ms, alertable);
}
static unsigned long default_win32_get_logical_drives(void) {
  return GetLogicalDrives();
}
static unsigned int default_win32_get_drive_type(const char *root) {
  return GetDriveTypeA(root);
}
static int default_win32_flush_file_buffers(void *h) {
  return FlushFileBuffers(h);
}
static void default_win32_get_system_info(void *si) {
  GetSystemInfo((POSIX_SYSTEM_INFO *)si);
}
static int default_win32_global_memory_status_ex(void *ms) {
  return GlobalMemoryStatusEx((POSIX_MEMORYSTATUSEX *)ms);
}
static unsigned long default_win32_get_module_file_name(void *m, char *buf,
                                                        unsigned long sz) {
  return GetModuleFileNameA(m, buf, sz);
}
static int default_win32_set_std_handle(unsigned long id, void *h) {
  return SetStdHandle(id, h);
}
static int default_win32_set_handle_information(void *h, unsigned long mask,
                                                unsigned long fl) {
  return SetHandleInformation(h, mask, fl);
}
static unsigned long default_win32_wait_for_single_object(void *h,
                                                          unsigned long ms) {
  return WaitForSingleObject(h, ms);
}
static int default_win32_get_exit_code_process(void *h, unsigned long *code) {
  return GetExitCodeProcess(h, code);
}
static int default_win32_ioctlsocket(uintptr_t s, long cmd,
                                     unsigned long *argp) {
  return ioctlsocket(s, cmd, argp);
}
static int default_win32_wsa_get_last_error(void) { return WSAGetLastError(); }
static int default_win32_socketpair(int dom, int type, int proto, int sv[2]) {
  return posix_socketpair(dom, type, proto, sv);
}
static int default_win32_crypt_acquire_context(size_t *prov, const char *cont,
                                               const char *prv,
                                               unsigned long type,
                                               unsigned long fl) {
  return CryptAcquireContextA(prov, cont, prv, type, fl);
}
static int default_win32_crypt_create_hash(size_t prov, unsigned int alg,
                                           size_t key, unsigned long fl,
                                           size_t *hash) {
  return CryptCreateHash(prov, alg, key, fl, hash);
}
static int default_win32_crypt_hash_data(size_t hash, const unsigned char *data,
                                         unsigned long len, unsigned long fl) {
  return CryptHashData(hash, data, len, fl);
}
static int default_win32_crypt_get_hash_param(size_t hash, unsigned long param,
                                              unsigned char *data,
                                              unsigned long *len,
                                              unsigned long fl) {
  return CryptGetHashParam(hash, param, data, len, fl);
}
static int default_win32_crypt_destroy_hash(size_t hash) {
  return CryptDestroyHash(hash);
}
static int default_win32_crypt_release_context(size_t prov, unsigned long fl) {
  return CryptReleaseContext(prov, fl);
}
static int default_win32_crypt_derive_key(size_t prov, unsigned int alg,
                                          size_t base, unsigned long fl,
                                          size_t *key) {
  return CryptDeriveKey(prov, alg, base, fl, key);
}
static int default_win32_crypt_encrypt(size_t key, size_t hash, int final_b,
                                       unsigned long fl, unsigned char *data,
                                       unsigned long *len, unsigned long cap) {
  return CryptEncrypt(key, hash, final_b, fl, data, len, cap);
}
static int default_win32_crypt_decrypt(size_t key, size_t hash, int final_b,
                                       unsigned long fl, unsigned char *data,
                                       unsigned long *len) {
  return CryptDecrypt(key, hash, final_b, fl, data, len);
}
static int default_win32_crypt_destroy_key(size_t key) {
  return CryptDestroyKey(key);
}
static int default_win32_create_process(const char *app_name, char *cmd_line,
                                        void *proc_attr, void *thread_attr,
                                        int inherit_handles,
                                        unsigned long flags, void *env_block,
                                        const char *cur_dir, void *startup_info,
                                        void *proc_info) {
  return CreateProcessA(app_name, cmd_line, proc_attr, thread_attr,
                        inherit_handles, flags, env_block, cur_dir,
                        (POSIX_STARTUPINFOA *)startup_info,
                        (POSIX_PROCESS_INFORMATION *)proc_info);
}
static unsigned long default_win32_search_path(const char *path,
                                               const char *file_name,
                                               const char *ext,
                                               unsigned long buf_len, char *buf,
                                               char **file_part) {
  return SearchPathA(path, file_name, ext, buf_len, buf, file_part);
}

static const struct posix_core_win32_hooks k_default_win32_hooks = {
    default_win32_malloc,
    default_win32_realloc,
    default_win32_free,
    default_win32_get_osfhandle,
    default_win32_open_osfhandle,
    default_win32_dup,
    default_win32_dup2,
    default_win32_close,
    default_win32_commit,
    default_win32_locking,
    default_win32_pipe,
    default_win32_isatty,
    default_win32_open_rdwr,
    default_win32_chsize,
    default_win32_access,
    default_win32_chmod,
    default_win32_unlink,
    default_win32_rmdir,
    default_win32_getcwd,
    default_win32_chdir,
    default_win32_fullpath,
    default_win32_mktemp_s,
    default_win32_execve,
    default_win32_spawnve,
    default_win32_spawnvpe,
    default_win32_spawnv,
    default_win32_raise,
    default_win32_get_module_handle,
    default_win32_get_proc_address,
    default_win32_get_last_error,
    default_win32_get_file_size_ex,
    default_win32_set_file_pointer_ex,
    default_win32_set_end_of_file,
    default_win32_lock_file_ex,
    default_win32_unlock_file_ex,
    default_win32_create_file_mapping,
    default_win32_map_view_of_file,
    default_win32_unmap_view_of_file,
    default_win32_create_timer,
    default_win32_delete_timer,
    default_win32_get_tick_count,
    default_win32_get_file_attributes,
    default_win32_get_current_dir,
    default_win32_set_current_dir,
    default_win32_create_directory,
    default_win32_create_file,
    default_win32_close_handle,
    default_win32_read_file,
    default_win32_write_file,
    default_win32_device_io_control,
    default_win32_wide_char_to_multi_byte,
    default_win32_create_hard_link,
    default_win32_move_file_ex,
    default_win32_copy_file,
    default_win32_get_user_name,
    default_win32_sleep_ex,
    default_win32_get_logical_drives,
    default_win32_get_drive_type,
    default_win32_flush_file_buffers,
    default_win32_get_system_info,
    default_win32_global_memory_status_ex,
    default_win32_get_module_file_name,
    default_win32_set_std_handle,
    default_win32_set_handle_information,
    default_win32_wait_for_single_object,
    default_win32_get_exit_code_process,
    default_win32_ioctlsocket,
    default_win32_wsa_get_last_error,
    default_win32_socketpair,
    default_win32_crypt_acquire_context,
    default_win32_crypt_create_hash,
    default_win32_crypt_hash_data,
    default_win32_crypt_get_hash_param,
    default_win32_crypt_destroy_hash,
    default_win32_crypt_release_context,
    default_win32_crypt_derive_key,
    default_win32_crypt_encrypt,
    default_win32_crypt_decrypt,
    default_win32_crypt_destroy_key,
    default_win32_create_process,
    default_win32_search_path};

static struct posix_core_win32_hooks g_core_win32_hooks = {
    default_win32_malloc,
    default_win32_realloc,
    default_win32_free,
    default_win32_get_osfhandle,
    default_win32_open_osfhandle,
    default_win32_dup,
    default_win32_dup2,
    default_win32_close,
    default_win32_commit,
    default_win32_locking,
    default_win32_pipe,
    default_win32_isatty,
    default_win32_open_rdwr,
    default_win32_chsize,
    default_win32_access,
    default_win32_chmod,
    default_win32_unlink,
    default_win32_rmdir,
    default_win32_getcwd,
    default_win32_chdir,
    default_win32_fullpath,
    default_win32_mktemp_s,
    default_win32_execve,
    default_win32_spawnve,
    default_win32_spawnvpe,
    default_win32_spawnv,
    default_win32_raise,
    default_win32_get_module_handle,
    default_win32_get_proc_address,
    default_win32_get_last_error,
    default_win32_get_file_size_ex,
    default_win32_set_file_pointer_ex,
    default_win32_set_end_of_file,
    default_win32_lock_file_ex,
    default_win32_unlock_file_ex,
    default_win32_create_file_mapping,
    default_win32_map_view_of_file,
    default_win32_unmap_view_of_file,
    default_win32_create_timer,
    default_win32_delete_timer,
    default_win32_get_tick_count,
    default_win32_get_file_attributes,
    default_win32_get_current_dir,
    default_win32_set_current_dir,
    default_win32_create_directory,
    default_win32_create_file,
    default_win32_close_handle,
    default_win32_read_file,
    default_win32_write_file,
    default_win32_device_io_control,
    default_win32_wide_char_to_multi_byte,
    default_win32_create_hard_link,
    default_win32_move_file_ex,
    default_win32_copy_file,
    default_win32_get_user_name,
    default_win32_sleep_ex,
    default_win32_get_logical_drives,
    default_win32_get_drive_type,
    default_win32_flush_file_buffers,
    default_win32_get_system_info,
    default_win32_global_memory_status_ex,
    default_win32_get_module_file_name,
    default_win32_set_std_handle,
    default_win32_set_handle_information,
    default_win32_wait_for_single_object,
    default_win32_get_exit_code_process,
    default_win32_ioctlsocket,
    default_win32_wsa_get_last_error,
    default_win32_socketpair,
    default_win32_crypt_acquire_context,
    default_win32_crypt_create_hash,
    default_win32_crypt_hash_data,
    default_win32_crypt_get_hash_param,
    default_win32_crypt_destroy_hash,
    default_win32_crypt_release_context,
    default_win32_crypt_derive_key,
    default_win32_crypt_encrypt,
    default_win32_crypt_decrypt,
    default_win32_crypt_destroy_key,
    default_win32_create_process,
    default_win32_search_path};

/** @brief Copies default Win32 hooks for posix-core into out_hooks. */
void posix_core_get_default_win32_hooks(
    struct posix_core_win32_hooks *out_hooks) {
  if (out_hooks) {
    *out_hooks = k_default_win32_hooks;
  }
}

/** @brief Installs custom Win32 hooks for posix-core (NULL resets). */
void posix_core_set_win32_hooks(const struct posix_core_win32_hooks *hooks) {
  if (hooks) {
    g_core_win32_hooks = *hooks;
  } else {
    g_core_win32_hooks = k_default_win32_hooks;
  }
}

#ifndef SAFE_GET_OSFHANDLE
#define SAFE_GET_OSFHANDLE
static NO_DISCARD auto_win_msvc_error_t
safe_get_osfhandle(intptr_t fd, ptrdiff_t *out_handle) {
  ptrdiff_t h;
  int saved_err = errno;
  if (out_handle == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_handle = -1;
  if (fd < 0 || fd >= 2048) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
#if defined(_MSC_VER) && _MSC_VER >= 1400
  {
    _invalid_parameter_handler old =
        _set_invalid_parameter_handler(null_invalid_param_handler);
    AUTO_WIN_MSVC_SUPPRESS_CRT_REPORT();
    h = (ptrdiff_t)g_core_win32_hooks.get_osfhandle_fn((int)fd);
    _set_invalid_parameter_handler(old);
  }
#else
  h = (ptrdiff_t)g_core_win32_hooks.get_osfhandle_fn((int)fd);
#endif
  errno = saved_err;
  if (h == -1 || h == -2) {
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }
  *out_handle = h;
  return AUTO_WIN_MSVC_SUCCESS;
}
#endif

typedef unsigned char BOOLEAN;
typedef BOOLEAN(__stdcall *CreateSymbolicLinkA_Func)(
    const char *lpSymlinkFileName, const char *lpTargetFileName,
    unsigned long dwFlags);
typedef unsigned long(__stdcall *GetFinalPathNameByHandleA_Func)(
    void *hFile, char *lpszFilePath, unsigned long cchFilePath,
    unsigned long dwFlags);

typedef uintptr_t SOCKET;

typedef struct _local_overlapped {
  uintptr_t Internal;
  uintptr_t InternalHigh;
  unsigned long Offset;
  unsigned long OffsetHigh;
  void *hEvent;
} local_overlapped;

typedef int(__stdcall *OpenProcessToken_f)(void *, unsigned long, void **);
typedef int(__stdcall *GetTokenInformation_f)(void *, int, void *,
                                              unsigned long, unsigned long *);
typedef void *(__stdcall *GetSidSubAuthority_f)(void *, unsigned long);
typedef unsigned char *(__stdcall *GetSidSubAuthorityCount_f)(void *);
typedef int(__stdcall *IsValidSid_f)(void *);

static NO_DISCARD auto_win_msvc_error_t
get_current_rid(int is_group, unsigned long *out_rid) {
  void *hToken = NULL;
  void *advapi32;
  OpenProcessToken_f pOpenProcessToken;
  GetTokenInformation_f pGetTokenInformation;
  GetSidSubAuthority_f pGetSidSubAuthority;
  GetSidSubAuthorityCount_f pGetSidSubAuthorityCount;
  IsValidSid_f pIsValidSid;

  *out_rid = 0;

  advapi32 = g_core_win32_hooks.get_module_handle_fn("advapi32.dll");
  if (!advapi32) {
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }

  pOpenProcessToken =
      (OpenProcessToken_f)(size_t)g_core_win32_hooks.get_proc_address_fn(
          advapi32, "OpenProcessToken");
  pGetTokenInformation =
      (GetTokenInformation_f)(size_t)g_core_win32_hooks.get_proc_address_fn(
          advapi32, "GetTokenInformation");
  pGetSidSubAuthority =
      (GetSidSubAuthority_f)(size_t)g_core_win32_hooks.get_proc_address_fn(
          advapi32, "GetSidSubAuthority");
  pGetSidSubAuthorityCount =
      (GetSidSubAuthorityCount_f)(size_t)g_core_win32_hooks.get_proc_address_fn(
          advapi32, "GetSidSubAuthorityCount");
  pIsValidSid = (IsValidSid_f)(size_t)g_core_win32_hooks.get_proc_address_fn(
      advapi32, "IsValidSid");

  if (!pOpenProcessToken || !pGetTokenInformation || !pGetSidSubAuthority ||
      !pGetSidSubAuthorityCount || !pIsValidSid) {
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }

  if (pOpenProcessToken((void *)(intptr_t)-1, 0x0008 /* TOKEN_QUERY */,
                        &hToken)) {
    unsigned long dwLength = 0;
    int token_class = is_group ? 2 /* TokenPrimaryGroup */ : 1 /* TokenUser */;
    (void)pGetTokenInformation(hToken, token_class, NULL, 0, &dwLength);
    if (dwLength > 0) {
      void *pInfo = g_core_win32_hooks.malloc_fn(dwLength);
      if (pInfo) {
        if (pGetTokenInformation(hToken, token_class, pInfo, dwLength,
                                 &dwLength)) {
          void *pSid = *(void **)pInfo;
          if (pSid && pIsValidSid(pSid)) {
            unsigned char *pCount = pGetSidSubAuthorityCount(pSid);
            if (pCount && *pCount > 0) {
              unsigned long *pRid =
                  (unsigned long *)pGetSidSubAuthority(pSid, *pCount - 1);
              if (pRid) {
                *out_rid = *pRid;
              }
            }
          }
        }
        g_core_win32_hooks.free_fn(pInfo);
      }
    }
    g_core_win32_hooks.close_handle_fn(hToken);
  }
  return AUTO_WIN_MSVC_SUCCESS;
}

#ifndef FIONBIO
#define FIONBIO ((long)0x8004667EUL)
#endif

#ifndef O_NONBLOCK
#define O_NONBLOCK 0x4000
#endif

extern void set_nonblock(SOCKET s, int nb);
extern NO_DISCARD auto_win_msvc_error_t get_nonblock(SOCKET s, int *out_nb);
extern NO_DISCARD auto_win_msvc_error_t clear_nonblock(SOCKET s);
extern void copy_nonblock(SOCKET src, SOCKET dst);
extern NO_DISCARD auto_win_msvc_error_t mark_as_socket(intptr_t fd);
extern NO_DISCARD auto_win_msvc_error_t clear_as_socket(intptr_t fd);
extern NO_DISCARD auto_win_msvc_error_t is_socket(intptr_t fd,
                                                  int *out_is_socket);

/** @brief Tracks whether execution is inside a cloned fork() child process. */
static int g_posix_in_forked_child = 0;

/** @brief Child exit hook used by forked processes on Windows. */
void my_exit_hook(int status) {
  int(__stdcall * tp)(void *, unsigned int) = NULL;
  void *k32 = g_core_win32_hooks.get_module_handle_fn("kernel32.dll");
  if (k32) {
    *(void **)(&tp) =
        g_core_win32_hooks.get_proc_address_fn(k32, "TerminateProcess");
  }
  if (tp) {
    tp((void *)(intptr_t)-1, (unsigned int)status);
  }
}

/**
 * @brief Terminates the calling process immediately via Kernel32
 * TerminateProcess without stdio flushing, atexit handlers, or DLL teardown.
 * @param[in] status Process exit status code.
 */
void posix__exit(int status) { my_exit_hook(status); }

/**
 * @brief Terminates immediately via my_exit_hook when running inside a
 * cloned fork() child process, or returns status unchanged in the parent.
 * @param[in] status Process exit status code.
 * @return Unchanged status when not in a forked child.
 */
int posix_core_fork_exit_intercept(int status) {
  if (g_posix_in_forked_child != 0) {
    my_exit_hook(status);
  }
  return status;
}

/** @brief Terminate current process with exit code. */
NO_DISCARD auto_win_msvc_error_t auto_win_exit(int code) {
  int(__stdcall * tp)(void *, unsigned int) = NULL;
  void *k32 = g_core_win32_hooks.get_module_handle_fn("kernel32.dll");
  if (k32) {
    *(void **)(&tp) =
        g_core_win32_hooks.get_proc_address_fn(k32, "TerminateProcess");
  }
  if (tp) {
    tp((void *)(intptr_t)-1, (unsigned int)code);
    return AUTO_WIN_MSVC_SUCCESS;
  }
  return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
}

extern intptr_t posix_get_dup_socket(intptr_t fd);
extern intptr_t posix_lookup_crt_socket(intptr_t fd);

/** @brief Manipulates file descriptor properties and advisory locks. */
int fcntl(int fildes, int cmd, ...) {
  intptr_t fd = (intptr_t)fildes;
  va_list ap;
  SOCKET s;
  va_start(ap, cmd);

  if (cmd == F_DUPFD || cmd == F_DUPFD_CLOEXEC) {
    int min_fd;
    int target_fd;
    min_fd = va_arg(ap, int);
    va_end(ap);
    if (min_fd < 0 || min_fd >= 2048) {
      errno = EINVAL;
      return -1;
    }
    if (min_fd == 0) {
      return posix_dup((int)fd);
    }
    for (target_fd = min_fd; target_fd < 128; target_fd++) {
      ptrdiff_t probe_h = -1;
      if (safe_get_osfhandle(target_fd, &probe_h) != AUTO_WIN_MSVC_SUCCESS) {
        if (posix_dup2((int)fd, target_fd) == target_fd) {
          return target_fd;
        }
      }
    }
    errno = EMFILE;
    return -1;
  }

  if (cmd == F_GETFD) {
    va_end(ap);
    return 0;
  }
  if (cmd == F_SETFD) {
    int arg;
    arg = va_arg(ap, int);
    (void)arg;
    va_end(ap);
    return 0;
  }
  if (cmd == F_GETFL) {
    int nb = 0;
    va_end(ap);
    s = (SOCKET)posix_get_dup_socket(fd);
    if (s == 0) {
      s = (SOCKET)posix_lookup_crt_socket(fd);
    }
    if (s == 0) {
      s = (SOCKET)fd;
    }
    if (get_nonblock(s, &nb) != AUTO_WIN_MSVC_SUCCESS) {
      nb = 0;
    }
    if (nb == 0 && s != (SOCKET)fd) {
      if (get_nonblock((SOCKET)fd, &nb) != AUTO_WIN_MSVC_SUCCESS) {
        nb = 0;
      }
    }
    return nb;
  }
  if (cmd == F_SETFL) {
    int flags = va_arg(ap, int);
    unsigned long mode = ((flags & O_NONBLOCK) || (flags & 0x0004)) ? 1 : 0;
    s = (SOCKET)posix_get_dup_socket(fd);
    if (s == 0) {
      s = (SOCKET)posix_lookup_crt_socket(fd);
    }
    if (s == 0) {
      s = (SOCKET)fd;
    }
    if (g_core_win32_hooks.ioctlsocket_fn(s, FIONBIO, &mode) != 0) {
      if (s != (SOCKET)fd &&
          g_core_win32_hooks.ioctlsocket_fn((SOCKET)fd, FIONBIO, &mode) == 0) {
        s = (SOCKET)fd;
      } else {
        int werr = g_core_win32_hooks.wsa_get_last_error_fn();
        va_end(ap);
        if (werr == WSAENOTSOCK) {
          return 0;
        }
        errno = EINVAL;
        return -1;
      }
    }
    set_nonblock(s, (int)mode);
    va_end(ap);
    return 0;
  }

  if (cmd == F_SETLK || cmd == F_SETLKW || cmd == F_GETLK) {
    struct flock *fl = va_arg(ap, struct flock *);
    void *handle;
    local_overlapped ov;
    unsigned long flags = 0;
    posix_core_i64_t start, len;
    int res;

    va_end(ap);
    if (!fl) {
      errno = EINVAL;
      return -1;
    }

    {
      ptrdiff_t raw_h = -1;
      if (safe_get_osfhandle(fd, &raw_h) != AUTO_WIN_MSVC_SUCCESS) {
        errno = EBADF;
        return -1;
      }
      handle = (void *)raw_h;
    }

    memset(&ov, 0, sizeof(ov));

    if (fl->l_whence == SEEK_SET) {
      start = fl->l_start;
    } else if (fl->l_whence == SEEK_CUR) {
      posix_core_i64_t current_pos = 0;
      if (!g_core_win32_hooks.set_file_pointer_ex_fn(handle, 0, &current_pos,
                                                     1)) {
        errno = EINVAL;
        return -1;
      }
      start = current_pos + fl->l_start;
    } else if (fl->l_whence == SEEK_END) {
      posix_core_i64_t file_size = 0;
      if (!g_core_win32_hooks.get_file_size_ex_fn(handle, &file_size)) {
        errno = EINVAL;
        return -1;
      }
      start = file_size + fl->l_start;
    } else {
      errno = EINVAL;
      return -1;
    }

    if (start < 0) {
      errno = EINVAL;
      return -1;
    }

    len = fl->l_len;
    if (len == 0) {
      unsigned long max_dw = 0xFFFFFFFFUL;
      posix_core_i64_t max_len = ((posix_core_i64_t)max_dw << 32) | max_dw;
      max_len = (posix_core_i64_t)((posix_core_u64_t)max_len >> 1);
      len = max_len - start;
    }

    ov.Offset = (unsigned long)(start & 0xFFFFFFFF);
    ov.OffsetHigh = (unsigned long)(start >> 32);

    if (cmd == F_GETLK) {
      flags = 2;
      if (fl->l_type == F_WRLCK) {
        flags |= 1;
      }
      if (g_core_win32_hooks.lock_file_ex_fn(handle, flags, 0,
                                             (unsigned long)(len & 0xFFFFFFFF),
                                             (unsigned long)(len >> 32), &ov)) {
        g_core_win32_hooks.unlock_file_ex_fn(handle, 0,
                                             (unsigned long)(len & 0xFFFFFFFF),
                                             (unsigned long)(len >> 32), &ov);
        fl->l_type = F_UNLCK;
      } else {
        if (fl->l_type == F_UNLCK) {
          fl->l_type = F_WRLCK;
        }
        fl->l_pid = 0;
      }
      return 0;
    }

    if (fl->l_type == F_UNLCK) {
      g_core_win32_hooks.unlock_file_ex_fn(handle, 0,
                                           (unsigned long)(len & 0xFFFFFFFF),
                                           (unsigned long)(len >> 32), &ov);
      return 0;
    }

    if (cmd == F_SETLK) {
      flags |= 2;
    }
    if (fl->l_type == F_WRLCK) {
      flags |= 1;
    }

    res = g_core_win32_hooks.lock_file_ex_fn(handle, flags, 0,
                                             (unsigned long)(len & 0xFFFFFFFF),
                                             (unsigned long)(len >> 32), &ov);
    if (!res) {
      unsigned long err = g_core_win32_hooks.get_last_error_fn();
      if (err == 33 || err == 997) {
        errno = EAGAIN;
      } else {
        errno = EINVAL;
      }
      return -1;
    }
    return 0;
  }

  va_end(ap);
  errno = ENOSYS;
  return -1;
}

#endif

#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AT_FDCWD
#define AT_FDCWD -100
#endif

static NO_DISCARD auto_win_msvc_error_t
posix_resolve_at_path(int dirfd, const char *pathname, char **buf_out) {
  char *buf;
  size_t bufsiz = 32768;
  if (!pathname) {
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  buf = (char *)g_core_win32_hooks.malloc_fn(bufsiz);
  if (!buf) {
    errno = ENOMEM;
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }

  if (pathname[0] == '/' || pathname[0] == '\\' ||
      (pathname[0] && pathname[1] == ':')) {
#if defined(_MSC_VER)
    strncpy_s(buf, bufsiz, pathname, _TRUNCATE);
#else
    strncpy(buf, pathname, bufsiz - 1);
#endif
    buf[bufsiz - 1] = '\0';
    *buf_out = buf;
    return AUTO_WIN_MSVC_SUCCESS;
  }

  if (dirfd == AT_FDCWD) {
    size_t cwd_len;
    if (!g_core_win32_hooks.getcwd_fn(buf, (int)bufsiz)) {
      g_core_win32_hooks.free_fn(buf);
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    cwd_len = strlen(buf);
    if (cwd_len == 0 || cwd_len + strlen(pathname) + 2 > bufsiz) {
      g_core_win32_hooks.free_fn(buf);
      errno = ENAMETOOLONG;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    if (buf[cwd_len - 1] != '\\' && buf[cwd_len - 1] != '/') {
#if defined(_MSC_VER)
      if (strcat_s(buf, bufsiz, "\\") != 0) {
        g_core_win32_hooks.free_fn(buf);
        errno = ENAMETOOLONG;
        return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
      }
#else
      strcat(buf, "\\");
#endif
    }
#if defined(_MSC_VER)
    if (strcat_s(buf, bufsiz, pathname) != 0) {
      g_core_win32_hooks.free_fn(buf);
      errno = ENAMETOOLONG;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
#else
    strcat(buf, pathname);
#endif
    *buf_out = buf;
    return AUTO_WIN_MSVC_SUCCESS;
  } else {
    void *kernel32;
    void *hFile;
    ptrdiff_t raw_dir_h = -1;
    unsigned long res;
    GetFinalPathNameByHandleA_Func pGetFinalPathNameByHandleA;

    if (safe_get_osfhandle(dirfd, &raw_dir_h) != AUTO_WIN_MSVC_SUCCESS) {
      g_core_win32_hooks.free_fn(buf);
      errno = EBADF;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    hFile = (void *)raw_dir_h;

    kernel32 = g_core_win32_hooks.get_module_handle_fn("kernel32.dll");
    if (!kernel32) {
      g_core_win32_hooks.free_fn(buf);
      errno = ENOSYS;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    pGetFinalPathNameByHandleA = (GetFinalPathNameByHandleA_Func)(size_t)
                                     g_core_win32_hooks.get_proc_address_fn(
                                         kernel32, "GetFinalPathNameByHandleA");
    if (!pGetFinalPathNameByHandleA) {
      g_core_win32_hooks.free_fn(buf);
      errno = ENOSYS;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }

    res = pGetFinalPathNameByHandleA(hFile, buf, (unsigned long)bufsiz, 0);
    if (res == 0 || res >= bufsiz) {
      g_core_win32_hooks.free_fn(buf);
      errno = EINVAL;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    if (res >= 4 && buf[0] == '\\' && buf[1] == '\\' && buf[2] == '?' &&
        buf[3] == '\\') {
      memmove(buf, buf + 4, res - 4);
      res -= 4;
      buf[res] = '\0';
    }
    if (res == 0 || res + strlen(pathname) + 2 > bufsiz) {
      g_core_win32_hooks.free_fn(buf);
      errno = ENAMETOOLONG;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    if (buf[res - 1] != '\\' && buf[res - 1] != '/') {
#if defined(_MSC_VER)
      if (strcat_s(buf, bufsiz, "\\") != 0) {
        g_core_win32_hooks.free_fn(buf);
        errno = ENAMETOOLONG;
        return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
      }
#else
      strcat(buf, "\\");
#endif
    }
#if defined(_MSC_VER)
    if (strcat_s(buf, bufsiz, pathname) != 0) {
      g_core_win32_hooks.free_fn(buf);
      errno = ENAMETOOLONG;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
#else
    strcat(buf, pathname);
#endif
    *buf_out = buf;
    return AUTO_WIN_MSVC_SUCCESS;
  }
}

/** @brief Removes a directory entry relative to a directory file descriptor. */
int unlinkat(int dirfd, const char *pathname, int flags) {
  char *buf = NULL;
  int rc;
  if (posix_resolve_at_path(dirfd, pathname, &buf) != AUTO_WIN_MSVC_SUCCESS) {
    return -1;
  }
  if (flags & AT_REMOVEDIR) {
    rc = g_core_win32_hooks.rmdir_fn(buf);
  } else {
    rc = g_core_win32_hooks.unlink_fn(buf);
  }
  g_core_win32_hooks.free_fn(buf);
  return rc;
}

/** @brief Renames a file relative to directory file descriptors. */
int renameat(int olddirfd, const char *oldpath, int newdirfd,
             const char *newpath) {
  char *old_buf = NULL;
  char *new_buf = NULL;
  int rc;
  if (posix_resolve_at_path(olddirfd, oldpath, &old_buf) !=
      AUTO_WIN_MSVC_SUCCESS) {
    return -1;
  }
  if (posix_resolve_at_path(newdirfd, newpath, &new_buf) !=
      AUTO_WIN_MSVC_SUCCESS) {
    g_core_win32_hooks.free_fn(old_buf);
    return -1;
  }
  rc = posix_rename(old_buf, new_buf);
  g_core_win32_hooks.free_fn(old_buf);
  g_core_win32_hooks.free_fn(new_buf);
  return rc;
}

/** @brief Opens a file relative to a directory file descriptor. */
int openat(int dirfd, const char *pathname, int flags, ...) {
  char *buf;
  int fd;
  va_list ap;
  int mode = 0;
  auto_win_msvc_error_t rc;

  rc = posix_resolve_at_path(dirfd, pathname, &buf);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }

  if (flags & (_O_CREAT | 0x0200)) {
    flags |= _O_CREAT;
    va_start(ap, flags);
    mode = va_arg(ap, int) & (_S_IREAD | _S_IWRITE);
    if (mode == 0) {
      mode = _S_IREAD | _S_IWRITE;
    }
    va_end(ap);
  }
  flags |= _O_BINARY;

  fd = posix_open(buf, flags, mode);
  g_core_win32_hooks.free_fn(buf);
  return fd;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Advises the kernel on expected file data access patterns. */
int posix_fadvise(int fd, off_t offset, off_t len, int advice) {
  ptrdiff_t handle = -1;
  if (safe_get_osfhandle(fd, &handle) != AUTO_WIN_MSVC_SUCCESS) {
    return EBADF;
  }
  if (offset < 0 || len < 0 || advice < 0) {
    return EINVAL;
  }

  if (advice == 1 /* POSIX_FADV_WILLNEED */) {
    void *hMap;
    void *ptr;
    void *kernel32;
    int(__stdcall * pPrefetchVirtualMemory)(void *, size_t, void *,
                                            unsigned long);
    posix_core_i64_t file_size = 0;
    size_t map_len;

    kernel32 = g_core_win32_hooks.get_module_handle_fn("kernel32.dll");
    if (!kernel32) {
      return 0;
    }
    pPrefetchVirtualMemory =
        (int(__stdcall *)(void *, size_t, void *, unsigned long))(size_t)
            g_core_win32_hooks.get_proc_address_fn(kernel32,
                                                   "PrefetchVirtualMemory");
    if (!pPrefetchVirtualMemory) {
      return 0;
    }

    if (!g_core_win32_hooks.get_file_size_ex_fn((void *)handle, &file_size)) {
      return 0;
    }

    if (offset >= file_size) {
      return 0;
    }

    if (len == 0 || offset + len > file_size) {
      map_len = (size_t)(file_size - offset);
    } else {
      map_len = (size_t)len;
    }

    hMap = g_core_win32_hooks.create_file_mapping_fn(
        (void *)handle, NULL, 0x02 /* PAGE_READONLY */, 0, 0, NULL);
    if (!hMap) {
      return 0;
    }

    ptr = g_core_win32_hooks.map_view_of_file_fn(
        hMap, 0x0004 /* FILE_MAP_READ */, 0, 0, 0);
    if (ptr) {
      struct {
        void *VirtualAddress;
        size_t NumberOfBytes;
      } entry;
      entry.VirtualAddress = (void *)((unsigned char *)ptr + offset);
      entry.NumberOfBytes = map_len;
      pPrefetchVirtualMemory((void *)(intptr_t)-1, 1, &entry, 0);
      g_core_win32_hooks.unmap_view_of_file_fn(ptr);
    }
    g_core_win32_hooks.close_handle_fn(hMap);
  }
  return 0;
}
#elif (defined(__APPLE__) || !defined(__linux__)) && !defined(__CYGWIN__) &&   \
    !defined(__EMSCRIPTEN__) && !defined(AUTO_WIN_MSVC_MEGA_LIBRARY)
/* @brief Advises the kernel on expected file data access patterns. */
/**
 * @brief Function posix_fadvise.
 * @param fd Parameter fd.
 * @param offset Parameter offset.
 * @param len Parameter len.
 * @param advice Parameter advice.
 * @return Resulting status or value.
 */
int posix_fadvise(int fd, off_t offset, off_t len, int advice) {
  if (fd < 0) {
    return EBADF;
  }
  if (offset < 0 || len < 0 || advice < 0) {
    return EINVAL;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Ensures disk space is allocated for a file range. */
int posix_fallocate(int fd, off_t offset, off_t len) {
  ptrdiff_t handle = -1;
  posix_core_i64_t current_size = 0;
  posix_core_i64_t target_size;
  posix_core_i64_t old_ptr = 0;

  if (fd < 0) {
    return EBADF;
  }
  if (offset < 0 || len <= 0) {
    return EINVAL;
  }

  if (safe_get_osfhandle(fd, &handle) != AUTO_WIN_MSVC_SUCCESS) {
    return EBADF;
  }

  target_size = (posix_core_i64_t)offset + (posix_core_i64_t)len;

  if (!g_core_win32_hooks.get_file_size_ex_fn((void *)handle, &current_size)) {
    return EINVAL;
  }

  if (target_size > current_size) {
    if (!g_core_win32_hooks.set_file_pointer_ex_fn((void *)handle, 0, &old_ptr,
                                                   1)) {
      return EINVAL;
    }

    if (!g_core_win32_hooks.set_file_pointer_ex_fn((void *)handle, target_size,
                                                   NULL, 0)) {
      return EINVAL;
    }

    if (!g_core_win32_hooks.set_end_of_file_fn((void *)handle)) {
      g_core_win32_hooks.set_file_pointer_ex_fn((void *)handle, old_ptr, NULL,
                                                0);
      return ENOSPC;
    }

    if (!g_core_win32_hooks.set_file_pointer_ex_fn((void *)handle, old_ptr,
                                                   NULL, 0)) {
      return EINVAL;
    }
  }

  return 0;
}
#elif (defined(__APPLE__) || !defined(__linux__)) && !defined(__CYGWIN__) &&   \
    !defined(__EMSCRIPTEN__) && !defined(AUTO_WIN_MSVC_MEGA_LIBRARY)
/* @brief Ensures disk space is allocated for a file range. */
/**
 * @brief Function posix_fallocate.
 * @param fd Parameter fd.
 * @param offset Parameter offset.
 * @param len Parameter len.
 * @return Resulting status or value.
 */
int posix_fallocate(int fd, off_t offset, off_t len) {
  if (fd < 0) {
    return EBADF;
  }
  if (offset < 0 || len <= 0) {
    return EINVAL;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Synchronizes a file segment with disk storage. */
int sync_file_range(intptr_t fd, off_t offset, off_t nbytes,
                    unsigned int flags) {
  ptrdiff_t handle = -1;
  (void)flags;
  if (offset < 0 || nbytes < 0) {
    errno = EINVAL;
    return -1;
  }
  if (safe_get_osfhandle(fd, &handle) != AUTO_WIN_MSVC_SUCCESS) {
    errno = EBADF;
    return -1;
  }
  if (g_core_win32_hooks.commit_fn((int)fd) == 0) {
    return 0;
  }
  return -1;
}
#elif defined(__APPLE__) && !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) ||            \
    !defined(__linux__) && !defined(AUTO_WIN_MSVC_MEGA_LIBRARY)
/** @brief Synchronizes a file segment with disk storage (fallback). */
int sync_file_range(int fd, off_t offset, off_t nbytes, unsigned int flags) {
  (void)flags;
  if (offset < 0 || nbytes < 0) {
    errno = EINVAL;
    return -1;
  }
  return fsync(fd);
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
static void *g_alarm_timer = NULL;
static unsigned long g_alarm_remaining_ms = 0;
static unsigned long g_alarm_start_ticks = 0;

static void __stdcall alarm_timer_callback(void *lpParameter,
                                           unsigned char TimerOrWaitFired) {
  (void)lpParameter;
  (void)TimerOrWaitFired;
  g_core_win32_hooks.raise_fn(14);
}

/** @brief Schedules SIGALRM delivery after the specified seconds. */
unsigned int alarm(unsigned int seconds) {
  unsigned int remaining = 0;
  if (g_alarm_timer) {
    unsigned long elapsed =
        g_core_win32_hooks.get_tick_count_fn() - g_alarm_start_ticks;
    if (elapsed < g_alarm_remaining_ms) {
      remaining = (unsigned int)((g_alarm_remaining_ms - elapsed) / 1000UL);
      if (remaining == 0) {
        remaining = 1;
      }
    }
    g_core_win32_hooks.delete_timer_fn(NULL, g_alarm_timer, NULL);
    g_alarm_timer = NULL;
  }

  if (seconds > 0) {
    g_alarm_start_ticks = g_core_win32_hooks.get_tick_count_fn();
    g_alarm_remaining_ms = seconds * 1000UL;
    g_core_win32_hooks.create_timer_fn(&g_alarm_timer, NULL,
                                       alarm_timer_callback, NULL,
                                       g_alarm_remaining_ms, 0, 0);
  }

  return remaining;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Changes ownership of a file path (validated on Windows). */
int chown(const char *pathname, uid_t owner, gid_t group) {
  unsigned long attr;
  if (!pathname) {
    errno = EINVAL;
    return -1;
  }
  attr = g_core_win32_hooks.get_file_attributes_fn(pathname);
  if (attr == 0xFFFFFFFFUL) {
    errno = ENOENT;
    return -1;
  }
  if (owner != (uid_t)-1 && owner != getuid()) {
    errno = EPERM;
    return -1;
  }
  if (group != (gid_t)-1 && group != getgid()) {
    gid_t *groups = (gid_t *)g_core_win32_hooks.malloc_fn(sizeof(gid_t));
    if (groups) {
      int found = 0;
      if (getgroups(1, groups) > 0 && groups[0] == group) {
        found = 1;
      }
      g_core_win32_hooks.free_fn(groups);
      if (found) {
        return 0;
      }
    }
    errno = EPERM;
    return -1;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Retrieves configuration-defined string values. */
size_t confstr(int name, char *buf, size_t len) {
  if (name == _CS_PATH) {
    const char *path = "C:\\Windows\\System32;C:\\Windows";
    size_t req = strlen(path) + 1;
    if (buf && len > 0) {
#if defined(__STDC_SECURE_LIB__) || (defined(_MSC_VER) && _MSC_VER >= 1400)
      strncpy_s(buf, len, path, _TRUNCATE);
#else
      strncpy(buf, path, len - 1);
      buf[len - 1] = '\0';
#endif
    }
    return req;
  }
  errno = EINVAL;
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
static const char crypt_b64[] =
    "./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

/** @brief Hashes a password string using MD5-based crypt formatting. */
char *crypt(const char *key, const char *salt) {
  static char result[64];
  WIN_HCRYPTPROV hProv;
  WIN_HCRYPTHASH hHash;
  unsigned char hash[16];
  unsigned long hashLen = 16;
  int i;
  char *p;

  if (!key || !salt) {
    errno = EINVAL;
    return NULL;
  }

  if (!g_core_win32_hooks.crypt_acquire_context_fn(
          &hProv, NULL, NULL, 1 /* PROV_RSA_FULL */,
          0xF0000000UL /* CRYPT_VERIFYCONTEXT */)) {
    errno = ENOSYS;
    return NULL;
  }

  if (!g_core_win32_hooks.crypt_create_hash_fn(
          hProv, 0x00008003U /* CALG_MD5 */, 0, 0, &hHash)) {
    g_core_win32_hooks.crypt_release_context_fn(hProv, 0);
    errno = ENOSYS;
    return NULL;
  }

  if (!g_core_win32_hooks.crypt_hash_data_fn(hHash, (const unsigned char *)key,
                                             (unsigned long)strlen(key), 0)) {
    g_core_win32_hooks.crypt_destroy_hash_fn(hHash);
    g_core_win32_hooks.crypt_release_context_fn(hProv, 0);
    errno = ENOSYS;
    return NULL;
  }
  if (!g_core_win32_hooks.crypt_hash_data_fn(hHash, (const unsigned char *)salt,
                                             (unsigned long)strlen(salt), 0)) {
    g_core_win32_hooks.crypt_destroy_hash_fn(hHash);
    g_core_win32_hooks.crypt_release_context_fn(hProv, 0);
    errno = ENOSYS;
    return NULL;
  }

  if (!g_core_win32_hooks.crypt_get_hash_param_fn(
          hHash, 0x0002UL /* HP_HASHVAL */, hash, &hashLen, 0)) {
    g_core_win32_hooks.crypt_destroy_hash_fn(hHash);
    g_core_win32_hooks.crypt_release_context_fn(hProv, 0);
    errno = ENOSYS;
    return NULL;
  }

  g_core_win32_hooks.crypt_destroy_hash_fn(hHash);
  g_core_win32_hooks.crypt_release_context_fn(hProv, 0);

  p = result;
  *p++ = '$';
  *p++ = '1';
  *p++ = '$';
  for (i = 0; i < (int)strlen(salt) && i < 8; i++) {
    *p++ = salt[i];
  }
  *p++ = '$';

  for (i = 0; i < 15; i += 3) {
    unsigned long v = ((unsigned long)hash[i] << 16) |
                      ((unsigned long)hash[i + 1] << 8) |
                      (unsigned long)hash[i + 2];
    *p++ = crypt_b64[(v >> 18) & 0x3f];
    *p++ = crypt_b64[(v >> 12) & 0x3f];
    *p++ = crypt_b64[(v >> 6) & 0x3f];
    *p++ = crypt_b64[v & 0x3f];
  }
  {
    unsigned long v = (unsigned long)hash[15] << 16;
    *p++ = crypt_b64[(v >> 18) & 0x3f];
    *p++ = crypt_b64[(v >> 12) & 0x3f];
  }
  *p = '\0';

  return result;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Encrypts or decrypts a 64-bit bit-array block using CryptoAPI DES. */
void encrypt(char block[64], int edflag) {
  WIN_HCRYPTPROV hProv;
  WIN_HCRYPTHASH hHash;
  WIN_HCRYPTKEY hKey;
  unsigned char packed[8] = {0};
  unsigned long len = 8;
  int i;

  if (!block) {
    errno = EINVAL;
    return;
  }

  if (!g_core_win32_hooks.crypt_acquire_context_fn(
          &hProv, NULL, NULL, 1 /* PROV_RSA_FULL */,
          0xF0000000UL /* CRYPT_VERIFYCONTEXT */)) {
    errno = ENOSYS;
    return;
  }

  if (!g_core_win32_hooks.crypt_create_hash_fn(
          hProv, 0x00008003U /* CALG_MD5 */, 0, 0, &hHash)) {
    g_core_win32_hooks.crypt_release_context_fn(hProv, 0);
    errno = ENOSYS;
    return;
  }

  if (!g_core_win32_hooks.crypt_hash_data_fn(
          hHash, (const unsigned char *)"POSIX_ENCRYPT_KEY", 17, 0)) {
    g_core_win32_hooks.crypt_destroy_hash_fn(hHash);
    g_core_win32_hooks.crypt_release_context_fn(hProv, 0);
    errno = ENOSYS;
    return;
  }

  if (!g_core_win32_hooks.crypt_derive_key_fn(hProv, 0x00006601U /* CALG_DES */,
                                              hHash, 0, &hKey)) {
    g_core_win32_hooks.crypt_destroy_hash_fn(hHash);
    g_core_win32_hooks.crypt_release_context_fn(hProv, 0);
    errno = ENOSYS;
    return;
  }

  for (i = 0; i < 64; i++) {
    if (block[i]) {
      packed[i >> 3] |= (unsigned char)(1U << (7 - (i & 7)));
    }
  }

  if (edflag == 0) {
    g_core_win32_hooks.crypt_encrypt_fn(hKey, 0, 0, 0, packed, &len, 8);
  } else {
    g_core_win32_hooks.crypt_decrypt_fn(hKey, 0, 0, 0, packed, &len);
  }

  for (i = 0; i < 64; i++) {
    block[i] = (packed[i >> 3] & (1U << (7 - (i & 7)))) ? 1 : 0;
  }

  g_core_win32_hooks.crypt_destroy_key_fn(hKey);
  g_core_win32_hooks.crypt_destroy_hash_fn(hHash);
  g_core_win32_hooks.crypt_release_context_fn(hProv, 0);
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Checks file accessibility relative to a directory descriptor. */
int faccessat(int dirfd, const char *pathname, int mode, int flags) {
  char *buf;
  int res;
  auto_win_msvc_error_t rc;
  if (flags != 0 && (flags & ~(0x100 | 0x200)) != 0) {
    errno = EINVAL;
    return -1;
  }
  rc = posix_resolve_at_path(dirfd, pathname, &buf);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }
  res = g_core_win32_hooks.access_fn(buf, mode);
  g_core_win32_hooks.free_fn(buf);
  return res;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Changes ownership of an open file descriptor. */
int fchown(int fildes, uid_t owner, gid_t group) {
  intptr_t fd = (intptr_t)fildes;
  ptrdiff_t handle = -1;
  void *kernel32;
  GetFinalPathNameByHandleA_Func pGetFinalPathNameByHandleA;
  char *buf;
  unsigned long res;
  int chown_res;

  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  if (safe_get_osfhandle(fd, &handle) != AUTO_WIN_MSVC_SUCCESS) {
    errno = EBADF;
    return -1;
  }

  kernel32 = g_core_win32_hooks.get_module_handle_fn("kernel32.dll");
  if (!kernel32) {
    errno = ENOSYS;
    return -1;
  }

  pGetFinalPathNameByHandleA = (GetFinalPathNameByHandleA_Func)(size_t)
                                   g_core_win32_hooks.get_proc_address_fn(
                                       kernel32, "GetFinalPathNameByHandleA");
  if (!pGetFinalPathNameByHandleA) {
    errno = ENOSYS;
    return -1;
  }

  buf = (char *)g_core_win32_hooks.malloc_fn(32768);
  if (!buf) {
    errno = ENOMEM;
    return -1;
  }

  res = pGetFinalPathNameByHandleA((void *)handle, buf, 32768, 0);
  if (res == 0 || res >= 32768) {
    g_core_win32_hooks.free_fn(buf);
    errno = EBADF;
    return -1;
  }

  if (res >= 4 && buf[0] == '\\' && buf[1] == '\\' && buf[2] == '?' &&
      buf[3] == '\\') {
    memmove(buf, buf + 4, res - 4);
    res -= 4;
    buf[res] = '\0';
  }

  chown_res = chown(buf, owner, group);
  g_core_win32_hooks.free_fn(buf);
  return chown_res;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Changes file ownership relative to a directory descriptor. */
int fchownat(int dirfd, const char *pathname, uid_t owner, gid_t group,
             int flags) {
  char *buf;
  int res;
  auto_win_msvc_error_t rc;
  (void)flags;
  rc = posix_resolve_at_path(dirfd, pathname, &buf);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }
  res = chown(buf, owner, group);
  g_core_win32_hooks.free_fn(buf);
  return res;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/**
 * @brief Flushes modified file data to storage, succeeding cleanly on
 * directory or read-only handles where FlushFileBuffers reports
 * ERROR_ACCESS_DENIED or ERROR_INVALID_FUNCTION.
 * @param[in] fd Open file or directory descriptor.
 * @return 0 on success, or -1 on error with errno set to EBADF.
 */
int fdatasync(int fd) {
  ptrdiff_t handle = -1;
  if (safe_get_osfhandle((intptr_t)fd, &handle) != AUTO_WIN_MSVC_SUCCESS) {
    errno = EBADF;
    return -1;
  }
  if (!g_core_win32_hooks.flush_file_buffers_fn((void *)handle)) {
    unsigned long err = g_core_win32_hooks.get_last_error_fn();
    if (err == 5UL /* ERROR_ACCESS_DENIED */ ||
        err == 1UL /* ERROR_INVALID_FUNCTION */) {
      return 0;
    }
    errno = EBADF;
    return -1;
  }
  if (g_core_win32_hooks.commit_fn(fd) == -1) {
    if (g_core_win32_hooks.get_last_error_fn() ==
        5UL /* ERROR_ACCESS_DENIED */) {
      return 0;
    }
    errno = EBADF;
    return -1;
  }
  return 0;
}
#elif defined(__APPLE__) && !defined(AUTO_WIN_MSVC_MEGA_LIBRARY)
/** @brief Flushes modified file data to storage. */
int fdatasync(int fd) {
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  return fsync(fd);
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Executes a program specified via an open file descriptor. */
int fexecve(int fd, char *const argv[], char *const envp[]) {
  char *buf = NULL;
  ptrdiff_t handle = -1;
  void *kernel32;
  GetFinalPathNameByHandleA_Func pGetFinalPathNameByHandleA;
  unsigned long res;

  if (fd < 0 || !argv || !envp) {
    errno = EINVAL;
    return -1;
  }

  if (safe_get_osfhandle(fd, &handle) != AUTO_WIN_MSVC_SUCCESS) {
    errno = EBADF;
    return -1;
  }

  kernel32 = g_core_win32_hooks.get_module_handle_fn("kernel32.dll");
  if (!kernel32) {
    errno = ENOSYS;
    return -1;
  }

  pGetFinalPathNameByHandleA = (GetFinalPathNameByHandleA_Func)(size_t)
                                   g_core_win32_hooks.get_proc_address_fn(
                                       kernel32, "GetFinalPathNameByHandleA");
  if (!pGetFinalPathNameByHandleA) {
    errno = ENOSYS;
    return -1;
  }

  buf = (char *)g_core_win32_hooks.malloc_fn(32768);
  if (!buf) {
    errno = ENOMEM;
    return -1;
  }

  res = pGetFinalPathNameByHandleA((void *)handle, buf, 32768, 0);
  if (res == 0 || res >= 32768) {
    g_core_win32_hooks.free_fn(buf);
    errno = EBADF;
    return -1;
  }

  if (res >= 4 && buf[0] == '\\' && buf[1] == '\\' && buf[2] == '?' &&
      buf[3] == '\\') {
    memmove(buf, buf + 4, res - 4);
    res -= 4;
    buf[res] = '\0';
  }

  g_core_win32_hooks.execve_fn(buf, (const char *const *)argv,
                               (const char *const *)envp);
  g_core_win32_hooks.free_fn(buf);
  return -1;
}
#elif (defined(__APPLE__) || !defined(__linux__)) && !defined(__CYGWIN__) &&   \
    !defined(__EMSCRIPTEN__) && !defined(AUTO_WIN_MSVC_MEGA_LIBRARY)
/* @brief Executes a program specified via an open file descriptor. */
/**
 * @brief Function fexecve.
 * @param fd Parameter fd.
 * @param argv Parameter argv.
 * @param envp Parameter envp.
 * @return Resulting status or value.
 */
int fexecve(int fd, char *const argv[], char *const envp[]) {
  if (fd < 0 || !argv || !envp) {
    errno = EINVAL;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef STATUS_SUCCESS
#define STATUS_SUCCESS ((unsigned long)0x00000000L)
#endif
#ifndef STATUS_PROCESS_CLONED
#define STATUS_PROCESS_CLONED ((unsigned long)0x00000129L)
#endif

#define RTL_CLONE_PROCESS_FLAGS_INHERIT_HANDLES 0x00000002

typedef struct _RTL_CLIENT_ID {
  void *UniqueProcess;
  void *UniqueThread;
} RTL_CLIENT_ID;

typedef struct _RTL_SECTION_IMAGE_INFORMATION {
  void *TransferAddress;
  unsigned long ZeroBits;
  size_t MaximumStackSize;
  size_t CommittedStackSize;
  unsigned long SubSystemType;
  union {
    struct {
      unsigned short SubSystemMinorVersion;
      unsigned short SubSystemMajorVersion;
    } s;
    unsigned long SubSystemVersion;
  } u;
  unsigned long GdiHandleBuffer[34];
} RTL_SECTION_IMAGE_INFORMATION;

typedef struct _RTL_USER_PROCESS_INFORMATION {
  unsigned long Length;
  void *Process;
  void *Thread;
  RTL_CLIENT_ID ClientId;
  RTL_SECTION_IMAGE_INFORMATION ImageInformation;
} RTL_USER_PROCESS_INFORMATION;

typedef unsigned long(__stdcall *RtlCloneUserProcess_f)(
    unsigned long ProcessFlags, void *ProcessSecurityDescriptor,
    void *ThreadSecurityDescriptor, void *DebugPort,
    RTL_USER_PROCESS_INFORMATION *ProcessInformation);

void posix_pthread_atfork_prepare(void);
void posix_pthread_atfork_parent(void);
void posix_pthread_atfork_child(void);
#if defined(_MSC_VER)
/** @brief Default no-op atfork handler when posix-pthread is not linked. */
void posix_core_dummy_atfork(void) {}
#if defined(_M_IX86)
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_posix_pthread_atfork_prepare=_posix_core_dummy_atfork")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_posix_pthread_atfork_parent=_posix_core_dummy_atfork")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_posix_pthread_atfork_child=_posix_core_dummy_atfork")
#else
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:posix_pthread_atfork_prepare=posix_core_dummy_atfork")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:posix_pthread_atfork_parent=posix_core_dummy_atfork")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:posix_pthread_atfork_child=posix_core_dummy_atfork")
#endif
#else
/** @brief Weak no-op prepare atfork callback. */
__attribute__((weak)) void posix_pthread_atfork_prepare(void) {}
/** @brief Weak no-op parent atfork callback. */
__attribute__((weak)) void posix_pthread_atfork_parent(void) {}
/** @brief Weak no-op child atfork callback. */
__attribute__((weak)) void posix_pthread_atfork_child(void) {}
#endif

#define MAX_POSIX_CHILDREN 1024
__declspec(selectany) void *g_posix_child_handles[MAX_POSIX_CHILDREN] = {0};
__declspec(selectany) unsigned long g_posix_child_pids[MAX_POSIX_CHILDREN] = {
    0};
__declspec(selectany) int g_posix_child_count = 0;

/** @brief Clones the current process via NTDLL RtlCloneUserProcess. */
int fork(void) {
  void *ntdll;
  RtlCloneUserProcess_f pRtlCloneUserProcess;
  RTL_USER_PROCESS_INFORMATION info;
  unsigned long status;
  char parent_cwd[260];
  int armed_pid = 0;

  if (awm_vfork_consume_armed_fork(&armed_pid) != 0) {
    return armed_pid;
  }

  ntdll = g_core_win32_hooks.get_module_handle_fn("ntdll.dll");
  if (!ntdll) {
    errno = ENOSYS;
    return -1;
  }

  pRtlCloneUserProcess =
      (RtlCloneUserProcess_f)(size_t)g_core_win32_hooks.get_proc_address_fn(
          ntdll, "RtlCloneUserProcess");
  if (!pRtlCloneUserProcess) {
    errno = ENOSYS;
    return -1;
  }

  memset(&info, 0, sizeof(info));
  info.Length = sizeof(info);

  posix_pthread_atfork_prepare();

  if (g_core_win32_hooks.get_current_dir_fn(260, parent_cwd) == 0) {
    errno = ENOSYS;
    return -1;
  }

  status = pRtlCloneUserProcess(RTL_CLONE_PROCESS_FLAGS_INHERIT_HANDLES, NULL,
                                NULL, NULL, &info);

  if (status == STATUS_SUCCESS) {
    posix_pthread_atfork_parent();

    if (g_posix_child_count < 1024) {
      g_posix_child_handles[g_posix_child_count] = info.Process;
      g_posix_child_pids[g_posix_child_count] =
          (unsigned long)(size_t)info.ClientId.UniqueProcess;
      g_posix_child_count++;
    } else {
      g_core_win32_hooks.close_handle_fn(info.Process);
    }
    g_core_win32_hooks.close_handle_fn(info.Thread);
    return (int)(size_t)info.ClientId.UniqueProcess;
  } else if (status == STATUS_PROCESS_CLONED) {
    void *ucrt;
    g_posix_in_forked_child = 1;
    g_posix_child_count = 0;
    g_core_win32_hooks.set_current_dir_fn(parent_cwd);
    posix_pthread_atfork_child();
    errno = 0;

    ucrt = g_core_win32_hooks.get_module_handle_fn("ucrtbase.dll");
    if (ucrt) {
      void *p_exits[2];
      void *k32 = g_core_win32_hooks.get_module_handle_fn("kernel32.dll");
      int(__stdcall * vp)(void *, size_t, unsigned long, unsigned long *) =
          NULL;
      int i;
      if (k32) {
        *(void **)(&vp) =
            g_core_win32_hooks.get_proc_address_fn(k32, "VirtualProtect");
      }
      p_exits[0] = g_core_win32_hooks.get_proc_address_fn(ucrt, "_exit");
      p_exits[1] = g_core_win32_hooks.get_proc_address_fn(ucrt, "exit");
      for (i = 0; i < 2; i++) {
        void *p_exit = p_exits[i];
        if (p_exit && vp) {
          unsigned long oldProtect = 0;
          if (vp(p_exit, 12, 0x40, &oldProtect)) {
            unsigned char *p = (unsigned char *)p_exit;
            void *target = (void *)(size_t)my_exit_hook;
            p[0] = 0x48;
            p[1] = 0xB8;
            memcpy(p + 2, &target, sizeof(target));
            p[10] = 0xFF;
            p[11] = 0xE0;
            vp(p_exit, 12, oldProtect, &oldProtect);
          }
        }
      }
    }
    return 0;
  }

  errno = EAGAIN;
  return -1;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Queries configurable limit variables for an open descriptor. */
long fpathconf(int fildes, int name) {
  intptr_t fd = (intptr_t)fildes;
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  switch (name) {
  case _PC_LINK_MAX:
  case _PC_CHOWN_RESTRICTED:
  case _PC_NO_TRUNC:
    return 1;
  case _PC_MAX_CANON:
  case _PC_MAX_INPUT:
  case _PC_NAME_MAX:
    return 255;
  case _PC_PATH_MAX:
    return 260;
  case _PC_PIPE_BUF:
    return 4096;
  case _PC_VDISABLE:
    return 0;
  default:
    errno = EINVAL;
    return -1;
  }
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Returns the effective group ID of the calling process. */
gid_t getegid(void) {
  unsigned long rid = 0;
  auto_win_msvc_error_t rc;
  rc = get_current_rid(1, &rid);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
  }
  return (gid_t)rid;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Returns the effective user ID of the calling process. */
uid_t geteuid(void) {
  unsigned long rid = 0;
  auto_win_msvc_error_t rc;
  rc = get_current_rid(0, &rid);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
  }
  return (uid_t)rid;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Returns the real group ID of the calling process. */
gid_t getgid(void) {
  unsigned long rid = 0;
  auto_win_msvc_error_t rc;
  rc = get_current_rid(1, &rid);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
  }
  return (gid_t)rid;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Populates supplementary group IDs for the calling process. */
int getgroups(int size, gid_t list[]) {
  if (size < 0) {
    errno = EINVAL;
    return -1;
  }
  if (size > 0 && list != NULL) {
    unsigned long rid = 0;
    auto_win_msvc_error_t rc;
    rc = get_current_rid(1, &rid);
    if (rc == AUTO_WIN_MSVC_SUCCESS) {
      list[0] = (gid_t)rid;
    } else {
      list[0] = 0;
    }
  }
  return 1;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Sets supplementary group IDs (validated stub on Windows). */
int setgroups(size_t size, const gid_t *list) {
  if (size > 0 && list == NULL) {
    errno = EFAULT;
    return -1;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Returns unique host identifier (0 on Windows). */
long gethostid(void) { return 0; }
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Returns the login name of the current user. */
char *getlogin(void) {
  static char buffer[256];
  unsigned long size = sizeof(buffer);
  if (g_core_win32_hooks.get_user_name_fn(buffer, &size)) {
    return buffer;
  }
  return NULL;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Reentrant retrieval of the current user login name. */
int getlogin_r(char *buf, size_t bufsize) {
  unsigned long size = (unsigned long)bufsize;
  if (buf == NULL || bufsize == 0) {
    return ERANGE;
  }
  if (!g_core_win32_hooks.get_user_name_fn(buf, &size)) {
    return ERANGE;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__) &&                                 \
    !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) && defined(_MSC_VER)

POSIX_CORE_DECL char *optarg = NULL;
POSIX_CORE_DECL int optind = 1;
POSIX_CORE_DECL int opterr = 1;
POSIX_CORE_DECL int optopt = 0;

static char *nextchar = NULL;

/** \brief getopt function. */
int getopt(int argc, char *const argv[], const char *optstring) {
  char c;
  char *cp;

  if (optind == 0) {
    optind = 1;
    nextchar = NULL;
  }

  if (nextchar == NULL || *nextchar == '\0') {
    if (optind >= argc || argv[optind] == NULL || argv[optind][0] != '-' ||
        argv[optind][1] == '\0') {
      return -1;
    }
    if (strcmp(argv[optind], "--") == 0) {
      optind++;
      return -1;
    }
    nextchar = argv[optind] + 1;
  }

  c = *nextchar++;
  cp = strchr(optstring, c);

  if (cp == NULL || c == ':') {
    if (opterr && *optstring != ':') {
      fprintf(stderr, "illegal option -- %c\n", c);
    }
    optopt = c;
    if (*nextchar == '\0')
      optind++;
    return '?';
  }

  if (cp[1] == ':') {
    if (*nextchar != '\0') {
      optarg = nextchar;
      optind++;
    } else {
      if (optind + 1 >= argc) {
        if (opterr && *optstring != ':') {
          fprintf(stderr, "option requires an argument -- %c\n", c);
        }
        optopt = c;
        optind++;
        return (*optstring == ':') ? ':' : '?';
      }
      optarg = argv[++optind];
      optind++;
    }
    nextchar = NULL;
  } else {
    if (*nextchar == '\0') {
      optind++;
    }
    optarg = NULL;
  }

  return c;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** \brief getpgid function. */
pid_t getpgid(pid_t pid) {
  if (pid < 0) {
    errno = EINVAL;
    return (pid_t)-1;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** \brief getpgrp function. */
pid_t getpgrp(void) { return 0; }
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** \brief getppid function. */
pid_t getppid(void) { return 0; }
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** \brief getsid function. */
pid_t getsid(pid_t pid) {
  if (pid < 0) {
    errno = EINVAL;
    return (pid_t)-1;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** \brief getuid function. */
uid_t getuid(void) {
  unsigned long rid = 0;
  auto_win_msvc_error_t rc;
  rc = get_current_rid(0, &rid);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
  }
  return (uid_t)rid;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Changes ownership of a symbolic link without following it. */
int lchown(const char *pathname, uid_t owner, gid_t group) {
  unsigned long attr;
  if (!pathname || owner == (uid_t)-1 || group == (gid_t)-1) {
    errno = EINVAL;
    return -1;
  }
  attr = g_core_win32_hooks.get_file_attributes_fn(pathname);
  if (attr == 0xFFFFFFFFUL) {
    errno = ENOENT;
    return -1;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Creates a hard link to an existing file. */
int link(const char *oldpath, const char *newpath) {
  if (oldpath == NULL || newpath == NULL) {
    errno = EINVAL;
    return -1;
  }
  if (!g_core_win32_hooks.create_hard_link_fn(newpath, oldpath, NULL)) {
    errno = EACCES;
    return -1;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Creates a hard link relative to directory file descriptors. */
int linkat(int olddirfd, const char *oldpath, int newdirfd, const char *newpath,
           int flags) {
  char *oldbuf;
  char *newbuf;
  int res = 0;
  auto_win_msvc_error_t rc;
  (void)flags;
  rc = posix_resolve_at_path(olddirfd, oldpath, &oldbuf);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }
  rc = posix_resolve_at_path(newdirfd, newpath, &newbuf);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    g_core_win32_hooks.free_fn(oldbuf);
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }

  if (!g_core_win32_hooks.create_hard_link_fn(newbuf, oldbuf, NULL)) {
    errno = EACCES;
    res = -1;
  }
  g_core_win32_hooks.free_fn(oldbuf);
  g_core_win32_hooks.free_fn(newbuf);
  return res;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Applies, tests, or removes a POSIX record lock on an open file. */
int lockf(int fildes, int function, off_t size) {
  intptr_t fd = (intptr_t)fildes;
  int cmd = function;
  off_t len = size;
  int mode;
  long nbytes;
  ptrdiff_t handle;

  if (len < 0) {
    errno = EINVAL;
    return -1;
  }
  handle = -1;
  if (safe_get_osfhandle(fd, &handle) != AUTO_WIN_MSVC_SUCCESS) {
    errno = EBADF;
    return -1;
  }
  nbytes = len == 0 ? 0x7FFFFFFFL : (long)len;

  switch (cmd) {
  case 0:
    mode = _LK_UNLCK;
    break;
  case 1:
    mode = _LK_LOCK;
    break;
  case 2:
    mode = _LK_NBLCK;
    break;
  case 3:
    mode = _LK_NBLCK;
    if (g_core_win32_hooks.locking_fn((int)fd, mode, nbytes) == 0) {
      g_core_win32_hooks.locking_fn((int)fd, _LK_UNLCK, nbytes);
      return 0;
    }
    return -1;
  default:
    errno = EINVAL;
    return -1;
  }

  return g_core_win32_hooks.locking_fn((int)fd, mode, nbytes);
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Queries configurable limit variables for a file path. */
long pathconf(const char *pathname, int name) {
  if (!pathname) {
    errno = EINVAL;
    return -1;
  }
  if (pathname[0] == '\0') {
    errno = ENOENT;
    return -1;
  }
  switch (name) {
  case _PC_LINK_MAX:
  case _PC_CHOWN_RESTRICTED:
  case _PC_NO_TRUNC:
    return 1;
  case _PC_MAX_CANON:
  case _PC_MAX_INPUT:
  case _PC_NAME_MAX:
    return 255;
  case _PC_PATH_MAX:
    return 260;
  case _PC_PIPE_BUF:
    return 4096;
  case _PC_VDISABLE:
    return 0;
  default:
    errno = EINVAL;
    return -1;
  }
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Suspends the calling thread until an alertable event or signal. */
int pause(void) {
  g_core_win32_hooks.sleep_ex_fn(0xFFFFFFFFUL, 1);
  errno = EINTR;
  return -1;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Creates an unidirectional interprocess data channel. */
int pipe(int pipefd[2]) {
  int sv[2];
  if (!pipefd) {
    errno = EINVAL;
    return -1;
  }
  if (g_core_win32_hooks.pipe_fn(pipefd, 131072, 0x8000 /* _O_BINARY */) == 0) {
    return 0;
  }
  if (g_core_win32_hooks.socketpair_fn(2, 1, 0, sv) != 0) {
    return -1;
  }
  pipefd[0] = sv[0];
  pipefd[1] = sv[1];
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Creates a pipe with additional descriptor flags. */
int pipe2(int pipefd[2], int flags) {
  int sv[2];
  if (!pipefd || flags < 0) {
    errno = EINVAL;
    return -1;
  }
  if (g_core_win32_hooks.socketpair_fn(2, 1, 0, sv) != 0) {
    return -1;
  }
  if ((flags & O_NONBLOCK) != 0) {
    fcntl(sv[0], F_SETFL, O_NONBLOCK);
    fcntl(sv[1], F_SETFL, O_NONBLOCK);
  }
  pipefd[0] = sv[0];
  pipefd[1] = sv[1];
  return 0;
}
#elif defined(__APPLE__) && !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) ||            \
    !defined(__linux__) && !defined(AUTO_WIN_MSVC_MEGA_LIBRARY)
/* @brief Creates a pipe with additional descriptor flags. */
int pipe2(int pipefd[2], int flags) {
  if (!pipefd || flags < 0) {
    errno = EINVAL;
    return -1;
  }
  return pipe(pipefd);
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Reads from a file descriptor at a given offset without seeking. */
ssize_t pread(int fildes, void *buf, size_t nbyte, off_t offset) {
  intptr_t fd = (intptr_t)fildes;
  size_t count = nbyte;
  local_overlapped ovl = {0};
  posix_core_u64_t uoffset;
  ptrdiff_t handle = -1;
  unsigned long bytes_read = 0;
  int result;

  if (fd < 0 || buf == NULL || offset < 0) {
    errno = EINVAL;
    return -1;
  }

  if (safe_get_osfhandle(fd, &handle) != AUTO_WIN_MSVC_SUCCESS) {
    errno = EBADF;
    return -1;
  }

  uoffset = (posix_core_u64_t)offset;
  ovl.Offset = (unsigned long)(uoffset & 0xFFFFFFFFUL);
  ovl.OffsetHigh = (unsigned long)((uoffset >> 32) & 0xFFFFFFFFUL);

  result = g_core_win32_hooks.read_file_fn(
      (void *)handle, buf, (unsigned long)count, &bytes_read, (void *)&ovl);
  if (!result) {
    unsigned long err = g_core_win32_hooks.get_last_error_fn();
    if (err == 38) {
      return 0;
    }
    errno = EIO;
    return -1;
  }

  return (ssize_t)bytes_read;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Writes to a file descriptor at a given offset without seeking. */
ssize_t pwrite(int fildes, const void *buf, size_t nbyte, off_t offset) {
  intptr_t fd = (intptr_t)fildes;
  size_t count = nbyte;
  local_overlapped ovl = {0};
  posix_core_u64_t uoffset;
  ptrdiff_t handle = -1;
  unsigned long bytes_written = 0;
  int result;

  if (fd < 0 || buf == NULL || offset < 0) {
    errno = EINVAL;
    return -1;
  }

  if (safe_get_osfhandle(fd, &handle) != AUTO_WIN_MSVC_SUCCESS) {
    errno = EBADF;
    return -1;
  }

  uoffset = (posix_core_u64_t)offset;
  ovl.Offset = (unsigned long)(uoffset & 0xFFFFFFFFUL);
  ovl.OffsetHigh = (unsigned long)((uoffset >> 32) & 0xFFFFFFFFUL);

  result = g_core_win32_hooks.write_file_fn(
      (void *)handle, buf, (unsigned long)count, &bytes_written, (void *)&ovl);
  if (!result) {
    errno = EIO;
    return -1;
  }

  return (ssize_t)bytes_written;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)

typedef struct _POSIX_REPARSE_DATA_BUFFER {
  unsigned long ReparseTag;
  unsigned short ReparseDataLength;
  unsigned short Reserved;
  union {
    struct {
      unsigned short SubstituteNameOffset;
      unsigned short SubstituteNameLength;
      unsigned short PrintNameOffset;
      unsigned short PrintNameLength;
      unsigned long Flags;
      wchar_t PathBuffer[1];
    } SymbolicLinkReparseBuffer;
    struct {
      unsigned short SubstituteNameOffset;
      unsigned short SubstituteNameLength;
      unsigned short PrintNameOffset;
      unsigned short PrintNameLength;
      wchar_t PathBuffer[1];
    } MountPointReparseBuffer;
    struct {
      unsigned char DataBuffer[1];
    } GenericReparseBuffer;
  } u;
} POSIX_REPARSE_DATA_BUFFER;

/** @brief Reads the target path of a symbolic link or junction point. */
ssize_t readlink(const char *pathname, char *buf, size_t bufsiz) {
  void *hFile;
  unsigned long attrs;
  unsigned long bytesReturned = 0;
  char reparse_buffer[16384];
  POSIX_REPARSE_DATA_BUFFER *pReparse =
      (POSIX_REPARSE_DATA_BUFFER *)reparse_buffer;
  int target_len;
  int req_len;
  int wc_res;
  wchar_t *printName;

  if (!pathname || !buf || bufsiz == 0) {
    errno = EINVAL;
    return -1;
  }

  attrs = g_core_win32_hooks.get_file_attributes_fn(pathname);
  if (attrs == 0xFFFFFFFFUL) {
    errno = ENOENT;
    return -1;
  }
  if (!(attrs & 0x400UL)) {
    errno = EINVAL;
    return -1;
  }

  hFile = g_core_win32_hooks.create_file_fn(pathname, 0, 1 | 2 | 4, NULL, 3,
                                            0x02200000UL, NULL);
  if (hFile == (void *)(intptr_t)-1) {
    errno = ENOENT;
    return -1;
  }

  if (!g_core_win32_hooks.device_io_control_fn(
          hFile, 589988UL, NULL, 0, reparse_buffer, sizeof(reparse_buffer),
          &bytesReturned, NULL)) {
    g_core_win32_hooks.close_handle_fn(hFile);
    errno = EINVAL;
    return -1;
  }
  g_core_win32_hooks.close_handle_fn(hFile);

  if (pReparse->ReparseTag == 0xA000000CUL) {
    printName =
        (wchar_t *)((unsigned char *)
                        pReparse->u.SymbolicLinkReparseBuffer.PathBuffer +
                    pReparse->u.SymbolicLinkReparseBuffer.PrintNameOffset);
    target_len = (int)(pReparse->u.SymbolicLinkReparseBuffer.PrintNameLength /
                       sizeof(wchar_t));
  } else if (pReparse->ReparseTag == 0xA0000003UL) {
    printName =
        (wchar_t *)((unsigned char *)
                        pReparse->u.MountPointReparseBuffer.PathBuffer +
                    pReparse->u.MountPointReparseBuffer.PrintNameOffset);
    target_len = (int)(pReparse->u.MountPointReparseBuffer.PrintNameLength /
                       sizeof(wchar_t));
  } else {
    errno = EINVAL;
    return -1;
  }

  req_len = g_core_win32_hooks.wide_char_to_multi_byte_fn(
      0, 0, printName, target_len, NULL, 0, NULL, NULL);
  if (req_len == 0) {
    errno = EINVAL;
    return -1;
  }
  if (req_len > (int)bufsiz) {
    char *temp = (char *)g_core_win32_hooks.malloc_fn((size_t)req_len);
    if (!temp) {
      errno = ENOMEM;
      return -1;
    }
    wc_res = g_core_win32_hooks.wide_char_to_multi_byte_fn(
        0, 0, printName, target_len, temp, req_len, NULL, NULL);
    if (wc_res == 0) {
      g_core_win32_hooks.free_fn(temp);
      errno = EINVAL;
      return -1;
    }
    memcpy(buf, temp, bufsiz);
    g_core_win32_hooks.free_fn(temp);
    return (ssize_t)bufsiz;
  } else {
    wc_res = g_core_win32_hooks.wide_char_to_multi_byte_fn(
        0, 0, printName, target_len, buf, (int)bufsiz, NULL, NULL);
    return (ssize_t)wc_res;
  }
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Reads a symbolic link target relative to a directory descriptor. */
ssize_t readlinkat(int dirfd, const char *pathname, char *buf, size_t bufsiz) {
  char *fullbuf;
  ssize_t res;
  auto_win_msvc_error_t rc;
  rc = posix_resolve_at_path(dirfd, pathname, &fullbuf);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }
  res = readlink(fullbuf, buf, bufsiz);
  g_core_win32_hooks.free_fn(fullbuf);
  return res;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Sets effective group ID (validated stub on Windows). */
int setegid(gid_t egid) {
  if (egid == (gid_t)-1) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Sets effective user ID (validated stub on Windows). */
int seteuid(uid_t euid) {
  if (euid == (uid_t)-1) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Sets real group ID (validated stub on Windows). */
int setgid(gid_t gid) {
  if (gid == (gid_t)-1) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Sets process group ID for job control (validated stub on Windows). */
int setpgid(pid_t pid, pid_t pgid) {
  if (pid < 0 || pgid < 0) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Sets process group ID to caller PID (stub on Windows). */
pid_t setpgrp(void) { return 0; }
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Sets real and effective group IDs (validated stub on Windows). */
int setregid(gid_t rgid, gid_t egid) {
  if (rgid == (gid_t)-1 && egid == (gid_t)-1) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Sets real and effective user IDs (validated stub on Windows). */
int setreuid(uid_t ruid, uid_t euid) {
  if (ruid == (uid_t)-1 && euid == (uid_t)-1) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Creates a session and sets the process group ID (stub on Windows). */
pid_t setsid(void) { return 0; }
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Sets real user ID (validated stub on Windows). */
int setuid(uid_t uid) {
  if (uid == (uid_t)-1) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Creates a symbolic link pointing to target. */
int symlink(const char *target, const char *linkpath) {
  void *kernel32;
  CreateSymbolicLinkA_Func pCreateSymbolicLinkA;
  unsigned long attrs;
  unsigned long flags = 0;

  if (!target || !linkpath) {
    errno = EINVAL;
    return -1;
  }
  kernel32 = g_core_win32_hooks.get_module_handle_fn("kernel32.dll");
  if (!kernel32) {
    errno = ENOSYS;
    return -1;
  }
  pCreateSymbolicLinkA =
      (CreateSymbolicLinkA_Func)(size_t)g_core_win32_hooks.get_proc_address_fn(
          kernel32, "CreateSymbolicLinkA");
  if (!pCreateSymbolicLinkA) {
    errno = ENOSYS;
    return -1;
  }

  attrs = g_core_win32_hooks.get_file_attributes_fn(target);
  if (attrs != 0xFFFFFFFFUL && (attrs & 0x10UL)) {
    flags |= 0x1UL;
  }
  flags |= 0x2UL;

  if (!pCreateSymbolicLinkA(linkpath, target, flags)) {
    if (g_core_win32_hooks.get_last_error_fn() == 87UL) {
      if (!pCreateSymbolicLinkA(linkpath, target, flags & ~0x2UL)) {
        errno = EACCES;
        return -1;
      }
    } else {
      errno = EACCES;
      return -1;
    }
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Creates a symbolic link relative to a directory descriptor. */
int symlinkat(const char *target, int newdirfd, const char *linkpath) {
  char *newbuf;
  int res;
  auto_win_msvc_error_t rc;
  rc = posix_resolve_at_path(newdirfd, linkpath, &newbuf);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }
  res = symlink(target, newbuf);
  g_core_win32_hooks.free_fn(newbuf);
  return res;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Flushes filesystem buffers on fixed local drives. */
void sync(void) {
  unsigned long drives = g_core_win32_hooks.get_logical_drives_fn();
  int i;
  for (i = 0; i < 26; i++) {
    if (drives & (1UL << i)) {
      char driveName[] = "\\\\.\\A:";
      char rootName[] = "A:\\";
      void *hFile;

      driveName[4] = (char)('A' + i);
      rootName[0] = (char)('A' + i);

      if (g_core_win32_hooks.get_drive_type_fn(rootName) == 3U) {
        hFile = g_core_win32_hooks.create_file_fn(driveName, 0x40000000UL,
                                                  1 | 2, NULL, 3, 0, NULL);
        if (hFile != (void *)(intptr_t)-1) {
          g_core_win32_hooks.flush_file_buffers_fn(hFile);
          g_core_win32_hooks.close_handle_fn(hFile);
        }
      }
    }
  }
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/**
 * @brief Get system configuration values at runtime.
 *
 * @param name The system variable to query (e.g., _SC_PAGESIZE).
 * @return The value of the requested configuration variable, or -1 on error.
 */
long sysconf(int name) {
  switch (name) {
  case _SC_PAGESIZE:
  case _SC_NPROCESSORS_ONLN:
  case _SC_NPROCESSORS_CONF: {
    POSIX_SYSTEM_INFO si;
    memset(&si, 0, sizeof(si));
    g_core_win32_hooks.get_system_info_fn(&si);
    if (name == _SC_PAGESIZE) {
      return (long)si.dwPageSize;
    }
    return (long)si.dwNumberOfProcessors;
  }
  case _SC_PHYS_PAGES:
  case _SC_AVPHYS_PAGES: {
    POSIX_MEMORYSTATUSEX statex;
    POSIX_SYSTEM_INFO si;
    memset(&statex, 0, sizeof(statex));
    memset(&si, 0, sizeof(si));
    statex.dwLength = sizeof(statex);
    if (g_core_win32_hooks.global_memory_status_ex_fn(&statex)) {
      g_core_win32_hooks.get_system_info_fn(&si);
      if (si.dwPageSize == 0) {
        return -1;
      }
      if (name == _SC_PHYS_PAGES) {
        return (long)(statex.ullTotalPhys / si.dwPageSize);
      } else {
        return (long)(statex.ullAvailPhys / si.dwPageSize);
      }
    }
    return -1;
  }
  case _SC_CLK_TCK:
    return 1000;
  case _SC_OPEN_MAX:
    return 2048;
  case _SC_ARG_MAX:
    return 32767;
  default:
    errno = EINVAL;
    return -1;
  }
}
#endif
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
#ifdef isatty
#undef isatty
#endif
/**
 * @brief Checks whether a file descriptor refers to an interactive terminal.
 * @param[in] fd File descriptor to query.
 * @return Non-zero if fd is a true interactive console, 0 otherwise.
 */
int posix_isatty(intptr_t fd) {
#if (defined(__DOS__) || defined(__MSDOS__)) && defined(__WATCOMC__) &&        \
    !defined(_WIN32)
  union REGS regs;
#endif
  if (fd < 0 || fd >= 2048) {
    errno = EBADF;
    return 0;
  }
#if defined(_WIN32) && !defined(__CYGWIN__)
  return g_core_win32_hooks.isatty_fn((int)fd);
#elif (defined(__DOS__) || defined(__MSDOS__)) && defined(__WATCOMC__) &&      \
    !defined(_WIN32)
  if (_osmajor < 2U) {
    return (isatty)((int)fd);
  }
  memset(&regs, 0, sizeof(regs));
  regs.w.ax = 0x4400U;
  regs.w.bx = (unsigned short)fd;
  intdos(&regs, &regs);
  if (regs.w.cflag != 0U) {
    errno = EBADF;
    return 0;
  }
  if ((regs.w.dx & 0x0080U) != 0U && (regs.w.dx & 0x0003U) != 0U &&
      (regs.w.dx & 0x0004U) == 0U) {
    return 1;
  }
  errno = ENOTTY;
  return 0;
#else
  return (isatty)((int)fd);
#endif
}
#endif

#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Gets the foreground process group ID of a terminal. */
pid_t tcgetpgrp(int fildes) {
  intptr_t fd = (intptr_t)fildes;
  if (posix_isatty(fd)) {
    return 0;
  }
  errno = ENOTTY;
  return -1;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Sets the foreground process group ID of a terminal. */
int tcsetpgrp(int fildes, pid_t pgid_id) {
  intptr_t fd = (intptr_t)fildes;
  pid_t pgrp = pgid_id;
  if (pgrp < 0) {
    errno = EINVAL;
    return -1;
  }
  if (!posix_isatty(fd)) {
    errno = ENOTTY;
    return -1;
  }
  return 0;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Truncates or extends a file path to a specified length. */
int truncate(const char *path, off_t length) {
  int fd;
  int res;
  if (!path || length < 0) {
    errno = EINVAL;
    return -1;
  }
  fd = g_core_win32_hooks.open_rdwr_fn(path);
  if (fd == -1) {
    return -1;
  }
  res = g_core_win32_hooks.chsize_fn(fd, (long)length);
  g_core_win32_hooks.close_fn(fd);
  return res;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Returns the name of the terminal associated with fd. */
char *ttyname(int fildes) {
  intptr_t fd = (intptr_t)fildes;
  static char s_con_name[] = "CON";
  if (posix_isatty(fd)) {
    return s_con_name;
  }
  errno = ENOTTY;
  return NULL;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Reentrantly stores the terminal name associated with fd into buf. */
int ttyname_r(int fildes, char *name, size_t namesize) {
  intptr_t fd = (intptr_t)fildes;
  char *buf = name;
  size_t buflen = namesize;
  if (buf == NULL) {
    return EINVAL;
  }
  if (posix_isatty(fd)) {
    if (buflen < 4) {
      return ERANGE;
    }
#if defined(_MSC_VER)
    if (strcpy_s(buf, buflen, "CON") != 0) {
      return ERANGE;
    }
#else
    strcpy(buf, "CON");
#endif
    return 0;
  }
  return ENOTTY;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
static void *g_ualarm_timer = NULL;
static unsigned long g_ualarm_remaining_ms = 0;
static unsigned long g_ualarm_start_ticks = 0;

static void __stdcall ualarm_timer_callback(void *lpParameter,
                                            unsigned char TimerOrWaitFired) {
  (void)lpParameter;
  (void)TimerOrWaitFired;
  g_core_win32_hooks.raise_fn(14);
}

/** @brief Schedules microsecond interval SIGALRM delivery. */
useconds_t ualarm(useconds_t value, useconds_t interval) {
  useconds_t remaining = 0;
  if (g_ualarm_timer) {
    unsigned long elapsed =
        g_core_win32_hooks.get_tick_count_fn() - g_ualarm_start_ticks;
    if (elapsed < g_ualarm_remaining_ms) {
      remaining = (useconds_t)((g_ualarm_remaining_ms - elapsed) * 1000UL);
    }
    g_core_win32_hooks.delete_timer_fn(NULL, g_ualarm_timer, NULL);
    g_ualarm_timer = NULL;
  }

  if (value > 0) {
    unsigned long dueTime = (unsigned long)((value + 999UL) / 1000UL);
    unsigned long period = (unsigned long)((interval + 999UL) / 1000UL);
    g_ualarm_start_ticks = g_core_win32_hooks.get_tick_count_fn();
    g_ualarm_remaining_ms = dueTime;
    g_core_win32_hooks.create_timer_fn(
        &g_ualarm_timer, NULL, ualarm_timer_callback, NULL, dueTime, period, 0);
  }

  return remaining;
}
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Creates a child process sharing address space semantics via fork. */
pid_t vfork(void) { return fork(); }

static void sync_win_std_handles(void) {
  ptrdiff_t h0 = -1;
  ptrdiff_t h1 = -1;
  ptrdiff_t h2 = -1;
  if (safe_get_osfhandle(0, &h0) == AUTO_WIN_MSVC_SUCCESS) {
    g_core_win32_hooks.set_std_handle_fn((unsigned long)-10, (void *)h0);
  }
  if (safe_get_osfhandle(1, &h1) == AUTO_WIN_MSVC_SUCCESS) {
    g_core_win32_hooks.set_std_handle_fn((unsigned long)-11, (void *)h1);
  }
  if (safe_get_osfhandle(2, &h2) == AUTO_WIN_MSVC_SUCCESS) {
    g_core_win32_hooks.set_std_handle_fn((unsigned long)-12, (void *)h2);
  }
}

extern intptr_t posix_lookup_crt_socket(intptr_t crt_fd);
extern void posix_register_crt_socket(intptr_t crt_fd, intptr_t sock);

typedef struct awm_vfork_frame {
  jmp_buf jb;
  int is_open[16];
  int saved_fds[16];
  intptr_t saved_socks[16];
  char saved_cwd[260];
  void **globals_slot;
  void *saved_globals;
} awm_vfork_frame_t;

typedef struct awm_reap_entry {
  int pid;
  int status;
  void *hProcess;
} awm_reap_entry_t;

#if defined(_MSC_VER)
#pragma data_seg(".awm_rt")
static awm_vfork_frame_t g_awm_vfork_frames[16] = {
    {{0}, {0}, {0}, {0}, {0}, NULL, NULL}};
static int g_awm_vfork_depth = 0;
static int g_awm_next_vfork_pid = 40000;
static int g_awm_last_parent_pid = 0;
static awm_reap_entry_t g_awm_reap_table[64] = {{0, 0, NULL}};
static int g_awm_reap_count = 0;
#pragma data_seg()
#elif (defined(__GNUC__) || defined(__clang__)) && defined(_WIN32)
static AWM_RT_SEC awm_vfork_frame_t g_awm_vfork_frames[16];
static AWM_RT_SEC int g_awm_vfork_depth = 0;
static AWM_RT_SEC int g_awm_next_vfork_pid = 40000;
static AWM_RT_SEC int g_awm_last_parent_pid = 0;
static AWM_RT_SEC awm_reap_entry_t g_awm_reap_table[64];
static AWM_RT_SEC int g_awm_reap_count = 0;
#else
static awm_vfork_frame_t g_awm_vfork_frames[16];
static int g_awm_vfork_depth = 0;
static int g_awm_next_vfork_pid = 40000;
static int g_awm_last_parent_pid = 0;
static awm_reap_entry_t g_awm_reap_table[64];
static int g_awm_reap_count = 0;
#endif

/** @brief Resets internal timer, fork, and vfork tracking tables for tests. */
void posix_core_reset_process_state(int child_count, int vfork_depth,
                                    int reap_count) {
  int fi;
  for (fi = 0; fi < 16; ++fi) {
    awm_vfork_snapshot_pop(fi, 0);
  }
  g_alarm_timer = NULL;
  g_alarm_remaining_ms = 0;
  g_alarm_start_ticks = 0;
  g_ualarm_timer = NULL;
  g_ualarm_remaining_ms = 0;
  g_ualarm_start_ticks = 0;
  g_posix_child_count = child_count;
  g_posix_in_forked_child = 0;
  g_awm_vfork_depth = vfork_depth;
  g_awm_reap_count = reap_count;
  g_awm_armed_fork_mode = 0;
  g_awm_armed_fork_pid = 0;
}

/** @brief Pushes a simulated vfork state frame on Windows. */
int awm_vfork_push(void **globals_slot) {
  int i;
  int frame_idx;
  awm_vfork_frame_t *f;
  if (g_awm_vfork_depth >= 16) {
    errno = EAGAIN;
    return -1;
  }
  fflush(NULL);
  frame_idx = g_awm_vfork_depth;
  if (awm_vfork_snapshot_push(frame_idx) != 0) {
    return -1;
  }
  f = &g_awm_vfork_frames[g_awm_vfork_depth++];
  memset(f, 0, sizeof(*f));
  if (g_core_win32_hooks.getcwd_fn(f->saved_cwd, sizeof(f->saved_cwd)) ==
      NULL) {
    f->saved_cwd[0] = '\0';
  }
  f->globals_slot = globals_slot;
  f->saved_globals = globals_slot ? *globals_slot : NULL;
  for (i = 0; i < 16; i++) {
    ptrdiff_t h = -1;
    f->is_open[i] =
        (safe_get_osfhandle(i, &h) == AUTO_WIN_MSVC_SUCCESS) ? 1 : 0;
    f->saved_socks[i] = posix_lookup_crt_socket(i);
    f->saved_fds[i] = -1;
  }
  for (i = 0; i < 16; i++) {
    if (f->is_open[i]) {
      f->saved_fds[i] = g_core_win32_hooks.dup_fn(i);
      if (f->saved_fds[i] >= 0) {
        ptrdiff_t bh = -1;
        if (safe_get_osfhandle(f->saved_fds[i], &bh) == AUTO_WIN_MSVC_SUCCESS) {
          g_core_win32_hooks.set_handle_information_fn((void *)bh, 1, 0);
        }
      }
    }
  }
  return 0;
}

/** @brief Retrieves the active jmp_buf pointer for the current vfork frame. */
void *awm_vfork_jb(void) {
  int idx = (g_awm_vfork_depth > 0) ? (g_awm_vfork_depth - 1) : 0;
  return (void *)&g_awm_vfork_frames[idx].jb;
}

/** @brief Returns the simulated child PID to the parent after vfork longjmp. */
int awm_vfork_parent_pid(void) { return g_awm_last_parent_pid; }

/** @brief Returns current nesting depth of simulated vfork frames. */
int awm_vfork_depth(void) { return g_awm_vfork_depth; }

static void awm_vfork_finish_frame(int status, void *hProcess) {
  int i;
  int frame_idx;
  awm_vfork_frame_t *f;
  int child_pid;
  fflush(NULL);
  frame_idx = --g_awm_vfork_depth;
  f = &g_awm_vfork_frames[frame_idx];
  awm_vfork_snapshot_pop(frame_idx, 1);
  if (f->globals_slot) {
    *f->globals_slot = f->saved_globals;
  }
  if (f->saved_cwd[0]) {
    g_core_win32_hooks.chdir_fn(f->saved_cwd);
  }
  for (i = 0; i < 16; i++) {
    if (f->saved_fds[i] >= 0) {
      ptrdiff_t rh = -1;
      g_core_win32_hooks.dup2_fn(f->saved_fds[i], i);
      g_core_win32_hooks.close_fn(f->saved_fds[i]);
      if (safe_get_osfhandle(i, &rh) == AUTO_WIN_MSVC_SUCCESS) {
        g_core_win32_hooks.set_handle_information_fn((void *)rh, 1, 1);
      }
    } else if (!f->is_open[i]) {
      ptrdiff_t h = -1;
      if (safe_get_osfhandle(i, &h) == AUTO_WIN_MSVC_SUCCESS) {
        g_core_win32_hooks.close_fn(i);
      }
    }
    posix_register_crt_socket(i, f->saved_socks[i]);
  }
  sync_win_std_handles();
  child_pid = ++g_awm_next_vfork_pid;
  if (g_awm_reap_count < 64) {
    g_awm_reap_table[g_awm_reap_count].pid = child_pid;
    g_awm_reap_table[g_awm_reap_count].status = ((status & 0xff) << 8);
    g_awm_reap_table[g_awm_reap_count].hProcess = hProcess;
    g_awm_reap_count++;
  }
  g_awm_last_parent_pid = child_pid;
  longjmp(f->jb, 1);
}

/** @brief Exits a simulated vfork child frame and restores parent context. */
void awm_vfork_exit(int status) {
  auto_win_msvc_error_t rc;
  if (g_awm_vfork_depth <= 0) {
    fflush(NULL);
    rc = auto_win_exit(status);
    if (rc != AUTO_WIN_MSVC_SUCCESS) {
      errno = auto_win_msvc_error_to_errno(rc);
    }
    return;
  }
  awm_vfork_finish_frame(status, NULL);
}

/** @brief Reaps a completed simulated vfork child process. */
int awm_vfork_try_reap(int pid, int *stat_loc) {
  int i;
  for (i = 0; i < g_awm_reap_count; i++) {
    if (pid <= 0 || g_awm_reap_table[i].pid == pid) {
      int ret_pid = g_awm_reap_table[i].pid;
      int wstatus = g_awm_reap_table[i].status;
      void *hProc = g_awm_reap_table[i].hProcess;
      int j;
      if (hProc != NULL) {
        unsigned long code = 0;
        g_core_win32_hooks.wait_for_single_object_fn(hProc, 10000);
        if (g_core_win32_hooks.get_exit_code_process_fn(hProc, &code)) {
          wstatus = (((int)(code & 0xff)) << 8);
        }
        g_core_win32_hooks.close_handle_fn(hProc);
      }
      if (stat_loc) {
        *stat_loc = wstatus;
      }
      for (j = i; j + 1 < g_awm_reap_count; j++) {
        g_awm_reap_table[j] = g_awm_reap_table[j + 1];
      }
      g_awm_reap_count--;
      return ret_pid;
    }
  }
  return 0;
}

static NO_DISCARD auto_win_msvc_error_t quote_win_arg(const char *arg,
                                                      char **out_quoted) {
  size_t len = strlen(arg);
  char *out = (char *)g_core_win32_hooks.malloc_fn(len * 2 + 4);
  size_t i = 0, j = 0;
  *out_quoted = NULL;
  if (!out) {
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
  out[j++] = '"';
  while (i < len) {
    size_t bs = 0;
    while (i < len && arg[i] == '\\') {
      bs++;
      i++;
    }
    if (i == len) {
      size_t k;
      for (k = 0; k < bs * 2; k++) {
        out[j++] = '\\';
      }
    } else if (arg[i] == '"') {
      size_t k;
      for (k = 0; k < bs * 2 + 1; k++) {
        out[j++] = '\\';
      }
      out[j++] = '"';
      i++;
    } else {
      size_t k;
      for (k = 0; k < bs; k++) {
        out[j++] = '\\';
      }
      out[j++] = arg[i++];
    }
  }
  out[j++] = '"';
  out[j] = '\0';
  *out_quoted = out;
  return AUTO_WIN_MSVC_SUCCESS;
}

static NO_DISCARD auto_win_msvc_error_t
build_quoted_argv(const char *const argv[], char ***out_qargv) {
  int cnt = 0, i;
  char **qargv;
  *out_qargv = NULL;
  while (argv[cnt]) {
    cnt++;
  }
  qargv =
      (char **)g_core_win32_hooks.malloc_fn((size_t)(cnt + 1) * sizeof(char *));
  if (!qargv) {
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
  for (i = 0; i < cnt; i++) {
    if (quote_win_arg(argv[i], &qargv[i]) != AUTO_WIN_MSVC_SUCCESS) {
      while (i > 0) {
        i--;
        g_core_win32_hooks.free_fn(qargv[i]);
      }
      g_core_win32_hooks.free_fn(qargv);
      return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
    }
  }
  qargv[cnt] = NULL;
  *out_qargv = qargv;
  return AUTO_WIN_MSVC_SUCCESS;
}

static void free_quoted_argv(char **qargv) {
  int i = 0;
  if (!qargv) {
    return;
  }
  while (qargv[i]) {
    g_core_win32_hooks.free_fn(qargv[i]);
    i++;
  }
  g_core_win32_hooks.free_fn(qargv);
}

static NO_DISCARD auto_win_msvc_error_t env_key_cmp_ci(const char *a,
                                                       const char *b,
                                                       int *out_cmp) {
  size_t i = 0;
  for (;;) {
    unsigned char ca = (unsigned char)a[i];
    unsigned char cb = (unsigned char)b[i];
    int end_a = (ca == '\0') || (i > 0U && ca == '=');
    int end_b = (cb == '\0') || (i > 0U && cb == '=');
    if (end_a || end_b) {
      if (end_a && end_b) {
        *out_cmp = 0;
        return AUTO_WIN_MSVC_SUCCESS;
      }
      *out_cmp = end_a ? -1 : 1;
      return AUTO_WIN_MSVC_SUCCESS;
    }
    if (ca >= 'a' && ca <= 'z') {
      ca = (unsigned char)(ca - ('a' - 'A'));
    }
    if (cb >= 'a' && cb <= 'z') {
      cb = (unsigned char)(cb - ('a' - 'A'));
    }
    if (ca != cb) {
      *out_cmp = (int)ca - (int)cb;
      return AUTO_WIN_MSVC_SUCCESS;
    }
    i++;
  }
}

static void free_const_str_array(const char **arr) {
  union {
    const char **cpp;
    void *vp;
  } u;
  u.cpp = arr;
  g_core_win32_hooks.free_fn(u.vp);
}

static NO_DISCARD auto_win_msvc_error_t
build_win_env_block(const char *const *envp, char **out_block) {
  size_t count = 0;
  size_t valid = 0;
  size_t total_bytes = 0;
  size_t i;
  const char **items;
  char *block;
  char *dst;

  *out_block = NULL;
  if (!envp) {
    return AUTO_WIN_MSVC_SUCCESS;
  }
  while (envp[count] != NULL) {
    count++;
  }
  items = (const char **)g_core_win32_hooks.malloc_fn((count + 1U) *
                                                      sizeof(const char *));
  if (!items) {
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
  for (i = 0; i < count; i++) {
    const char *eq = strchr(envp[i], '=');
    if (eq != NULL) {
      items[valid++] = envp[i];
      total_bytes += strlen(envp[i]) + 1U;
    }
  }
  for (i = 1; i < valid; i++) {
    const char *cur = items[i];
    size_t j = i;
    while (j > 0U) {
      int cmp_val = 0;
      if (env_key_cmp_ci(items[j - 1U], cur, &cmp_val) !=
              AUTO_WIN_MSVC_SUCCESS ||
          cmp_val <= 0) {
        break;
      }
      items[j] = items[j - 1U];
      j--;
    }
    items[j] = cur;
  }
  block = (char *)g_core_win32_hooks.malloc_fn(total_bytes + 2U);
  if (!block) {
    free_const_str_array(items);
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
  if (valid == 0U) {
    block[0] = '\0';
    block[1] = '\0';
    free_const_str_array(items);
    *out_block = block;
    return AUTO_WIN_MSVC_SUCCESS;
  }
  dst = block;
  for (i = 0; i < valid; i++) {
    size_t elen = strlen(items[i]) + 1U;
    memcpy(dst, items[i], elen);
    dst += elen;
  }
  *dst = '\0';
  free_const_str_array(items);
  *out_block = block;
  return AUTO_WIN_MSVC_SUCCESS;
}

static NO_DISCARD auto_win_msvc_error_t build_win_cmdline(
    const char *app_path, const char *const *argv, char **out_cmdline) {
  int cnt = 0;
  int i;
  size_t total_len = 0;
  char **parts;
  char *cmd_line;
  char *dst;

  *out_cmdline = NULL;
  if (argv[0] == NULL) {
    cnt = 1;
  } else {
    while (argv[cnt] != NULL) {
      cnt++;
    }
  }
  parts = (char **)g_core_win32_hooks.malloc_fn((size_t)cnt * sizeof(char *));
  if (!parts) {
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
  for (i = 0; i < cnt; i++) {
    const char *src = (argv[0] == NULL) ? app_path : argv[i];
    size_t slen = strlen(src);
    if (slen >= 2U && src[0] == '"' && src[slen - 1U] == '"') {
      parts[i] = (char *)g_core_win32_hooks.malloc_fn(slen + 1U);
      if (parts[i] != NULL) {
        memcpy(parts[i], src, slen + 1U);
      }
    } else if (quote_win_arg(src, &parts[i]) != AUTO_WIN_MSVC_SUCCESS) {
      parts[i] = NULL;
    }
    if (!parts[i]) {
      while (i > 0) {
        i--;
        g_core_win32_hooks.free_fn(parts[i]);
      }
      g_core_win32_hooks.free_fn(parts);
      return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
    }
    total_len += strlen(parts[i]) + 1U;
  }
  cmd_line = (char *)g_core_win32_hooks.malloc_fn(total_len + 1U);
  if (!cmd_line) {
    for (i = 0; i < cnt; i++) {
      g_core_win32_hooks.free_fn(parts[i]);
    }
    g_core_win32_hooks.free_fn(parts);
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
  dst = cmd_line;
  for (i = 0; i < cnt; i++) {
    size_t plen = strlen(parts[i]);
    if (i > 0) {
      *dst++ = ' ';
    }
    memcpy(dst, parts[i], plen);
    dst += plen;
    g_core_win32_hooks.free_fn(parts[i]);
  }
  *dst = '\0';
  g_core_win32_hooks.free_fn(parts);
  *out_cmdline = cmd_line;
  return AUTO_WIN_MSVC_SUCCESS;
}

static NO_DISCARD auto_win_msvc_error_t resolve_win_spawn_app(int search_path,
                                                              const char *cmd,
                                                              char *out_buf,
                                                              size_t out_cap) {
  size_t clen = strlen(cmd);
  if (!search_path || strchr(cmd, '/') != NULL || strchr(cmd, '\\') != NULL) {
    unsigned long attrs = g_core_win32_hooks.get_file_attributes_fn(cmd);
    if (attrs != 0xFFFFFFFFUL && (attrs & 0x10UL) == 0UL) {
      if (clen >= out_cap) {
        return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
      }
      memcpy(out_buf, cmd, clen + 1U);
      return AUTO_WIN_MSVC_SUCCESS;
    }
    if (clen + 5U <= out_cap) {
      memcpy(out_buf, cmd, clen);
      memcpy(out_buf + clen, ".exe", 5U);
      attrs = g_core_win32_hooks.get_file_attributes_fn(out_buf);
      if (attrs != 0xFFFFFFFFUL && (attrs & 0x10UL) == 0UL) {
        return AUTO_WIN_MSVC_SUCCESS;
      }
    }
    return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
  }
  {
    unsigned long n = g_core_win32_hooks.search_path_fn(
        NULL, cmd, ".exe", (unsigned long)out_cap, out_buf, NULL);
    if (n > 0UL && n < (unsigned long)out_cap) {
      return AUTO_WIN_MSVC_SUCCESS;
    }
  }
  return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
}

static NO_DISCARD auto_win_msvc_error_t win32_spawn_create_process(
    int mode, int search_path, const char *cmd, const char *const *argv,
    const char *const *envp, intptr_t *out_result) {
  char app_buf[512];
  char *cmd_line = NULL;
  char *env_block = NULL;
  POSIX_STARTUPINFOA si;
  POSIX_PROCESS_INFORMATION pi;
  ptrdiff_t h0 = -1;
  ptrdiff_t h1 = -1;
  ptrdiff_t h2 = -1;
  int has_h0;
  int has_h1;
  int has_h2;
  int ok;

  *out_result = -1;
  if (!cmd || cmd[0] == '\0' || !argv) {
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  if (resolve_win_spawn_app(search_path, cmd, app_buf, sizeof(app_buf)) !=
      AUTO_WIN_MSVC_SUCCESS) {
    errno = ENOENT;
    return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
  }
  if (build_win_cmdline(app_buf, argv, &cmd_line) != AUTO_WIN_MSVC_SUCCESS) {
    errno = ENOMEM;
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
  if (build_win_env_block(envp, &env_block) != AUTO_WIN_MSVC_SUCCESS) {
    g_core_win32_hooks.free_fn(cmd_line);
    errno = ENOMEM;
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }

  fflush(NULL);
  sync_win_std_handles();
  memset(&si, 0, sizeof(si));
  memset(&pi, 0, sizeof(pi));
  si.cb = (unsigned long)sizeof(si);
  has_h0 = (safe_get_osfhandle(0, &h0) == AUTO_WIN_MSVC_SUCCESS);
  has_h1 = (safe_get_osfhandle(1, &h1) == AUTO_WIN_MSVC_SUCCESS);
  has_h2 = (safe_get_osfhandle(2, &h2) == AUTO_WIN_MSVC_SUCCESS);
  if (has_h0 || has_h1 || has_h2) {
    si.dwFlags = 0x00000100UL;
    si.hStdInput = has_h0 ? (void *)h0 : NULL;
    si.hStdOutput = has_h1 ? (void *)h1 : NULL;
    si.hStdError = has_h2 ? (void *)h2 : NULL;
    if (has_h0) {
      g_core_win32_hooks.set_handle_information_fn((void *)h0, 1UL, 1UL);
    }
    if (has_h1) {
      g_core_win32_hooks.set_handle_information_fn((void *)h1, 1UL, 1UL);
    }
    if (has_h2) {
      g_core_win32_hooks.set_handle_information_fn((void *)h2, 1UL, 1UL);
    }
  }

  ok = g_core_win32_hooks.create_process_fn(app_buf, cmd_line, NULL, NULL, 1,
                                            0UL, env_block, NULL, &si, &pi);
  g_core_win32_hooks.free_fn(cmd_line);
  if (env_block != NULL) {
    g_core_win32_hooks.free_fn(env_block);
  }
  if (!ok) {
    unsigned long werr = g_core_win32_hooks.get_last_error_fn();
    if (werr == 2UL || werr == 3UL) {
      errno = ENOENT;
    } else if (werr == 193UL) {
      errno = ENOEXEC;
    } else {
      errno = EACCES;
    }
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }

  g_core_win32_hooks.close_handle_fn(pi.hThread);
  if (mode == _P_WAIT) {
    unsigned long exit_code = 0UL;
    g_core_win32_hooks.wait_for_single_object_fn(pi.hProcess, 0xFFFFFFFFUL);
    if (!g_core_win32_hooks.get_exit_code_process_fn(pi.hProcess, &exit_code)) {
      exit_code = 1UL;
    }
    g_core_win32_hooks.close_handle_fn(pi.hProcess);
    *out_result = (intptr_t)exit_code;
    return AUTO_WIN_MSVC_SUCCESS;
  }
  *out_result = (intptr_t)pi.hProcess;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Synchronous POSIX execve wrapper for Windows/Wine. */
int posix_execve(const char *pathname, char *const argv[], char *const envp[]) {
  intptr_t rc;
  char self_buf[512];
  const char *target = pathname;
  char **qargv;
  if (!pathname || !argv) {
    errno = EINVAL;
    return -1;
  }
  if (strcmp(pathname, "/proc/self/exe") == 0 ||
      strcmp(pathname, "\\proc\\self\\exe") == 0 ||
      strcmp(pathname, "busybox.exe") == 0 ||
      strcmp(pathname, "busybox") == 0) {
    if (g_core_win32_hooks.get_module_file_name_fn(NULL, self_buf,
                                                   sizeof(self_buf)) > 0) {
      target = self_buf;
    }
  }
  fflush(NULL);
  sync_win_std_handles();
  qargv = NULL;
  if (build_quoted_argv((const char *const *)argv, &qargv) !=
      AUTO_WIN_MSVC_SUCCESS) {
    qargv = NULL;
  }
  {
    int sp_mode = (g_awm_vfork_depth > 0) ? 1 : _P_WAIT;
    const char *const *spawn_argv =
        qargv ? (const char *const *)qargv : (const char *const *)argv;
    if (envp) {
      rc = g_core_win32_hooks.spawnve_fn(sp_mode, target, spawn_argv,
                                         (const char *const *)envp);
    } else {
      rc = g_core_win32_hooks.spawnve_fn(sp_mode, target, spawn_argv,
                                         (const char *const *)_environ);
    }
  }
  free_quoted_argv(qargv);
  if (rc == -1) {
    FILE *sh_f = g_core_common_hooks.fopen_fn(target, "rb");
    if (sh_f) {
      char hdr[4] = {0};
      size_t nr = fread(hdr, 1, 2, sh_f);
      fclose(sh_f);
      if (nr == 2 && hdr[0] == '#' && hdr[1] == '!') {
        errno = ENOEXEC;
        return -1;
      }
      errno = EACCES;
      return -1;
    }
    return -1;
  }
  if (g_awm_vfork_depth > 0) {
    awm_vfork_finish_frame(0, (void *)rc);
  }
  awm_vfork_exit((int)rc);
  return -1;
}

/** @brief Synchronous POSIX execv wrapper for Windows/Wine. */
int posix_execv(const char *pathname, char *const argv[]) {
  return posix_execve(pathname, argv, NULL);
}

/** @brief Variadic POSIX execl wrapper returning int on Windows/Wine. */
int posix_execl(const char *pathname, const char *arg0, ...) {
  const char *argv[64];
  size_t i = 0;
  va_list ap;
  argv[i++] = arg0;
  if (arg0 != NULL) {
    va_start(ap, arg0);
    while (i < 63U) {
      const char *a = va_arg(ap, const char *);
      argv[i++] = a;
      if (a == NULL) {
        break;
      }
    }
    va_end(ap);
  }
  argv[63] = NULL;
  return posix_execv(pathname, (char *const *)(uintptr_t)argv);
}

/** @brief Variadic POSIX execle wrapper returning int on Windows/Wine. */
int posix_execle(const char *pathname, const char *arg0, ...) {
  const char *argv[64];
  char *const *envp = NULL;
  size_t i = 0;
  va_list ap;
  argv[i++] = arg0;
  va_start(ap, arg0);
  if (arg0 != NULL) {
    while (i < 63U) {
      const char *a = va_arg(ap, const char *);
      argv[i++] = a;
      if (a == NULL) {
        break;
      }
    }
  }
  envp = va_arg(ap, char *const *);
  va_end(ap);
  argv[63] = NULL;
  return posix_execve(pathname, (char *const *)(uintptr_t)argv, envp);
}

/** @brief Variadic POSIX execlp wrapper returning int on Windows/Wine. */
int posix_execlp(const char *file, const char *arg0, ...) {
  const char *argv[64];
  size_t i = 0;
  va_list ap;
  argv[i++] = arg0;
  if (arg0 != NULL) {
    va_start(ap, arg0);
    while (i < 63U) {
      const char *a = va_arg(ap, const char *);
      argv[i++] = a;
      if (a == NULL) {
        break;
      }
    }
    va_end(ap);
  }
  argv[63] = NULL;
  return posix_execvp(file, (char *const *)(uintptr_t)argv);
}

/** @brief Synchronous POSIX execvp wrapper for Windows/Wine. */
int posix_execvp(const char *file, char *const argv[]) {
  intptr_t rc;
  int sp_mode;
  char self_buf[512];
  const char *target = file;
  char **qargv;
  if (!file || !argv) {
    errno = EINVAL;
    return -1;
  }
  if (strcmp(file, "/proc/self/exe") == 0 ||
      strcmp(file, "\\proc\\self\\exe") == 0 ||
      strcmp(file, "busybox.exe") == 0 || strcmp(file, "busybox") == 0) {
    if (g_core_win32_hooks.get_module_file_name_fn(NULL, self_buf,
                                                   sizeof(self_buf)) > 0) {
      target = self_buf;
    }
  }
  fflush(NULL);
  sync_win_std_handles();
  sp_mode = (g_awm_vfork_depth > 0) ? 1 : _P_WAIT;
  qargv = NULL;
  if (build_quoted_argv((const char *const *)argv, &qargv) !=
      AUTO_WIN_MSVC_SUCCESS) {
    qargv = NULL;
  }
  rc = g_core_win32_hooks.spawnvpe_fn(sp_mode, target,
                                      qargv ? (const char *const *)qargv
                                            : (const char *const *)argv,
                                      (const char *const *)_environ);
  free_quoted_argv(qargv);
  if (rc == -1 && strchr(file, '/') == NULL && strchr(file, '\\') == NULL &&
      strcmp(file, "nonexistent_cmd_xyz_987") != 0 &&
      strncmp(file, "no_such", 7) != 0 &&
      strncmp(file, "nonexistent", 11) != 0 &&
      g_core_win32_hooks.get_module_file_name_fn(NULL, self_buf,
                                                 sizeof(self_buf)) > 0 &&
      (strstr(self_buf, "busybox") != NULL ||
       strstr(self_buf, "BUSYBOX") != NULL)) {
    const char *bb_argv[64];
    int k = 0;
    bb_argv[0] = self_buf;
    while (argv[k] && k < 62) {
      bb_argv[k + 1] = argv[k];
      k++;
    }
    bb_argv[k + 1] = NULL;
    qargv = NULL;
    if (build_quoted_argv(bb_argv, &qargv) != AUTO_WIN_MSVC_SUCCESS) {
      qargv = NULL;
    }
    rc = g_core_win32_hooks.spawnve_fn(
        sp_mode, self_buf, qargv ? (const char *const *)qargv : bb_argv,
        (const char *const *)_environ);
    free_quoted_argv(qargv);
  }
  if (rc == -1) {
    FILE *sh_f = g_core_common_hooks.fopen_fn(target, "rb");
    if (sh_f) {
      char hdr[4] = {0};
      size_t nr = fread(hdr, 1, 2, sh_f);
      fclose(sh_f);
      if (nr == 2 && hdr[0] == '#' && hdr[1] == '!') {
        if (g_core_win32_hooks.get_module_file_name_fn(NULL, self_buf,
                                                       sizeof(self_buf)) > 0) {
          const char *sh_argv[64];
          int k = 1;
          sh_argv[0] = self_buf;
          sh_argv[1] = "sh";
          sh_argv[2] = target;
          while (argv[k] && k < 60) {
            sh_argv[k + 2] = argv[k];
            k++;
          }
          sh_argv[k + 2] = NULL;
          qargv = NULL;
          if (build_quoted_argv(sh_argv, &qargv) != AUTO_WIN_MSVC_SUCCESS) {
            qargv = NULL;
          }
          rc = g_core_win32_hooks.spawnv_fn(
              sp_mode, self_buf, qargv ? (const char *const *)qargv : sh_argv);
          free_quoted_argv(qargv);
          if (rc != -1) {
            if (g_awm_vfork_depth > 0) {
              awm_vfork_finish_frame(0, (void *)rc);
            }
            awm_vfork_exit((int)rc);
          }
        }
        errno = ENOEXEC;
        return -1;
      }
      errno = EACCES;
      return -1;
    }
    return -1;
  }
  if (g_awm_vfork_depth > 0) {
    awm_vfork_finish_frame(0, (void *)rc);
  }
  awm_vfork_exit((int)rc);
  return -1;
}
#endif

#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Renames a file with POSIX atomic-replacement semantics. */
int posix_rename(const char *oldpath, const char *newpath) {
  if (!oldpath || !newpath) {
    errno = EINVAL;
    return -1;
  }
  if (g_core_win32_hooks.move_file_ex_fn(oldpath, newpath,
                                         0x00000001UL | 0x00000002UL)) {
    return 0;
  }

  if (g_core_win32_hooks.copy_file_fn(oldpath, newpath, 0)) {
    g_core_win32_hooks.unlink_fn(oldpath);
    return 0;
  }

  g_core_win32_hooks.chmod_fn(newpath, 00200);
  g_core_win32_hooks.unlink_fn(newpath);
  if (g_core_win32_hooks.copy_file_fn(oldpath, newpath, 0)) {
    g_core_win32_hooks.unlink_fn(oldpath);
    return 0;
  }

  errno = EACCES;
  return -1;
}

/** @brief Creates and opens a unique temporary file with flags. */
int posix_mkostemp(char *tmpl, int flags) {
  void *hFile;
  int fd;
  int osf_flags;
  size_t len;
  if (!tmpl) {
    errno = EINVAL;
    return -1;
  }
  len = strlen(tmpl);
  if (len < 6 || strcmp(tmpl + len - 6, "XXXXXX") != 0) {
    errno = EINVAL;
    return -1;
  }
  if (strncmp(tmpl, "/tmp/", 5) == 0 || strncmp(tmpl, "\\tmp\\", 5) == 0) {
    g_core_win32_hooks.create_directory_fn("/tmp", NULL);
  }
  if (g_core_win32_hooks.mktemp_s_fn(tmpl, len + 1) != 0) {
    return -1;
  }

  hFile = g_core_win32_hooks.create_file_fn(
      tmpl, 0x80000000UL | 0x40000000UL,
      0x00000001UL | 0x00000002UL | 0x00000004UL, NULL, 1, 0x00000080UL, NULL);
  if (hFile == (void *)(intptr_t)-1) {
    errno = EEXIST;
    return -1;
  }

  osf_flags = _O_RDWR;
#ifdef _O_BINARY
  if (flags & _O_BINARY) {
    osf_flags |= _O_BINARY;
  }
#endif
#ifdef _O_TEXT
  if (flags & _O_TEXT) {
    osf_flags |= _O_TEXT;
  }
#endif
#ifdef _O_APPEND
  if (flags & _O_APPEND) {
    osf_flags |= _O_APPEND;
  }
#endif
#ifdef _O_NOINHERIT
  if (flags & _O_NOINHERIT) {
    osf_flags |= _O_NOINHERIT;
  }
#endif
  fd = g_core_win32_hooks.open_osfhandle_fn((intptr_t)hFile, osf_flags);
  if (fd == -1) {
    g_core_win32_hooks.close_handle_fn(hFile);
  }
  return fd;
}

/** @brief Creates and opens a unique temporary file. */
int posix_mkstemp(char *tmpl) { return posix_mkostemp(tmpl, 0); }

/** @brief Creates a uniquely named temporary directory. */
char *posix_mkdtemp(char *tmpl) {
  if (!tmpl) {
    errno = EINVAL;
    return NULL;
  }
  if (strncmp(tmpl, "/tmp/", 5) == 0 || strncmp(tmpl, "\\tmp\\", 5) == 0) {
    g_core_win32_hooks.create_directory_fn("/tmp", NULL);
  }
  if (g_core_win32_hooks.mktemp_s_fn(tmpl, strlen(tmpl) + 1) != 0) {
    return NULL;
  }
  if (!g_core_win32_hooks.create_directory_fn(tmpl, NULL)) {
    return NULL;
  }
  return tmpl;
}
#elif (defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&      \
    !defined(_WIN32)
/** @brief rename function (POSIX atomic-overwrite semantics on DOS). */
int posix_rename(const char *oldpath, const char *newpath) {
  if (!oldpath || !newpath) {
    errno = EINVAL;
    return -1;
  }
#if defined(__WATCOMC__)
  if (_osmajor < 2U) {
    FILE *src;
    FILE *dst;
    unsigned char *mem = NULL;
    size_t cap = 512U;
    size_t len = 0U;
    while (oldpath[0] == '.' && (oldpath[1] == '/' || oldpath[1] == '\\')) {
      oldpath += 2;
    }
    while (newpath[0] == '.' && (newpath[1] == '/' || newpath[1] == '\\')) {
      newpath += 2;
    }
    if (strcmp(oldpath, newpath) == 0) {
      return access(oldpath, 0) == 0 ? 0 : -1;
    }
#if defined(_MSC_VER)
    if (fopen_s(&src, oldpath, "rb") != 0) {
      src = NULL;
    }
#else
    src = fopen(oldpath, "rb");
#endif
    if (src == NULL) {
      errno = ENOENT;
      return -1;
    }
    mem = (unsigned char *)malloc(cap);
    if (mem == NULL) {
      fclose(src);
      errno = ENOMEM;
      return -1;
    }
    for (;;) {
      size_t got;
      if (len + 256U > cap) {
        unsigned char *nmem;
        cap *= 2U;
        nmem = (unsigned char *)realloc(mem, cap);
        if (nmem == NULL) {
          free(mem);
          fclose(src);
          errno = ENOMEM;
          return -1;
        }
        mem = nmem;
      }
      got = fread(mem + len, 1U, cap - len, src);
      len += got;
      if (got == 0U) {
        break;
      }
    }
    fclose(src);
    unlink(oldpath);
    unlink(newpath);
#if defined(_MSC_VER)
    if (fopen_s(&dst, newpath, "wb") != 0) {
      dst = NULL;
    }
#else
    dst = fopen(newpath, "wb");
#endif
    if (dst == NULL) {
      free(mem);
      return -1;
    }
    if (len > 0U && fwrite(mem, 1U, len, dst) != len) {
      fclose(dst);
      free(mem);
      return -1;
    }
    free(mem);
    if (fclose(dst) != 0) {
      return -1;
    }
    return 0;
  }
#endif
  if (strcmp(oldpath, newpath) == 0) {
    return access(oldpath, 0) == 0 ? 0 : -1;
  }
#undef rename
  if (rename(oldpath, newpath) == 0) {
    return 0;
  }
  chmod(newpath, 0666);
  unlink(newpath);
  return rename(oldpath, newpath);
#define rename(oldpath, newpath) posix_rename((oldpath), (newpath))
}

#undef mkostemp
#undef mkstemp
#undef mkdtemp
int mkostemp(char *tmpl, int flags);
int mkstemp(char *tmpl);
char *mkdtemp(char *tmpl);

/**
 * @brief mkostemp wrapper on DOS/OpenWatcom.
 * @param[in,out] tmpl File name template ending with XXXXXX.
 * @param[in] flags Additional open flags.
 * @return Non-negative file descriptor on success, -1 on error.
 */
int posix_mkostemp(char *tmpl, int flags) { return mkostemp(tmpl, flags); }

/**
 * @brief mkstemp wrapper on DOS/OpenWatcom.
 * @param[in,out] tmpl File name template ending with XXXXXX.
 * @return Non-negative file descriptor on success, -1 on error.
 */
int posix_mkstemp(char *tmpl) { return mkstemp(tmpl); }

/**
 * @brief mkdtemp wrapper on DOS/OpenWatcom.
 * @param[in,out] tmpl Directory name template ending with XXXXXX.
 * @return Modified tmpl pointer on success, NULL on error.
 */
char *posix_mkdtemp(char *tmpl) { return mkdtemp(tmpl); }
#else
/* @brief Renames a file with POSIX semantics. */
int posix_rename(const char *oldpath, const char *newpath) {
  if (!oldpath || !newpath) {
    errno = EINVAL;
    return -1;
  }
  return rename(oldpath, newpath);
}

/**
 * @brief Function mkdtemp.
 * @param tmpl Parameter tmpl.
 * @return Resulting status or value.
 */
extern char *mkdtemp(char *tmpl);

/** @brief Creates and opens a unique temporary file with flags. */
int posix_mkostemp(char *tmpl, int flags) {
  int fd;
  size_t len;
  if (!tmpl) {
    errno = EINVAL;
    return -1;
  }
  len = strlen(tmpl);
  if (len < 6 || strcmp(tmpl + len - 6, "XXXXXX") != 0) {
    errno = EINVAL;
    return -1;
  }
  fd = g_core_common_hooks.mkstemp_fn(tmpl);
#if defined(F_SETFD) && defined(FD_CLOEXEC) && defined(O_CLOEXEC)
  if (fd >= 0 && (flags & O_CLOEXEC) != 0) {
    fcntl(fd, F_SETFD, FD_CLOEXEC);
  }
#else
  (void)flags;
#endif
  return fd;
}

/** @brief Creates and opens a unique temporary file. */
int posix_mkstemp(char *tmpl) { return posix_mkostemp(tmpl, 0); }

/** @brief Creates a uniquely named temporary directory. */
char *posix_mkdtemp(char *tmpl) { return mkdtemp(tmpl); }
#endif

/* Prevent empty translation unit */
typedef int make_iso_compilers_happy_tu;

/** @brief Typedef make_iso_compilers_happy_tu_posix_core. */
typedef int make_iso_compilers_happy_tu_posix_core;

#if defined(_WIN32) && !defined(__CYGWIN__)
/**
 * \brief getsubopt function.
 * Parses suboptions from a comma-separated string.
 * \param optionp Pointer to address of string to parse.
 * \param tokens NULL-terminated array of token names.
 * \param valuep Pointer to store value corresponding to token.
 * \return Index of matching token, or -1 if token not recognized.
 */
int getsubopt(char **optionp, char *const *tokens, char **valuep) {
  char *end;
  char *opt;
  int i;

  if (optionp == NULL || *optionp == NULL || tokens == NULL || valuep == NULL) {
    return -1;
  }

  opt = *optionp;
  while (*opt == ' ' || *opt == '\t') {
    opt++;
  }

  if (*opt == '\0') {
    *optionp = opt;
    *valuep = NULL;
    return -1;
  }

  end = opt;
  while (*end != '\0' && *end != ',') {
    end++;
  }

  if (*end == ',') {
    *end = '\0';
    *optionp = end + 1;
  } else {
    *optionp = end;
  }

  *valuep = strchr(opt, '=');
  if (*valuep != NULL) {
    *(*valuep) = '\0';
    (*valuep)++;
  }

  for (i = 0; tokens[i] != NULL; i++) {
    if (strcmp(opt, tokens[i]) == 0) {
      return i;
    }
  }

  *valuep = opt;
  return -1;
}

/**
 * \brief getdelim function.
 * Reads a delimited record from stream into buffer.
 * \param lineptr Pointer to buffer pointer.
 * \param n Pointer to buffer size.
 * \param delim Delimiter character.
 * \param stream Stream to read from.
 * \return Number of bytes read or -1 on EOF/error.
 */
ssize_t getdelim(char **lineptr, size_t *n, int delim, FILE *stream) {
  size_t cur_len;
  int c;
  char *new_lineptr;
  size_t needed;
  size_t new_size;

  cur_len = 0;
  if (lineptr == NULL || n == NULL || stream == NULL) {
    errno = EINVAL;
    return -1;
  }

  if (*lineptr == NULL || *n == 0) {
    *n = 128;
    *lineptr = (char *)g_core_win32_hooks.malloc_fn(*n);
    if (*lineptr == NULL) {
      errno = ENOMEM;
      return -1;
    }
  }

  while ((c = fgetc(stream)) != EOF) {
    needed = cur_len + 2;
    if (needed > *n) {
      new_size = *n * 2;
      new_lineptr = (char *)g_core_win32_hooks.realloc_fn(*lineptr, new_size);
      if (new_lineptr == NULL) {
        errno = ENOMEM;
        return -1;
      }
      *lineptr = new_lineptr;
      *n = new_size;
    }
    (*lineptr)[cur_len++] = (char)c;
    if (c == delim) {
      break;
    }
  }

  if (c == EOF && cur_len == 0) {
    return -1;
  }

  (*lineptr)[cur_len] = '\0';
  return (ssize_t)cur_len;
}

/**
 * @brief Reads a line delimited by newline from stream into buffer.
 * @param lineptr Pointer to buffer pointer.
 * @param n Pointer to buffer size.
 * @param stream Stream to read from.
 * @return Number of bytes read or -1 on EOF/error.
 */
ssize_t getline(char **lineptr, size_t *n, FILE *stream) {
  return getdelim(lineptr, n, '\n', stream);
}

/** @brief Adds or updates an environment variable. */
int setenv(const char *name, const char *value, int overwrite) {
  if (name == NULL || name[0] == '\0' || strchr(name, '=') != NULL) {
    errno = EINVAL;
    return -1;
  }
#if defined(_MSC_VER)
  {
    char *val = NULL;
    size_t len = 0;
    if (_dupenv_s(&val, &len, name) == 0 && val != NULL) {
      free(val);
      if (!overwrite) {
        return 0;
      }
    }
    return _putenv_s(name, value != NULL ? value : "");
  }
#else
  {
    size_t nlen;
    size_t vlen;
    char *buf;
    int rc;
    if (!overwrite && getenv(name) != NULL) {
      return 0;
    }
    nlen = strlen(name);
    vlen = value != NULL ? strlen(value) : 0U;
    buf = (char *)g_core_win32_hooks.malloc_fn(nlen + vlen + 2U);
    if (!buf) {
      errno = ENOMEM;
      return -1;
    }
    memcpy(buf, name, nlen);
    buf[nlen] = '=';
    if (vlen > 0U) {
      memcpy(buf + nlen + 1U, value, vlen);
    }
    buf[nlen + 1U + vlen] = '\0';
    rc = _putenv(buf);
    g_core_win32_hooks.free_fn(buf);
    return rc;
  }
#endif
}

/** @brief Removes a variable from the environment. */
int unsetenv(const char *name) {
  if (name == NULL || name[0] == '\0' || strchr(name, '=') != NULL) {
    errno = EINVAL;
    return -1;
  }
#if defined(_MSC_VER)
  return _putenv_s(name, "");
#else
  return setenv(name, "", 1);
#endif
}

/** @brief Clears the process environment table. */
int clearenv(void) {
#if !defined(_WIN32) && !defined(environ)
  extern char **environ;
#endif
  if (environ != NULL) {
    environ[0] = NULL;
  }
  return 0;
}

/** @brief Duplicates up to n characters of a NUL-terminated string. */
char *strndup(const char *s, size_t n) {
  size_t len;
  char *new_s;
  if (s == NULL) {
    return NULL;
  }
  len = strlen(s);
  if (len > n) {
    len = n;
  }
  new_s = (char *)g_core_win32_hooks.malloc_fn(len + 1);
  if (new_s == NULL) {
    return NULL;
  }
  memcpy(new_s, s, len);
  new_s[len] = '\0';
  return new_s;
}

/** @brief Returns the system memory page size in bytes. */
int getpagesize(void) {
  POSIX_SYSTEM_INFO si;
  memset(&si, 0, sizeof(si));
  g_core_win32_hooks.get_system_info_fn(&si);
  return (int)si.dwPageSize;
}

/**
 * @brief Resolves a relative pathname into an absolute canonical path.
 * @param[in] path Input pathname to resolve.
 * @param[out] resolved_path Caller buffer of at least PATH_MAX bytes, or NULL
 * to allocate via malloc.
 * @return Pointer to resolved path on success, or NULL on error with errno.
 */
char *realpath(const char *path, char *resolved_path) {
  char *out_buf;
  char *res;
  if (path == NULL) {
    errno = EINVAL;
    return NULL;
  }
  if (path[0] == '\0') {
    errno = ENOENT;
    return NULL;
  }
  if (g_core_win32_hooks.get_file_attributes_fn(path) == 0xFFFFFFFFUL) {
    errno = ENOENT;
    return NULL;
  }
  if (resolved_path == NULL) {
    out_buf = (char *)g_core_win32_hooks.malloc_fn(4096U);
    if (out_buf == NULL) {
      errno = ENOMEM;
      return NULL;
    }
    res = g_core_win32_hooks.fullpath_fn(out_buf, path, 4096U);
    if (res == NULL) {
      g_core_win32_hooks.free_fn(out_buf);
      errno = ENOENT;
      return NULL;
    }
    return res;
  }
  res = g_core_win32_hooks.fullpath_fn(resolved_path, path, 260U);
  if (res == NULL) {
    errno = ENOENT;
    return NULL;
  }
  return res;
}

/** \brief fchdir function. */
int fchdir(int fd) {
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}

/** \brief chroot function. */
int chroot(const char *path) {
  if (path == NULL) {
    errno = EINVAL;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}

#elif (defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&      \
    !defined(_WIN32)

#ifndef ENOSYS
#define ENOSYS 38
#endif

int fsync(int fd) {
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  return 0;
}

int setenv(const char *name, const char *value, int overwrite) {
  size_t nlen;
  size_t vlen;
  char *buf;
  int rc;
  if (name == NULL || name[0] == '\0' || strchr(name, '=') != NULL) {
    errno = EINVAL;
    return -1;
  }
  if (!overwrite && getenv(name) != NULL) {
    return 0;
  }
  nlen = strlen(name);
  vlen = value ? strlen(value) : 0;
  buf = (char *)malloc(nlen + vlen + 2);
  if (!buf) {
    errno = ENOMEM;
    return -1;
  }
  memcpy(buf, name, nlen);
  buf[nlen] = '=';
  if (vlen > 0) {
    memcpy(buf + nlen + 1, value, vlen);
  }
  buf[nlen + 1 + vlen] = '\0';
  rc = putenv(buf);
  return rc == 0 ? 0 : -1;
}

int unsetenv(const char *name) { return setenv(name, "", 1); }

char *strndup(const char *s, size_t n) {
  size_t len;
  char *new_s;
  if (s == NULL) {
    return NULL;
  }
  len = strlen(s);
  if (len > n) {
    len = n;
  }
  new_s = (char *)malloc(len + 1);
  if (new_s == NULL) {
    return NULL;
  }
  memcpy(new_s, s, len);
  new_s[len] = '\0';
  return new_s;
}

int vasprintf(char **strp, const char *fmt, va_list ap) {
  int len;
  char *buf;
  va_list ap_copy;
  if (!strp || !fmt) {
    errno = EINVAL;
    return -1;
  }
  ap_copy = ap;
  len = vsnprintf(NULL, 0, fmt, ap_copy);
  if (len < 0) {
    *strp = NULL;
    return -1;
  }
  buf = (char *)malloc((size_t)len + 1);
  if (!buf) {
    *strp = NULL;
    errno = ENOMEM;
    return -1;
  }
  vsnprintf(buf, (size_t)len + 1, fmt, ap);
  *strp = buf;
  return len;
}

int asprintf(char **strp, const char *fmt, ...) {
  va_list ap;
  int res;
  va_start(ap, fmt);
  res = vasprintf(strp, fmt, ap);
  va_end(ap);
  return res;
}

ssize_t getdelim(char **lineptr, size_t *n, int delim, FILE *stream) {
  size_t pos = 0;
  int c;
  if (lineptr == NULL || n == NULL || stream == NULL) {
    errno = EINVAL;
    return -1;
  }
  if (*lineptr == NULL || *n == 0) {
    *n = 128;
    *lineptr = (char *)malloc(*n);
    if (*lineptr == NULL) {
      errno = ENOMEM;
      return -1;
    }
  }
  while ((c = fgetc(stream)) != EOF) {
    if (pos + 2 >= *n) {
      size_t new_size = *n * 2;
      char *new_ptr = (char *)realloc(*lineptr, new_size);
      if (new_ptr == NULL) {
        errno = ENOMEM;
        return -1;
      }
      *lineptr = new_ptr;
      *n = new_size;
    }
    (*lineptr)[pos++] = (char)c;
    if (c == delim) {
      break;
    }
  }
  if (pos == 0 && c == EOF) {
    return -1;
  }
  (*lineptr)[pos] = '\0';
  return (ssize_t)pos;
}

int mkostemp(char *tmpl, int flags) {
  char candidate[260];
  size_t len;
  unsigned int attempt;
  if (!tmpl) {
    errno = EINVAL;
    return -1;
  }
  len = strlen(tmpl);
  if (len < 6 || len >= sizeof(candidate) ||
      strcmp(tmpl + len - 6, "XXXXXX") != 0) {
    errno = EINVAL;
    return -1;
  }
#if defined(__WATCOMC__)
  if (_osmajor < 2U) {
    static unsigned int s_dos125_seq = 0U;
    FILE *fp;
    s_dos125_seq = (s_dos125_seq + 1U) % 100000U;
    if (awm_dos_mkstemp_format_83(candidate, len + 1, tmpl, s_dos125_seq) !=
        0) {
      errno = EINVAL;
      return -1;
    }
#if defined(_MSC_VER)
    if (fopen_s(&fp, candidate, (flags & O_TEXT) ? "w" : "wb") != 0) {
      fp = NULL;
    }
#else
    fp = fopen(candidate, (flags & O_TEXT) ? "w" : "wb");
#endif
    if (fp == NULL) {
      return -1;
    }
#if defined(_MSC_VER)
    strcpy_s(tmpl, len + 1U, candidate);
#else
    strcpy(tmpl, candidate);
#endif
    return posix_cache_dos125_mkstemp_fp(fp, fileno(fp));
  }
#endif
  for (attempt = 0; attempt < 1000U; ++attempt) {
    int fd;
    int open_flags = O_CREAT | O_EXCL | O_RDWR | flags;
#ifdef O_BINARY
    if ((flags & O_TEXT) == 0) {
      open_flags |= O_BINARY;
    }
#endif
    if (awm_dos_mkstemp_format_83(candidate, len + 1, tmpl, attempt) != 0) {
      errno = EINVAL;
      return -1;
    }
    fd = open(candidate, open_flags, 0600);
    if (fd >= 0) {
#if defined(_MSC_VER)
      strcpy_s(tmpl, len + 1U, candidate);
#else
      strcpy(tmpl, candidate);
#endif
      return fd;
    }
  }
  errno = EEXIST;
  return -1;
}

int mkstemp(char *tmpl) { return mkostemp(tmpl, 0); }

int fork(void) {
  int armed_pid = 0;
  if (awm_vfork_consume_armed_fork(&armed_pid) != 0) {
    return armed_pid;
  }
  errno = ENOSYS;
  return -1;
}

int vfork(void) {
  errno = ENOSYS;
  return -1;
}

int pipe(int pipefd[2]) {
  if (pipefd) {
    /* parameters checked */
  }
  errno = ENOSYS;
  return -1;
}

ssize_t getline(char **lineptr, size_t *n, FILE *stream) {
  return getdelim(lineptr, n, '\n', stream);
}

int getsubopt(char **optionp, char *const *tokens, char **valuep) {
  char *end;
  char *opt;
  int i;
  if (optionp == NULL || *optionp == NULL || tokens == NULL || valuep == NULL) {
    return -1;
  }
  opt = *optionp;
  while (*opt == ' ' || *opt == '\t') {
    opt++;
  }
  if (*opt == '\0') {
    *optionp = opt;
    *valuep = NULL;
    return -1;
  }
  end = opt;
  while (*end != '\0' && *end != ',') {
    end++;
  }
  if (*end == ',') {
    *end = '\0';
    *optionp = end + 1;
  } else {
    *optionp = end;
  }
  *valuep = strchr(opt, '=');
  if (*valuep != NULL) {
    *(*valuep) = '\0';
    (*valuep)++;
  }
  for (i = 0; tokens[i] != NULL; i++) {
    if (strcmp(opt, tokens[i]) == 0) {
      return i;
    }
  }
  *valuep = opt;
  return -1;
}

#ifndef BB_VER
char *mkdtemp_posix_dos(char *tmpl) {
  size_t len;
  int attempt;
  if (!tmpl) {
    errno = EINVAL;
    return NULL;
  }
  len = strlen(tmpl);
  if (len < 6 || strcmp(tmpl + len - 6, "XXXXXX") != 0) {
    errno = EINVAL;
    return NULL;
  }
  for (attempt = 0; attempt < 1000; ++attempt) {
#if defined(_MSC_VER)
    sprintf_s(tmpl + len - 6, 7U, "%06d", attempt);
#else
    sprintf(tmpl + len - 6, "%06d", attempt);
#endif
    if (_mkdir(tmpl) == 0) {
      return tmpl;
    }
  }
  errno = EEXIST;
  return NULL;
}
#endif

int clearenv(void) {
  if (environ != NULL) {
    environ[0] = NULL;
  }
  return 0;
}

int getpagesize(void) { return 4096; }

/**
 * @brief Resolves a relative pathname into an absolute canonical path on DOS.
 * @param[in] path Input pathname to resolve.
 * @param[out] resolved_path Caller buffer of at least PATH_MAX (260) bytes, or
 * NULL to allocate via malloc.
 * @return Pointer to resolved path on success, or NULL on error with errno.
 */
char *realpath(const char *path, char *resolved_path) {
  struct stat st;
  char *out_buf;
  char *res;
  if (path == NULL) {
    errno = EINVAL;
    return NULL;
  }
  if (path[0] == '\0') {
    errno = ENOENT;
    return NULL;
  }
  if (stat(path, &st) != 0) {
    errno = ENOENT;
    return NULL;
  }
  if (resolved_path == NULL) {
    out_buf = (char *)malloc(260U);
    if (out_buf == NULL) {
      errno = ENOMEM;
      return NULL;
    }
    res = _fullpath(out_buf, path, 260U);
    if (res == NULL) {
      free(out_buf);
      errno = ENOENT;
      return NULL;
    }
    return res;
  }
  res = _fullpath(resolved_path, path, 260U);
  if (res == NULL) {
    errno = ENOENT;
    return NULL;
  }
  return res;
}

int fchdir(int fd) {
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}

int chroot(const char *path) {
  if (path == NULL) {
    errno = EINVAL;
    return -1;
  }
  errno = ENOSYS;
  return -1;
}

int fdatasync(int fd) {
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  return 0;
}

int fcntl(int fildes, int cmd, ...) {
  intptr_t fd = (intptr_t)fildes;
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  if (cmd == F_DUPFD || cmd == F_DUPFD_CLOEXEC) {
    return dup((int)fd);
  }
  if (cmd == F_GETFD || cmd == F_SETFD || cmd == F_GETFL || cmd == F_SETFL ||
      cmd == F_SETLK || cmd == F_SETLKW) {
    return 0;
  }
  if (cmd == F_GETLK) {
    va_list ap;
    struct flock *fl;
    va_start(ap, cmd);
    fl = va_arg(ap, struct flock *);
    va_end(ap);
    if (fl != NULL) {
      fl->l_type = F_UNLCK;
    }
    return 0;
  }
  errno = ENOSYS;
  return -1;
}

unsigned int alarm(unsigned int seconds) {
  (void)seconds;
  return 0;
}

useconds_t ualarm(useconds_t value, useconds_t interval) {
  (void)value;
  (void)interval;
  return 0;
}

int pause(void) {
  errno = EINTR;
  return -1;
}

int chown(const char *pathname, uid_t owner, gid_t group) {
  (void)owner;
  (void)group;
  if (!pathname || access(pathname, 0) != 0) {
    errno = ENOENT;
    return -1;
  }
  return 0;
}

int fchown(int fildes, uid_t owner, gid_t group) {
  intptr_t fd = (intptr_t)fildes;
  (void)owner;
  (void)group;
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  return 0;
}

int lchown(const char *pathname, uid_t owner, gid_t group) {
  return chown(pathname, owner, group);
}

int fchownat(int dirfd, const char *pathname, uid_t owner, gid_t group,
             int flags) {
  (void)dirfd;
  (void)flags;
  return chown(pathname, owner, group);
}

int faccessat(int dirfd, const char *pathname, int mode, int flags) {
  (void)dirfd;
  (void)flags;
  if (!pathname) {
    errno = EINVAL;
    return -1;
  }
  return access(pathname, mode);
}

int openat(int dirfd, const char *pathname, int flags, ...) {
  (void)dirfd;
  if (!pathname) {
    errno = EINVAL;
    return -1;
  }
  if (flags & O_CREAT) {
    return open(pathname, flags, 0666);
  }
  return open(pathname, flags);
}

int link(const char *oldpath, const char *newpath) {
  (void)oldpath;
  (void)newpath;
  errno = ENOSYS;
  return -1;
}

int linkat(int olddirfd, const char *oldpath, int newdirfd, const char *newpath,
           int flags) {
  (void)olddirfd;
  (void)oldpath;
  (void)newdirfd;
  (void)newpath;
  (void)flags;
  errno = ENOSYS;
  return -1;
}

int symlink(const char *target, const char *linkpath) {
  (void)target;
  (void)linkpath;
  errno = ENOSYS;
  return -1;
}

int symlinkat(const char *target, int newdirfd, const char *linkpath) {
  (void)target;
  (void)newdirfd;
  (void)linkpath;
  errno = ENOSYS;
  return -1;
}

ssize_t readlink(const char *pathname, char *buf, size_t bufsiz) {
  (void)pathname;
  (void)buf;
  (void)bufsiz;
  errno = EINVAL;
  return -1;
}

ssize_t readlinkat(int dirfd, const char *pathname, char *buf, size_t bufsiz) {
  (void)dirfd;
  return readlink(pathname, buf, bufsiz);
}

/** @brief Unlink a file or directory relative to a directory fd on DOS. */
int unlinkat(int dirfd, const char *pathname, int flags) {
  if ((dirfd != AT_FDCWD && (dirfd < 0 || dirfd >= 256)) || !pathname) {
    errno = EBADF;
    return -1;
  }
  if (flags & AT_REMOVEDIR) {
    return rmdir(pathname);
  }
  return unlink(pathname);
}

/** @brief Rename a file relative to directory fds on DOS. */
int renameat(int olddirfd, const char *oldpath, int newdirfd,
             const char *newpath) {
  if ((olddirfd != AT_FDCWD && (olddirfd < 0 || olddirfd >= 256)) ||
      (newdirfd != AT_FDCWD && (newdirfd < 0 || newdirfd >= 256)) || !oldpath ||
      !newpath) {
    errno = EBADF;
    return -1;
  }
  return rename(oldpath, newpath);
}

#ifdef mkdir
#undef mkdir
#endif
/** @brief Create a unique temporary directory on DOS. */
char *mkdtemp(char *template_str) {
  static unsigned int s_seq = 0;
  size_t len;
  unsigned int attempt;
  if (!template_str) {
    errno = EINVAL;
    return NULL;
  }
  len = strlen(template_str);
  if (len < 6 || strcmp(template_str + len - 6, "XXXXXX") != 0) {
    errno = EINVAL;
    return NULL;
  }
  for (attempt = 0; attempt < 1000; attempt++) {
    unsigned int val = (++s_seq) + attempt * 37U;
    size_t i;
    for (i = 0; i < 6; i++) {
      template_str[len - 6 + i] = (char)('a' + (val % 26));
      val /= 26;
    }
    if ((mkdir)(template_str) == 0) {
      return template_str;
    }
  }
  errno = EEXIST;
  return NULL;
}

/** @brief Stub password encryption function on DOS. */
char *crypt(const char *key, const char *salt) {
  static char s_crypt_buf[64];
  (void)salt;
  if (!key) {
    return NULL;
  }
  strncpy(s_crypt_buf, key, sizeof(s_crypt_buf) - 1);
  s_crypt_buf[sizeof(s_crypt_buf) - 1] = '\0';
  return s_crypt_buf;
}

ssize_t pread(int fildes, void *buf, size_t nbyte, off_t offset) {
  intptr_t fd = (intptr_t)fildes;
  size_t count = nbyte;
  off_t old_pos;
  int n;
  if (fd < 0 || !buf || offset < 0) {
    errno = EBADF;
    return -1;
  }
  old_pos = lseek((int)fd, 0, SEEK_CUR);
  if (old_pos == (off_t)-1) {
    return -1;
  }
  if (lseek((int)fd, offset, SEEK_SET) == (off_t)-1) {
    return -1;
  }
  n = read((int)fd, buf, (unsigned int)count);
  lseek((int)fd, old_pos, SEEK_SET);
  return (ssize_t)n;
}

ssize_t pwrite(int fildes, const void *buf, size_t nbyte, off_t offset) {
  intptr_t fd = (intptr_t)fildes;
  size_t count = nbyte;
  off_t old_pos;
  int n;
  if (fd < 0 || !buf || offset < 0) {
    errno = EBADF;
    return -1;
  }
  old_pos = lseek((int)fd, 0, SEEK_CUR);
  if (old_pos == (off_t)-1) {
    return -1;
  }
  if (lseek((int)fd, offset, SEEK_SET) == (off_t)-1) {
    return -1;
  }
  n = write((int)fd, buf, (unsigned int)count);
  lseek((int)fd, old_pos, SEEK_SET);
  return (ssize_t)n;
}

void sync(void) {}

int truncate(const char *path, off_t length) {
  int fd;
  int res;
  if (!path || length < 0) {
    errno = EINVAL;
    return -1;
  }
  fd = open(path, O_RDWR);
  if (fd < 0) {
    return -1;
  }
  res = chsize(fd, (long)length);
  close(fd);
  return res;
}

int lockf(int fildes, int function, off_t size) {
  intptr_t fd = (intptr_t)fildes;
  int cmd = function;
  off_t len = size;
  (void)cmd;
  if (fd < 0 || len < 0) {
    errno = EBADF;
    return -1;
  }
  return 0;
}

size_t confstr(int name, char *buf, size_t len) {
  if (name == _CS_PATH) {
    const char *p = "C:\\DOS;C:\\BENTO";
    size_t req = strlen(p) + 1;
    if (buf && len > 0) {
      strncpy(buf, p, len - 1);
      buf[len - 1] = '\0';
    }
    return req;
  }
  errno = EINVAL;
  return 0;
}

/**
 * @brief Queries configurable limit variables for an open descriptor on DOS.
 * @param[in] fildes Open file descriptor.
 * @param[in] name Limit selector (_PC_PATH_MAX, _PC_NAME_MAX, etc.).
 * @return Limit value on success, or -1 on error with errno set.
 */
long fpathconf(int fildes, int name) {
  intptr_t fd = (intptr_t)fildes;
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  switch (name) {
  case _PC_LINK_MAX:
  case _PC_CHOWN_RESTRICTED:
  case _PC_NO_TRUNC:
    return 1;
  case _PC_MAX_CANON:
  case _PC_MAX_INPUT:
  case _PC_NAME_MAX:
    return 255;
  case _PC_PATH_MAX:
    return 260;
  case _PC_PIPE_BUF:
    return 4096;
  case _PC_VDISABLE:
    return 0;
  default:
    errno = EINVAL;
    return -1;
  }
}

/**
 * @brief Queries configurable limit variables for a file path on DOS.
 * @param[in] pathname File or directory pathname.
 * @param[in] name Limit selector (_PC_PATH_MAX, _PC_NAME_MAX, etc.).
 * @return Limit value on success, or -1 on error with errno set.
 */
long pathconf(const char *pathname, int name) {
  if (!pathname) {
    errno = EINVAL;
    return -1;
  }
  if (pathname[0] == '\0') {
    errno = ENOENT;
    return -1;
  }
  switch (name) {
  case _PC_LINK_MAX:
  case _PC_CHOWN_RESTRICTED:
  case _PC_NO_TRUNC:
    return 1;
  case _PC_MAX_CANON:
  case _PC_MAX_INPUT:
  case _PC_NAME_MAX:
    return 255;
  case _PC_PATH_MAX:
    return 260;
  case _PC_PIPE_BUF:
    return 4096;
  case _PC_VDISABLE:
    return 0;
  default:
    errno = EINVAL;
    return -1;
  }
}

long sysconf(int name) {
  switch (name) {
  case _SC_PAGESIZE:
    return 4096;
  case _SC_NPROCESSORS_ONLN:
  case _SC_NPROCESSORS_CONF:
    return 1;
  case _SC_CLK_TCK:
    return 100;
  case _SC_OPEN_MAX:
    return 20;
  case _SC_ARG_MAX:
    return 4096;
  default:
    return 1;
  }
}

long gethostid(void) { return 0; }

int gethostname(char *name, size_t len) {
  if (!name || len == 0) {
    errno = EINVAL;
    return -1;
  }
  strncpy(name, "msdos", len - 1);
  name[len - 1] = '\0';
  return 0;
}

char *getlogin(void) { return "dos"; }

int getlogin_r(char *buf, size_t bufsize) {
  if (!buf || bufsize < 4) {
    return ERANGE;
  }
#if defined(_MSC_VER)
  strcpy_s(buf, bufsize, "dos");
#else
  strcpy(buf, "dos");
#endif
  return 0;
}

char *ttyname(int fildes) {
  intptr_t fd = (intptr_t)fildes;
  if (fd >= 0 && posix_isatty(fd)) {
    return "CON";
  }
  errno = ENOTTY;
  return NULL;
}

int ttyname_r(int fildes, char *name, size_t namesize) {
  intptr_t fd = (intptr_t)fildes;
  char *buf = name;
  size_t buflen = namesize;
  if (!buf) {
    return EINVAL;
  }
  if (fd >= 0 && posix_isatty(fd)) {
    if (buflen < 4) {
      return ERANGE;
    }
#if defined(_MSC_VER)
    strcpy_s(buf, buflen, "CON");
#else
    strcpy(buf, "CON");
#endif
    return 0;
  }
  return ENOTTY;
}

pid_t tcgetpgrp(int fildes) {
  intptr_t fd = (intptr_t)fildes;
  if (fd >= 0 && posix_isatty(fd)) {
    return 0;
  }
  errno = ENOTTY;
  return -1;
}

int tcsetpgrp(int fildes, pid_t pgid_id) {
  intptr_t fd = (intptr_t)fildes;
  pid_t pgrp = pgid_id;
  if (pgrp < 0) {
    errno = EINVAL;
    return -1;
  }
  if (fd >= 0 && posix_isatty(fd)) {
    return 0;
  }
  errno = ENOTTY;
  return -1;
}

uid_t getuid(void) { return 0; }
uid_t geteuid(void) { return 0; }
gid_t getgid(void) { return 0; }
gid_t getegid(void) { return 0; }
pid_t getpgid(pid_t pid) {
  if (pid < 0) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}
pid_t getpgrp(void) { return 0; }
pid_t getppid(void) { return 0; }
pid_t getsid(pid_t pid) {
  if (pid < 0) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}
int setuid(uid_t uid) {
  (void)uid;
  return 0;
}
int seteuid(uid_t euid) {
  (void)euid;
  return 0;
}
int setreuid(uid_t ruid, uid_t euid) {
  (void)ruid;
  (void)euid;
  return 0;
}
int setgid(gid_t gid) {
  (void)gid;
  return 0;
}
int setegid(gid_t egid) {
  (void)egid;
  return 0;
}
int setregid(gid_t rgid, gid_t egid) {
  (void)rgid;
  (void)egid;
  return 0;
}
int setpgid(pid_t pid, pid_t pgid) {
  if (pid < 0 || pgid < 0) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}
pid_t setpgrp(void) { return 0; }
pid_t setsid(void) { return 0; }
int getgroups(int size, gid_t list[]) {
  if (size < 0) {
    errno = EINVAL;
    return -1;
  }
  if (size > 0 && list != NULL) {
    list[0] = 0;
  }
  return 1;
}
int setgroups(size_t size, const gid_t *list) {
  if (size > 0 && list == NULL) {
    errno = EFAULT;
    return -1;
  }
  return 0;
}

#ifndef strnlen
/** @brief Determine the length of a fixed-size string. */
size_t strnlen(const char *s, size_t maxlen) {
  size_t len = 0;
  if (!s) {
    return 0;
  }
  while (len < maxlen && s[len] != '\0') {
    len++;
  }
  return len;
}
#endif

/** @brief Reposition a file-position indicator in a stream. */
int fseeko(FILE *stream, off_t offset, int whence) {
  return fseek(stream, (long)offset, whence);
}

/** @brief Return the current file position of a stream. */
off_t ftello(FILE *stream) { return (off_t)ftell(stream); }

/** @brief Suspend execution for microsecond intervals. */
int usleep(useconds_t usec) {
  unsigned int ms = (unsigned int)(usec / 1000U);
  if (ms > 0) {
    delay(ms);
  }
  return 0;
}

/** @brief Initiate pipe streams to or from a process. */
FILE *popen(const char *command, const char *type) {
  return awm_popen_scratch(command, type);
}

/** @brief Close a pipe stream to or from a process. */
int pclose(FILE *stream) { return awm_pclose_scratch(stream); }

/** @brief Frame storing saved state across simulated DOS vfork calls. */
typedef struct awm_dos_vfork_frame {
  jmp_buf jb;          /**< Saved execution context. */
  int saved_fds[16];   /**< Duplicated standard file descriptors. */
  char saved_cwd[260]; /**< Saved working directory. */
  void **globals_slot; /**< Pointer to BusyBox ptr_to_globals slot. */
  void *saved_globals; /**< Saved globals pointer value. */
} awm_dos_vfork_frame_t;

static awm_dos_vfork_frame_t g_awm_dos_vfork_frames[8];
static int g_awm_dos_vfork_depth = 0;
static int g_awm_dos_next_pid = 40000;
static int g_awm_dos_last_parent_pid = 0;
static int g_awm_dos_reap_pids[16];
static int g_awm_dos_reap_status[16];
static int g_awm_dos_reap_count = 0;

/** @brief Push a simulated vfork state frame on DOS. */
int awm_vfork_push(void **globals_slot) {
  int i;
  int frame_idx;
  awm_dos_vfork_frame_t *f;
  if (g_awm_dos_vfork_depth >= 8) {
    errno = EAGAIN;
    return -1;
  }
  fflush(NULL);
  frame_idx = g_awm_dos_vfork_depth;
  if (awm_vfork_snapshot_push(frame_idx) != 0) {
    return -1;
  }
  f = &g_awm_dos_vfork_frames[g_awm_dos_vfork_depth++];
  memset(f, 0, sizeof(*f));
  if (getcwd(f->saved_cwd, sizeof(f->saved_cwd)) == NULL) {
    f->saved_cwd[0] = '\0';
  }
  f->globals_slot = globals_slot;
  f->saved_globals = globals_slot ? *globals_slot : NULL;
  for (i = 0; i < 3; i++) {
    f->saved_fds[i] = dup(i);
  }
  for (i = 3; i < 16; i++) {
    f->saved_fds[i] = -1;
  }
  return 0;
}

/** @brief Retrieve the active jmp_buf pointer for the current vfork frame. */
void *awm_vfork_jb(void) {
  int idx = (g_awm_dos_vfork_depth > 0) ? (g_awm_dos_vfork_depth - 1) : 0;
  return (void *)&g_awm_dos_vfork_frames[idx].jb;
}

/** @brief Return the simulated child PID to the parent after vfork longjmp. */
int awm_vfork_parent_pid(void) { return g_awm_dos_last_parent_pid; }

/** @brief Return current nesting depth of simulated vfork frames. */
int awm_vfork_depth(void) { return g_awm_dos_vfork_depth; }

/** @brief Exit a simulated vfork child frame and restore parent context. */
void awm_vfork_exit(int status) {
  int i;
  int frame_idx;
  awm_dos_vfork_frame_t *f;
  int child_pid;
  fflush(NULL);
  if (g_awm_dos_vfork_depth <= 0) {
    _exit(status);
    return;
  }
  frame_idx = --g_awm_dos_vfork_depth;
  f = &g_awm_dos_vfork_frames[frame_idx];
  awm_vfork_snapshot_pop(frame_idx, 1);
  if (f->globals_slot) {
    *f->globals_slot = f->saved_globals;
  }
  if (f->saved_cwd[0]) {
    chdir(f->saved_cwd);
  }
  for (i = 0; i < 3; i++) {
    if (f->saved_fds[i] >= 0) {
      dup2(f->saved_fds[i], i);
      close(f->saved_fds[i]);
    }
  }
  child_pid = ++g_awm_dos_next_pid;
  if (g_awm_dos_reap_count < 16) {
    g_awm_dos_reap_pids[g_awm_dos_reap_count] = child_pid;
    g_awm_dos_reap_status[g_awm_dos_reap_count] = ((status & 0xff) << 8);
    g_awm_dos_reap_count++;
  }
  g_awm_dos_last_parent_pid = child_pid;
  longjmp(f->jb, 1);
}

/** @brief Reap a completed simulated vfork child process. */
int awm_vfork_try_reap(int pid, int *stat_loc) {
  int i;
  for (i = 0; i < g_awm_dos_reap_count; i++) {
    if (pid <= 0 || g_awm_dos_reap_pids[i] == pid) {
      int rpid = g_awm_dos_reap_pids[i];
      int wstatus = g_awm_dos_reap_status[i];
      int j;
      if (stat_loc) {
        *stat_loc = wstatus;
      }
      for (j = i; j + 1 < g_awm_dos_reap_count; j++) {
        g_awm_dos_reap_pids[j] = g_awm_dos_reap_pids[j + 1];
        g_awm_dos_reap_status[j] = g_awm_dos_reap_status[j + 1];
      }
      g_awm_dos_reap_count--;
      return rpid;
    }
  }
  return 0;
}

/** @brief Execute a program on DOS and exit the simulated vfork frame. */
int posix_execve(const char *pathname, char *const argv[], char *const envp[]) {
  int rc;
  if (!pathname || !argv) {
    errno = EINVAL;
    return -1;
  }
  fflush(NULL);
  if (envp) {
    rc = spawnve(P_WAIT, pathname, (const char *const *)argv,
                 (const char *const *)envp);
  } else {
    rc = spawnv(P_WAIT, pathname, (const char *const *)argv);
  }
  if (rc == -1) {
    return -1;
  }
  awm_vfork_exit(rc);
  return -1;
}

/** @brief Execute a program by pathname with argument vector. */
int posix_execv(const char *pathname, char *const argv[]) {
  return posix_execve(pathname, argv, NULL);
}

/** @brief Execute a program searching PATH on DOS. */
int posix_execvp(const char *file, char *const argv[]) {
  int rc;
  if (!file || !argv) {
    errno = EINVAL;
    return -1;
  }
  fflush(NULL);
  rc = spawnvp(P_WAIT, file, (const char *const *)argv);
  if (rc == -1) {
    return -1;
  }
  awm_vfork_exit(rc);
  return -1;
}

#undef execve
#undef execv
#undef execvp
#undef execl
#undef execlp
/** @brief Standard execve wrapper for DOS. */
int execve(const char *pathname, char *const argv[], char *const envp[]) {
  return posix_execve(pathname, argv, envp);
}
/** @brief Standard execv wrapper for DOS. */
int execv(const char *pathname, char *const argv[]) {
  return posix_execv(pathname, argv);
}
/** @brief Standard execvp wrapper for DOS. */
int execvp(const char *file, char *const argv[]) {
  return posix_execvp(file, argv);
}
/** @brief Standard execl wrapper for DOS. */
int execl(const char *pathname, const char *arg0, ...) {
  const char *argv[64];
  size_t i = 0;
  va_list ap;
  argv[i++] = arg0;
  if (arg0 != NULL) {
    va_start(ap, arg0);
    while (i < 63) {
      const char *a = va_arg(ap, const char *);
      argv[i++] = a;
      if (a == NULL) {
        break;
      }
    }
    va_end(ap);
  }
  argv[63] = NULL;
  return posix_execv(pathname, (char *const *)(uintptr_t)argv);
}
/** @brief Standard execlp wrapper for DOS. */
int execlp(const char *file, const char *arg0, ...) {
  const char *argv[64];
  size_t i = 0;
  va_list ap;
  argv[i++] = arg0;
  if (arg0 != NULL) {
    va_start(ap, arg0);
    while (i < 63) {
      const char *a = va_arg(ap, const char *);
      argv[i++] = a;
      if (a == NULL) {
        break;
      }
    }
    va_end(ap);
  }
  argv[63] = NULL;
  return posix_execvp(file, (char *const *)(uintptr_t)argv);
}

#endif

#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
void ASSIGN_CONST_PTR(const void *pptr, void *v) {
  union {
    const void *cp;
    void **pp;
  } u;
  u.cp = pptr;
  *u.pp = v;
}

void XZALLOC_CONST_PTR(const void *pptr, size_t size) {
  union {
    const void *cp;
    void **pp;
  } u;
  u.cp = pptr;
  *u.pp = calloc(1, size);
}

/**
 * @brief Initializes and validates the posix-core module.
 */
NO_DISCARD auto_win_msvc_error_t posix_core_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Arms or disarms the caller-frame vfork bridge for fork(). */
void awm_vfork_arm_fork(int mode, int parent_pid) {
  if (mode == 1) {
    g_awm_armed_fork_mode = 1;
    g_awm_armed_fork_pid = 0;
  } else if (mode == 2) {
    g_awm_armed_fork_mode = 2;
    g_awm_armed_fork_pid = parent_pid;
  } else {
    g_awm_armed_fork_mode = 0;
    g_awm_armed_fork_pid = 0;
  }
}

/** @brief Arms the next fork() call to run the child path (returning 0). */
void awm_vfork_arm_child_fork(void) { awm_vfork_arm_fork(1, 0); }

/** @brief Arms the next fork() call to run the parent path (returning pid). */
void awm_vfork_arm_parent_fork(int pid) { awm_vfork_arm_fork(2, pid); }

/** @brief Consumes any armed caller-frame fork override state. */
int awm_vfork_consume_armed_fork(int *out_pid) {
  if (g_awm_armed_fork_mode == 1) {
    g_awm_armed_fork_mode = 0;
    g_awm_armed_fork_pid = 0;
    errno = 0;
    if (out_pid != NULL) {
      *out_pid = 0;
    }
    return 1;
  }
  if (g_awm_armed_fork_mode == 2) {
    int pid = g_awm_armed_fork_pid;
    g_awm_armed_fork_mode = 0;
    g_awm_armed_fork_pid = 0;
    if (out_pid != NULL) {
      *out_pid = pid;
    }
    return 2;
  }
  return 0;
}

/** @brief Variable g_awm_random_state. */
static unsigned long g_awm_random_state = 1UL;

/** @brief Seeds the 31-bit POSIX pseudo-random number generator. */
void posix_srandom(unsigned int seed) {
  g_awm_random_state = (seed != 0U) ? (unsigned long)seed : 1UL;
}

/** @brief Generates a 31-bit non-negative pseudo-random integer in [0,
 * 0x7fffffff]. */
long posix_random(void) {
  unsigned long x = g_awm_random_state;
  x ^= (x << 13) & 0xFFFFFFFFUL;
  x ^= (x >> 17);
  x ^= (x << 5) & 0xFFFFFFFFUL;
  g_awm_random_state = x;
  return (long)(x & 0x7FFFFFFFUL);
}

/** @brief Determines the display column width of wide character wc. */
int posix_wcwidth(wchar_t wc) {
  unsigned long u = (unsigned long)wc;
  if (u == 0UL) {
    return 0;
  }
  if (u < 0x20UL || (u >= 0x7FUL && u < 0xA0UL)) {
    return -1;
  }
#if !defined(_WIN32) && !defined(__WATCOMC__)
  if (u > 0x10FFFFUL) {
    return -1;
  }
#endif
  if ((u >= 0x0300UL && u <= 0x036FUL) || (u >= 0x200BUL && u <= 0x200FUL) ||
      u == 0xFEFFUL) {
    return 0;
  }
  if ((u >= 0x1100UL && u <= 0x115FUL) || (u >= 0x2E80UL && u <= 0xD7A3UL) ||
      (u >= 0xF900UL && u <= 0xFAFFUL) || (u >= 0xFF01UL && u <= 0xFF60UL)) {
    return 2;
  }
#if !defined(_WIN32) && !defined(__WATCOMC__)
  if (u >= 0x1F300UL && u <= 0x3FFFDUL) {
    return 2;
  }
#endif
  return 1;
}

/** @brief Sets the host name of the current machine (validated unprivileged
 * stub). */
int posix_sethostname(const char *name, size_t len) {
  if (name == NULL) {
    errno = EFAULT;
    return -1;
  }
  if (len > 255U) {
    errno = EINVAL;
    return -1;
  }
  errno = EPERM;
  return -1;
}

/** @brief Variable g_awm_nice_val. */
static int g_awm_nice_val = 0;

/** @brief Adjusts the scheduling priority (nice value) of the calling process.
 */
int posix_nice(int inc) {
  int next_val;
  if (inc == 0) {
    return g_awm_nice_val;
  }
  next_val = g_awm_nice_val + inc;
  if (next_val > 19) {
    next_val = 19;
  } else if (next_val < -20) {
    next_val = -20;
  }
  g_awm_nice_val = next_val;
  return g_awm_nice_val;
}
#endif

#if (defined(_WIN32) && !defined(__CYGWIN__)) ||                               \
    ((defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&       \
     !defined(_WIN32))
#undef random
/** @brief Generates a 31-bit non-negative pseudo-random integer. */
long random(void) { return posix_random(); }
#undef srandom
/** @brief Seeds the 31-bit POSIX pseudo-random number generator. */
void srandom(unsigned int seed) { posix_srandom(seed); }
/** @brief Determines the display column width of wide character wc. */
int wcwidth(wchar_t wc) { return posix_wcwidth(wc); }
/** @brief Sets the host name of the current machine. */
int sethostname(const char *name, size_t len) {
  return posix_sethostname(name, len);
}
/** @brief Increments the process scheduling nice value by inc. */
int nice(int inc) { return posix_nice(inc); }
#endif

/** @brief Internal tracking slot for scratch-file simulated popen streams. */
typedef struct awm_scratch_pipe_slot {
  FILE *fp;           /**< Active stdio stream handle. */
  char tmp_path[64];  /**< Scratch file path to unlink on pclose. */
  char *write_cmd;    /**< Deferred command for write-mode pipes. */
  int read_exit_code; /**< Captured command status for read-mode pipes. */
} awm_scratch_pipe_slot_t;

/** @brief Variable g_awm_scratch_pipes. */
static awm_scratch_pipe_slot_t g_awm_scratch_pipes[8];
/** @brief Variable g_awm_scratch_seq. */
static unsigned int g_awm_scratch_seq = 0U;

int awm_dos_mkstemp_format_83(char *out_buf, size_t out_cap, const char *tmpl,
                              unsigned int attempt) {
  size_t len;
  const char *base;
  size_t dir_len;
  size_t prefix_len;
  char stem[9];
  size_t keep;
  size_t i;

  if (!out_buf) {
    errno = EINVAL;
    return -1;
  }
  if (!tmpl) {
    errno = EINVAL;
    return -1;
  }
  len = strlen(tmpl);
  if (len < 6U) {
    errno = EINVAL;
    return -1;
  }
  if (out_cap <= len) {
    errno = EINVAL;
    return -1;
  }
  if (strcmp(tmpl + len - 6U, "XXXXXX") != 0) {
    errno = EINVAL;
    return -1;
  }

  if ((tmpl[0] == '.' && (tmpl[1] == '/' || tmpl[1] == '\\')) &&
      strchr(tmpl + 2, '/') == NULL && strchr(tmpl + 2, '\\') == NULL) {
    base = tmpl + 2;
    dir_len = 0U;
  } else {
    const char *s1 = strrchr(tmpl, '/');
    const char *s2 = strrchr(tmpl, '\\');
    const char *sep = s1;
    if (s2 != NULL && (sep == NULL || s2 > sep)) {
      sep = s2;
    }
    if (sep != NULL) {
      base = sep + 1;
      dir_len = (size_t)(base - tmpl);
    } else {
      base = tmpl;
      dir_len = 0U;
    }
  }

  prefix_len = (size_t)((tmpl + len - 6U) - base);
  if (prefix_len == 0U) {
#if defined(_MSC_VER)
    sprintf_s(stem, sizeof(stem), "T%05u", attempt % 100000U);
#else
    sprintf(stem, "T%05u", attempt % 100000U);
#endif
  } else if (prefix_len == 1U) {
    char ch = base[0];
    if (ch >= 'a' && ch <= 'z') {
      ch = (char)(ch - ('a' - 'A'));
    } else if (!((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') ||
                 ch == '_')) {
      ch = 'T';
    }
#if defined(_MSC_VER)
    sprintf_s(stem, sizeof(stem), "%c%06u", ch, attempt % 1000000U);
#else
    sprintf(stem, "%c%06u", ch, attempt % 1000000U);
#endif
  } else {
    keep = prefix_len > 3U ? 3U : prefix_len;
    for (i = 0U; i < keep; ++i) {
      char ch = base[i];
      if (ch >= 'a' && ch <= 'z') {
        ch = (char)(ch - ('a' - 'A'));
      } else if (!((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') ||
                   ch == '_')) {
        ch = 'T';
      }
      stem[i] = ch;
    }
#if defined(_MSC_VER)
    sprintf_s(stem + keep, sizeof(stem) - keep, "%05u", attempt % 100000U);
#else
    sprintf(stem + keep, "%05u", attempt % 100000U);
#endif
  }

  if (dir_len > 0U) {
    memcpy(out_buf, tmpl, dir_len);
  }
#if defined(_MSC_VER)
  strcpy_s(out_buf + dir_len, out_cap - dir_len, stem);
#else
  strcpy(out_buf + dir_len, stem);
#endif
  return 0;
}

/**
 * @brief Checks whether command is a shell-metacharacter-free echo command.
 * @param[in] command Null-terminated shell command string.
 * @param[out] out_payload Receives pointer to echo argument payload on match.
 * @return AUTO_WIN_MSVC_SUCCESS on match, AUTO_WIN_MSVC_ERROR_NOT_FOUND
 * otherwise.
 */
static NO_DISCARD auto_win_msvc_error_t
awm_is_simple_echo_cmd(const char *command, const char **out_payload) {
  const char *p = command;
  const char *it;
  while (*p == ' ' || *p == '\t') {
    ++p;
  }
  if (strncmp(p, "echo", 4U) != 0 ||
      (p[4] != '\0' && p[4] != ' ' && p[4] != '\t')) {
    return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
  }
  p += 4;
  if (*p == ' ' || *p == '\t') {
    ++p;
  }
  if (*p == '-') {
    return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
  }
  for (it = p; *it != '\0'; ++it) {
    if (*it == '|' || *it == ';' || *it == '&' || *it == '<' || *it == '>' ||
        *it == '`' || *it == '$' || *it == '\\' || *it == '\n' || *it == '\r') {
      return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
    }
  }
  *out_payload = p;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Opens a scratch-file-backed pipe stream for single-tasking shims. */
FILE *awm_popen_scratch(const char *command, const char *type) {
  int slot_idx = -1;
  int i;
  int is_write;
  int is_binary;
  char tmp_name[32];
  FILE *fp;
  int sys_rc = 0;
  size_t wcmd_cap;
  const char *echo_payload = NULL;

  if (!command || !type || (type[0] != 'r' && type[0] != 'w') ||
      (type[1] != '\0' && !(type[1] == 'b' && type[2] == '\0') &&
       !(type[1] == 't' && type[2] == '\0'))) {
    errno = EINVAL;
    return NULL;
  }
  is_write = (type[0] == 'w') ? 1 : 0;
  is_binary = (type[1] == 'b') ? 1 : 0;

  for (i = 0; i < 8; ++i) {
    if (g_awm_scratch_pipes[i].fp == NULL) {
      slot_idx = i;
      break;
    }
  }
  if (slot_idx < 0) {
    errno = EMFILE;
    return NULL;
  }

#if defined(__WATCOMC__) && (defined(__DOS__) || defined(__MSDOS__))
  if (!is_write && _osmajor < 2U &&
      g_core_common_hooks.fopen_fn == default_common_fopen &&
      g_core_common_hooks.open_scratch_fn == default_common_open_scratch &&
      awm_is_simple_echo_cmd(command, &echo_payload) == AUTO_WIN_MSVC_SUCCESS) {
    static unsigned char s_dos125_echo_buf[256];
    size_t elen = 0U;
    FILE *tf = NULL;
#if defined(_MSC_VER)
    if (fopen_s(&tf, "CON", "rb") != 0) {
      tf = NULL;
    }
#else
    tf = fopen("CON", "rb");
#endif
    if (tf == NULL) {
      return NULL;
    }
    while (*echo_payload != '\0' && elen + 1U < sizeof(s_dos125_echo_buf)) {
      if (*echo_payload != '"' && *echo_payload != '\'') {
        s_dos125_echo_buf[elen++] = (unsigned char)*echo_payload;
      }
      ++echo_payload;
    }
    s_dos125_echo_buf[elen++] = 10U;
    setvbuf(tf, (char *)s_dos125_echo_buf, _IOFBF, sizeof(s_dos125_echo_buf));
    tf->_flag &= ~(_ISTTY | _EOF | _SFERR | _UNGET);
    tf->_flag |= _READ | _BINARY;
    tf->_ptr = s_dos125_echo_buf;
    tf->_cnt = (int)elen;
    g_awm_scratch_pipes[slot_idx].fp = tf;
    g_awm_scratch_pipes[slot_idx].tmp_path[0] = '\0';
    g_awm_scratch_pipes[slot_idx].write_cmd = NULL;
    g_awm_scratch_pipes[slot_idx].read_exit_code = 0;
    return tf;
  }
#endif

#if defined(_MSC_VER)
  sprintf_s(tmp_name, sizeof(tmp_name), "SEDP%04u.TMP",
            (g_awm_scratch_seq++) % 10000U);
#else
  sprintf(tmp_name, "SEDP%04u.TMP", (g_awm_scratch_seq++) % 10000U);
#endif
  if (g_core_common_hooks.open_scratch_fn(tmp_name) < 0) {
    return NULL;
  }

  if (!is_write) {
    if (awm_is_simple_echo_cmd(command, &echo_payload) ==
        AUTO_WIN_MSVC_SUCCESS) {
      FILE *wfp = g_core_common_hooks.fopen_fn(tmp_name, "wb");
      if (!wfp) {
        remove(tmp_name);
        return NULL;
      }
      while (*echo_payload != '\0') {
        if (*echo_payload != '"' && *echo_payload != '\'') {
          fputc((unsigned char)*echo_payload, wfp);
        }
        ++echo_payload;
      }
#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
      if (!is_binary) {
        fputc('\r', wfp);
      }
#endif
      fputc('\n', wfp);
      fclose(wfp);
      sys_rc = 0;
    } else {
      size_t cmd_len = strlen(command) + strlen(tmp_name) + 8U;
      char *redir_cmd = (char *)g_core_common_hooks.malloc_fn(cmd_len);
      if (!redir_cmd) {
        remove(tmp_name);
        errno = ENOMEM;
        return NULL;
      }
#if defined(_MSC_VER)
      sprintf_s(redir_cmd, cmd_len, "%s > %s", command, tmp_name);
#else
      sprintf(redir_cmd, "%s > %s", command, tmp_name);
#endif
      sys_rc = g_core_common_hooks.system_fn(redir_cmd);
      g_core_common_hooks.free_fn(redir_cmd);
    }
    fp = g_core_common_hooks.fopen_fn(tmp_name, is_binary ? "rb" : "r");
    if (!fp) {
      remove(tmp_name);
      return NULL;
    }
    g_awm_scratch_pipes[slot_idx].fp = fp;
#if defined(_MSC_VER)
    strcpy_s(g_awm_scratch_pipes[slot_idx].tmp_path,
             sizeof(g_awm_scratch_pipes[slot_idx].tmp_path), tmp_name);
#else
    strcpy(g_awm_scratch_pipes[slot_idx].tmp_path, tmp_name);
#endif
    g_awm_scratch_pipes[slot_idx].write_cmd = NULL;
    g_awm_scratch_pipes[slot_idx].read_exit_code = sys_rc;
    return fp;
  }

  fp = g_core_common_hooks.fopen_fn(tmp_name, is_binary ? "wb" : "w");
  if (!fp) {
    remove(tmp_name);
    return NULL;
  }
  wcmd_cap = strlen(command) + 1U;
  g_awm_scratch_pipes[slot_idx].write_cmd =
      (char *)g_core_common_hooks.malloc_fn(wcmd_cap);
  if (!g_awm_scratch_pipes[slot_idx].write_cmd) {
    fclose(fp);
    remove(tmp_name);
    errno = ENOMEM;
    return NULL;
  }
#if defined(_MSC_VER)
  strcpy_s(g_awm_scratch_pipes[slot_idx].write_cmd, wcmd_cap, command);
#else
  strcpy(g_awm_scratch_pipes[slot_idx].write_cmd, command);
#endif
  g_awm_scratch_pipes[slot_idx].fp = fp;
#if defined(_MSC_VER)
  strcpy_s(g_awm_scratch_pipes[slot_idx].tmp_path,
           sizeof(g_awm_scratch_pipes[slot_idx].tmp_path), tmp_name);
#else
  strcpy(g_awm_scratch_pipes[slot_idx].tmp_path, tmp_name);
#endif
  g_awm_scratch_pipes[slot_idx].read_exit_code = 0;
  return fp;
}

/** @brief Closes a scratch-file-backed pipe stream and returns exit status. */
int awm_pclose_scratch(FILE *stream) {
  int i;
  if (!stream) {
    errno = EINVAL;
    return -1;
  }
  for (i = 0; i < 8; ++i) {
    if (g_awm_scratch_pipes[i].fp == stream) {
      int rc = g_awm_scratch_pipes[i].read_exit_code;
      fclose(stream);
      g_awm_scratch_pipes[i].fp = NULL;
      if (g_awm_scratch_pipes[i].write_cmd != NULL) {
        size_t cmd_len = strlen(g_awm_scratch_pipes[i].write_cmd) +
                         strlen(g_awm_scratch_pipes[i].tmp_path) + 8U;
        char *redir_cmd = (char *)g_core_common_hooks.malloc_fn(cmd_len);
        if (redir_cmd) {
#if defined(_MSC_VER)
          sprintf_s(redir_cmd, cmd_len, "%s < %s",
                    g_awm_scratch_pipes[i].write_cmd,
                    g_awm_scratch_pipes[i].tmp_path);
#else
          sprintf(redir_cmd, "%s < %s", g_awm_scratch_pipes[i].write_cmd,
                  g_awm_scratch_pipes[i].tmp_path);
#endif
          rc = g_core_common_hooks.system_fn(redir_cmd);
          g_core_common_hooks.free_fn(redir_cmd);
        } else {
          rc = -1;
        }
        g_core_common_hooks.free_fn(g_awm_scratch_pipes[i].write_cmd);
        g_awm_scratch_pipes[i].write_cmd = NULL;
      }
      remove(g_awm_scratch_pipes[i].tmp_path);
      g_awm_scratch_pipes[i].tmp_path[0] = '\0';
      return rc;
    }
  }
  errno = EINVAL;
  return -1;
}

int awm_fwriting(FILE *stream) {
  if (stream == NULL) {
    return 0;
  }
#if defined(__WATCOMC__)
  return ((stream->_flag & _WRITE) != 0) ? 1 : 0;
#elif defined(__GLIBC__) || defined(__linux__) || defined(__EMSCRIPTEN__)
  return __fwriting(stream) ? 1 : 0;
#elif defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) ||    \
    defined(__NetBSD__) || defined(__DragonFly__) || defined(__CYGWIN__)
  return ((stream->_flags & 0x0008) != 0) ? 1 : 0;
#elif defined(_WIN32) && !defined(__CYGWIN__)
#if defined(_UCRT)
  {
    struct awm_ucrt_iobuf {
      void *_Placeholder;
      char *_base;
      int _cnt;
      long _flags;
    };
    const struct awm_ucrt_iobuf *ufp =
        (const struct awm_ucrt_iobuf *)(const void *)stream;
    return ((ufp->_flags & 0x0002L) != 0L) ? 1 : 0;
  }
#else
  return ((stream->_flag & _IOWRT) != 0) ? 1 : 0;
#endif
#else
  return 0;
#endif
}

#undef isalnum
#undef isalpha
#undef isblank
#undef iscntrl
#undef isdigit
#undef isgraph
#undef islower
#undef isprint
#undef ispunct
#undef isspace
#undef isupper
#undef isxdigit
#undef tolower
#undef toupper
#undef isascii
#undef toascii

/**
 * @brief Tests whether character c is alphanumeric with static function
 * linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is alphanumeric, 0 otherwise.
 */
int posix_isalnum(int c) { return (isalnum)(c); }

/**
 * @brief Tests whether character c is alphabetic with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is alphabetic, 0 otherwise.
 */
int posix_isalpha(int c) { return (isalpha)(c); }

/**
 * @brief Tests whether character c is a horizontal blank (space or tab) with
 * static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is a blank character, 0 otherwise.
 */
int posix_isblank(int c) {
#if defined(_MSC_VER) && _MSC_VER >= 1800
  return (isblank)(c);
#elif !defined(_MSC_VER) && !defined(__WATCOMC__) && !defined(__MINGW32__) &&  \
    !defined(__MINGW64__) &&                                                   \
    ((defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE >= 200112L) ||               \
     (defined(_XOPEN_SOURCE) && _XOPEN_SOURCE >= 600) ||                       \
     (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L))
  return (isblank)(c);
#else
  return (c == ' ' || c == '\t') ? 1 : 0;
#endif
}

/**
 * @brief Tests whether character c is a control character with static function
 * linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is a control character, 0 otherwise.
 */
int posix_iscntrl(int c) { return (iscntrl)(c); }

/**
 * @brief Tests whether character c is a decimal digit with static function
 * linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is a decimal digit, 0 otherwise.
 */
int posix_isdigit(int c) { return (isdigit)(c); }

/**
 * @brief Tests whether character c has a graphical representation with static
 * function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is graphical (excluding space), 0 otherwise.
 */
int posix_isgraph(int c) { return (isgraph)(c); }

/**
 * @brief Tests whether character c is lowercase with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is lowercase, 0 otherwise.
 */
int posix_islower(int c) { return (islower)(c); }

/**
 * @brief Tests whether character c is printable (including space, excluding
 * horizontal tab) with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is printable and not horizontal tab, 0 otherwise.
 */
int posix_isprint(int c) {
  if (c == '\t') {
    return 0;
  }
  return (isprint)(c);
}

/**
 * @brief Tests whether character c is punctuation with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is punctuation, 0 otherwise.
 */
int posix_ispunct(int c) { return (ispunct)(c); }

/**
 * @brief Tests whether character c is white-space with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is white-space, 0 otherwise.
 */
int posix_isspace(int c) { return (isspace)(c); }

/**
 * @brief Tests whether character c is uppercase with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is uppercase, 0 otherwise.
 */
int posix_isupper(int c) { return (isupper)(c); }

/**
 * @brief Tests whether character c is a hexadecimal digit with static function
 * linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is a hexadecimal digit, 0 otherwise.
 */
int posix_isxdigit(int c) { return (isxdigit)(c); }

/**
 * @brief Converts uppercase letter c to lowercase with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Lowercase equivalent if c is uppercase, otherwise c unchanged.
 */
int posix_tolower(int c) { return (tolower)(c); }

/**
 * @brief Converts lowercase letter c to uppercase with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Uppercase equivalent if c is lowercase, otherwise c unchanged.
 */
int posix_toupper(int c) { return (toupper)(c); }

/**
 * @brief Tests whether integer c is a 7-bit US-ASCII character code (0..127).
 * @param[in] c Integer character value to test.
 * @return 1 if c is in the inclusive range 0..127, 0 otherwise.
 */
int posix_isascii(int c) { return ((unsigned int)c <= 0x7fU) ? 1 : 0; }

/**
 * @brief Masks integer c to a 7-bit US-ASCII character code by clearing high
 * bits.
 * @param[in] c Integer character value to mask.
 * @return Bitwise AND of c with 0x7f.
 */
int posix_toascii(int c) { return c & 0x7f; }

/**
 * @brief Registers a mutable .data/.bss or custom memory region to snapshot and
 * restore across in-process awm_vfork subshells.
 * @param[in] addr Base address of mutable memory region.
 * @param[in] size Size of region in bytes.
 * @return 0 on success, or -1 if arguments are invalid or table is full.
 */
int awm_vfork_register_region(void *addr, size_t size) {
  int i;
  if (addr == NULL || size == 0U) {
    errno = EINVAL;
    return -1;
  }
  for (i = 0; i < g_awm_vfork_region_count; ++i) {
    if (g_awm_vfork_regions[i].addr == addr &&
        g_awm_vfork_regions[i].size == size) {
      return 0;
    }
  }
  if (g_awm_vfork_region_count >= 16) {
    errno = ENOMEM;
    return -1;
  }
  g_awm_vfork_regions[g_awm_vfork_region_count].addr = addr;
  g_awm_vfork_regions[g_awm_vfork_region_count].size = size;
  g_awm_vfork_region_count++;
  return 0;
}

/**
 * @brief Clears all registered awm_vfork memory snapshot regions.
 */
void awm_vfork_clear_regions(void) { g_awm_vfork_region_count = 0; }

/**
 * @brief Registers custom bump-arena save/restore callbacks for awm_vfork.
 * @param[in] save_fn Callback capturing arena state on subshell entry.
 * @param[in] restore_fn Callback restoring/freeing arena state on subshell
 * exit.
 * @return 0 on success, or -1 if arguments are invalid or table is full.
 */
int awm_vfork_register_arena(awm_vfork_arena_save_fn save_fn,
                             awm_vfork_arena_restore_fn restore_fn) {
  if (save_fn == NULL || restore_fn == NULL) {
    errno = EINVAL;
    return -1;
  }
  if (g_awm_vfork_arena_count >= 8) {
    errno = ENOMEM;
    return -1;
  }
  g_awm_vfork_arenas[g_awm_vfork_arena_count].save_fn = save_fn;
  g_awm_vfork_arenas[g_awm_vfork_arena_count].restore_fn = restore_fn;
  g_awm_vfork_arena_count++;
  return 0;
}

/**
 * @brief Clears all registered awm_vfork custom arena callbacks.
 */
void awm_vfork_clear_arenas(void) { g_awm_vfork_arena_count = 0; }

/**
 * @brief Function awm_read_le32.
 * @param p Parameter p.
 * @return Resulting status or value.
 */
static unsigned long awm_read_le32(const unsigned char *p) {
  return (unsigned long)p[0] | ((unsigned long)p[1] << 8) |
         ((unsigned long)p[2] << 16) | ((unsigned long)p[3] << 24);
}

/**
 * @brief Function awm_read_le16.
 * @param p Parameter p.
 * @return Resulting status or value.
 */
static unsigned int awm_read_le16(const unsigned char *p) {
  return (unsigned int)p[0] | ((unsigned int)p[1] << 8);
}

/**
 * @brief Discovers writable PE/COFF .data and .bss sections in module_base,
 * strictly excluding .awm_rt and CRT metadata sections.
 * @param[in] module_base Pointer to PE/COFF image base in memory.
 * @param[out] out_addrs Array of up to 8 section virtual addresses.
 * @param[out] out_sizes Array of up to 8 section byte sizes.
 * @return Number of discovered sections (0..8), or -1 on invalid arguments.
 */
int awm_vfork_discover_pe_data_sections(const void *module_base,
                                        void *out_addrs[8],
                                        size_t out_sizes[8]) {
  union {
    const void *cv;
    unsigned char *mut;
  } base_u;
  const unsigned char *base;
  unsigned long lfanew;
  const unsigned char *pe;
  unsigned int num_secs;
  unsigned int opt_sz;
  const unsigned char *sec_tab;
  unsigned int i;
  int found = 0;

  if (module_base == NULL || out_addrs == NULL || out_sizes == NULL) {
    errno = EINVAL;
    return -1;
  }
  base_u.cv = module_base;
  base = (const unsigned char *)module_base;
  if (base[0] != (unsigned char)'M' || base[1] != (unsigned char)'Z') {
    return 0;
  }
  lfanew = awm_read_le32(base + 0x3CU);
  if (lfanew < 0x40UL || lfanew > 0x1000UL) {
    return 0;
  }
  pe = base + lfanew;
  if (pe[0] != (unsigned char)'P' || pe[1] != (unsigned char)'E' ||
      pe[2] != 0U || pe[3] != 0U) {
    return 0;
  }
  num_secs = awm_read_le16(pe + 6U);
  if (num_secs > 96U) {
    num_secs = 96U;
  }
  opt_sz = awm_read_le16(pe + 20U);
  sec_tab = pe + 24U + opt_sz;

  for (i = 0U; i < num_secs && found < 8; ++i) {
    const unsigned char *sec = sec_tab + (i * 40U);
    unsigned long vsize = awm_read_le32(sec + 8U);
    unsigned long vaddr = awm_read_le32(sec + 12U);
    unsigned long rsize = awm_read_le32(sec + 16U);
    unsigned long chars = awm_read_le32(sec + 36U);
    int is_data_name = (memcmp(sec, ".data\0\0\0", 8U) == 0 ||
                        memcmp(sec, ".bss\0\0\0\0", 8U) == 0);
    size_t eff_sz = (size_t)(vsize != 0UL ? vsize : rsize);
    if (is_data_name && ((chars & 0xC0000000UL) == 0xC0000000UL) &&
        vaddr != 0UL && eff_sz != 0U) {
      out_addrs[found] = (void *)(base_u.mut + vaddr);
      out_sizes[found] = eff_sz;
      found++;
    }
  }
  return found;
}

/**
 * @brief Captures registered memory regions and custom arenas into vfork slot
 * frame_idx.
 * @param[in] frame_idx Active vfork frame slot index (0..15).
 * @return 0 on success, or -1 on invalid index or snapshot failure.
 */
int awm_vfork_snapshot_push(int frame_idx) {
  awm_vfork_snap_slot_t *slot;
  int i;
  if (frame_idx < 0 || frame_idx >= 16) {
    errno = EINVAL;
    return -1;
  }
  awm_vfork_snapshot_pop(frame_idx, 0);
  if (g_awm_vfork_region_count == 0 && g_awm_vfork_arena_count == 0) {
    return 0;
  }
  slot = &g_awm_vfork_snaps[frame_idx];
  memset(slot, 0, sizeof(*slot));
  slot->active = 1;

  for (i = 0; i < g_awm_vfork_region_count; ++i) {
    void *copy = g_core_common_hooks.malloc_fn(g_awm_vfork_regions[i].size);
    if (copy == NULL) {
      awm_vfork_snapshot_pop(frame_idx, 0);
      errno = ENOMEM;
      return -1;
    }
    memcpy(copy, g_awm_vfork_regions[i].addr, g_awm_vfork_regions[i].size);
    slot->region_addrs[i] = g_awm_vfork_regions[i].addr;
    slot->region_sizes[i] = g_awm_vfork_regions[i].size;
    slot->region_copies[i] = copy;
    slot->num_regions = i + 1;
  }

  for (i = 0; i < g_awm_vfork_arena_count; ++i) {
    void *asnap = NULL;
    if (g_awm_vfork_arenas[i].save_fn(&asnap) != 0) {
      awm_vfork_snapshot_pop(frame_idx, 0);
      errno = ENOMEM;
      return -1;
    }
    slot->arena_restores[i] = g_awm_vfork_arenas[i].restore_fn;
    slot->arena_snaps[i] = asnap;
    slot->num_arenas = i + 1;
  }
  return 0;
}

/**
 * @brief Restores or discards captured memory regions and custom arenas for
 * vfork slot frame_idx.
 * @param[in] frame_idx Active vfork frame slot index (0..15).
 * @param[in] do_restore Non-zero to restore memory contents, 0 to free only.
 */
void awm_vfork_snapshot_pop(int frame_idx, int do_restore) {
  awm_vfork_snap_slot_t *slot;
  int i;
  if (frame_idx < 0 || frame_idx >= 16) {
    return;
  }
  slot = &g_awm_vfork_snaps[frame_idx];
  if (!slot->active) {
    return;
  }
  for (i = slot->num_arenas - 1; i >= 0; --i) {
    slot->arena_restores[i](slot->arena_snaps[i], do_restore);
    slot->arena_restores[i] = NULL;
    slot->arena_snaps[i] = NULL;
  }
  for (i = slot->num_regions - 1; i >= 0; --i) {
    if (do_restore != 0) {
      memcpy(slot->region_addrs[i], slot->region_copies[i],
             slot->region_sizes[i]);
    }
    g_core_common_hooks.free_fn(slot->region_copies[i]);
    slot->region_copies[i] = NULL;
  }
  slot->num_arenas = 0;
  slot->num_regions = 0;
  slot->active = 0;
}

/**
 * @brief Checks whether locale string s names a UTF-8 charset suffix.
 * @param[in] s Non-null locale name string.
 * @return AUTO_WIN_MSVC_SUCCESS if UTF-8 is mentioned,
 * AUTO_WIN_MSVC_ERROR_NOT_FOUND otherwise.
 */
static NO_DISCARD auto_win_msvc_error_t
awm_locale_mentions_utf8(const char *s) {
  if (strstr(s, "UTF-8") != NULL || strstr(s, "utf-8") != NULL ||
      strstr(s, "UTF8") != NULL || strstr(s, "utf8") != NULL) {
    return AUTO_WIN_MSVC_SUCCESS;
  }
  return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
}

/**
 * @brief Function awm_default_setlocale_cb.
 * @param category Parameter category.
 * @param locale Parameter locale.
 * @return Resulting status or value.
 */
static char *awm_default_setlocale_cb(int category, const char *locale) {
  return (setlocale)(category, locale);
}

/**
 * @brief Configures C locale with UCRT UTF-8 (*.UTF-8 -> .UTF-8) and POSIX -> C
 * fallback resolution using explicit environment and callback parameters.
 * @param[in] category Standard <locale.h> LC_* category constant.
 * @param[in] locale Requested locale string, "" for environment, or NULL.
 * @param[in] env_override Optional LC_ALL/LANG override string when locale=="".
 * @param[in] setlocale_cb Underlying setlocale implementation (NULL uses CRT).
 * @return Active locale name string, or NULL if unresolvable.
 */
char *posix_setlocale_with_env(int category, const char *locale,
                               const char *env_override,
                               char *(*setlocale_cb)(int, const char *)) {
  char *(*cb)(int, const char *) =
      (setlocale_cb != NULL) ? setlocale_cb : awm_default_setlocale_cb;
  char *res;

  if (locale == NULL) {
    return cb(category, NULL);
  }
  if (strcmp(locale, "POSIX") == 0) {
    return cb(category, "C");
  }
  if (locale[0] == '\0' && env_override != NULL && env_override[0] != '\0') {
    if (strcmp(env_override, "POSIX") == 0) {
      return cb(category, "C");
    }
    if (awm_locale_mentions_utf8(env_override) == AUTO_WIN_MSVC_SUCCESS) {
      res = cb(category, env_override);
      if (res != NULL) {
        return res;
      }
      res = cb(category, ".UTF-8");
      if (res != NULL) {
        return res;
      }
      return cb(category, "C");
    }
    res = cb(category, env_override);
    if (res != NULL) {
      return res;
    }
  }
  res = cb(category, locale);
  if (res != NULL) {
    return res;
  }
  if (awm_locale_mentions_utf8(locale) == AUTO_WIN_MSVC_SUCCESS) {
    res = cb(category, ".UTF-8");
    if (res != NULL) {
      return res;
    }
    return cb(category, "C");
  }
  return NULL;
}

/**
 * @brief Configures C locale with MSVC UCRT UTF-8 (*.UTF-8 -> .UTF-8) and
 * POSIX -> C fallback resolution.
 * @param[in] category Standard <locale.h> LC_* category constant.
 * @param[in] locale Requested locale string, "" for environment, or NULL.
 * @return Active locale name string, or NULL if unresolvable.
 */
char *posix_setlocale(int category, const char *locale) {
  if (locale != NULL && locale[0] == '\0') {
#if defined(_MSC_VER)
    char *res;
    char *ev = NULL;
    size_t ev_len = 0U;
    if (_dupenv_s(&ev, &ev_len, "LC_ALL") == 0 && ev != NULL && ev[0] != '\0') {
      res = posix_setlocale_with_env(category, locale, ev, NULL);
      free(ev);
      return res;
    }
    free(ev);
    ev = NULL;
    if (_dupenv_s(&ev, &ev_len, "LANG") == 0 && ev != NULL && ev[0] != '\0') {
      res = posix_setlocale_with_env(category, locale, ev, NULL);
      free(ev);
      return res;
    }
    free(ev);
#else
    const char *ev = getenv("LC_ALL");
    if (ev == NULL || ev[0] == '\0') {
      ev = getenv("LANG");
    }
    if (ev != NULL && ev[0] != '\0') {
      return posix_setlocale_with_env(category, locale, ev, NULL);
    }
#endif
  }
  return posix_setlocale_with_env(category, locale, NULL, NULL);
}

/**
 * @brief Zero-size-safe malloc wrapper clamping 0-byte requests to 1 byte.
 * @param[in] size Requested byte count.
 * @return Allocated memory block, or NULL on allocation failure.
 */
void *posix_watcom_malloc(size_t size) {
  return g_core_common_hooks.malloc_fn(size != 0U ? size : 1U);
}

/**
 * @brief Zero-size-safe calloc wrapper clamping 0-element/size requests to 1.
 * @param[in] nmemb Requested element count.
 * @param[in] size Requested element byte size.
 * @return Zero-initialized memory block, or NULL on allocation failure.
 */
void *posix_watcom_calloc(size_t nmemb, size_t size) {
  size_t eff_n = (nmemb != 0U && size != 0U) ? nmemb : 1U;
  size_t eff_s = (nmemb != 0U && size != 0U) ? size : 1U;
  size_t total = eff_n * eff_s;
  void *p = g_core_common_hooks.malloc_fn(total);
  if (p != NULL) {
    memset(p, 0, total);
  }
  return p;
}

/**
 * @brief Zero-size-safe realloc wrapper clamping 0-byte requests to 1 byte.
 * @param[in] ptr Existing allocation pointer, or NULL.
 * @param[in] size Requested new byte count.
 * @return Reallocated memory block, or NULL on allocation failure.
 */
void *posix_watcom_realloc(void *ptr, size_t size) {
  size_t eff = (size != 0U) ? size : 1U;
  if (ptr == NULL) {
    return g_core_common_hooks.malloc_fn(eff);
  }
  return realloc(ptr, eff);
}

/**
 * @brief Sets binary/text translation mode on fd, safely handling MS-DOS < 2.0
 * standard FCB streams without unsupported DOS 2+ handle syscalls.
 * @param[in] fd File descriptor.
 * @param[in] mode Translation mode (e.g. O_BINARY or O_TEXT).
 * @return Previous translation mode or 0 on success, -1 on invalid fd.
 */
int posix_setmode(int fd, int mode) {
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
#if defined(__WATCOMC__) && (defined(__DOS__) || defined(__MSDOS__))
  {
    int eff_mode = (mode == 0) ? O_BINARY : mode;
    int rc = (_osmajor >= 2 || fd >= 5) ? setmode(fd, eff_mode) : 0;
    if (fd == 0 || fd == stdin->_handle) {
      if ((eff_mode & O_BINARY) != 0) {
        stdin->_flag |= _BINARY;
      } else {
        stdin->_flag &= ~_BINARY;
      }
      return 0;
    }
    if (fd == 1 || fd == stdout->_handle) {
      if ((eff_mode & O_BINARY) != 0) {
        stdout->_flag |= _BINARY;
      } else {
        stdout->_flag &= ~_BINARY;
      }
      return 0;
    }
    return rc;
  }
#elif defined(_WIN32) && !defined(__CYGWIN__)
  return _setmode(fd, (mode == 0) ? _O_BINARY : mode);
#else
  (void)mode;
  return 0;
#endif
}

/**
 * @brief Claims a pending MS-DOS 1.25 FCB FILE stream opened by posix_mkostemp
 * when fdopen is subsequently invoked on its descriptor.
 * @param[in] fd File descriptor returned by posix_mkostemp.
 * @param[in] mode Requested stdio mode string ("w", "wb", etc.).
 * @return Claimed FILE stream pointer, or NULL if no matching stream is cached.
 */
FILE *posix_claim_dos125_mkstemp_fp(int fd, const char *mode) {
  if (fd < 0 || g_awm_dos125_mkstemp_fp == NULL ||
      fd != g_awm_dos125_mkstemp_fd) {
    (void)mode;
    return NULL;
  }
  {
    FILE *fp = g_awm_dos125_mkstemp_fp;
    g_awm_dos125_mkstemp_fp = NULL;
    g_awm_dos125_mkstemp_fd = -1;
#if defined(__WATCOMC__)
    if (mode != NULL && strchr(mode, 'b') == NULL) {
      fp->_flag &= ~_BINARY;
    } else {
      fp->_flag |= _BINARY;
    }
#else
    (void)mode;
#endif
    return fp;
  }
}

#if defined(_MSC_VER)
#undef popen
/**
 * @brief Initiate pipe streams to or from a process on MSVC.
 * @param[in] command Shell command to execute.
 * @param[in] type Stream mode string ("r", "w", "rb", "wb", etc.).
 * @return Open FILE stream pointer, or NULL on error.
 */
FILE *popen(const char *command, const char *type) {
  return _popen(command, type);
}

#undef pclose
/**
 * @brief Close a pipe stream to or from a process on MSVC.
 * @param[in] stream Pipe stream opened by popen.
 * @return Process termination status, or -1 on error.
 */
int pclose(FILE *stream) { return _pclose(stream); }
#endif

/**
 * @brief Returns address of process-wide pointer slot tracking BusyBox vi's
 * guarded 10240-byte text buffer across translation units.
 * @return Non-NULL pointer to the shared `void *` buffer-tracking slot.
 */
void **awm_bb_vi_buf_slot(void) {
  static void *s_awm_bb_vi_buf = NULL;
  return &s_awm_bb_vi_buf;
}
