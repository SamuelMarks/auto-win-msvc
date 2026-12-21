/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/backlight.h> */
#ifndef SYS_BACKLIGHT_H
#define SYS_BACKLIGHT_H

/**
 * @file backlight.h
 * @brief FreeBSD display backlight control (<sys/backlight.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/backlight.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <sys/ioccom.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro BACKLIGHT_MAX_INFO. */
#define BACKLIGHT_MAX_INFO 128
/** @brief Macro BACKLIGHTMAXLEVELS. */
#define BACKLIGHTMAXLEVELS 100

/** @brief Enumeration backlight_info_type. */
enum backlight_info_type {
  /** @brief Enumerator BACKLIGHT_TYPE_PANEL. */ BACKLIGHT_TYPE_PANEL = 0,
  /** @brief Enumerator BACKLIGHT_TYPE_KEYBOARD. */ BACKLIGHT_TYPE_KEYBOARD = 1
};

/** @brief Type backlight_props. */
struct backlight_props {
  /** @brief Field brightness. */
  uint32_t brightness;
  /** @brief Field nlevels. */
  uint32_t nlevels;
  /** @brief Field levels. */
  uint32_t levels[BACKLIGHTMAXLEVELS];
};

/** @brief Type backlight_info. */
struct backlight_info {
  /** @brief Field type. */
  enum backlight_info_type type;
  /** @brief Field name. */
  char name[BACKLIGHT_MAX_INFO];
};

/** @brief Macro BACKLIGHTGETSTATUS. */
#define BACKLIGHTGETSTATUS _IOWR('B', 0, struct backlight_props)
/** @brief Macro BACKLIGHTUPDATESTATUS. */
#define BACKLIGHTUPDATESTATUS _IOWR('B', 1, struct backlight_props)
/** @brief Macro BACKLIGHTGETINFO. */
#define BACKLIGHTGETINFO _IOWR('B', 2, struct backlight_info)

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_BACKLIGHT_H */
