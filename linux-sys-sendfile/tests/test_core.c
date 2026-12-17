/* clang-format off */
#include "greatest.h"
#include "sys/sendfile.h"
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef _WIN32
#define DEFINED_WIN32_FOR_TEST
#define _WIN32 1
#endif
#ifndef _MSC_VER
#define DEFINED_MSC_VER_FOR_TEST
#define _MSC_VER 1
#endif

/* Prevent inclusion of native <io.h> */
#define MOCK_IO_FOR_TEST 1

static int mock_read_calls = 0;
static int mock_write_calls = 0;
static int mock_lseek_calls = 0;

static int mock_read_ret[10] = {0};
static int mock_write_ret[10] = {0};
static long mock_lseek_ret[10] = {0};
static ptrdiff_t mock_osfhandle_ret = -1;
static int mock_send_ret = -1;

/* Provide exactly the signatures expected */
int mock_read(int fd, void *buf, unsigned int count);
int mock_read(int fd, void *buf, unsigned int count) {
  int ret = mock_read_ret[mock_read_calls++];
  (void)fd;
  (void)buf;
  (void)count;
  return ret;
}

int mock_write(int fd, const void *buf, unsigned int count);
int mock_write(int fd, const void *buf, unsigned int count) {
  int ret = mock_write_ret[mock_write_calls++];
  (void)fd;
  (void)buf;
  (void)count;
  return ret;
}

long mock_lseek(int fd, long offset, int origin);
long mock_lseek(int fd, long offset, int origin) {
  long ret = mock_lseek_ret[mock_lseek_calls++];
  (void)fd;
  (void)offset;
  (void)origin;
  return ret;
}

ptrdiff_t mock_get_osfhandle(int fd);
ptrdiff_t mock_get_osfhandle(int fd) {
  (void)fd;
  return mock_osfhandle_ret;
}

int mock_send(ptrdiff_t s, const char *buf, int len, int flags);
int mock_send(ptrdiff_t s, const char *buf, int len, int flags) {
  (void)s;
  (void)buf;
  (void)len;
  (void)flags;
  return mock_send_ret;
}

static void reset_mocks(void) {
  mock_read_calls = 0;
  mock_write_calls = 0;
  mock_lseek_calls = 0;
  mock_osfhandle_ret = -1;
  mock_send_ret = -1;
  memset(mock_read_ret, 0, sizeof(mock_read_ret));
  memset(mock_write_ret, 0, sizeof(mock_write_ret));
  memset(mock_lseek_ret, 0, sizeof(mock_lseek_ret));
}

ssize_t mocked_win_sendfile(int out_fd, int in_fd, off_t *offset, size_t count);
#define _read mock_read
#define _write mock_write
#define _lseek mock_lseek
#define _get_osfhandle mock_get_osfhandle
#define send mock_send
#define sendfile mocked_win_sendfile

#include "../src/sys_sendfile.c"

#undef sendfile
#undef _read
#undef _write
#undef _lseek
#undef _get_osfhandle
#undef send

#ifdef DEFINED_WIN32_FOR_TEST
#undef _WIN32
#endif
#ifdef DEFINED_MSC_VER_FOR_TEST
#undef _MSC_VER
#endif
/* clang-format on */

TEST test_sendfile_basic(void) {
  off_t off = 0;

#if !defined(DEFINED_WIN32_FOR_TEST)
  ASSERT_EQ(-1, sendfile(-1, 0, NULL, 10));
#endif

  reset_mocks();
  ASSERT_EQ(-1, mocked_win_sendfile(-1, 0, NULL, 10));
  ASSERT_EQ(EBADF, errno);

  reset_mocks();
  ASSERT_EQ(0, mocked_win_sendfile(1, 0, NULL, 0));

  reset_mocks();
  off = -1;
  ASSERT_EQ(-1, mocked_win_sendfile(1, 0, &off, 10));
  ASSERT_EQ(EINVAL, errno);

  reset_mocks();
  off = 0;
  mock_lseek_ret[0] = 0;
  mock_lseek_ret[1] = -1;
  ASSERT_EQ(-1, mocked_win_sendfile(1, 0, &off, 10));

  reset_mocks();
  off = 0;
  mock_lseek_ret[0] = 0;
  mock_lseek_ret[1] = 0;
  mock_lseek_ret[2] = 0;
  mock_read_ret[0] = 10;
  mock_write_ret[0] = 10;
  ASSERT_EQ(10, mocked_win_sendfile(1, 0, &off, 10));
  ASSERT_EQ(10, off);

  reset_mocks();
  mock_read_ret[0] = 8192;
  mock_read_ret[1] = 1808;
  mock_write_ret[0] = 8192;
  mock_write_ret[1] = 1808;
  ASSERT_EQ(10000, mocked_win_sendfile(1, 0, NULL, 10000));

  reset_mocks();
  off = 0;
  mock_read_ret[0] = -1;
  ASSERT_EQ(-1, mocked_win_sendfile(1, 0, &off, 10));

  reset_mocks();
  off = 0;
  mock_read_ret[0] = 0;
  ASSERT_EQ(0, mocked_win_sendfile(1, 0, &off, 10));

  reset_mocks();
  mock_read_ret[0] = 5;
  mock_read_ret[1] = -1;
  mock_write_ret[0] = 5;
  ASSERT_EQ(5, mocked_win_sendfile(1, 0, NULL, 10));

  reset_mocks();
  mock_read_ret[0] = 10;
  mock_write_ret[0] = -1;
  ASSERT_EQ(-1, mocked_win_sendfile(1, 0, NULL, 10));

  reset_mocks();
  off = 0;
  mock_read_ret[0] = 10;
  mock_write_ret[0] = -1;
  ASSERT_EQ(-1, mocked_win_sendfile(1, 0, &off, 10));

  reset_mocks();
  mock_read_ret[0] = 10;
  mock_read_ret[1] = 10;
  mock_write_ret[0] = 10;
  mock_write_ret[1] = -1;
  ASSERT_EQ(10, mocked_win_sendfile(1, 0, NULL, 20));

  reset_mocks();
  mock_read_ret[0] = 10;
  mock_write_ret[0] = 5;
  ASSERT_EQ(5, mocked_win_sendfile(1, 0, NULL, 10));

  PASS();
}

TEST test_sendfile_branches(void) {
  int nwritten = 0;

  reset_mocks();
  /* Hit in_fd < 0 after out_fd >= 0 */
  ASSERT_EQ(-1, mocked_win_sendfile(1, -1, NULL, 10));
  ASSERT_EQ(EBADF, errno);

  reset_mocks();
  /* Hit restore_pos == 0 in read fail when total == 0 */
  mock_read_ret[0] = -1;
  ASSERT_EQ(-1, mocked_win_sendfile(1, 0, NULL, 10));

  /* Direct sendfile_write_out error & socket fallback branches */
  reset_mocks();
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT,
            sendfile_write_out(1, NULL, 4U, &nwritten));
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT,
            sendfile_write_out(1, "abcd", 4U, NULL));

  /* out_fd >= 2048 and out_fd < 0 bypass _get_osfhandle and use _write */
  reset_mocks();
  mock_write_ret[0] = 4;
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
            sendfile_write_out(2048, "abcd", 4U, &nwritten));
  ASSERT_EQ(4, nwritten);
  reset_mocks();
  mock_write_ret[0] = -1;
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_IO,
            sendfile_write_out(-1, "abcd", 4U, &nwritten));

  /* Valid socket handle where send() succeeds */
  reset_mocks();
  mock_osfhandle_ret = 42;
  mock_send_ret = 7;
  mock_read_ret[0] = 7;
  ASSERT_EQ(7, mocked_win_sendfile(1, 0, NULL, 7));

  /* Valid handle where send() returns SOCKET_ERROR and falls back to _write */
  reset_mocks();
  mock_osfhandle_ret = 42;
  mock_send_ret = -1;
  mock_read_ret[0] = 6;
  mock_write_ret[0] = 6;
  ASSERT_EQ(6, mocked_win_sendfile(1, 0, NULL, 6));

  /* Zero-byte write breaks loop cleanly */
  reset_mocks();
  mock_read_ret[0] = 6;
  mock_write_ret[0] = 0;
  ASSERT_EQ(0, mocked_win_sendfile(1, 0, NULL, 6));

  PASS();
}

SUITE(suite_sys_sendfile) {
  RUN_TEST(test_sendfile_basic);
  RUN_TEST(test_sendfile_branches);
}
