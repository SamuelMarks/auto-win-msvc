/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <netinet/tcp_fsm.h> */
#ifndef NETINET_TCP_FSM_H
#define NETINET_TCP_FSM_H

/**
 * @file tcp_fsm.h
 * @brief BSD TCP finite state machine constants (<netinet/tcp_fsm.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<netinet/tcp_fsm.h>`).
 */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro TCPS_CLOSED. */
#define TCPS_CLOSED 0
/** @brief Macro TCPS_LISTEN. */
#define TCPS_LISTEN 1
/** @brief Macro TCPS_SYN_SENT. */
#define TCPS_SYN_SENT 2
/** @brief Macro TCPS_SYN_RECEIVED. */
#define TCPS_SYN_RECEIVED 3
/** @brief Macro TCPS_ESTABLISHED. */
#define TCPS_ESTABLISHED 4
/** @brief Macro TCPS_CLOSE_WAIT. */
#define TCPS_CLOSE_WAIT 5
/** @brief Macro TCPS_FIN_WAIT_1. */
#define TCPS_FIN_WAIT_1 6
/** @brief Macro TCPS_CLOSING. */
#define TCPS_CLOSING 7
/** @brief Macro TCPS_LAST_ACK. */
#define TCPS_LAST_ACK 8
/** @brief Macro TCPS_FIN_WAIT_2. */
#define TCPS_FIN_WAIT_2 9
/** @brief Macro TCPS_TIME_WAIT. */
#define TCPS_TIME_WAIT 10

/** @brief Macro TCP_NSTATES. */
#define TCP_NSTATES 11

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* NETINET_TCP_FSM_H */
