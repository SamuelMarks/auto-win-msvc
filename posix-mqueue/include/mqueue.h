/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <mqueue.h>
 */
#ifndef POSIX_MQUEUE_H
#define POSIX_MQUEUE_H

/**
 * @file mqueue.h
 * @brief POSIX <mqueue.h> passthrough on Linux/FreeBSD and portable polyfill on
 * macOS/Windows/DOS.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<mqueue.h>`).
 */

/* clang-format off */
#if (defined(__linux__) || defined(__FreeBSD__)) && (defined(__GNUC__) || defined(__clang__))
#if defined(__linux__) && defined(__unused)
#define _AWM_RESTORE_UNUSED 1
#undef __unused
#endif
#pragma GCC system_header
#include_next <mqueue.h>
#ifdef _AWM_RESTORE_UNUSED
#undef _AWM_RESTORE_UNUSED
#define __unused __attribute__((__unused__))
#endif
#else
#include <sys/types.h>
#include <fcntl.h>
#include <time.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if !((defined(__linux__) || defined(__FreeBSD__)) &&                          \
      (defined(__GNUC__) || defined(__clang__)))

/** @brief Typedef mqd_t. */
typedef int mqd_t;

#ifndef MQ_PRIO_MAX
/** @brief Macro MQ_PRIO_MAX. */
#define MQ_PRIO_MAX 32
#endif

struct sigevent;

/** @brief POSIX message queue attributes structure. */
struct mq_attr {
  /** @brief Field mq_flags. */
  long mq_flags;
  /** @brief Field mq_maxmsg. */
  long mq_maxmsg;
  /** @brief Field mq_msgsize. */
  long mq_msgsize;
  /** @brief Field mq_curmsgs. */
  long mq_curmsgs;
};

/**
 * @brief Open or create a POSIX message queue.
 * @param name Parameter name.
 * @param oflag Parameter oflag.
 * @param ... Parameter ....
 * @return Resulting status or value.
 */
mqd_t mq_open(const char *name, int oflag, ...);
/**
 * @brief Close a POSIX message queue descriptor.
 * @param mqdes Parameter mqdes.
 * @return Resulting status or value.
 */
int mq_close(mqd_t mqdes);
/**
 * @brief Remove a POSIX message queue name.
 * @param name Parameter name.
 * @return Resulting status or value.
 */
int mq_unlink(const char *name);
/**
 * @brief Retrieve message queue attributes.
 * @param mqdes Parameter mqdes.
 * @param mqstat Parameter mqstat.
 * @return Resulting status or value.
 */
int mq_getattr(mqd_t mqdes, struct mq_attr *mqstat);
/**
 * @brief Set message queue attributes.
 * @param mqdes Parameter mqdes.
 * @param mqstat Parameter mqstat.
 * @param omqstat Parameter omqstat.
 * @return Resulting status or value.
 */
int mq_setattr(mqd_t mqdes, const struct mq_attr *mqstat,
               struct mq_attr *omqstat);
/**
 * @brief Send a message to a message queue.
 * @param mqdes Parameter mqdes.
 * @param msg_ptr Parameter msg_ptr.
 * @param msg_len Parameter msg_len.
 * @param msg_prio Parameter msg_prio.
 * @return Resulting status or value.
 */
int mq_send(mqd_t mqdes, const char *msg_ptr, size_t msg_len,
            unsigned int msg_prio);
/**
 * @brief Send a message to a message queue with timeout.
 * @param mqdes Parameter mqdes.
 * @param msg_ptr Parameter msg_ptr.
 * @param msg_len Parameter msg_len.
 * @param msg_prio Parameter msg_prio.
 * @param abs_timeout Parameter abs_timeout.
 * @return Resulting status or value.
 */
int mq_timedsend(mqd_t mqdes, const char *msg_ptr, size_t msg_len,
                 unsigned int msg_prio, const struct timespec *abs_timeout);
/**
 * @brief Receive a message from a message queue.
 * @param mqdes Parameter mqdes.
 * @param msg_ptr Parameter msg_ptr.
 * @param msg_len Parameter msg_len.
 * @param msg_prio Parameter msg_prio.
 * @return Resulting status or value.
 */
ssize_t mq_receive(mqd_t mqdes, char *msg_ptr, size_t msg_len,
                   unsigned int *msg_prio);
/**
 * @brief Receive a message from a message queue with timeout.
 * @param mqdes Parameter mqdes.
 * @param msg_ptr Parameter msg_ptr.
 * @param msg_len Parameter msg_len.
 * @param msg_prio Parameter msg_prio.
 * @param abs_timeout Parameter abs_timeout.
 * @return Resulting status or value.
 */
ssize_t mq_timedreceive(mqd_t mqdes, char *msg_ptr, size_t msg_len,
                        unsigned int *msg_prio,
                        const struct timespec *abs_timeout);
/**
 * @brief Register asynchronous notification on message arrival.
 * @param mqdes Parameter mqdes.
 * @param notification Parameter notification.
 * @return Resulting status or value.
 */
int mq_notify(mqd_t mqdes, const struct sigevent *notification);

#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_MQUEUE_H */
/* API Contract symbols: __dependencies__, __include_next__ */
