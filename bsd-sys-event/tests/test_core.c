#ifdef _MSC_VER
#endif /* _MSC_VER */
/* clang-format off */
#include "greatest.h"
#include "bsd-sys-event.h"
#include <errno.h>
#include <stdio.h>
#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
#include <unistd.h>
#endif
/* clang-format on */

TEST test_bsd_sys_event_get_support(void) {
  auto_win_msvc_error_t rc = AUTO_WIN_MSVC_SUCCESS;
  int supported = 0;

  rc = bsd_sys_event_get_support(NULL);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  rc = bsd_sys_event_get_support(&supported);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, rc);

  PASS();
}

TEST test_kqueue_and_kevent(void) {
  auto_win_msvc_error_t rc = AUTO_WIN_MSVC_SUCCESS;
  int supported = 0;
  int kq = -1;
  int ret = 0;

  rc = bsd_sys_event_get_support(&supported);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, rc);

#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) ||      \
    defined(__NetBSD__)
  ASSERT_EQ(1, supported);
  kq = kqueue();
  ASSERT(kq >= 0);
  ASSERT_EQ(0, close(kq));
  ret = kevent(-1, NULL, 0, NULL, 0, NULL);
  ASSERT_EQ(-1, ret);
#else
  ASSERT_EQ(0, supported);
  kq = kqueue();
  ASSERT_EQ(-1, kq);
  ASSERT_EQ(ENOSYS, errno);
  ret = kevent(-1, NULL, 0, NULL, 0, NULL);
  ASSERT_EQ(-1, ret);
  ASSERT_EQ(ENOSYS, errno);
#endif

  PASS();
}

SUITE(suite_bsd_sys_event_core) {
  RUN_TEST(test_bsd_sys_event_get_support);
  RUN_TEST(test_kqueue_and_kevent);
}
