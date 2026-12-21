/**
 * @file test_core_coverage.c
 * @brief Comprehensive unit and branch coverage tests for posix-core.c.
 */

/* clang-format off */
#include "posix-core.h"
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(_WIN32) && !defined(__CYGWIN__)
#include <direct.h>
#include <io.h>
#else
#include <unistd.h>
#endif
#include "greatest.h"
/* clang-format on */

/* --- Cross-platform common hook mocks --- */

#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&            \
    !defined(__WATCOMC__)
static void test_copy_str(char *dst, size_t cap, const char *src) {
#if defined(_MSC_VER)
  strcpy_s(dst, cap, src);
#else
  (void)cap;
  strcpy(dst, src);
#endif
}
#endif

static int g_cmn_malloc_fail_at = -1;
static int g_cmn_malloc_calls = 0;
static int g_cmn_open_scratch_fail = 0;
static int g_cmn_fopen_fail = 0;
static int g_cmn_fopen_fail_at = -1;
static int g_cmn_fopen_calls = 0;
static int g_cmn_system_rc = 0;
static int g_cmn_system_calls = 0;
static int g_cmn_use_system_mock = 0;
#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&            \
    !defined(__WATCOMC__)
static int g_cmn_mkstemp_fail = 0;
#endif
static struct posix_core_common_hooks g_cmn_def;

static void *mock_cmn_malloc(size_t sz) {
  int idx = g_cmn_malloc_calls++;
  if (g_cmn_malloc_fail_at >= 0 && idx == g_cmn_malloc_fail_at) {
    return NULL;
  }
  return g_cmn_def.malloc_fn(sz);
}

static void mock_cmn_free(void *ptr) { g_cmn_def.free_fn(ptr); }

static int mock_cmn_open_scratch(const char *path) {
  if (g_cmn_open_scratch_fail) {
    errno = EACCES;
    return -1;
  }
  return g_cmn_def.open_scratch_fn(path);
}

static FILE *mock_cmn_fopen(const char *path, const char *mode) {
  int idx = g_cmn_fopen_calls++;
  if (g_cmn_fopen_fail ||
      (g_cmn_fopen_fail_at >= 0 && idx == g_cmn_fopen_fail_at)) {
    errno = EACCES;
    return NULL;
  }
  return g_cmn_def.fopen_fn(path, mode);
}

static int mock_cmn_system(const char *cmd) {
  g_cmn_system_calls++;
  if (g_cmn_use_system_mock) {
    (void)cmd;
    return g_cmn_system_rc;
  }
  return g_cmn_def.system_fn(cmd);
}

#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&            \
    !defined(__WATCOMC__)
static int mock_cmn_mkstemp(char *tmpl) {
  if (g_cmn_mkstemp_fail) {
    errno = EEXIST;
    return -1;
  }
  return g_cmn_def.mkstemp_fn(tmpl);
}
#endif

static void reset_common_mocks(void) {
  g_cmn_malloc_fail_at = -1;
  g_cmn_malloc_calls = 0;
  g_cmn_open_scratch_fail = 0;
  g_cmn_fopen_fail = 0;
  g_cmn_fopen_fail_at = -1;
  g_cmn_fopen_calls = 0;
  g_cmn_system_rc = 0;
  g_cmn_system_calls = 0;
  g_cmn_use_system_mock = 0;
#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&            \
    !defined(__WATCOMC__)
  g_cmn_mkstemp_fail = 0;
#endif
  posix_core_set_common_hooks(NULL);
}

TEST test_core_common_hooks_and_scratch(void) {
  struct posix_core_common_hooks h;
  char buf[64];
  FILE *fp;
  FILE *slots[8];
  int i = 0;

  posix_core_get_default_common_hooks(NULL);
  posix_core_get_default_common_hooks(&g_cmn_def);
  h = g_cmn_def;
  h.malloc_fn = mock_cmn_malloc;
  h.free_fn = mock_cmn_free;
  h.open_scratch_fn = mock_cmn_open_scratch;
  h.fopen_fn = mock_cmn_fopen;
  h.system_fn = mock_cmn_system;
#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&            \
    !defined(__WATCOMC__)
  h.mkstemp_fn = mock_cmn_mkstemp;
#endif

  /* Cover default_common_open_scratch failure path */
  ASSERT_EQ(-1, g_cmn_def.open_scratch_fn(
                    "/nonexistent_dir_awm_cov_999/scratch.tmp"));

  /* Cover awm_dos_mkstemp_format_83 all branches */
  ASSERT_EQ(-1, awm_dos_mkstemp_format_83(NULL, sizeof(buf), "aXXXXXX", 0));
  ASSERT_EQ(-1, awm_dos_mkstemp_format_83(buf, sizeof(buf), NULL, 0));
  ASSERT_EQ(-1, awm_dos_mkstemp_format_83(buf, sizeof(buf), "short", 0));
  ASSERT_EQ(-1, awm_dos_mkstemp_format_83(buf, 7, "aXXXXXX", 0));
  ASSERT_EQ(-1, awm_dos_mkstemp_format_83(buf, sizeof(buf), "abcdefg", 0));

  /* Leading ./ and .\ with and without inner slashes */
  ASSERT_EQ(0, awm_dos_mkstemp_format_83(buf, sizeof(buf), "./XXXXXX", 1));
  ASSERT_EQ(0, awm_dos_mkstemp_format_83(buf, sizeof(buf), ".\\XXXXXX", 2));
  ASSERT_EQ(0, awm_dos_mkstemp_format_83(buf, sizeof(buf), ".aXXXXXX", 2));
  ASSERT_EQ(0, awm_dos_mkstemp_format_83(buf, sizeof(buf), "./sub/aXXXXXX", 3));
  ASSERT_EQ(0,
            awm_dos_mkstemp_format_83(buf, sizeof(buf), "./sub\\aXXXXXX", 4));
  ASSERT_EQ(0,
            awm_dos_mkstemp_format_83(buf, sizeof(buf), ".\\sub/aXXXXXX", 5));
  ASSERT_EQ(0,
            awm_dos_mkstemp_format_83(buf, sizeof(buf), ".\\sub\\aXXXXXX", 6));

  /* s1 vs s2 ordering: s2 only, s1 > s2, s2 > s1, neither */
  ASSERT_EQ(0, awm_dos_mkstemp_format_83(buf, sizeof(buf), "dir\\aXXXXXX", 7));
  ASSERT_EQ(0,
            awm_dos_mkstemp_format_83(buf, sizeof(buf), "d1\\d2/aXXXXXX", 8));
  ASSERT_EQ(0,
            awm_dos_mkstemp_format_83(buf, sizeof(buf), "d1/d2\\aXXXXXX", 9));
  ASSERT_EQ(0, awm_dos_mkstemp_format_83(buf, sizeof(buf), "XXXXXX", 10));

  /* prefix_len == 1 character classes: a-z, A-Z, 0-9, _, other (below/above) */
  ASSERT_EQ(0, awm_dos_mkstemp_format_83(buf, sizeof(buf), "aXXXXXX", 11));
  ASSERT_EQ(0, awm_dos_mkstemp_format_83(buf, sizeof(buf), "ZXXXXXX", 12));
  ASSERT_EQ(0, awm_dos_mkstemp_format_83(buf, sizeof(buf), "5XXXXXX", 13));
  ASSERT_EQ(0, awm_dos_mkstemp_format_83(buf, sizeof(buf), "_XXXXXX", 14));
  ASSERT_EQ(0, awm_dos_mkstemp_format_83(buf, sizeof(buf), "-XXXXXX", 15));
  ASSERT_EQ(0, awm_dos_mkstemp_format_83(buf, sizeof(buf), "{XXXXXX", 16));

  /* prefix_len == 2 and prefix_len > 3 with all char classes */
  ASSERT_EQ(0, awm_dos_mkstemp_format_83(buf, sizeof(buf), "aZXXXXXX", 17));
  ASSERT_EQ(0, awm_dos_mkstemp_format_83(buf, sizeof(buf), "5_-{XXXXXX", 18));
  ASSERT_EQ(0, awm_dos_mkstemp_format_83(buf, sizeof(buf), "-{5aXXXXXX", 19));

  /* Cover awm_popen_scratch and awm_pclose_scratch */
  posix_core_set_common_hooks(&h);
  g_cmn_use_system_mock = 1;
  g_cmn_system_rc = 0;

  /* Invalid arguments to awm_popen_scratch */
  ASSERT(awm_popen_scratch(NULL, "r") == NULL);
  ASSERT(awm_popen_scratch("cmd", NULL) == NULL);
  ASSERT(awm_popen_scratch("cmd", "x") == NULL);
  ASSERT(awm_popen_scratch("cmd", "rx") == NULL);
  ASSERT(awm_popen_scratch("cmd", "rbb") == NULL);
  ASSERT(awm_popen_scratch("cmd", "rtt") == NULL);
  ASSERT_EQ(-1, awm_pclose_scratch(NULL));

  /* open_scratch failure */
  g_cmn_open_scratch_fail = 1;
  ASSERT(awm_popen_scratch("cmd", "r") == NULL);
  g_cmn_open_scratch_fail = 0;

  /* Read mode: malloc fail, fopen fail, rb, rt, r */
  g_cmn_malloc_fail_at = 0;
  g_cmn_malloc_calls = 0;
  ASSERT(awm_popen_scratch("cmd", "r") == NULL);
  g_cmn_malloc_fail_at = -1;

  g_cmn_fopen_fail = 1;
  ASSERT(awm_popen_scratch("cmd", "rb") == NULL);
  g_cmn_fopen_fail = 0;

  fp = awm_popen_scratch("cmd", "rb");
  ASSERT(fp != NULL);
  ASSERT_EQ(0, awm_pclose_scratch(fp));

  fp = awm_popen_scratch("cmd", "rt");
  ASSERT(fp != NULL);
  ASSERT_EQ(0, awm_pclose_scratch(fp));

  /* Write mode: fopen fail, malloc fail, wb, wt, pclose malloc fail */
  g_cmn_fopen_fail = 1;
  ASSERT(awm_popen_scratch("cmd", "wb") == NULL);
  g_cmn_fopen_fail = 0;

  g_cmn_malloc_fail_at = 0;
  g_cmn_malloc_calls = 0;
  ASSERT(awm_popen_scratch("cmd", "w") == NULL);
  g_cmn_malloc_fail_at = -1;

  fp = awm_popen_scratch("cmd", "wb");
  ASSERT(fp != NULL);
  ASSERT_EQ(0, awm_pclose_scratch(fp));

  fp = awm_popen_scratch("cmd", "wt");
  ASSERT(fp != NULL);
  g_cmn_malloc_fail_at = 0;
  g_cmn_malloc_calls = 0;
  ASSERT_EQ(-1, awm_pclose_scratch(fp));
  g_cmn_malloc_fail_at = -1;

#if !defined(__DOS__) && !defined(__MSDOS__) && !defined(__WATCOMC__)
  /* Exhaust all 8 scratch slots -> EMFILE */
  for (i = 0; i < 8; i++) {
    slots[i] = awm_popen_scratch("cmd", "r");
    ASSERT(slots[i] != NULL);
  }
  ASSERT(awm_popen_scratch("cmd", "r") == NULL);
  ASSERT_EQ(EMFILE, errno);
  for (i = 0; i < 8; i++) {
    ASSERT_EQ(0, awm_pclose_scratch(slots[i]));
  }
#else
  (void)slots;
  (void)i;
#endif

  /* Unknown FILE* to awm_pclose_scratch */
  ASSERT_EQ(-1, awm_pclose_scratch(stdout));

  reset_common_mocks();
  PASS();
}

#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&            \
    !defined(__WATCOMC__)
TEST test_core_posix_branches(void) {
  struct posix_core_common_hooks h;
  char tmpl_ok[64];
  char tmpl_bad[64];
  int fd;
#if (defined(__APPLE__) || !defined(__linux__)) && !defined(__CYGWIN__) &&     \
    !defined(__EMSCRIPTEN__) && !defined(AUTO_WIN_MSVC_MEGA_LIBRARY)
  char sh_name[] = "sh";
  char *argv[2];
  char *envp[1];
  argv[0] = sh_name;
  argv[1] = NULL;
  envp[0] = NULL;
  ASSERT_EQ(-1, fexecve(-1, argv, envp));
  ASSERT_EQ(-1, fexecve(0, NULL, envp));
  ASSERT_EQ(-1, fexecve(0, argv, NULL));
  errno = 0;
  ASSERT_EQ(-1, fexecve(0, argv, envp));
  ASSERT_EQ(ENOSYS, errno);
#endif

  posix_core_get_default_common_hooks(&g_cmn_def);
  h = g_cmn_def;
  h.mkstemp_fn = mock_cmn_mkstemp;
  posix_core_set_common_hooks(&h);

  /* posix_mkostemp: NULL, short, non-XXXXXX, mkstemp fail, O_CLOEXEC */
  ASSERT_EQ(-1, posix_mkostemp(NULL, 0));
  test_copy_str(tmpl_bad, sizeof(tmpl_bad), "abc");
  ASSERT_EQ(-1, posix_mkostemp(tmpl_bad, 0));
  test_copy_str(tmpl_bad, sizeof(tmpl_bad), "abcdef123456");
  ASSERT_EQ(-1, posix_mkostemp(tmpl_bad, 0));

  g_cmn_mkstemp_fail = 1;
  test_copy_str(tmpl_ok, sizeof(tmpl_ok), "awm_mkostemp_fail_XXXXXX");
  ASSERT_EQ(-1, posix_mkostemp(tmpl_ok, 0));
  g_cmn_mkstemp_fail = 0;

  test_copy_str(tmpl_ok, sizeof(tmpl_ok), "awm_mkostemp_ok_XXXXXX");
#ifdef O_CLOEXEC
  fd = posix_mkostemp(tmpl_ok, O_CLOEXEC);
#else
  fd = posix_mkostemp(tmpl_ok, 0);
#endif
  ASSERT(fd >= 0);
  close(fd);
  remove(tmpl_ok);

  reset_common_mocks();
  PASS();
}
#endif

/**
 * @brief Verifies realpath(path, NULL), realpath(path, buf),
 * pathconf(path, _PC_PATH_MAX), and fpathconf(fd, _PC_PATH_MAX) success and
 * failure branches across POSIX, Windows, and MS-DOS.
 */
TEST test_core_realpath_and_pathconf(void) {
#if defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
  static char rbuf[512];
#elif defined(PATH_MAX)
  static char rbuf[PATH_MAX + 16];
#else
  static char rbuf[4096];
#endif
  const char *null_path = NULL;
  FILE *tmp_fp;
  char *alloc_res;
  char *buf_res;
  long pmax;
  long fpmax;
  int fd;

#if defined(__WATCOMC__) && (defined(__DOS__) || defined(__MSDOS__))
  if (_osmajor < 2) {
    SKIP();
  }
#endif

  tmp_fp = fopen("awm_rp.tmp", "wb");
  ASSERT(tmp_fp != NULL);
  fputs("ok", tmp_fp);
  fclose(tmp_fp);

  /* realpath(path, NULL) success */
  alloc_res = realpath("awm_rp.tmp", NULL);
  ASSERT(alloc_res != NULL);
  ASSERT(alloc_res[0] != '\0');
  free(alloc_res);

  /* realpath(path, buf) success */
  memset(rbuf, 0, sizeof(rbuf));
  buf_res = realpath("awm_rp.tmp", rbuf);
  ASSERT(buf_res == rbuf);
  ASSERT(rbuf[0] != '\0');

  /* realpath failure branches: NULL -> EINVAL, empty & missing -> ENOENT */
  errno = 0;
  ASSERT(realpath(null_path, NULL) == NULL);
  ASSERT_EQ(EINVAL, errno);

  errno = 0;
  ASSERT(realpath(null_path, rbuf) == NULL);
  ASSERT_EQ(EINVAL, errno);

  errno = 0;
  ASSERT(realpath("", NULL) == NULL);
  ASSERT_EQ(ENOENT, errno);

  errno = 0;
  ASSERT(realpath("", rbuf) == NULL);
  ASSERT_EQ(ENOENT, errno);

  errno = 0;
  ASSERT(realpath("no_rp99.tmp", NULL) == NULL);
  ASSERT_EQ(ENOENT, errno);

  errno = 0;
  ASSERT(realpath("no_rp99.tmp", rbuf) == NULL);
  ASSERT_EQ(ENOENT, errno);

  /* pathconf & fpathconf success and failure branches */
  pmax = pathconf("awm_rp.tmp", _PC_PATH_MAX);
  ASSERT(pmax >= 260L);
#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
  ASSERT_EQ(260L, pmax);
  errno = 0;
  ASSERT_EQ(-1L, pathconf(null_path, _PC_PATH_MAX));
  ASSERT_EQ(EINVAL, errno);
  errno = 0;
  ASSERT_EQ(-1L, pathconf("", _PC_PATH_MAX));
  ASSERT_EQ(ENOENT, errno);
#else
  {
    long bad_pc;
    errno = 0;
    bad_pc = pathconf("", _PC_PATH_MAX);
    ASSERT((bad_pc == -1L && errno == ENOENT) || bad_pc >= 260L);
  }
#endif

  errno = 0;
  ASSERT_EQ(-1L, pathconf("awm_rp.tmp", -9999));
  ASSERT_EQ(EINVAL, errno);

  fd = posix_open("awm_rp.tmp", O_RDONLY);
  ASSERT(fd >= 0);
  fpmax = fpathconf(fd, _PC_PATH_MAX);
  ASSERT(fpmax >= 260L);
#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
  ASSERT_EQ(260L, fpmax);
#endif
  errno = 0;
  ASSERT_EQ(-1L, fpathconf(fd, -9999));
  ASSERT_EQ(EINVAL, errno);
  ASSERT_EQ(0, posix_close(fd));

#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
  errno = 0;
  ASSERT_EQ(-1L, fpathconf(-1, _PC_PATH_MAX));
  ASSERT_EQ(EBADF, errno);
#else
  {
    long bad_fpc;
    errno = 0;
    bad_fpc = fpathconf(-1, _PC_PATH_MAX);
    ASSERT((bad_fpc == -1L && errno == EBADF) || bad_fpc >= 260L);
  }
#endif

  remove("awm_rp.tmp");
  PASS();
}

/** @brief Function-pointer signature for <ctype.h> classification/mapping. */
typedef int (*awm_ctype_fn)(int);

/**
 * @brief Verifies static-addressable <ctype.h> polyfills (posix_isalnum through
 * posix_toascii) and static function-pointer table initialization without MSVC
 * C4232 dllimport warnings under /MD and /MDd.
 */
TEST test_core_ctype_polyfills(void) {
  static const awm_ctype_fn s_posix_fns[16] = {
      posix_isalnum, posix_isalpha, posix_isblank, posix_iscntrl,
      posix_isdigit, posix_isgraph, posix_islower, posix_isprint,
      posix_ispunct, posix_isspace, posix_isupper, posix_isxdigit,
      posix_tolower, posix_toupper, posix_isascii, posix_toascii};
  static const awm_ctype_fn s_std_fns[] = {isalnum,
                                           isalpha,
                                           iscntrl,
                                           isdigit,
                                           isgraph,
                                           islower,
                                           isprint,
                                           ispunct,
                                           isspace,
                                           isupper,
                                           isxdigit,
                                           tolower,
                                           toupper
#if defined(_MSC_VER) ||                                                       \
    (!defined(__WATCOMC__) && !defined(__MINGW32__) &&                         \
     !defined(__MINGW64__) &&                                                  \
     ((defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE >= 200112L) ||              \
      (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L)))
                                           ,
                                           isblank
#endif
#if defined(_MSC_VER)
                                           ,
                                           isascii,
                                           toascii
#endif
  };
  /* Sentinel identifiers matching update_shields.py per-function tracking:
   * test_posix_isalnum test_posix_isalpha test_posix_isblank test_posix_iscntrl
   * test_posix_isdigit test_posix_isgraph test_posix_islower test_posix_isprint
   * test_posix_ispunct test_posix_isspace test_posix_isupper
   * test_posix_isxdigit test_posix_tolower test_posix_toupper
   * test_posix_isascii test_posix_toascii */
  size_t i;

  for (i = 0U; i < 16U; ++i) {
    ASSERT(s_posix_fns[i] != NULL);
  }
  for (i = 0U; i < sizeof(s_std_fns) / sizeof(s_std_fns[0]); ++i) {
    ASSERT(s_std_fns[i] != NULL);
  }

  ASSERT(s_posix_fns[0]('A') != 0);
  ASSERT_EQ(0, s_posix_fns[0]('!'));
  ASSERT(s_posix_fns[1]('z') != 0);
  ASSERT_EQ(0, s_posix_fns[1]('9'));
  ASSERT(s_posix_fns[2](' ') != 0);
  ASSERT(s_posix_fns[2]('\t') != 0);
  ASSERT_EQ(0, s_posix_fns[2]('\n'));
  ASSERT(s_posix_fns[3]('\n') != 0);
  ASSERT_EQ(0, s_posix_fns[3]('A'));
  ASSERT(s_posix_fns[4]('7') != 0);
  ASSERT_EQ(0, s_posix_fns[4]('a'));
  ASSERT(s_posix_fns[5]('#') != 0);
  ASSERT_EQ(0, s_posix_fns[5](' '));
  ASSERT(s_posix_fns[6]('m') != 0);
  ASSERT_EQ(0, s_posix_fns[6]('M'));

  /* posix_isprint must accept space and graphic chars but reject tab ('\t') */
  ASSERT(s_posix_fns[7](' ') != 0);
  ASSERT(s_posix_fns[7]('~') != 0);
  ASSERT_EQ(0, s_posix_fns[7]('\t'));
  ASSERT_EQ(0, s_posix_fns[7]('\n'));
  ASSERT_EQ(0, s_std_fns[6]('\t'));

  ASSERT(s_posix_fns[8]('!') != 0);
  ASSERT_EQ(0, s_posix_fns[8]('A'));
  ASSERT(s_posix_fns[9]('\n') != 0);
  ASSERT_EQ(0, s_posix_fns[9]('A'));
  ASSERT(s_posix_fns[10]('Q') != 0);
  ASSERT_EQ(0, s_posix_fns[10]('q'));
  ASSERT(s_posix_fns[11]('f') != 0);
  ASSERT_EQ(0, s_posix_fns[11]('g'));
  ASSERT_EQ('a', s_posix_fns[12]('A'));
  ASSERT_EQ('1', s_posix_fns[12]('1'));
  ASSERT_EQ('Z', s_posix_fns[13]('z'));
  ASSERT_EQ('1', s_posix_fns[13]('1'));

  ASSERT_EQ(1, s_posix_fns[14](0));
  ASSERT_EQ(1, s_posix_fns[14](127));
  ASSERT_EQ(0, s_posix_fns[14](128));
  ASSERT_EQ(0, s_posix_fns[14](-1));
  ASSERT_EQ(0x41, s_posix_fns[15](0xc1));
  ASSERT_EQ(0x7f, s_posix_fns[15](0xff));

  PASS();
}

static int g_test_arena_val = 0;
static int g_test_arena_fail_save = 0;
static int g_test_arena_restored = 0;
static int g_test_arena_discarded = 0;

static int mock_arena_save_ok(void **out_snap) {
  int *saved = (int *)malloc(sizeof(int));
  if (!saved) {
    return -1;
  }
  *saved = g_test_arena_val;
  *out_snap = saved;
  return 0;
}

static int mock_arena_save_maybe_fail(void **out_snap) {
  if (g_test_arena_fail_save) {
    return -1;
  }
  *out_snap = NULL;
  return 0;
}

static void mock_arena_restore(void *snap, int do_restore) {
  if (snap != NULL) {
    if (do_restore) {
      g_test_arena_val = *(int *)snap;
      g_test_arena_restored++;
    } else {
      g_test_arena_discarded++;
    }
    free(snap);
  }
}

static void write_le16_buf(unsigned char *p, unsigned int v) {
  p[0] = (unsigned char)(v & 0xFFU);
  p[1] = (unsigned char)((v >> 8) & 0xFFU);
}

static void write_le32_buf(unsigned char *p, unsigned long v) {
  p[0] = (unsigned char)(v & 0xFFUL);
  p[1] = (unsigned char)((v >> 8) & 0xFFUL);
  p[2] = (unsigned char)((v >> 16) & 0xFFUL);
  p[3] = (unsigned char)((v >> 24) & 0xFFUL);
}

static int g_mock_setloc_mode = 0;
static char g_mock_loc_c[] = "C";
static char g_mock_loc_utf8[] = "English_United States.utf8";
static char g_mock_loc_native[] = "en_US.UTF-8";
static char g_mock_loc_fr[] = "fr_FR";

static char *mock_setlocale_cb(int cat, const char *loc) {
  (void)cat;
  if (loc == NULL) {
    return g_mock_loc_c;
  }
  if (strcmp(loc, "C") == 0) {
    return g_mock_loc_c;
  }
  if (g_mock_setloc_mode == 0) {
    /* Simulates Windows UCRT: rejects en_US.UTF-8 and "", accepts .UTF-8 */
    if (strcmp(loc, ".UTF-8") == 0) {
      return g_mock_loc_utf8;
    }
    if (strcmp(loc, "fr_FR") == 0) {
      return g_mock_loc_fr;
    }
    return NULL;
  }
  if (g_mock_setloc_mode == 1) {
    /* Simulates legacy msvcrt: rejects both en_US.UTF-8 and .UTF-8 */
    return NULL;
  }
  /* Mode 2: POSIX host accepting en_US.UTF-8 and "" directly */
  if (loc[0] == '\0' || strcmp(loc, "en_US.UTF-8") == 0) {
    return g_mock_loc_native;
  }
  return NULL;
}

TEST test_vfork_snapshots_and_pe_discovery(void) {
  /* Sentinel identifiers for update_shields.py:
   * test__awm_win_clear_jmp_frame
   * test_awm_vfork_register_region test_awm_vfork_clear_regions
   * test_awm_vfork_register_arena test_awm_vfork_clear_arenas
   * test_awm_vfork_discover_pe_data_sections
   * test_awm_vfork_snapshot_push test_awm_vfork_snapshot_pop */
  struct posix_core_common_hooks h;
  jmp_buf jb;
  int reg_a = 111;
  int reg_b = 222;
  int dummy_regs[17];
  int i;
  static unsigned char fake_pe[4608];
  void *sec_addrs[8];
  size_t sec_sizes[8];

  memset(&jb, 0x5A, sizeof(jb));
  ASSERT_EQ(0, _awm_win_clear_jmp_frame(jb, 0));
  ASSERT_EQ(1, _awm_win_clear_jmp_frame(jb, 1));

  awm_vfork_clear_regions();
  awm_vfork_clear_arenas();

  /* Empty push/pop and invalid indices */
  ASSERT_EQ(-1, awm_vfork_snapshot_push(-1));
  ASSERT_EQ(-1, awm_vfork_snapshot_push(16));
  awm_vfork_snapshot_pop(-1, 0);
  awm_vfork_snapshot_pop(16, 0);
  ASSERT_EQ(0, awm_vfork_snapshot_push(0));
  awm_vfork_snapshot_pop(0, 1);

  /* Region & arena validation and capacity bounds */
  ASSERT_EQ(-1, awm_vfork_register_region(NULL, 4U));
  ASSERT_EQ(-1, awm_vfork_register_region(&reg_a, 0U));
  ASSERT_EQ(0, awm_vfork_register_region(&reg_a, sizeof(reg_a)));
  /* Duplicate registration is idempotent; same addr with different size adds */
  ASSERT_EQ(0, awm_vfork_register_region(&reg_a, sizeof(reg_a)));
  ASSERT_EQ(0, awm_vfork_register_region(&reg_a, 1U));
  awm_vfork_clear_regions();

  for (i = 0; i < 16; ++i) {
    ASSERT_EQ(0,
              awm_vfork_register_region(&dummy_regs[i], sizeof(dummy_regs[i])));
  }
  ASSERT_EQ(-1,
            awm_vfork_register_region(&dummy_regs[16], sizeof(dummy_regs[16])));
  awm_vfork_clear_regions();

  ASSERT_EQ(-1, awm_vfork_register_arena(NULL, mock_arena_restore));
  ASSERT_EQ(-1, awm_vfork_register_arena(mock_arena_save_ok, NULL));
  for (i = 0; i < 8; ++i) {
    ASSERT_EQ(0,
              awm_vfork_register_arena(mock_arena_save_ok, mock_arena_restore));
  }
  ASSERT_EQ(-1,
            awm_vfork_register_arena(mock_arena_save_ok, mock_arena_restore));
  awm_vfork_clear_arenas();

  /* Arena-only snapshot push/pop (0 regions, 1 arena) */
  ASSERT_EQ(0,
            awm_vfork_register_arena(mock_arena_save_ok, mock_arena_restore));
  ASSERT_EQ(0, awm_vfork_snapshot_push(1));
  awm_vfork_snapshot_pop(1, 1);
  awm_vfork_clear_arenas();

  /* Successful snapshot push, mutation, re-push discard, and full restore */
  ASSERT_EQ(0, awm_vfork_register_region(&reg_a, sizeof(reg_a)));
  ASSERT_EQ(0, awm_vfork_register_region(&reg_b, sizeof(reg_b)));
  ASSERT_EQ(0,
            awm_vfork_register_arena(mock_arena_save_ok, mock_arena_restore));
  ASSERT_EQ(0, awm_vfork_register_arena(mock_arena_save_maybe_fail,
                                        mock_arena_restore));

  g_test_arena_val = 777;
  g_test_arena_fail_save = 0;
  g_test_arena_restored = 0;
  g_test_arena_discarded = 0;
  ASSERT_EQ(0, awm_vfork_snapshot_push(2));
  /* Re-pushing into active slot 2 discards prior snapshot cleanly */
  ASSERT_EQ(0, awm_vfork_snapshot_push(2));
  ASSERT_EQ(1, g_test_arena_discarded);

  reg_a = 999;
  reg_b = 888;
  g_test_arena_val = 333;
  awm_vfork_snapshot_pop(2, 1);
  ASSERT_EQ(111, reg_a);
  ASSERT_EQ(222, reg_b);
  ASSERT_EQ(777, g_test_arena_val);
  ASSERT_EQ(1, g_test_arena_restored);

  /* OOM on 2nd region copy rolls back 1st region copy */
  posix_core_get_default_common_hooks(&g_cmn_def);
  h = g_cmn_def;
  h.malloc_fn = mock_cmn_malloc;
  h.free_fn = mock_cmn_free;
  posix_core_set_common_hooks(&h);
  g_cmn_malloc_calls = 0;
  g_cmn_malloc_fail_at = 1;
  ASSERT_EQ(-1, awm_vfork_snapshot_push(3));
  reset_common_mocks();

  /* Arena save failure on 2nd arena rolls back 1st arena + regions */
  g_test_arena_fail_save = 1;
  ASSERT_EQ(-1, awm_vfork_snapshot_push(3));
  g_test_arena_fail_save = 0;

  awm_vfork_clear_regions();
  awm_vfork_clear_arenas();

  /* PE section discovery branches */
  ASSERT_EQ(-1,
            awm_vfork_discover_pe_data_sections(NULL, sec_addrs, sec_sizes));
  ASSERT_EQ(-1, awm_vfork_discover_pe_data_sections(fake_pe, NULL, sec_sizes));
  ASSERT_EQ(-1, awm_vfork_discover_pe_data_sections(fake_pe, sec_addrs, NULL));

  memset(fake_pe, 0, sizeof(fake_pe));
  ASSERT_EQ(0,
            awm_vfork_discover_pe_data_sections(fake_pe, sec_addrs, sec_sizes));
  fake_pe[0] = 'M';
  fake_pe[1] = '!';
  ASSERT_EQ(0,
            awm_vfork_discover_pe_data_sections(fake_pe, sec_addrs, sec_sizes));
  fake_pe[1] = 'Z';
  write_le32_buf(fake_pe + 0x3CU, 0x20UL);
  ASSERT_EQ(0,
            awm_vfork_discover_pe_data_sections(fake_pe, sec_addrs, sec_sizes));
  write_le32_buf(fake_pe + 0x3CU, 0x2000UL);
  ASSERT_EQ(0,
            awm_vfork_discover_pe_data_sections(fake_pe, sec_addrs, sec_sizes));

  write_le32_buf(fake_pe + 0x3CU, 0x80UL);
  fake_pe[0x80] = 'P';
  fake_pe[0x81] = 'X';
  ASSERT_EQ(0,
            awm_vfork_discover_pe_data_sections(fake_pe, sec_addrs, sec_sizes));
  fake_pe[0x80] = 'X';
  fake_pe[0x81] = 'E';
  ASSERT_EQ(0,
            awm_vfork_discover_pe_data_sections(fake_pe, sec_addrs, sec_sizes));
  fake_pe[0x80] = 'P';
  fake_pe[0x82] = 1U;
  ASSERT_EQ(0,
            awm_vfork_discover_pe_data_sections(fake_pe, sec_addrs, sec_sizes));
  fake_pe[0x82] = 0U;
  fake_pe[0x83] = 1U;
  ASSERT_EQ(0,
            awm_vfork_discover_pe_data_sections(fake_pe, sec_addrs, sec_sizes));
  fake_pe[0x83] = 0U;

  /* 100 sections (>96 clamp), opt_sz = 16 -> sec_tab at 0x80 + 24 + 16 = 0xA8
   */
  write_le16_buf(fake_pe + 0x86U, 100U);
  write_le16_buf(fake_pe + 0x94U, 16U);
  {
    unsigned char *st = fake_pe + 0xA8U;
    /* 0: .awm_rt writable -> MUST be excluded */
    memcpy(st + 0U * 40U, ".awm_rt\0", 8U);
    write_le32_buf(st + 0U * 40U + 8U, 64UL);
    write_le32_buf(st + 0U * 40U + 12U, 0x100UL);
    write_le32_buf(st + 0U * 40U + 36U, 0xC0000040UL);
    /* 1: .rdata read-only -> excluded */
    memcpy(st + 1U * 40U, ".rdata\0\0", 8U);
    write_le32_buf(st + 1U * 40U + 8U, 64UL);
    write_le32_buf(st + 1U * 40U + 12U, 0x100UL);
    write_le32_buf(st + 1U * 40U + 36U, 0x40000040UL);
    /* 2: .data read-only -> excluded */
    memcpy(st + 2U * 40U, ".data\0\0\0", 8U);
    write_le32_buf(st + 2U * 40U + 8U, 64UL);
    write_le32_buf(st + 2U * 40U + 12U, 0x100UL);
    write_le32_buf(st + 2U * 40U + 36U, 0x40000040UL);
    /* 3: .data vaddr == 0 -> excluded */
    memcpy(st + 3U * 40U, ".data\0\0\0", 8U);
    write_le32_buf(st + 3U * 40U + 8U, 64UL);
    write_le32_buf(st + 3U * 40U + 12U, 0UL);
    write_le32_buf(st + 3U * 40U + 36U, 0xC0000040UL);
    /* 4: .bss vaddr != 0, vsize == 0 && rsize == 0 -> excluded */
    memcpy(st + 4U * 40U, ".bss\0\0\0\0", 8U);
    write_le32_buf(st + 4U * 40U + 12U, 0x200UL);
    write_le32_buf(st + 4U * 40U + 36U, 0xC0000080UL);
    /* 5: .bss vsize == 0, rsize == 128 -> included (rsize fallback) */
    memcpy(st + 5U * 40U, ".bss\0\0\0\0", 8U);
    write_le32_buf(st + 5U * 40U + 12U, 0x200UL);
    write_le32_buf(st + 5U * 40U + 16U, 128UL);
    write_le32_buf(st + 5U * 40U + 36U, 0xC0000080UL);
    /* 6..14: nine .data sections -> caps total found at 8 */
    for (i = 6; i <= 14; ++i) {
      memcpy(st + (unsigned int)i * 40U, ".data\0\0\0", 8U);
      write_le32_buf(st + (unsigned int)i * 40U + 8U, 32UL);
      write_le32_buf(st + (unsigned int)i * 40U + 12U, 0x300UL);
      write_le32_buf(st + (unsigned int)i * 40U + 36U, 0xC0000040UL);
    }
  }
  ASSERT_EQ(8,
            awm_vfork_discover_pe_data_sections(fake_pe, sec_addrs, sec_sizes));
  ASSERT_EQ((size_t)128U, sec_sizes[0]);
  ASSERT_EQ((size_t)32U, sec_sizes[1]);

  /* <= 96 sections where loop terminates via i < num_secs with found < 8 */
  write_le16_buf(fake_pe + 0x86U, 2U);
  ASSERT_EQ(0,
            awm_vfork_discover_pe_data_sections(fake_pe, sec_addrs, sec_sizes));
  PASS();
}

TEST test_echo_popen_setlocale_watcom_and_dos125(void) {
  /* Sentinel identifiers for update_shields.py:
   * test_posix_setlocale_with_env test_posix_setlocale
   * test_posix_watcom_malloc test_posix_watcom_calloc test_posix_watcom_realloc
   * test_posix_setmode test_posix_cache_dos125_mkstemp_fp
   * test_posix_claim_dos125_mkstemp_fp */
  struct posix_core_common_hooks h;
  FILE *fp;
  FILE *fp1;
  FILE *fp2;
  char line[64];
  void *p;
  void *p2;
  size_t k;
  static const char *const k_metachar_cmds[] = {
      "echox hi",   "echo -n hi", "echo a|b",  "echo a;b",
      "echo a&b",   "echo a<b",   "echo a>b",  "echo `a`",
      "echo $HOME", "echo a\\b",  "echo a\nb", "echo a\rb"};

  posix_core_get_default_common_hooks(&g_cmn_def);
  h = g_cmn_def;
  h.malloc_fn = mock_cmn_malloc;
  h.free_fn = mock_cmn_free;
  h.open_scratch_fn = mock_cmn_open_scratch;
  h.fopen_fn = mock_cmn_fopen;
  h.system_fn = mock_cmn_system;
  posix_core_set_common_hooks(&h);
  g_cmn_use_system_mock = 1;

  /* 1. echo fast-path in awm_popen_scratch bypasses system_fn */
  g_cmn_system_calls = 0;
  fp = awm_popen_scratch("  \techo \"hello\" 'world'", "rb");
  ASSERT(fp != NULL);
  ASSERT_EQ(0, g_cmn_system_calls);
  memset(line, 0, sizeof(line));
  ASSERT(fgets(line, (int)sizeof(line), fp) != NULL);
  ASSERT_STR_EQ("hello world\n", line);
  ASSERT_EQ(0, awm_pclose_scratch(fp));

  /* Bare "echo" and "echo\tval" in text mode "r" */
  fp = awm_popen_scratch("echo", "r");
  ASSERT(fp != NULL);
  ASSERT_EQ(0, awm_pclose_scratch(fp));
  fp = awm_popen_scratch("echo\tok", "r");
  ASSERT(fp != NULL);
  ASSERT_EQ(0, awm_pclose_scratch(fp));
  ASSERT_EQ(0, g_cmn_system_calls);

  /* echo fast-path fopen failure on "wb" (call 0) and on "r" (call 1) */
  g_cmn_fopen_calls = 0;
  g_cmn_fopen_fail_at = 0;
  ASSERT(awm_popen_scratch("echo fail0", "r") == NULL);
  g_cmn_fopen_calls = 0;
  g_cmn_fopen_fail_at = 1;
  ASSERT(awm_popen_scratch("echo fail1", "r") == NULL);
  g_cmn_fopen_fail_at = -1;

  /* Non-echo and shell-metacharacter commands fall back to system_fn */
  for (k = 0U; k < sizeof(k_metachar_cmds) / sizeof(k_metachar_cmds[0]); ++k) {
    int before = g_cmn_system_calls;
    fp = awm_popen_scratch(k_metachar_cmds[k], "r");
    ASSERT(fp != NULL);
    ASSERT_EQ(before + 1, g_cmn_system_calls);
    ASSERT_EQ(0, awm_pclose_scratch(fp));
  }
  reset_common_mocks();

  /* 2. posix_setlocale_with_env & posix_setlocale all branches */
  g_mock_setloc_mode = 0;
  ASSERT_STR_EQ(
      "C", posix_setlocale_with_env(LC_ALL, NULL, NULL, mock_setlocale_cb));
  ASSERT_STR_EQ(
      "C", posix_setlocale_with_env(LC_ALL, "POSIX", NULL, mock_setlocale_cb));
  ASSERT_STR_EQ(
      "C", posix_setlocale_with_env(LC_ALL, "", "POSIX", mock_setlocale_cb));
  ASSERT_STR_EQ(
      "English_United States.utf8",
      posix_setlocale_with_env(LC_ALL, "", "en_US.UTF-8", mock_setlocale_cb));
  ASSERT_STR_EQ(
      "English_United States.utf8",
      posix_setlocale_with_env(LC_ALL, "", "C.utf-8", mock_setlocale_cb));
  ASSERT_STR_EQ(
      "English_United States.utf8",
      posix_setlocale_with_env(LC_ALL, "", "C.UTF8", mock_setlocale_cb));
  ASSERT_STR_EQ(
      "English_United States.utf8",
      posix_setlocale_with_env(LC_ALL, "", "C.utf8", mock_setlocale_cb));
  ASSERT_STR_EQ("fr_FR", posix_setlocale_with_env(LC_ALL, "", "fr_FR",
                                                  mock_setlocale_cb));
  ASSERT(posix_setlocale_with_env(LC_ALL, "", "unknown_loc",
                                  mock_setlocale_cb) == NULL);
  ASSERT(posix_setlocale_with_env(LC_ALL, "", "", mock_setlocale_cb) == NULL);
  ASSERT(posix_setlocale_with_env(LC_ALL, "", NULL, mock_setlocale_cb) == NULL);
  ASSERT_STR_EQ(
      "English_United States.utf8",
      posix_setlocale_with_env(LC_ALL, "en_US.UTF-8", NULL, mock_setlocale_cb));
  ASSERT(posix_setlocale_with_env(LC_ALL, "unknown_loc", NULL,
                                  mock_setlocale_cb) == NULL);

  g_mock_setloc_mode = 1;
  ASSERT_STR_EQ("C", posix_setlocale_with_env(LC_ALL, "", "en_US.UTF-8",
                                              mock_setlocale_cb));
  ASSERT_STR_EQ("C", posix_setlocale_with_env(LC_ALL, "en_US.UTF-8", NULL,
                                              mock_setlocale_cb));

  g_mock_setloc_mode = 2;
  ASSERT_STR_EQ(
      "en_US.UTF-8",
      posix_setlocale_with_env(LC_ALL, "", "en_US.UTF-8", mock_setlocale_cb));

  ASSERT(posix_setlocale(LC_CTYPE, NULL) != NULL);
  ASSERT(posix_setlocale(LC_CTYPE, "C") != NULL);
  ASSERT(posix_setlocale(LC_CTYPE, "POSIX") != NULL);
  {
#if defined(_MSC_VER)
    _putenv_s("LC_ALL", "C");
    ASSERT(posix_setlocale(LC_CTYPE, "") != NULL);
    _putenv_s("LC_ALL", "");
    _putenv_s("LANG", "C");
    ASSERT(posix_setlocale(LC_CTYPE, "") != NULL);
    _putenv_s("LANG", "");
    ASSERT(posix_setlocale(LC_CTYPE, "") != NULL);
#else
    char saved_lc_all[128];
    char saved_lang[128];
    int had_lc_all = 0;
    int had_lang = 0;
    const char *orig_lc = getenv("LC_ALL");
    const char *orig_lg = getenv("LANG");
    if (orig_lc != NULL) {
      had_lc_all = 1;
      strncpy(saved_lc_all, orig_lc, sizeof(saved_lc_all) - 1U);
      saved_lc_all[sizeof(saved_lc_all) - 1U] = '\0';
    }
    if (orig_lg != NULL) {
      had_lang = 1;
      strncpy(saved_lang, orig_lg, sizeof(saved_lang) - 1U);
      saved_lang[sizeof(saved_lang) - 1U] = '\0';
    }
    setenv("LC_ALL", "C", 1);
    ASSERT(posix_setlocale(LC_CTYPE, "") != NULL);
    setenv("LC_ALL", "", 1);
    setenv("LANG", "C", 1);
    ASSERT(posix_setlocale(LC_CTYPE, "") != NULL);
    setenv("LANG", "", 1);
    ASSERT(posix_setlocale(LC_CTYPE, "") != NULL);
    unsetenv("LC_ALL");
    unsetenv("LANG");
    ASSERT(posix_setlocale(LC_CTYPE, "") != NULL);
    if (had_lc_all) {
      setenv("LC_ALL", saved_lc_all, 1);
    }
    if (had_lang) {
      setenv("LANG", saved_lang, 1);
    }
#endif
  }

  /* 3. Zero-size-safe Watcom allocation wrappers */
  p = posix_watcom_malloc(0U);
  ASSERT(p != NULL);
  free(p);
  p = posix_watcom_malloc(16U);
  ASSERT(p != NULL);
  p2 = posix_watcom_realloc(p, 0U);
  ASSERT(p2 != NULL);
  p2 = posix_watcom_realloc(p2, 32U);
  ASSERT(p2 != NULL);
  free(p2);
  p = posix_watcom_realloc(NULL, 0U);
  ASSERT(p != NULL);
  free(p);

  p = posix_watcom_calloc(0U, 8U);
  ASSERT(p != NULL);
  free(p);
  p = posix_watcom_calloc(8U, 0U);
  ASSERT(p != NULL);
  free(p);
  p = posix_watcom_calloc(4U, 4U);
  ASSERT(p != NULL);
  ASSERT_EQ(0, ((unsigned char *)p)[0]);
  free(p);

  posix_core_set_common_hooks(&h);
  g_cmn_malloc_calls = 0;
  g_cmn_malloc_fail_at = 0;
  ASSERT(posix_watcom_calloc(2U, 2U) == NULL);
  reset_common_mocks();

  /* 4. posix_setmode and DOS 1.25 FCB mkostemp stream cache/claim */
  ASSERT_EQ(-1, posix_setmode(-1, 0));
  ASSERT(posix_claim_dos125_mkstemp_fp(-1, "wb") == NULL);
  ASSERT(posix_claim_dos125_mkstemp_fp(5, "wb") == NULL);
  ASSERT_EQ(-1, posix_cache_dos125_mkstemp_fp(NULL, -1));

#if defined(_MSC_VER)
  fp1 = NULL;
  ASSERT_EQ(0, tmpfile_s(&fp1));
  fp2 = NULL;
  ASSERT_EQ(0, tmpfile_s(&fp2));
#else
  fp1 = tmpfile();
  fp2 = tmpfile();
#endif
  ASSERT(fp1 != NULL && fp2 != NULL);
#if defined(_MSC_VER)
  ASSERT(posix_setmode(_fileno(fp1), _O_BINARY) >= 0);
  ASSERT(posix_setmode(_fileno(fp1), 0) >= 0);
#else
  ASSERT(posix_setmode(fileno(fp1), 0) >= 0);
#endif
  ASSERT_EQ(77, posix_cache_dos125_mkstemp_fp(fp1, 77));
  /* Caching same fp again does not close it; caching fp2 closes fp1 */
  ASSERT_EQ(77, posix_cache_dos125_mkstemp_fp(fp1, 77));
  ASSERT_EQ(88, posix_cache_dos125_mkstemp_fp(fp2, 88));
  ASSERT(posix_claim_dos125_mkstemp_fp(77, "wb") == NULL);
  ASSERT(posix_claim_dos125_mkstemp_fp(88, "w") == fp2);
  ASSERT(posix_claim_dos125_mkstemp_fp(88, "wb") == NULL);
  ASSERT_EQ(-1, posix_cache_dos125_mkstemp_fp(fp2, -1));
  fclose(fp2);
  PASS();
}

SUITE(suite_posix_core_coverage) {
  RUN_TEST(test_core_common_hooks_and_scratch);
  RUN_TEST(test_core_realpath_and_pathconf);
  RUN_TEST(test_core_ctype_polyfills);
  RUN_TEST(test_vfork_snapshots_and_pe_discovery);
  RUN_TEST(test_echo_popen_setlocale_watcom_and_dos125);
#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&            \
    !defined(__WATCOMC__)
  RUN_TEST(test_core_posix_branches);
#endif
}
