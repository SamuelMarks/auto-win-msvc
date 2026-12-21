/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/protosw.h> */
#ifndef SYS_PROTOSW_H
#define SYS_PROTOSW_H

/**
 * @file protosw.h
 * @brief BSD protocol switch table (<sys/protosw.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/protosw.h>`).
 */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro PR_ATOMIC. */
#define PR_ATOMIC 0x01
/** @brief Macro PR_ADDR. */
#define PR_ADDR 0x02
/** @brief Macro PR_CONNREQUIRED. */
#define PR_CONNREQUIRED 0x04
/** @brief Macro PR_WANTRCVD. */
#define PR_WANTRCVD 0x08
/** @brief Macro PR_RIGHTS. */
#define PR_RIGHTS 0x10

/** @brief Type protosw. */
struct protosw {
  /** @brief Field pr_type. */
  short pr_type;
  /** @brief Field pr_domain. */
  struct domain *pr_domain;
  /** @brief Field pr_protocol. */
  short pr_protocol;
  /** @brief Field pr_flags. */
  short pr_flags;
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_PROTOSW_H */
