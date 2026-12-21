/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/acct.h> */
#ifndef SYS_ACCT_H
#define SYS_ACCT_H

/**
 * @file acct.h
 * @brief FreeBSD process accounting structures (<sys/acct.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/acct.h>`).
 */

/* clang-format off */
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
#include <sys/types.h>
#include <time.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro AC_COMM_LEN. */
#define AC_COMM_LEN 16

/** @brief Macro AFORK. */
#define AFORK 0x01
/** @brief Macro ASU. */
#define ASU 0x02
/** @brief Macro ACOMPAT. */
#define ACOMPAT 0x04
/** @brief Macro ACORE. */
#define ACORE 0x08
/** @brief Macro AXSIG. */
#define AXSIG 0x10
/** @brief Macro ANVER. */
#define ANVER 0x20

/** @brief Type acctv3. */
struct acctv3 {
  /** @brief Field ac_zero. */
  uint8_t ac_zero;
  /** @brief Field ac_version. */
  uint8_t ac_version;
  /** @brief Field ac_len. */
  uint16_t ac_len;
  /** @brief Field ac_comm. */
  char ac_comm[AC_COMM_LEN];
  /** @brief Field ac_utime. */
  float ac_utime;
  /** @brief Field ac_stime. */
  float ac_stime;
  /** @brief Field ac_etime. */
  float ac_etime;
  /** @brief Field ac_btime. */
  time_t ac_btime;
  /** @brief Field ac_uid. */
  uid_t ac_uid;
  /** @brief Field ac_gid. */
  gid_t ac_gid;
  /** @brief Field ac_mem. */
  float ac_mem;
  /** @brief Field ac_io. */
  float ac_io;
  /** @brief Field ac_tty. */
  dev_t ac_tty;
  /** @brief Field ac_pad0. */
  uint32_t ac_pad0;
  /** @brief Field ac_len2. */
  uint16_t ac_len2;
  union {
    /** @brief Field ac_align. */
    uint32_t ac_align;
    /** @brief Field ac_flag. */
    uint8_t ac_flag;
  } ac_trailer; /**< Field ac_trailer. */
};
/** @brief Macro ac_flagx. */
#define ac_flagx ac_trailer.ac_flag

/** @brief Type acctv2. */
struct acctv2 {
  /** @brief Field ac_zero. */
  uint8_t ac_zero;
  /** @brief Field ac_version. */
  uint8_t ac_version;
  /** @brief Field ac_len. */
  uint16_t ac_len;
  /** @brief Field ac_comm. */
  char ac_comm[AC_COMM_LEN];
  /** @brief Field ac_utime. */
  float ac_utime;
  /** @brief Field ac_stime. */
  float ac_stime;
  /** @brief Field ac_etime. */
  float ac_etime;
  /** @brief Field ac_btime. */
  time_t ac_btime;
  /** @brief Field ac_uid. */
  uid_t ac_uid;
  /** @brief Field ac_gid. */
  gid_t ac_gid;
  /** @brief Field ac_mem. */
  float ac_mem;
  /** @brief Field ac_io. */
  float ac_io;
  /** @brief Field ac_tty. */
  uint32_t ac_tty;
  /** @brief Field ac_len2. */
  uint16_t ac_len2;
  union {
    /** @brief Field ac_align. */
    uint32_t ac_align;
    /** @brief Field ac_flag. */
    uint8_t ac_flag;
  } ac_trailer; /**< Field ac_trailer. */
};

/** @brief Typedef comp_t. */
typedef uint16_t comp_t;

/** @brief Type acctv1. */
struct acctv1 {
  /** @brief Field ac_comm. */
  char ac_comm[AC_COMM_LEN];
  /** @brief Field ac_utime. */
  comp_t ac_utime;
  /** @brief Field ac_stime. */
  comp_t ac_stime;
  /** @brief Field ac_etime. */
  comp_t ac_etime;
  /** @brief Field ac_btime. */
  time_t ac_btime;
  /** @brief Field ac_uid. */
  uid_t ac_uid;
  /** @brief Field ac_gid. */
  gid_t ac_gid;
  /** @brief Field ac_mem. */
  uint16_t ac_mem;
  /** @brief Field ac_io. */
  comp_t ac_io;
  /** @brief Field ac_tty. */
  uint32_t ac_tty;
  /** @brief Field ac_flag. */
  uint8_t ac_flag;
};

/** @brief Macro AHZV1. */
#define AHZV1 64

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_ACCT_H */
