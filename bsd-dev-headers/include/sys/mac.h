/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/mac.h> */
#ifndef BSD_SYS_MAC_H
#define BSD_SYS_MAC_H

/**
 * @file mac.h
 * @brief FreeBSD Mandatory Access Control (<sys/mac.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/mac.h>`).
 */

/* clang-format off */
#include <sys/types.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Typedef mac_t. */
typedef struct mac *mac_t;

/**
 * @brief Function mac_prepare_process_label.
 * @param label Parameter label.
 * @return Resulting status or value.
 */
int mac_prepare_process_label(mac_t *label);
/**
 * @brief Function mac_get_proc.
 * @param label Parameter label.
 * @return Resulting status or value.
 */
int mac_get_proc(mac_t label);
/**
 * @brief Function mac_get_pid.
 * @param pid Parameter pid.
 * @param label Parameter label.
 * @return Resulting status or value.
 */
int mac_get_pid(pid_t pid, mac_t label);
/**
 * @brief Function mac_to_text.
 * @param label Parameter label.
 * @param text Parameter text.
 * @return Resulting status or value.
 */
int mac_to_text(mac_t label, char **text);
/**
 * @brief Function mac_free.
 * @param label Parameter label.
 * @return Resulting status or value.
 */
int mac_free(mac_t label);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_SYS_MAC_H */
