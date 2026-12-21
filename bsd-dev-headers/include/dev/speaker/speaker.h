/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <dev/speaker/speaker.h> */
#ifndef DEV_SPEAKER_SPEAKER_H
#define DEV_SPEAKER_SPEAKER_H

/**
 * @file speaker.h
 * @brief FreeBSD PC speaker device ioctl definitions (<dev/speaker/speaker.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<dev/speaker/speaker.h>`).
 */

/* clang-format off */
#include <sys/ioccom.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Type tone_t. */
typedef struct {
  /** @brief Field frequency. */
  int frequency;
  /** @brief Field duration. */
  int duration;
} tone_t;

/** @brief Macro SPKRTONE. */
#define SPKRTONE _IOW('S', 1, tone_t)
/** @brief Macro SPKRTUNE. */
#define SPKRTUNE _IO('S', 2)

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* DEV_SPEAKER_SPEAKER_H */
