/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <net/if_types.h> */
#ifndef NET_IF_TYPES_H
#define NET_IF_TYPES_H

/**
 * @file if_types.h
 * @brief BSD network interface type constants (<net/if_types.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<net/if_types.h>`).
 */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro IFT_OTHER. */
#define IFT_OTHER 0x1
/** @brief Macro IFT_ETHER. */
#define IFT_ETHER 0x6
/** @brief Macro IFT_ISO88025. */
#define IFT_ISO88025 0x9
/** @brief Macro IFT_FDDI. */
#define IFT_FDDI 0xf
/** @brief Macro IFT_PPP. */
#define IFT_PPP 0x17
/** @brief Macro IFT_LOOP. */
#define IFT_LOOP 0x18
/** @brief Macro IFT_SLIP. */
#define IFT_SLIP 0x1c
/** @brief Macro IFT_PARA. */
#define IFT_PARA 0x22
/** @brief Macro IFT_PROPVIRTUAL. */
#define IFT_PROPVIRTUAL 0x35
/** @brief Macro IFT_IEEE1394. */
#define IFT_IEEE1394 0x90
/** @brief Macro IFT_L2VLAN. */
#define IFT_L2VLAN 0x87
/** @brief Macro IFT_BRIDGE. */
#define IFT_BRIDGE 0xd1

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* NET_IF_TYPES_H */
