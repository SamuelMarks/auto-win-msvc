/* clang-format off */
#include "greatest.h"
#include "linux-sys-syscall.h"
#include <errno.h>
#include <stdio.h>
/* clang-format on */

TEST test_linux_sys_syscall_init(void) {
  int status = 0;

  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, linux_sys_syscall_init(NULL));
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, linux_sys_syscall_init(&status));
  ASSERT_EQ(1, status);

  PASS();
}

TEST test_syscall_functions(void) {
#if defined(_MSC_VER) && !defined(__clang__)
  long tid = 0;

  tid = syscall(SYS_gettid);
  ASSERT(tid > 0);

  errno = 0;
  ASSERT_EQ(-1L, syscall(-1L));
  ASSERT_EQ(EINVAL, errno);

  errno = 0;
  ASSERT_EQ(-1L, syscall(99999L));
  ASSERT_EQ(ENOSYS, errno);
#endif
  PASS();
}

SUITE(suite_linux_sys_syscall_core) {
  RUN_TEST(test_linux_sys_syscall_init);
  RUN_TEST(test_syscall_functions);
}
