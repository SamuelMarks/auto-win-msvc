#ifndef BSD_FTS_H
#define BSD_FTS_H

/**
 * @file fts.h
 * @brief BSD file tree stream (<fts.h>) traversal API for Windows, DOS, and
 * POSIX.
 */

/* clang-format off */
#include <sys/types.h>
#include <sys/stat.h>
#include <stddef.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* fts_open options */
/** @brief Macro FTS_COMFOLLOW. */
#define FTS_COMFOLLOW 0x0001 /* follow command line symlinks */
/** @brief Macro FTS_LOGICAL. */
#define FTS_LOGICAL 0x0002 /* logical walk */
/** @brief Macro FTS_NOCHDIR. */
#define FTS_NOCHDIR 0x0004 /* don't change directories */
/** @brief Macro FTS_NOSTAT. */
#define FTS_NOSTAT 0x0008 /* don't get stat info */
/** @brief Macro FTS_PHYSICAL. */
#define FTS_PHYSICAL 0x0010 /* physical walk */
/** @brief Macro FTS_SEEDOT. */
#define FTS_SEEDOT 0x0020 /* return dot and dot-dot */
/** @brief Macro FTS_XDEV. */
#define FTS_XDEV 0x0040 /* don't cross devices */
/** @brief Macro FTS_WHITEOUT. */
#define FTS_WHITEOUT 0x0080 /* return whiteout information */
/** @brief Macro FTS_OPTIONMASK. */
#define FTS_OPTIONMASK 0x00ff /* valid user option mask */
/** @brief Macro FTS_NAMEONLY. */
#define FTS_NAMEONLY 0x0100 /* (private) child names only */
/** @brief Macro FTS_STOP. */
#define FTS_STOP 0x0200 /* (private) unrecoverable error */

/* FTSENT fts_info values */
/** @brief Macro FTS_D. */
#define FTS_D 1 /* preorder directory */
/** @brief Macro FTS_DC. */
#define FTS_DC 2 /* directory that causes cycles */
/** @brief Macro FTS_DEFAULT. */
#define FTS_DEFAULT 3 /* none of the above */
/** @brief Macro FTS_DNR. */
#define FTS_DNR 4 /* unreadable directory */
/** @brief Macro FTS_DOT. */
#define FTS_DOT 5 /* dot or dot-dot */
/** @brief Macro FTS_DP. */
#define FTS_DP 6 /* postorder directory */
/** @brief Macro FTS_ERR. */
#define FTS_ERR 7 /* error; errno is set */
/** @brief Macro FTS_F. */
#define FTS_F 8 /* regular file */
/** @brief Macro FTS_INIT. */
#define FTS_INIT 9 /* initialized only */
/** @brief Macro FTS_NS. */
#define FTS_NS 10 /* stat(2) failed */
/** @brief Macro FTS_NSOK. */
#define FTS_NSOK 11 /* no stat(2) requested */
/** @brief Macro FTS_SL. */
#define FTS_SL 12 /* symbolic link */
/** @brief Macro FTS_SLNONE. */
#define FTS_SLNONE 13 /* symbolic link without target */
/** @brief Macro FTS_W. */
#define FTS_W 14 /* whiteout object */

/* fts_set instructions */
/** @brief Macro FTS_AGAIN. */
#define FTS_AGAIN 1 /* read node again */
/** @brief Macro FTS_FOLLOW. */
#define FTS_FOLLOW 2 /* follow symbolic link */
/** @brief Macro FTS_NOINSTR. */
#define FTS_NOINSTR 3 /* no instructions */
/** @brief Macro FTS_SKIP. */
#define FTS_SKIP 4 /* discard node */

/** @brief Macro FTS_ROOTPARENTLEVEL. */
#define FTS_ROOTPARENTLEVEL -1
/** @brief Macro FTS_ROOTLEVEL. */
#define FTS_ROOTLEVEL 0

struct _ftsent;

/** @brief File hierarchy traversal stream state. */
typedef struct {
  /** @brief Field fts_cur. */
  struct _ftsent *fts_cur; /* current node */
  /** @brief Field fts_child. */
  struct _ftsent *fts_child; /* linked list of children */
  /** @brief Field fts_array. */
  struct _ftsent **fts_array; /* sort array */
  /** @brief Field fts_dev. */
  dev_t fts_dev; /* starting device # */
  /** @brief Field fts_path. */
  char *fts_path; /* path for this descent */
  /** @brief Field fts_rfd. */
  int fts_rfd; /* fd for root */
  /** @brief Field fts_pathlen. */
  size_t fts_pathlen; /* sizeof(path) */
  /** @brief Field fts_nitems. */
  size_t fts_nitems; /* elements in the sort array */
  /** @brief Field fts_compar. */
  int (*fts_compar)(const struct _ftsent *const *,
                    const struct _ftsent *const *); /* compare fn */
  /** @brief Field fts_options. */
  int fts_options; /* fts_open options */
  /** @brief Field fts_clientptr. */
  void *fts_clientptr; /*的数据 pointer for application */
} FTS;

/** @brief Entry representing a single file or directory in FTS traversal. */
typedef struct _ftsent {
  /** @brief Field fts_cycle. */
  struct _ftsent *fts_cycle; /* cycle node */
  /** @brief Field fts_parent. */
  struct _ftsent *fts_parent; /* parent directory */
  /** @brief Field fts_link. */
  struct _ftsent *fts_link; /* next file in directory */
  /** @brief Field fts_number. */
  int64_t fts_number; /* local numeric value */
  /** @brief Field fts_pointer. */
  void *fts_pointer; /* local address value */
  /** @brief Field fts_accpath. */
  char *fts_accpath; /* access path */
  /** @brief Field fts_path. */
  char *fts_path; /* root path */
  /** @brief Field fts_errno. */
  int fts_errno; /* errno for this node */
  /** @brief Field fts_symfd. */
  int fts_symfd; /* fd for symlink */
  /** @brief Field fts_pathlen. */
  size_t fts_pathlen; /* strlen(fts_path) */
  /** @brief Field fts_namelen. */
  size_t fts_namelen; /* strlen(fts_name) */
  /** @brief Field fts_ino. */
  ino_t fts_ino; /* inode */
  /** @brief Field fts_dev. */
  dev_t fts_dev; /* device */
  /** @brief Field fts_nlink. */
  nlink_t fts_nlink; /* link count */
  /** @brief Field fts_level. */
  long fts_level; /* depth (-1 to N) */
  /** @brief Field fts_info. */
  unsigned short fts_info; /* user status for FTSENT structure */
  /** @brief Field fts_flags. */
  unsigned short fts_flags; /* private flags for FTSENT structure */
  /** @brief Field fts_instr. */
  unsigned short fts_instr; /* fts_set() instructions */
  /** @brief Field fts_statp. */
  struct stat *fts_statp; /* stat(2) information */
  /** @brief Field fts_name. */
  char *fts_name; /* file name */
  /** @brief Field fts_fts. */
  FTS *fts_fts; /* backpointer to FTS */
  /** @brief Field fts_statbuf. */
  struct stat fts_statbuf; /* inline stat storage */
  /** @brief Field fts_namebuf. */
  char fts_namebuf[260]; /* inline name storage */
} FTSENT;

/**
 * @brief Open a file hierarchy for traversal.
 * @param[in] path_argv Null-terminated array of root paths.
 * @param[in] options Bitmask of FTS_* flags.
 * @param[in] compar Optional comparison callback.
 * @return Allocated FTS stream, or NULL on error.
 */
FTS *fts_open(char *const *path_argv, int options,
              int (*compar)(const FTSENT *const *, const FTSENT *const *));

/**
 * @brief Read the next entry in the file hierarchy.
 * @param[in,out] sp FTS stream.
 * @return Pointer to next FTSENT, or NULL on completion/error.
 */
FTSENT *fts_read(FTS *sp);

/**
 * @brief Return linked list of children of the current directory entry.
 * @param[in,out] sp FTS stream.
 * @param[in] instr Optional FTS_NAMEONLY flag.
 * @return Linked list of FTSENT children, or NULL.
 */
FTSENT *fts_children(FTS *sp, int instr);

/**
 * @brief Set traversal instruction on an entry.
 * @param[in,out] sp FTS stream.
 * @param[in,out] p FTSENT node.
 * @param[in] instr FTS_AGAIN, FTS_FOLLOW, or FTS_SKIP.
 * @return 0 on success, -1 on error.
 */
int fts_set(FTS *sp, FTSENT *p, int instr);

/**
 * @brief Close FTS stream and free all associated resources.
 * @param[in,out] sp FTS stream.
 * @return 0 on success, -1 on error.
 */
int fts_close(FTS *sp);

/**
 * @brief Get client pointer associated with FTS stream.
 * @param[in] sp FTS stream.
 * @return Client pointer.
 */
void *fts_get_clientptr(FTS *sp);

/**
 * @brief Get parent FTS stream from an FTSENT node.
 * @param[in] p FTSENT node.
 * @return FTS stream pointer.
 */
FTS *fts_get_stream(FTSENT *p);

/**
 * @brief Set client pointer associated with FTS stream.
 * @param[in,out] sp FTS stream.
 * @param[in] clientptr Client pointer.
 */
void fts_set_clientptr(FTS *sp, void *clientptr);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_FTS_H */
