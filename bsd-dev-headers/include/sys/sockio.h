/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/sockio.h> */
#ifndef BSD_SYS_SOCKIO_H
#define BSD_SYS_SOCKIO_H

/**
 * @file sockio.h
 * @brief BSD socket I/O control constants (<sys/sockio.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/sockio.h>`).
 */

/* clang-format off */
#include <sys/ioccom.h>
#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) && \
    (defined(__GNUC__) || defined(__clang__))
#if defined(__has_include_next)
#if __has_include_next(<sys/sockio.h>)
#pragma GCC system_header
#include_next <sys/sockio.h>
#endif
#endif
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef SIOCSHIWAT
/** @brief Macro SIOCSHIWAT. */
#define SIOCSHIWAT _IOW('s', 0, int)
#endif
#ifndef SIOCGHIWAT
/** @brief Macro SIOCGHIWAT. */
#define SIOCGHIWAT _IOR('s', 1, int)
#endif
#ifndef SIOCSLOWAT
/** @brief Macro SIOCSLOWAT. */
#define SIOCSLOWAT _IOW('s', 2, int)
#endif
#ifndef SIOCGLOWAT
/** @brief Macro SIOCGLOWAT. */
#define SIOCGLOWAT _IOR('s', 3, int)
#endif
#ifndef SIOCATMARK
/** @brief Macro SIOCATMARK. */
#define SIOCATMARK _IOR('s', 7, int)
#endif
#ifndef SIOCSPGRP
/** @brief Macro SIOCSPGRP. */
#define SIOCSPGRP _IOW('s', 8, int)
#endif
#ifndef SIOCGPGRP
/** @brief Macro SIOCGPGRP. */
#define SIOCGPGRP _IOR('s', 9, int)
#endif
#ifndef SIOCSIFFLAGS
/** @brief Macro SIOCSIFFLAGS. */
#define SIOCSIFFLAGS _IOW('i', 16, int)
#endif
#ifndef SIOCGIFFLAGS
/** @brief Macro SIOCGIFFLAGS. */
#define SIOCGIFFLAGS _IOWR('i', 17, int)
#endif
#ifndef SIOCGIFADDR
/** @brief Macro SIOCGIFADDR. */
#define SIOCGIFADDR _IOWR('i', 33, int)
#endif
#ifndef SIOCGIFDSTADDR
/** @brief Macro SIOCGIFDSTADDR. */
#define SIOCGIFDSTADDR _IOWR('i', 34, int)
#endif
#ifndef SIOCGIFBRDADDR
/** @brief Macro SIOCGIFBRDADDR. */
#define SIOCGIFBRDADDR _IOWR('i', 35, int)
#endif
#ifndef SIOCGIFCONF
/** @brief Macro SIOCGIFCONF. */
#define SIOCGIFCONF _IOWR('i', 36, int)
#endif
#ifndef SIOCGIFNETMASK
/** @brief Macro SIOCGIFNETMASK. */
#define SIOCGIFNETMASK _IOWR('i', 37, int)
#endif
#ifndef SIOCGIFMETRIC
/** @brief Macro SIOCGIFMETRIC. */
#define SIOCGIFMETRIC _IOWR('i', 23, int)
#endif
#ifndef SIOCGIFMTU
/** @brief Macro SIOCGIFMTU. */
#define SIOCGIFMTU _IOWR('i', 51, int)
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_SYS_SOCKIO_H */
