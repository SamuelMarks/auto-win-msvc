#ifdef _MSC_VER
#endif /* _MSC_VER */
/* clang-format off */
#include "bsd-sys-param.h"
#include <stdio.h>
#include "greatest.h"
/* clang-format on */

TEST test_bsd_sys_param_get_maxpathlen(void) {
  auto_win_msvc_error_t rc = AUTO_WIN_MSVC_SUCCESS;
  size_t maxlen = 0;

  rc = bsd_sys_param_get_maxpathlen(NULL);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  rc = bsd_sys_param_get_maxpathlen(&maxlen);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, rc);
  ASSERT_EQ((size_t)MAXPATHLEN, maxlen);
  PASS();
}

TEST test_bsd_sys_param_macros(void) {
  ASSERT_EQ(3, MIN(3, 5));
  ASSERT_EQ(5, MAX(3, 5));
  ASSERT_EQ(4, howmany(10, 3));
  ASSERT_EQ(12, roundup(10, 4));
  ASSERT(powerof2(8));
  ASSERT(!powerof2(7));
  ASSERT(PIPE_BUF >= 512);
  ASSERT(BSD4_4 >= 1);
  ASSERT(NCARGS >= 1024);
  ASSERT(NOFILE >= 64);
  PASS();
}

extern NO_DISCARD auto_win_msvc_error_t sys_param_dummy_for_coverage(void);

TEST test_sys_param_dummy(void) {
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, sys_param_dummy_for_coverage());
  PASS();
}

SUITE(suite_bsd_sys_param_core) {
  RUN_TEST(test_bsd_sys_param_get_maxpathlen);
  RUN_TEST(test_bsd_sys_param_macros);
  RUN_TEST(test_sys_param_dummy);
}
