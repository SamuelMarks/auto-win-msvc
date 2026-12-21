/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/rctl.h> */
#ifndef SYS_RCTL_H
#define SYS_RCTL_H

/**
 * @file rctl.h
 * @brief FreeBSD resource limits (<sys/rctl.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/rctl.h>`).
 */

/* clang-format off */
#include <stddef.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Function rctl_get_racct.
 * @param inbufp Parameter inbufp.
 * @param inbuflen Parameter inbuflen.
 * @param outbufp Parameter outbufp.
 * @param outbuflen Parameter outbuflen.
 * @return Resulting status or value.
 */
int rctl_get_racct(const char *inbufp, size_t inbuflen, char *outbufp,
                   size_t outbuflen);
/**
 * @brief Function rctl_get_rules.
 * @param inbufp Parameter inbufp.
 * @param inbuflen Parameter inbuflen.
 * @param outbufp Parameter outbufp.
 * @param outbuflen Parameter outbuflen.
 * @return Resulting status or value.
 */
int rctl_get_rules(const char *inbufp, size_t inbuflen, char *outbufp,
                   size_t outbuflen);
/**
 * @brief Function rctl_get_limits.
 * @param inbufp Parameter inbufp.
 * @param inbuflen Parameter inbuflen.
 * @param outbufp Parameter outbufp.
 * @param outbuflen Parameter outbuflen.
 * @return Resulting status or value.
 */
int rctl_get_limits(const char *inbufp, size_t inbuflen, char *outbufp,
                    size_t outbuflen);
/**
 * @brief Function rctl_add_rule.
 * @param inbufp Parameter inbufp.
 * @param inbuflen Parameter inbuflen.
 * @param outbufp Parameter outbufp.
 * @param outbuflen Parameter outbuflen.
 * @return Resulting status or value.
 */
int rctl_add_rule(const char *inbufp, size_t inbuflen, char *outbufp,
                  size_t outbuflen);
/**
 * @brief Function rctl_remove_rule.
 * @param inbufp Parameter inbufp.
 * @param inbuflen Parameter inbuflen.
 * @param outbufp Parameter outbufp.
 * @param outbuflen Parameter outbuflen.
 * @return Resulting status or value.
 */
int rctl_remove_rule(const char *inbufp, size_t inbuflen, char *outbufp,
                     size_t outbuflen);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_RCTL_H */
