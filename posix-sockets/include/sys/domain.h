#ifndef SYS_DOMAIN_H
#define SYS_DOMAIN_H

/**
 * @file domain.h
 * @brief BSD communications domain structure (<sys/domain.h>).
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
