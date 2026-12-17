/**
 * @file sys_sendfile.c
 * @brief Portability implementation for sys_sendfile.c (linux-sys-sendfile).
 */
/* clang-format off */
#include "auto-win-msvc-error.h"
#include "sys/sendfile.h"
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#if defined(_MSC_VER) || defined(_WIN32)
#if !defined(MOCK_IO_FOR_TEST)
#include <io.h>
#include <stdlib.h>
#include <winsock2.h>
#endif
#endif
/* clang-format on */

#if defined(_MSC_VER) || defined(_WIN32)

#if defined(MOCK_IO_FOR_TEST)
typedef ptrdiff_t sendfile_socket_t;
#ifndef SOCKET_ERROR
#define SOCKET_ERROR (-1)
#endif
#else
typedef SOCKET sendfile_socket_t;
#endif

/**
 * @brief Writes buffer bytes to out_fd via Winsock send() or CRT _write().
 * @param[in] out_fd Destination file or socket descriptor.
 * @param[in] buf Source byte buffer to write.
 * @param[in] len Number of bytes to write.
 * @param[out] out_written Pointer receiving the number of bytes written.
 * @return AUTO_WIN_MSVC_SUCCESS on success,
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if buf or out_written is NULL, or
 * AUTO_WIN_MSVC_ERROR_IO on write failure.
 */
static NO_DISCARD auto_win_msvc_error_t sendfile_write_out(int out_fd,
                                                           const char *buf,
                                                           unsigned int len,
                                                           int *out_written) {
  int saved_err;
  ptrdiff_t h;
  int w;

  if (buf == NULL || out_written == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_written = 0;
  saved_err = errno;
  h = -1;
  if (out_fd >= 0 && out_fd < 2048) {
    h = (ptrdiff_t)_get_osfhandle(out_fd);
  }
  errno = saved_err;
  if (h != -1) {
    int r = send((sendfile_socket_t)h, buf, (int)len, 0);
    if (r != SOCKET_ERROR) {
      *out_written = r;
      return AUTO_WIN_MSVC_SUCCESS;
    }
  }
  w = _write(out_fd, buf, len);
  if (w < 0) {
    return AUTO_WIN_MSVC_ERROR_IO;
  }
  *out_written = w;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Copies data between one file descriptor and another.
 * @param[in] out_fd Destination file descriptor opened for writing.
 * @param[in] in_fd Source file descriptor opened for reading.
 * @param[in,out] offset Optional pointer to input file offset.
 * @param[in] count Number of bytes to copy between descriptors.
 * @return Number of bytes written to out_fd, or -1 on error with errno set.
 */
ssize_t sendfile(int out_fd, int in_fd, off_t *offset, size_t count) {
  char buf[8192];
  size_t total;
  off_t orig_pos;
  int restore_pos;

  total = 0;
  orig_pos = 0;
  restore_pos = 0;

  if (out_fd < 0 || in_fd < 0) {
    errno = EBADF;
    return -1;
  }
  if (count == 0) {
    return 0;
  }
  if (offset != NULL) {
    if (*offset < 0) {
      errno = EINVAL;
      return -1;
    }
    orig_pos = (off_t)_lseek(in_fd, 0, SEEK_CUR);
    if (_lseek(in_fd, (long)*offset, SEEK_SET) == -1) {
      return -1;
    }
    restore_pos = 1;
  }

  while (total < count) {
    size_t to_read;
    int nread;
    int nwritten;
    auto_win_msvc_error_t w_rc;

    to_read = count - total;
    if (to_read > sizeof(buf)) {
      to_read = sizeof(buf);
    }
    nread = _read(in_fd, buf, (unsigned int)to_read);
    if (nread <= 0) {
      if (nread < 0 && total == 0) {
        if (restore_pos) {
          _lseek(in_fd, (long)orig_pos, SEEK_SET);
        }
        return -1;
      }
      break;
    }
    nwritten = 0;
    w_rc = sendfile_write_out(out_fd, buf, (unsigned int)nread, &nwritten);
    if (w_rc != AUTO_WIN_MSVC_SUCCESS) {
      if (total == 0) {
        if (restore_pos) {
          _lseek(in_fd, (long)orig_pos, SEEK_SET);
        }
        return -1;
      }
      break;
    }
    if (nwritten <= 0) {
      break;
    }
    total += (size_t)nwritten;
    if (nwritten < nread) {
      break;
    }
  }

  if (offset != NULL) {
    *offset += (off_t)total;
    _lseek(in_fd, (long)orig_pos, SEEK_SET);
  }

  return (ssize_t)total;
}

#endif /* _MSC_VER || _WIN32 */

/* Prevent empty translation unit */
/** @brief Typedef make_iso_compilers_happy_sys_sendfile_c. */
typedef int make_iso_compilers_happy_sys_sendfile_c;
