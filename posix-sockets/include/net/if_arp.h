/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <net/if_arp.h> */
#ifndef NET_IF_ARP_H
#define NET_IF_ARP_H

/**
 * @file if_arp.h
 * @brief BSD Address Resolution Protocol (<net/if_arp.h>) definitions.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<net/if_arp.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <sys/socket.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro ARPHRD_ETHER. */
#define ARPHRD_ETHER 1
/** @brief Macro ARPHRD_IEEE802. */
#define ARPHRD_IEEE802 6
/** @brief Macro ARPHRD_FRELAY. */
#define ARPHRD_FRELAY 15
/** @brief Macro ARPHRD_IEEE1394. */
#define ARPHRD_IEEE1394 24

/** @brief Macro ARPOP_REQUEST. */
#define ARPOP_REQUEST 1
/** @brief Macro ARPOP_REPLY. */
#define ARPOP_REPLY 2
/** @brief Macro ARPOP_REVREQUEST. */
#define ARPOP_REVREQUEST 3
/** @brief Macro ARPOP_REVREPLY. */
#define ARPOP_REVREPLY 4

/** @brief Type arphdr. */
struct arphdr {
  /** @brief Field ar_hrd. */
  unsigned short ar_hrd;
  /** @brief Field ar_pro. */
  unsigned short ar_pro;
  /** @brief Field ar_hln. */
  unsigned char ar_hln;
  /** @brief Field ar_pln. */
  unsigned char ar_pln;
  /** @brief Field ar_op. */
  unsigned short ar_op;
};

/** @brief Type arpreq. */
struct arpreq {
  /** @brief Field arp_pa. */
  struct sockaddr arp_pa;
  /** @brief Field arp_ha. */
  struct sockaddr arp_ha;
  /** @brief Field arp_flags. */
  int arp_flags;
};

/** @brief Macro ATF_INUSE. */
#define ATF_INUSE 0x01
/** @brief Macro ATF_COM. */
#define ATF_COM 0x02
/** @brief Macro ATF_PERM. */
#define ATF_PERM 0x04
/** @brief Macro ATF_PUBL. */
#define ATF_PUBL 0x08
/** @brief Macro ATF_USETRAILERS. */
#define ATF_USETRAILERS 0x10

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* NET_IF_ARP_H */
