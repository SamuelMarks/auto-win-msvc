#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/**
 * @file linux-execinfo.c
 * @brief Polyfill implementation for GNU <execinfo.h> backtrace utilities.
 */

/* clang-format off */
#include "linux-execinfo.h"
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* clang-format on */

#if defined(_MSC_VER) || defined(_WIN32)

/* Minimal Win32 types and forward declarations */
typedef unsigned short WORD;
typedef unsigned long DWORD;
#if defined(_MSC_VER) || defined(__WATCOMC__)
typedef unsigned __int64 execinfo_u64;
#elif defined(__GNUC__) || defined(__clang__)
__extension__ typedef unsigned long long execinfo_u64;
#else
typedef unsigned long long execinfo_u64;
#endif
typedef execinfo_u64 DWORD64;
typedef void *PVOID;
typedef void *HANDLE;
typedef int BOOL;
typedef char CHAR;
typedef const CHAR *PCSTR;
typedef unsigned long ULONG;

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef MAX_SYM_NAME
#define MAX_SYM_NAME 2000
#endif

#if defined(_MSC_VER) || defined(_WIN32)
#define WINBASEAPI __declspec(dllimport)
#define WINAPI __stdcall
#else
#define WINBASEAPI
#define WINAPI
#endif

#ifdef __cplusplus
extern "C" {
#endif

WINBASEAPI WORD WINAPI RtlCaptureStackBackTrace(DWORD FramesToSkip,
                                                DWORD FramesToCapture,
                                                PVOID *BackTrace,
                                                DWORD *BackTraceHash);

WINBASEAPI HANDLE WINAPI GetCurrentProcess(void);
WINBASEAPI HANDLE WINAPI GetStdHandle(DWORD nStdHandle);
WINBASEAPI BOOL WINAPI WriteFile(HANDLE hFile, const void *lpBuffer,
                                 DWORD nNumberOfBytesToWrite,
                                 DWORD *lpNumberOfBytesWritten,
                                 void *lpOverlapped);

#define STD_OUTPUT_HANDLE ((DWORD) - 11)
#define STD_ERROR_HANDLE ((DWORD) - 12)
#define INVALID_HANDLE_VALUE ((HANDLE)(ptrdiff_t)-1)

/* DbgHelp types and declarations */
#pragma pack(push, 8)
typedef struct _SYMBOL_INFO {
  ULONG SizeOfStruct;
  ULONG TypeIndex;
  DWORD64 Reserved[2];
  ULONG Index;
  ULONG Size;
  DWORD64 ModBase;
  ULONG Flags;
  DWORD64 Value;
  DWORD64 Address;
  ULONG Register;
  ULONG Scope;
  ULONG Tag;
  ULONG NameLen;
  ULONG MaxNameLen;
  CHAR Name[1];
} SYMBOL_INFO, *PSYMBOL_INFO;
#pragma pack(pop)

#define SYMOPT_UNDNAME 0x00000002
#define SYMOPT_DEFERRED_LOADS 0x00000004

#ifndef PDWORD64
typedef DWORD64 *PDWORD64;
#endif

DWORD WINAPI SymSetOptions(DWORD SymOptions);
DWORD WINAPI SymGetOptions(void);
BOOL WINAPI SymInitialize(HANDLE hProcess, PCSTR UserSearchPath,
                          BOOL fInvadeProcess);
BOOL WINAPI SymFromAddr(HANDLE hProcess, DWORD64 Address, PDWORD64 Displacement,
                        PSYMBOL_INFO Symbol);

#ifdef __cplusplus
}
#endif

#ifndef EXECINFO_MOCK_RtlCaptureStackBackTrace
#define EXECINFO_MOCK_RtlCaptureStackBackTrace RtlCaptureStackBackTrace
#endif
#ifndef EXECINFO_MOCK_GetCurrentProcess
#define EXECINFO_MOCK_GetCurrentProcess GetCurrentProcess
#endif
#ifndef EXECINFO_MOCK_GetStdHandle
#define EXECINFO_MOCK_GetStdHandle GetStdHandle
#endif
#ifndef EXECINFO_MOCK_WriteFile
#define EXECINFO_MOCK_WriteFile WriteFile
#endif
#ifndef EXECINFO_MOCK_SymSetOptions
#define EXECINFO_MOCK_SymSetOptions SymSetOptions
#endif
#ifndef EXECINFO_MOCK_SymGetOptions
#define EXECINFO_MOCK_SymGetOptions SymGetOptions
#endif
#ifndef EXECINFO_MOCK_SymInitialize
#define EXECINFO_MOCK_SymInitialize SymInitialize
#endif
#ifndef EXECINFO_MOCK_SymFromAddr
#define EXECINFO_MOCK_SymFromAddr SymFromAddr
#endif
#ifndef EXECINFO_MOCK_malloc
/**
 * @brief Default allocator forwarding to standard malloc.
 * @param[in] sz Allocation size in bytes.
 * @return Allocated memory block, or NULL on failure.
 */
static void *default_execinfo_malloc(size_t sz) { return malloc(sz); }
#define EXECINFO_MOCK_malloc default_execinfo_malloc
#endif
#ifndef EXECINFO_MOCK_free
#define EXECINFO_MOCK_free free
#endif
#ifndef EXECINFO_MOCK_sprintf_sym
/**
 * @brief Formats a resolved symbol name and frame address into dst.
 * @param[out] dst Destination string buffer.
 * @param[in] cap Capacity of dst in bytes.
 * @param[in] name Resolved symbol name string.
 * @param[in] addr Frame return address.
 * @return Number of characters written (excluding NUL), or negative on error.
 */
static int default_execinfo_sprintf_sym(char *dst, size_t cap, const char *name,
                                        const void *addr) {
#if defined(_MSC_VER)
  return sprintf_s(dst, cap, "%.200s [%p]", name, addr);
#else
  (void)cap;
  return sprintf(dst, "%.200s [%p]", name, addr);
#endif
}
#define EXECINFO_MOCK_sprintf_sym default_execinfo_sprintf_sym
#endif
#ifndef EXECINFO_MOCK_sprintf_addr
/**
 * @brief Formats an unresolved frame address into dst.
 * @param[out] dst Destination string buffer.
 * @param[in] cap Capacity of dst in bytes.
 * @param[in] addr Frame return address.
 * @return Number of characters written (excluding NUL), or negative on error.
 */
static int default_execinfo_sprintf_addr(char *dst, size_t cap,
                                         const void *addr) {
#if defined(_MSC_VER)
  return sprintf_s(dst, cap, "[%p]", addr);
#else
  (void)cap;
  return sprintf(dst, "[%p]", addr);
#endif
}
#define EXECINFO_MOCK_sprintf_addr default_execinfo_sprintf_addr
#endif

/**
 * @brief Captures a stack backtrace on Windows via RtlCaptureStackBackTrace.
 * @param[out] buffer Array of void pointers to receive frame addresses.
 * @param[in] size Maximum number of frames to capture.
 * @param[out] captured Pointer receiving the number of captured frames.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on invalid arguments.
 */
static NO_DISCARD auto_win_msvc_error_t backtrace_win_impl(void **buffer,
                                                           int size,
                                                           int *captured) {
  WORD frames;
  if (size <= 0 || buffer == NULL || captured == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  frames = EXECINFO_MOCK_RtlCaptureStackBackTrace(1, (DWORD)size, buffer, NULL);
  *captured = (int)frames;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Translates return addresses into a single allocated string table on
 * Windows.
 * @param[in] buffer Array of backtrace frame addresses.
 * @param[in] size Number of addresses in buffer.
 * @param[out] out_strings Pointer receiving the newly allocated string array.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
static NO_DISCARD auto_win_msvc_error_t
backtrace_symbols_win_impl(void *const *buffer, int size, char ***out_strings) {
  HANDLE process;
  char **strings;
  char *p;
  size_t ptrs_size;
  size_t strs_size;
  size_t total_size;
  int i;
  const size_t line_size = 256;
  static int init_sym_done = 0;
  char buffer_sym[sizeof(SYMBOL_INFO) + MAX_SYM_NAME * sizeof(char)];
  SYMBOL_INFO *symbol;

  if (out_strings == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_strings = NULL;

  if (size <= 0 || buffer == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  process = EXECINFO_MOCK_GetCurrentProcess();

  if (!init_sym_done) {
    DWORD old_options;
    DWORD applied_options;
    BOOL sym_ok;

    old_options = EXECINFO_MOCK_SymGetOptions();
    applied_options = EXECINFO_MOCK_SymSetOptions(old_options | SYMOPT_UNDNAME |
                                                  SYMOPT_DEFERRED_LOADS);
    sym_ok = EXECINFO_MOCK_SymInitialize(process, NULL, TRUE);
    if ((applied_options & SYMOPT_UNDNAME) == 0 || !sym_ok) {
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    init_sym_done = 1;
  }

  ptrs_size = (size_t)size * sizeof(char *);
  strs_size = (size_t)size * line_size;
  total_size = ptrs_size + strs_size;

  strings = (char **)EXECINFO_MOCK_malloc(total_size);
  if (strings == NULL) {
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }

  p = (char *)(strings + size);
  memset(buffer_sym, 0, sizeof(buffer_sym));
  symbol = (SYMBOL_INFO *)buffer_sym;
  symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
  symbol->MaxNameLen = MAX_SYM_NAME;

  for (i = 0; i < size; ++i) {
    DWORD64 displacement = 0;
    int written_chars;

    strings[i] = p;
    if (EXECINFO_MOCK_SymFromAddr(process, (DWORD64)(size_t)buffer[i],
                                  &displacement, symbol)) {
      written_chars =
          EXECINFO_MOCK_sprintf_sym(p, line_size, symbol->Name, buffer[i]);
    } else {
      written_chars = EXECINFO_MOCK_sprintf_addr(p, line_size, buffer[i]);
    }
    if (written_chars < 0) {
      EXECINFO_MOCK_free(strings);
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    p += (size_t)written_chars + 1;
  }

  *out_strings = strings;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Writes human-readable backtrace strings directly to a descriptor on
 * Windows.
 * @param[in] buffer Array of backtrace frame addresses.
 * @param[in] size Number of addresses in buffer.
 * @param[in] fd Target file descriptor.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
static NO_DISCARD auto_win_msvc_error_t
backtrace_symbols_fd_win_impl(void *const *buffer, int size, int fd) {
  char **strings = NULL;
  int i;
  HANDLE hFile;
  auto_win_msvc_error_t rc;

  if (fd < 0 || size <= 0 || buffer == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  if (fd == 2) {
    hFile = EXECINFO_MOCK_GetStdHandle(STD_ERROR_HANDLE);
  } else {
    hFile = EXECINFO_MOCK_GetStdHandle(STD_OUTPUT_HANDLE);
  }

  if (hFile == INVALID_HANDLE_VALUE) {
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }

  rc = backtrace_symbols_win_impl(buffer, size, &strings);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return rc;
  }

  for (i = 0; i < size; ++i) {
    DWORD written = 0;
    DWORD len = (DWORD)strlen(strings[i]);
    if (!EXECINFO_MOCK_WriteFile(hFile, strings[i], len, &written, NULL)) {
      EXECINFO_MOCK_free(strings);
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    if (!EXECINFO_MOCK_WriteFile(hFile, "\n", 1, &written, NULL)) {
      EXECINFO_MOCK_free(strings);
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
  }

  EXECINFO_MOCK_free(strings);
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Captures a backtrace for the calling program.
 */
int backtrace(void **buffer, int size) {
  int captured = 0;
  auto_win_msvc_error_t rc;

  rc = backtrace_win_impl(buffer, size, &captured);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return 0;
  }
  return captured;
}

/**
 * @brief Translates return addresses into an allocated array of symbol strings.
 */
char **backtrace_symbols(void *const *buffer, int size) {
  char **strings = NULL;
  auto_win_msvc_error_t rc;

  rc = backtrace_symbols_win_impl(buffer, size, &strings);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return NULL;
  }
  return strings;
}

/**
 * @brief Writes translated backtrace symbols directly to a file descriptor.
 */
void backtrace_symbols_fd(void *const *buffer, int size, int fd) {
  auto_win_msvc_error_t rc;

  rc = backtrace_symbols_fd_win_impl(buffer, size, fd);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
  }
}

#else

/**
 * @brief Non-Windows internal backtrace stub.
 * @param[out] buffer Array of void pointers to receive frame addresses.
 * @param[in] size Maximum number of frames to capture.
 * @param[out] out_captured Pointer receiving the number of captured frames.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on invalid arguments.
 */
static NO_DISCARD auto_win_msvc_error_t
backtrace_posix_impl(void **buffer, int size, int *out_captured) {
  if (size <= 0 || buffer == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_captured = 0;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Non-Windows internal backtrace_symbols stub.
 * @param[in] buffer Array of backtrace addresses.
 * @param[in] size Number of addresses in buffer.
 * @return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on invalid arguments, otherwise
 * AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED.
 */
static NO_DISCARD auto_win_msvc_error_t
backtrace_symbols_posix_impl(void *const *buffer, int size) {
  if (size <= 0 || buffer == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  return AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED;
}

/**
 * @brief Non-Windows internal backtrace_symbols_fd stub.
 * @param[in] buffer Array of backtrace addresses.
 * @param[in] size Number of addresses in buffer.
 * @param[in] fd File descriptor to write to.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on invalid arguments.
 */
static NO_DISCARD auto_win_msvc_error_t
backtrace_symbols_fd_posix_impl(void *const *buffer, int size, int fd) {
  if (fd < 0 || size <= 0 || buffer == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Captures a backtrace (non-Windows stub).
 */
int backtrace(void **buffer, int size) {
  int captured = 0;
  auto_win_msvc_error_t rc;

  rc = backtrace_posix_impl(buffer, size, &captured);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return 0;
  }
  return captured;
}

/**
 * @brief Translates return addresses to symbol strings (non-Windows stub).
 */
char **backtrace_symbols(void *const *buffer, int size) {
  auto_win_msvc_error_t rc;

  rc = backtrace_symbols_posix_impl(buffer, size);
  errno = auto_win_msvc_error_to_errno(rc);
  return NULL;
}

/**
 * @brief Writes translated backtrace symbols to fd (non-Windows stub).
 */
void backtrace_symbols_fd(void *const *buffer, int size, int fd) {
  auto_win_msvc_error_t rc;

  rc = backtrace_symbols_fd_posix_impl(buffer, size, fd);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
  }
}

#endif

/**
 * @brief Initializes and validates the linux-execinfo module.
 */
NO_DISCARD auto_win_msvc_error_t linux_execinfo_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_linux_execinfo. */
typedef int make_iso_compilers_happy_tu_linux_execinfo;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_17. */
typedef int make_iso_compilers_happy_mega_batch2_17;
