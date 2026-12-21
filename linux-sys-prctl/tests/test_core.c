/* clang-format off */
#include "linux-sys-prctl.h"
#include <errno.h>
#include <stdio.h>
#include "greatest.h"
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
  int rc;
  int sig;

  errno = 0;
  rc = prctl(PR_SET_NAME, NULL);
  ASSERT_EQ(-1, rc);
  ASSERT_EQ(EINVAL, errno);

  rc = prctl(PR_SET_NAME, "worker_thread");
  ASSERT(rc == 0 || rc == -1);

  rc = prctl(PR_SET_PDEATHSIG, 0);
  ASSERT_EQ(0, rc);

  errno = 0;
  rc = prctl(PR_GET_PDEATHSIG, NULL);
  ASSERT_EQ(-1, rc);
  ASSERT_EQ(EFAULT, errno);

  sig = -1;
  rc = prctl(PR_GET_PDEATHSIG, &sig);
  ASSERT_EQ(0, rc);
  ASSERT_EQ(0, sig);

  errno = 0;
  rc = prctl(99999);
  ASSERT_EQ(-1, rc);
  ASSERT_EQ(ENOSYS, errno);

#elif defined(_WIN32)
  int rc;

  errno = 0;
  rc = prctl(-1);
  ASSERT_EQ(-1, rc);
  ASSERT_EQ(EINVAL, errno);

  errno = 0;
  rc = prctl(PR_SET_NAME, "test");
  ASSERT_EQ(-1, rc);
  ASSERT_EQ(ENOSYS, errno);
#endif
  PASS();
}

SUITE(suite_linux_sys_prctl_core) {
  RUN_TEST(test_linux_sys_prctl_init);
  RUN_TEST(test_linux_sys_prctl_operations);
}
