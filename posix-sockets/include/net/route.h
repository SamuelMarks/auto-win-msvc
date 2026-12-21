/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <net/route.h> */
#ifndef NET_ROUTE_H
#define NET_ROUTE_H

/**
 * @file route.h
 * @brief BSD kernel routing table (<net/route.h>) definitions.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<net/route.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <sys/socket.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro RTF_UP. */
#define RTF_UP 0x1
/** @brief Macro RTF_GATEWAY. */
#define RTF_GATEWAY 0x2
/** @brief Macro RTF_HOST. */
#define RTF_HOST 0x4
/** @brief Macro RTF_REJECT. */
#define RTF_REJECT 0x8
/** @brief Macro RTF_DYNAMIC. */
#define RTF_DYNAMIC 0x10
/** @brief Macro RTF_MODIFIED. */
#define RTF_MODIFIED 0x20
/** @brief Macro RTF_DONE. */
#define RTF_DONE 0x40
/** @brief Macro RTF_STATIC. */
#define RTF_STATIC 0x800
/** @brief Macro RTF_BLACKHOLE. */
#define RTF_BLACKHOLE 0x1000

/** @brief Macro RTM_VERSION. */
#define RTM_VERSION 5
/** @brief Macro RTM_ADD. */
#define RTM_ADD 0x1
/** @brief Macro RTM_DELETE. */
#define RTM_DELETE 0x2
/** @brief Macro RTM_CHANGE. */
#define RTM_CHANGE 0x3
/** @brief Macro RTM_GET. */
#define RTM_GET 0x4
/** @brief Macro RTM_LOSING. */
#define RTM_LOSING 0x5
/** @brief Macro RTM_REDIRECT. */
#define RTM_REDIRECT 0x6
/** @brief Macro RTM_MISS. */
#define RTM_MISS 0x7
/** @brief Macro RTM_IFINFO. */
#define RTM_IFINFO 0xe
/** @brief Macro RTM_NEWADDR. */
#define RTM_NEWADDR 0xc
/** @brief Macro RTM_DELADDR. */
#define RTM_DELADDR 0xd

/** @brief Macro RTA_DST. */
#define RTA_DST 0x1
/** @brief Macro RTA_GATEWAY. */
#define RTA_GATEWAY 0x2
/** @brief Macro RTA_NETMASK. */
#define RTA_NETMASK 0x4
/** @brief Macro RTA_GENMASK. */
#define RTA_GENMASK 0x8
/** @brief Macro RTA_IFP. */
#define RTA_IFP 0x10
/** @brief Macro RTA_IFA. */
#define RTA_IFA 0x20
/** @brief Macro RTA_AUTHOR. */
#define RTA_AUTHOR 0x40
/** @brief Macro RTA_BRD. */
#define RTA_BRD 0x80

/** @brief Macro RTAX_DST. */
#define RTAX_DST 0
/** @brief Macro RTAX_GATEWAY. */
#define RTAX_GATEWAY 1
/** @brief Macro RTAX_NETMASK. */
#define RTAX_NETMASK 2
/** @brief Macro RTAX_GENMASK. */
#define RTAX_GENMASK 3
/** @brief Macro RTAX_IFP. */
#define RTAX_IFP 4
/** @brief Macro RTAX_IFA. */
#define RTAX_IFA 5
/** @brief Macro RTAX_AUTHOR. */
#define RTAX_AUTHOR 6
/** @brief Macro RTAX_BRD. */
#define RTAX_BRD 7
/** @brief Macro RTAX_MAX. */
#define RTAX_MAX 8

/** @brief Type rt_metrics. */
struct rt_metrics {
  /** @brief Field rmx_locks. */
  unsigned long rmx_locks;
  /** @brief Field rmx_mtu. */
  unsigned long rmx_mtu;
  /** @brief Field rmx_hopcount. */
  unsigned long rmx_hopcount;
  /** @brief Field rmx_expire. */
  unsigned long rmx_expire;
  /** @brief Field rmx_recvpipe. */
  unsigned long rmx_recvpipe;
  /** @brief Field rmx_sendpipe. */
  unsigned long rmx_sendpipe;
  /** @brief Field rmx_ssthresh. */
  unsigned long rmx_ssthresh;
  /** @brief Field rmx_rtt. */
  unsigned long rmx_rtt;
  /** @brief Field rmx_rttvar. */
  unsigned long rmx_rttvar;
  /** @brief Field rmx_pksent. */
  unsigned long rmx_pksent;
  /** @brief Field rmx_weight. */
  unsigned long rmx_weight;
  /** @brief Field rmx_nhidx. */
  unsigned long rmx_nhidx;
  /** @brief Field rmx_filler. */
  unsigned long rmx_filler[2];
};

/** @brief Type rt_msghdr. */
struct rt_msghdr {
  /** @brief Field rtm_msglen. */
  unsigned short rtm_msglen;
  /** @brief Field rtm_version. */
  unsigned char rtm_version;
  /** @brief Field rtm_type. */
  unsigned char rtm_type;
  /** @brief Field rtm_index. */
  unsigned short rtm_index;
  /** @brief Field rtm_flags. */
  int rtm_flags;
  /** @brief Field rtm_addrs. */
  int rtm_addrs;
  /** @brief Field rtm_pid. */
  pid_t rtm_pid;
  /** @brief Field rtm_seq. */
  int rtm_seq;
  /** @brief Field rtm_errno. */
  int rtm_errno;
  /** @brief Field rtm_fmask. */
  int rtm_fmask;
  /** @brief Field rtm_inits. */
  unsigned long rtm_inits;
  /** @brief Field rtm_rmx. */
  struct rt_metrics rtm_rmx;
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* NET_ROUTE_H */
