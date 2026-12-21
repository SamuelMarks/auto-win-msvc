/* clang-format off */
#include <nl_types.h>
#include "auto-win-msvc-error.h"
#include "greatest.h"
/* clang-format on */

extern NO_DISCARD auto_win_msvc_error_t posix_nl_types_dummy_for_coverage(void);

TEST test_posix_nl_types_catalog(void) {
  nl_catd c = catopen("nonexistent", NL_CAT_LOCALE);
  ASSERT_STR_EQ("default msg", catgets(c, 1, 1, "default msg"));
#if defined(_WIN32) || defined(__WATCOMC__) || defined(__DOS__) ||             \
    defined(__MSDOS__)
  ASSERT(catgets(c, 1, 1, NULL) == NULL);
  ASSERT_EQ(0, catclose(c));
#else
  if (c != (nl_catd)-1 && c != (nl_catd)0) {
    ASSERT_EQ(0, catclose(c));
  }
#endif
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, posix_nl_types_dummy_for_coverage());
  PASS();
}

SUITE(suite_posix_nl_types_core) { RUN_TEST(test_posix_nl_types_catalog); }
