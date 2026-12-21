/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/linker.h> */
#ifndef SYS_LINKER_H
#define SYS_LINKER_H

/**
 * @file linker.h
 * @brief FreeBSD kernel dynamic linker (<sys/linker.h>) userland interface.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/linker.h>`).
 */

/* clang-format off */
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
#include <sys/param.h>
#include <sys/types.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* ABI_INCOMPATIBLE(STRUCT_LAYOUT): struct kld_file_stat name and pathname
 * arrays size to Win32 MAXPATHLEN (260) rather than FreeBSD MAXPATHLEN (1024).
 */
/* ABI_INCOMPATIBLE(LLP64_WIDTH): struct kld_sym_lookup symvalue uses 32-bit
 * unsigned long on Win64 LLP64 vs 64-bit unsigned long on LP64 FreeBSD. */
/** @brief Macro KLDSYM_LOOKUP. */
#define KLDSYM_LOOKUP 1

/** @brief Type kld_file_stat. */
struct kld_file_stat {
  /** @brief Field version. */
  int version;
  /** @brief Field name. */
  char name[MAXPATHLEN];
  /** @brief Field refs. */
  int refs;
  /** @brief Field id. */
  int id;
  /** @brief Field address. */
  caddr_t address;
  /** @brief Field size. */
  size_t size;
  /** @brief Field pathname. */
  char pathname[MAXPATHLEN];
};

/** @brief Type kld_sym_lookup. */
struct kld_sym_lookup {
  /** @brief Field version. */
  int version;
  /** @brief Field symname. */
  char *symname;
  /** @brief Field symvalue. */
  unsigned long symvalue;
  /** @brief Field symsize. */
  size_t symsize;
};

/**
 * @brief Load a kernel linker file into the kernel.
 * @param file Parameter file.
 * @return Resulting status or value.
 */
int kldload(const char *file);
/**
 * @brief Unload a kernel linker file by file ID.
 * @param fileid Parameter fileid.
 * @return Resulting status or value.
 */
int kldunload(int fileid);
/**
 * @brief Unload a kernel linker file by file ID with flags.
 * @param fileid Parameter fileid.
 * @param flags Parameter flags.
 * @return Resulting status or value.
 */
int kldunloadf(int fileid, int flags);
/**
 * @brief Return the file ID of a loaded kernel linker file.
 * @param file Parameter file.
 * @return Resulting status or value.
 */
int kldfind(const char *file);
/**
 * @brief Return the file ID of the next loaded kernel linker file.
 * @param fileid Parameter fileid.
 * @return Resulting status or value.
 */
int kldnext(int fileid);
/**
 * @brief Retrieve status metadata for a kernel linker file ID.
 * @param fileid Parameter fileid.
 * @param st Parameter st.
 * @return Resulting status or value.
 */
int kldstat(int fileid, struct kld_file_stat *st);
/**
 * @brief Return module ID of the first module in a kernel linker file.
 * @param fileid Parameter fileid.
 * @return Resulting status or value.
 */
int kldfirstmod(int fileid);
/**
 * @brief Look up symbol address and size in a kernel linker file.
 * @param fileid Parameter fileid.
 * @param cmd Parameter cmd.
 * @param data Parameter data.
 * @return Resulting status or value.
 */
int kldsym(int fileid, int cmd, void *data);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_LINKER_H */
