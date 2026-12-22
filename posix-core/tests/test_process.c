#ifdef _MSC_VER
#endif /* _MSC_VER */
/* clang-format off */
#include "posix-core.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#if defined(_MSC_VER) || defined(_WIN32)
#include <process.h>
#else
#include <unistd.h>
#endif
#include "greatest.h"
/* clang-format on */

TEST test_core_getpid(void) {
  pid_t pid = getpid();
  (void)pid;

  PASS();
}

TEST test_fexecve(void) {
  static char s_env0[] = "PATH=/bin";
  static char s_arg0[] = "test";
  char *argv[2];
  char *envp[2];
  char *const *null_argv = NULL;
  char *const *null_envp = NULL;
  envp[0] = s_env0;
  envp[1] = NULL;
  argv[0] = s_arg0;
  argv[1] = NULL;

  /* Hit the error branch */
#if !defined(__linux__) && !defined(__CYGWIN__)
  fexecve(-1, null_argv, null_envp);
  fexecve(0, null_argv, envp);
  fexecve(0, argv, null_envp);
#else
  (void)null_argv;
  (void)null_envp;
  fexecve(-1, argv, envp);
#endif

#if defined(_WIN32) || defined(_MSC_VER)
  /* Windows implementation testing */
#else
  /* Hit the ENOSYS branch on macOS */
  fexecve(-1, argv, envp);
#endif

  PASS();
}

TEST test_fork(void) {
#if defined(_WIN32)
  int pid = fork();
  if (pid == 0) {
    _exit(0);
  } else if (pid > 0) {
    int status = 0;
    waitpid(pid, &status, 0);
  }
  PASS();
#else
  pid_t pid = fork();
  if (pid == 0) {
    _exit(0);
  } else if (pid > 0) {
    int status = 0;
    waitpid(pid, &status, 0);
  }
  PASS();
#endif
}

TEST test_getppid(void) {
  pid_t ppid = getppid();
  (void)ppid;

  PASS();
}

TEST test_vfork(void) {
#if defined(_WIN32)
  pid_t pid = vfork();
  if (pid == 0) {
    _exit(0);
  } else if (pid > 0) {
    int status = 0;
    waitpid(pid, &status, 0);
  }
  PASS();
#else
  pid_t pid = fork();
  if (pid == 0) {
    _exit(0);
  } else if (pid > 0) {
    int status = 0;
    waitpid(pid, &status, 0);
  }
  PASS();
#endif
}

TEST test_msvc_popen_pclose_symbols(void) {
#if defined(_MSC_VER)
  FILE *fp = (popen)("echo awm_popen_ok", "r");
  if (fp != NULL) {
    char buf[64];
    buf[0] = '\0';
    (void)fgets(buf, (int)sizeof(buf), fp);
    (void)(pclose)(fp);
  }
#endif
  PASS();
}

SUITE(suite_posix_core_process) {
  RUN_TEST(test_core_getpid);
  RUN_TEST(test_fexecve);
  RUN_TEST(test_fork);
  RUN_TEST(test_getppid);
  RUN_TEST(test_vfork);
  RUN_TEST(test_msvc_popen_pclose_symbols);
}
