/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sdp.h> */
#ifndef BSD_SDP_H
#define BSD_SDP_H

/**
 * @file sdp.h
 * @brief FreeBSD Bluetooth Service Discovery Protocol (<sdp.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sdp.h>`).
 */

/* clang-format off */
#include <bluetooth.h>
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef ENOATTR
/** @brief Macro ENOATTR. */
#define ENOATTR 87
#endif

/** @brief Macro SDP_SERVICE_CLASS_LAN_ACCESS_USING_PPP. */
#define SDP_SERVICE_CLASS_LAN_ACCESS_USING_PPP 0x1102
/** @brief Macro SDP_SERVICE_CLASS_DIALUP_NETWORKING. */
#define SDP_SERVICE_CLASS_DIALUP_NETWORKING 0x1103
/** @brief Macro SDP_SERVICE_CLASS_SERIAL_PORT. */
#define SDP_SERVICE_CLASS_SERIAL_PORT 0x1101
/** @brief Macro SDP_SERVICE_CLASS_FAX. */
#define SDP_SERVICE_CLASS_FAX 0x1111

/** @brief Macro SDP_UUID_PROTOCOL_L2CAP. */
#define SDP_UUID_PROTOCOL_L2CAP 0x0100
/** @brief Macro SDP_UUID_PROTOCOL_RFCOMM. */
#define SDP_UUID_PROTOCOL_RFCOMM 0x0003

/** @brief Macro SDP_ATTR_INVALID. */
#define SDP_ATTR_INVALID 0x00
/** @brief Macro SDP_ATTR_OK. */
#define SDP_ATTR_OK 0x01
/** @brief Macro SDP_ATTR_TRUNCATED. */
#define SDP_ATTR_TRUNCATED 0x02
/** @brief Macro SDP_ATTR_PROTOCOL_DESCRIPTOR_LIST. */
#define SDP_ATTR_PROTOCOL_DESCRIPTOR_LIST 0x0004
/**
 * @brief Macro SDP_ATTR_RANGE.
 * @param lo Macro parameter lo.
 * @param hi Macro parameter hi.
 */
#define SDP_ATTR_RANGE(lo, hi)                                                 \
  (((uint32_t)(uint16_t)(lo) << 16) | ((uint16_t)(hi)))

/** @brief Macro SDP_DATA_NIL. */
#define SDP_DATA_NIL 0x00
/** @brief Macro SDP_DATA_UINT8. */
#define SDP_DATA_UINT8 0x08
/** @brief Macro SDP_DATA_UINT16. */
#define SDP_DATA_UINT16 0x09
/** @brief Macro SDP_DATA_UINT32. */
#define SDP_DATA_UINT32 0x0A
/** @brief Macro SDP_DATA_UUID16. */
#define SDP_DATA_UUID16 0x19
/** @brief Macro SDP_DATA_UUID32. */
#define SDP_DATA_UUID32 0x1A
/** @brief Macro SDP_DATA_UUID128. */
#define SDP_DATA_UUID128 0x1C
/** @brief Macro SDP_DATA_SEQ8. */
#define SDP_DATA_SEQ8 0x35
/** @brief Macro SDP_DATA_SEQ16. */
#define SDP_DATA_SEQ16 0x36
/** @brief Macro SDP_DATA_SEQ32. */
#define SDP_DATA_SEQ32 0x37
/** @brief Macro SDP_DATA_ALT8. */
#define SDP_DATA_ALT8 0x3D
/** @brief Macro SDP_DATA_ALT16. */
#define SDP_DATA_ALT16 0x3E
/** @brief Macro SDP_DATA_ALT32. */
#define SDP_DATA_ALT32 0x3F

/**
 * @brief Macro SDP_GET8.
 * @param b Macro parameter b.
 * @param cp Macro parameter cp.
 */
#define SDP_GET8(b, cp)                                                        \
  do {                                                                         \
    (b) = *(const uint8_t *)(cp);                                              \
    (cp) += 1;                                                                 \
  } while (0)
/**
 * @brief Macro SDP_GET16.
 * @param s Macro parameter s.
 * @param cp Macro parameter cp.
 */
#define SDP_GET16(s, cp)                                                       \
  do {                                                                         \
    const uint8_t *_p = (const uint8_t *)(cp);                                 \
    (s) = ((uint16_t)_p[0] << 8) | _p[1];                                      \
    (cp) += 2;                                                                 \
  } while (0)
/**
 * @brief Macro SDP_GET32.
 * @param l Macro parameter l.
 * @param cp Macro parameter cp.
 */
#define SDP_GET32(l, cp)                                                       \
  do {                                                                         \
    const uint8_t *_p = (const uint8_t *)(cp);                                 \
    (l) = ((uint32_t)_p[0] << 24) | ((uint32_t)_p[1] << 16) |                  \
          ((uint32_t)_p[2] << 8) | _p[3];                                      \
    (cp) += 4;                                                                 \
  } while (0)

/** @brief Type sdp_attr. */
typedef struct sdp_attr {
  /** @brief Field flags. */
  uint16_t flags;
  /** @brief Field attr. */
  uint16_t attr;
  /** @brief Field vlen. */
  uint32_t vlen;
  /** @brief Field value. */
  uint8_t *value;
} sdp_attr_t;

/** @brief Type sdp_sp_profile. */
struct sdp_sp_profile {
  /** @brief Field server_channel. */
  uint8_t server_channel;
  /** @brief Field reserved. */
  uint8_t reserved[3];
};
/** @brief Typedef sdp_sp_profile_t. */
typedef struct sdp_sp_profile sdp_sp_profile_t;

/** @brief Type sdp_lan_profile. */
struct sdp_lan_profile {
  /** @brief Field server_channel. */
  uint8_t server_channel;
  /** @brief Field load_factor. */
  uint8_t load_factor;
  /** @brief Field reserved. */
  uint8_t reserved;
  /** @brief Field net_ip_subnet_radius. */
  uint8_t net_ip_subnet_radius;
  /** @brief Field net_ip_subnet. */
  uint32_t net_ip_subnet;
};
/** @brief Typedef sdp_lan_profile_t. */
typedef struct sdp_lan_profile sdp_lan_profile_t;

/** @brief Type sdp_dun_profile. */
struct sdp_dun_profile {
  /** @brief Field server_channel. */
  uint8_t server_channel;
  /** @brief Field audio_feedback_support. */
  uint8_t audio_feedback_support;
  /** @brief Field reserved. */
  uint8_t reserved[2];
};
/** @brief Typedef sdp_dun_profile_t. */
typedef struct sdp_dun_profile sdp_dun_profile_t;

/** @brief Type sdp_ftrn_profile. */
struct sdp_ftrn_profile {
  /** @brief Field server_channel. */
  uint8_t server_channel;
  /** @brief Field reserved. */
  uint8_t reserved[3];
};
/** @brief Typedef sdp_ftrn_profile_t. */
typedef struct sdp_ftrn_profile sdp_ftrn_profile_t;

/**
 * @brief Open remote Bluetooth SDP session between local and remote bdaddr.
 * @param l Parameter l.
 * @param r Parameter r.
 * @return Resulting status or value.
 */
void *sdp_open(const bdaddr_t *l, const bdaddr_t *r);
/**
 * @brief Open local Bluetooth SDP control socket session.
 * @param control Parameter control.
 * @return Resulting status or value.
 */
void *sdp_open_local(const char *control);
/**
 * @brief Close an open Bluetooth SDP session handle.
 * @param xs Parameter xs.
 * @return Resulting status or value.
 */
int32_t sdp_close(void *xs);
/**
 * @brief Return last error code recorded on an SDP session handle.
 * @param xs Parameter xs.
 * @return Resulting status or value.
 */
int32_t sdp_error(void *xs);
/**
 * @brief Search remote or local SDP database for service attributes.
 * @param xss Parameter xss.
 * @param plen Parameter plen.
 * @param sp Parameter sp.
 * @param alen Parameter alen.
 * @param ap Parameter ap.
 * @param vlen Parameter vlen.
 * @param vp Parameter vp.
 * @return Resulting status or value.
 */
int32_t sdp_search(void *xss, uint32_t plen, const uint16_t *sp, uint32_t alen,
                   const uint32_t *ap, uint32_t vlen, sdp_attr_t *vp);
/**
 * @brief Register a Bluetooth service record with the local SDP server.
 * @param xss Parameter xss.
 * @param uuid Parameter uuid.
 * @param bdaddr Parameter bdaddr.
 * @param data Parameter data.
 * @param datalen Parameter datalen.
 * @param handle Parameter handle.
 * @return Resulting status or value.
 */
int32_t sdp_register_service(void *xss, uint16_t uuid, const bdaddr_t *bdaddr,
                             const uint8_t *data, uint32_t datalen,
                             uint32_t *handle);
/**
 * @brief Unregister a Bluetooth service record from the local SDP server.
 * @param xss Parameter xss.
 * @param handle Parameter handle.
 * @return Resulting status or value.
 */
int32_t sdp_unregister_service(void *xss, uint32_t handle);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_SDP_H */
