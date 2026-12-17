/**
 * @file posix_asprintf.c
 * @brief Portable C89 implementation of vasprintf and asprintf.
 */

/* clang-format off */
#include "posix-core.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
/* clang-format on */

#ifndef va_copy
#ifdef __va_copy
#define va_copy(dest, src) __va_copy((dest), (src))
#else
/**
 * @brief Macro va_copy.
 * @param dest Macro parameter dest.
 * @param src Macro parameter src.
 */
#define va_copy(dest, src) ((dest) = (src))
#endif
#endif

#if (!defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)) &&               \
    !defined(__DOS__) && !defined(__MSDOS__) && !defined(__WATCOMC__)

#ifndef POSIX_ASPRINTF_MOCK_vsclen
/**
 * @brief Function default_asprintf_vsclen.
 * @param fmt Parameter fmt.
 * @param ap Parameter ap.
 * @return Resulting status or value.
 */
static int default_asprintf_vsclen(const char *fmt, va_list ap)
    POSIX_CORE_PRINTF_FORMAT(1, 0);
static int default_asprintf_vsclen(const char *fmt, va_list ap) {
#if defined(_MSC_VER)
  return _vscprintf(fmt, ap);
#else
  return vsnprintf(NULL, 0, fmt, ap);
#endif
}
/** @brief Macro POSIX_ASPRINTF_MOCK_vsclen. */
#define POSIX_ASPRINTF_MOCK_vsclen default_asprintf_vsclen
#endif

#ifndef POSIX_ASPRINTF_MOCK_malloc
/**
 * @brief Function default_asprintf_malloc.
 * @param sz Parameter sz.
 * @return Resulting status or value.
 */
static void *default_asprintf_malloc(size_t sz) { return malloc(sz); }
/** @brief Macro POSIX_ASPRINTF_MOCK_malloc. */
#define POSIX_ASPRINTF_MOCK_malloc default_asprintf_malloc
#endif

#ifndef POSIX_ASPRINTF_MOCK_vsnprintf
/**
 * @brief Formats into a bounded buffer using standard or MSVC Safe CRT
 * vsnprintf.
 * @param[out] buf Destination character buffer.
 * @param[in] cap Buffer capacity in bytes (including NUL terminator).
 * @param[in] fmt Printf format string.
 * @param[in] ap Variable argument list.
 * @return Number of characters written (excluding NUL), or negative on failure.
 */
static int default_asprintf_vsnprintf(char *buf, size_t cap, const char *fmt,
                                      va_list ap)
    POSIX_CORE_PRINTF_FORMAT(3, 0);
static int default_asprintf_vsnprintf(char *buf, size_t cap, const char *fmt,
                                      va_list ap) {
  int written;
#if defined(_MSC_VER) && _MSC_VER >= 1400
  written = vsnprintf_s(buf, cap, _TRUNCATE, fmt, ap);
#elif defined(_MSC_VER)
  written = _vsnprintf(buf, cap, fmt, ap);
  if (cap > 0) {
    buf[cap - 1] = '\0';
  }
#else
  written = vsnprintf(buf, cap, fmt, ap);
#endif
  return written;
}
/** @brief Macro POSIX_ASPRINTF_MOCK_vsnprintf. */
#define POSIX_ASPRINTF_MOCK_vsnprintf default_asprintf_vsnprintf
#endif

/**
 * @brief Internal enum-percolating implementation of vasprintf.
 * @param[out] strp Pointer receiving newly allocated formatted string.
 * @param[in] fmt Printf format string.
 * @param[in] ap Variable argument list.
 * @param[out] out_len Pointer receiving formatted string length.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an auto_win_msvc_error_t code.
 */
static NO_DISCARD auto_win_msvc_error_t
posix_vasprintf_impl(char **strp, const char *fmt, va_list ap, int *out_len)
    POSIX_CORE_PRINTF_FORMAT(2, 0);

static NO_DISCARD auto_win_msvc_error_t posix_vasprintf_impl(char **strp,
                                                             const char *fmt,
                                                             va_list ap,
                                                             int *out_len) {
  int len;
  int written;
  char *buf;
  va_list ap_copy;
  if (strp == NULL || fmt == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  va_copy(ap_copy, ap);
  len = POSIX_ASPRINTF_MOCK_vsclen(fmt, ap_copy);
  va_end(ap_copy);
  if (len < 0) {
    *strp = NULL;
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }
  buf = (char *)POSIX_ASPRINTF_MOCK_malloc((size_t)len + 1);
  if (buf == NULL) {
    *strp = NULL;
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
  written = POSIX_ASPRINTF_MOCK_vsnprintf(buf, (size_t)len + 1, fmt, ap);
  if (written < 0) {
    free(buf);
    *strp = NULL;
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }
  *strp = buf;
  *out_len = len;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Allocates a string large enough to hold the formatted output using a
 * va_list.
 * @param[out] strp Pointer receiving newly allocated string (or NULL on error).
 * @param[in] fmt Format string.
 * @param[in] ap Variable argument list.
 * @return Number of bytes printed (excluding NUL), or -1 on error.
 */
int vasprintf(char **strp, const char *fmt, va_list ap) {
  int out_len = -1;
  auto_win_msvc_error_t rc = posix_vasprintf_impl(strp, fmt, ap, &out_len);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return -1;
  }
  return out_len;
}

/**
 * @brief Allocates a string large enough to hold the formatted output.
 * @param[out] strp Pointer receiving newly allocated string (or NULL on error).
 * @param[in] fmt Format string.
 * @return Number of bytes printed (excluding NUL), or -1 on error.
 */
int asprintf(char **strp, const char *fmt, ...) {
  va_list ap;
  int ret;
  va_start(ap, fmt);
  ret = vasprintf(strp, fmt, ap);
  va_end(ap);
  return ret;
}

#endif
/** @brief Typedef make_iso_compilers_happy_posix_asprintf. */
typedef int make_iso_compilers_happy_posix_asprintf;
