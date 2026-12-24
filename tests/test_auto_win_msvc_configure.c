#define AUTO_WIN_MSVC_NO_EVENT2 1
#define AUTO_WIN_MSVC_CONFIGURE_STANDALONE 1
/* clang-format off */
#include <stddef.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#else
#ifdef _WIN64
typedef unsigned __int64 uintptr_t;
#else
typedef unsigned int uintptr_t;
#endif
#endif

#if defined(_MSC_VER) || defined(_WIN32)
static int mock_cfg_setvbuf(void *stream, char *buf, int mode, size_t size);
static int mock_cfg_wsastartup(unsigned short ver, void *data);
static uintptr_t mock_cfg_socket(int af, int type, int proto);
static int mock_cfg_bind(uintptr_t s, const void *addr, int len);
static int mock_cfg_getsockname(uintptr_t s, void *addr, int *len);
static int mock_cfg_listen(uintptr_t s, int backlog);
static int mock_cfg_connect(uintptr_t s, const void *addr, int len);
static uintptr_t mock_cfg_accept(uintptr_t s, void *addr, int *len);
static int mock_cfg_closesocket(uintptr_t s);
static int mock_cfg_ioctlsocket(uintptr_t s, long cmd, unsigned long *argp);
static void mock_cfg_sleep(unsigned long ms);
static int mock_cfg_dup2(int oldfd, int newfd);
static void *mock_cfg_openprocess(unsigned long access, int inherit, unsigned long pid);
static int mock_cfg_terminateprocess(void *h, unsigned int code);
static int mock_cfg_closehandle(void *h);
static unsigned long mock_cfg_waitforsingleobject(void *h, unsigned long ms);
static int mock_cfg_getexitcodeprocess(void *h, unsigned long *code);
static void *mock_cfg_malloc(size_t sz);
static void *mock_cfg_realloc(void *ptr, size_t sz);

#define AWM_CFG_SETVBUF(st, buf, mode, sz) mock_cfg_setvbuf((void *)(st), (char *)(buf), (int)(mode), (size_t)(sz))
#define AWM_CFG_WSASTARTUP(ver, data) mock_cfg_wsastartup((unsigned short)(ver), (void *)(data))
#define AWM_CFG_SOCKET(af, type, proto) ((SOCKET)mock_cfg_socket((int)(af), (int)(type), (int)(proto)))
#define AWM_CFG_BIND(s, addr, len) mock_cfg_bind((uintptr_t)(s), (const void *)(addr), (int)(len))
#define AWM_CFG_GETSOCKNAME(s, addr, len) mock_cfg_getsockname((uintptr_t)(s), (void *)(addr), (int *)(len))
#define AWM_CFG_LISTEN(s, bl) mock_cfg_listen((uintptr_t)(s), (int)(bl))
#define AWM_CFG_CONNECT(s, addr, len) mock_cfg_connect((uintptr_t)(s), (const void *)(addr), (int)(len))
#define AWM_CFG_ACCEPT(s, addr, len) ((SOCKET)mock_cfg_accept((uintptr_t)(s), (void *)(addr), (int *)(len)))
#define AWM_CFG_CLOSESOCKET(s) mock_cfg_closesocket((uintptr_t)(s))
#define AWM_CFG_IOCTLSOCKET(s, cmd, argp) mock_cfg_ioctlsocket((uintptr_t)(s), (long)(cmd), (unsigned long *)(argp))
#define AWM_CFG_SLEEP(ms) mock_cfg_sleep((unsigned long)(ms))
#define AWM_CFG_DUP2(oldfd, newfd) mock_cfg_dup2((int)(oldfd), (int)(newfd))
#define AWM_CFG_OPENPROCESS(acc, inh, pid) mock_cfg_openprocess((unsigned long)(acc), (int)(inh), (unsigned long)(pid))
#define AWM_CFG_TERMINATEPROCESS(h, code) mock_cfg_terminateprocess((void *)(h), (unsigned int)(code))
#define AWM_CFG_CLOSEHANDLE(h) mock_cfg_closehandle((void *)(h))
#define AWM_CFG_WAITFORSINGLEOBJECT(h, ms) mock_cfg_waitforsingleobject((void *)(h), (unsigned long)(ms))
#define AWM_CFG_GETEXITCODEPROCESS(h, code) mock_cfg_getexitcodeprocess((void *)(h), (unsigned long *)(code))
#define AWM_CFG_MALLOC(sz) mock_cfg_malloc((size_t)(sz))
#define AWM_CFG_REALLOC(ptr, sz) mock_cfg_realloc((void *)(ptr), (size_t)(sz))
#endif

#include "auto-win-msvc-configure.h"
#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&            \
    !defined(__WATCOMC__)
#include "linux-sys-statfs/include/mntent.h"
#include "posix-dirent/include/posix-dirent.h"
#include "posix-poll/include/posix-poll.h"
#include "posix-stat/include/posix-stat.h"
#include "posix-strings/include/posix-strings.h"
#endif
#include "greatest.h"
/* clang-format on */

#if defined(_MSC_VER) || defined(_WIN32)
extern int awm_vfork_push(void **globals_slot);
extern void *awm_vfork_jb(void);
extern int awm_vfork_parent_pid(void);
extern void awm_vfork_exit(int status);

static int g_fail_setvbuf_call = 0;
static int g_setvbuf_calls = 0;
static int g_fail_wsastartup = 0;
static int g_fail_socket_call = 0;
static int g_socket_calls = 0;
static int g_fail_bind = 0;
static int g_fail_getsockname = 0;
static int g_fail_listen = 0;
static int g_fail_connect = 0;
static int g_fail_accept = 0;
static int g_fail_dup2 = 0;
static int g_openproc_ok = 0;
static int g_termproc_ok = 1;
static int g_closehandle_ok = 1;
static unsigned long g_wait_result = 0;
static int g_getexitcode_ok = 1;
static unsigned long g_exitcode_val = 0;
static int g_fail_malloc = 0;
static int g_fail_realloc = 0;
static pthread_once_t *g_spin_once_target = NULL;
static int g_once_counter = 0;

static void reset_cfg_mocks(void) {
  g_fail_setvbuf_call = 0;
  g_setvbuf_calls = 0;
  g_fail_wsastartup = 0;
  g_fail_socket_call = 0;
  g_socket_calls = 0;
  g_fail_bind = 0;
  g_fail_getsockname = 0;
  g_fail_listen = 0;
  g_fail_connect = 0;
  g_fail_accept = 0;
  g_fail_dup2 = 0;
  g_openproc_ok = 0;
  g_termproc_ok = 1;
  g_closehandle_ok = 1;
  g_wait_result = 0;
  g_getexitcode_ok = 1;
  g_exitcode_val = 0;
  g_fail_malloc = 0;
  g_fail_realloc = 0;
  g_spin_once_target = NULL;
}

static int mock_cfg_setvbuf(void *stream, char *buf, int mode, size_t size) {
  g_setvbuf_calls++;
  if (g_fail_setvbuf_call > 0 && g_setvbuf_calls == g_fail_setvbuf_call) {
    return -1;
  }
  return setvbuf((FILE *)stream, buf, mode, size);
}

static int mock_cfg_wsastartup(unsigned short ver, void *data) {
  if (g_fail_wsastartup) {
    return -1;
  }
  return WSAStartup(ver, (LPWSADATA)data);
}

static uintptr_t mock_cfg_socket(int af, int type, int proto) {
  g_socket_calls++;
  if (g_fail_socket_call > 0 && g_socket_calls == g_fail_socket_call) {
    return (uintptr_t)INVALID_SOCKET;
  }
  return (uintptr_t)WSASocketW(af, type, proto, NULL, 0, 0);
}

static int mock_cfg_bind(uintptr_t s, const void *addr, int len) {
  if (g_fail_bind) {
    return SOCKET_ERROR;
  }
  return posix_bind((intptr_t)s, (const struct sockaddr *)addr, len);
}

static int mock_cfg_getsockname(uintptr_t s, void *addr, int *len) {
  if (g_fail_getsockname) {
    return SOCKET_ERROR;
  }
  return posix_getsockname((intptr_t)s, (struct sockaddr *)addr, len);
}

static int mock_cfg_listen(uintptr_t s, int backlog) {
  if (g_fail_listen) {
    return SOCKET_ERROR;
  }
  return posix_listen((intptr_t)s, backlog);
}

static int mock_cfg_connect(uintptr_t s, const void *addr, int len) {
  if (g_fail_connect) {
    return SOCKET_ERROR;
  }
  return posix_connect((intptr_t)s, (const struct sockaddr *)addr, len);
}

static uintptr_t mock_cfg_accept(uintptr_t s, void *addr, int *len) {
  if (g_fail_accept) {
    return (uintptr_t)INVALID_SOCKET;
  }
  return (uintptr_t)posix_accept((intptr_t)s, (struct sockaddr *)addr, len);
}

static int mock_cfg_closesocket(uintptr_t s) { return closesocket((SOCKET)s); }

static int mock_cfg_ioctlsocket(uintptr_t s, long cmd, unsigned long *argp) {
  return ioctlsocket((SOCKET)s, cmd, argp);
}

static void mock_cfg_sleep(unsigned long ms) {
  (void)ms;
  if (g_spin_once_target != NULL) {
    g_spin_once_target->p = (void *)2;
  }
}

static int mock_cfg_dup2(int oldfd, int newfd) {
  if (g_fail_dup2) {
    return -1;
  }
  return _dup2(oldfd, newfd);
}

static void *mock_cfg_openprocess(unsigned long access, int inherit,
                                  unsigned long pid) {
  (void)access;
  (void)inherit;
  (void)pid;
  if (!g_openproc_ok) {
    return NULL;
  }
  return (void *)(uintptr_t)0x1234U;
}

static int mock_cfg_terminateprocess(void *h, unsigned int code) {
  (void)h;
  (void)code;
  return g_termproc_ok;
}

static int mock_cfg_closehandle(void *h) {
  (void)h;
  return g_closehandle_ok;
}

static unsigned long mock_cfg_waitforsingleobject(void *h, unsigned long ms) {
  (void)h;
  (void)ms;
  return g_wait_result;
}

static int mock_cfg_getexitcodeprocess(void *h, unsigned long *code) {
  (void)h;
  if (!g_getexitcode_ok) {
    return 0;
  }
  *code = g_exitcode_val;
  return 1;
}

static void *mock_cfg_malloc(size_t sz) {
  if (g_fail_malloc) {
    return NULL;
  }
  return malloc(sz);
}

static void *mock_cfg_realloc(void *ptr, size_t sz) {
  if (g_fail_realloc) {
    return NULL;
  }
  return realloc(ptr, sz);
}

static void sample_once_init(void) { g_once_counter++; }

TEST test_cfg_wsastartup_and_pipe(void) {
  int pfd[2];
  char rbuf[16];
  struct iovec iov;
  struct msghdr msg;
  char msg_payload[6];

  /* 1. Failure paths before initialized becomes 1 */
  reset_cfg_mocks();
  g_fail_setvbuf_call = 1;
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED,
            auto_win_msvc_ensure_wsastartup());

  reset_cfg_mocks();
  g_fail_setvbuf_call = 2;
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED,
            auto_win_msvc_ensure_wsastartup());

  reset_cfg_mocks();
  g_fail_wsastartup = 1;
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED,
            auto_win_msvc_ensure_wsastartup());
  ASSERT_EQ(-1, auto_win_msvc_native_pipe(pfd));

  /* 2. Succeed once, then hit already-initialized branch */
  reset_cfg_mocks();
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, auto_win_msvc_ensure_wsastartup());
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, auto_win_msvc_ensure_wsastartup());

  /* 3. Every error path in auto_win_msvc_native_pipe */
  reset_cfg_mocks();
  g_fail_socket_call = 1;
  ASSERT_EQ(-1, auto_win_msvc_native_pipe(pfd));

  reset_cfg_mocks();
  g_fail_bind = 1;
  ASSERT_EQ(-1, auto_win_msvc_native_pipe(pfd));

  reset_cfg_mocks();
  g_fail_getsockname = 1;
  ASSERT_EQ(-1, auto_win_msvc_native_pipe(pfd));

  reset_cfg_mocks();
  g_fail_listen = 1;
  ASSERT_EQ(-1, auto_win_msvc_native_pipe(pfd));

  reset_cfg_mocks();
  g_fail_socket_call = 2;
  ASSERT_EQ(-1, auto_win_msvc_native_pipe(pfd));

  reset_cfg_mocks();
  g_fail_connect = 1;
  ASSERT_EQ(-1, auto_win_msvc_native_pipe(pfd));

  reset_cfg_mocks();
  g_fail_accept = 1;
  ASSERT_EQ(-1, auto_win_msvc_native_pipe(pfd));

  /* 4. Real native loopback pipe + fcntl + write + sendmsg + read + close */
  reset_cfg_mocks();
  ASSERT_EQ(0, auto_win_msvc_native_pipe(pfd));

  ASSERT_EQ(0, auto_win_msvc_fcntl(pfd[0], F_GETFD));
  ASSERT_EQ(0, auto_win_msvc_fcntl(pfd[0], F_SETFD, 1));
  ASSERT_EQ(0, auto_win_msvc_fcntl(pfd[0], F_GETFL));
  ASSERT_EQ(0, auto_win_msvc_fcntl(pfd[0], F_SETFL, O_NONBLOCK));
  ASSERT_EQ(0, auto_win_msvc_fcntl(pfd[0], F_SETFL, 0));
  ASSERT_EQ(-1, auto_win_msvc_fcntl(-1, F_SETFL, 0));
  ASSERT_EQ(0, auto_win_msvc_fcntl(pfd[0], 999));

  ASSERT_EQ(4, (int)auto_win_msvc_write(pfd[1], "ping", 4));
  memset(rbuf, 0, sizeof(rbuf));
  ASSERT_EQ(4, (int)auto_win_msvc_read(pfd[0], rbuf, 4));
  ASSERT_STR_EQ("ping", rbuf);

  memcpy(msg_payload, "world", 6);
  iov.iov_base = msg_payload;
  iov.iov_len = 5;
  memset(&msg, 0, sizeof(msg));
  msg.msg_iov = &iov;
  msg.msg_iovlen = 1;
  ASSERT_EQ(5, (int)auto_win_msvc_sendmsg(pfd[1], &msg, 0));
  memset(rbuf, 0, sizeof(rbuf));
  ASSERT_EQ(5, (int)auto_win_msvc_read(pfd[0], rbuf, 5));
  ASSERT_STR_EQ("world", rbuf);

  ASSERT_EQ(0, auto_win_msvc_close(pfd[0]));
  ASSERT_EQ(0, auto_win_msvc_close(pfd[1]));
  PASS();
}

TEST test_cfg_pthread_once_and_dup2(void) {
  pthread_once_t once_ctl = PTHREAD_ONCE_INIT;
  FILE *tmpf;
  int dup_fd;

  ASSERT_EQ(EINVAL, auto_win_msvc_pthread_once(NULL, sample_once_init));
  ASSERT_EQ(EINVAL, auto_win_msvc_pthread_once(&once_ctl, NULL));

  g_once_counter = 0;
  ASSERT_EQ(0, auto_win_msvc_pthread_once(&once_ctl, sample_once_init));
  ASSERT_EQ(1, g_once_counter);

  /* Already initialized (once_ctl.p == 2) */
  ASSERT_EQ(0, auto_win_msvc_pthread_once(&once_ctl, sample_once_init));
  ASSERT_EQ(1, g_once_counter);

  /* Contended spin path (once_ctl.p == 1 -> mock_cfg_sleep transitions to 2) */
  once_ctl.p = (void *)1;
  g_spin_once_target = &once_ctl;
  ASSERT_EQ(0, auto_win_msvc_pthread_once(&once_ctl, sample_once_init));
  g_spin_once_target = NULL;
  ASSERT_EQ(1, g_once_counter);

  /* auto_win_msvc_dup2 failure and success */
  reset_cfg_mocks();
  g_fail_dup2 = 1;
  ASSERT_EQ(-1, auto_win_msvc_dup2(0, 10));

  reset_cfg_mocks();
#if defined(_MSC_VER) && _MSC_VER >= 1400
  tmpf = NULL;
  if (tmpfile_s(&tmpf) != 0) {
    tmpf = NULL;
  }
#else
  tmpf = tmpfile();
#endif
  if (tmpf != NULL) {
    int orig_fd = _fileno(tmpf);
    dup_fd = _dup(orig_fd);
    if (dup_fd >= 0) {
      ASSERT_EQ(dup_fd, auto_win_msvc_dup2(orig_fd, dup_fd));
      _close(dup_fd);
    }
    fclose(tmpf);
  }
  PASS();
}

TEST test_cfg_kill_and_waitpid(void) {
  pid_t self_pid = (pid_t)GetCurrentProcessId();
  int status = 0;

  /* auto_win_msvc_kill branches */
  reset_cfg_mocks();
  ASSERT_EQ(0, auto_win_msvc_kill(self_pid, SIGHUP));
  ASSERT_EQ(0, auto_win_msvc_kill(self_pid, 0));
  ASSERT_EQ(0, auto_win_msvc_kill((pid_t)0, 9));
  ASSERT_EQ(0, auto_win_msvc_kill(self_pid + 99999, 9));
  ASSERT_EQ(0, auto_win_msvc_kill(self_pid, SIGUSR1));
  ASSERT_EQ(-1, auto_win_msvc_kill(self_pid, -999));

  /* External child PID termination (e.g. SIGUSR1 / SIGKILL) */
  reset_cfg_mocks();
  g_openproc_ok = 1;
  g_termproc_ok = 1;
  g_closehandle_ok = 1;
  ASSERT_EQ(0, auto_win_msvc_kill(self_pid + 99999, SIGUSR1));

  /* sig == 9 on self_pid: OpenProcess NULL */
  reset_cfg_mocks();
  g_openproc_ok = 0;
  ASSERT_EQ(0, auto_win_msvc_kill(self_pid, 9));

  /* TerminateProcess fails */
  reset_cfg_mocks();
  g_openproc_ok = 1;
  g_termproc_ok = 0;
  ASSERT_EQ(-1, auto_win_msvc_kill(self_pid, 9));

  /* CloseHandle fails */
  reset_cfg_mocks();
  g_openproc_ok = 1;
  g_termproc_ok = 1;
  g_closehandle_ok = 0;
  ASSERT_EQ(-1, auto_win_msvc_kill(self_pid, 9));

  /* Full TerminateProcess + CloseHandle mocked success */
  reset_cfg_mocks();
  g_openproc_ok = 1;
  g_termproc_ok = 1;
  g_closehandle_ok = 1;
  ASSERT_EQ(0, auto_win_msvc_kill(self_pid, 9));

  /* auto_win_msvc_waitpid: vfork reap > 0 path */
  if (awm_vfork_push(NULL) == 0) {
    pid_t cpid;
    int vrc = setjmp(*(jmp_buf *)awm_vfork_jb());
    if (vrc == 0) {
      awm_vfork_exit(7);
    }
    cpid = (pid_t)awm_vfork_parent_pid();
    status = 0;
    ASSERT_EQ(cpid, auto_win_msvc_waitpid(cpid, &status, 0));
    ASSERT_EQ((7 << 8), status);
  }

  /* pid <= 0 when nothing in vfork reap table */
  ASSERT_EQ((pid_t)-1, auto_win_msvc_waitpid(0, &status, 0));
  ASSERT_EQ(ECHILD, errno);

  /* OpenProcess NULL */
  reset_cfg_mocks();
  g_openproc_ok = 0;
  ASSERT_EQ((pid_t)-1, auto_win_msvc_waitpid(12345, &status, 0));
  ASSERT_EQ(ECHILD, errno);

  /* WaitForSingleObject == WAIT_FAILED */
  reset_cfg_mocks();
  g_openproc_ok = 1;
  g_wait_result = WAIT_FAILED;
  ASSERT_EQ((pid_t)-1, auto_win_msvc_waitpid(12345, &status, 0));

  /* GetExitCodeProcess fails */
  reset_cfg_mocks();
  g_openproc_ok = 1;
  g_wait_result = 0;
  g_getexitcode_ok = 0;
  ASSERT_EQ((pid_t)-1, auto_win_msvc_waitpid(12345, &status, 0));

  /* status == NULL + CloseHandle fails */
  reset_cfg_mocks();
  g_openproc_ok = 1;
  g_wait_result = 0;
  g_closehandle_ok = 0;
  ASSERT_EQ((pid_t)-1, auto_win_msvc_waitpid(12345, NULL, 0));

  /* status == NULL + CloseHandle succeeds */
  reset_cfg_mocks();
  g_openproc_ok = 1;
  g_wait_result = 0;
  g_closehandle_ok = 1;
  ASSERT_EQ((pid_t)12345, auto_win_msvc_waitpid(12345, NULL, 0));

  /* status != NULL + GetExitCodeProcess succeeds + CloseHandle succeeds */
  reset_cfg_mocks();
  g_openproc_ok = 1;
  g_wait_result = 0;
  g_getexitcode_ok = 1;
  g_exitcode_val = 42;
  g_closehandle_ok = 1;
  status = 0;
  ASSERT_EQ((pid_t)12345, auto_win_msvc_waitpid(12345, &status, 0));
  ASSERT_EQ((42 << 8), status);

  /* WNOHANG (options & 1) non-blocking poll path */
  reset_cfg_mocks();
  g_openproc_ok = 1;
  g_wait_result = WAIT_TIMEOUT;
  g_closehandle_ok = 1;
  ASSERT_EQ((pid_t)0, auto_win_msvc_waitpid(12345, &status, 1));
  reset_cfg_mocks();
  g_openproc_ok = 1;
  g_wait_result = WAIT_TIMEOUT;
  g_closehandle_ok = 0;
  ASSERT_EQ((pid_t)-1, auto_win_msvc_waitpid(12345, &status, 1));
  PASS();
}

TEST test_cfg_getsubopt_and_getline(void) {
  static char tok_ro[] = "ro";
  static char tok_rw[] = "rw";
  static char tok_rsize[] = "rsize";
  char *tokens[4];
  char buf[64];
  char *optp;
  char *valp = NULL;
  FILE *fp;
  char *line = NULL;
  size_t cap = 0;

  tokens[0] = tok_ro;
  tokens[1] = tok_rw;
  tokens[2] = tok_rsize;
  tokens[3] = NULL;

  /* NULL optionp and *optionp */
  ASSERT_EQ(-1, getsubopt(NULL, tokens, &valp));
  optp = NULL;
  ASSERT_EQ(-1, getsubopt(&optp, tokens, &valp));

  /* Comma, key=val,comma, key=val end, unknown bare, unknown=val */
  memcpy(buf, "ro,rsize=4096,unknown,bad=99,rw=1", 34);
  optp = buf;
  ASSERT_EQ(0, getsubopt(&optp, tokens, &valp));
  ASSERT(valp == NULL);

  ASSERT_EQ(2, getsubopt(&optp, tokens, &valp));
  ASSERT_STR_EQ("4096", valp);

  ASSERT_EQ(-1, getsubopt(&optp, tokens, &valp));
  ASSERT_STR_EQ("unknown", valp);

  ASSERT_EQ(-1, getsubopt(&optp, tokens, &valp));
  ASSERT_STR_EQ("99", valp);

  ASSERT_EQ(1, getsubopt(&optp, tokens, &valp));
  ASSERT_STR_EQ("1", valp);

  /* Single bare token ending at NUL */
  memcpy(buf, "ro", 3);
  optp = buf;
  ASSERT_EQ(0, getsubopt(&optp, tokens, &valp));

  /* getline invalid arguments */
#if defined(_MSC_VER) && _MSC_VER >= 1400
  fp = NULL;
  ASSERT_EQ(0, tmpfile_s(&fp));
#else
  fp = tmpfile();
#endif
  ASSERT(fp != NULL);
  ASSERT_EQ(-1, (int)getline(NULL, &cap, fp));
  ASSERT_EQ(-1, (int)getline(&line, NULL, fp));
  ASSERT_EQ(-1, (int)getline(&line, &cap, NULL));

  /* Empty stream EOF */
  reset_cfg_mocks();
  ASSERT_EQ(-1, (int)getline(&line, &cap, fp));
  free(line);
  line = NULL;
  cap = 0;

  /* Initial malloc OOM */
  g_fail_malloc = 1;
  ASSERT_EQ(-1, (int)getline(&line, &cap, fp));
  ASSERT_EQ(ENOMEM, errno);
  reset_cfg_mocks();

  /* Non-NULL line with *n == 0 triggers initial 128-byte allocation */
  {
    char short_line[7];
    char dummy;
    char *p = &dummy;
    size_t zero_cap = 0;
    memcpy(short_line, "short", 5);
    short_line[5] = (char)10;
    short_line[6] = '\0';
    fputs(short_line, fp);
    rewind(fp);
    ASSERT_EQ(6, (int)getline(&p, &zero_cap, fp));
    ASSERT_STR_EQ(short_line, p);
    free(p);
  }

  /* Small buffer forcing realloc success AND EOF without newline */
  fclose(fp);
#if defined(_MSC_VER) && _MSC_VER >= 1400
  fp = NULL;
  ASSERT_EQ(0, tmpfile_s(&fp));
#else
  fp = tmpfile();
#endif
  ASSERT(fp != NULL);
  fputs("0123456789abcdef", fp);
  rewind(fp);
  cap = 4;
  line = (char *)malloc(cap);
  ASSERT(line != NULL);
  ASSERT_EQ(16, (int)getline(&line, &cap, fp));
  ASSERT_STR_EQ("0123456789abcdef", line);
  ASSERT(cap > 16);

  /* Small buffer forcing realloc OOM */
  rewind(fp);
  free(line);
  cap = 4;
  line = (char *)malloc(cap);
  ASSERT(line != NULL);
  g_fail_realloc = 1;
  ASSERT_EQ(-1, (int)getline(&line, &cap, fp));
  ASSERT_EQ(ENOMEM, errno);
  reset_cfg_mocks();
  free(line);
  fclose(fp);
  PASS();
}
#endif /* _MSC_VER || _WIN32 */

TEST test_cfg_strrchr_slash(void) {
  char p1[6];
  char p2[6];
  char p3[4];
  char p4[4];
  const char *p5 = "abc";
  char exp_bs[3];

  /* Build paths using (char)92 for backslash */
  p1[0] = 'a';
  p1[1] = '/';
  p1[2] = 'b';
  p1[3] = (char)92;
  p1[4] = 'c';
  p1[5] = '\0';

  p2[0] = 'a';
  p2[1] = (char)92;
  p2[2] = 'b';
  p2[3] = '/';
  p2[4] = 'c';
  p2[5] = '\0';

  p3[0] = 'a';
  p3[1] = '/';
  p3[2] = 'b';
  p3[3] = '\0';

  p4[0] = 'a';
  p4[1] = (char)92;
  p4[2] = 'b';
  p4[3] = '\0';

  exp_bs[0] = (char)92;
  exp_bs[1] = 'c';
  exp_bs[2] = '\0';
  ASSERT_STR_EQ(exp_bs, auto_win_msvc_strrchr_slash(p1));
  ASSERT_STR_EQ("/c", auto_win_msvc_strrchr_slash(p2));
  ASSERT_STR_EQ("/b", auto_win_msvc_strrchr_slash(p3));
  exp_bs[1] = 'b';
  ASSERT_STR_EQ(exp_bs, auto_win_msvc_strrchr_slash(p4));
  ASSERT(auto_win_msvc_strrchr_slash(p5) == NULL);
  PASS();
}

TEST test_cfg_dos_color_and_getenv(void) {
  int disable = -1;
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT,
            auto_win_msvc_dos_should_disable_color(NULL, NULL, NULL, NULL));
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
            auto_win_msvc_dos_should_disable_color(NULL, NULL, NULL, &disable));
  ASSERT_EQ(1, disable);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
            auto_win_msvc_dos_should_disable_color("1", NULL, NULL, &disable));
  ASSERT_EQ(0, disable);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
            auto_win_msvc_dos_should_disable_color("", NULL, NULL, &disable));
  ASSERT_EQ(0, disable);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
            auto_win_msvc_dos_should_disable_color(NULL, "1", NULL, &disable));
  ASSERT_EQ(0, disable);
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, auto_win_msvc_dos_should_disable_color(
                                       NULL, NULL, "ansi", &disable));
  ASSERT_EQ(0, disable);
#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
  ASSERT_EQ(3, O_ACCMODE);
#else
  ASSERT_EQ((O_RDONLY | O_WRONLY | O_RDWR),
            (O_ACCMODE & (O_RDONLY | O_WRONLY | O_RDWR)));
#endif
  ASSERT_EQ(0, (O_NOATIME & O_ACCMODE));
#if defined(_MSC_VER) || defined(__WATCOMC__)
  ASSERT_EQ(1234, __ORDER_LITTLE_ENDIAN__);
  ASSERT_EQ(4321, __ORDER_BIG_ENDIAN__);
  ASSERT_EQ(__ORDER_LITTLE_ENDIAN__, __BYTE_ORDER__);
  ASSERT_EQ(1234, __LITTLE_ENDIAN);
  ASSERT_EQ(4321, __BIG_ENDIAN);
  ASSERT_EQ(__LITTLE_ENDIAN, __BYTE_ORDER);
  ASSERT_EQ(1234, LITTLE_ENDIAN);
  ASSERT_EQ(4321, BIG_ENDIAN);
  ASSERT_EQ(3412, PDP_ENDIAN);
  ASSERT_EQ(LITTLE_ENDIAN, BYTE_ORDER);
#endif
  ASSERT_EQ(7, (int)(__builtin_expect)(7, 1));
  __cdd_unused_param(NULL);
#if defined(_MSC_VER) || defined(_WIN32)
  ASSERT_EQ(1, FD_CLOEXEC);
  ASSERT_EQ(0, SI_USER);
  ASSERT(AF_LOCAL > 0);
  ASSERT_EQ(AF_LOCAL, PF_LOCAL);
  ASSERT(ESOCKTNOSUPPORT > 0);
  ASSERT(EPFNOSUPPORT > 0);
  ASSERT(M_PI > 3.14 && M_PI < 3.15);
#endif
#if defined(_MSC_VER) && !defined(__clang__)
  {
    int prefetch_target = 42;
    char bbuf[4] = {'a', 'b', 'c', '\0'};
    char bdst[4] = {'\0', '\0', '\0', '\0'};
    bcopy(bbuf, bdst, 3);
    ASSERT_EQ(0, bcmp(bbuf, bdst, 3));
    bzero(bdst, sizeof(bdst));
    ASSERT_EQ('\0', bdst[0]);
    ASSERT_EQ(0, strcasecmp("AbC", "abc"));
    ASSERT_EQ(0, strncasecmp("AbCd", "abce", 3));
    __builtin_prefetch(&prefetch_target);
    __builtin_prefetch(&prefetch_target, 0, 3);
    __builtin_cpu_init();
    ASSERT_EQ(0, __builtin_cpu_supports("avx2"));
    ASSERT_EQ(32, __builtin_clz(0U));
    ASSERT_EQ(31, __builtin_clz(1U));
    ASSERT_EQ(0, __builtin_clz(0x80000000U));
    ASSERT_EQ(32, __builtin_clzl(0UL));
    ASSERT_EQ(31, __builtin_clzl(1UL));
    ASSERT_EQ(64, __builtin_clzll((unsigned __int64)0));
    ASSERT_EQ(63, __builtin_clzll((unsigned __int64)1));
    ASSERT_EQ(0, __builtin_clzll(((unsigned __int64)1) << 63));
    ASSERT_EQ(32, __builtin_ctz(0U));
    ASSERT_EQ(0, __builtin_ctz(1U));
    ASSERT_EQ(4, __builtin_ctz(16U));
    ASSERT_EQ(32, __builtin_ctzl(0UL));
    ASSERT_EQ(3, __builtin_ctzl(8UL));
    ASSERT_EQ(64, __builtin_ctzll((unsigned __int64)0));
    ASSERT_EQ(0, __builtin_ctzll((unsigned __int64)1));
    ASSERT_EQ(40, __builtin_ctzll(((unsigned __int64)1) << 40));
    ASSERT_EQ(0, __builtin_popcount(0U));
    ASSERT_EQ(4, __builtin_popcount(0xF0U));
    ASSERT_EQ(32, __builtin_popcount(0xFFFFFFFFU));
    ASSERT_EQ(4, __builtin_popcountl(0x0FUL));
    ASSERT_EQ(8, __builtin_popcountll((unsigned __int64)0xFF00000000ui64));
    ASSERT_EQ(0x3412U,
              (unsigned int)__builtin_bswap16((unsigned short)0x1234U));
    ASSERT_EQ(0x78563412U, __builtin_bswap32(0x12345678U));
    ASSERT_EQ((unsigned __int64)0xEFCDAB8967452301ui64,
              __builtin_bswap64((unsigned __int64)0x0123456789ABCDEFui64));
  }
#endif
#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
  if (1) {
    locale_t loc = newlocale(LC_CTYPE_MASK | LC_ALL_MASK, "C", (locale_t)0);
    locale_t dup_loc;
    ASSERT(loc != (locale_t)0);
    ASSERT(newlocale(LC_ALL_MASK, "C", loc) == loc);
    dup_loc = duplocale(loc);
    ASSERT(dup_loc == loc);
    ASSERT(duplocale((locale_t)0) != (locale_t)0);
    ASSERT(uselocale(loc) == loc);
    ASSERT(uselocale((locale_t)0) != (locale_t)0);
    ASSERT(isalpha_l('A', loc) != 0);
    ASSERT_EQ(42L, strtol_l("42", NULL, 10, loc));
    freelocale(dup_loc);
    freelocale(loc);
  }
#endif
#if (defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&        \
    !defined(_WIN32)
  ASSERT(getenv(NULL) == NULL);
  ASSERT(getenv("AWM_NONEXISTENT_VAR_999") == NULL);
  if ((getenv)("NO_COLOR") == NULL && (getenv)("ANSICON") == NULL &&
      (getenv)("TERM") == NULL) {
    ASSERT_STR_EQ("1", getenv("NO_COLOR"));
  }
#endif
  PASS();
}

#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&            \
    !defined(__WATCOMC__)
TEST test_cfg_mega_library_unix_paths(void) {
  FILE *mf;
  struct mntent *ent;
  DIR *dp;
  DIR *dp2;
  struct timespec ts;
  struct stat st;

  mf = setmntent("/etc/mtab", "r");
  if (mf == NULL) {
    FILE *tmp_mtab = fopen("awm_tmp_mtab.txt", "wb");
    if (tmp_mtab != NULL) {
      fputs("/dev/root / tmpfs rw 0 0\n", tmp_mtab);
      fclose(tmp_mtab);
      mf = setmntent("awm_tmp_mtab.txt", "r");
    }
  }
  ASSERT(mf != NULL);
  ent = getmntent(mf);
  ASSERT(ent != NULL);
  while ((ent = getmntent(mf)) != NULL) {
  }
  ASSERT(ent == NULL);
  ASSERT_EQ(1, endmntent(mf));
  remove("awm_tmp_mtab.txt");

  dp = posix_opendir("/proc");
  ASSERT(dp != NULL);
  ASSERT(posix_readdir(dp) != NULL);
  while (posix_readdir(dp) != NULL) {
  }
  dp2 = posix_opendir(".");
  ASSERT(dp2 != NULL);
  ASSERT(posix_readdir(dp2) != NULL);
  ASSERT_EQ(0, posix_closedir(dp2));
  ASSERT_EQ(0, posix_closedir(dp));

  ts.tv_sec = 0;
  ts.tv_nsec = 0;
  ASSERT_EQ(0, posix_ppoll(NULL, 0UL, &ts, NULL));

  ASSERT_EQ(0, posix_stat("/proc/1", &st));
  ASSERT(S_ISDIR(st.st_mode));
  ASSERT_EQ(0, posix_stat("/proc/1/status", &st));
  ASSERT(S_ISREG(st.st_mode));
  ASSERT_EQ(0, posix_stat(".", &st));

  ASSERT_STR_EQ("Terminated", posix_strsignal(15));
  ASSERT_STR_EQ("Segmentation fault", posix_strsignal(11));
  PASS();
}
#endif

static int g_mock_optind = 1;
static char *g_mock_optarg = NULL;
static int g_mock_ret = -1;
static int g_mock_next_optind = 1;

static int mock_getopt_fn(int argc, char *const *argv, const char *optstring) {
  (void)argc;
  (void)argv;
  (void)optstring;
  g_mock_optind = g_mock_next_optind;
  return g_mock_ret;
}

TEST test_cfg_getopt_return_in_order(void) {
  int after_dd = 1;
  char arg0[] = "unzip";
  char arg1[] = "-l";
  char arg2[] = "--";
  char arg3[] = "-dash.zip";
  char arg4[] = "extra.txt";
  char *argv_ok[6];
  char *argv_null_tail[5];
  char *argv_null_prev[4];
  char *argv_not_dd[4];

  argv_ok[0] = arg0;
  argv_ok[1] = arg1;
  argv_ok[2] = arg2;
  argv_ok[3] = arg3;
  argv_ok[4] = arg4;
  argv_ok[5] = NULL;

  /* optind <= 1 resets after_dd, normal option return c != -1 */
  {
    int opt_out = 0;
    ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT,
              auto_win_msvc_getopt_return_in_order(
                  5, argv_ok, "-d:l", mock_getopt_fn, &g_mock_optind,
                  &g_mock_optarg, &after_dd, NULL));
    g_mock_optind = 1;
    g_mock_optarg = NULL;
    g_mock_ret = 'l';
    g_mock_next_optind = 2;
    ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
              auto_win_msvc_getopt_return_in_order(
                  5, argv_ok, "-d:l", mock_getopt_fn, &g_mock_optind,
                  &g_mock_optarg, &after_dd, &opt_out));
    ASSERT_EQ('l', opt_out);
    ASSERT_EQ(0, after_dd);

    /* Hits "--" at index 2 with trailing operands -> yields 1 & sets after_dd
     */
    g_mock_ret = -1;
    g_mock_next_optind = 3;
    ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
              auto_win_msvc_getopt_return_in_order(
                  5, argv_ok, "-d:l", mock_getopt_fn, &g_mock_optind,
                  &g_mock_optarg, &after_dd, &opt_out));
    ASSERT_EQ(1, opt_out);
    ASSERT_EQ(1, after_dd);
    ASSERT_EQ(4, g_mock_optind);
    ASSERT_STR_EQ("-dash.zip", g_mock_optarg);

    /* Subsequent call in after_dd mode yields next non-NULL positional arg */
    ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
              auto_win_msvc_getopt_return_in_order(
                  5, argv_ok, "-d:l", mock_getopt_fn, &g_mock_optind,
                  &g_mock_optarg, &after_dd, &opt_out));
    ASSERT_EQ(1, opt_out);
    ASSERT_EQ(1, after_dd);
    ASSERT_EQ(5, g_mock_optind);
    ASSERT_STR_EQ("extra.txt", g_mock_optarg);

    /* Exhausted argc in after_dd mode resets after_dd and returns -1 */
    ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
              auto_win_msvc_getopt_return_in_order(
                  5, argv_ok, "-d:l", mock_getopt_fn, &g_mock_optind,
                  &g_mock_optarg, &after_dd, &opt_out));
    ASSERT_EQ(-1, opt_out);
    ASSERT_EQ(0, after_dd);

    /* NULL argv slot inside argc while in after_dd mode returns -1 */
    argv_null_tail[0] = arg0;
    argv_null_tail[1] = arg2;
    argv_null_tail[2] = arg3;
    argv_null_tail[3] = NULL;
    argv_null_tail[4] = arg4;
    after_dd = 1;
    g_mock_optind = 3;
    ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
              auto_win_msvc_getopt_return_in_order(
                  4, argv_null_tail, "-d:l", mock_getopt_fn, &g_mock_optind,
                  &g_mock_optarg, &after_dd, &opt_out));
    ASSERT_EQ(-1, opt_out);
    ASSERT_EQ(0, after_dd);

    /* Non-RETURN_IN_ORDER or NULL optstring or boundary guard branches */
    g_mock_optind = 2;
    g_mock_ret = -1;
    g_mock_next_optind = 3;
    ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
              auto_win_msvc_getopt_return_in_order(
                  5, argv_ok, NULL, mock_getopt_fn, &g_mock_optind,
                  &g_mock_optarg, &after_dd, &opt_out));
    ASSERT_EQ(-1, opt_out);
    g_mock_optind = 2;
    ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
              auto_win_msvc_getopt_return_in_order(
                  5, argv_ok, "d:l", mock_getopt_fn, &g_mock_optind,
                  &g_mock_optarg, &after_dd, &opt_out));
    ASSERT_EQ(-1, opt_out);

    /* optind < 2 when c == -1 */
    g_mock_optind = 1;
    g_mock_next_optind = 1;
    ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
              auto_win_msvc_getopt_return_in_order(
                  1, argv_ok, "-d:l", mock_getopt_fn, &g_mock_optind,
                  &g_mock_optarg, &after_dd, &opt_out));
    ASSERT_EQ(-1, opt_out);

    /* optind >= argc when "--" has no trailing arguments */
    g_mock_optind = 2;
    g_mock_next_optind = 3;
    ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
              auto_win_msvc_getopt_return_in_order(
                  3, argv_ok, "-d:l", mock_getopt_fn, &g_mock_optind,
                  &g_mock_optarg, &after_dd, &opt_out));
    ASSERT_EQ(-1, opt_out);

    /* argv[optind - 1] == NULL */
    argv_null_prev[0] = arg0;
    argv_null_prev[1] = NULL;
    argv_null_prev[2] = arg3;
    argv_null_prev[3] = NULL;
    g_mock_optind = 2;
    g_mock_next_optind = 2;
    ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
              auto_win_msvc_getopt_return_in_order(
                  3, argv_null_prev, "-d:l", mock_getopt_fn, &g_mock_optind,
                  &g_mock_optarg, &after_dd, &opt_out));
    ASSERT_EQ(-1, opt_out);

    /* argv[optind - 1] != "--" */
    argv_not_dd[0] = arg0;
    argv_not_dd[1] = arg1;
    argv_not_dd[2] = arg3;
    argv_not_dd[3] = NULL;
    g_mock_optind = 2;
    g_mock_next_optind = 2;
    ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS,
              auto_win_msvc_getopt_return_in_order(
                  3, argv_not_dd, "-d:l", mock_getopt_fn, &g_mock_optind,
                  &g_mock_optarg, &after_dd, &opt_out));
    ASSERT_EQ(-1, opt_out);
  }

  PASS();
}

extern void **awm_bb_vi_buf_slot(void);

TEST test_cfg_bb_win_basename(void) {
  void **vi_slot = awm_bb_vi_buf_slot();
  ASSERT(vi_slot != NULL);
  ASSERT(*vi_slot == NULL);
  *vi_slot = (void *)vi_slot;
  ASSERT(*awm_bb_vi_buf_slot() == (void *)vi_slot);
  *vi_slot = NULL;

  /* NULL and empty string */
  ASSERT(auto_win_msvc_bb_win_basename(NULL) == NULL);
  ASSERT_STR_EQ("", auto_win_msvc_bb_win_basename(""));

  /* Forward slashes, backslashes, and mixed uppercase/lowercase/non-alpha .EXE
   */
  ASSERT_STR_EQ("busybox",
                auto_win_msvc_bb_win_basename("C:\\Tools/bin\\BusyBox.EXE"));
  ASSERT_STR_EQ("bb-1", auto_win_msvc_bb_win_basename("BB-1.exe"));
  ASSERT_STR_EQ("z{", auto_win_msvc_bb_win_basename("Z{.ExE"));

  /* Bare drive-letter prefixes (uppercase, lowercase, non-alpha, non-colon) */
  ASSERT_STR_EQ("ash", auto_win_msvc_bb_win_basename("C:ASH.EXE"));
  ASSERT_STR_EQ("ash", auto_win_msvc_bb_win_basename("c:ash"));
  ASSERT_STR_EQ("1:ash", auto_win_msvc_bb_win_basename("1:ash"));
  ASSERT_STR_EQ("[:ash", auto_win_msvc_bb_win_basename("[:ash"));
  ASSERT_STR_EQ("{:ash", auto_win_msvc_bb_win_basename("{:ash"));
  ASSERT_STR_EQ("ash", auto_win_msvc_bb_win_basename("ash"));

  /* Suffix boundary and non-.exe branches */
  ASSERT_STR_EQ(".exe", auto_win_msvc_bb_win_basename(".exe"));
  ASSERT_STR_EQ(
      "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa.exe",
      auto_win_msvc_bb_win_basename("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                                    "aaaaaaaaaaaaaaaaaaaaaa.exe"));
  ASSERT_STR_EQ("busybox", auto_win_msvc_bb_win_basename("busybox"));
  ASSERT_STR_EQ("foo.bat", auto_win_msvc_bb_win_basename("foo.bat"));
  ASSERT_STR_EQ("foo.elf", auto_win_msvc_bb_win_basename("foo.elf"));
  ASSERT_STR_EQ("foo.ext", auto_win_msvc_bb_win_basename("foo.ext"));

  PASS();
}

SUITE(suite_auto_win_msvc_configure) {
#if defined(_MSC_VER) || defined(_WIN32)
  RUN_TEST(test_cfg_wsastartup_and_pipe);
  RUN_TEST(test_cfg_pthread_once_and_dup2);
  RUN_TEST(test_cfg_kill_and_waitpid);
  RUN_TEST(test_cfg_getsubopt_and_getline);
#endif
#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&            \
    !defined(__WATCOMC__)
  RUN_TEST(test_cfg_mega_library_unix_paths);
#endif
  RUN_TEST(test_cfg_strrchr_slash);
  RUN_TEST(test_cfg_dos_color_and_getenv);
  RUN_TEST(test_cfg_getopt_return_in_order);
  RUN_TEST(test_cfg_bb_win_basename);
}

GREATEST_MAIN_DEFS();

int main(int argc, char **argv) {
  GREATEST_MAIN_BEGIN();
  RUN_SUITE(suite_auto_win_msvc_configure);
  GREATEST_MAIN_END();
}
