/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/domain.h> */
#ifndef SYS_DOMAIN_H
#define SYS_DOMAIN_H

/**
 * @file domain.h
 * @brief BSD communications domain structure (<sys/domain.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/domain.h>`).
 */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Type domain. */
struct domain {
  /** @brief Field dom_family. */
  int dom_family;
  /** @brief Field dom_name. */
  const char *dom_name;
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_DOMAIN_H */
