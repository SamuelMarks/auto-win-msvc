/**
 * @file posix_read_write.c
 * @brief Strict C89 POSIX I/O stream and descriptor polyfills.
 */

/** @brief Macro POSIX_CORE_SRC_BUILD. */
#define POSIX_CORE_SRC_BUILD 1

#if defined(_MSC_VER)
/** @brief Unsigned 64-bit printf format specifier for MSVC Safe CRT. */
#define POSIX_RW_U64_FMT "%I64u"
#else
/** @brief Unsigned 64-bit/long printf format specifier for standard C89 CRT. */
#define POSIX_RW_U64_FMT "%lu"
#endif

/* clang-format off */
#include "posix-core.h"
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32) && !defined(__CYGWIN__)
#if defined(_MSC_VER) && _MSC_VER >= 1400
#include <crtdbg.h>
#endif
#if defined(_MSC_VER) && _MSC_VER >= 1900
#include <../ucrt/io.h>
#else
#include <io.h>
#endif
#include <winsock2.h>
#include <sys/stat.h>
#if defined(_MSC_VER) && defined(_M_X64) && !defined(auto_win_msvc_export_lib_EXPORTS)
#include <excpt.h>
#endif
#else
#include <sys/stat.h>
#include <time.h>
#if (defined(__DOS__) || defined(__MSDOS__)) && defined(__WATCOMC__)
#include <bios.h>
#endif
#if defined(__APPLE__) && !defined(__STRICT_ANSI__) && defined(_DARWIN_C_SOURCE)
#include <sys/sysctl.h>
#endif
#endif
/* clang-format on */

static int finalize_memstream_on_close(FILE *stream);

#if defined(_WIN32) && !defined(__CYGWIN__)

#undef _read
#undef _write
#undef read
#undef write
#undef open
#undef creat
#undef close
#undef lseek
#undef dup
#undef dup2
#undef fopen
#undef fdopen
#undef fgets
#undef fgets_unlocked
#undef fprintf
#undef fread
#undef fwrite
#undef fgetc
#undef getc
#undef fclose
#undef fflush
#undef open_memstream
#undef feof
#undef ferror
#undef fileno

__declspec(dllimport) unsigned long __stdcall
GetTempPathA(unsigned long nBufferLength, char *lpBuffer);
__declspec(dllimport) unsigned int __stdcall
GetTempFileNameA(const char *lpPathName, const char *lpPrefixString,
                 unsigned int uUnique, char *lpTempFileName);

extern int is_socket(intptr_t fd);
extern error_type_t mark_as_socket(intptr_t fd);
extern error_type_t clear_as_socket(intptr_t fd);
extern error_type_t clear_nonblock(SOCKET s);
extern intptr_t posix_get_dup_socket(intptr_t fd);
extern void posix_set_dup_socket(intptr_t fd, intptr_t s);
extern intptr_t posix_lookup_crt_socket(intptr_t fd);
extern void posix_register_crt_socket(intptr_t fd, intptr_t s);
extern int posix_epoll_close(int epfd);

#if defined(_MSC_VER)
int posix_epoll_close_stub(int epfd) {
  (void)epfd;
  return -1;
}
#if defined(_M_IX86)
#pragma comment(linker,                                                        \
                "/alternatename:_posix_epoll_close=_posix_epoll_close_stub")
#else
#pragma comment(linker,                                                        \
                "/alternatename:posix_epoll_close=posix_epoll_close_stub")
#endif
#elif defined(__GNUC__) || defined(__clang__)
/** @brief Weak fallback stub for posix_epoll_close when linux-epoll is absent.
 */
int __attribute__((weak)) posix_epoll_close(int epfd) {
  (void)epfd;
  return -1;
}
#endif

static void *default_rw_malloc(size_t size) { return malloc(size); }
static void default_rw_free(void *ptr) { free(ptr); }
static intptr_t default_rw_get_osfhandle(int fd) { return _get_osfhandle(fd); }
static int default_rw_open_osfhandle(intptr_t osfhandle, int flags) {
  return _open_osfhandle(osfhandle, flags);
}
static FILE *default_rw_fdopen(int fd, const char *mode) {
  return _fdopen(fd, mode);
}
static int default_rw_fileno(FILE *stream) { return _fileno(stream); }
static int default_rw_close(int fd) { return _close(fd); }
static int default_rw_read(int fd, void *buf, unsigned int count) {
  return _read(fd, buf, count);
}
static int default_rw_write(int fd, const void *buf, unsigned int count) {
  return _write(fd, buf, count);
}
static int default_rw_dup(int fd) { return _dup(fd); }
static int default_rw_dup2(int fd1, int fd2) { return _dup2(fd1, fd2); }
static posix_rw_off_t default_rw_lseek(int fd, posix_rw_off_t offset,
                                       int whence) {
#if defined(_MSC_VER)
  return _lseeki64(fd, offset, whence);
#else
  return (posix_rw_off_t)_lseek(fd, (long)offset, whence);
#endif
}
static int default_rw_setmode(int fd, int mode) { return _setmode(fd, mode); }

static int default_rw_vscprintf(const char *format, va_list argptr)
    POSIX_CORE_PRINTF_FORMAT(1, 0);
static int default_rw_vscprintf(const char *format, va_list argptr) {
#if defined(_MSC_VER)
  return _vscprintf(format, argptr);
#else
  return vsnprintf(NULL, 0, format, argptr);
#endif
}

static int default_rw_vsprintf_buf(char *buf, size_t cap, const char *format,
                                   va_list argptr)
    POSIX_CORE_PRINTF_FORMAT(3, 0);
static int default_rw_vsprintf_buf(char *buf, size_t cap, const char *format,
                                   va_list argptr) {
#if defined(_MSC_VER)
  return vsprintf_s(buf, cap, format, argptr);
#else
  return vsnprintf(buf, cap, format, argptr);
#endif
}

static unsigned long default_rw_get_temp_path(unsigned long buf_len,
                                              char *buf) {
  return GetTempPathA(buf_len, buf);
}
static unsigned int default_rw_get_temp_file_name(const char *path,
                                                  const char *prefix,
                                                  unsigned int unique,
                                                  char *out_file) {
  return GetTempFileNameA(path, prefix, unique, out_file);
}
static void *default_rw_create_file(const char *name, unsigned long access,
                                    unsigned long share, void *sa,
                                    unsigned long disp, unsigned long flags,
                                    void *tmpl) {
  return (void *)CreateFileA(name, access, share, (LPSECURITY_ATTRIBUTES)sa,
                             disp, flags, (HANDLE)tmpl);
}
static int default_rw_close_handle(void *handle) {
  return (int)CloseHandle((HANDLE)handle);
}
static unsigned long default_rw_get_current_dir(unsigned long buf_len,
                                                char *buf) {
  return GetCurrentDirectoryA(buf_len, buf);
}
static unsigned long default_rw_get_file_attributes(const char *name) {
  return GetFileAttributesA(name);
}
static unsigned long default_rw_get_file_type(void *handle) {
  return GetFileType((HANDLE)handle);
}
static unsigned long default_rw_get_last_error(void) { return GetLastError(); }
static void *default_rw_get_module_handle(const char *name) {
  return (void *)GetModuleHandleA(name);
}
static void *default_rw_get_proc_address(void *module, const char *proc_name) {
  return (void *)(size_t)GetProcAddress((HMODULE)module, proc_name);
}
static unsigned long default_rw_get_tick_count(void) { return GetTickCount(); }
static unsigned long default_rw_get_current_pid(void) {
  return GetCurrentProcessId();
}
static int default_rw_read_file(void *handle, void *buf, unsigned long to_read,
                                unsigned long *bytes_read, void *overlapped) {
  return (int)ReadFile((HANDLE)handle, buf, to_read, bytes_read,
                       (LPOVERLAPPED)overlapped);
}
static int default_rw_write_file(void *handle, const void *buf,
                                 unsigned long to_write,
                                 unsigned long *bytes_written,
                                 void *overlapped) {
  return (int)WriteFile((HANDLE)handle, buf, to_write, bytes_written,
                        (LPOVERLAPPED)overlapped);
}
static int default_rw_get_overlapped_result(void *handle, void *overlapped,
                                            unsigned long *bytes_transferred,
                                            int wait) {
  return (int)GetOverlappedResult((HANDLE)handle, (LPOVERLAPPED)overlapped,
                                  bytes_transferred, wait);
}
static int default_rw_set_std_handle(unsigned long std_id, void *handle) {
  return (int)SetStdHandle(std_id, (HANDLE)handle);
}
static int default_rw_wsa_startup(unsigned short ver, void *wsa_data) {
  return WSAStartup(ver, (LPWSADATA)wsa_data);
}
static int default_rw_wsa_get_last_error(void) { return WSAGetLastError(); }
static int default_rw_getsockopt(uintptr_t s, int level, int optname,
                                 char *optval, int *optlen) {
  return getsockopt((SOCKET)s, level, optname, optval, optlen);
}
static int default_rw_recv(uintptr_t s, char *buf, int len, int flags) {
  return recv((SOCKET)s, buf, len, flags);
}
static int default_rw_send(uintptr_t s, const char *buf, int len, int flags) {
  return send((SOCKET)s, buf, len, flags);
}
static int default_rw_shutdown(uintptr_t s, int how) {
  return shutdown((SOCKET)s, how);
}
static int default_rw_closesocket(uintptr_t s) {
  return closesocket((SOCKET)s);
}
static int default_rw_epoll_close(int fd) { return posix_epoll_close(fd); }

static const struct posix_rw_win32_hooks k_default_rw_hooks = {
    default_rw_malloc,
    default_rw_free,
    default_rw_get_osfhandle,
    default_rw_open_osfhandle,
    default_rw_fdopen,
    default_rw_fileno,
    default_rw_close,
    default_rw_read,
    default_rw_write,
    default_rw_dup,
    default_rw_dup2,
    default_rw_lseek,
    default_rw_setmode,
    default_rw_vscprintf,
    default_rw_vsprintf_buf,
    default_rw_get_temp_path,
    default_rw_get_temp_file_name,
    default_rw_create_file,
    default_rw_close_handle,
    default_rw_get_current_dir,
    default_rw_get_file_attributes,
    default_rw_get_file_type,
    default_rw_get_last_error,
    default_rw_get_module_handle,
    default_rw_get_proc_address,
    default_rw_get_tick_count,
    default_rw_get_current_pid,
    default_rw_read_file,
    default_rw_write_file,
    default_rw_get_overlapped_result,
    default_rw_set_std_handle,
    default_rw_wsa_startup,
    default_rw_wsa_get_last_error,
    default_rw_getsockopt,
    default_rw_recv,
    default_rw_send,
    default_rw_shutdown,
    default_rw_closesocket,
    default_rw_epoll_close};

static struct posix_rw_win32_hooks g_rw_hooks = {
    default_rw_malloc,
    default_rw_free,
    default_rw_get_osfhandle,
    default_rw_open_osfhandle,
    default_rw_fdopen,
    default_rw_fileno,
    default_rw_close,
    default_rw_read,
    default_rw_write,
    default_rw_dup,
    default_rw_dup2,
    default_rw_lseek,
    default_rw_setmode,
    default_rw_vscprintf,
    default_rw_vsprintf_buf,
    default_rw_get_temp_path,
    default_rw_get_temp_file_name,
    default_rw_create_file,
    default_rw_close_handle,
    default_rw_get_current_dir,
    default_rw_get_file_attributes,
    default_rw_get_file_type,
    default_rw_get_last_error,
    default_rw_get_module_handle,
    default_rw_get_proc_address,
    default_rw_get_tick_count,
    default_rw_get_current_pid,
    default_rw_read_file,
    default_rw_write_file,
    default_rw_get_overlapped_result,
    default_rw_set_std_handle,
    default_rw_wsa_startup,
    default_rw_wsa_get_last_error,
    default_rw_getsockopt,
    default_rw_recv,
    default_rw_send,
    default_rw_shutdown,
    default_rw_closesocket,
    default_rw_epoll_close};

/** @brief Copies default Win32 hooks for posix_read_write into out_hooks. */
void posix_rw_get_default_win32_hooks(struct posix_rw_win32_hooks *out_hooks) {
  if (out_hooks != NULL) {
    *out_hooks = k_default_rw_hooks;
  }
}

/** @brief Installs custom Win32 hooks for posix_read_write (NULL resets). */
void posix_rw_set_win32_hooks(const struct posix_rw_win32_hooks *hooks) {
  if (hooks != NULL) {
    g_rw_hooks = *hooks;
  } else {
    g_rw_hooks = k_default_rw_hooks;
  }
}

#if defined(_MSC_VER) && _MSC_VER >= 1400
static void my_invalid_parameter_handler(const wchar_t *expression,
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

#ifndef SAFE_GET_OSFHANDLE
#define SAFE_GET_OSFHANDLE
static ptrdiff_t safe_get_osfhandle(intptr_t fd) {
  ptrdiff_t h = -1;
  int saved_err = errno;
  if (fd >= 2048) {
    return -1;
  }
#if defined(_MSC_VER) && _MSC_VER >= 1400
  {
    _invalid_parameter_handler old =
        _set_invalid_parameter_handler(my_invalid_parameter_handler);
    AUTO_WIN_MSVC_SUPPRESS_CRT_REPORT();
    h = (ptrdiff_t)g_rw_hooks.get_osfhandle_fn((int)fd);
    _set_invalid_parameter_handler(old);
  }
#else
  h = (ptrdiff_t)g_rw_hooks.get_osfhandle_fn((int)fd);
#endif
  errno = saved_err;
  if (h == -2) {
    return -1;
  }
  return h;
}
#endif

static SOCKET resolve_socket_or_fd(intptr_t fd) {
  intptr_t s = posix_get_dup_socket(fd);
  if (s != 0) {
    return (SOCKET)s;
  }
  s = posix_lookup_crt_socket(fd);
  if (s != 0) {
    return (SOCKET)s;
  }
  return (SOCKET)fd;
}

#define GET_SOCKET(fd) resolve_socket_or_fd(fd)

#if defined(_MSC_VER) && defined(_M_X64) &&                                    \
    !defined(auto_win_msvc_export_lib_EXPORTS)
EXCEPTION_DISPOSITION __cdecl
__C_specific_handler_noexcept(struct _EXCEPTION_RECORD *ExceptionRecord,
                              void *EstablisherFrame,
                              struct _CONTEXT *ContextRecord,
                              struct _DISPATCHER_CONTEXT *DispatcherContext) {
  return __C_specific_handler(ExceptionRecord, EstablisherFrame, ContextRecord,
                              DispatcherContext);
}
void *__imp___C_specific_handler_noexcept =
    (void *)(size_t)__C_specific_handler_noexcept;
#pragma comment(linker, "/include:__C_specific_handler_noexcept")
#pragma comment(linker, "/include:__imp___C_specific_handler_noexcept")

DWORD __cdecl __vcrt_GetModuleFileNameW(HMODULE hModule, LPWSTR lpFilename,
                                        DWORD nSize) {
  return GetModuleFileNameW(hModule, lpFilename, nSize);
}
void *__imp___vcrt_GetModuleFileNameW =
    (void *)(size_t)__vcrt_GetModuleFileNameW;
#pragma comment(linker, "/include:__vcrt_GetModuleFileNameW")
#pragma comment(linker, "/include:__imp___vcrt_GetModuleFileNameW")

HMODULE __cdecl __vcrt_GetModuleHandleW(LPCWSTR lpModuleName) {
  return GetModuleHandleW(lpModuleName);
}
void *__imp___vcrt_GetModuleHandleW = (void *)(size_t)__vcrt_GetModuleHandleW;
#pragma comment(linker, "/include:__vcrt_GetModuleHandleW")
#pragma comment(linker, "/include:__imp___vcrt_GetModuleHandleW")

HMODULE __cdecl __vcrt_LoadLibraryExW(LPCWSTR lpLibFileName, HANDLE hFile,
                                      DWORD dwFlags) {
  return LoadLibraryExW(lpLibFileName, hFile, dwFlags);
}
void *__imp___vcrt_LoadLibraryExW = (void *)(size_t)__vcrt_LoadLibraryExW;
#pragma comment(linker, "/include:__vcrt_LoadLibraryExW")
#pragma comment(linker, "/include:__imp___vcrt_LoadLibraryExW")
#endif

#if defined(_MSC_VER) && defined(_M_X64)
typedef int(__cdecl *rtc_error_fn_w)(int, const wchar_t *, int, const wchar_t *,
                                     const wchar_t *, ...);
rtc_error_fn_w __cdecl _RTC_SetErrorFuncW(rtc_error_fn_w);

static int __cdecl auto_win_rtc_error_handler(int errType,
                                              const wchar_t *filename, int line,
                                              const wchar_t *moduleName,
                                              const wchar_t *format, ...) {
  (void)errType;
  (void)filename;
  (void)line;
  (void)moduleName;
  (void)format;
  return 0;
}
#endif

static int g_binary_stdio_init = 0;

/**
 * @brief Ensures standard streams and default CRT file mode use binary LF mode.
 */
#if defined(_MSC_VER) || defined(__MINGW32__)
extern IMAGE_DOS_HEADER __ImageBase;
#define POSIX_RW_THIS_IMAGE ((void *)&__ImageBase)
#else
#define POSIX_RW_THIS_IMAGE ((void *)0)
#endif

static void __cdecl ensure_binary_stdio(void) {
  if (!g_binary_stdio_init) {
    int saved_err = errno;
    if (g_rw_hooks.get_module_handle_fn(NULL) == POSIX_RW_THIS_IMAGE) {
      WSADATA wsa_data;
      (void)g_rw_hooks.wsa_startup_fn(MAKEWORD(2, 2), &wsa_data);
    }
#if defined(_MSC_VER) && _MSC_VER >= 1400
    (void)_set_invalid_parameter_handler(my_invalid_parameter_handler);
#if defined(_DEBUG)
    if (g_rw_hooks.get_proc_address_fn(
            g_rw_hooks.get_module_handle_fn("ntdll.dll"), "wine_get_version") ==
        NULL) {
      _CrtSetReportMode(_CRT_ASSERT, 0);
      _CrtSetReportMode(_CRT_ERROR, 0);
      _CrtSetReportMode(_CRT_WARN, 0);
    }
#endif
#if defined(_M_X64)
    (void)_RTC_SetErrorFuncW(auto_win_rtc_error_handler);
#endif
#endif
    g_binary_stdio_init = 1;
#if defined(_MSC_VER)
    _set_fmode(_O_BINARY);
#else
    _fmode = _O_BINARY;
#endif
    if (safe_get_osfhandle(0) != -1) {
      (void)g_rw_hooks.setmode_fn(0, _O_BINARY);
    }
    if (safe_get_osfhandle(1) != -1) {
      (void)g_rw_hooks.setmode_fn(1, _O_BINARY);
    }
    if (safe_get_osfhandle(2) != -1) {
      (void)g_rw_hooks.setmode_fn(2, _O_BINARY);
    }
    errno = saved_err;
  }
}

/** @brief Runs binary stdio initialization (optionally forcing re-init). */
void posix_rw_ensure_binary_stdio(int force_reinit) {
  if (force_reinit) {
    g_binary_stdio_init = 0;
  }
  ensure_binary_stdio();
}

#if defined(_MSC_VER)
#if defined(auto_win_msvc_export_lib_EXPORTS)
int __stdcall DllMain(void *hinstDLL, unsigned long fdwReason,
                      void *lpvReserved) {
  (void)hinstDLL;
  (void)lpvReserved;
  if (fdwReason == 1 /* DLL_PROCESS_ATTACH */) {
    ensure_binary_stdio();
  }
  return 1;
}
#else
#pragma push_macro("read")
#undef read
#pragma section(".CRT$XCU", read)
#pragma pop_macro("read")
__declspec(allocate(".CRT$XCU")) void(__cdecl *__init_binary_stdio_ptr)(void) =
    ensure_binary_stdio;
#if defined(_WIN64)
#pragma comment(linker, "/include:__init_binary_stdio_ptr")
#else
#pragma comment(linker, "/include:___init_binary_stdio_ptr")
#endif
#endif
#elif defined(__GNUC__) || defined(__clang__)
__attribute__((constructor)) static void __init_binary_stdio_gcc(void) {
  ensure_binary_stdio();
}
#endif

/**
 * @brief Safely opens a temporary FILE* in the user's temp directory with
 * delete-on-close semantics.
 * @return Temporary FILE* or NULL on error.
 */
static FILE *safe_tmpfile(void) {
  char tmp_dir[MAX_PATH];
  char tmp_file[MAX_PATH];
  void *h;
  int fd;
  FILE *f;
  DWORD len = g_rw_hooks.get_temp_path_fn(sizeof(tmp_dir), tmp_dir);
  if (len == 0 || len >= sizeof(tmp_dir)) {
#if defined(_MSC_VER)
    strcpy_s(tmp_dir, sizeof(tmp_dir), ".");
#else
    strcpy(tmp_dir, ".");
#endif
  }
  if (!g_rw_hooks.get_temp_file_name_fn(tmp_dir, "awm", 0, tmp_file)) {
    return NULL;
  }
  h = g_rw_hooks.create_file_fn(
      tmp_file, GENERIC_READ | GENERIC_WRITE,
      FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
      CREATE_ALWAYS,
      FILE_ATTRIBUTE_TEMPORARY | 0x04000000UL /* FILE_FLAG_DELETE_ON_CLOSE */,
      NULL);
  if (h == (void *)INVALID_HANDLE_VALUE) {
    return NULL;
  }
  fd = g_rw_hooks.open_osfhandle_fn((intptr_t)h, _O_RDWR | _O_BINARY);
  if (fd == -1) {
    (void)g_rw_hooks.close_handle_fn(h);
    return NULL;
  }
  f = g_rw_hooks.fdopen_fn(fd, "w+b");
  if (!f) {
    (void)g_rw_hooks.close_fn(fd);
    return NULL;
  }
  return f;
}

/**
 * @brief Generates a synthetic temporary FILE* if pathname matches a virtual
 * /proc file.
 * @param[in] pathname Non-null path to check.
 * @return Temporary FILE* positioned at offset 0, or NULL if not a virtual
 * /proc file.
 */
static FILE *open_virtual_proc_stream(const char *pathname) {
  const char *sub = pathname;
  char buf[512];
  FILE *tmp_f;

  if (strcmp(pathname, "/dev/null") == 0 ||
      strcmp(pathname, "\\dev\\null") == 0) {
    return safe_tmpfile();
  }
  if (strcmp(pathname, "/dev/urandom") == 0 ||
      strcmp(pathname, "\\dev\\urandom") == 0 ||
      strcmp(pathname, "/dev/random") == 0 ||
      strcmp(pathname, "\\dev\\random") == 0) {
    typedef unsigned char(WINAPI * PFN_RTLGENRANDOM)(void *, unsigned long);
    void *hAdv = g_rw_hooks.get_module_handle_fn("advapi32.dll");
    PFN_RTLGENRANDOM pRng =
        hAdv ? (PFN_RTLGENRANDOM)(size_t)g_rw_hooks.get_proc_address_fn(
                   hAdv, "SystemFunction036")
             : NULL;
    unsigned char rnd[256];
    unsigned long seed = g_rw_hooks.get_tick_count_fn() ^
                         (g_rw_hooks.get_current_pid_fn() * 2654435761UL) ^
                         0x9e3779b9UL;
    int blk;
    tmp_f = safe_tmpfile();
    if (!tmp_f) {
      return NULL;
    }
    for (blk = 0; blk < 16; blk++) {
      if (!(pRng && pRng(rnd, (unsigned long)sizeof(rnd)))) {
        size_t bi;
        for (bi = 0; bi < sizeof(rnd); bi++) {
          seed ^= (seed << 13);
          seed ^= (seed >> 17);
          seed ^= (seed << 5);
          rnd[bi] = (unsigned char)((seed + (unsigned long)bi) & 0xffUL);
        }
      }
      (void)fwrite(rnd, 1U, sizeof(rnd), tmp_f);
    }
    rewind(tmp_f);
    return tmp_f;
  }
  if (strcmp(pathname, "/etc/services") == 0 ||
      strcmp(pathname, "\\etc\\services") == 0) {
    tmp_f = safe_tmpfile();
    if (!tmp_f) {
      return NULL;
    }
    fputs("echo\t\t7/tcp\necho\t\t7/udp\ndiscard\t\t9/tcp\n"
          "daytime\t\t13/tcp\nftp-data\t20/tcp\nftp\t\t21/tcp\n"
          "ssh\t\t22/tcp\ntelnet\t\t23/tcp\nsmtp\t\t25/tcp\n"
          "time\t\t37/tcp\ndomain\t\t53/tcp\ndomain\t\t53/udp\n"
          "tftp\t\t69/udp\nhttp\t\t80/tcp\t\twww\npop3\t\t110/tcp\n"
          "ntp\t\t123/udp\nimap\t\t143/tcp\nsnmp\t\t161/udp\n"
          "https\t\t443/tcp\nsyslog\t\t514/udp\nredis\t\t6379/tcp\n",
          tmp_f);
    rewind(tmp_f);
    return tmp_f;
  }
  if (strncmp(pathname, "/proc/", 6) == 0 ||
      strncmp(pathname, "\\proc\\", 6) == 0) {
    sub = pathname + 6;
  }

  if (strcmp(sub, "meminfo") == 0) {
    typedef struct _WIN_MEMSTATEX {
      DWORD dwLength;
      DWORD dwMemoryLoad;
      DWORDLONG ullTotalPhys;
      DWORDLONG ullAvailPhys;
      DWORDLONG ullTotalPageFile;
      DWORDLONG ullAvailPageFile;
      DWORDLONG ullTotalVirtual;
      DWORDLONG ullAvailVirtual;
      DWORDLONG ullAvailExtendedVirtual;
    } WIN_MEMSTATEX;
    typedef BOOL(WINAPI * PFN_GMS)(WIN_MEMSTATEX *);
    void *hK32 = g_rw_hooks.get_module_handle_fn("kernel32.dll");
    PFN_GMS pGMS = hK32 ? (PFN_GMS)(size_t)g_rw_hooks.get_proc_address_fn(
                              hK32, "GlobalMemoryStatusEx")
                        : NULL;
    WIN_MEMSTATEX mem;
    DWORDLONG total_kb = (DWORDLONG)16777216U;
    DWORDLONG avail_kb = (DWORDLONG)8388608U;
    tmp_f = safe_tmpfile();
    if (!tmp_f) {
      return NULL;
    }
    memset(&mem, 0, sizeof(mem));
    mem.dwLength = sizeof(mem);
    if (pGMS && pGMS(&mem)) {
      total_kb = mem.ullTotalPhys / (DWORDLONG)1024U;
      avail_kb = mem.ullAvailPhys / (DWORDLONG)1024U;
    }
#if defined(_MSC_VER)
    sprintf_s(buf, sizeof(buf),
              "MemTotal: " POSIX_RW_U64_FMT " kB\nMemFree: " POSIX_RW_U64_FMT
              " kB\nMemAvailable: " POSIX_RW_U64_FMT
              " kB\nBuffers: 0 kB\nCached: 0 kB\nSwapCached: 0 kB\nSwapTotal: "
              "0 kB\nSwapFree: 0 kB\nShmem: 0 kB\nSReclaimable: 0 kB\n",
              total_kb, avail_kb, avail_kb);
#else
    sprintf(buf,
            "MemTotal: " POSIX_RW_U64_FMT " kB\nMemFree: " POSIX_RW_U64_FMT
            " kB\nMemAvailable: " POSIX_RW_U64_FMT
            " kB\nBuffers: 0 kB\nCached: 0 kB\nSwapCached: 0 kB\nSwapTotal: 0 "
            "kB\nSwapFree: 0 kB\nShmem: 0 kB\nSReclaimable: 0 kB\n",
            (unsigned long)total_kb, (unsigned long)avail_kb,
            (unsigned long)avail_kb);
#endif
    fputs(buf, tmp_f);
    rewind(tmp_f);
    return tmp_f;
  }

  if (strcmp(sub, "uptime") == 0) {
    unsigned long ticks = g_rw_hooks.get_tick_count_fn();
    tmp_f = safe_tmpfile();
    if (!tmp_f) {
      return NULL;
    }
#if defined(_MSC_VER)
    sprintf_s(buf, sizeof(buf), "%lu.%02lu %lu.%02lu\n", ticks / 1000UL,
              (ticks % 1000UL) / 10UL, ticks / 1000UL, (ticks % 1000UL) / 10UL);
#else
    sprintf(buf, "%lu.%02lu %lu.%02lu\n", ticks / 1000UL,
            (ticks % 1000UL) / 10UL, ticks / 1000UL, (ticks % 1000UL) / 10UL);
#endif
    fputs(buf, tmp_f);
    rewind(tmp_f);
    return tmp_f;
  }

  if (strcmp(sub, "loadavg") == 0) {
    tmp_f = safe_tmpfile();
    if (!tmp_f) {
      return NULL;
    }
    fputs("0.10 0.10 0.10 1/64 1000\n", tmp_f);
    rewind(tmp_f);
    return tmp_f;
  }

  if (strcmp(sub, "version") == 0) {
    tmp_f = safe_tmpfile();
    if (!tmp_f) {
      return NULL;
    }
    fputs("Linux version 6.1.0-windows-msvc (msvc@windows) #1 SMP PREEMPT\n",
          tmp_f);
    rewind(tmp_f);
    return tmp_f;
  }

  if (strcmp(sub, "stat") == 0) {
    tmp_f = safe_tmpfile();
    if (!tmp_f) {
      return NULL;
    }
    fputs("cpu  1000 0 500 8000 0 0 0 0 0 0\n"
          "cpu0 1000 0 500 8000 0 0 0 0 0 0\n"
          "intr 1000\n"
          "ctxt 2000\n"
          "btime 1700000000\n"
          "processes 128\n"
          "procs_running 1\n"
          "procs_blocked 0\n",
          tmp_f);
    rewind(tmp_f);
    return tmp_f;
  }

  if (strcmp(sub, "mounts") == 0) {
    tmp_f = safe_tmpfile();
    if (!tmp_f) {
      return NULL;
    }
    fputs("C:/ / ntfs rw,relatime 0 0\n", tmp_f);
    rewind(tmp_f);
    return tmp_f;
  }

  if (strcmp(sub, "filesystems") == 0) {
    tmp_f = safe_tmpfile();
    if (!tmp_f) {
      return NULL;
    }
    fputs("\tntfs\n\tvfat\nnodev\tproc\n", tmp_f);
    rewind(tmp_f);
    return tmp_f;
  }

  if (strcmp(sub, "swaps") == 0) {
    tmp_f = safe_tmpfile();
    if (!tmp_f) {
      return NULL;
    }
    fputs("Filename\t\t\t\tType\t\tSize\t\tUsed\t\tPriority\n", tmp_f);
    rewind(tmp_f);
    return tmp_f;
  }

  if (strcmp(sub, "cpuinfo") == 0) {
    tmp_f = safe_tmpfile();
    if (!tmp_f) {
      return NULL;
    }
    fputs("processor\t: 0\nvendor_id\t: GenuineIntel\nmodel name\t: x86_64 "
          "CPU\n\n",
          tmp_f);
    rewind(tmp_f);
    return tmp_f;
  }

  if ((sub[0] >= '0' && sub[0] <= '9') || strncmp(sub, "self", 4) == 0) {
    unsigned long pid = (strncmp(sub, "self", 4) == 0)
                            ? g_rw_hooks.get_current_pid_fn()
                            : strtoul(sub, NULL, 10);
    const char *slash = strchr(sub, '/');
    if (!slash) {
      slash = strchr(sub, '\\');
    }
    if (slash) {
      const char *leaf = slash + 1;
      if (strcmp(leaf, "stat") == 0) {
        tmp_f = safe_tmpfile();
        if (!tmp_f) {
          return NULL;
        }
#if defined(_MSC_VER)
        sprintf_s(buf, sizeof(buf),
                  "%lu (busybox) R 1 %lu %lu 0 -1 4194304 100 0 0 0 10 5 0 0 "
                  "20 0 1 0 100 4096000 1000 18446744073709551615 0 0 0 0 0 0 "
                  "0 0 0 0 0 0 17 0 0 0 0 0 0\n",
                  pid, pid, pid);
#else
        sprintf(buf,
                "%lu (busybox) R 1 %lu %lu 0 -1 4194304 100 0 0 0 10 5 0 0 20 "
                "0 1 0 100 4096000 1000 18446744073709551615 0 0 0 0 0 0 0 0 "
                "0 0 0 0 17 0 0 0 0 0 0\n",
                pid, pid, pid);
#endif
        fputs(buf, tmp_f);
        rewind(tmp_f);
        return tmp_f;
      }
      if (strcmp(leaf, "cmdline") == 0 || strcmp(leaf, "comm") == 0) {
        tmp_f = safe_tmpfile();
        if (!tmp_f) {
          return NULL;
        }
        fputs("busybox\n", tmp_f);
        rewind(tmp_f);
        return tmp_f;
      }
      if (strcmp(leaf, "status") == 0) {
        tmp_f = safe_tmpfile();
        if (!tmp_f) {
          return NULL;
        }
#if defined(_MSC_VER)
        sprintf_s(buf, sizeof(buf),
                  "Name:\tbusybox\nState:\tR (running)\nPid:\t%lu\nPPid:\t1\n"
                  "Uid:\t0\t0\t0\t0\nGid:\t0\t0\t0\t0\n",
                  pid);
#else
        sprintf(buf,
                "Name:\tbusybox\nState:\tR (running)\nPid:\t%lu\nPPid:\t1\n"
                "Uid:\t0\t0\t0\t0\nGid:\t0\t0\t0\t0\n",
                pid);
#endif
        fputs(buf, tmp_f);
        rewind(tmp_f);
        return tmp_f;
      }
    }
  }

  return NULL;
}

/**
 * @brief Opens a stdio stream with POSIX and shared-logfile (_SH_DENYNO)
 * semantics on Windows (FILE_SHARE_READ | FILE_SHARE_WRITE |
 * FILE_SHARE_DELETE).
 * @param[in] pathname Null-terminated file or virtual /proc path.
 * @param[in] mode Standard stdio mode string ("r", "w", "a", "+", etc.).
 * @return Open FILE stream pointer on success, or NULL on error with errno set.
 */
FILE *posix_fopen(const char *pathname, const char *mode) {
  int flags = 0;
  DWORD dwAccess = 0, dwCreation = OPEN_EXISTING;
  char abs_path[2048];
  void *h;
  int fd;
  FILE *f;
  char clean_mode[8];
  int mi = 0;
  const char *mp;

  if (!pathname || !mode) {
    errno = EINVAL;
    return NULL;
  }
  if (pathname[0] == '\0') {
    errno = ENOENT;
    return NULL;
  }

  {
    char base_m = '\0';
    int has_plus = 0;
    for (mp = mode; *mp; mp++) {
      if (*mp == 'r' || *mp == 'w' || *mp == 'a') {
        if (base_m == '\0') {
          base_m = *mp;
        }
      } else if (*mp == '+') {
        has_plus = 1;
      }
    }
    clean_mode[mi++] = (base_m != '\0') ? base_m : 'r';
    if (has_plus) {
      clean_mode[mi++] = '+';
    }
    clean_mode[mi++] = 'b';
    clean_mode[mi] = '\0';
    mode = clean_mode;
  }

  f = open_virtual_proc_stream(pathname);
  if (f != NULL) {
    return f;
  }

  if (strchr(mode, 'r')) {
    flags |= _O_RDONLY;
    dwAccess |= GENERIC_READ;
  }
  if (strchr(mode, 'w')) {
    flags |= _O_WRONLY | _O_CREAT | _O_TRUNC;
    dwAccess |= GENERIC_WRITE;
    dwCreation = CREATE_ALWAYS;
  }
  if (strchr(mode, 'a')) {
    flags |= _O_WRONLY | _O_CREAT | _O_APPEND;
    dwAccess |= GENERIC_WRITE;
    dwCreation = OPEN_ALWAYS;
  }
  if (strchr(mode, '+')) {
    flags &= ~(_O_RDONLY | _O_WRONLY);
    flags |= _O_RDWR;
    dwAccess |= GENERIC_READ | GENERIC_WRITE;
  }
  flags |= _O_BINARY;

  if (pathname[0] != '/' && pathname[0] != '\\' && pathname[1] != ':') {
    char cwd[1024];
    size_t cwd_len;
    size_t path_len = strlen(pathname);
    if (g_rw_hooks.get_current_dir_fn(sizeof(cwd), cwd) == 0) {
      errno = ENOENT;
      return NULL;
    }
    cwd_len = strlen(cwd);
    if (cwd_len + 1U + path_len >= sizeof(abs_path)) {
      errno = ENAMETOOLONG;
      return NULL;
    }
#if defined(_MSC_VER)
    strcpy_s(abs_path, sizeof(abs_path), cwd);
    strcat_s(abs_path, sizeof(abs_path), "\\");
    strcat_s(abs_path, sizeof(abs_path), pathname);
#else
    memcpy(abs_path, cwd, cwd_len);
    abs_path[cwd_len] = '\\';
    memcpy(abs_path + cwd_len + 1U, pathname, path_len + 1U);
#endif
  } else {
    size_t path_len = strlen(pathname);
    if (path_len >= sizeof(abs_path)) {
      errno = ENAMETOOLONG;
      return NULL;
    }
#if defined(_MSC_VER)
    strcpy_s(abs_path, sizeof(abs_path), pathname);
#else
    memcpy(abs_path, pathname, path_len + 1U);
#endif
  }

  h = g_rw_hooks.create_file_fn(abs_path, dwAccess,
                                FILE_SHARE_READ | FILE_SHARE_WRITE |
                                    FILE_SHARE_DELETE,
                                NULL, dwCreation, FILE_ATTRIBUTE_NORMAL, NULL);
  if (h == (void *)INVALID_HANDLE_VALUE) {
    DWORD err = g_rw_hooks.get_last_error_fn();
    if (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND) {
      errno = ENOENT;
    } else if (err == ERROR_ACCESS_DENIED || err == ERROR_SHARING_VIOLATION) {
      errno = EACCES;
    } else {
      errno = (int)err;
    }
    return NULL;
  }
  fd = g_rw_hooks.open_osfhandle_fn((intptr_t)h, flags);
  if (fd == -1) {
    (void)g_rw_hooks.close_handle_fn(h);
    return NULL;
  }
  f = g_rw_hooks.fdopen_fn(fd, mode);
  if (f == NULL) {
    (void)g_rw_hooks.close_fn(fd);
    return NULL;
  }
  return f;
}

struct posix_socket_stream_entry {
  FILE *stream;
  SOCKET sock;
  int eof_flag;
  int err_flag;
};

static struct posix_socket_stream_entry g_socket_streams[64];

/** @brief Maximum number of half-closed TCP sockets awaiting peer FIN. */
#define POSIX_LINGER_RING_CAP 16

/**
 * @brief Entry tracking a half-closed Winsock stream socket awaiting peer FIN
 * or timeout before final closesocket().
 */
struct posix_linger_socket_entry {
  SOCKET sock;               /**< Half-closed Winsock handle. */
  unsigned long deadline_ms; /**< Tick count expiration deadline. */
};

/** @brief Fixed-capacity table of half-closed sockets preventing AFD RSTs. */
static struct posix_linger_socket_entry g_linger_sockets[POSIX_LINGER_RING_CAP];
/** @brief Number of active entries in g_linger_sockets. */
static int g_linger_socket_count = 0;
/** @brief Non-zero once atexit cleanup for g_linger_sockets is registered. */
static int g_linger_atexit_registered = 0;

/**
 * @brief Drains queued unread bytes from a non-blocking Winsock stream socket.
 * @param[in] s Winsock SOCKET handle to drain.
 * @return 1 if peer closed or socket errored (ready for closesocket), or 0 if
 * peer send half is still open (WSAEWOULDBLOCK).
 */
static int posix_drain_socket_nonblocking(SOCKET s) {
  char drain_buf[2048];
  u_long nb_mode = 1UL;
  (void)ioctlsocket(s, (long)FIONBIO, &nb_mode);
  for (;;) {
    int n = recv(s, drain_buf, (int)sizeof(drain_buf), 0);
    if (n > 0) {
      continue;
    }
    if (n == 0 || WSAGetLastError() != WSAEWOULDBLOCK) {
      return 1;
    }
    return 0;
  }
}

/**
 * @brief Reaps half-closed TCP sockets whose peer closed or whose linger
 * window expired.
 * @param[in] force_all Non-zero to drain and close all queued sockets
 * immediately.
 */
static void posix_reap_linger_sockets(int force_all) {
  unsigned long now_ms;
  int i = 0;
  if (g_linger_socket_count <= 0) {
    return;
  }
  now_ms = g_rw_hooks.get_tick_count_fn();
  while (i < g_linger_socket_count) {
    SOCKET ls = g_linger_sockets[i].sock;
    int expired =
        force_all || ((long)(now_ms - g_linger_sockets[i].deadline_ms) >= 0L);
    int peer_done = posix_drain_socket_nonblocking(ls);
    if (peer_done || expired) {
      int j;
      (void)closesocket(ls);
      for (j = i + 1; j < g_linger_socket_count; j++) {
        g_linger_sockets[j - 1] = g_linger_sockets[j];
      }
      g_linger_socket_count--;
    } else {
      i++;
    }
  }
}

/**
 * @brief Process-exit callback flushing any remaining half-closed TCP sockets.
 */
static void posix_atexit_flush_linger_sockets(void) {
  posix_reap_linger_sockets(1);
}

/**
 * @brief Closes a Winsock descriptor gracefully, sending TCP FIN via SD_SEND
 * and deferring final closesocket() briefly when the peer has not yet closed
 * so Windows AFD does not emit an abortive RST discarding unread peer replies.
 * @param[in] s Candidate Winsock SOCKET handle.
 * @param[in] send_shutdown_on_mock Non-zero to invoke shutdown_fn under custom
 * test hooks.
 * @return 0 on success, or SOCKET_ERROR on failure.
 */
static int posix_graceful_closesocket(SOCKET s, int send_shutdown_on_mock) {
  int sock_type = 0;
  int optlen = (int)sizeof(sock_type);
  union {
    struct sockaddr sa;
    char storage[128];
  } peer_buf;
  int peer_len = (int)sizeof(peer_buf);
  struct linger lng;
  int lng_len = (int)sizeof(lng);

  if (g_rw_hooks.closesocket_fn != default_rw_closesocket ||
      g_rw_hooks.shutdown_fn != default_rw_shutdown) {
    if (send_shutdown_on_mock) {
      (void)g_rw_hooks.shutdown_fn((uintptr_t)s, SD_SEND);
    }
    return g_rw_hooks.closesocket_fn((uintptr_t)s);
  }

  posix_reap_linger_sockets(0);

  if (getsockopt(s, SOL_SOCKET, SO_TYPE, (char *)&sock_type, &optlen) != 0 ||
      sock_type != SOCK_STREAM) {
    return closesocket(s);
  }
  if (getpeername(s, &peer_buf.sa, &peer_len) != 0) {
    return closesocket(s);
  }
  lng.l_onoff = 0;
  lng.l_linger = 0;
  if (getsockopt(s, SOL_SOCKET, SO_LINGER, (char *)&lng, &lng_len) == 0 &&
      lng.l_onoff != 0 && lng.l_linger == 0) {
    return closesocket(s);
  }

  (void)shutdown(s, SD_SEND);
  if (posix_drain_socket_nonblocking(s)) {
    int rc = closesocket(s);
    posix_reap_linger_sockets(0);
    return rc;
  }

  if (!g_linger_atexit_registered) {
    g_linger_atexit_registered = 1;
    (void)atexit(posix_atexit_flush_linger_sockets);
  }
  if (g_linger_socket_count >= POSIX_LINGER_RING_CAP) {
    SOCKET evicted = g_linger_sockets[0].sock;
    int j;
    for (j = 1; j < g_linger_socket_count; j++) {
      g_linger_sockets[j - 1] = g_linger_sockets[j];
    }
    g_linger_socket_count--;
    (void)posix_drain_socket_nonblocking(evicted);
    (void)closesocket(evicted);
  }
  g_linger_sockets[g_linger_socket_count].sock = s;
  g_linger_sockets[g_linger_socket_count].deadline_ms =
      g_rw_hooks.get_tick_count_fn() + 500UL;
  g_linger_socket_count++;
  return 0;
}

/** @brief Clears all registered socket stream entries for isolated testing. */
void posix_rw_reset_socket_streams(void) {
  posix_reap_linger_sockets(1);
  memset(g_socket_streams, 0, sizeof(g_socket_streams));
}

static void register_socket_stream(FILE *stream, SOCKET sock) {
  int i;
  for (i = 0; i < 64; i++) {
    if (g_socket_streams[i].stream == stream ||
        g_socket_streams[i].stream == NULL) {
      g_socket_streams[i].stream = stream;
      g_socket_streams[i].sock = sock;
      g_socket_streams[i].eof_flag = 0;
      g_socket_streams[i].err_flag = 0;
      return;
    }
  }
}

static struct posix_socket_stream_entry *
find_socket_stream_entry(FILE *stream) {
  int i;
  for (i = 0; i < 64; i++) {
    if (g_socket_streams[i].stream == stream) {
      return &g_socket_streams[i];
    }
  }
  return NULL;
}

/** @brief Checks if a CRT file descriptor refers to a Winsock socket without
 * altering errno. */
static int is_crt_fd_socket(int fd, SOCKET *out_sock) {
  int saved_err = errno;
  SOCKET sock = GET_SOCKET(fd);
  int optval = 0;
  int optlen = sizeof(optval);
  if (sock != (SOCKET)-1 && sock != 0 &&
      g_rw_hooks.getsockopt_fn(sock, SOL_SOCKET, SO_TYPE, (char *)&optval,
                               &optlen) == 0) {
    errno = saved_err;
    *out_sock = sock;
    return 1;
  }
  errno = saved_err;
  return 0;
}

static int is_stream_socket(FILE *stream, SOCKET *out_sock) {
  struct posix_socket_stream_entry *ent = find_socket_stream_entry(stream);
  int fd;
  int saved_err;
  if (ent != NULL) {
    *out_sock = ent->sock;
    return 1;
  }
  saved_err = errno;
  fd = g_rw_hooks.fileno_fn(stream);
  errno = saved_err;
  if (fd >= 0 && is_crt_fd_socket(fd, out_sock)) {
    return 1;
  }
  return 0;
}

/** @brief Associate stream with file descriptor or socket. */
FILE *posix_fdopen(intptr_t fd, const char *mode) {
  char clean_mode[8];
  int mi = 0;
  const char *mp;
  int crt_fd = (int)fd;
  SOCKET sock = 0;
  FILE *f;

  if (fd < 0 || !mode) {
    errno = EINVAL;
    return NULL;
  }

  for (mp = mode; *mp && mi < 6; mp++) {
    if (*mp == 'r' || *mp == 'w' || *mp == 'a' || *mp == '+') {
      clean_mode[mi++] = *mp;
    }
  }
  if (mi == 0) {
    clean_mode[mi++] = 'r';
  }
  clean_mode[mi++] = 'b';
  clean_mode[mi] = '\0';

  if (is_crt_fd_socket((int)fd, &sock)) {
    f = safe_tmpfile();
    if (f != NULL) {
      register_socket_stream(f, sock);
      return f;
    }
    errno = EBADF;
    return NULL;
  }

  if (safe_get_osfhandle(fd) == -1) {
    int flags = _O_BINARY;
    if (strchr(clean_mode, '+')) {
      flags |= _O_RDWR;
    } else if (strchr(clean_mode, 'w') || strchr(clean_mode, 'a')) {
      flags |= _O_WRONLY;
    } else {
      flags |= _O_RDONLY;
    }
    crt_fd = g_rw_hooks.open_osfhandle_fn(fd, flags);
    if (crt_fd == -1) {
      errno = EBADF;
      return NULL;
    }
  }
  return g_rw_hooks.fdopen_fn(crt_fd, clean_mode);
}

/** @brief Read a line from stream or socket-backed stream. */
char *posix_fgets(char *s, int size, FILE *stream) {
  SOCKET sock;
  if (!s || size <= 0 || !stream) {
    return NULL;
  }
  if (is_stream_socket(stream, &sock)) {
    struct posix_socket_stream_entry *ent = find_socket_stream_entry(stream);
    int pos = 0;
    while (pos < size - 1) {
      char ch;
      int r = g_rw_hooks.recv_fn(sock, &ch, 1, 0);
      if (r <= 0) {
        if (r == 0) {
          if (ent != NULL) {
            ent->eof_flag = 1;
          }
        } else {
          int werr = g_rw_hooks.wsa_get_last_error_fn();
          if (werr == WSAEWOULDBLOCK || werr == WSAEINPROGRESS) {
            errno = EAGAIN;
          }
          if (ent != NULL) {
            ent->err_flag = 1;
          }
        }
        if (pos == 0) {
          return NULL;
        }
        break;
      }
      s[pos++] = ch;
      if (ch == '\n') {
        break;
      }
    }
    s[pos] = '\0';
    return s;
  }
  return fgets(s, size, stream);
}

/** @brief Test end-of-file indicator on stream or socket-backed stream. */
int posix_feof(FILE *stream) {
  struct posix_socket_stream_entry *ent;
  if (!stream) {
    return 0;
  }
  ent = find_socket_stream_entry(stream);
  if (ent != NULL) {
    return ent->eof_flag;
  }
  return feof(stream);
}

/** @brief Test error indicator on stream or socket-backed stream. */
int posix_ferror(FILE *stream) {
  struct posix_socket_stream_entry *ent;
  if (!stream) {
    return 0;
  }
  ent = find_socket_stream_entry(stream);
  if (ent != NULL) {
    return ent->err_flag;
  }
  return ferror(stream);
}

/** @brief Return integer file descriptor or socket for stream. */
int posix_fileno(FILE *stream) {
  struct posix_socket_stream_entry *ent;
  if (!stream) {
    errno = EINVAL;
    return -1;
  }
  ent = find_socket_stream_entry(stream);
  if (ent != NULL) {
    return (int)ent->sock;
  }
  return g_rw_hooks.fileno_fn(stream);
}

/** @brief Close stream or socket-backed stream. */
int posix_fclose(FILE *stream) {
  struct posix_socket_stream_entry *ent;
  int ms_rc;
  int close_rc;
  if (!stream) {
    errno = EINVAL;
    return EOF;
  }
  ms_rc = finalize_memstream_on_close(stream);
  ent = find_socket_stream_entry(stream);
  if (ent != NULL) {
    SOCKET s = ent->sock;
    ent->stream = NULL;
    ent->sock = 0;
    ent->eof_flag = 0;
    ent->err_flag = 0;
    (void)g_rw_hooks.shutdown_fn(s, SD_SEND);
    (void)g_rw_hooks.closesocket_fn(s);
  }
  close_rc = fclose(stream);
  return (ms_rc != 0) ? ms_rc : close_rc;
}

/** @brief Read a character from stream or socket-backed stream. */
int posix_fgetc(FILE *stream) {
  SOCKET sock;
  if (!stream) {
    return EOF;
  }
  if (is_stream_socket(stream, &sock)) {
    struct posix_socket_stream_entry *ent = find_socket_stream_entry(stream);
    unsigned char ch;
    int r = g_rw_hooks.recv_fn(sock, (char *)&ch, 1, 0);
    if (r <= 0) {
      if (r == 0) {
        if (ent != NULL) {
          ent->eof_flag = 1;
        }
      } else {
        int werr = g_rw_hooks.wsa_get_last_error_fn();
        if (werr == WSAEWOULDBLOCK || werr == WSAEINPROGRESS) {
          errno = EAGAIN;
        }
        if (ent != NULL) {
          ent->err_flag = 1;
        }
      }
      return EOF;
    }
    return (int)ch;
  }
  return fgetc(stream);
}

/** @brief Write formatted output to stream or socket-backed stream. */
int posix_fprintf(FILE *stream, const char *format, ...) {
  va_list ap;
  SOCKET sock;
  int ret;
  if (!stream || !format) {
    return -1;
  }
  if (is_stream_socket(stream, &sock)) {
    char *buf = NULL;
    int len;
    va_start(ap, format);
    len = g_rw_hooks.vscprintf_fn(format, ap);
    va_end(ap);
    if (len < 0) {
      return -1;
    }
    buf = (char *)g_rw_hooks.malloc_fn((size_t)len + 1U);
    if (!buf) {
      return -1;
    }
    va_start(ap, format);
    ret = g_rw_hooks.vsprintf_buf_fn(buf, (size_t)len + 1U, format, ap);
    va_end(ap);
    if (ret > 0) {
      ret = g_rw_hooks.send_fn(sock, buf, ret, 0);
    }
    g_rw_hooks.free_fn(buf);
    return ret;
  }
  va_start(ap, format);
  ret = vfprintf(stream, format, ap);
  va_end(ap);
  return ret;
}

/** @brief Read binary data from stream or socket-backed stream. */
size_t posix_fread(void *ptr, size_t size, size_t nmemb, FILE *stream) {
  SOCKET sock;
  if (!ptr || size == 0 || nmemb == 0 || !stream) {
    return 0;
  }
  if (is_stream_socket(stream, &sock)) {
    struct posix_socket_stream_entry *ent = find_socket_stream_entry(stream);
    size_t total = size * nmemb;
    size_t got = 0;
    while (got < total) {
      int r =
          g_rw_hooks.recv_fn(sock, (char *)ptr + got, (int)(total - got), 0);
      if (r <= 0) {
        if (r == 0) {
          if (ent != NULL) {
            ent->eof_flag = 1;
          }
        } else {
          int werr = g_rw_hooks.wsa_get_last_error_fn();
          if (werr == WSAEWOULDBLOCK || werr == WSAEINPROGRESS ||
              werr == WSAETIMEDOUT) {
            if (got == 0) {
              errno = EAGAIN;
            }
          } else if (ent != NULL) {
            ent->err_flag = 1;
          }
        }
        break;
      }
      got += (size_t)r;
      if (size == 1) {
        break;
      }
    }
    return got / size;
  }
  return fread(ptr, size, nmemb, stream);
}

/** @brief Write binary data to stream or socket-backed stream. */
size_t posix_fwrite(const void *ptr, size_t size, size_t nmemb, FILE *stream) {
  SOCKET sock;
  if (!ptr || size == 0 || nmemb == 0 || !stream) {
    return 0;
  }
  if (is_stream_socket(stream, &sock)) {
    size_t total = size * nmemb;
    int r = g_rw_hooks.send_fn(sock, (const char *)ptr, (int)total, 0);
    if (r <= 0) {
      return 0;
    }
    return (size_t)r / size;
  }
  return fwrite(ptr, size, nmemb, stream);
}

/**
 * @brief Opens a file descriptor with POSIX semantics on Windows, defaulting
 * O_CREAT permissions safely to read/write (0666) even for 2-argument calls.
 * @param[in] pathname Null-terminated path to open.
 * @param[in] flags Access and creation flags (O_RDONLY, O_WRONLY, O_RDWR,
 * O_CREAT, O_TRUNC, O_EXCL, O_APPEND).
 * @return Non-negative file descriptor on success, or -1 on error with errno.
 */
int posix_open(const char *pathname, int flags, ...) {
  DWORD dwDesiredAccess = 0;
  DWORD dwShareMode = FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE;
  DWORD dwCreationDisposition = OPEN_EXISTING;
  DWORD dwFlagsAndAttributes = FILE_ATTRIBUTE_NORMAL;
  void *hFile;
  int fd_flags;
  int fd;
  FILE *vproc;

  if (!pathname) {
    errno = EINVAL;
    return -1;
  }
  while (pathname[0] == '/' && pathname[1] == '/') {
    pathname++;
  }

  vproc = open_virtual_proc_stream(pathname);
  if (vproc != NULL) {
    int vfd = g_rw_hooks.dup_fn(g_rw_hooks.fileno_fn(vproc));
    fclose(vproc);
    return vfd;
  }

  if ((flags & 3) == O_RDONLY) {
    dwDesiredAccess = GENERIC_READ;
  } else if ((flags & 3) == O_WRONLY) {
    dwDesiredAccess = GENERIC_WRITE;
  } else if ((flags & 3) == O_RDWR) {
    dwDesiredAccess = GENERIC_READ | GENERIC_WRITE;
  }

  if ((flags & O_CREAT) && (flags & O_EXCL)) {
    dwCreationDisposition = CREATE_NEW;
  } else if ((flags & O_CREAT) && (flags & O_TRUNC)) {
    dwCreationDisposition = CREATE_ALWAYS;
  } else if (flags & O_TRUNC) {
    dwCreationDisposition = TRUNCATE_EXISTING;
  } else if (flags & O_CREAT) {
    dwCreationDisposition = OPEN_ALWAYS;
  }

  if ((flags & 3) == O_RDONLY && !(flags & (O_CREAT | O_TRUNC))) {
    DWORD attr = g_rw_hooks.get_file_attributes_fn(pathname);
    if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY)) {
      dwFlagsAndAttributes |= 0x02000000UL; /* FILE_FLAG_BACKUP_SEMANTICS */
    }
  }

  hFile = g_rw_hooks.create_file_fn(pathname, dwDesiredAccess, dwShareMode,
                                    NULL, dwCreationDisposition,
                                    dwFlagsAndAttributes, NULL);
  if (hFile == (void *)INVALID_HANDLE_VALUE) {
    DWORD err = g_rw_hooks.get_last_error_fn();
    if (err == ERROR_FILE_EXISTS || err == ERROR_ALREADY_EXISTS) {
      errno = EEXIST;
    } else if (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND) {
      errno = ENOENT;
    } else if (err == ERROR_ACCESS_DENIED) {
      DWORD attr = g_rw_hooks.get_file_attributes_fn(pathname);
      if (attr != INVALID_FILE_ATTRIBUTES &&
          (attr & FILE_ATTRIBUTE_DIRECTORY)) {
        errno = EISDIR;
      } else {
        errno = EACCES;
      }
    } else {
      errno = EINVAL;
    }
    return -1;
  }

  fd_flags = _O_BINARY;
  if (flags & O_APPEND) {
    fd_flags |= _O_APPEND;
  }
  if ((flags & 3) == O_RDONLY) {
    fd_flags |= _O_RDONLY;
  } else if ((flags & 3) == O_WRONLY) {
    fd_flags |= _O_WRONLY;
  } else if ((flags & 3) == O_RDWR) {
    fd_flags |= _O_RDWR;
  }

  fd = g_rw_hooks.open_osfhandle_fn((intptr_t)hFile, fd_flags);
  if (fd == -1) {
    (void)g_rw_hooks.close_handle_fn(hFile);
    errno = EMFILE;
    return -1;
  }
  return fd;
}

/** @brief Create file descriptor with POSIX semantics. */
int posix_creat(const char *pathname, mode_t mode) {
  return posix_open(pathname, O_WRONLY | O_CREAT | O_TRUNC, mode);
}

static int map_wsa_rw_error(int err) {
  if (err == WSAEWOULDBLOCK || err == WSAETIMEDOUT) {
    return EWOULDBLOCK;
  }
  if (err == WSAECONNRESET) {
    return ECONNRESET;
  }
  if (err == WSAEINPROGRESS) {
    return EINPROGRESS;
  }
  if (err == WSAEALREADY) {
    return EALREADY;
  }
  if (err == WSAEMSGSIZE) {
    return EMSGSIZE;
  }
  if (err == WSAEADDRINUSE) {
    return EADDRINUSE;
  }
  if (err == WSAEADDRNOTAVAIL) {
    return EADDRNOTAVAIL;
  }
  if (err == WSAECONNABORTED) {
    return ECONNABORTED;
  }
  if (err == WSAECONNREFUSED) {
    return ECONNREFUSED;
  }
  return err;
}

/** @brief Read from file descriptor or socket with POSIX semantics. */
ssize_t posix_read(intptr_t fd, void *buf, size_t count) {
  int ret;
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  if (!buf) {
    errno = EINVAL;
    return -1;
  }
  if (!is_socket(fd)) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
    _invalid_parameter_handler old =
        _set_invalid_parameter_handler(my_invalid_parameter_handler);
#endif
    intptr_t osfh = safe_get_osfhandle(fd);
    if (osfh != -1) {
      int rret = g_rw_hooks.read_fn((int)fd, buf, (unsigned int)count);
#if defined(_MSC_VER) && _MSC_VER >= 1400
      (void)_set_invalid_parameter_handler(old);
#endif
      if (rret == -1 && errno == EINVAL) {
        errno = EBADF;
      }
      return rret;
    }
#if defined(_MSC_VER) && _MSC_VER >= 1400
    (void)_set_invalid_parameter_handler(old);
#endif
  }
  ret = g_rw_hooks.recv_fn(GET_SOCKET(fd), (char *)buf, (int)count, 0);
  if (ret == SOCKET_ERROR) {
    int err = g_rw_hooks.wsa_get_last_error_fn();
    if (err == WSANOTINITIALISED) {
      WSADATA wsaData;
      if (g_rw_hooks.wsa_startup_fn(MAKEWORD(2, 2), &wsaData) != 0) {
        return -1;
      }
      ret = g_rw_hooks.recv_fn(GET_SOCKET(fd), (char *)buf, (int)count, 0);
      if (ret != SOCKET_ERROR) {
        return ret;
      }
      err = g_rw_hooks.wsa_get_last_error_fn();
    }
    if (err == WSAENOTSOCK || err == WSAEOPNOTSUPP ||
        err == WSANOTINITIALISED) {
      DWORD bytes_read = 0;
      if (g_rw_hooks.read_file_fn((void *)fd, buf, (DWORD)count, &bytes_read,
                                  NULL)) {
        return (int)bytes_read;
      }
      errno = EBADF;
      return -1;
    }
    errno = map_wsa_rw_error(err);
    return -1;
  }
  return ret;
}

/** @brief Write to file descriptor or socket with POSIX semantics. */
ssize_t posix_write(intptr_t fd, const void *buf, size_t count) {
  int ret;
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  if (!buf) {
    errno = EINVAL;
    return -1;
  }
  if (!is_socket(fd)) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
    _invalid_parameter_handler old =
        _set_invalid_parameter_handler(my_invalid_parameter_handler);
#endif
    intptr_t osfh = safe_get_osfhandle(fd);
    if (osfh != -1) {
      int wret = g_rw_hooks.write_fn((int)fd, buf, (unsigned int)count);
#if defined(_MSC_VER) && _MSC_VER >= 1400
      (void)_set_invalid_parameter_handler(old);
#endif
      if (wret == -1 && errno == EINVAL) {
        errno = EBADF;
      }
      return wret;
    }
#if defined(_MSC_VER) && _MSC_VER >= 1400
    (void)_set_invalid_parameter_handler(old);
#endif
  }
  ret = g_rw_hooks.send_fn(GET_SOCKET(fd), (const char *)buf, (int)count, 0);
  if (ret == SOCKET_ERROR) {
    int err = g_rw_hooks.wsa_get_last_error_fn();
    if (err == WSANOTINITIALISED) {
      WSADATA wsaData;
      if (g_rw_hooks.wsa_startup_fn(MAKEWORD(2, 2), &wsaData) != 0) {
        return -1;
      }
      ret =
          g_rw_hooks.send_fn(GET_SOCKET(fd), (const char *)buf, (int)count, 0);
      if (ret != SOCKET_ERROR) {
        return ret;
      }
      err = g_rw_hooks.wsa_get_last_error_fn();
    }
    if (err == WSAENOTSOCK || err == WSAEOPNOTSUPP ||
        err == WSANOTINITIALISED) {
      DWORD written = 0;
      OVERLAPPED ov;
      memset(&ov, 0, sizeof(ov));
      if (g_rw_hooks.write_file_fn((void *)fd, buf, (DWORD)count, &written,
                                   &ov)) {
        return (int)written;
      }
      if (g_rw_hooks.get_last_error_fn() == ERROR_IO_PENDING) {
        if (g_rw_hooks.get_overlapped_result_fn((void *)fd, &ov, &written, 1)) {
          return (int)written;
        }
      }
      errno = EBADF;
      return -1;
    }
    errno = map_wsa_rw_error(err);
    return -1;
  }
  return ret;
}

/** @brief Close file descriptor or socket with POSIX semantics. */
int posix_close(intptr_t fd) {
  SOCKET s;
  int ret;
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  if (fd >= 100 && fd < 1024 && posix_lookup_crt_socket(fd) == 0) {
    if (g_rw_hooks.epoll_close_fn((int)fd) == 0) {
      return 0;
    }
  }
  s = GET_SOCKET(fd);
  (void)clear_nonblock(s);
  (void)clear_as_socket(fd);
  if (fd < 65536 &&
      (posix_get_dup_socket(fd) != 0 || posix_lookup_crt_socket(fd) != 0)) {
    intptr_t sock_h = posix_get_dup_socket(fd);
    int other_fd;
    int shared = 0;
    if (sock_h == 0) {
      sock_h = posix_lookup_crt_socket(fd);
    }
    if (fd < 64) {
      posix_set_dup_socket(fd, 0);
    }
    posix_register_crt_socket(fd, 0);
    for (other_fd = 0; other_fd < 64; other_fd++) {
      if (posix_get_dup_socket(other_fd) == sock_h) {
        shared = 1;
        break;
      }
    }
    if (!shared && sock_h > 0 && sock_h < 65536 &&
        posix_lookup_crt_socket(sock_h) == sock_h) {
      shared = 1;
    }
    if (!shared) {
      (void)posix_graceful_closesocket((SOCKET)sock_h, 1);
    }
    return 0;
  }
  ret = posix_graceful_closesocket(s, 0);
  if (ret == SOCKET_ERROR) {
    int err = g_rw_hooks.wsa_get_last_error_fn();
    if (err == WSAENOTSOCK || err == WSAEOPNOTSUPP ||
        err == WSANOTINITIALISED) {
      int cret;
#if defined(_MSC_VER) && _MSC_VER >= 1400
      _invalid_parameter_handler old =
          _set_invalid_parameter_handler(my_invalid_parameter_handler);
#endif
      cret = g_rw_hooks.close_fn((int)fd);
#if defined(_MSC_VER) && _MSC_VER >= 1400
      (void)_set_invalid_parameter_handler(old);
#endif
      return cret;
    }
    errno = err;
    return -1;
  }
  return ret;
}

/** @brief Reposition read/write file offset with POSIX ESPIPE semantics. */
posix_rw_off_t posix_lseek(int fd, posix_rw_off_t offset, int whence) {
  posix_rw_off_t res;
  ptrdiff_t h;
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  h = safe_get_osfhandle(fd);
  if (h != -1) {
    DWORD ftype = g_rw_hooks.get_file_type_fn((void *)h);
    if (ftype == 3UL /* FILE_TYPE_PIPE */ ||
        ftype == 2UL /* FILE_TYPE_CHAR */) {
      errno = ESPIPE;
      return -1;
    }
  }
  res = g_rw_hooks.lseek_fn(fd, offset, whence);
  if (res == -1 && errno == EINVAL &&
      (whence == SEEK_SET || whence == SEEK_CUR || whence == SEEK_END)) {
    if (h != -1 &&
        g_rw_hooks.get_file_type_fn((void *)h) != 1UL /* FILE_TYPE_DISK */) {
      errno = ESPIPE;
    }
  }
  return res;
}

/** @brief Duplicate file descriptor with POSIX semantics. */
int posix_dup(int oldfd) {
  int ret;
  if (oldfd < 0) {
    errno = EBADF;
    return -1;
  }
  ret = g_rw_hooks.dup_fn(oldfd);
  if (ret != -1 && is_socket(oldfd)) {
    (void)mark_as_socket(ret);
  }
  return ret;
}

/** @brief Duplicate file descriptor with POSIX semantics. */
int posix_dup2(int oldfd, int newfd) {
  int ret;
  SOCKET sock = 0;
  if (oldfd < 0 || newfd < 0) {
    errno = EBADF;
    return -1;
  }
  if (oldfd == newfd) {
    return newfd;
  }
  if (newfd < 64 && (is_socket(oldfd) || is_crt_fd_socket(oldfd, &sock))) {
    if (sock == 0) {
      sock = GET_SOCKET(oldfd);
    }
    posix_set_dup_socket(newfd, (intptr_t)sock);
    (void)mark_as_socket(newfd);
    return newfd;
  }
  if (newfd < 64) {
    posix_set_dup_socket(newfd, 0);
  }
  ret = g_rw_hooks.dup2_fn(oldfd, newfd);
  if (ret != -1) {
    if (is_socket(oldfd)) {
      (void)mark_as_socket(newfd);
    } else {
      (void)clear_as_socket(newfd);
      if (newfd <= 2) {
        ptrdiff_t h = safe_get_osfhandle(newfd);
        if (h != -1) {
          DWORD std_id = (newfd == 0)
                             ? (DWORD)-10
                             : ((newfd == 1) ? (DWORD)-11 : (DWORD)-12);
          (void)g_rw_hooks.set_std_handle_fn(std_id, (void *)h);
        }
      }
    }
    return newfd;
  }
  return -1;
}

#else

#undef fopen
#undef open
#undef creat
#undef close
#undef read
#undef write
#undef lseek
#undef dup
#undef dup2
#undef fclose
#undef fflush
#undef open_memstream

#ifndef EFAULT
/** @brief Fallback EFAULT error code for invalid memory buffer pointers. */
#define EFAULT 14
#endif

/** @brief Base descriptor value assigned to virtual random file descriptors. */
#define POSIX_RW_VRANDOM_FD_BASE 10000

/** @brief Maximum concurrent virtual random file descriptors tracked. */
#define POSIX_RW_VRANDOM_FD_CAP 16

/** @brief Device kind identifier for virtual /dev/urandom descriptors. */
#define POSIX_RW_VRANDOM_KIND_URANDOM 1

/** @brief Device kind identifier for virtual /dev/random descriptors. */
#define POSIX_RW_VRANDOM_KIND_RANDOM 2

/**
 * @brief Tracks an open virtual /dev/urandom or /dev/random descriptor slot.
 */
struct posix_vrandom_fd_entry {
  int in_use;          /**< Non-zero when this virtual FD slot is open. */
  int device_kind;     /**< POSIX_RW_VRANDOM_KIND_URANDOM or RANDOM. */
  unsigned long state; /**< Per-descriptor LCG-xorshift PRNG state word. */
};

/** @brief Fixed-capacity table of active virtual random file descriptors. */
static struct posix_vrandom_fd_entry g_vrandom_fds[POSIX_RW_VRANDOM_FD_CAP];

/** @brief Monotonic sequence counter mixing entropy across virtual FD opens. */
static unsigned long g_vrandom_open_seq = 0UL;

/**
 * @brief Clears all tracked virtual /dev/urandom and /dev/random descriptors.
 */
void posix_rw_reset_virtual_random_fds(void) {
  memset(g_vrandom_fds, 0, sizeof(g_vrandom_fds));
}

/**
 * @brief Checks whether pathname names virtual /dev/urandom or \\dev\\urandom.
 * @param[in] pathname Non-null normalized pathname string.
 * @return Non-zero if pathname targets urandom, 0 otherwise.
 */
static int is_virtual_urandom_path(const char *pathname) {
  return (strcmp(pathname, "/dev/urandom") == 0 ||
          strcmp(pathname, "\\dev\\urandom") == 0)
             ? 1
             : 0;
}

/**
 * @brief Checks whether pathname names virtual /dev/random or \\dev\\random.
 * @param[in] pathname Non-null normalized pathname string.
 * @return Non-zero if pathname targets random, 0 otherwise.
 */
static int is_virtual_random_path(const char *pathname) {
  return (strcmp(pathname, "/dev/random") == 0 ||
          strcmp(pathname, "\\dev\\random") == 0)
             ? 1
             : 0;
}

/**
 * @brief Computes a non-zero initial 32-bit entropy state from BIOS ticks,
 * clock(), wall time, and monotonic open sequence state.
 * @param[in] slot Index in g_vrandom_fds [0, POSIX_RW_VRANDOM_FD_CAP - 1].
 * @param[in] device_kind Virtual random device kind constant.
 * @return Odd non-zero 32-bit PRNG state word.
 */
static unsigned long vrandom_sample_entropy_seed(int slot, int device_kind) {
  unsigned long clk_ticks = (unsigned long)clock();
  unsigned long wall_sec = (unsigned long)time(NULL);
  unsigned long bios_ticks = 0UL;
  unsigned long seed;
#if (defined(__DOS__) || defined(__MSDOS__)) && defined(__WATCOMC__)
  {
    long raw_bios = 0L;
    (void)_bios_timeofday(_TIME_GETCLOCK, &raw_bios);
    bios_ticks = (unsigned long)raw_bios;
  }
#endif
  g_vrandom_open_seq += 1UL;
  seed = 0x9e3779b9UL ^ (clk_ticks * 1664525UL + 1013904223UL) ^
         (wall_sec * 22695477UL + 1UL) ^ (bios_ticks * 69069UL + 5UL) ^
         (g_vrandom_open_seq * 2654435761UL) ^
         ((unsigned long)(slot + 1) * 0x85ebca6bUL) ^
         ((unsigned long)device_kind * 0xc2b2ae35UL);
  return (seed & 0xffffffffUL) | 1UL;
}

/**
 * @brief Allocates a virtual file descriptor for /dev/urandom or /dev/random.
 * @param[in] device_kind POSIX_RW_VRANDOM_KIND_URANDOM or RANDOM.
 * @return Virtual descriptor >= POSIX_RW_VRANDOM_FD_BASE, or -1 with EMFILE.
 */
static int vrandom_open_fd(int device_kind) {
  int i;
  for (i = 0; i < POSIX_RW_VRANDOM_FD_CAP; i++) {
    if (!g_vrandom_fds[i].in_use) {
      g_vrandom_fds[i].in_use = 1;
      g_vrandom_fds[i].device_kind = device_kind;
      g_vrandom_fds[i].state = vrandom_sample_entropy_seed(i, device_kind);
      return POSIX_RW_VRANDOM_FD_BASE + i;
    }
  }
  errno = EMFILE;
  return -1;
}

/**
 * @brief Checks whether fd falls within the reserved virtual random FD range.
 * @param[in] fd File descriptor value to inspect.
 * @return Non-zero if fd is in the virtual random range, 0 otherwise.
 */
static int vrandom_is_tracked_range(intptr_t fd) {
  return (fd >= (intptr_t)POSIX_RW_VRANDOM_FD_BASE &&
          fd < (intptr_t)(POSIX_RW_VRANDOM_FD_BASE + POSIX_RW_VRANDOM_FD_CAP))
             ? 1
             : 0;
}

/**
 * @brief Looks up an active virtual random descriptor entry by fd.
 * @param[in] fd Virtual file descriptor in the reserved range.
 * @return Pointer to active entry, or NULL if closed.
 */
static struct posix_vrandom_fd_entry *vrandom_find_open_entry(intptr_t fd) {
  struct posix_vrandom_fd_entry *ent =
      &g_vrandom_fds[(int)(fd - (intptr_t)POSIX_RW_VRANDOM_FD_BASE)];
  if (!ent->in_use) {
    return NULL;
  }
  return ent;
}

/**
 * @brief Advances the per-descriptor LCG-xorshift PRNG and emits one byte.
 * @param[in,out] ent Active virtual random descriptor entry.
 * @return Pseudo-random byte in [0, 255].
 */
static unsigned char vrandom_next_byte(struct posix_vrandom_fd_entry *ent) {
  unsigned long x = ent->state & 0xffffffffUL;
  x = (x * 1664525UL + 1013904223UL) & 0xffffffffUL;
  x ^= (x << 13) & 0xffffffffUL;
  x ^= (x >> 17) & 0xffffffffUL;
  x ^= (x << 5) & 0xffffffffUL;
  ent->state = x | 1UL;
  return (unsigned char)(((x >> 8) ^ x) & 0xffUL);
}

/**
 * @brief Function default_rw_posix_tmpfile.
 * @return Resulting status or value.
 */
#if !defined(__DOS__) && !defined(__MSDOS__) && !defined(__WATCOMC__) &&       \
    !defined(__linux__) && !defined(__CYGWIN__)
static FILE *default_rw_posix_tmpfile(void) { return tmpfile(); }

/** @brief Variable k_default_rw_posix_hooks. */
static const struct posix_rw_posix_hooks k_default_rw_posix_hooks = {
    default_rw_posix_tmpfile};

/** @brief Variable g_rw_posix_hooks. */
static struct posix_rw_posix_hooks g_rw_posix_hooks = {
    default_rw_posix_tmpfile};

/** @brief Copies default POSIX hooks for posix_read_write into out_hooks. */
void posix_rw_get_default_posix_hooks(struct posix_rw_posix_hooks *out_hooks) {
  if (out_hooks != NULL) {
    *out_hooks = k_default_rw_posix_hooks;
  }
}

/** @brief Installs custom POSIX hooks for posix_read_write (NULL resets). */
void posix_rw_set_posix_hooks(const struct posix_rw_posix_hooks *hooks) {
  if (hooks != NULL) {
    g_rw_posix_hooks = *hooks;
  } else {
    g_rw_posix_hooks = k_default_rw_posix_hooks;
  }
}

/**
 * @brief Generates a synthetic temporary FILE* if pathname matches a virtual
 * /proc file on non-Linux POSIX systems.
 * @param[in] pathname Non-null path to check.
 * @return Temporary FILE* positioned at offset 0, or NULL if not a virtual
 * /proc file.
 */
static FILE *open_virtual_proc_stream_posix(const char *pathname) {
  const char *sub = pathname;
  char buf[512];
  FILE *tmp_f;

  if (strncmp(pathname, "/proc/", 6) == 0) {
    sub = pathname + 6;
  }

  if (strcmp(sub, "meminfo") == 0) {
    unsigned long total_kb = 16777216UL;
    unsigned long avail_kb = 8388608UL;
#if defined(__APPLE__) && !defined(__STRICT_ANSI__) && defined(_DARWIN_C_SOURCE)
    {
      int mib[2];
      unsigned long physmem = 0;
      size_t len = sizeof(physmem);
      mib[0] = 6;  /* CTL_HW */
      mib[1] = 24; /* HW_MEMSIZE */
      if (sysctl(mib, 2, &physmem, &len, NULL, 0) == 0 && physmem > 0) {
        total_kb = physmem / 1024UL;
        avail_kb = total_kb / 2UL;
      }
    }
#endif
    tmp_f = g_rw_posix_hooks.tmpfile_fn();
    if (!tmp_f) {
      return NULL;
    }
    sprintf(buf,
            "MemTotal: %lu kB\nMemFree: %lu kB\nMemAvailable: %lu kB\n"
            "Buffers: 0 kB\nCached: 0 kB\nSwapCached: 0 kB\nSwapTotal: 0 kB\n"
            "SwapFree: 0 kB\nShmem: 0 kB\nSReclaimable: 0 kB\n",
            total_kb, avail_kb, avail_kb);
    fputs(buf, tmp_f);
    rewind(tmp_f);
    return tmp_f;
  }

  if (strcmp(sub, "uptime") == 0) {
    unsigned long up = 1000UL;
#if defined(__APPLE__) && !defined(__STRICT_ANSI__) && defined(_DARWIN_C_SOURCE)
    {
      struct timespec ts;
      if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0 && ts.tv_sec > 0) {
        up = (unsigned long)ts.tv_sec;
      }
    }
#endif
    tmp_f = g_rw_posix_hooks.tmpfile_fn();
    if (!tmp_f) {
      return NULL;
    }
    sprintf(buf, "%lu.00 %lu.00\n", up, up);
    fputs(buf, tmp_f);
    rewind(tmp_f);
    return tmp_f;
  }

  if (strcmp(sub, "version") == 0) {
    tmp_f = g_rw_posix_hooks.tmpfile_fn();
    if (!tmp_f) {
      return NULL;
    }
    fputs("Linux version 6.1.0-posix-compat #1 SMP PREEMPT\n", tmp_f);
    rewind(tmp_f);
    return tmp_f;
  }

  if ((sub[0] >= '0' && sub[0] <= '9') || strncmp(sub, "self", 4) == 0) {
    unsigned long pid = (strncmp(sub, "self", 4) == 0) ? (unsigned long)getpid()
                                                       : strtoul(sub, NULL, 10);
    const char *slash = strchr(sub, '/');
    if (slash) {
      const char *leaf = slash + 1;
      char comm[64];
      unsigned long ppid = 1UL;
      strcpy(comm, "busybox");
#if defined(__APPLE__) && !defined(__STRICT_ANSI__) && defined(_DARWIN_C_SOURCE)
      {
        int mib[4];
        struct kinfo_proc kp;
        size_t len = sizeof(kp);
        mib[0] = CTL_KERN;
        mib[1] = KERN_PROC;
        mib[2] = KERN_PROC_PID;
        mib[3] = (int)pid;
        if (sysctl(mib, 4, &kp, &len, NULL, 0) == 0 && len > 0 &&
            kp.kp_proc.p_comm[0] != '\0') {
          strncpy(comm, kp.kp_proc.p_comm, sizeof(comm) - 1);
          comm[sizeof(comm) - 1] = '\0';
          ppid = (unsigned long)kp.kp_eproc.e_ppid;
        }
      }
#endif
      if (strcmp(leaf, "stat") == 0) {
        tmp_f = g_rw_posix_hooks.tmpfile_fn();
        if (!tmp_f) {
          return NULL;
        }
        sprintf(buf,
                "%lu (%s) R %lu %lu %lu 0 -1 4194304 100 0 0 0 10 5 0 0 "
                "20 0 1 0 100 4096000 1000 18446744073709551615 0 0 0 0 0 0 "
                "0 0 0 0 0 0 17 0 0 0 0 0 0\n",
                pid, comm, ppid, pid, pid);
        fputs(buf, tmp_f);
        rewind(tmp_f);
        return tmp_f;
      }
      if (strcmp(leaf, "cmdline") == 0 || strcmp(leaf, "comm") == 0) {
        tmp_f = g_rw_posix_hooks.tmpfile_fn();
        if (!tmp_f) {
          return NULL;
        }
        sprintf(buf, "%s\n", comm);
        fputs(buf, tmp_f);
        rewind(tmp_f);
        return tmp_f;
      }
      if (strcmp(leaf, "status") == 0) {
        unsigned int uid = (unsigned int)getuid();
        unsigned int gid = (unsigned int)getgid();
        tmp_f = g_rw_posix_hooks.tmpfile_fn();
        if (!tmp_f) {
          return NULL;
        }
        sprintf(buf,
                "Name:\t%s\nState:\tS (sleeping)\nPid:\t%lu\nPPid:\t%lu\n"
                "Uid:\t%u\t%u\t%u\t%u\nGid:\t%u\t%u\t%u\t%u\n",
                comm, pid, ppid, uid, uid, uid, uid, gid, gid, gid, gid);
        fputs(buf, tmp_f);
        rewind(tmp_f);
        return tmp_f;
      }
    }
  }
  return NULL;
}
#endif

/**
 * @brief Opens a stdio stream with POSIX and shared-logfile (_SH_DENYNO)
 * semantics on Windows (FILE_SHARE_READ | FILE_SHARE_WRITE |
 * FILE_SHARE_DELETE).
 * @param[in] pathname Null-terminated file or virtual /proc path.
 * @param[in] mode Standard stdio mode string ("r", "w", "a", "+", etc.).
 * @return Open FILE stream pointer on success, or NULL on error with errno set.
 */
FILE *posix_fopen(const char *pathname, const char *mode) {
#if !defined(__DOS__) && !defined(__MSDOS__) && !defined(__WATCOMC__) &&       \
    !defined(__linux__) && !defined(__CYGWIN__)
  FILE *vproc;
#endif
  if (!pathname || !mode) {
    errno = EINVAL;
    return NULL;
  }
#if !defined(__DOS__) && !defined(__MSDOS__) && !defined(__WATCOMC__) &&       \
    !defined(__linux__) && !defined(__CYGWIN__)
  vproc = open_virtual_proc_stream_posix(pathname);
  if (vproc != NULL) {
    return vproc;
  }
#endif
  return fopen(pathname, mode);
}

/** @brief Associate stream with file descriptor or socket. */
FILE *posix_fdopen(intptr_t fd, const char *mode) {
  if (fd < 0 || !mode) {
    errno = EINVAL;
    return NULL;
  }
#if defined(__WATCOMC__) && (defined(__DOS__) || defined(__MSDOS__))
  {
    FILE *claimed = posix_claim_dos125_mkstemp_fp((int)fd, mode);
    if (claimed != NULL) {
      return claimed;
    }
    if ((int)fd == stdin->_handle && (stdin->_flag & _READ) != 0 &&
        strchr(mode, 'w') == NULL && strchr(mode, 'a') == NULL &&
        strchr(mode, '+') == NULL) {
      int is_bin = (strchr(mode, 'b') != NULL);
      if (_osmajor >= 2 || stdin->_handle >= 5) {
        (void)setmode(stdin->_handle, O_BINARY);
      }
      stdin->_cnt = 0;
      stdin->_ungotten = 0;
      stdin->_flag &= ~(_EOF | _SFERR | _ISTTY | _UNGET | _BINARY);
      stdin->_flag |= _READ | (is_bin ? _BINARY : 0);
      return stdin;
    }
    if (fd > 0 && (_osmajor >= 2 || fd >= 5)) {
      (void)setmode((int)fd, strchr(mode, 'b') != NULL ? O_BINARY : O_TEXT);
    }
  }
#endif
  return fdopen((int)fd, mode);
}

/** @brief Read a line from stream or socket-backed stream. */
char *posix_fgets(char *s, int size, FILE *stream) {
  if (!s || size <= 0 || !stream) {
    return NULL;
  }
  return fgets(s, size, stream);
}

/* @brief Write formatted output to stream or socket-backed stream. */
/**
 * @brief Function posix_fprintf.
 * @param stream Parameter stream.
 * @param format Parameter format.
 * @param ... Parameter ....
 * @return Resulting status or value.
 */
int posix_fprintf(FILE *stream, const char *format, ...) {
  va_list ap;
  int ret;
  if (!stream || !format) {
    return -1;
  }
  va_start(ap, format);
  ret = vfprintf(stream, format, ap);
  va_end(ap);
  return ret;
}

/** @brief Read binary data from stream or socket-backed stream. */
size_t posix_fread(void *ptr, size_t size, size_t nmemb, FILE *stream) {
  if (!ptr || size == 0 || nmemb == 0 || !stream) {
    return 0;
  }
  return fread(ptr, size, nmemb, stream);
}

/** @brief Write binary data to stream or socket-backed stream. */
size_t posix_fwrite(const void *ptr, size_t size, size_t nmemb, FILE *stream) {
  if (!ptr || size == 0 || nmemb == 0 || !stream) {
    return 0;
  }
  return fwrite(ptr, size, nmemb, stream);
}

/** @brief Read a character from stream or socket-backed stream. */
int posix_fgetc(FILE *stream) {
  if (!stream) {
    return EOF;
  }
  return fgetc(stream);
}

/** @brief Close stream or socket-backed stream. */
int posix_fclose(FILE *stream) {
  int ms_rc;
  int close_rc;
  if (!stream) {
    errno = EINVAL;
    return EOF;
  }
  ms_rc = finalize_memstream_on_close(stream);
  close_rc = fclose(stream);
  return (ms_rc != 0) ? ms_rc : close_rc;
}

/** @brief Test end-of-file indicator on stream or socket-backed stream. */
int posix_feof(FILE *stream) {
  if (!stream) {
    return 0;
  }
  return feof(stream);
}

/** @brief Test error indicator on stream or socket-backed stream. */
int posix_ferror(FILE *stream) {
  if (!stream) {
    return 0;
  }
  return ferror(stream);
}

/** @brief Return integer file descriptor or socket for stream. */
int posix_fileno(FILE *stream) {
  if (!stream) {
    errno = EINVAL;
    return -1;
  }
  return fileno(stream);
}

/**
 * @brief Opens a file descriptor with POSIX semantics on MS-DOS and POSIX
 * hosts, safely defaulting/masking 2-argument O_CREAT mode to 0666 without
 * read-only file lockups.
 * @param[in] pathname Null-terminated path to open.
 * @param[in] flags Access and creation flags.
 * @return Non-negative file descriptor on success, or -1 on error with errno.
 */
int posix_open(const char *pathname, int flags, ...) {
#if !defined(__DOS__) && !defined(__MSDOS__) && !defined(__WATCOMC__)
  va_list ap;
  int mode = 0666;
#endif
#if !defined(__DOS__) && !defined(__MSDOS__) && !defined(__WATCOMC__) &&       \
    !defined(__linux__) && !defined(__CYGWIN__)
  FILE *vproc;
  int vfd;
#endif

  if (!pathname) {
    errno = EINVAL;
    return -1;
  }
  while (pathname[0] == '/' && pathname[1] == '/') {
    pathname++;
  }

  if (is_virtual_urandom_path(pathname)) {
    return vrandom_open_fd(POSIX_RW_VRANDOM_KIND_URANDOM);
  }
  if (is_virtual_random_path(pathname)) {
    return vrandom_open_fd(POSIX_RW_VRANDOM_KIND_RANDOM);
  }

#if !defined(__DOS__) && !defined(__MSDOS__) && !defined(__WATCOMC__) &&       \
    !defined(__linux__) && !defined(__CYGWIN__)
  vproc = open_virtual_proc_stream_posix(pathname);
  if (vproc != NULL) {
    vfd = dup(fileno(vproc));
    fclose(vproc);
    return vfd;
  }
#endif

  if (flags & O_CREAT) {
#if defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
    return open(pathname, flags, 0666);
#else
    va_start(ap, flags);
    mode = va_arg(ap, int);
    va_end(ap);
    if (mode <= 0 || (mode & ~07777) != 0 || (mode & 0200) == 0) {
      mode = 0666;
    } else {
      mode &= 0777;
    }
    return open(pathname, flags, mode);
#endif
  }
  return open(pathname, flags);
}

/** @brief Create file descriptor with POSIX semantics. */
int posix_creat(const char *pathname, mode_t mode) {
  return creat(pathname, mode);
}

/** @brief Read from file descriptor with POSIX semantics. */
ssize_t posix_read(intptr_t fd, void *buf, size_t count) {
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  if (vrandom_is_tracked_range(fd)) {
    struct posix_vrandom_fd_entry *ent = vrandom_find_open_entry(fd);
    unsigned char *dst;
    size_t i;
    if (ent == NULL) {
      errno = EBADF;
      return -1;
    }
    if ((ssize_t)count < 0) {
      errno = EINVAL;
      return -1;
    }
    if (buf == NULL) {
      errno = EFAULT;
      return -1;
    }
    dst = (unsigned char *)buf;
    for (i = 0U; i < count; i++) {
      dst[i] = vrandom_next_byte(ent);
    }
    return (ssize_t)count;
  }
  return (ssize_t)read((int)fd, buf, count);
}

/** @brief Write to file descriptor with POSIX semantics. */
ssize_t posix_write(intptr_t fd, const void *buf, size_t count) {
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  if (vrandom_is_tracked_range(fd)) {
    struct posix_vrandom_fd_entry *ent = vrandom_find_open_entry(fd);
    const unsigned char *src;
    size_t i;
    if (ent == NULL) {
      errno = EBADF;
      return -1;
    }
    if ((ssize_t)count < 0) {
      errno = EINVAL;
      return -1;
    }
    if (buf == NULL) {
      errno = EFAULT;
      return -1;
    }
    src = (const unsigned char *)buf;
    for (i = 0U; i < count; i++) {
      ent->state =
          ((ent->state * 1664525UL + (unsigned long)src[i] + 1013904223UL) &
           0xffffffffUL) |
          1UL;
    }
    return (ssize_t)count;
  }
  return (ssize_t)write((int)fd, buf, count);
}

/* @brief Close file descriptor with POSIX semantics. */
/**
 * @brief Function posix_close.
 * @param fd Parameter fd.
 * @return Resulting status or value.
 */
int posix_close(intptr_t fd) {
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  if (vrandom_is_tracked_range(fd)) {
    struct posix_vrandom_fd_entry *ent = vrandom_find_open_entry(fd);
    if (ent == NULL) {
      errno = EBADF;
      return -1;
    }
    ent->in_use = 0;
    ent->device_kind = 0;
    ent->state = 0UL;
    return 0;
  }
  return close((int)fd);
}

/** @brief Reposition read/write file offset with POSIX ESPIPE semantics. */
off_t posix_lseek(int fd, off_t offset, int whence) {
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  if (vrandom_is_tracked_range((intptr_t)fd)) {
    struct posix_vrandom_fd_entry *ent = vrandom_find_open_entry((intptr_t)fd);
    if (ent == NULL) {
      errno = EBADF;
      return (off_t)-1;
    }
    (void)offset;
    if (whence == SEEK_SET || whence == SEEK_CUR || whence == SEEK_END) {
      return (off_t)0;
    }
    errno = EINVAL;
    return (off_t)-1;
  }
  return lseek(fd, offset, whence);
}

/** @brief Duplicate file descriptor with POSIX semantics. */
int posix_dup(int oldfd) {
  if (oldfd < 0) {
    errno = EBADF;
    return -1;
  }
  return dup(oldfd);
}

/** @brief Duplicate file descriptor with POSIX semantics. */
int posix_dup2(int oldfd, int newfd) {
  if (oldfd < 0 || newfd < 0) {
    errno = EBADF;
    return -1;
  }
#if defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
  if (oldfd == newfd) {
    return newfd;
  }
  return (dup2(oldfd, newfd) == 0) ? newfd : -1;
#else
  return dup2(oldfd, newfd);
#endif
}

#endif

/** @brief Type posix_memstream_entry. */
struct posix_memstream_entry {
  /** @brief Field stream. */
  FILE *stream;
  /** @brief Field bufp. */
  char **bufp;
  /** @brief Field sizep. */
  size_t *sizep;
  /** @brief Field owned_buf. */
  char *owned_buf;
};

/** @brief Variable g_memstreams. */
static struct posix_memstream_entry g_memstreams[16];

/**
 * @brief Function default_memstream_malloc.
 * @param sz Parameter sz.
 * @return Resulting status or value.
 */
static void *default_memstream_malloc(size_t sz) { return malloc(sz); }

/**
 * @brief Function default_memstream_tmpfile.
 * @return Resulting status or value.
 */
static FILE *default_memstream_tmpfile(void) {
#if defined(_WIN32) && !defined(__CYGWIN__)
  return safe_tmpfile();
#else
  return tmpfile();
#endif
}

/** @brief Variable g_memstream_malloc_fn. */
static void *(*g_memstream_malloc_fn)(size_t) = default_memstream_malloc;
static FILE *(*g_memstream_tmpfile_fn)(void) = default_memstream_tmpfile;

/** @brief Installs custom allocation and tmpfile hooks for open_memstream
 * tests. */
void posix_rw_set_memstream_hooks(void *(*malloc_fn)(size_t),
                                  FILE *(*tmpfile_fn)(void)) {
  g_memstream_malloc_fn =
      (malloc_fn != NULL) ? malloc_fn : default_memstream_malloc;
  g_memstream_tmpfile_fn =
      (tmpfile_fn != NULL) ? tmpfile_fn : default_memstream_tmpfile;
}

/** @brief Clears all tracked open_memstream slots for isolated unit testing. */
void posix_rw_reset_memstreams(void) {
  int i;
  for (i = 0; i < 16; i++) {
    if (g_memstreams[i].stream != NULL) {
      fclose(g_memstreams[i].stream);
    }
    if (g_memstreams[i].owned_buf != NULL) {
      free(g_memstreams[i].owned_buf);
    }
  }
  memset(g_memstreams, 0, sizeof(g_memstreams));
}

/**
 * @brief Function find_memstream_entry.
 * @param stream Parameter stream.
 * @return Resulting status or value.
 */
static struct posix_memstream_entry *find_memstream_entry(FILE *stream) {
  int i;
  for (i = 0; i < 16; i++) {
    if (g_memstreams[i].stream == stream) {
      return &g_memstreams[i];
    }
  }
  return NULL;
}

/**
 * @brief Function sync_memstream_entry.
 * @param ent Parameter ent.
 * @return Resulting status or value.
 */
static int sync_memstream_entry(struct posix_memstream_entry *ent) {
  long cur_pos;
  size_t sz;
  char *nb;
  (void)fflush(ent->stream);
  cur_pos = ftell(ent->stream);
  sz = (cur_pos > 0L) ? (size_t)cur_pos : 0U;
  nb = (char *)g_memstream_malloc_fn(sz + 1U);
  if (nb == NULL) {
    errno = ENOMEM;
    return EOF;
  }
  if (sz > 0U) {
    (void)fseek(ent->stream, 0L, SEEK_SET);
    sz = fread(nb, 1U, sz, ent->stream);
    (void)fseek(ent->stream, (long)sz, SEEK_SET);
  }
  nb[sz] = '\0';
  if (ent->owned_buf != NULL) {
    free(ent->owned_buf);
  }
  ent->owned_buf = nb;
  *ent->bufp = nb;
  *ent->sizep = sz;
  return 0;
}

/**
 * @brief Function finalize_memstream_on_close.
 * @param stream Parameter stream.
 * @return Resulting status or value.
 */
static int finalize_memstream_on_close(FILE *stream) {
  struct posix_memstream_entry *ent = find_memstream_entry(stream);
  int rc = 0;
  if (ent != NULL) {
    rc = sync_memstream_entry(ent);
    ent->stream = NULL;
    ent->bufp = NULL;
    ent->sizep = NULL;
    ent->owned_buf = NULL;
  }
  return rc;
}

/** @brief Flushes a stream, synchronizing open_memstream buffers when tracked.
 */
int posix_fflush(FILE *stream) {
  if (stream == NULL) {
    int i;
    int rc = 0;
    int flush_rc;
    for (i = 0; i < 16; i++) {
      if (g_memstreams[i].stream != NULL) {
        if (sync_memstream_entry(&g_memstreams[i]) != 0) {
          rc = EOF;
        }
      }
    }
    flush_rc = fflush(NULL);
    return (rc != 0) ? rc : flush_rc;
  }
  {
    struct posix_memstream_entry *ent = find_memstream_entry(stream);
    if (ent != NULL) {
      return sync_memstream_entry(ent);
    }
  }
  return fflush(stream);
}

/** @brief Opens a dynamic memory buffer output stream (POSIX.1-2008). */
FILE *posix_open_memstream(char **bufp, size_t *sizep) {
  int slot = -1;
  int i;
  FILE *fp;
  if (bufp == NULL || sizep == NULL) {
    errno = EINVAL;
    return NULL;
  }
  for (i = 0; i < 16; i++) {
    if (g_memstreams[i].stream == NULL) {
      slot = i;
      break;
    }
  }
  if (slot < 0) {
    errno = EMFILE;
    return NULL;
  }
  fp = g_memstream_tmpfile_fn();
  if (fp == NULL) {
    return NULL;
  }
  *bufp = NULL;
  *sizep = 0U;
  g_memstreams[slot].stream = fp;
  g_memstreams[slot].bufp = bufp;
  g_memstreams[slot].sizep = sizep;
  g_memstreams[slot].owned_buf = NULL;
  return fp;
}

/** @brief Typedef make_iso_compilers_happy_posix_read_write. */
typedef int make_iso_compilers_happy_posix_read_write;
