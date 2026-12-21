/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/priority.h> */
#ifndef SYS_PRIORITY_H
#define SYS_PRIORITY_H

/**
 * @file priority.h
 * @brief FreeBSD scheduler priority class definitions (<sys/priority.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/priority.h>`).
 */

/* clang-format off */
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro PRI_ITHD. */
#define PRI_ITHD 1
/** @brief Macro PRI_REALTIME. */
#define PRI_REALTIME 2
/** @brief Macro PRI_TIMESHARE. */
#define PRI_TIMESHARE 3
/** @brief Macro PRI_IDLE. */
#define PRI_IDLE 4
/** @brief Macro PRI_FIFO_BIT. */
#define PRI_FIFO_BIT 8
/** @brief Macro PRI_FIFO. */
#define PRI_FIFO (PRI_FIFO_BIT | PRI_REALTIME)
/**
 * @brief Macro PRI_BASE.
 * @param P Macro parameter P.
 */
#define PRI_BASE(P) ((P) & ~PRI_FIFO_BIT)
/**
 * @brief Macro PRI_IS_REALTIME.
 * @param P Macro parameter P.
 */
#define PRI_IS_REALTIME(P) (PRI_BASE(P) == PRI_REALTIME)
/**
 * @brief Macro PRI_NEED_RR.
 * @param P Macro parameter P.
 */
#define PRI_NEED_RR(P) ((P) != PRI_FIFO)
/** @brief Macro PRI_MIN. */
#define PRI_MIN 0
/** @brief Macro PRI_MAX. */
#define PRI_MAX 255
/** @brief Macro PRI_MIN_ITHD. */
#define PRI_MIN_ITHD 0
/** @brief Macro PRI_MIN_REALTIME. */
#define PRI_MIN_REALTIME 8
/** @brief Macro PRI_MIN_KERN. */
#define PRI_MIN_KERN 40
/** @brief Macro PZERO. */
#define PZERO (PRI_MIN_KERN + 5)
/** @brief Macro PRI_MIN_TIMESHARE. */
#define PRI_MIN_TIMESHARE 56
/** @brief Macro PUSER. */
#define PUSER PRI_MIN_TIMESHARE
/** @brief Macro PRI_MIN_IDLE. */
#define PRI_MIN_IDLE 224

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_PRIORITY_H */
