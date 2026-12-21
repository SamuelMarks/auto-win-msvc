/* clang-format off */
#include <errno.h>

#ifndef _WIN32
#define DEFINED_WIN32_FOR_TEST
#define _WIN32 1
#endif
#ifndef _MSC_VER
#define DEFINED_MSC_VER_FOR_TEST
#define _MSC_VER 1
#endif

#include "../src/sys_eventfd.c"

#ifdef DEFINED_WIN32_FOR_TEST
#undef _WIN32
#endif
#ifdef DEFINED_MSC_VER_FOR_TEST
#undef _MSC_VER
#endif
#include "greatest.h"
/* clang-format on */

TEST test_eventfd(void) {
  int rc = 0;
  eventfd_t val = 0;
  (void)rc;

  errno = 0;
  rc = eventfd(0, -1);
  ASSERT_EQ(-1, rc);
  ASSERT_EQ(EINVAL, errno);

  errno = 0;
  rc = eventfd(~0U, 0);
  ASSERT_EQ(-1, rc);
  ASSERT_EQ(EINVAL, errno);

  errno = 0;
  rc = eventfd(0, EFD_CLOEXEC | EFD_NONBLOCK | EFD_SEMAPHORE);
  ASSERT_EQ(-1, rc);
  ASSERT_EQ(ENOSYS, errno);

  errno = 0;
  ASSERT_EQ(-1, eventfd_read(-1, &val));
  ASSERT_EQ(EINVAL, errno);

  errno = 0;
  ASSERT_EQ(-1, eventfd_read(0, NULL));
  ASSERT_EQ(EINVAL, errno);

  errno = 0;
  ASSERT_EQ(-1, eventfd_read(0, &val));
  ASSERT_EQ(ENOSYS, errno);

  errno = 0;
  ASSERT_EQ(-1, eventfd_write(-1, (eventfd_t)1));
  ASSERT_EQ(EINVAL, errno);

  errno = 0;
  ASSERT_EQ(-1, eventfd_write(0, ~(eventfd_t)0));
  ASSERT_EQ(EINVAL, errno);

  errno = 0;
  ASSERT_EQ(-1, eventfd_write(0, (eventfd_t)1));
  ASSERT_EQ(ENOSYS, errno);

  PASS();
}

SUITE(suite_sys_eventfd) { RUN_TEST(test_eventfd); }

GREATEST_MAIN_DEFS();

int main(int argc, char **argv) {
  GREATEST_MAIN_BEGIN();
  RUN_SUITE(suite_sys_eventfd);
  GREATEST_MAIN_END();
}
