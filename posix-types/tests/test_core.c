#ifdef _MSC_VER
#endif /* _MSC_VER */
/* clang-format off */
#include "posix-types.h"
#include "sys/_types.h"
#include <stdio.h>
#include "greatest.h"
/* clang-format on */

TEST test_posix_types_get_info(void) {
  auto_win_msvc_error_t rc;
  int info;

  info = 0;
  rc = posix_types_get_info(NULL);
  if (rc != AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT) {
    printf("Expected AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, got %d\n", (int)rc);
    FAIL();
  }

  rc = posix_types_get_info(&info);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    printf("posix_types_get_info failed with rc=%d\n", (int)rc);
    FAIL();
  }
  ASSERT_EQ(1, info);

  PASS();
}

TEST test_types_definitions(void) {
  pid_t p;
  ssize_t s;
  mode_t m;
  off_t o;
  uid_t u;
  gid_t g;
  useconds_t us;
  suseconds_t sus;
  dev_t d;
  ino_t i;
  nlink_t nl;
  clock_t clk;
  time_t tm;
  fsblkcnt_t fb;
  fsfilcnt_t ff;
  blksize_t bs;
  blkcnt_t bc;
#if defined(_WIN32) || defined(_OFF64_T_DEFINED)
  off64_t o64;
#endif
#if defined(_WIN32) || defined(_TIMER_T_DEFINED)
  timer_t tr;
#endif
#if defined(_WIN32) || defined(_UCHAR_T_DEFINED)
  uchar uc;
#endif

  p = 100;
  s = 200;
  m = 0755;
  o = 300;
  u = 10;
  g = 20;
  us = 50;
  sus = 60;
  d = 1;
  i = 2;
  nl = 3;
  clk = 10;
  tm = 1000;
  fb = 1024;
  ff = 2048;
  bs = 4096;
  bc = 8;

  ASSERT_EQ(100, (int)p);
  ASSERT_EQ(200, (int)s);
#if defined(_WIN32) || defined(_MSC_VER) || defined(SSIZE_MAX)
  ASSERT(SSIZE_MAX > (ssize_t)200);
#endif
  ASSERT_EQ(0755, (int)m);
  ASSERT_EQ(300, (int)o);
  ASSERT_EQ(10, (int)u);
  ASSERT_EQ(20, (int)g);
#if defined(_WIN32) && !defined(__WATCOMC__)
  ASSERT_EQ(4U, (unsigned int)sizeof(uid_t));
  ASSERT_EQ(4U, (unsigned int)sizeof(gid_t));
  ASSERT((uid_t)-1 > (uid_t)0);
  ASSERT((gid_t)-1 > (gid_t)0);
#if !defined(__MINGW32__) || defined(_MSC_VER) ||                              \
    (defined(_FILE_OFFSET_BITS) && _FILE_OFFSET_BITS == 64)
  ASSERT(sizeof(off_t) >= 8U);
#else
  ASSERT(sizeof(off_t) >= 4U);
  ASSERT(sizeof(off64_t) >= 8U);
#endif
#endif
  ASSERT_EQ(50, (unsigned int)us);
  ASSERT_EQ(60, (long)sus);
  ASSERT_EQ(1, (unsigned int)d);
  ASSERT_EQ(2, (int)i);
  ASSERT_EQ(3, (int)nl);
  ASSERT_EQ(10L, (long)clk);
  ASSERT_EQ(1000L, (long)tm);
  ASSERT(fb > 0);
  ASSERT(ff > 0);
  ASSERT_EQ(4096L, (long)bs);
  ASSERT_EQ(8L, (long)bc);

#if defined(_WIN32) || defined(_OFF64_T_DEFINED)
  o64 = 400;
  ASSERT_EQ(400, (int)o64);
#endif
#if defined(_WIN32) || defined(_TIMER_T_DEFINED)
  tr = NULL;
  ASSERT_EQ(NULL, tr);
#endif
#if defined(_WIN32) || defined(_UCHAR_T_DEFINED)
  uc = (uchar)0xAA;
  ASSERT_EQ(0xAA, (int)uc);
#endif
#if defined(_WIN32) || defined(_QUAD_T_DEFINED) || defined(__APPLE__) ||       \
    defined(__FreeBSD__)
  if (1) {
    quad_t q;
    u_quad_t uq;
    q = 12345;
    uq = 67890;
    ASSERT(q > 0);
    ASSERT(uq > 0);
  }
#endif

  PASS();
}

TEST test_sys_bsd_underscore_types(void) {
  __off_t bo = 64;
  __size_t bsz = 128U;
  __ssize_t bssz = -16;
  __pid_t bpid = 42;
  __uid_t buid = 1000;
  __gid_t bgid = 1000;
  __mode_t bmode = 0644;
  __time_t bt = 1700000000;
  __suseconds_t bsus = 500;
  __socklen_t bslen = 16;
  __wchar_t bwc = (wchar_t)'A';
  __wint_t bwi = (wint_t)'Z';

  ASSERT_EQ(64, (int)bo);
  ASSERT_EQ(128U, (unsigned int)bsz);
  ASSERT_EQ(-16, (int)bssz);
  ASSERT_EQ(42, (int)bpid);
  ASSERT_EQ(1000, (int)buid);
  ASSERT_EQ(1000, (int)bgid);
  ASSERT_EQ(0644, (int)bmode);
  ASSERT(bt > 0);
  ASSERT_EQ(500L, (long)bsus);
  ASSERT_EQ(16, (int)bslen);
  ASSERT_EQ((int)'A', (int)bwc);
  ASSERT_EQ((int)'Z', (int)bwi);
  ASSERT(sizeof(__va_list) >= sizeof(void *) || sizeof(__va_list) > 0U);
  PASS();
}

SUITE(suite_posix_types_core) {
  RUN_TEST(test_posix_types_get_info);
  RUN_TEST(test_types_definitions);
  RUN_TEST(test_sys_bsd_underscore_types);
}
