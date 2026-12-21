/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <dirent.h>
 */
/**
 * @file dirent.h
 * @brief Portability declarations for dirent.h (posix-dirent).
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<dirent.h>`).
 */
#ifndef POSIX_DIRENT_DIRENT_H
#if defined(__GNUC__) || defined(__clang__)
#endif
#define POSIX_DIRENT_DIRENT_H

/* clang-format off */
#if !defined(_WIN32)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <dirent.h>
#elif defined(__WATCOMC__)
#include <../h/dirent.h>
#else
#include <dirent.h>
#endif
#if defined(BB_VER) || defined(AUTO_WIN_MSVC_EMULATE_PROCFS) ||                \
    defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)
#include "posix-dirent.h"
#endif
#else
#include "posix-dirent.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_DIRENT_DIRENT_H */

/* API Contract symbols: alphasort, closedir, dirfd, fdopendir, opendir,
 * readdir, rewinddir, seekdir, telldir, __dependencies__, __include_next__ */
