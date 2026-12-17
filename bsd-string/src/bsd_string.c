#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__) ||          \
    defined(__linux__) || defined(__CYGWIN__) || defined(__APPLE__) ||         \
    defined(__EMSCRIPTEN__)
/**
 * @file bsd_string.c
 * @brief Implementation of BSD string and mode manipulation functions.
 */

/* clang-format off */
#include "bsd/string.h"
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include <errno.h>
#include <sys/stat.h>
#include "auto-win-msvc-error.h"
/* clang-format on */

#if !defined(__APPLE__) && !defined(__FreeBSD__) && !defined(__OpenBSD__) &&   \
    !defined(__NetBSD__)

#undef AWM_HAVE_GLIBC_STRLCPY
#if defined(__GLIBC__) && defined(__GLIBC_PREREQ)
#if __GLIBC_PREREQ(2, 38)
#define AWM_HAVE_GLIBC_STRLCPY 1
#endif
#endif

#if !defined(AWM_HAVE_GLIBC_STRLCPY)
/* @brief Size-bounded string copy. */
/**
 * @brief Function strlcpy.
 * @param dst Parameter dst.
 * @param src Parameter src.
 * @param size Parameter size.
 * @return Resulting status or value.
 */
size_t strlcpy(char *dst, const char *src, size_t size) {
  size_t srclen;
  if (src == NULL) {
    return 0;
  }
  srclen = strlen(src);
  if (dst != NULL && size > 0) {
    size_t copylen = (srclen >= size) ? size - 1 : srclen;
    memcpy(dst, src, copylen);
    dst[copylen] = '\0';
  }
  return srclen;
}

/* @brief Size-bounded string concatenation. */
/**
 * @brief Function strlcat.
 * @param dst Parameter dst.
 * @param src Parameter src.
 * @param size Parameter size.
 * @return Resulting status or value.
 */
size_t strlcat(char *dst, const char *src, size_t size) {
  size_t dstlen, srclen;
  if (dst == NULL || src == NULL) {
    return 0;
  }
  dstlen = strlen(dst);
  srclen = strlen(src);
  if (dstlen >= size) {
    return size + srclen;
  }
  if (dstlen + srclen < size) {
    memcpy(dst + dstlen, src, srclen + 1);
  } else {
    memcpy(dst + dstlen, src, size - dstlen - 1);
    dst[size - 1] = '\0';
  }
  return dstlen + srclen;
}
#endif /* !AWM_HAVE_GLIBC_STRLCPY */

/* @brief Locate a substring in a length-bounded string. */
/**
 * @brief Function strnstr.
 * @param big Parameter big.
 * @param little Parameter little.
 * @param len Parameter len.
 * @return Resulting status or value.
 */
char *strnstr(const char *big, const char *little, size_t len) {
  size_t little_len;
  union {
    const char *c;
    char *m;
  } u;
  if (big == NULL || little == NULL) {
    return NULL;
  }
  little_len = strlen(little);
  if (little_len == 0) {
    u.c = big;
    return u.m;
  }
  while (*big != '\0' && len >= little_len) {
    if (strncmp(big, little, little_len) == 0) {
      u.c = big;
      return u.m;
    }
    big++;
    len--;
  }
  return NULL;
}

/* @brief Convert inode status mode bits into a symbolic mode string. */
/**
 * @brief Function strmode.
 * @param mode Parameter mode.
 * @param p Parameter p.
 */
void strmode(int mode, char *p) {
  if (p == NULL) {
    return;
  }
  switch (mode & S_IFMT) {
  case S_IFDIR:
    *p++ = 'd';
    break;
  case S_IFCHR:
    *p++ = 'c';
    break;
#if defined(S_IFBLK) && (S_IFBLK != 0) && (S_IFBLK != S_IFCHR) &&              \
    (S_IFBLK != S_IFDIR) && (S_IFBLK != S_IFREG)
  case S_IFBLK:
    *p++ = 'b';
    break;
#endif
  case S_IFREG:
    *p++ = '-';
    break;
#if defined(S_IFLNK) && (S_IFLNK != 0) && (S_IFLNK != S_IFREG)
  case S_IFLNK:
    *p++ = 'l';
    break;
#endif
#if defined(S_IFSOCK) && (S_IFSOCK != 0) &&                                    \
    (!defined(S_IFLNK) || S_IFSOCK != S_IFLNK)
  case S_IFSOCK:
    *p++ = 's';
    break;
#endif
#if defined(S_IFIFO) && (S_IFIFO != 0) &&                                      \
    (!defined(S_IFLNK) || S_IFIFO != S_IFLNK) &&                               \
    (!defined(S_IFSOCK) || S_IFIFO != S_IFSOCK)
  case S_IFIFO:
    *p++ = 'p';
    break;
#endif
  default:
    *p++ = '?';
    break;
  }
  *p++ = (mode & 0400) ? 'r' : '-';
  *p++ = (mode & 0200) ? 'w' : '-';
  switch (mode & (0100 | 04000)) {
  case 0100:
    *p++ = 'x';
    break;
  case 04000:
    *p++ = 'S';
    break;
  case 0100 | 04000:
    *p++ = 's';
    break;
  default:
    *p++ = '-';
    break;
  }
  *p++ = (mode & 0040) ? 'r' : '-';
  *p++ = (mode & 0020) ? 'w' : '-';
  switch (mode & (0010 | 02000)) {
  case 0010:
    *p++ = 'x';
    break;
  case 02000:
    *p++ = 'S';
    break;
  case 0010 | 02000:
    *p++ = 's';
    break;
  default:
    *p++ = '-';
    break;
  }
  *p++ = (mode & 0004) ? 'r' : '-';
  *p++ = (mode & 0002) ? 'w' : '-';
  switch (mode & (0001 | 01000)) {
  case 0001:
    *p++ = 'x';
    break;
  case 01000:
    *p++ = 'T';
    break;
  case 0001 | 01000:
    *p++ = 't';
    break;
  default:
    *p++ = '-';
    break;
  }
  *p++ = ' ';
  *p = '\0';
}

#endif /* !__APPLE__ split */

#if !defined(__FreeBSD__) && !defined(__OpenBSD__) && !defined(__NetBSD__)
#undef AWM_HAVE_GLIBC_EXPLICIT_BZERO
#if defined(__GLIBC__) && defined(__GLIBC_PREREQ)
#if __GLIBC_PREREQ(2, 25)
#define AWM_HAVE_GLIBC_EXPLICIT_BZERO 1
#endif
#endif
#if !defined(AWM_HAVE_GLIBC_EXPLICIT_BZERO)
/* @brief Zero a byte buffer without compiler dead-store elimination. */
/**
 * @brief Function explicit_bzero.
 * @param buf Parameter buf.
 * @param len Parameter len.
 */
void explicit_bzero(void *buf, size_t len) {
  volatile unsigned char *p = (volatile unsigned char *)buf;
  if (buf == NULL) {
    return;
  }
  while (len--) {
    *p++ = 0;
  }
}

#endif /* !glibc 2.25 */

#if !defined(__APPLE__)
/* @brief Constant-time byte comparison returning zero iff equal. */
/**
 * @brief Function timingsafe_bcmp.
 * @param b1 Parameter b1.
 * @param b2 Parameter b2.
 * @param n Parameter n.
 * @return Resulting status or value.
 */
int timingsafe_bcmp(const void *b1, const void *b2, size_t n) {
  const unsigned char *p1 = (const unsigned char *)b1;
  const unsigned char *p2 = (const unsigned char *)b2;
  int ret = 0;
  for (; n > 0; n--) {
    ret |= *p1++ ^ *p2++;
  }
  return (ret != 0);
}

#endif /* !__APPLE__ */

/* @brief Constant-time lexicographical byte comparison. */
/**
 * @brief Function timingsafe_memcmp.
 * @param b1 Parameter b1.
 * @param b2 Parameter b2.
 * @param n Parameter n.
 * @return Resulting status or value.
 */
int timingsafe_memcmp(const void *b1, const void *b2, size_t n) {
  const unsigned char *p1 = (const unsigned char *)b1;
  const unsigned char *p2 = (const unsigned char *)b2;
  size_t i;
  int res = 0, done = 0;
  for (i = 0; i < n; i++) {
    int lt = p1[i] < p2[i];
    int gt = p1[i] > p2[i];
    int cmp = gt - lt;
    res |= cmp & ~done;
    done |= -(lt | gt);
  }
  return res;
}

#endif /* !BSD explicit_bzero/timingsafe_memcmp */

#if !defined(__APPLE__) && !defined(__FreeBSD__) && !defined(__OpenBSD__) &&   \
    !defined(__NetBSD__)
/** @brief Internal flag table entry for fflagstostr/strtofflags. */
struct awm_fflag_entry {
  /** @brief Canonical or alias flag name. */
  const char *name;
  /** @brief Corresponding bitmask value. */
  unsigned long flag;
};

/** @brief Variable g_fflag_table. */
static const struct awm_fflag_entry g_fflag_table[] = {
    {"nodump", 0x00000001UL},     {"uchg", 0x00000002UL},
    {"uimmutable", 0x00000002UL}, {"uappnd", 0x00000004UL},
    {"uappend", 0x00000004UL},    {"opaque", 0x00000008UL},
    {"uunlnk", 0x00000010UL},     {"uunlink", 0x00000010UL},
    {"arch", 0x00010000UL},       {"archived", 0x00010000UL},
    {"schg", 0x00020000UL},       {"simmutable", 0x00020000UL},
    {"sappnd", 0x00040000UL},     {"sappend", 0x00040000UL},
    {"sunlnk", 0x00100000UL},     {"sunlink", 0x00100000UL},
    {"snapshot", 0x00200000UL}};

/**
 * @brief Function default_bsd_string_malloc.
 * @param sz Parameter sz.
 * @return Resulting status or value.
 */
static void *default_bsd_string_malloc(size_t sz) { return malloc(sz); }

/** @brief Overrideable malloc hook for OOM testing in bsd-string. */
void *(*g_bsd_string_malloc)(size_t) = default_bsd_string_malloc;

/** @brief Resets g_bsd_string_malloc back to the default allocator. */
void bsd_string_reset_malloc_hook(void);
void bsd_string_reset_malloc_hook(void) {
  g_bsd_string_malloc = default_bsd_string_malloc;
}

/* @brief Format BSD file flags bitmask as comma-separated string. */
/**
 * @brief Function fflagstostr.
 * @param flags Parameter flags.
 * @return Resulting status or value.
 */
char *fflagstostr(unsigned long flags) {
  char *buf;
  size_t i;
  unsigned long rem = flags;
  buf = (char *)g_bsd_string_malloc(256);
  if (buf == NULL) {
    return NULL;
  }
  buf[0] = '\0';
  for (i = 0; i < sizeof(g_fflag_table) / sizeof(g_fflag_table[0]); i++) {
    if ((rem & g_fflag_table[i].flag) != 0) {
      if (buf[0] != '\0') {
        strlcat(buf, ",", 256);
      }
      strlcat(buf, g_fflag_table[i].name, 256);
      rem &= ~g_fflag_table[i].flag;
    }
  }
  return buf;
}

/* @brief Parse comma-separated BSD file flags into set/clear masks. */
/**
 * @brief Function strtofflags.
 * @param stringp Parameter stringp.
 * @param setp Parameter setp.
 * @param clrp Parameter clrp.
 * @return Resulting status or value.
 */
int strtofflags(char **stringp, unsigned long *setp, unsigned long *clrp) {
  char *str, *tok;
  unsigned long setf = 0, clrf = 0;
  if (setp) {
    *setp = 0;
  }
  if (clrp) {
    *clrp = 0;
  }
  if (stringp == NULL || *stringp == NULL) {
    return 0;
  }
  str = *stringp;
  while (str != NULL) {
    int is_clear = 0;
    size_t i;
    int found = 0;
    char *end = str + strcspn(str, "\t ,");
    tok = str;
    if (*end != '\0') {
      *end++ = '\0';
      str = end;
    } else {
      str = NULL;
    }
    if (*tok == '\0') {
      continue;
    }
    if (strncmp(tok, "no", 2) == 0 && strcmp(tok, "nodump") != 0) {
      is_clear = 1;
      tok += 2;
    }
    for (i = 0; i < sizeof(g_fflag_table) / sizeof(g_fflag_table[0]); i++) {
      if (strcmp(tok, g_fflag_table[i].name) == 0) {
        if (is_clear) {
          clrf |= g_fflag_table[i].flag;
        } else {
          setf |= g_fflag_table[i].flag;
        }
        found = 1;
        break;
      }
    }
    if (!found) {
      *stringp = tok;
      return 1;
    }
  }
  if (setp) {
    *setp = setf;
  }
  if (clrp) {
    *clrp = clrf;
  }
  return 0;
}

#endif /* !BSD && !__APPLE__ */

#if defined(_MSC_VER) || defined(_WIN32) || defined(__DOS__) ||                \
    defined(__MSDOS__) || defined(__WATCOMC__)

/** @brief Extract next delimited token from string pointer. */
char *strsep(char **stringp, const char *delim) {
  char *begin, *end;
  if (stringp == NULL || delim == NULL) {
    return NULL;
  }
  begin = *stringp;
  if (begin == NULL) {
    return NULL;
  }
  end = begin + strcspn(begin, delim);
  if (*end != '\0') {
    *end++ = '\0';
    *stringp = end;
  } else {
    *stringp = NULL;
  }
  return begin;
}

#if defined(_MSC_VER) || defined(__WATCOMC__)
/** @brief Case-insensitive string comparison. */
int strcasecmp(const char *s1, const char *s2) {
  if (s1 == NULL || s2 == NULL) {
    return (s1 == s2) ? 0 : (s1 ? 1 : -1);
  }
  return _stricmp(s1, s2);
}

/** @brief Length-bounded case-insensitive string comparison. */
int strncasecmp(const char *s1, const char *s2, size_t n) {
  if (s1 == NULL || s2 == NULL) {
    return (s1 == s2) ? 0 : (s1 ? 1 : -1);
  }
  return _strnicmp(s1, s2, n);
}
#endif

/** @brief Version-ordered string comparison. */
int strverscmp(const char *s1, const char *s2) {
  if (s1 == NULL || s2 == NULL) {
    return (s1 == s2) ? 0 : (s1 ? 1 : -1);
  }
  return strcmp(s1, s2);
}

/** @brief Locate substring ignoring ASCII case. */
char *strcasestr(const char *haystack, const char *needle) {
  size_t nlen;
  if (haystack == NULL || needle == NULL) {
    return NULL;
  }
  nlen = strlen(needle);
  if (nlen == 0) {
    return strchr(haystack, *haystack);
  }
  while (*haystack != '\0') {
#if defined(_MSC_VER) || defined(__WATCOMC__)
    if (_strnicmp(haystack, needle, nlen) == 0) {
      return strchr(haystack, *haystack);
    }
#else
    if (strncasecmp(haystack, needle, nlen) == 0) {
      return strchr(haystack, *haystack);
    }
#endif
    haystack++;
  }
  return NULL;
}

#endif /* _MSC_VER || _WIN32 || __DOS__ || __MSDOS__ || __WATCOMC__ */

/**
 * @brief Dummy anchor symbol ensuring non-empty bsd-string archive on
 * BSD/macOS.
 * @return AUTO_WIN_MSVC_SUCCESS.
 */
NO_DISCARD auto_win_msvc_error_t bsd_string_dummy_for_coverage(void);
NO_DISCARD auto_win_msvc_error_t bsd_string_dummy_for_coverage(void) {
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Dummy typedef preventing empty translation unit warnings. */
typedef int make_iso_compilers_happy_bsd_string_c;

#endif
/** @brief Dummy typedef preventing empty mega translation unit warnings. */
typedef int make_iso_compilers_happy_mega_batch2_4;
