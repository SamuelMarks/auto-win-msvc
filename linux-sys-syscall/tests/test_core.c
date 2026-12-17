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

  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, syscall(SYS_gettid, &tid));
  ASSERT(tid != 0);

  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, syscall(SYS_gettid, NULL));
  ASSERT_EQ(EINVAL, errno);

  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED, syscall(99999, &tid));
  ASSERT_EQ(ENOSYS, errno);
#endif
  PASS();
}

SUITE(suite_linux_sys_syscall_core) {
  RUN_TEST(test_linux_sys_syscall_init);
  RUN_TEST(test_syscall_functions);
}
