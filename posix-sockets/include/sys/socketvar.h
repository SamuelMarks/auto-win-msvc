/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/socketvar.h> */
#ifndef SYS_SOCKETVAR_H
#define SYS_SOCKETVAR_H

/**
 * @file socketvar.h
 * @brief FreeBSD kernel socket structures (<sys/socketvar.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/socketvar.h>`).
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

#ifndef _KVADDR_T_DEFINED
#define _KVADDR_T_DEFINED
/** @brief Typedef kvaddr_t. */
typedef uint64_t kvaddr_t;
/** @brief Typedef ksize_t. */
typedef uint64_t ksize_t;
#endif

/** @brief Type xsockbuf. */
struct xsockbuf {
  /** @brief Field sb_cc. */
  unsigned int sb_cc;
  /** @brief Field sb_hiwat. */
  unsigned int sb_hiwat;
  /** @brief Field sb_mbcnt. */
  unsigned int sb_mbcnt;
  /** @brief Field sb_mcnt. */
  unsigned int sb_mcnt;
  /** @brief Field sb_ccnt. */
  unsigned int sb_ccnt;
  /** @brief Field sb_mbmax. */
  unsigned int sb_mbmax;
  /** @brief Field sb_lowat. */
  int sb_lowat;
  /** @brief Field sb_timeo. */
  int sb_timeo;
  /** @brief Field sb_flags. */
  short sb_flags;
};

/** @brief Type xsocket. */
struct xsocket {
  /** @brief Field xso_len. */
  size_t xso_len;
  /** @brief Field xso_so. */
  kvaddr_t xso_so;
  /** @brief Field so_type. */
  short so_type;
  /** @brief Field so_options. */
  short so_options;
  /** @brief Field so_linger. */
  short so_linger;
  /** @brief Field so_state. */
  short so_state;
  /** @brief Field so_pcb. */
  kvaddr_t so_pcb;
  /** @brief Field xso_protocol. */
  int xso_protocol;
  /** @brief Field xso_family. */
  int xso_family;
  /** @brief Field so_qlen. */
  unsigned int so_qlen;
  /** @brief Field so_incqlen. */
  unsigned int so_incqlen;
  /** @brief Field so_qlimit. */
  unsigned int so_qlimit;
  /** @brief Field so_timeo. */
  short so_timeo;
  /** @brief Field so_error. */
  unsigned short so_error;
  /** @brief Field so_pgid. */
  pid_t so_pgid;
  /** @brief Field so_oobmark. */
  unsigned long so_oobmark;
  /** @brief Field so_rcv. */
  struct xsockbuf so_rcv;
  /** @brief Field so_snd. */
  struct xsockbuf so_snd;
  /** @brief Field so_uid. */
  uid_t so_uid;
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_SOCKETVAR_H */
