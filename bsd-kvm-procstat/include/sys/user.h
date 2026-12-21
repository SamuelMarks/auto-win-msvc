/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/user.h> */
#ifndef SYS_USER_H
#define SYS_USER_H

/**
 * @file user.h
 * @brief FreeBSD kernel/user process, file, and vmmap inspection structures
 * (<sys/user.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/user.h>`).
 */

/* clang-format off */
#if defined(__linux__) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC system_header
#include_next <sys/user.h>
#endif
#include <sys/types.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/proc.h>
#include <signal.h>
#if defined(__APPLE__)
#include <mach/vm_types.h>
#include <sys/sysctl.h>
#endif
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
#if defined(__has_include)
#if __has_include("linux-sys-user.h")
#include "linux-sys-user.h"
#endif
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* ABI_INCOMPATIBLE(LLP64_WIDTH): struct kinfo_proc spare and resource fields
 * typed as long are 32-bit on Win64 LLP64 vs 64-bit on LP64 FreeBSD. */
/* ABI_INCOMPATIBLE(STRUCT_LAYOUT): Portable struct kinfo_proc, kinfo_file, and
 * kinfo_vmentry polyfills expose documented userland fields rather than full
 * FreeBSD kernel ABI padding. */
/** @brief Macro KI_NSPARE_INT. */
#define KI_NSPARE_INT 4
/** @brief Macro KI_NSPARE_LONG. */
#define KI_NSPARE_LONG 12
/** @brief Macro KI_NSPARE_PTR. */
#define KI_NSPARE_PTR 6

#ifndef COMMLEN
/** @brief Macro COMMLEN. */
#define COMMLEN 19
#ifndef MAXCOMLEN
/** @brief Macro MAXCOMLEN. */
#define MAXCOMLEN 19
#endif
#endif
#ifndef KI_EMULNAMELEN
/** @brief Macro KI_EMULNAMELEN. */
#define KI_EMULNAMELEN 16
#endif
#ifndef LOGINCLASSLEN
/** @brief Macro LOGINCLASSLEN. */
#define LOGINCLASSLEN 17
#endif
#ifndef LOCKNAMELEN
/** @brief Macro LOCKNAMELEN. */
#define LOCKNAMELEN 8
#endif
#ifndef WMESGLEN
/** @brief Macro WMESGLEN. */
#define WMESGLEN 8
#endif
#ifndef LOGNAMELEN
/** @brief Macro LOGNAMELEN. */
#define LOGNAMELEN 17
#endif
#ifndef TDNAMLEN
/** @brief Macro TDNAMLEN. */
#define TDNAMLEN 16
#endif

#if defined(__APPLE__) && !defined(kinfo_proc)
#define kinfo_proc fbsd_kinfo_proc
#endif

/** @brief Priority info structure inside kinfo_proc. */
struct priority {
  /** @brief Field pri_class. */
  unsigned char pri_class;
  /** @brief Field pri_level. */
  unsigned char pri_level;
  /** @brief Field pri_native. */
  unsigned char pri_native;
  /** @brief Field pri_user. */
  unsigned char pri_user;
};

/** @brief FreeBSD process and thread information structure. */
struct kinfo_proc {
  /** @brief Field ki_structsize. */
  int ki_structsize;
  /** @brief Field ki_layout. */
  int ki_layout;
  /** @brief Field ki_args. */
  void *ki_args;
  /** @brief Field ki_paddr. */
  void *ki_paddr;
  /** @brief Field ki_addr. */
  void *ki_addr;
  /** @brief Field ki_tracep. */
  void *ki_tracep;
  /** @brief Field ki_textvp. */
  void *ki_textvp;
  /** @brief Field ki_fd. */
  void *ki_fd;
  /** @brief Field ki_vmspace. */
  void *ki_vmspace;
  /** @brief Field ki_wchan. */
  const void *ki_wchan;
  /** @brief Field ki_pid. */
  pid_t ki_pid;
  /** @brief Field ki_ppid. */
  pid_t ki_ppid;
  /** @brief Field ki_pgid. */
  pid_t ki_pgid;
  /** @brief Field ki_tpgid. */
  pid_t ki_tpgid;
  /** @brief Field ki_sid. */
  pid_t ki_sid;
  /** @brief Field ki_tsid. */
  pid_t ki_tsid;
  /** @brief Field ki_jobc. */
  short ki_jobc;
  /** @brief Field ki_tdev. */
  uint32_t ki_tdev;
  /** @brief Field ki_siglist. */
  sigset_t ki_siglist;
  /** @brief Field ki_sigmask. */
  sigset_t ki_sigmask;
  /** @brief Field ki_sigignore. */
  sigset_t ki_sigignore;
  /** @brief Field ki_sigcatch. */
  sigset_t ki_sigcatch;
  /** @brief Field ki_uid. */
  uid_t ki_uid;
  /** @brief Field ki_ruid. */
  uid_t ki_ruid;
  /** @brief Field ki_svuid. */
  uid_t ki_svuid;
  /** @brief Field ki_rgid. */
  gid_t ki_rgid;
  /** @brief Field ki_svgid. */
  gid_t ki_svgid;
  /** @brief Field ki_ngroups. */
  short ki_ngroups;
  /** @brief Field ki_groups. */
  gid_t ki_groups[16];
  /** @brief Field ki_size. */
  vm_size_t ki_size;
  /** @brief Field ki_rssize. */
  segsz_t ki_rssize;
  /** @brief Field ki_swrss. */
  segsz_t ki_swrss;
  /** @brief Field ki_tsize. */
  segsz_t ki_tsize;
  /** @brief Field ki_dsize. */
  segsz_t ki_dsize;
  /** @brief Field ki_ssize. */
  segsz_t ki_ssize;
  /** @brief Field ki_xstat. */
  u_short ki_xstat;
  /** @brief Field ki_acflag. */
  u_short ki_acflag;
  /** @brief Field ki_pctcpu. */
  fixpt_t ki_pctcpu;
  /** @brief Field ki_estcpu. */
  u_int ki_estcpu;
  /** @brief Field ki_slptime. */
  u_int ki_slptime;
  /** @brief Field ki_swtime. */
  u_int ki_swtime;
  /** @brief Field ki_cow. */
  u_int ki_cow;
  /** @brief Field ki_runtime. */
  uint64_t ki_runtime;
  /** @brief Field ki_start. */
  struct timeval ki_start;
  /** @brief Field ki_childtime. */
  struct timeval ki_childtime;
  /** @brief Field ki_flag. */
  long ki_flag;
  /** @brief Field ki_kiflag. */
  long ki_kiflag;
  /** @brief Field ki_traceflag. */
  int ki_traceflag;
  /** @brief Field ki_stat. */
  char ki_stat;
  /** @brief Field ki_nice. */
  signed char ki_nice;
  /** @brief Field ki_lock. */
  char ki_lock;
  /** @brief Field ki_rqindex. */
  char ki_rqindex;
  /** @brief Field ki_oncpu. */
  u_char ki_oncpu;
  /** @brief Field ki_lastcpu. */
  u_char ki_lastcpu;
  /** @brief Field ki_tdname. */
  char ki_tdname[TDNAMLEN + 1];
  /** @brief Field ki_moretdname. */
  char ki_moretdname[MAXCOMLEN + 1];
  /** @brief Field ki_cr_flags. */
  uint32_t ki_cr_flags;
  /** @brief Field ki_wmesg. */
  char ki_wmesg[WMESGLEN + 1];
  /** @brief Field ki_login. */
  char ki_login[LOGNAMELEN + 1];
  /** @brief Field ki_lockname. */
  char ki_lockname[LOCKNAMELEN + 1];
  /** @brief Field ki_comm. */
  char ki_comm[COMMLEN + 1];
  /** @brief Field ki_emul. */
  char ki_emul[KI_EMULNAMELEN + 1];
  /** @brief Field ki_loginclass. */
  char ki_loginclass[LOGINCLASSLEN + 1];
  /** @brief Field ki_jid. */
  int ki_jid;
  /** @brief Field ki_numthreads. */
  int ki_numthreads;
  /** @brief Field ki_tid. */
  lwpid_t ki_tid;
  /** @brief Field ki_pri. */
  struct priority ki_pri;
  /** @brief Field ki_rusage. */
  struct rusage ki_rusage;
  /** @brief Field ki_rusage_ch. */
  struct rusage ki_rusage_ch;
  /** @brief Field ki_pcb. */
  void *ki_pcb;
  /** @brief Field ki_kstack. */
  void *ki_kstack;
  /** @brief Field ki_udata. */
  void *ki_udata;
  /** @brief Field ki_tdaddr. */
  void *ki_tdaddr;
  /** @brief Field ki_sflag. */
  long ki_sflag;
  /** @brief Field ki_tdflags. */
  long ki_tdflags;
};

/* File descriptor types in kinfo_file */
/** @brief Macro KF_TYPE_NONE. */
#define KF_TYPE_NONE 0
/** @brief Macro KF_TYPE_VNODE. */
#define KF_TYPE_VNODE 1
/** @brief Macro KF_TYPE_SOCKET. */
#define KF_TYPE_SOCKET 2
/** @brief Macro KF_TYPE_PIPE. */
#define KF_TYPE_PIPE 3
/** @brief Macro KF_TYPE_FIFO. */
#define KF_TYPE_FIFO 4
/** @brief Macro KF_TYPE_KQUEUE. */
#define KF_TYPE_KQUEUE 5
/** @brief Macro KF_TYPE_MQUEUE. */
#define KF_TYPE_MQUEUE 6
/** @brief Macro KF_TYPE_SHM. */
#define KF_TYPE_SHM 7
/** @brief Macro KF_TYPE_SEM. */
#define KF_TYPE_SEM 8
/** @brief Macro KF_TYPE_PTS. */
#define KF_TYPE_PTS 9
/** @brief Macro KF_TYPE_PROCDESC. */
#define KF_TYPE_PROCDESC 10
/** @brief Macro KF_TYPE_DEV. */
#define KF_TYPE_DEV 11
/** @brief Macro KF_TYPE_EVENTFD. */
#define KF_TYPE_EVENTFD 12

/** @brief Macro KF_FD_TYPE_CWD. */
#define KF_FD_TYPE_CWD -1
/** @brief Macro KF_FD_TYPE_ROOT. */
#define KF_FD_TYPE_ROOT -2
/** @brief Macro KF_FD_TYPE_JAIL. */
#define KF_FD_TYPE_JAIL -3
/** @brief Macro KF_FD_TYPE_TRACE. */
#define KF_FD_TYPE_TRACE -4
/** @brief Macro KF_FD_TYPE_TEXT. */
#define KF_FD_TYPE_TEXT -5
/** @brief Macro KF_FD_TYPE_CTTY. */
#define KF_FD_TYPE_CTTY -6

/** @brief Macro KF_FLAG_READ. */
#define KF_FLAG_READ 0x00000001
/** @brief Macro KF_FLAG_WRITE. */
#define KF_FLAG_WRITE 0x00000002
/** @brief Macro KF_FLAG_APPEND. */
#define KF_FLAG_APPEND 0x00000004
/** @brief Macro KF_FLAG_ASYNC. */
#define KF_FLAG_ASYNC 0x00000008
/** @brief Macro KF_FLAG_FSYNC. */
#define KF_FLAG_FSYNC 0x00000010
/** @brief Macro KF_FLAG_NONBLOCK. */
#define KF_FLAG_NONBLOCK 0x00000020
/** @brief Macro KF_FLAG_DIRECT. */
#define KF_FLAG_DIRECT 0x00000040
/** @brief Macro KF_FLAG_HASLOCK. */
#define KF_FLAG_HASLOCK 0x00000080
/** @brief Macro KF_FLAG_EXEC. */
#define KF_FLAG_EXEC 0x00004000

/** @brief FreeBSD open file descriptor information structure. */
struct kinfo_file {
  /** @brief Field kf_structsize. */
  int kf_structsize;
  /** @brief Field kf_type. */
  int kf_type;
  /** @brief Field kf_fd. */
  int kf_fd;
  /** @brief Field kf_ref_count. */
  int kf_ref_count;
  /** @brief Field kf_flags. */
  int kf_flags;
  /** @brief Field kf_offset. */
  off_t kf_offset;
  /** @brief Field kf_vnode_type. */
  int kf_vnode_type;
  /** @brief Field kf_sock_domain. */
  int kf_sock_domain;
  /** @brief Field kf_sock_type. */
  int kf_sock_type;
  /** @brief Field kf_sock_protocol. */
  int kf_sock_protocol;
  /** @brief Field kf_file_fsid. */
  uint64_t kf_file_fsid;
  /** @brief Field kf_file_rdev. */
  uint64_t kf_file_rdev;
  /** @brief Field kf_file_fileid. */
  uint64_t kf_file_fileid;
  /** @brief Field kf_file_size. */
  uint64_t kf_file_size;
  /** @brief Field kf_file_mode. */
  uint16_t kf_file_mode;
  union {
    struct {
      /** @brief Field kf_file_type. */
      uint32_t kf_file_type;
      /** @brief Field kf_file_fsid. */
      uint64_t kf_file_fsid;
      /** @brief Field kf_file_rdev. */
      uint64_t kf_file_rdev;
      /** @brief Field kf_file_fileid. */
      uint64_t kf_file_fileid;
      /** @brief Field kf_file_size. */
      uint64_t kf_file_size;
      /** @brief Field kf_file_mode. */
      uint16_t kf_file_mode;
    } kf_file; /**< Field kf_file. */
  } kf_un;     /**< Field kf_un. */
  /** @brief Field kf_path. */
  char kf_path[1024];
};

#ifndef TDF_IDLETD
/** @brief Macro TDF_IDLETD. */
#define TDF_IDLETD 0x00000020
#endif
#ifndef NOCPU
/** @brief Macro NOCPU. */
#define NOCPU (-1)
#endif
#ifndef KI_LOCKBLOCK
/** @brief Macro KI_LOCKBLOCK. */
#define KI_LOCKBLOCK 0x00000001
#endif
#ifndef P_HADTHREADS
/** @brief Macro P_HADTHREADS. */
#define P_HADTHREADS 0x00000080
#endif

/** @brief Macro KVME_TYPE_NONE. */
#define KVME_TYPE_NONE 0
/** @brief Macro KVME_TYPE_DEFAULT. */
#define KVME_TYPE_DEFAULT 1
/** @brief Macro KVME_TYPE_VNODE. */
#define KVME_TYPE_VNODE 2
/** @brief Macro KVME_TYPE_SWAP. */
#define KVME_TYPE_SWAP 3
/** @brief Macro KVME_TYPE_DEVICE. */
#define KVME_TYPE_DEVICE 4
/** @brief Macro KVME_TYPE_PHYS. */
#define KVME_TYPE_PHYS 5
/** @brief Macro KVME_TYPE_DEAD. */
#define KVME_TYPE_DEAD 6
/** @brief Macro KVME_TYPE_SG. */
#define KVME_TYPE_SG 7
/** @brief Macro KVME_TYPE_MGTDEVICE. */
#define KVME_TYPE_MGTDEVICE 8
/** @brief Macro KVME_TYPE_GUARD. */
#define KVME_TYPE_GUARD 9

/** @brief Macro KVME_PROT_READ. */
#define KVME_PROT_READ 0x00000001
/** @brief Macro KVME_PROT_WRITE. */
#define KVME_PROT_WRITE 0x00000002
/** @brief Macro KVME_PROT_EXEC. */
#define KVME_PROT_EXEC 0x00000004

/** @brief Macro KVME_FLAG_COW. */
#define KVME_FLAG_COW 0x00000001
/** @brief Macro KVME_FLAG_NEEDS_COPY. */
#define KVME_FLAG_NEEDS_COPY 0x00000002
/** @brief Macro KVME_FLAG_NOCOREDUMP. */
#define KVME_FLAG_NOCOREDUMP 0x00000004
/** @brief Macro KVME_FLAG_SUPER. */
#define KVME_FLAG_SUPER 0x00000008
/** @brief Macro KVME_FLAG_GROWS_UP. */
#define KVME_FLAG_GROWS_UP 0x00000010
/** @brief Macro KVME_FLAG_GROWS_DOWN. */
#define KVME_FLAG_GROWS_DOWN 0x00000020

/** @brief FreeBSD virtual memory map entry structure. */
struct kinfo_vmentry {
  /** @brief Field kve_structsize. */
  int kve_structsize;
  /** @brief Field kve_type. */
  int kve_type;
  /** @brief Field kve_start. */
  uint64_t kve_start;
  /** @brief Field kve_end. */
  uint64_t kve_end;
  /** @brief Field kve_offset. */
  uint64_t kve_offset;
  /** @brief Field kve_vn_fileid. */
  uint64_t kve_vn_fileid;
  /** @brief Field kve_vn_fsid. */
  uint64_t kve_vn_fsid;
  /** @brief Field kve_vn_fsid_freebsd11. */
  uint32_t kve_vn_fsid_freebsd11;
  /** @brief Field kve_flags. */
  int kve_flags;
  /** @brief Field kve_resident. */
  int kve_resident;
  /** @brief Field kve_private_resident. */
  int kve_private_resident;
  /** @brief Field kve_protection. */
  int kve_protection;
  /** @brief Field kve_ref_count. */
  int kve_ref_count;
  /** @brief Field kve_shadow_count. */
  int kve_shadow_count;
  /** @brief Field kve_vn_type. */
  int kve_vn_type;
  /** @brief Field kve_vn_size. */
  uint64_t kve_vn_size;
  /** @brief Field kve_vn_rdev. */
  uint64_t kve_vn_rdev;
  /** @brief Field kve_vn_mode. */
  uint16_t kve_vn_mode;
  /** @brief Field kve_status. */
  uint16_t kve_status;
  /** @brief Field kve_path. */
  char kve_path[1024];
};

/** @brief FreeBSD kernel stack trace entry structure. */
struct kinfo_kstack {
  /** @brief Field kkst_tid. */
  lwpid_t kkst_tid;
  /** @brief Field kkst_state. */
  int kkst_state;
  /** @brief Field kkst_trace. */
  char kkst_trace[1024];
};

#ifndef KI_CRF_CAPABILITY_MODE
/** @brief Macro KI_CRF_CAPABILITY_MODE. */
#define KI_CRF_CAPABILITY_MODE 0x0001
/** @brief Macro KI_CRF_GRP_OVERFLOW. */
#define KI_CRF_GRP_OVERFLOW 0x80000000U
#endif
#ifndef KKST_MAXLEN
/** @brief Macro KKST_MAXLEN. */
#define KKST_MAXLEN 1024
/** @brief Macro KKST_STATE_STACKOK. */
#define KKST_STATE_STACKOK 0
/** @brief Macro KKST_STATE_SWAPPED. */
#define KKST_STATE_SWAPPED 1
/** @brief Macro KKST_STATE_RUNNING. */
#define KKST_STATE_RUNNING 2
#endif
#ifndef KVME_FLAG_USER_WIRED
/** @brief Macro KVME_FLAG_USER_WIRED. */
#define KVME_FLAG_USER_WIRED 0x00000010
/** @brief Macro KVME_FLAG_SYSVSHM. */
#define KVME_FLAG_SYSVSHM 0x00000020
/** @brief Macro KVME_FLAG_POSIXSHM. */
#define KVME_FLAG_POSIXSHM 0x00000040
/** @brief Macro KVME_TYPE_UNKNOWN. */
#define KVME_TYPE_UNKNOWN 255
#endif
#ifndef _SIG_MAXSIG
/** @brief Macro _SIG_MAXSIG. */
#define _SIG_MAXSIG 128
#endif
#ifndef KERN_PROC_SIGFASTBLK
/** @brief Macro KERN_PROC_SIGFASTBLK. */
#define KERN_PROC_SIGFASTBLK 44
#endif

/** @brief Type kinfo_knote. */
struct kinfo_knote {
  /** @brief Field knt_kq_fd. */
  int knt_kq_fd;
  struct {
    /** @brief Field ident. */
    uintptr_t ident;
    /** @brief Field filter. */
    short filter;
    /** @brief Field flags. */
    unsigned short flags;
    /** @brief Field fflags. */
    unsigned int fflags;
    /** @brief Field data. */
    int64_t data;
    /** @brief Field udata. */
    void *udata;
    /** @brief Field ext. */
    uint64_t ext[4];
  } knt_event; /**< Field knt_event. */
  /** @brief Field knt_status. */
  int knt_status;
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_USER_H */
