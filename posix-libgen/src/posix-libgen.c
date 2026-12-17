/**
 * @file posix-libgen.c
 * @brief Portability implementation for posix-libgen.c (posix-libgen).
 */
/* posix-libgen.c - Strict C89 Implementation */
#undef _GNU_SOURCE
/* clang-format off */
#include "posix-libgen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Carefully guard every header that is not available on MSVC throughout the
 * codebase; to prevent errors. */
#if !defined(_MSC_VER) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&      \
    !defined(__DOS__)
#include <sys/param.h>
#include <unistd.h>
#endif
/* clang-format on */

/* For printf formatting things you can  * later guarded for msvc and c89 etc.
 */

#ifndef _MAX_PATH
/** @brief Macro _MAX_PATH. */
#define _MAX_PATH 260
#endif

#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
/* Helper function returning void */
/**
 * @brief Function get_path_len.
 * @param path Parameter path.
 * @param out_len Parameter out_len.
 */
static void get_path_len(const char *path, size_t *out_len) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
  *out_len = strnlen_s(path, _MAX_PATH);
#else
  *out_len = strlen(path);
#endif
}

/** @brief Returns the last component of a pathname. */
char *posix_basename(char *path) {
  static char result[_MAX_PATH];
  char *p;
  size_t len = 0;
  size_t i;
  int is_all_slashes = 1;

  if (path == NULL || *path == '\0') {
#if defined(_MSC_VER) && _MSC_VER >= 1400
    strcpy_s(result, sizeof(result), ".");
#else
    strcpy(result, ".");
#endif
    return result;
  }

  get_path_len(path, &len);

  for (i = 0; i < len; ++i) {
    if (path[i] != '/' && path[i] != '\\') {
      is_all_slashes = 0;
      break;
    }
  }

  if (is_all_slashes) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
    strcpy_s(result, sizeof(result), "/");
#else
    strcpy(result, "/");
#endif
    return result;
  }

  /* Windows: strip trailing slashes */
  while (path[len - 1] == '/' || path[len - 1] == '\\') {
    path[len - 1] = '\0';
    len--;
  }

  /* Windows: Check if it's just a drive letter */
  if (len == 2 && path[1] == ':') {
#if defined(_MSC_VER) && _MSC_VER >= 1400
    strcpy_s(result, sizeof(result), ".");
#else
    strcpy(result, ".");
#endif
    return result;
  }

  /* Find last slash */
  for (p = path + len - 1; p >= path; p--) {
    if (*p == '/' || *p == '\\' || *p == ':') {
#if defined(_MSC_VER) && _MSC_VER >= 1400
      strcpy_s(result, sizeof(result), p + 1);
#else
      strcpy(result, p + 1);
#endif
      return result;
    }
  }

#if defined(_MSC_VER) && _MSC_VER >= 1400
  strcpy_s(result, sizeof(result), path);
#else
  strcpy(result, path);
#endif
  return result;
}

/** @brief Returns the directory name of a pathname. */
char *posix_dirname(char *path) {
  static char result[_MAX_PATH];
  char *p;
  size_t len = 0;
  size_t i;
  int is_all_slashes = 1;

  if (path == NULL || *path == '\0') {
#if defined(_MSC_VER) && _MSC_VER >= 1400
    strcpy_s(result, sizeof(result), ".");
#else
    strcpy(result, ".");
#endif
    return result;
  }

  get_path_len(path, &len);

  for (i = 0; i < len; ++i) {
    if (path[i] != '/' && path[i] != '\\') {
      is_all_slashes = 0;
      break;
    }
  }

  if (is_all_slashes) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
    strcpy_s(result, sizeof(result), "/");
#else
    strcpy(result, "/");
#endif
    return result;
  }

  /* Strip trailing slashes */
  while (len > 1 && (path[len - 1] == '/' || path[len - 1] == '\\')) {
    path[len - 1] = '\0';
    len--;
  }

  for (p = path + len - 1; p >= path; p--) {
    if (*p == '/' || *p == '\\') {
      while (p > path && (*p == '/' || *p == '\\')) {
        if (p - path == 2 && path[1] == ':') {
          *(p + 1) = '\0';
#if defined(_MSC_VER) && _MSC_VER >= 1400
          strcpy_s(result, sizeof(result), path);
#else
          strcpy(result, path);
#endif
          return result;
        }
        *p = '\0';
        p--;
      }
      if (p == path && (*p == '/' || *p == '\\')) {
        *(p + 1) = '\0';
      } else {
        *(p + 1) = '\0';
      }
#if defined(_MSC_VER) && _MSC_VER >= 1400
      strcpy_s(result, sizeof(result), path);
#else
      strcpy(result, path);
#endif
      return result;
    } else if (*p == ':') {
      if (p == path + 1) {
        *(p + 1) = '\0';
#if defined(_MSC_VER) && _MSC_VER >= 1400
        strcpy_s(result, sizeof(result), path);
#else
        strcpy(result, path);
#endif
        return result;
      }
    }
  }

#if defined(_MSC_VER) && _MSC_VER >= 1400
  strcpy_s(result, sizeof(result), ".");
#else
  strcpy(result, ".");
#endif
  return result;
}

/* Prevent empty translation unit */
typedef int make_iso_compilers_happy_tu;

/** @brief Retrieves information on posix-libgen availability. */
NO_DISCARD auto_win_msvc_error_t posix_libgen_get_info(int *out_available) {
  if (out_available == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_available = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
#undef basename
/** @brief ABI wrapper for basename on Windows and DOS. */
char *basename(char *path);
char *basename(char *path) { return posix_basename(path); }

#undef dirname
/** @brief ABI wrapper for dirname on Windows and DOS. */
char *dirname(char *path);
char *dirname(char *path) { return posix_dirname(path); }
#endif

#endif
/** @brief Dummy typedef preventing empty translation unit warnings. */
typedef int make_iso_compilers_happy_tu_posix_libgen;
