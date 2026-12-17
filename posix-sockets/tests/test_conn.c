#ifdef _MSC_VER
#endif /* _MSC_VER */
#if !defined(_WIN32) && !defined(_MSC_VER)
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#ifndef _DEFAULT_SOURCE
#define _DEFAULT_SOURCE 1
#endif
#ifndef _DARWIN_C_SOURCE
#define _DARWIN_C_SOURCE 1
#endif
#endif
/* clang-format off */
#include "greatest.h"
#include "posix-sockets.h"
#include <sys/un.h>
#include <string.h>
#if defined(_WIN32)
#if defined(_MSC_VER) && _MSC_VER >= 1900
#include <../ucrt/io.h>
#else
#include <io.h>
#endif
#else
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#endif
/* clang-format on */

#if defined(_WIN32)
extern void posix_register_crt_socket(intptr_t fd, intptr_t s);
extern NO_DISCARD auto_win_msvc_error_t clear_as_socket(intptr_t fd);
#endif

TEST test_sys_un(void) {
  struct sockaddr_un un_addr;
  un_addr.sun_family = AF_UNIX;
#if defined(_MSC_VER)
  strcpy_s(un_addr.sun_path, sizeof(un_addr.sun_path), "/tmp/test.sock");
#else
  strcpy(un_addr.sun_path, "/tmp/test.sock");
#endif
  ASSERT_EQ(AF_UNIX, un_addr.sun_family);
  ASSERT_STR_EQ("/tmp/test.sock", un_addr.sun_path);
  PASS();
}

TEST test_posix_accept(void) {
  struct sockaddr sa = {0};
  posix_socklen_t len = 0;
  int rc = posix_accept(1, &sa, &len);
  ASSERT_EQ(-1, rc);
  rc = posix_accept(1, NULL, &len);
  ASSERT_EQ(-1, rc);
  PASS();
}

TEST test_posix_bind(void) {
  struct sockaddr sa;
  int rc;
  memset(&sa, 0, sizeof(sa));
  sa.sa_family = AF_INET;
  rc = posix_bind(1, &sa, sizeof(sa));
  ASSERT_EQ(-1, rc);
  rc = posix_bind(1, NULL, sizeof(sa));
  ASSERT_EQ(-1, rc);
  PASS();
}

TEST test_posix_connect(void) {
  struct sockaddr sa;
  int rc;
  memset(&sa, 0, sizeof(sa));
  sa.sa_family = AF_INET;
  rc = posix_connect(1, &sa, sizeof(sa));
  ASSERT_EQ(-1, rc);
  rc = posix_connect(1, NULL, sizeof(sa));
  ASSERT_EQ(-1, rc);
  PASS();
}

TEST test_posix_connect_retry(void) {
  int rc;
  /* Test default max_retries <= 0 and delay_ms <= 0 branches */
  rc = posix_connect_retry(1, NULL, 0, 0, 0);
  ASSERT_EQ(-1, rc);
  rc = posix_connect_retry(1, NULL, 0, 3, 10);
  ASSERT_EQ(-1, rc);

  /* Test successful connection branch via listening socket on Windows */
  {
    int listener = posix_socket(AF_INET, SOCK_STREAM, 0);
    if (listener >= 0) {
      struct sockaddr_in addr;
      posix_socklen_t addrlen = (posix_socklen_t)sizeof(addr);
      int client;
      int ret;
      memset(&addr, 0, sizeof(addr));
      addr.sin_family = AF_INET;
      addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
      addr.sin_port = 0;

      ASSERT_EQ(0,
                posix_bind(listener, (struct sockaddr *)&addr, sizeof(addr)));
      ASSERT_EQ(
          0, posix_getsockname(listener, (struct sockaddr *)&addr, &addrlen));
      ASSERT_EQ(0, posix_listen(listener, 1));

      client = posix_socket(AF_INET, SOCK_STREAM, 0);
      ASSERT(client >= 0);

      ret = posix_connect_retry(client, (struct sockaddr *)&addr, sizeof(addr),
                                3, 10);
      ASSERT_EQ(0, ret);
#if defined(_WIN32)
      closesocket((SOCKET)client);
#else
      close(client);
#endif

#if defined(_WIN32)
      closesocket((SOCKET)listener);
#else
      close(listener);
#endif
    }
  }

  PASS();
}

TEST test_posix_socketpair(void) {
  intptr_t fds[2];
  int rc;
  char sbuf[4];

#if defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__) ||          \
    defined(__EMSCRIPTEN__)
  rc = posix_socketpair(AF_UNIX, SOCK_STREAM, 0, fds);
  ASSERT_EQ(-1, rc);
  ASSERT_EQ(-1, (int)posix_send(0, "hi", 2, 0));
  memset(sbuf, 0, sizeof(sbuf));
  ASSERT_EQ(-1, (int)posix_recv(0, sbuf, 2, 0));
  PASS();
#else
  /* Valid AF_UNIX call + posix_send / posix_recv */
  rc = posix_socketpair(AF_UNIX, SOCK_STREAM, 0, fds);
  ASSERT_EQ(0, rc);
  ASSERT_EQ(2, (int)posix_send(fds[0], "hi", 2, 0));
  memset(sbuf, 0, sizeof(sbuf));
  ASSERT_EQ(2, (int)posix_recv(fds[1], sbuf, 2, 0));
  ASSERT_EQ('h', sbuf[0]);
  ASSERT_EQ('i', sbuf[1]);
#if defined(_WIN32)
  posix_register_crt_socket(fds[0], 0);
  posix_register_crt_socket(fds[1], 0);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, clear_as_socket(fds[0]));
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, clear_as_socket(fds[1]));
  _close((int)fds[0]);
  _close((int)fds[1]);
#else
  close((int)fds[0]);
  close((int)fds[1]);
#endif

  /* Domain AF_INET conversion test */
  rc = posix_socketpair(AF_INET, SOCK_STREAM, 0, fds);
  ASSERT_EQ(0, rc);
#if defined(_WIN32)
  posix_register_crt_socket(fds[0], 0);
  posix_register_crt_socket(fds[1], 0);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, clear_as_socket(fds[0]));
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, clear_as_socket(fds[1]));
  _close((int)fds[0]);
  _close((int)fds[1]);
#else
  close((int)fds[0]);
  close((int)fds[1]);
#endif

  /* Domain AF_UNSPEC conversion test */
  rc = posix_socketpair(AF_UNSPEC, SOCK_STREAM, 0, fds);
  ASSERT_EQ(0, rc);
#if defined(_WIN32)
  posix_register_crt_socket(fds[0], 0);
  posix_register_crt_socket(fds[1], 0);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, clear_as_socket(fds[0]));
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, clear_as_socket(fds[1]));
  _close((int)fds[0]);
  _close((int)fds[1]);
#else
  close((int)fds[0]);
  close((int)fds[1]);
#endif

  PASS();
#endif
}

struct awm_conn_method_table {
  int (*listen)(int fd, int backlog);
  int (*accept)(int fd);
  int (*connect)(int fd);
  int (*shutdown)(int fd, int how);
  int (*bind)(int fd);
  int (*send)(int fd);
  int (*recv)(int fd);
};

static int awm_dummy_listen_m(int fd, int backlog) { return fd + backlog; }
static int awm_dummy_unary_m(int fd) { return fd * 2; }
static int awm_dummy_shutdown_m(int fd, int how) { return fd + how; }

TEST test_function_like_socket_macros_and_constants(void) {
  struct awm_conn_method_table ct;
  struct sockaddr sa;
  socklen_t slen = (socklen_t)sizeof(sa);
#if !defined(_WIN32)
  int (*gsn_fn)(int, struct sockaddr *, socklen_t *) = getsockname;
  int (*gpn_fn)(int, struct sockaddr *, socklen_t *) = getpeername;
#endif

  ct.listen = awm_dummy_listen_m;
  ct.accept = awm_dummy_unary_m;
  ct.connect = awm_dummy_unary_m;
  ct.shutdown = awm_dummy_shutdown_m;
  ct.bind = awm_dummy_unary_m;
  ct.send = awm_dummy_unary_m;
  ct.recv = awm_dummy_unary_m;

  ASSERT_EQ(15, (ct.listen)(10, 5));
  ASSERT_EQ(20, (ct.accept)(10));
  ASSERT_EQ(20, (ct.connect)(10));
  ASSERT_EQ(12, (ct.shutdown)(10, 2));
  ASSERT_EQ(20, (ct.bind)(10));
  ASSERT_EQ(20, (ct.send)(10));
  ASSERT_EQ(20, (ct.recv)(10));

  memset(&sa, 0, sizeof(sa));
  ASSERT_EQ(-1, listen(-1, 5));
  ASSERT_EQ(-1, shutdown(-1, SHUT_RDWR));
  ASSERT_EQ(-1, getsockname(-1, &sa, &slen));
  ASSERT_EQ(-1, getpeername(-1, &sa, &slen));
#if !defined(_WIN32)
  ASSERT_EQ(-1, gsn_fn(-1, &sa, &slen));
  ASSERT_EQ(-1, gpn_fn(-1, &sa, &slen));
#endif

#ifdef IPPROTO_ICMPV6
  ASSERT_EQ(58, IPPROTO_ICMPV6);
#endif
#ifdef IPPROTO_RAW
  ASSERT_EQ(255, IPPROTO_RAW);
#endif
#ifdef IPV6_CHECKSUM
#if (defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&        \
    !defined(_WIN32)
  ASSERT_EQ(7, IPV6_CHECKSUM);
#else
  ASSERT(IPV6_CHECKSUM > 0);
#endif
#endif
  PASS();
}

TEST test_posix_listen(void) {
  int rc = posix_listen(-1, 5);
  ASSERT_EQ(-1, rc);
  PASS();
}

SUITE(suite_posix_sockets_conn) {
  RUN_TEST(test_sys_un);
  RUN_TEST(test_posix_accept);
  RUN_TEST(test_posix_bind);
  RUN_TEST(test_posix_connect);
  RUN_TEST(test_posix_connect_retry);
  RUN_TEST(test_posix_socketpair);
  RUN_TEST(test_posix_listen);
  RUN_TEST(test_function_like_socket_macros_and_constants);
}
