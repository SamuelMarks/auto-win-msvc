/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <net/ethernet.h> */
#ifndef NET_ETHERNET_H
#define NET_ETHERNET_H

/**
 * @file ethernet.h
 * @brief BSD Ethernet frame and address definitions (<net/ethernet.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<net/ethernet.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro ETHER_ADDR_LEN. */
#define ETHER_ADDR_LEN 6
/** @brief Macro ETHER_TYPE_LEN. */
#define ETHER_TYPE_LEN 2
/** @brief Macro ETHER_CRC_LEN. */
#define ETHER_CRC_LEN 4
/** @brief Macro ETHER_HDR_LEN. */
#define ETHER_HDR_LEN (ETHER_ADDR_LEN * 2 + ETHER_TYPE_LEN)
/** @brief Macro ETHER_MIN_LEN. */
#define ETHER_MIN_LEN 64
/** @brief Macro ETHER_MAX_LEN. */
#define ETHER_MAX_LEN 1518
/** @brief Macro ETHERMTU. */
#define ETHERMTU (ETHER_MAX_LEN - ETHER_HDR_LEN - ETHER_CRC_LEN)

/** @brief Type ether_addr. */
struct ether_addr {
  /** @brief Field octet. */
  uint8_t octet[ETHER_ADDR_LEN];
};

/** @brief Type ether_header. */
struct ether_header {
  /** @brief Field ether_dhost. */
  uint8_t ether_dhost[ETHER_ADDR_LEN];
  /** @brief Field ether_shost. */
  uint8_t ether_shost[ETHER_ADDR_LEN];
  /** @brief Field ether_type. */
  uint16_t ether_type;
};

/** @brief Macro ETHERTYPE_IP. */
#define ETHERTYPE_IP 0x0800
/** @brief Macro ETHERTYPE_ARP. */
#define ETHERTYPE_ARP 0x0806
/** @brief Macro ETHERTYPE_REVARP. */
#define ETHERTYPE_REVARP 0x8035
/** @brief Macro ETHERTYPE_VLAN. */
#define ETHERTYPE_VLAN 0x8100
/** @brief Macro ETHERTYPE_IPV6. */
#define ETHERTYPE_IPV6 0x86dd
/** @brief Macro ETHERTYPE_LOOPBACK. */
#define ETHERTYPE_LOOPBACK 0x9000

/**
 * @brief Function ether_ntoa.
 * @param addr Parameter addr.
 * @return Resulting status or value.
 */
char *ether_ntoa(const struct ether_addr *addr);
/**
 * @brief Function ether_aton.
 * @param astr Parameter astr.
 * @return Resulting status or value.
 */
struct ether_addr *ether_aton(const char *astr);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* NET_ETHERNET_H */
