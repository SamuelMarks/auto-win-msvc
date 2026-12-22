/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-dirent.h> */
/* posix-dirent.h - Strict C89 Header */
#ifndef POSIX_DIRENT_H
#define POSIX_DIRENT_H

/**
 * @file posix-dirent.h
 * @brief POSIX dirent.h implementation and /proc directory emulation.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-dirent.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#include <stddef.h>
#if defined(__MINGW32__) && !defined(_MSC_VER)
#include <sys/types.h>
#elif !defined(_WIN32) && !defined(__WIN32__) && !defined(WIN32)
#if defined(__WATCOMC__)
#include <direct.h>
#else
#include <dirent.h>
#endif
#include <sys/types.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Retrieves information on posix-dirent module availability.
 * @param[out] out_available Pointer to integer receiving availability status
 * (1).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t posix_dirent_get_info(int *out_available);

#if !defined(_WIN32) && !defined(__WIN32__) && !defined(WIN32)

/**
 * @brief Opens a directory stream, supporting virtual /proc iteration on
 * non-Linux POSIX platforms.
 * @param[in] name The name of the directory to open.
 * @return A pointer to the directory stream, or NULL if an error occurred.
 */
DIR *posix_opendir(const char *name);

/**
 * @brief Reads a directory entry, supporting virtual /proc iteration on
 * non-Linux POSIX platforms.
 * @param[in,out] dirp The directory stream.
 * @return A pointer to the next directory entry, or NULL at EOF or error.
 */
struct dirent *posix_readdir(DIR *dirp);

/**
 * @brief Closes a directory stream, supporting virtual /proc iteration on
 * non-Linux POSIX platforms.
 * @param[in,out] dirp The directory stream.
 * @return 0 on success, or -1 on error.
 */
int posix_closedir(DIR *dirp);

/**
 * @brief Resets a directory stream position, supporting virtual /proc
 * iteration on non-Linux POSIX platforms.
 * @param[in,out] dirp The directory stream.
 */
void posix_rewinddir(DIR *dirp);

#if (defined(__APPLE__) || defined(AUTO_WIN_MSVC_EMULATE_PROCFS)) &&           \
    !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS)
#if defined(BB_VER) || defined(AUTO_WIN_MSVC_EMULATE_PROCFS)
#ifndef opendir
#define opendir posix_opendir
#endif
#ifndef readdir
#define readdir posix_readdir
#endif
#ifndef closedir
#define closedir posix_closedir
#endif
#ifndef rewinddir
#define rewinddir posix_rewinddir
#endif
#endif
#endif

#if (defined(__linux__) && !defined(__USE_MISC) &&                             \
     !defined(__USE_XOPEN2K8)) ||                                              \
    (defined(__CYGWIN__) && defined(__STRICT_ANSI__))
/** @brief Scans a directory for entries. */
extern int scandir(const char *dir, struct dirent ***namelist,
                   int (*filter)(const struct dirent *),
                   int (*compar)(const struct dirent **,
                                 const struct dirent **));
/** @brief Compares two directory entries alphabetically. */
extern int alphasort(const struct dirent **a, const struct dirent **b);
#endif

#if defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)
#ifndef DT_UNKNOWN
#define DT_UNKNOWN 0
#define DT_FIFO 1
#define DT_CHR 2
#define DT_DIR 4
#define DT_BLK 6
#define DT_REG 8
#define DT_LNK 10
#define DT_SOCK 12
#define DT_WHT 14
#endif

/**
 * @struct posix_dos_dirent
 * @brief POSIX-extended directory entry on MS-DOS / OpenWatcom with d_type.
 */
struct posix_dos_dirent {
  char d_dta[21];        /**< Disk transfer area */
  char d_attr;           /**< DOS file attribute */
  unsigned short d_time; /**< File modification time */
  unsigned short d_date; /**< File modification date */
  long d_size;           /**< File size in bytes */
  unsigned short d_ino;  /**< Serial / inode number */
  char d_first;          /**< First-entry flag */
  char *d_openpath;      /**< Opened directory path */
  char d_name[260];      /**< File name */
  unsigned char d_type;  /**< POSIX file type (DT_DIR, DT_REG, etc.) */
};

#ifndef d_fileno
#define d_fileno d_ino
#endif

/**
 * @brief Reads a directory entry on DOS, populating POSIX d_type.
 * @param[in,out] dirp Open directory stream.
 * @return Pointer to static/per-stream posix_dos_dirent, or NULL at EOF/error.
 */
struct posix_dos_dirent *posix_dos_readdir(DIR *dirp);

/** @brief Scans a directory for entries on DOS. */
extern int scandir(const char *dir, struct posix_dos_dirent ***namelist,
                   int (*filter)(const struct posix_dos_dirent *),
                   int (*compar)(const struct posix_dos_dirent **,
                                 const struct posix_dos_dirent **));
/** @brief Compares two directory entries alphabetically on DOS. */
extern int alphasort(const struct posix_dos_dirent **a,
                     const struct posix_dos_dirent **b);

/**
 * @brief Opens a directory stream corresponding to an open directory fd on DOS.
 * @param fd Open directory file descriptor.
 * @return Pointer to DIR stream, or NULL with errno set on error.
 */
DIR *fdopendir(int fd);

/**
 * @brief Extracts the file descriptor associated with a directory stream on
 * DOS.
 * @param dirp Open directory stream.
 * @return File descriptor, or -1 with errno set on error.
 */
int dirfd(DIR *dirp);

#if !defined(POSIX_DIRENT_IMPLEMENTATION) &&                                   \
    !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS)
#ifndef dirent
#define dirent posix_dos_dirent
#endif
#ifndef opendir
#define opendir posix_opendir
#endif
#ifndef readdir
#define readdir posix_dos_readdir
#endif
#ifndef closedir
#define closedir posix_closedir
#endif
#ifndef rewinddir
#define rewinddir posix_rewinddir
#endif
#endif
#endif

#else /* _WIN32 */

#endif /* _WIN32 */

#if defined(_WIN32) || defined(__WIN32__) || defined(WIN32)
/* File types for d_type */
#define DT_UNKNOWN 0
#define DT_FIFO 1
#define DT_CHR 2
#define DT_DIR 4
#define DT_BLK 6
#define DT_REG 8
#define DT_LNK 10
#define DT_SOCK 12
#define DT_WHT 14

#if !defined(_AWM_POSIX_INO_T_DEFINED) &&                                      \
    (!defined(__MINGW32__) || defined(_MSC_VER)) && !defined(__WATCOMC__)
#define _AWM_POSIX_INO_T_DEFINED 1
#if defined(_MSC_VER)
/** @brief 64-bit POSIX inode number type on Windows/MSVC. */
typedef unsigned __int64 posix_ino_t;
#elif defined(__GNUC__) || defined(__clang__)
/** @brief 64-bit POSIX inode number type on Clang/GCC-Win32. */
__extension__ typedef unsigned long long posix_ino_t;
#else
/** @brief POSIX inode number type fallback. */
typedef unsigned long posix_ino_t;
#endif
#if !defined(_INO_T_DEFINED)
#define _INO_T_DEFINED
typedef unsigned short _ino_t;
typedef posix_ino_t ino_t;
#else
#undef ino_t
#define ino_t posix_ino_t
#endif
#elif !defined(_INO_T_DEFINED)
#define _INO_T_DEFINED
typedef unsigned short _ino_t;
typedef unsigned short ino_t;
#endif

/* ABI_INCOMPATIBLE(STRUCT_LAYOUT): Uses 32-bit long d_off on Win64 LLP64 and
 * char d_name[260] (Win32 MAX_PATH) vs 64-bit off_t and d_name[256]. */
/**
 * @struct dirent
 * @brief Represents a directory entry.
 */
struct dirent {
  ino_t d_ino;             /**< 64-bit inode number (non-zero active entry) */
  long d_off;              /**< Offset to the next dirent */
  unsigned short d_reclen; /**< Length of this record */
  unsigned short d_namlen; /**< BSD length of filename string */
  unsigned char d_type;    /**< Type of file */
  char d_name[260];        /**< File name (Windows MAX_PATH is 260) */
};
#ifndef d_fileno
#define d_fileno d_ino
#endif

/**
 * @struct DIR
 * @brief Opaque directory stream structure.
 */
typedef struct DIR DIR;

/**
 * @brief Opens a directory stream.
 * @param name The name of the directory to open.
 * @return A pointer to the directory stream, or NULL if an error occurred.
 */
DIR *opendir(const char *name);

/**
 * @brief Reads a directory entry from the given directory stream.
 * @param dirp The directory stream.
 * @return A pointer to the next directory entry, or NULL if the end of the
 * directory stream is reached or an error occurred.
 */
struct dirent *readdir(DIR *dirp);

/**
 * @brief Closes the given directory stream.
 * @param dirp The directory stream.
 * @return 0 on success, or -1 on error.
 */
int closedir(DIR *dirp);

/**
 * @brief Opens a directory stream from an open directory file descriptor.
 * @param fd Open directory file descriptor.
 * @return A pointer to the directory stream, or NULL if an error occurred.
 */
DIR *fdopendir(int fd);

/**
 * @brief Returns the file descriptor associated with a directory stream.
 * @param dirp The directory stream.
 * @return File descriptor, or -1 on error.
 */
int dirfd(DIR *dirp);

/**
 * @brief Resets the position of the directory stream to the beginning of the
 * directory.
 * @param dirp The directory stream.
 */
void rewinddir(DIR *dirp);

/**
 * @brief Sets the position of the next readdir() call in the directory stream.
 * @param dirp The directory stream.
 * @param loc The position to seek to.
 */
void seekdir(DIR *dirp, long loc);

/**
 * @brief Returns the current location associated with the directory stream.
 * @param dirp The directory stream.
 * @return The current location.
 */
long telldir(DIR *dirp);

/**
 * @brief Scans a directory for entries.
 * @param dirp The name of the directory to scan.
 * @param namelist Pointer to an array of pointers to directory entries.
 * @param filter A function pointer to a filter function, or NULL.
 * @param compar A function pointer to a comparison function.
 * @return The number of entries selected, or -1 on error.
 */
int scandir(const char *dirp, struct dirent ***namelist,
            int (*filter)(const struct dirent *),
            int (*compar)(const struct dirent **, const struct dirent **));

/**
 * @brief Scans an open directory descriptor for entries.
 * @param dirfd Open directory file descriptor.
 * @param namelist Pointer to an array of pointers to directory entries.
 * @param filter Optional filter callback, or NULL.
 * @param compar Optional comparison callback, or NULL.
 * @return Number of entries selected, or -1 on error.
 */
int fdscandir(int dirfd, struct dirent ***namelist,
              int (*filter)(const struct dirent *),
              int (*compar)(const struct dirent **, const struct dirent **));

/**
 * @brief Compares two directory entries for sorting alphabetically.
 * @param a Pointer to the first directory entry pointer.
 * @param b Pointer to the second directory entry pointer.
 * @return An integer less than, equal to, or greater than zero if the first
 * string is less than, equal to, or greater than the second string.
 */
int alphasort(const struct dirent **a, const struct dirent **b);

#endif /* _WIN32 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_DIRENT_H */
