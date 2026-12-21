/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <cam/cam.h> */
#ifndef BSD_CAM_CAM_H
#define BSD_CAM_CAM_H

/**
 * @file cam.h
 * @brief FreeBSD Common Access Method (CAM) SCSI/ATA subsystem (<cam/cam.h>)
 * polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<cam/cam.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <stddef.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro CAM_REQ_INPROG. */
#define CAM_REQ_INPROG 0x00
/** @brief Macro CAM_REQ_CMP. */
#define CAM_REQ_CMP 0x01
/** @brief Macro CAM_REQ_ABORTED. */
#define CAM_REQ_ABORTED 0x02
/** @brief Macro CAM_REQ_CMP_ERR. */
#define CAM_REQ_CMP_ERR 0x04
/** @brief Macro CAM_STATUS_MASK. */
#define CAM_STATUS_MASK 0x3f
/** @brief Macro CAM_DEV_POS_NONE. */
#define CAM_DEV_POS_NONE 0x000
/** @brief Macro CAM_DEV_POS_BUS. */
#define CAM_DEV_POS_BUS 0x001
/** @brief Macro CAM_DEV_POS_TARGET. */
#define CAM_DEV_POS_TARGET 0x002
/** @brief Macro CAM_DEV_POS_LUN. */
#define CAM_DEV_POS_LUN 0x004
/** @brief Macro CAM_ERRBUF_SIZE. */
#define CAM_ERRBUF_SIZE 2048

/** @brief Typedef path_id_t. */
typedef unsigned int path_id_t;
/** @brief Typedef target_id_t. */
typedef unsigned int target_id_t;
/** @brief Typedef lun_id_t. */
typedef uint64_t lun_id_t;
/** @brief Type ccb_hdr. */
struct ccb_hdr {
  /** @brief Field status. */
  uint32_t status;
  /** @brief Field path_id. */
  path_id_t path_id;
  /** @brief Field target_id. */
  target_id_t target_id;
  /** @brief Field target_lun. */
  lun_id_t target_lun;
};

/** @brief Opaque CAM device handle structure. */
struct cam_device {
  /** @brief Field device_path. */
  char device_path[256];
  /** @brief Field given_dev_name. */
  char given_dev_name[64];
  /** @brief Field given_unit_number. */
  uint32_t given_unit_number;
  /** @brief Field device_name. */
  char device_name[64];
  /** @brief Field dev_unit_num. */
  uint32_t dev_unit_num;
  /** @brief Field path_id. */
  path_id_t path_id;
  /** @brief Field target_id. */
  target_id_t target_id;
  /** @brief Field target_lun. */
  lun_id_t target_lun;
  /** @brief Field fd. */
  int fd;
};

/**
 * @brief Function cam_open_device.
 * @param path Parameter path.
 * @param flags Parameter flags.
 * @return Resulting status or value.
 */
struct cam_device *cam_open_device(const char *path, int flags);
/**
 * @brief Function cam_open_spec_device.
 * @param dev_name Parameter dev_name.
 * @param unit Parameter unit.
 * @param flags Parameter flags.
 * @param device Parameter device.
 * @return Resulting status or value.
 */
struct cam_device *cam_open_spec_device(const char *dev_name, int unit,
                                        int flags, struct cam_device *device);
/**
 * @brief Function cam_close_device.
 * @param dev Parameter dev.
 */
void cam_close_device(struct cam_device *dev);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_CAM_CAM_H */
