#ifdef _MSC_VER
#endif /* _MSC_VER */
/* clang-format off */
#include "posix-arpa-inet.h"
#include <stdio.h>
#include "greatest.h"
/* clang-format on */

TEST test_posix_arpa_init(void) {
  auto_win_msvc_error_t rc;

  rc = posix_arpa_inet_parse_ipv4(NULL, NULL);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);
  PASS();
}

TEST test_inet_parse_ipv4(void) {
  struct in_addr addr;
  auto_win_msvc_error_t rc;

  rc = posix_arpa_inet_parse_ipv4("127.0.0.1", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, rc);

  rc = posix_arpa_inet_parse_ipv4("0x7f.0.0.1", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, rc);

  rc = posix_arpa_inet_parse_ipv4("0177.0.0.1", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, rc);

  rc = posix_arpa_inet_parse_ipv4("0xffffffff", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, rc);

  rc = posix_arpa_inet_parse_ipv4("0X7F.0X00.0X00.0X01", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, rc);

  rc = posix_arpa_inet_parse_ipv4("127.1", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, rc);

  rc = posix_arpa_inet_parse_ipv4("127.0.1", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, rc);

  /* Overflows and invalid */
  rc = posix_arpa_inet_parse_ipv4("256.0.0.1", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  /* test 2 part branch failure limit */
  rc = posix_arpa_inet_parse_ipv4("256.1", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  rc = posix_arpa_inet_parse_ipv4("127.0x1000000", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  rc = posix_arpa_inet_parse_ipv4("127.0.0.0x100", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  rc = posix_arpa_inet_parse_ipv4("127.0.0.256", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  rc = posix_arpa_inet_parse_ipv4("127.0x10000.1", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  rc = posix_arpa_inet_parse_ipv4("127.0.0.1.5", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  rc = posix_arpa_inet_parse_ipv4("127.0.0.1.5.", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  rc = posix_arpa_inet_parse_ipv4("foo.bar", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  rc = posix_arpa_inet_parse_ipv4("127.0.0.1foo", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  rc = posix_arpa_inet_parse_ipv4("9999999999999999999999999999999", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  PASS();
}

TEST test_inet_parse_ipv4_more(void) {
  struct in_addr addr;
  auto_win_msvc_error_t rc;

  /* null check */
  rc = posix_arpa_inet_parse_ipv4(NULL, &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);
  rc = posix_arpa_inet_parse_ipv4("127.0.0.1", NULL);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  /* hex parsing with non-hex alpha */
  rc = posix_arpa_inet_parse_ipv4("0x1z", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);
  rc = posix_arpa_inet_parse_ipv4("0x1Z", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  /* digit_val >= base */
  rc = posix_arpa_inet_parse_ipv4("019", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  /* 2 parts (a.b) limits */
  rc = posix_arpa_inet_parse_ipv4("256.1", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);
  rc = posix_arpa_inet_parse_ipv4("127.16777216", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  /* 3 parts (a.b.c) limits */
  rc = posix_arpa_inet_parse_ipv4("256.0.0", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);
  rc = posix_arpa_inet_parse_ipv4("127.256.0", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);
  rc = posix_arpa_inet_parse_ipv4("127.0.65536", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  /* 4 parts (a.b.c.d) limits */
  rc = posix_arpa_inet_parse_ipv4("127.256.0.1", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);
  rc = posix_arpa_inet_parse_ipv4("127.0.256.1", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  /* overflow value check */
  rc = posix_arpa_inet_parse_ipv4("4294967296", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, rc);

  /* 1 part success */
  rc = posix_arpa_inet_parse_ipv4("2130706433", &addr); /* 127.0.0.1 */
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, rc);

  /* 2 parts success */
  rc = posix_arpa_inet_parse_ipv4("127.1", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, rc);

  /* 3 parts success */
  rc = posix_arpa_inet_parse_ipv4("127.0.1", &addr);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, rc);

  PASS();
}

TEST test_inet_addr(void) {
  ASSERT_EQ(0x0100007f, posix_inet_addr("127.0.0.1"));
  ASSERT_EQ(INADDR_NONE, posix_inet_addr("256.256.256.256"));
  PASS();
}

TEST test_inet_aton(void) {
  struct in_addr addr;
  ASSERT_EQ(1, posix_inet_aton("127.0.0.1", &addr));
  ASSERT_EQ(0x0100007f, addr.s_addr);
  ASSERT_EQ(1, posix_inet_aton("127.0.0.1", NULL));
  ASSERT_EQ(0, posix_inet_aton("invalid", NULL));

  ASSERT_EQ(0, posix_inet_aton("invalid", &addr));
  PASS();
}

TEST test_cdecl_byteorder_and_ntop_pton(void) {
  uint32_t (*fp_htonl)(uint32_t) = &posix_htonl;
  uint32_t (*fp_ntohl)(uint32_t) = &posix_ntohl;
  uint16_t (*fp_htons)(uint16_t) = &posix_htons;
  uint16_t (*fp_ntohs)(uint16_t) = &posix_ntohs;
  char *(*fp_ntoa)(struct in_addr) = &posix_inet_ntoa;
  int (*fp_pton)(int, const char *, void *) = &posix_inet_pton;
  const char *(*fp_ntop)(int, const void *, char *, socklen_t) =
      &posix_inet_ntop;
  struct in_addr a4;
  unsigned char v6[16];
  char buf[64];
  int af4;
  int af6;

#ifdef AF_INET
  af4 = AF_INET;
#else
  af4 = 2;
#endif
#ifdef AF_INET6
  af6 = AF_INET6;
#elif defined(_WIN32) || defined(__WATCOMC__) || defined(__MSDOS__) ||         \
    defined(__DOS__)
  af6 = 23;
#else
  af6 = 10;
#endif

  ASSERT_EQ((uint32_t)0x12345678UL, fp_ntohl(fp_htonl((uint32_t)0x12345678UL)));
  ASSERT_EQ((uint16_t)0x1234U, fp_ntohs(fp_htons((uint16_t)0x1234U)));

  ASSERT_EQ(1, posix_inet_aton("192.168.1.42", &a4));
  ASSERT_STR_EQ("192.168.1.42", fp_ntoa(a4));

  /* pton NULL & unsupported AF */
  ASSERT_EQ(-1, fp_pton(af4, NULL, &a4));
  ASSERT_EQ(-1, fp_pton(af4, "1.2.3.4", NULL));
  ASSERT_EQ(-1, fp_pton(9999, "1.2.3.4", &a4));

  /* pton strict IPv4 valid & every invalid branch */
  ASSERT_EQ(1, fp_pton(af4, "10.0.20.255", &a4));
  ASSERT(fp_ntop(af4, &a4, buf, (socklen_t)sizeof(buf)) == buf);
  ASSERT_STR_EQ("10.0.20.255", buf);
  ASSERT_EQ(0, fp_pton(af4, "01.2.3.4", &a4));
  ASSERT_EQ(0, fp_pton(af4, "256.2.3.4", &a4));
  ASSERT_EQ(0, fp_pton(af4, "1.2.3.4.5", &a4));
  ASSERT_EQ(0, fp_pton(af4, "1.2.3.4.", &a4));
  ASSERT_EQ(0, fp_pton(af4, ".1.2.3", &a4));
  ASSERT_EQ(0, fp_pton(af4, "1..2.3", &a4));
  ASSERT_EQ(0, fp_pton(af4, "1.2.3", &a4));
  ASSERT_EQ(0, fp_pton(af4, "1.2.3.", &a4));
  ASSERT_EQ(0, fp_pton(af4, "1.2.3.x", &a4));
  ASSERT_EQ(0, fp_pton(af4, "", &a4));

  /* pton IPv6 valid & every invalid branch */
  ASSERT_EQ(1, fp_pton(af6, "::", v6));
  ASSERT(fp_ntop(af6, v6, buf, (socklen_t)sizeof(buf)) == buf);
  ASSERT_STR_EQ("::", buf);

  ASSERT_EQ(1, fp_pton(af6, "::1", v6));
  ASSERT(fp_ntop(af6, v6, buf, (socklen_t)sizeof(buf)) == buf);
  ASSERT_STR_EQ("::1", buf);

  ASSERT_EQ(1, fp_pton(af6, "2001:db8::", v6));
  ASSERT(fp_ntop(af6, v6, buf, (socklen_t)sizeof(buf)) == buf);
  ASSERT_STR_EQ("2001:db8::", buf);

  ASSERT_EQ(1, fp_pton(af6, "2001:0db8:0:0:1:0:0:1", v6));
  ASSERT(fp_ntop(af6, v6, buf, (socklen_t)sizeof(buf)) == buf);
  ASSERT_STR_EQ("2001:db8::1:0:0:1", buf);

  ASSERT_EQ(1, fp_pton(af6, "2001:db8:0:1:0:0:0:2", v6));
  ASSERT(fp_ntop(af6, v6, buf, (socklen_t)sizeof(buf)) == buf);
  ASSERT_STR_EQ("2001:db8:0:1::2", buf);

  ASSERT_EQ(1, fp_pton(af6, "1:2:3:4:5:6:7:8", v6));
  ASSERT(fp_ntop(af6, v6, buf, (socklen_t)sizeof(buf)) == buf);
  ASSERT_STR_EQ("1:2:3:4:5:6:7:8", buf);

  ASSERT_EQ(1, fp_pton(af6, "FE80::ABCD:192.0.2.33", v6));
  ASSERT(fp_ntop(af6, v6, buf, (socklen_t)sizeof(buf)) == buf);
  ASSERT_STR_EQ("fe80::abcd:c000:221", buf);

  /* IPv6 single-zero group must NOT compress to :: per RFC 5952 */
  ASSERT_EQ(1, fp_pton(af6, "1:0:2:3:4:5:6:7", v6));
  ASSERT(fp_ntop(af6, v6, buf, (socklen_t)sizeof(buf)) == buf);
  ASSERT_STR_EQ("1:0:2:3:4:5:6:7", buf);

  ASSERT_EQ(1, fp_pton(af6, "1:2:3:4:5:6:7:0", v6));
  ASSERT(fp_ntop(af6, v6, buf, (socklen_t)sizeof(buf)) == buf);
  ASSERT_STR_EQ("1:2:3:4:5:6:7:0", buf);

  ASSERT_EQ(1, fp_pton(af6, "1:0:0:2:3:0:0:0", v6));
  ASSERT(fp_ntop(af6, v6, buf, (socklen_t)sizeof(buf)) == buf);
  ASSERT_STR_EQ("1:0:0:2:3::", buf);

  ASSERT_EQ(1, fp_pton(af6, "1:0:0:0:2:3:0:0", v6));
  ASSERT(fp_ntop(af6, v6, buf, (socklen_t)sizeof(buf)) == buf);
  ASSERT_STR_EQ("1::2:3:0:0", buf);

  ASSERT_EQ(0, fp_pton(af6, ":1:2:3:4:5:6:7", v6));
  ASSERT_EQ(0, fp_pton(af6, "12345::1", v6));
  ASSERT_EQ(0, fp_pton(af6, "1::2::3", v6));
  ASSERT_EQ(0, fp_pton(af6, "1:2:3:4:5:6:7:", v6));
  ASSERT_EQ(0, fp_pton(af6, "1:2:3:4:5:6:7:8:9", v6));
  ASSERT_EQ(0, fp_pton(af6, "1:2:3:4:5:6:7:8:9:", v6));
  ASSERT_EQ(0, fp_pton(af6, "1:2:3:4:5:6:7:8:9:a", v6));
  ASSERT_EQ(0, fp_pton(af6, "1:2:3:4:5:6:7:1.2.3.4", v6));
  ASSERT_EQ(0, fp_pton(af6, "::999.0.0.1", v6));
  ASSERT_EQ(0, fp_pton(af6, "1:2:3:4:5:6:7::8", v6));
  ASSERT_EQ(0, fp_pton(af6, "1:2:3:4:5:6:7", v6));
  ASSERT_EQ(0, fp_pton(af6, "1::g", v6));

  /* ntop error branches */
  ASSERT(fp_ntop(af4, NULL, buf, (socklen_t)sizeof(buf)) == NULL);
  ASSERT(fp_ntop(af4, &a4, NULL, (socklen_t)sizeof(buf)) == NULL);
  ASSERT(fp_ntop(af4, &a4, buf, (socklen_t)0) == NULL);
  ASSERT(fp_ntop(af4, &a4, buf, (socklen_t)4) == NULL);
  ASSERT(fp_ntop(af6, v6, buf, (socklen_t)2) == NULL);
  ASSERT(fp_ntop(9999, &a4, buf, (socklen_t)sizeof(buf)) == NULL);

  PASS();
}

SUITE(suite_posix_arpa_core) {
  RUN_TEST(test_posix_arpa_init);
  RUN_TEST(test_inet_parse_ipv4);
  RUN_TEST(test_inet_parse_ipv4_more);
  RUN_TEST(test_inet_addr);
  RUN_TEST(test_inet_aton);
  RUN_TEST(test_cdecl_byteorder_and_ntop_pton);
}
