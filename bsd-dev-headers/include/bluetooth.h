/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <bluetooth.h> */
#ifndef BSD_BLUETOOTH_H
#define BSD_BLUETOOTH_H

/**
 * @file bluetooth.h
 * @brief FreeBSD Bluetooth userland library (<bluetooth.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<bluetooth.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#if defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <netdb.h>
#include <sys/socket.h>
#endif
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* ABI_INCOMPATIBLE(CONSTANT_VALUE): FreeBSD AF_BLUETOOTH (36) differs from
 * Winsock AF_BTH (32). */
/* ABI_INCOMPATIBLE(STRUCT_LAYOUT): bdaddr_t uses packed struct fbsd_bdaddr tag
 * on Windows/DOS to avoid colliding with Windows Bluetooth SDK headers. */
#ifndef AF_BLUETOOTH
/** @brief Macro AF_BLUETOOTH. */
#define AF_BLUETOOTH 36
#endif
#ifndef PF_BLUETOOTH
/** @brief Macro PF_BLUETOOTH. */
#define PF_BLUETOOTH AF_BLUETOOTH
#endif

/** @brief Macro BLUETOOTH_PROTO_HCI. */
#define BLUETOOTH_PROTO_HCI 134
/** @brief Macro BLUETOOTH_PROTO_L2CAP. */
#define BLUETOOTH_PROTO_L2CAP 135
/** @brief Macro BLUETOOTH_PROTO_RFCOMM. */
#define BLUETOOTH_PROTO_RFCOMM 136
/** @brief Macro BLUETOOTH_PROTO_SCO. */
#define BLUETOOTH_PROTO_SCO 137

#if defined(_MSC_VER) || defined(__WATCOMC__)
#pragma pack(push, 1)
#endif
/** @brief Type fbsd_bdaddr. */
struct fbsd_bdaddr {
  /** @brief Field b. */
  uint8_t b[6];
};
#if defined(_MSC_VER) || defined(__WATCOMC__)
#pragma pack(pop)
#endif
/** @brief Typedef bdaddr_t. */
typedef struct fbsd_bdaddr bdaddr_t;
/** @brief Typedef bdaddr_p. */
typedef bdaddr_t *bdaddr_p;

/** @brief Macro NG_HCI_BDADDR_ANY. */
#define NG_HCI_BDADDR_ANY ((const bdaddr_t *)&fbsd_bt_addr_any)
extern const bdaddr_t fbsd_bt_addr_any;

/** @brief Type sockaddr_rfcomm. */
struct sockaddr_rfcomm {
  /** @brief Field rfcomm_len. */
  uint8_t rfcomm_len;
  /** @brief Field rfcomm_family. */
  uint8_t rfcomm_family;
  /** @brief Field rfcomm_bdaddr. */
  bdaddr_t rfcomm_bdaddr;
  /** @brief Field rfcomm_channel. */
  uint8_t rfcomm_channel;
};

/**
 * @brief Parse colon-separated Bluetooth address string into bdaddr_t.
 * @param str Parameter str.
 * @param ba Parameter ba.
 * @return Resulting status or value.
 */
int bt_aton(const char *str, bdaddr_t *ba);
/**
 * @brief Format bdaddr_t into colon-separated Bluetooth address string.
 * @param ba Parameter ba.
 * @param str Parameter str.
 * @return Resulting status or value.
 */
const char *bt_ntoa(const bdaddr_t *ba, char *str);
/**
 * @brief Look up Bluetooth host entry by name.
 * @param name Parameter name.
 * @return Resulting status or value.
 */
struct hostent *bt_gethostbyname(const char *name);
/**
 * @brief Look up Bluetooth host entry by address.
 * @param addr Parameter addr.
 * @param len Parameter len.
 * @param type Parameter type.
 * @return Resulting status or value.
 */
struct hostent *bt_gethostbyaddr(const char *addr, int len, int type);
/**
 * @brief Look up Bluetooth protocol entry by name.
 * @param name Parameter name.
 * @return Resulting status or value.
 */
struct protoent *bt_getprotobyname(const char *name);
/**
 * @brief Look up Bluetooth protocol entry by protocol number.
 * @param proto Parameter proto.
 * @return Resulting status or value.
 */
struct protoent *bt_getprotobynumber(int proto);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_BLUETOOTH_H */
