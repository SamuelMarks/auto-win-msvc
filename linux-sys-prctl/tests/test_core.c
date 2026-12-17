/* clang-format off */
#include "greatest.h"
#include "linux-sys-prctl.h"
#include <errno.h>
#include <stdio.h>
/* clang-format on */

TEST test_linux_sys_prctl_init(void) {
  int status = 0;

  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, linux_sys_prctl_init(NULL));
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, linux_sys_prctl_init(&status));
  ASSERT_EQ(1, status);
  PASS();
}

TEST test_linux_sys_prctl_operations(void) {
#if defined(_MSC_VER) && !defined(__clang__)
  auto_win_msvc_error_t err;
  int sig;

  err = prctl(PR_SET_NAME, NULL);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, err);

  err = prctl(PR_SET_NAME, "worker_thread");
  ASSERT(err == AUTO_WIN_MSVC_SUCCESS ||
         err == AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED);

  err = prctl(PR_SET_PDEATHSIG, 0);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, err);

  err = prctl(PR_GET_PDEATHSIG, NULL);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, err);

  sig = -1;
  err = prctl(PR_GET_PDEATHSIG, &sig);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, err);
  ASSERT_EQ(0, sig);

  err = prctl(99999);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED, err);

#elif defined(_WIN32)
  auto_win_msvc_error_t err;

  errno = 0;
  err = prctl(-1);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, err);
  ASSERT_EQ(EINVAL, errno);

  err = prctl(PR_SET_NAME, "test");
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED, err);
#endif
  PASS();
}

SUITE(suite_linux_sys_prctl_core) {
  RUN_TEST(test_linux_sys_prctl_init);
  RUN_TEST(test_linux_sys_prctl_operations);
}
