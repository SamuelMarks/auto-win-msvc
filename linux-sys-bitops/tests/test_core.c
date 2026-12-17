/* clang-format off */
#include "greatest.h"
#include "linux-sys-bitops.h"
#include <errno.h>
#include <stdio.h>
/* clang-format on */

TEST test_linux_sys_bitops_init(void) {
  int status = 0;

  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, linux_sys_bitops_init(NULL));
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, linux_sys_bitops_init(&status));
  ASSERT_EQ(1, status);

  PASS();
}

TEST test_bitops_basic(void) {
  /* ffs */
  ASSERT_EQ(0, posix_ffs(0));
  ASSERT_EQ(1, posix_ffs(1));
  ASSERT_EQ(2, posix_ffs(2));
  ASSERT_EQ(5, posix_ffs(16));

  /* fls */
  ASSERT_EQ(0, posix_fls(0));
  ASSERT_EQ(1, posix_fls(1));
  ASSERT_EQ(2, posix_fls(2));
  ASSERT_EQ(5, posix_fls(16));
#if defined(__I86__)
  ASSERT_EQ(15, posix_fls(0x4000));
#else
  ASSERT_EQ(32, posix_fls((int)0x80000000U));
#endif

  /* __ffs */
  ASSERT_EQ(4UL, posix___ffs(0x10UL));
  ASSERT_EQ(0UL, posix___ffs(0UL));
  ASSERT_EQ(4UL, __ffs(0x10UL));
  ASSERT_EQ(0UL, __ffs(0UL));

  /* ffz */
  ASSERT_EQ(4UL, posix_ffz(~(0x10UL)));
  ASSERT_EQ(0UL, posix_ffz(~(0UL)));
  ASSERT_EQ(4UL, ffz(~(0x10UL)));
  ASSERT_EQ(0UL, ffz(~(0UL)));

  /* Check fls64 */
  ASSERT_EQ(0, posix_fls64(0));
  ASSERT_EQ(1, posix_fls64(1));
#if defined(_MSC_VER) || defined(__WATCOMC__)
  {
    unsigned __int64 val1 = 1;
    unsigned __int64 val2 = 1;
    val1 <<= 32;
    val2 <<= 63;
    ASSERT_EQ(33, posix_fls64(val1));
    ASSERT_EQ(64, posix_fls64(val2));
  }
#else
  {
    __extension__ unsigned long long val1 = 1;
    __extension__ unsigned long long val2 = 1;
    val1 <<= 32;
    val2 <<= 63;
    ASSERT_EQ(33, posix_fls64(val1));
    ASSERT_EQ(64, posix_fls64(val2));
  }
#endif

  PASS();
}

TEST test_bitops_modifications(void) {
  unsigned long bits = 0;
  int res;

  /* Atomic-like operations (standard void facade + macro shims) */
  errno = 0;
  set_bit(0, &bits);
  ASSERT_EQ(0, errno);
  ASSERT_EQ(1UL, bits);

  /* Test again when set to hit "old != 0" branches */
  posix_set_bit(0, &bits);
  ASSERT_EQ(1UL, bits);
  clear_bit(0, &bits);
  ASSERT_EQ(0UL, bits);
  posix_clear_bit(0, &bits);
  ASSERT_EQ(0UL, bits);

  change_bit(0, &bits);
  ASSERT_EQ(1UL, bits);

  posix_change_bit(0, &bits);
  ASSERT_EQ(0UL, bits);

  /* test and set / clear / change */
  bits = 0;
  res = posix_test_and_set_bit(1, &bits);
  ASSERT_EQ(0, res);
  ASSERT_EQ(2UL, bits);
  res = posix_test_and_set_bit(1, &bits);
  ASSERT(res != 0);

  res = posix_test_and_clear_bit(1, &bits);
  ASSERT(res != 0);
  ASSERT_EQ(0UL, bits);
  res = posix_test_and_clear_bit(1, &bits);
  ASSERT_EQ(0, res);

  res = posix_test_and_change_bit(2, &bits);
  ASSERT_EQ(0, res);
  ASSERT_EQ(4UL, bits);
  res = posix_test_and_change_bit(2, &bits);
  ASSERT(res != 0);
  ASSERT_EQ(0UL, bits);

  /* Underscore versions */
  __set_bit(3, &bits);
  ASSERT_EQ(8UL, bits);
  __clear_bit(3, &bits);
  ASSERT_EQ(0UL, bits);
  __change_bit(4, &bits);
  ASSERT_EQ(16UL, bits);

  res = posix___test_and_set_bit(5, &bits);
  ASSERT_EQ(0, res);
  res = posix___test_and_set_bit(5, &bits);
  ASSERT(res != 0);

  res = posix___test_and_clear_bit(5, &bits);
  ASSERT(res != 0);
  res = posix___test_and_clear_bit(5, &bits);
  ASSERT_EQ(0, res);

  res = posix___test_and_change_bit(6, &bits);
  ASSERT_EQ(0, res);
  res = posix___test_and_change_bit(6, &bits);
  ASSERT(res != 0);

  res = posix_test_bit(4, &bits);
  ASSERT(res != 0);
  res = posix_test_bit(5, &bits);
  ASSERT_EQ(0, res);

  PASS();
}

SUITE(suite_linux_sys_bitops_core) {
  RUN_TEST(test_linux_sys_bitops_init);
  RUN_TEST(test_bitops_basic);
  RUN_TEST(test_bitops_modifications);
}

TEST test_bitops_invalid_args(void) {
  unsigned long bits = 0;

  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, posix_set_bit_err(0, NULL));
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, posix_set_bit_err(-1, &bits));
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, posix_clear_bit_err(0, NULL));
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT,
            posix_clear_bit_err(-1, &bits));
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT,
            posix_change_bit_err(0, NULL));
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT,
            posix_change_bit_err(-1, &bits));

  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, posix___set_bit_err(0, NULL));
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT,
            posix___set_bit_err(-1, &bits));
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT,
            posix___clear_bit_err(0, NULL));
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT,
            posix___clear_bit_err(-1, &bits));
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT,
            posix___change_bit_err(0, NULL));
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT,
            posix___change_bit_err(-1, &bits));

  errno = 0;
  set_bit(0, NULL);
  ASSERT_EQ(EINVAL, errno);
  errno = 0;
  set_bit(-1, &bits);
  ASSERT_EQ(EINVAL, errno);

  errno = 0;
  clear_bit(0, NULL);
  ASSERT_EQ(EINVAL, errno);
  errno = 0;
  clear_bit(-1, &bits);
  ASSERT_EQ(EINVAL, errno);

  errno = 0;
  change_bit(0, NULL);
  ASSERT_EQ(EINVAL, errno);
  errno = 0;
  change_bit(-1, &bits);
  ASSERT_EQ(EINVAL, errno);

  errno = 0;
  __set_bit(0, NULL);
  ASSERT_EQ(EINVAL, errno);
  errno = 0;
  __set_bit(-1, &bits);
  ASSERT_EQ(EINVAL, errno);

  errno = 0;
  __clear_bit(0, NULL);
  ASSERT_EQ(EINVAL, errno);
  errno = 0;
  __clear_bit(-1, &bits);
  ASSERT_EQ(EINVAL, errno);

  errno = 0;
  __change_bit(0, NULL);
  ASSERT_EQ(EINVAL, errno);
  errno = 0;
  __change_bit(-1, &bits);
  ASSERT_EQ(EINVAL, errno);

  PASS();
}

SUITE(suite_linux_sys_bitops_extra) { RUN_TEST(test_bitops_invalid_args); }
