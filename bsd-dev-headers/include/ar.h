/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <ar.h> */
#ifndef BSD_AR_H
#define BSD_AR_H

/**
 * @file ar.h
 * @brief BSD/SVR4 archive file format (<ar.h>) definitions.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<ar.h>`).
 */

/* clang-format off */
#include <sys/cdefs.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro OARMAG1. */
#define OARMAG1 0177555
/** @brief Macro OARMAG2. */
#define OARMAG2 0177545
/** @brief Macro ARMAG. */
#define ARMAG "!<arch>\n"
/** @brief Macro SARMAG. */
#define SARMAG 8
/** @brief Macro AR_EFMT1. */
#define AR_EFMT1 "#1/"
/** @brief Macro ARFMAG. */
#define ARFMAG "`\n"

/** @brief Archive member header structure. */
struct ar_hdr {
  /** @brief Field ar_name. */
  char ar_name[16];
  /** @brief Field ar_date. */
  char ar_date[12];
  /** @brief Field ar_uid. */
  char ar_uid[6];
  /** @brief Field ar_gid. */
  char ar_gid[6];
  /** @brief Field ar_mode. */
  char ar_mode[8];
  /** @brief Field ar_size. */
  char ar_size[10];
  /** @brief Field ar_fmag. */
  char ar_fmag[2];
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_AR_H */
