/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <protocols/talkd.h> */
/**
 * @file talkd.h
 * @brief BSD talk daemon protocol (<protocols/talkd.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<protocols/talkd.h>`).
 */

/* clang-format off */
#if !defined(BSD_PROTOCOLS_TALKD_H) && !defined(_WIN32) &&                     \
    !defined(__WATCOMC__) && !defined(__DOS__) && !defined(__MSDOS__)
#if defined(__has_include_next)
#if __has_include_next(<protocols/talkd.h>)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#endif
#include_next <protocols/talkd.h>
#ifndef BSD_PROTOCOLS_TALKD_H
/** @brief Indicates the host provides a native <protocols/talkd.h> header. */
#define AUTO_WIN_MSVC_HAS_NEXT_TALKD_H 1
#endif
#endif
#elif !defined(__CYGWIN__) && !defined(__EMSCRIPTEN__) && !defined(__wasi__) &&\
    (defined(__GNUC__) || defined(__clang__))
#pragma GCC system_header
#include_next <protocols/talkd.h>
#ifndef BSD_PROTOCOLS_TALKD_H
/** @brief Indicates the host provides a native <protocols/talkd.h> header. */
#define AUTO_WIN_MSVC_HAS_NEXT_TALKD_H 1
#endif
#endif
#endif

#ifndef BSD_PROTOCOLS_TALKD_H
/** @brief Header guard for <protocols/talkd.h>. */
#define BSD_PROTOCOLS_TALKD_H

#if defined(AUTO_WIN_MSVC_HAS_NEXT_TALKD_H)
#if !defined(__FreeBSD__) && !defined(tsockaddr)
/** @brief Alias FreeBSD `struct tsockaddr` to 4.3BSD `struct osockaddr`. */
#define tsockaddr osockaddr
#endif
#else
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(AUTO_WIN_MSVC_HAS_NEXT_TALKD_H)

/** @brief Macro NAME_SIZE. */
#define NAME_SIZE 12
/** @brief Macro TTY_SIZE. */
#define TTY_SIZE 16

/** @brief Type tsockaddr. */
struct tsockaddr {
  /** @brief Field sa_family. */
  uint16_t sa_family;
  /** @brief Field sa_data. */
  char sa_data[14];
};

/** @brief Type CTL_MSG. */
typedef struct {
  /** @brief Field vers. */
  unsigned char vers;
  /** @brief Field type. */
  unsigned char type;
  /** @brief Field answer. */
  unsigned char answer;
  /** @brief Field pad. */
  unsigned char pad;
  /** @brief Field id_num. */
  uint32_t id_num;
  /** @brief Field addr. */
  struct tsockaddr addr;
  /** @brief Field ctl_addr. */
  struct tsockaddr ctl_addr;
  /** @brief Field pid. */
  int32_t pid;
  /** @brief Field l_name. */
  char l_name[NAME_SIZE];
  /** @brief Field r_name. */
  char r_name[NAME_SIZE];
  /** @brief Field r_tty. */
  char r_tty[TTY_SIZE];
} CTL_MSG;

/** @brief Type CTL_RESPONSE. */
typedef struct {
  /** @brief Field vers. */
  unsigned char vers;
  /** @brief Field type. */
  unsigned char type;
  /** @brief Field answer. */
  unsigned char answer;
  /** @brief Field pad. */
  unsigned char pad;
  /** @brief Field id_num. */
  uint32_t id_num;
  /** @brief Field addr. */
  struct tsockaddr addr;
} CTL_RESPONSE;

/** @brief Macro TALK_VERSION. */
#define TALK_VERSION 1
/** @brief Macro LEAVE_INVITE. */
#define LEAVE_INVITE 0
/** @brief Macro LOOK_UP. */
#define LOOK_UP 1
#ifdef DELETE
#undef DELETE
#endif
/** @brief Macro DELETE. */
#define DELETE 2
/** @brief Macro ANNOUNCE. */
#define ANNOUNCE 3
#ifdef SUCCESS
#undef SUCCESS
#endif
/** @brief Macro SUCCESS. */
#define SUCCESS 0
/** @brief Macro NOT_HERE. */
#define NOT_HERE 1
#ifdef FAILED
#undef FAILED
#endif
/** @brief Macro FAILED. */
#define FAILED 2
/** @brief Macro MACHINE_UNKNOWN. */
#define MACHINE_UNKNOWN 3
#ifdef PERMISSION_DENIED
#undef PERMISSION_DENIED
#endif
/** @brief Macro PERMISSION_DENIED. */
#define PERMISSION_DENIED 4
/** @brief Macro UNKNOWN_REQUEST. */
#define UNKNOWN_REQUEST 5
/** @brief Macro BADVERSION. */
#define BADVERSION 6
/** @brief Macro BADADDR. */
#define BADADDR 7
/** @brief Macro BADCTLADDR. */
#define BADCTLADDR 8

#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_PROTOCOLS_TALKD_H */
