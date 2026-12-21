/* clang-format off */
#include "sys/statfs.h"
#if !defined(_MSC_VER) && !defined(_WIN32) && !defined(__WATCOMC__) &&         \
    !defined(__MSDOS__) && !defined(__DOS__)
#include <fcntl.h>
#include <unistd.h>
#endif
#include "greatest.h"
/* clang-format on */

TEST test_sys_statfs_forwarding_header(void) {
  struct statfs sfs;
#if !defined(_MSC_VER) && !defined(_WIN32) && !defined(__WATCOMC__) &&         \
    !defined(__MSDOS__) && !defined(__DOS__)
  int fd;
#endif

#if defined(_MSC_VER) || defined(_WIN32) || defined(__WATCOMC__) ||            \
    defined(__MSDOS__) || defined(__DOS__) || defined(__APPLE__)
  ASSERT_EQ(-1, statfs(NULL, &sfs));
  ASSERT_EQ(-1, statfs(".", NULL));
  ASSERT_EQ(-1, fstatfs(-1, &sfs));
  ASSERT_EQ(-1, fstatfs(0, NULL));
#endif
  ASSERT_EQ(0, statfs(".", &sfs));
  ASSERT_EQ(-1, statfs("/nonexistent_statfs_header_test_path_99999", &sfs));
#if !defined(_MSC_VER) && !defined(_WIN32) && !defined(__WATCOMC__) &&         \
    !defined(__MSDOS__) && !defined(__DOS__)
  fd = open(".", O_RDONLY);
  ASSERT(fd >= 0);
  ASSERT_EQ(0, fstatfs(fd, &sfs));
  close(fd);
  ASSERT_EQ(-1, fstatfs(29999, &sfs));
#endif
  PASS();
}

SUITE(suite_linux_sys_statfs_header) {
  RUN_TEST(test_sys_statfs_forwarding_header);
}
