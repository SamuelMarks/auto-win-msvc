/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <cam/cam_ccb.h> */
#ifndef CAM_CAM_CCB_H
#define CAM_CAM_CCB_H

/**
 * @file cam_ccb.h
 * @brief FreeBSD CAM Common Control Block (<cam/cam_ccb.h>) header stub.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<cam/cam_ccb.h>`).
 */

/* clang-format off */
#include <cam/cam.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Type ccb. */
union ccb {
  /** @brief Field ccb_h. */
  struct ccb_hdr ccb_h;
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* CAM_CAM_CCB_H */
