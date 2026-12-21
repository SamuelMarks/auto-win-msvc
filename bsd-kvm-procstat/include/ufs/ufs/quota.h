/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <ufs/ufs/quota.h> */
#ifndef UFS_UFS_QUOTA_H
#define UFS_UFS_QUOTA_H

/**
 * @file quota.h
 * @brief FreeBSD UFS disk quota (<ufs/ufs/quota.h>) definitions.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<ufs/ufs/quota.h>`).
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

/** @brief Macro MAXQUOTAS. */
#define MAXQUOTAS 2
/** @brief Macro USRQUOTA. */
#define USRQUOTA 0
/** @brief Macro GRPQUOTA. */
#define GRPQUOTA 1
/** @brief Macro INITQFNAMES. */
#define INITQFNAMES {"user", "group", "undefined"}
#undef dbtob
/**
 * @brief Macro dbtob.
 * @param num Macro parameter num.
 */
#define dbtob(num) ((off_t)(num) << 9)
#ifndef btodb
/**
 * @brief Macro btodb.
 * @param bytes Macro parameter bytes.
 */
#define btodb(bytes) ((uint64_t)(bytes) >> 9)
#endif

/** @brief Macro Q_QUOTAON. */
#define Q_QUOTAON 0x0100
/** @brief Macro Q_QUOTAOFF. */
#define Q_QUOTAOFF 0x0200
/** @brief Macro Q_GETQUOTA. */
#define Q_GETQUOTA 0x0700
/** @brief Macro Q_SETQUOTA. */
#define Q_SETQUOTA 0x0800
/** @brief Macro Q_SYNC. */
#define Q_SYNC 0x0600

/**
 * @brief Macro QCMD.
 * @param cmd Macro parameter cmd.
 * @param type Macro parameter type.
 */
#define QCMD(cmd, type) (((cmd) << 8) | ((type) & 0x00ff))

/** @brief Disk quota usage and limits block. */
struct dqblk {
  /** @brief Field dqb_bhardlimit. */
  uint64_t dqb_bhardlimit;
  /** @brief Field dqb_bsoftlimit. */
  uint64_t dqb_bsoftlimit;
  /** @brief Field dqb_curblocks. */
  uint64_t dqb_curblocks;
  /** @brief Field dqb_ihardlimit. */
  uint64_t dqb_ihardlimit;
  /** @brief Field dqb_isoftlimit. */
  uint64_t dqb_isoftlimit;
  /** @brief Field dqb_curinodes. */
  uint64_t dqb_curinodes;
  /** @brief Field dqb_btime. */
  int64_t dqb_btime;
  /** @brief Field dqb_itime. */
  int64_t dqb_itime;
};

/**
 * @brief Function quotactl.
 * @param path Parameter path.
 * @param cmd Parameter cmd.
 * @param id Parameter id.
 * @param addr Parameter addr.
 * @return Resulting status or value.
 */
int quotactl(const char *path, int cmd, int id, void *addr);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* UFS_UFS_QUOTA_H */
