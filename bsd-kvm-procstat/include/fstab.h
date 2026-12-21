/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <fstab.h> */
#ifndef BSD_FSTAB_H
#define BSD_FSTAB_H

/**
 * @file fstab.h
 * @brief BSD filesystem table (<fstab.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<fstab.h>`).
 */

/* clang-format off */
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro _PATH_FSTAB. */
#define _PATH_FSTAB "/etc/fstab"
/** @brief Macro FSTAB_RW. */
#define FSTAB_RW "rw"
/** @brief Macro FSTAB_RQ. */
#define FSTAB_RQ "rq"
/** @brief Macro FSTAB_RO. */
#define FSTAB_RO "ro"
/** @brief Macro FSTAB_SW. */
#define FSTAB_SW "sw"
/** @brief Macro FSTAB_XX. */
#define FSTAB_XX "xx"

/** @brief Filesystem table entry structure. */
struct fstab {
  /** @brief Field fs_spec. */
  char *fs_spec;
  /** @brief Field fs_file. */
  char *fs_file;
  /** @brief Field fs_vfstype. */
  char *fs_vfstype;
  /** @brief Field fs_mntops. */
  char *fs_mntops;
  /** @brief Field fs_type. */
  char *fs_type;
  /** @brief Field fs_freq. */
  int fs_freq;
  /** @brief Field fs_passno. */
  int fs_passno;
};

/**
 * @brief Read next entry from filesystem table.
 * @return Resulting status or value.
 */
struct fstab *getfsent(void);
/**
 * @brief Search filesystem table for special device name.
 * @param spec Parameter spec.
 * @return Resulting status or value.
 */
struct fstab *getfsspec(const char *spec);
/**
 * @brief Search filesystem table for mount point path.
 * @param file Parameter file.
 * @return Resulting status or value.
 */
struct fstab *getfsfile(const char *file);
/**
 * @brief Open or rewind filesystem table.
 * @return Resulting status or value.
 */
int setfsent(void);
/** @brief Close filesystem table. */
void endfsent(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_FSTAB_H */
