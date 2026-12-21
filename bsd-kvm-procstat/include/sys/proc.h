/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/proc.h> */
#ifndef SYS_PROC_H
#define SYS_PROC_H

/**
 * @file proc.h
 * @brief FreeBSD kernel process status (<sys/proc.h>) definitions.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/proc.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <sys/time.h>
#if (defined(__GNUC__) || defined(__clang__)) && !defined(_WIN32)
#if !defined(__APPLE__) || !defined(_POSIX_C_SOURCE) || defined(_DARWIN_C_SOURCE)
#if defined(__has_include_next)
#if __has_include_next(<sys/proc.h>)
#pragma GCC system_header
#include_next <sys/proc.h>
#endif
#endif
#endif
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* Process status values */
#ifndef SIDL
/** @brief Macro SIDL. */
#define SIDL 1
#endif
#ifndef SRUN
/** @brief Macro SRUN. */
#define SRUN 2
#endif
#ifndef SSLEEP
/** @brief Macro SSLEEP. */
#define SSLEEP 3
#endif
#ifndef SSTOP
/** @brief Macro SSTOP. */
#define SSTOP 4
#endif
#ifndef SZOMB
/** @brief Macro SZOMB. */
#define SZOMB 5
#endif
#ifndef SWAIT
/** @brief Macro SWAIT. */
#define SWAIT 6
#endif
#ifndef SLOCK
/** @brief Macro SLOCK. */
#define SLOCK 7
#endif

/* Process flags */
#ifndef P_ADVLOCK
/** @brief Macro P_ADVLOCK. */
#define P_ADVLOCK 0x00001
#endif
#ifndef P_CONTROLT
/** @brief Macro P_CONTROLT. */
#define P_CONTROLT 0x00002
#endif
#ifndef P_KPROC
/** @brief Macro P_KPROC. */
#define P_KPROC 0x00004
#endif
#ifndef P_SYSTEM
/** @brief Macro P_SYSTEM. */
#define P_SYSTEM 0x00200
#endif
#ifndef P_INMEM
/** @brief Macro P_INMEM. */
#define P_INMEM 0x10000000
#endif
#ifndef TDF_INMEM
/** @brief Macro TDF_INMEM. */
#define TDF_INMEM 0x00000004
#endif
#ifndef TDF_SINTR
/** @brief Macro TDF_SINTR. */
#define TDF_SINTR 0x00000008
#endif

/** @brief CPU states for cp_time sysctl. */
#ifndef CP_USER
#define CP_USER 0
/** @brief Macro CP_NICE. */
#define CP_NICE 1
/** @brief Macro CP_SYS. */
#define CP_SYS 2
/** @brief Macro CP_INTR. */
#define CP_INTR 3
/** @brief Macro CP_IDLE. */
#define CP_IDLE 4
/** @brief Macro CPUSTATES. */
#define CPUSTATES 5
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_PROC_H */
