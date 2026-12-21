/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/gmon.h> */
#ifndef SYS_GMON_H
#define SYS_GMON_H

/**
 * @file gmon.h
 * @brief FreeBSD execution profiling header (<sys/gmon.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/gmon.h>`).
 */

/* clang-format off */
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
#include <sys/types.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* ABI_INCOMPATIBLE(LLP64_WIDTH): struct gmonhdr lpc and hpc PC range fields use
 * 32-bit unsigned long on Win64 LLP64 vs 64-bit on LP64 FreeBSD. */
/** @brief Type gmonhdr. */
struct gmonhdr {
  /** @brief Field lpc. */
  unsigned long lpc;
  /** @brief Field hpc. */
  unsigned long hpc;
  /** @brief Field ncnt. */
  int ncnt;
  /** @brief Field version. */
  int version;
  /** @brief Field profrate. */
  int profrate;
  /** @brief Field histcounter_type. */
  int histcounter_type;
  /** @brief Field spare. */
  int spare[2];
};

/** @brief Macro GMONVERSION. */
#define GMONVERSION 0x00051879
/** @brief Macro HISTCOUNTER. */
#define HISTCOUNTER unsigned short
/** @brief Macro FUNCTION_ALIGNMENT. */
#define FUNCTION_ALIGNMENT 4
/** @brief Macro HISTFRACTION. */
#define HISTFRACTION 2
/** @brief Macro HASHFRACTION. */
#define HASHFRACTION 2
/** @brief Macro ARCDENSITY. */
#define ARCDENSITY 2
/** @brief Macro MINARCS. */
#define MINARCS 50
/** @brief Macro MAXARCS. */
#define MAXARCS ((1UL << 16) - 2)

/** @brief Type tostruct. */
struct tostruct {
  /** @brief Field selfpc. */
  unsigned long selfpc;
  /** @brief Field count. */
  long count;
  /** @brief Field link. */
  unsigned short link;
  /** @brief Field pad. */
  unsigned short pad;
};

/** @brief Type rawarc. */
struct rawarc {
  /** @brief Field raw_frompc. */
  unsigned long raw_frompc;
  /** @brief Field raw_selfpc. */
  unsigned long raw_selfpc;
  /** @brief Field raw_count. */
  long raw_count;
};

/** @brief Macro GMON_PROF_ON. */
#define GMON_PROF_ON 0
/** @brief Macro GMON_PROF_BUSY. */
#define GMON_PROF_BUSY 1
/** @brief Macro GMON_PROF_ERROR. */
#define GMON_PROF_ERROR 2
/** @brief Macro GMON_PROF_OFF. */
#define GMON_PROF_OFF 3

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_GMON_H */
