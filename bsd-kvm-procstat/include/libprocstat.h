/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <libprocstat.h> */
#ifndef BSD_LIBPROCSTAT_H
#define BSD_LIBPROCSTAT_H

/**
 * @file libprocstat.h
 * @brief FreeBSD process and file inspection library (<libprocstat.h>)
 * polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<libprocstat.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <sys/caprights.h>
#include <sys/user.h>
#include <elf.h>
#include <sys/resource.h>
#include <sys/queue.h>
#include <sys/socket.h>
#include <stddef.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

struct procstat;
/** @brief Macro PS_FST_VTYPE_VNON. */
#define PS_FST_VTYPE_VNON 1
/** @brief Macro PS_FST_VTYPE_VREG. */
#define PS_FST_VTYPE_VREG 2
/** @brief Macro PS_FST_VTYPE_VDIR. */
#define PS_FST_VTYPE_VDIR 3
/** @brief Macro PS_FST_VTYPE_VBLK. */
#define PS_FST_VTYPE_VBLK 4
/** @brief Macro PS_FST_VTYPE_VCHR. */
#define PS_FST_VTYPE_VCHR 5
/** @brief Macro PS_FST_VTYPE_VLNK. */
#define PS_FST_VTYPE_VLNK 6
/** @brief Macro PS_FST_VTYPE_VSOCK. */
#define PS_FST_VTYPE_VSOCK 7
/** @brief Macro PS_FST_VTYPE_VFIFO. */
#define PS_FST_VTYPE_VFIFO 8
/** @brief Macro PS_FST_VTYPE_VBAD. */
#define PS_FST_VTYPE_VBAD 9
/** @brief Macro PS_FST_VTYPE_UNKNOWN. */
#define PS_FST_VTYPE_UNKNOWN 255

/** @brief Macro PS_FST_TYPE_VNODE. */
#define PS_FST_TYPE_VNODE 1
/** @brief Macro PS_FST_TYPE_FIFO. */
#define PS_FST_TYPE_FIFO 2
/** @brief Macro PS_FST_TYPE_SOCKET. */
#define PS_FST_TYPE_SOCKET 3
/** @brief Macro PS_FST_TYPE_PIPE. */
#define PS_FST_TYPE_PIPE 4
/** @brief Macro PS_FST_TYPE_PTS. */
#define PS_FST_TYPE_PTS 5
/** @brief Macro PS_FST_TYPE_KQUEUE. */
#define PS_FST_TYPE_KQUEUE 6
/** @brief Macro PS_FST_TYPE_MQUEUE. */
#define PS_FST_TYPE_MQUEUE 8
/** @brief Macro PS_FST_TYPE_SHM. */
#define PS_FST_TYPE_SHM 9
/** @brief Macro PS_FST_TYPE_SEM. */
#define PS_FST_TYPE_SEM 10
/** @brief Macro PS_FST_TYPE_UNKNOWN. */
#define PS_FST_TYPE_UNKNOWN 11
/** @brief Macro PS_FST_TYPE_NONE. */
#define PS_FST_TYPE_NONE 12
/** @brief Macro PS_FST_TYPE_PROCDESC. */
#define PS_FST_TYPE_PROCDESC 13
/** @brief Macro PS_FST_TYPE_DEV. */
#define PS_FST_TYPE_DEV 14
/** @brief Macro PS_FST_TYPE_EVENTFD. */
#define PS_FST_TYPE_EVENTFD 15
/** @brief Macro PS_FST_TYPE_INOTIFY. */
#define PS_FST_TYPE_INOTIFY 16

/** @brief Macro PS_FST_UFLAG_RDIR. */
#define PS_FST_UFLAG_RDIR 0x0001
/** @brief Macro PS_FST_UFLAG_CDIR. */
#define PS_FST_UFLAG_CDIR 0x0002
/** @brief Macro PS_FST_UFLAG_JAIL. */
#define PS_FST_UFLAG_JAIL 0x0004
/** @brief Macro PS_FST_UFLAG_TRACE. */
#define PS_FST_UFLAG_TRACE 0x0008
/** @brief Macro PS_FST_UFLAG_TEXT. */
#define PS_FST_UFLAG_TEXT 0x0010
/** @brief Macro PS_FST_UFLAG_MMAP. */
#define PS_FST_UFLAG_MMAP 0x0020
/** @brief Macro PS_FST_UFLAG_CTTY. */
#define PS_FST_UFLAG_CTTY 0x0040

/** @brief Macro PS_FST_FFLAG_READ. */
#define PS_FST_FFLAG_READ 0x0001
/** @brief Macro PS_FST_FFLAG_WRITE. */
#define PS_FST_FFLAG_WRITE 0x0002
/** @brief Macro PS_FST_FFLAG_NONBLOCK. */
#define PS_FST_FFLAG_NONBLOCK 0x0004
/** @brief Macro PS_FST_FFLAG_APPEND. */
#define PS_FST_FFLAG_APPEND 0x0008
/** @brief Macro PS_FST_FFLAG_SHLOCK. */
#define PS_FST_FFLAG_SHLOCK 0x0010
/** @brief Macro PS_FST_FFLAG_EXLOCK. */
#define PS_FST_FFLAG_EXLOCK 0x0020
/** @brief Macro PS_FST_FFLAG_ASYNC. */
#define PS_FST_FFLAG_ASYNC 0x0040
/** @brief Macro PS_FST_FFLAG_SYNC. */
#define PS_FST_FFLAG_SYNC 0x0080
/** @brief Macro PS_FST_FFLAG_NOFOLLOW. */
#define PS_FST_FFLAG_NOFOLLOW 0x0100
/** @brief Macro PS_FST_FFLAG_CREAT. */
#define PS_FST_FFLAG_CREAT 0x0200
/** @brief Macro PS_FST_FFLAG_TRUNC. */
#define PS_FST_FFLAG_TRUNC 0x0400
/** @brief Macro PS_FST_FFLAG_EXCL. */
#define PS_FST_FFLAG_EXCL 0x0800
/** @brief Macro PS_FST_FFLAG_DIRECT. */
#define PS_FST_FFLAG_DIRECT 0x1000
/** @brief Macro PS_FST_FFLAG_EXEC. */
#define PS_FST_FFLAG_EXEC 0x2000
/** @brief Macro PS_FST_FFLAG_HASLOCK. */
#define PS_FST_FFLAG_HASLOCK 0x4000

struct rlimit;

/** @brief Linked list head of file info structures. */
STAILQ_HEAD(filestat_list, filestat);

/** @brief Individual open file descriptor entry for libprocstat. */
struct filestat {
  /** @brief Field fs_type. */
  int fs_type;
  /** @brief Field fs_flags. */
  int fs_flags;
  /** @brief Field fs_fflags. */
  int fs_fflags;
  /** @brief Field fs_uflags. */
  int fs_uflags;
  /** @brief Field fs_fd. */
  int fs_fd;
  /** @brief Field fs_ref_count. */
  int fs_ref_count;
  /** @brief Field fs_offset. */
  off_t fs_offset;
  /** @brief Field fs_typedep. */
  void *fs_typedep;
  /** @brief Field fs_path. */
  char *fs_path;
  /** @brief Field STAILQ_ENTRY. */
  STAILQ_ENTRY(filestat) next;
  /** @brief Field fs_cap_rights. */
  cap_rights_t fs_cap_rights;
};

/** @brief Vnode status details for procstat_get_vnode_info. */
struct vnstat {
  /** @brief Field vn_fileid. */
  uint64_t vn_fileid;
  /** @brief Field vn_size. */
  uint64_t vn_size;
  /** @brief Field vn_mntdir. */
  char *vn_mntdir;
  /** @brief Field vn_type. */
  int vn_type;
  /** @brief Field vn_fsid. */
  uint64_t vn_fsid;
  /** @brief Field vn_dev. */
  uint64_t vn_dev;
  /** @brief Field vn_devname. */
  char vn_devname[32];
  /** @brief Field vn_mode. */
  uint16_t vn_mode;
};

/** @brief Socket status details for procstat_get_socket_info. */
struct sockstat {
  /** @brief Field inp_ppcb. */
  uint64_t inp_ppcb;
  /** @brief Field so_addr. */
  uint64_t so_addr;
  /** @brief Field so_pcb. */
  uint64_t so_pcb;
  /** @brief Field unp_conn. */
  uint64_t unp_conn;
  /** @brief Field dom_family. */
  int dom_family;
  /** @brief Field proto. */
  int proto;
  /** @brief Field so_rcv_sb_state. */
  int so_rcv_sb_state;
  /** @brief Field so_snd_sb_state. */
  int so_snd_sb_state;
  /** @brief Field sa_local. */
  struct sockaddr_storage sa_local;
  /** @brief Field sa_peer. */
  struct sockaddr_storage sa_peer;
  /** @brief Field type. */
  int type;
  /** @brief Field dname. */
  char dname[32];
  /** @brief Field send_q. */
  unsigned int send_q;
  /** @brief Field recv_q. */
  unsigned int recv_q;
  /** @brief Field sendq. */
  unsigned int sendq;
  /** @brief Field recvq. */
  unsigned int recvq;
};

/** @brief Pipe status details for procstat_get_pipe_info. */
struct pipestat {
  /** @brief Field buffer_cnt. */
  size_t buffer_cnt;
  /** @brief Field addr. */
  uint64_t addr;
  /** @brief Field peer. */
  uint64_t peer;
};

/** @brief Pseudo-terminal status details for procstat_get_pts_info. */
struct ptsstat {
  /** @brief Field dev. */
  uint64_t dev;
  /** @brief Field devname. */
  char devname[32];
};

/** @brief Semaphore status details for procstat_get_sem_info. */
struct semstat {
  /** @brief Field value. */
  uint32_t value;
  /** @brief Field mode. */
  uint16_t mode;
};

/** @brief Shared memory status details for procstat_get_shm_info. */
struct shmstat {
  /** @brief Field size. */
  uint64_t size;
  /** @brief Field mode. */
  uint16_t mode;
};

/**
 * @brief Open procstat handle via sysctl backend.
 * @return Resulting status or value.
 */
struct procstat *procstat_open_sysctl(void);
/**
 * @brief Open procstat handle via kvm backend.
 * @param nlistf Parameter nlistf.
 * @param memf Parameter memf.
 * @return Resulting status or value.
 */
struct procstat *procstat_open_kvm(const char *nlistf, const char *memf);
/**
 * @brief Open procstat handle via core file backend.
 * @param filename Parameter filename.
 * @return Resulting status or value.
 */
struct procstat *procstat_open_core(const char *filename);
/**
 * @brief Close procstat handle.
 * @param prstat Parameter prstat.
 */
void procstat_close(struct procstat *prstat);

/**
 * @brief Retrieve process list from procstat handle.
 * @param prstat Parameter prstat.
 * @param what Parameter what.
 * @param arg Parameter arg.
 * @param count Parameter count.
 * @return Resulting status or value.
 */
struct kinfo_proc *procstat_getprocs(struct procstat *prstat, int what, int arg,
                                     unsigned int *count);
/**
 * @brief Free process list returned by procstat_getprocs.
 * @param prstat Parameter prstat.
 * @param p Parameter p.
 */
void procstat_freeprocs(struct procstat *prstat, struct kinfo_proc *p);

/**
 * @brief Retrieve open file list for a process.
 * @param prstat Parameter prstat.
 * @param kp Parameter kp.
 * @param mmapped Parameter mmapped.
 * @return Resulting status or value.
 */
struct filestat_list *procstat_getfiles(struct procstat *prstat,
                                        struct kinfo_proc *kp, int mmapped);
/**
 * @brief Free file list returned by procstat_getfiles.
 * @param prstat Parameter prstat.
 * @param head Parameter head.
 */
void procstat_freefiles(struct procstat *prstat, struct filestat_list *head);

/**
 * @brief Retrieve virtual memory map for a process.
 * @param prstat Parameter prstat.
 * @param kp Parameter kp.
 * @param count Parameter count.
 * @return Resulting status or value.
 */
struct kinfo_vmentry *procstat_getvmmap(struct procstat *prstat,
                                        struct kinfo_proc *kp,
                                        unsigned int *count);
/**
 * @brief Free virtual memory map returned by procstat_getvmmap.
 * @param prstat Parameter prstat.
 * @param vmmap Parameter vmmap.
 */
void procstat_freevmmap(struct procstat *prstat, struct kinfo_vmentry *vmmap);

/**
 * @brief Retrieve argument vector for a process.
 * @param prstat Parameter prstat.
 * @param p Parameter p.
 * @param nchr Parameter nchr.
 * @return Resulting status or value.
 */
char **procstat_getargv(struct procstat *prstat, struct kinfo_proc *p,
                        size_t nchr);
/**
 * @brief Free argument vector cached in procstat handle.
 * @param prstat Parameter prstat.
 */
void procstat_freeargv(struct procstat *prstat);
/**
 * @brief Retrieve environment vector for a process.
 * @param prstat Parameter prstat.
 * @param p Parameter p.
 * @param nchr Parameter nchr.
 * @return Resulting status or value.
 */
char **procstat_getenvv(struct procstat *prstat, struct kinfo_proc *p,
                        size_t nchr);
/**
 * @brief Free environment vector cached in procstat handle.
 * @param prstat Parameter prstat.
 */
void procstat_freeenvv(struct procstat *prstat);

/**
 * @brief Retrieve executable pathname for a process.
 * @param prstat Parameter prstat.
 * @param kp Parameter kp.
 * @param pathname Parameter pathname.
 * @param maxlen Parameter maxlen.
 * @return Resulting status or value.
 */
int procstat_getpathname(struct procstat *prstat, struct kinfo_proc *kp,
                         char *pathname, size_t maxlen);
/**
 * @brief Retrieve resource limit for a process.
 * @param prstat Parameter prstat.
 * @param kp Parameter kp.
 * @param which Parameter which.
 * @param rlimit Parameter rlimit.
 * @return Resulting status or value.
 */
int procstat_getrlimit(struct procstat *prstat, struct kinfo_proc *kp,
                       int which, struct rlimit *rlimit);
/**
 * @brief Retrieve file creation mode mask for a process.
 * @param prstat Parameter prstat.
 * @param kp Parameter kp.
 * @param maskp Parameter maskp.
 * @return Resulting status or value.
 */
int procstat_getumask(struct procstat *prstat, struct kinfo_proc *kp,
                      unsigned short *maskp);
/**
 * @brief Retrieve supplementary groups for a process.
 * @param prstat Parameter prstat.
 * @param kp Parameter kp.
 * @param count Parameter count.
 * @return Resulting status or value.
 */
gid_t *procstat_getgroups(struct procstat *prstat, struct kinfo_proc *kp,
                          unsigned int *count);
/**
 * @brief Free group list returned by procstat_getgroups.
 * @param prstat Parameter prstat.
 * @param groups Parameter groups.
 */
void procstat_freegroups(struct procstat *prstat, gid_t *groups);
/**
 * @brief Retrieve OS release date for a process.
 * @param prstat Parameter prstat.
 * @param kp Parameter kp.
 * @param osrelp Parameter osrelp.
 * @return Resulting status or value.
 */
int procstat_getosrel(struct procstat *prstat, struct kinfo_proc *kp,
                      int *osrelp);
/**
 * @brief Retrieve kernel thread stacks for a process.
 * @param prstat Parameter prstat.
 * @param kp Parameter kp.
 * @param count Parameter count.
 * @return Resulting status or value.
 */
struct kinfo_kstack *procstat_getkstack(struct procstat *prstat,
                                        struct kinfo_proc *kp,
                                        unsigned int *count);
/**
 * @brief Free kernel stack entries returned by procstat_getkstack.
 * @param prstat Parameter prstat.
 * @param kkstp Parameter kkstp.
 */
void procstat_freekstack(struct procstat *prstat, struct kinfo_kstack *kkstp);

/**
 * @brief Retrieve vnode details for an open file entry.
 * @param prstat Parameter prstat.
 * @param fst Parameter fst.
 * @param vn Parameter vn.
 * @param errbuf Parameter errbuf.
 * @return Resulting status or value.
 */
int procstat_get_vnode_info(struct procstat *prstat, struct filestat *fst,
                            struct vnstat *vn, char *errbuf);
/**
 * @brief Retrieve socket details for an open file entry.
 * @param prstat Parameter prstat.
 * @param fst Parameter fst.
 * @param sock Parameter sock.
 * @param errbuf Parameter errbuf.
 * @return Resulting status or value.
 */
int procstat_get_socket_info(struct procstat *prstat, struct filestat *fst,
                             struct sockstat *sock, char *errbuf);
/**
 * @brief Retrieve pipe details for an open file entry.
 * @param prstat Parameter prstat.
 * @param fst Parameter fst.
 * @param pipe Parameter pipe.
 * @param errbuf Parameter errbuf.
 * @return Resulting status or value.
 */
int procstat_get_pipe_info(struct procstat *prstat, struct filestat *fst,
                           struct pipestat *pipe, char *errbuf);
/**
 * @brief Retrieve pseudo-terminal details for an open file entry.
 * @param prstat Parameter prstat.
 * @param fst Parameter fst.
 * @param pts Parameter pts.
 * @param errbuf Parameter errbuf.
 * @return Resulting status or value.
 */
int procstat_get_pts_info(struct procstat *prstat, struct filestat *fst,
                          struct ptsstat *pts, char *errbuf);
/**
 * @brief Retrieve semaphore details for an open file entry.
 * @param prstat Parameter prstat.
 * @param fst Parameter fst.
 * @param sem Parameter sem.
 * @param errbuf Parameter errbuf.
 * @return Resulting status or value.
 */
int procstat_get_sem_info(struct procstat *prstat, struct filestat *fst,
                          struct semstat *sem, char *errbuf);
/**
 * @brief Retrieve shared memory details for an open file entry.
 * @param prstat Parameter prstat.
 * @param fst Parameter fst.
 * @param shm Parameter shm.
 * @param errbuf Parameter errbuf.
 * @return Resulting status or value.
 */
int procstat_get_shm_info(struct procstat *prstat, struct filestat *fst,
                          struct shmstat *shm, char *errbuf);

/** @brief Macro PS_ADVLOCK_RO. */
#define PS_ADVLOCK_RO 0x01
/** @brief Macro PS_ADVLOCK_RW. */
#define PS_ADVLOCK_RW 0x02
/** @brief Macro PS_ADVLOCK_TYPE_FLOCK. */
#define PS_ADVLOCK_TYPE_FLOCK 0x01
/** @brief Macro PS_ADVLOCK_TYPE_PID. */
#define PS_ADVLOCK_TYPE_PID 0x02
/** @brief Macro PS_ADVLOCK_TYPE_REMOTE. */
#define PS_ADVLOCK_TYPE_REMOTE 0x03

/** @brief Type advlock. */
struct advlock {
  /** @brief Field rw. */
  int rw;
  /** @brief Field type. */
  int type;
  /** @brief Field pid. */
  int pid;
  /** @brief Field sysid. */
  int sysid;
  /** @brief Field file_fsid. */
  uint64_t file_fsid;
  /** @brief Field file_rdev. */
  uint64_t file_rdev;
  /** @brief Field file_fileid. */
  uint64_t file_fileid;
  /** @brief Field start. */
  off_t start;
  /** @brief Field len. */
  off_t len;
  /** @brief Field path. */
  const char *path;
  /** @brief Field STAILQ_ENTRY. */
  STAILQ_ENTRY(advlock) next;
};
/**
 * @brief Function STAILQ_HEAD.
 */
STAILQ_HEAD(advlock_list, advlock);

/**
 * @brief Retrieve ELF auxiliary vector for a process.
 * @param prstat Parameter prstat.
 * @param kp Parameter kp.
 * @param cntp Parameter cntp.
 * @return Resulting status or value.
 */
Elf_Auxinfo *procstat_getauxv(struct procstat *prstat, struct kinfo_proc *kp,
                              unsigned int *cntp);
/**
 * @brief Free ELF auxiliary vector returned by procstat_getauxv.
 * @param prstat Parameter prstat.
 * @param auxv Parameter auxv.
 */
void procstat_freeauxv(struct procstat *prstat, Elf_Auxinfo *auxv);

struct ptrace_lwpinfo;
struct kinfo_knote;
/**
 * @brief Retrieve ptrace LWP thread information from procstat handle.
 * @param prstat Parameter prstat.
 * @param cntp Parameter cntp.
 * @return Resulting status or value.
 */
struct ptrace_lwpinfo *procstat_getptlwpinfo(struct procstat *prstat,
                                             unsigned int *cntp);
/**
 * @brief Free ptrace LWP array returned by procstat_getptlwpinfo.
 * @param prstat Parameter prstat.
 * @param pl Parameter pl.
 */
void procstat_freeptlwpinfo(struct procstat *prstat, struct ptrace_lwpinfo *pl);
/**
 * @brief Retrieve current resource limit usage array for a process.
 * @param prstat Parameter prstat.
 * @param kp Parameter kp.
 * @param cntp Parameter cntp.
 * @return Resulting status or value.
 */
rlim_t *procstat_getrlimitusage(struct procstat *prstat, struct kinfo_proc *kp,
                                unsigned int *cntp);
/** @brief Free resource limit usage array returned by procstat_getrlimitusage.
 * @param prstat Parameter prstat.
 * @param resuse Parameter resuse.
 */
void procstat_freerlimitusage(struct procstat *prstat, rlim_t *resuse);
/**
 * @brief Retrieve registered knotes for an open kqueue descriptor.
 * @param prstat Parameter prstat.
 * @param kp Parameter kp.
 * @param kqfd Parameter kqfd.
 * @param cntp Parameter cntp.
 * @param errbuf Parameter errbuf.
 * @return Resulting status or value.
 */
struct kinfo_knote *procstat_get_kqueue_info(struct procstat *prstat,
                                             struct kinfo_proc *kp, int kqfd,
                                             unsigned int *cntp, char *errbuf);
/**
 * @brief Free knote array returned by procstat_get_kqueue_info.
 * @param prstat Parameter prstat.
 * @param kni Parameter kni.
 */
void procstat_freekqinfo(struct procstat *prstat, struct kinfo_knote *kni);

/**
 * @brief Retrieve advisory file locks across the system.
 * @param prstat Parameter prstat.
 * @return Resulting status or value.
 */
struct advlock_list *procstat_getadvlock(struct procstat *prstat);
/**
 * @brief Free advisory lock list returned by procstat_getadvlock.
 * @param prstat Parameter prstat.
 * @param lst Parameter lst.
 */
void procstat_freeadvlock(struct procstat *prstat, struct advlock_list *lst);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_LIBPROCSTAT_H */
