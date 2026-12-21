/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <cam/scsi/scsi_sa.h> */
#ifndef CAM_SCSI_SCSI_SA_H
#define CAM_SCSI_SCSI_SA_H

/**
 * @file scsi_sa.h
 * @brief FreeBSD CAM SCSI sequential access (<cam/scsi/scsi_sa.h>) header stub.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<cam/scsi/scsi_sa.h>`).
 */

/* clang-format off */
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro SA_CTRL_DP_REED_SOLOMON. */
#define SA_CTRL_DP_REED_SOLOMON 1
/** @brief Macro SA_CTRL_DP_METHOD_MAX. */
#define SA_CTRL_DP_METHOD_MAX 0xff
/** @brief Macro SA_CTRL_DP_RS_LENGTH. */
#define SA_CTRL_DP_RS_LENGTH 4
/** @brief Macro SA_CTRL_DP_PI_LENGTH_MASK. */
#define SA_CTRL_DP_PI_LENGTH_MASK 0x3f

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* CAM_SCSI_SCSI_SA_H */
