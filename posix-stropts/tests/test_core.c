#ifdef _MSC_VER
#endif /* _MSC_VER */
/* clang-format off */
#include "stropts.h"
#include "auto-win-msvc-error.h"
#include "greatest.h"
/* clang-format on */

extern NO_DISCARD auto_win_msvc_error_t dummy_posix_stropts(void);

TEST test_posix_isastream(void) {
  int rc;

  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, dummy_posix_stropts());

  rc = posix_isastream(-1);
  ASSERT_EQ(-1, rc);

  rc = posix_isastream(0);
  ASSERT_EQ(0, rc);

  PASS();
}

SUITE(suite_posix_stropts_core) { RUN_TEST(test_posix_isastream); }
