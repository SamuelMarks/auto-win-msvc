#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
/**
 * @file linux-getopt.c
 * @brief Polyfill implementation for GNU getopt and getopt_long.
 */

/* clang-format off */
#define LINUX_GETOPT_EXPORTS
#include "linux-getopt.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>
/* clang-format on */

/** @brief Pointer to argument of current option. */
char *linux_optarg = NULL;
/** @brief Index in argv of the next element to be scanned. */
int linux_optind = 1;
/** @brief Callers store zero here to inhibit error messages. */
int linux_opterr = 1;
/** @brief Set to an option character which was unrecognized. */
int linux_optopt = 0;

/** @brief Current scan cursor within a clustered short-option argv element. */
static char *nextchar = NULL;

#if (defined(_WIN32) || defined(_MSC_VER) || defined(__DOS__) ||               \
     defined(__MSDOS__)) &&                                                    \
    !defined(__WATCOMC__)
/** @brief Standard POSIX optarg alias. */
char *optarg = NULL;
/** @brief Standard POSIX optind alias. */
int optind = 1;
/** @brief Standard POSIX opterr alias. */
int opterr = 1;
/** @brief Standard POSIX optopt alias. */
int optopt = 0;
#endif

/**
 * @brief Portable implementation of getopt.
 * @return Parsed option character, '?' or ':' on error, or -1 when done.
 */
int linux_getopt(int argc, char *const argv[], const char *optstring) {
  char c;
  const char *cp;

  if (argv == NULL || optstring == NULL) {
    errno = EINVAL;
    return -1;
  }

  if (linux_optind == 0) {
    linux_optind = 1;
    nextchar = NULL;
  }

  if (nextchar == NULL || *nextchar == '\0') {
    if (linux_optind >= argc || argv[linux_optind] == NULL ||
        argv[linux_optind][0] != '-' || argv[linux_optind][1] == '\0') {
      return -1;
    }
    if (strcmp(argv[linux_optind], "--") == 0) {
      linux_optind++;
      return -1;
    }
    nextchar = argv[linux_optind] + 1;
  }

  c = *nextchar++;
  cp = strchr(optstring, c);

  if (cp == NULL || c == ':') {
    if (linux_opterr && *optstring != ':') {
      fprintf(stderr, "illegal option -- %c\n", c);
    }
    linux_optopt = (int)(unsigned char)c;
    if (*nextchar == '\0') {
      linux_optind++;
    }
    return '?';
  }

  if (cp[1] == ':') {
    if (*nextchar != '\0') {
      linux_optarg = nextchar;
      linux_optind++;
    } else if (cp[2] == ':') {
      linux_optarg = NULL;
      linux_optind++;
    } else {
      if (linux_optind + 1 >= argc) {
        if (linux_opterr && *optstring != ':') {
          fprintf(stderr, "option requires an argument -- %c\n", c);
        }
        linux_optopt = (int)(unsigned char)c;
        linux_optind++;
        return (*optstring == ':') ? ':' : '?';
      }
      linux_optarg = argv[++linux_optind];
      linux_optind++;
    }
    nextchar = NULL;
  } else {
    if (*nextchar == '\0') {
      linux_optind++;
    }
    linux_optarg = NULL;
  }

  return (int)(unsigned char)c;
}

/**
 * @brief Internal long and short option parser implementation.
 * @param[in] argc Argument count.
 * @param[in] argv Argument vector.
 * @param[in] optstring Short-option specification string.
 * @param[in] longopts Optional long-option descriptor array.
 * @param[out] longindex Optional matched long-option index pointer.
 * @param[in] long_only Non-zero for getopt_long_only single-dash mode.
 * @param[out] out_opt Receives parsed option character, or -1 when done.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if argv or optstring is NULL.
 */
static NO_DISCARD auto_win_msvc_error_t
linux_getopt_long_internal(int argc, char *const argv[], const char *optstring,
                           const struct option *longopts, int *longindex,
                           int long_only, int *out_opt) {
  int is_double_dash;
  int try_long;

  if (argv == NULL || optstring == NULL) {
    *out_opt = -1;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  if (linux_optind == 0) {
    linux_optind = 1;
    nextchar = NULL;
  }
  if (nextchar != NULL && *nextchar != '\0') {
    *out_opt = linux_getopt(argc, argv, optstring);
    return AUTO_WIN_MSVC_SUCCESS;
  }
  if (linux_optind >= argc || argv[linux_optind] == NULL ||
      argv[linux_optind][0] != '-') {
    *out_opt = -1;
    return AUTO_WIN_MSVC_SUCCESS;
  }

  is_double_dash =
      (argv[linux_optind][1] == '-' && argv[linux_optind][2] != '\0');
  try_long = is_double_dash || (long_only && argv[linux_optind][1] != '-' &&
                                argv[linux_optind][1] != '\0');

  if (try_long && longopts != NULL) {
    char *name = argv[linux_optind] + (is_double_dash ? 2 : 1);
    char *has_eq = strchr(name, '=');
    size_t namelen = has_eq ? (size_t)(has_eq - name) : strlen(name);
    const char *dash_prefix = is_double_dash ? "--" : "-";
    int i;

    for (i = 0; longopts[i].name != NULL; i++) {
      if (strncmp(name, longopts[i].name, namelen) == 0 &&
          longopts[i].name[namelen] == '\0') {
        if (longindex) {
          *longindex = i;
        }

        if (longopts[i].has_arg == required_argument) {
          if (has_eq) {
            linux_optarg = has_eq + 1;
          } else if (linux_optind + 1 < argc) {
            linux_optarg = argv[++linux_optind];
          } else {
            if (linux_opterr) {
              fprintf(stderr, "option '%s%s' requires an argument\n",
                      dash_prefix, longopts[i].name);
            }
            *out_opt = '?';
            return AUTO_WIN_MSVC_SUCCESS;
          }
        } else if (longopts[i].has_arg == optional_argument) {
          if (has_eq) {
            linux_optarg = has_eq + 1;
          } else {
            linux_optarg = NULL;
          }
        } else {
          if (has_eq) {
            if (linux_opterr) {
              fprintf(stderr, "option '%s%s' doesn't allow an argument\n",
                      dash_prefix, longopts[i].name);
            }
            *out_opt = '?';
            return AUTO_WIN_MSVC_SUCCESS;
          }
          linux_optarg = NULL;
        }

        linux_optind++;

        if (longopts[i].flag) {
          *longopts[i].flag = longopts[i].val;
          *out_opt = 0;
          return AUTO_WIN_MSVC_SUCCESS;
        }
        *out_opt = longopts[i].val;
        return AUTO_WIN_MSVC_SUCCESS;
      }
    }

    if (is_double_dash) {
      if (linux_opterr) {
        fprintf(stderr, "unrecognized option '%s'\n", argv[linux_optind]);
      }
      linux_optopt = '?';
      linux_optind++;
      *out_opt = '?';
      return AUTO_WIN_MSVC_SUCCESS;
    }
  }

  *out_opt = linux_getopt(argc, argv, optstring);
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Portable implementation of getopt_long.
 */
int linux_getopt_long(int argc, char *const argv[], const char *optstring,
                      const struct option *longopts, int *longindex) {
  int parsed_opt = -1;
  auto_win_msvc_error_t rc;
  rc = linux_getopt_long_internal(argc, argv, optstring, longopts, longindex, 0,
                                  &parsed_opt);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }
  return parsed_opt;
}

/**
 * @brief Portable implementation of getopt_long_only.
 * @return Option value, '?' on error, or -1 when done.
 */
int linux_getopt_long_only(int argc, char *const argv[], const char *optstring,
                           const struct option *longopts, int *longindex) {
  int parsed_opt = -1;
  auto_win_msvc_error_t rc;
  rc = linux_getopt_long_internal(argc, argv, optstring, longopts, longindex, 1,
                                  &parsed_opt);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }
  return parsed_opt;
}

#if defined(_WIN32) || defined(_MSC_VER) || defined(__DOS__) ||                \
    defined(__MSDOS__) || defined(__WATCOMC__)
#if !defined(__WATCOMC__)
/**
 * @brief Standard POSIX getopt wrapper synchronizing global state.
 * @param[in] argc Argument count.
 * @param[in] argv Argument vector.
 * @param[in] optstring Option characters string.
 * @return Option character, '?' on error, or -1 when done.
 */
int getopt(int argc, char *const argv[], const char *optstring) {
  int res;
  if (optind != linux_optind) {
    linux_optind = optind;
    nextchar = NULL;
  }
  res = linux_getopt(argc, argv, optstring);
  optarg = linux_optarg;
  optind = linux_optind;
  opterr = linux_opterr;
  optopt = linux_optopt;
  return res;
}
#endif

/**
 * @brief GNU getopt_long wrapper synchronizing global state.
 * @param[in] argc Argument count.
 * @param[in] argv Argument vector.
 * @param[in] optstring Short option string.
 * @param[in] longopts Array of long option structures.
 * @param[out] longindex Optional pointer receiving matched long option index.
 * @return Option value, '?' on error, or -1 when done.
 */
int getopt_long(int argc, char *const argv[], const char *optstring,
                const struct option *longopts, int *longindex) {
  int res;
  if (optind != linux_optind) {
    linux_optind = optind;
    nextchar = NULL;
  }
  res = linux_getopt_long(argc, argv, optstring, longopts, longindex);
  optarg = linux_optarg;
  optind = linux_optind;
  opterr = linux_opterr;
  optopt = linux_optopt;
  return res;
}

/**
 * @brief GNU getopt_long_only wrapper synchronizing global state.
 * @param[in] argc Argument count.
 * @param[in] argv Argument vector.
 * @param[in] optstring Short option string.
 * @param[in] longopts Array of long option structures.
 * @param[out] longindex Optional pointer receiving matched long option index.
 * @return Option value, '?' on error, or -1 when done.
 */
int getopt_long_only(int argc, char *const argv[], const char *optstring,
                     const struct option *longopts, int *longindex) {
  int res;
  if (optind != linux_optind) {
    linux_optind = optind;
    nextchar = NULL;
  }
  res = linux_getopt_long_only(argc, argv, optstring, longopts, longindex);
  optarg = linux_optarg;
  optind = linux_optind;
  opterr = linux_opterr;
  optopt = linux_optopt;
  return res;
}
#endif

/**
 * @brief Returns current option argument string.
 * @return Current linux_optarg pointer, or NULL.
 */
const char *linux_get_optarg(void) { return linux_optarg; }

/**
 * @brief Returns current argv scan index.
 * @return Current linux_optind value.
 */
int linux_get_optind(void) { return linux_optind; }

/**
 * @brief Returns current error reporting flag.
 * @return Current linux_opterr value.
 */
int linux_get_opterr(void) { return linux_opterr; }

/**
 * @brief Returns most recent unrecognized option character.
 */
int linux_get_optopt(void) { return linux_optopt; }

/**
 * @brief Initializes and resets the linux-getopt module state.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if out_status is NULL.
 */
NO_DISCARD auto_win_msvc_error_t linux_getopt_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  linux_optarg = NULL;
  linux_optind = 1;
  linux_opterr = 0;
  linux_optopt = 0;
  nextchar = NULL;
#if defined(_WIN32) || defined(_MSC_VER) || defined(__DOS__) ||                \
    defined(__MSDOS__) || defined(__WATCOMC__)
  optarg = NULL;
  optind = 1;
  opterr = 0;
  optopt = 0;
#endif
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef make_iso_compilers_happy_tu_linux_getopt. */
typedef int make_iso_compilers_happy_tu_linux_getopt;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_19. */
typedef int make_iso_compilers_happy_mega_batch2_19;
