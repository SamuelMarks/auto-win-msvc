/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <netinet/tcp_var.h> */
#ifndef NETINET_TCP_VAR_H
#define NETINET_TCP_VAR_H

/**
 * @file tcp_var.h
 * @brief FreeBSD kernel TCP variables and statistics (<netinet/tcp_var.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<netinet/tcp_var.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <netinet/in_pcb.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Type xtcpcb. */
struct xtcpcb {
  /** @brief Field xt_len. */
  size_t xt_len;
  /** @brief Field xt_inp. */
  struct xinpcb xt_inp;
  /** @brief Field t_state. */
  int t_state;
  /** @brief Field t_flags. */
  unsigned int t_flags;
  /** @brief Field t_sndzerowin. */
  int32_t t_sndzerowin;
  /** @brief Field t_rcvtime. */
  uint32_t t_rcvtime;
  /** @brief Field t_starttime. */
  uint32_t t_starttime;
  /** @brief Field t_rtttime. */
  uint32_t t_rtttime;
  /** @brief Field snd_max. */
  uint32_t snd_max;
  /** @brief Field snd_nxt. */
  uint32_t snd_nxt;
  /** @brief Field snd_up. */
  uint32_t snd_up;
  /** @brief Field snd_wnd. */
  uint32_t snd_wnd;
  /** @brief Field snd_cwnd. */
  uint32_t snd_cwnd;
  /** @brief Field snd_ssthresh. */
  uint32_t snd_ssthresh;
  /** @brief Field rcv_wnd. */
  uint32_t rcv_wnd;
  /** @brief Field rcv_nxt. */
  uint32_t rcv_nxt;
  /** @brief Field rcv_up. */
  uint32_t rcv_up;
  /** @brief Field t_maxseg. */
  uint32_t t_maxseg;
};

/** @brief Type tcpstat. */
struct tcpstat {
  /** @brief Field tcps_connattempt. */
  uint64_t tcps_connattempt;
  /** @brief Field tcps_accepts. */
  uint64_t tcps_accepts;
  /** @brief Field tcps_connects. */
  uint64_t tcps_connects;
  /** @brief Field tcps_drops. */
  uint64_t tcps_drops;
  /** @brief Field tcps_sndtotal. */
  uint64_t tcps_sndtotal;
  /** @brief Field tcps_rcvtotal. */
  uint64_t tcps_rcvtotal;
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* NETINET_TCP_VAR_H */
