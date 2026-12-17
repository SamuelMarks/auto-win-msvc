#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__WATCOMC__) || defined(__DOS__) || defined(__MSDOS__) ||          \
    defined(__linux__) || defined(__CYGWIN__)
/**
 * @file err.c
 * @brief Implementation of BSD/Linux <err.h> functions.
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#include "err.h"
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* clang-format on */

#ifndef ERR_MOCK_VFPRINTF
/** @brief Macro ERR_MOCK_VFPRINTF. */
#define ERR_MOCK_VFPRINTF vfprintf
#endif

#ifndef ERR_MOCK_FPRINTF
/** @brief Macro ERR_MOCK_FPRINTF. */
#define ERR_MOCK_FPRINTF fprintf
#endif

#ifndef ERR_MOCK_STDERR
/** @brief Default fallback stderr stream for err and warn output. */
#define ERR_MOCK_STDERR stderr
#endif

#ifndef ERR_DEFAULT_EXIT
/**
 * @brief Macro ERR_DEFAULT_EXIT.
 * @param status Macro parameter status.
 */
#define ERR_DEFAULT_EXIT(status) exit(status)
#endif

/**
 * @brief Default termination callback invoking ERR_DEFAULT_EXIT.
 * @param[in] eval Exit status code.
 */
static void default_err_terminate(int eval) { ERR_DEFAULT_EXIT(eval); }

/** @brief Active low-level termination callback. */
static linux_err_terminate_fn_t g_err_terminate = default_err_terminate;

/**
 * @brief Overrides the low-level termination handler used by err*() functions.
 * @param[in] fn Replacement termination callback.
 */
void linux_err_set_terminate_for_test(linux_err_terminate_fn_t fn) {
  g_err_terminate = fn;
}

/**
 * @brief Restores the default termination handler used by err*() functions.
 */
void linux_err_reset_terminate_for_test(void) {
  g_err_terminate = default_err_terminate;
}

#if (!defined(__APPLE__) && !defined(__FreeBSD__) && !defined(__OpenBSD__) &&  \
     !defined(__NetBSD__)) ||                                                  \
    defined(_MSC_VER) || defined(_WIN32) || defined(__WATCOMC__) ||            \
    defined(__DOS__) || defined(__MSDOS__)

/** @brief Custom output stream set via err_set_file. */
static FILE *g_err_file = NULL;
/** @brief Optional pre-exit callback set via err_set_exit. */
static void (*g_err_exit)(int) = NULL;

/**
 * @brief Retrieves the active error output stream (custom stream or stderr).
 * @param[out] out_stream Receives active FILE stream pointer.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or error code on NULL/I/O failure.
 */
static NO_DISCARD auto_win_msvc_error_t get_err_stream(FILE **out_stream) {
  FILE *stream;
  if (out_stream == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  stream = (g_err_file != NULL) ? g_err_file : ERR_MOCK_STDERR;
  if (stream == NULL) {
    *out_stream = NULL;
    return AUTO_WIN_MSVC_ERROR_IO;
  }
  *out_stream = stream;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Overrides the output FILE stream used by err*() and warn*().
 */
void err_set_file(void *vfp) { g_err_file = (FILE *)vfp; }

/**
 * @brief Sets an exit callback invoked before process termination in err*().
 */
void err_set_exit(void (*ef)(int)) { g_err_exit = ef; }

/**
 * @brief Internal implementation of vwarnc formatting a warning with errno
 * text.
 * @param[in] code Explicit errno code.
 * @param[in] fmt Format string (may be NULL).
 * @param[in] args Variable argument list.
 */
static void vwarnc_impl(int code, const char *fmt, va_list args)
    LINUX_ERR_PRINTF(2, 0);
/**
 * @brief Internal implementation of verrc formatting an error and terminating.
 * @param[in] eval Exit status code.
 * @param[in] code Explicit errno code.
 * @param[in] fmt Format string (may be NULL).
 * @param[in] args Variable argument list.
 */
static void verrc_impl(int eval, int code, const char *fmt, va_list args)
    LINUX_ERR_PRINTF(3, 0);

static void vwarnc_impl(int code, const char *fmt, va_list args) {
  FILE *fp = NULL;
  auto_win_msvc_error_t rc;
#if defined(_MSC_VER)
  char err_buf[256];
#else
  const char *err_buf;
#endif
  rc = get_err_stream(&fp);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return;
  }
#if defined(_MSC_VER)
  if (strerror_s(err_buf, sizeof(err_buf), code) != 0) {
    err_buf[0] = '\0';
  }
#else
  err_buf = strerror(code);
#endif
  if (fmt != NULL) {
    ERR_MOCK_VFPRINTF(fp, fmt, args);
    ERR_MOCK_FPRINTF(fp, ": %s\n", err_buf);
  } else {
    ERR_MOCK_FPRINTF(fp, "%s\n", err_buf);
  }
}

static void verrc_impl(int eval, int code, const char *fmt, va_list args) {
  vwarnc_impl(code, fmt, args);
  if (g_err_exit != NULL) {
    g_err_exit(eval);
  }
  g_err_terminate(eval);
}

/**
 * @brief Format warning message using explicit errno value and va_list.
 * @param[in] code Explicit errno code.
 * @param[in] fmt Format string (may be NULL).
 * @param[in] args Variable argument list.
 */
void vwarnc(int code, const char *fmt, va_list args) {
  vwarnc_impl(code, fmt, args);
}

/**
 * @brief Format error message using explicit errno value and va_list, then
 * exit.
 * @param[in] eval Exit status code.
 * @param[in] code Explicit errno code.
 * @param[in] fmt Format string (may be NULL).
 * @param[in] args Variable argument list.
 */
void verrc(int eval, int code, const char *fmt, va_list args) {
  verrc_impl(eval, code, fmt, args);
}

/**
 * @brief Format error message using explicit errno value, then exit.
 * @param[in] eval Exit status code.
 * @param[in] code Explicit errno code.
 * @param[in] fmt Format string (may be NULL).
 */
void errc(int eval, int code, const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  verrc(eval, code, fmt, args);
  va_end(args);
}

/**
 * @brief Format warning message using explicit errno value.
 * @param[in] code Explicit errno code.
 * @param[in] fmt Format string (may be NULL).
 */
void warnc(int code, const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  vwarnc(code, fmt, args);
  va_end(args);
}

#endif /* !BSD && !__APPLE__ */

#if defined(_MSC_VER) || defined(_WIN32) || defined(__WATCOMC__) ||            \
    defined(__DOS__) || defined(__MSDOS__)

/**
 * @brief Display formatted warning message and strerror(errno) using va_list.
 * @param[in] fmt Format string (may be NULL).
 * @param[in] args Variable argument list.
 */
void vwarn(const char *fmt, va_list args) { vwarnc(errno, fmt, args); }

/**
 * @brief Internal implementation of vwarnx without errno suffix.
 * @param[in] fmt Format string (may be NULL).
 * @param[in] args Variable argument list.
 */
static void vwarnx_impl(const char *fmt, va_list args) LINUX_ERR_PRINTF(1, 0);
/**
 * @brief Internal implementation of verr formatting errno and terminating.
 * @param[in] eval Exit status code.
 * @param[in] fmt Format string (may be NULL).
 * @param[in] args Variable argument list.
 */
static void verr_impl(int eval, const char *fmt, va_list args)
    LINUX_ERR_PRINTF(2, 0);
/**
 * @brief Internal implementation of verrx formatting message and terminating.
 * @param[in] eval Exit status code.
 * @param[in] fmt Format string (may be NULL).
 * @param[in] args Variable argument list.
 */
static void verrx_impl(int eval, const char *fmt, va_list args)
    LINUX_ERR_PRINTF(2, 0);

static void vwarnx_impl(const char *fmt, va_list args) {
  FILE *fp = NULL;
  auto_win_msvc_error_t rc;
  rc = get_err_stream(&fp);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return;
  }
  if (fmt != NULL) {
    ERR_MOCK_VFPRINTF(fp, fmt, args);
  }
  ERR_MOCK_FPRINTF(fp, "\n");
}

static void verr_impl(int eval, const char *fmt, va_list args) {
  vwarnc_impl(errno, fmt, args);
  if (g_err_exit != NULL) {
    g_err_exit(eval);
  }
  g_err_terminate(eval);
}

static void verrx_impl(int eval, const char *fmt, va_list args) {
  vwarnx_impl(fmt, args);
  if (g_err_exit != NULL) {
    g_err_exit(eval);
  }
  g_err_terminate(eval);
}

/**
 * @brief Display formatted warning message without errno string using va_list.
 * @param[in] fmt Format string (may be NULL).
 * @param[in] args Variable argument list.
 */
void vwarnx(const char *fmt, va_list args) { vwarnx_impl(fmt, args); }

/**
 * @brief Display formatted error message and strerror(errno) using va_list,
 * then exit.
 * @param[in] eval Process exit status code.
 * @param[in] fmt Format string (may be NULL).
 * @param[in] args Variable argument list.
 */
void verr(int eval, const char *fmt, va_list args) {
  verr_impl(eval, fmt, args);
}

/**
 * @brief Display formatted error message without errno string using va_list,
 * then exit.
 * @param[in] eval Process exit status code.
 * @param[in] fmt Format string (may be NULL).
 * @param[in] args Variable argument list.
 */
void verrx(int eval, const char *fmt, va_list args) {
  verrx_impl(eval, fmt, args);
}

/**
 * @brief Display formatted error message and strerror(errno), then exit.
 * @param[in] eval Process exit status code.
 * @param[in] fmt Format string (may be NULL).
 */
void err(int eval, const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  verr(eval, fmt, args);
  va_end(args);
}

/**
 * @brief Display formatted error message without errno string, then exit.
 * @param[in] eval Process exit status code.
 * @param[in] fmt Format string (may be NULL).
 */
void errx(int eval, const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  verrx(eval, fmt, args);
  va_end(args);
}

/**
 * @brief Display formatted warning message and strerror(errno).
 * @param[in] fmt Format string (may be NULL).
 */
void warn(const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  vwarn(fmt, args);
  va_end(args);
}

/**
 * @brief Display formatted warning message without errno string.
 * @param[in] fmt Format string (may be NULL).
 */
void warnx(const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  vwarnx(fmt, args);
  va_end(args);
}

#endif /* _MSC_VER || _WIN32 || __WATCOMC__ || __DOS__ || __MSDOS__ */

/**
 * @brief Compilation unit anchor symbol for linux-err coverage.
 * @return Always 0.
 */
NO_DISCARD auto_win_msvc_error_t linux_err_dummy_for_coverage(void) {
  return AUTO_WIN_MSVC_SUCCESS;
}

#endif
/** @brief Typedef make_iso_compilers_happy_mega_err_c. */
typedef int make_iso_compilers_happy_mega_err_c;
