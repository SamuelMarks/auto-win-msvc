/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <netinet/udp_var.h> */
#ifndef NETINET_UDP_VAR_H
#define NETINET_UDP_VAR_H

/**
 * @file udp_var.h
 * @brief FreeBSD kernel UDP statistics (<netinet/udp_var.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<netinet/udp_var.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <netinet/udp.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Type udpstat. */
struct udpstat {
  /** @brief Field udps_ipackets. */
  uint64_t udps_ipackets;
  /** @brief Field udps_hdrops. */
  uint64_t udps_hdrops;
  /** @brief Field udps_badsum. */
  uint64_t udps_badsum;
  /** @brief Field udps_badlen. */
  uint64_t udps_badlen;
  /** @brief Field udps_noport. */
  uint64_t udps_noport;
  /** @brief Field udps_noportbcast. */
  uint64_t udps_noportbcast;
  /** @brief Field udps_fullsock. */
  uint64_t udps_fullsock;
  /** @brief Field udps_opackets. */
  uint64_t udps_opackets;
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* NETINET_UDP_VAR_H */
