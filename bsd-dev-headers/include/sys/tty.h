/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/tty.h> */
#ifndef SYS_TTY_H
#define SYS_TTY_H

/**
 * @file tty.h
 * @brief FreeBSD kernel/user tty structure (<sys/tty.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/tty.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <sys/ttycom.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Type xtty. */
struct xtty {
  /** @brief Field xt_size. */
  size_t xt_size;
  /** @brief Field xt_insize. */
  size_t xt_insize;
  /** @brief Field xt_incc. */
  size_t xt_incc;
  /** @brief Field xt_inlow. */
  size_t xt_inlow;
  /** @brief Field xt_outsize. */
  size_t xt_outsize;
  /** @brief Field xt_outcc. */
  size_t xt_outcc;
  /** @brief Field xt_outlow. */
  size_t xt_outlow;
  /** @brief Field xt_column. */
  unsigned int xt_column;
  /** @brief Field xt_pgid. */
  pid_t xt_pgid;
  /** @brief Field xt_sid. */
  pid_t xt_sid;
  /** @brief Field xt_flags. */
  unsigned int xt_flags;
  /** @brief Field xt_dev. */
  uint32_t xt_dev;
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_TTY_H */
