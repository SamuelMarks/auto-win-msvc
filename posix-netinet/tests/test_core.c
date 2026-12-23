#ifdef _MSC_VER
#endif /* _MSC_VER */
/* clang-format off */
#include "netinet/in.h"
#include "netinet/ip.h"
#include "netinet/ip_icmp.h"
#include "netinet/icmp6.h"
#include "netinet/tcp.h"
#include "posix-netinet-in.h"
#include "posix-netinet-tcp.h"
#include <stdio.h>
#include <string.h>
#include "greatest.h"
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
  ASSERT_EQ(20U, (unsigned int)sizeof(struct iphdr));
  ASSERT_EQ(20U, (unsigned int)sizeof(struct ip));
  ASSERT_EQ(20U, (unsigned int)sizeof(struct tcphdr));
  {
    struct iphdr ih;
    struct ip bsd_ip;
    struct tcphdr th;
    memset(&ih, 0, sizeof(ih));
    memset(&bsd_ip, 0, sizeof(bsd_ip));
    memset(&th, 0, sizeof(th));
    ih.version = 4U;
    ih.ihl = 5U;
    bsd_ip.ip_v = 4U;
    bsd_ip.ip_hl = 5U;
    th.th_off = 5U;
    th.th_x2 = 0U;
    ASSERT_EQ(4U, (unsigned int)ih.version);
    ASSERT_EQ(5U, (unsigned int)ih.ihl);
    ASSERT_EQ(4U, (unsigned int)bsd_ip.ip_v);
    ASSERT_EQ(5U, (unsigned int)bsd_ip.ip_hl);
    ASSERT_EQ(5U, (unsigned int)th.th_off);
    ASSERT_EQ(0U, (unsigned int)th.th_x2);
  }
  ASSERT(sizeof(struct icmp) >= 8U);
  ASSERT_EQ(8, ICMP_ECHO);
  ASSERT_EQ(0, ICMP_ECHOREPLY);
  ASSERT_EQ(8U, (unsigned int)sizeof(struct icmp6_hdr));
  ASSERT_EQ(128, ICMP6_ECHO_REQUEST);
  ASSERT_EQ(129, ICMP6_ECHO_REPLY);
#if defined(__CYGWIN__)
  {
    struct in_pktinfo pkt;
    memset(&pkt, 0, sizeof(pkt));
    pkt.ipi_spec_dst.s_addr = 0x0100007FUL;
    ASSERT_EQ(0x0100007FUL, (unsigned long)pkt.ipi_addr.s_addr);
  }
#endif
  PASS();
}

SUITE(suite_posix_netinet_core) {
  RUN_TEST(test_posix_netinet_get_info);
  RUN_TEST(test_posix_netinet_is_ipv4_loopback);
  RUN_TEST(test_posix_netinet_constants);
}
