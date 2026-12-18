#ifdef _MSC_VER
#endif /* _MSC_VER */
/* clang-format off */
#include "greatest.h"
#include "netinet/in.h"
#include "netinet/ip.h"
#include "netinet/tcp.h"
#include "posix-netinet-in.h"
#include "posix-netinet-tcp.h"
#include <stdio.h>
/* clang-format on */

TEST test_posix_netinet_get_info(void) {
  auto_win_msvc_error_t rc;
  int info;

  info = 0;
  rc = posix_netinet_get_info(NULL);
  if (rc != AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT) {
    printf("Expected AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, got %d\n", (int)rc);
    FAIL();
  }

  rc = posix_netinet_get_info(&info);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    printf("posix_netinet_get_info failed with rc=%d\n", (int)rc);
    FAIL();
  }
  ASSERT_EQ(1, info);

  PASS();
}

TEST test_posix_netinet_is_ipv4_loopback(void) {
  auto_win_msvc_error_t rc;
  int is_loopback;

  is_loopback = -1;
  rc = posix_netinet_is_ipv4_loopback(0x7F000001UL, NULL);
  if (rc != AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT) {
    printf("Expected AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, got %d\n", (int)rc);
    FAIL();
  }

  rc = posix_netinet_is_ipv4_loopback(0x7F000001UL, &is_loopback);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    printf("posix_netinet_is_ipv4_loopback failed with rc=%d\n", (int)rc);
    FAIL();
  }
  ASSERT_EQ(1, is_loopback);

  rc = posix_netinet_is_ipv4_loopback(0xC0A80101UL, &is_loopback);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    printf("posix_netinet_is_ipv4_loopback failed with rc=%d\n", (int)rc);
    FAIL();
  }
  ASSERT_EQ(0, is_loopback);

  PASS();
}

TEST test_posix_netinet_constants(void) {
  ASSERT_EQ(0, IPPROTO_IP);
  ASSERT_EQ(1, IPPROTO_ICMP);
  ASSERT_EQ(6, IPPROTO_TCP);
  ASSERT_EQ(17, IPPROTO_UDP);
  ASSERT_EQ(58, IPPROTO_ICMPV6);
  ASSERT_EQ(255, IPPROTO_RAW);
#if (defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&        \
    !defined(_WIN32)
  ASSERT_EQ(7, IPV6_CHECKSUM);
#else
  ASSERT(IPV6_CHECKSUM > 0);
#endif
#if defined(_WIN32) || defined(_MSC_VER) || defined(__DOS__) ||                \
    defined(__MSDOS__) || defined(__WATCOMC__)
  ASSERT_EQ(0x400018, IP_BIND_ADDRESS_NO_PORT);
#elif defined(IP_BIND_ADDRESS_NO_PORT)
  ASSERT(IP_BIND_ADDRESS_NO_PORT > 0);
#endif
  ASSERT_EQ(0UL, INADDR_ANY);
  ASSERT_EQ(0x7F000001UL, INADDR_LOOPBACK);
  ASSERT_EQ(1, TCP_NODELAY);
  ASSERT_EQ(4, IPVERSION);
  ASSERT_EQ(0x10, IPTOS_LOWDELAY);
  PASS();
}

SUITE(suite_posix_netinet_core) {
  RUN_TEST(test_posix_netinet_get_info);
  RUN_TEST(test_posix_netinet_is_ipv4_loopback);
  RUN_TEST(test_posix_netinet_constants);
}
