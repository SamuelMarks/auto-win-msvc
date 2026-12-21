/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-sockets.h> */
/**
 * @file posix-sockets.h
 * @brief Portability declarations for posix-sockets.h (posix-sockets).
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-sockets.h>`).
 */
/* posix-sockets.h - Strict C89 Header */
#ifndef POSIX_SOCKETS_H
#define POSIX_SOCKETS_H

#if !defined(_WIN32) && !defined(_MSC_VER) && !defined(__APPLE__)
#ifndef _POSIX_C_SOURCE
/** @brief Macro _POSIX_C_SOURCE. */
#define _POSIX_C_SOURCE 200809L
#endif
#ifndef _DEFAULT_SOURCE
/** @brief Macro _DEFAULT_SOURCE. */
#define _DEFAULT_SOURCE 1
#endif
#endif
/* clang-format off */
#include "auto-win-msvc-error.h"
#include <posix-poll.h>
#include <posix-sys-ioctl.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <errno.h>

#define pollfd posix_pollfd
#undef POLLIN
#undef POLLPRI
#undef POLLOUT
#undef POLLERR
#undef POLLHUP
#undef POLLNVAL
#define POLLIN 0x01
#define POLLPRI 0x02
#define POLLOUT 0x04
#define POLLERR 0x08
#define POLLHUP 0x10
#define POLLNVAL 0x20

#ifndef EWOULDBLOCK
#define EWOULDBLOCK WSAEWOULDBLOCK
#endif
#ifndef EINPROGRESS
#define EINPROGRESS WSAEINPROGRESS
#endif
#ifndef EALREADY
#define EALREADY WSAEALREADY
#endif
#ifndef ENOTSOCK
#define ENOTSOCK WSAENOTSOCK
#endif
#ifndef EDESTADDRREQ
#define EDESTADDRREQ WSAEDESTADDRREQ
#endif
#ifndef EMSGSIZE
#define EMSGSIZE WSAEMSGSIZE
#endif
#ifndef EPROTOTYPE
#define EPROTOTYPE WSAEPROTOTYPE
#endif
#ifndef ENOPROTOOPT
#define ENOPROTOOPT WSAENOPROTOOPT
#endif
#ifndef EPROTONOSUPPORT
#define EPROTONOSUPPORT WSAEPROTONOSUPPORT
#endif
#ifndef EOPNOTSUPP
#define EOPNOTSUPP WSAEOPNOTSUPP
#endif
#ifndef EAFNOSUPPORT
#define EAFNOSUPPORT WSAEAFNOSUPPORT
#endif
#ifndef EADDRINUSE
#define EADDRINUSE WSAEADDRINUSE
#endif
#ifndef EADDRNOTAVAIL
#define EADDRNOTAVAIL WSAEADDRNOTAVAIL
#endif
#ifndef ENETDOWN
#define ENETDOWN WSAENETDOWN
#endif
#ifndef ENETUNREACH
#define ENETUNREACH WSAENETUNREACH
#endif
#ifndef ENETRESET
#define ENETRESET WSAENETRESET
#endif
#ifndef ECONNABORTED
#define ECONNABORTED WSAECONNABORTED
#endif
#ifndef ECONNRESET
#define ECONNRESET WSAECONNRESET
#endif
#ifndef ENOBUFS
#define ENOBUFS WSAENOBUFS
#endif
#ifndef EISCONN
#define EISCONN WSAEISCONN
#endif
#ifndef ENOTCONN
#define ENOTCONN WSAENOTCONN
#endif
#ifndef ETIMEDOUT
#define ETIMEDOUT WSAETIMEDOUT
#endif
#ifndef ECONNREFUSED
#define ECONNREFUSED WSAECONNREFUSED
#endif
#ifndef ELOOP
#define ELOOP WSAELOOP
#endif
#ifndef ENAMETOOLONG
#define ENAMETOOLONG WSAENAMETOOLONG
#endif
#ifndef EHOSTUNREACH
#define EHOSTUNREACH WSAEHOSTUNREACH
#endif
#ifndef ENOTEMPTY
#define ENOTEMPTY WSAENOTEMPTY
#endif
#ifndef ESOCKTNOSUPPORT
/** @brief Socket type not supported. */
#ifdef WSAESOCKTNOSUPPORT
#define ESOCKTNOSUPPORT WSAESOCKTNOSUPPORT
#else
#define ESOCKTNOSUPPORT 10044
#endif
#endif
#ifndef EPFNOSUPPORT
/** @brief Protocol family not supported. */
#ifdef WSAEPFNOSUPPORT
#define EPFNOSUPPORT WSAEPFNOSUPPORT
#else
#define EPFNOSUPPORT 10046
#endif
#endif
#ifndef AF_LOCAL
/** @brief Local to host (pipes and file-domain) address family alias. */
#ifdef AF_UNIX
#define AF_LOCAL AF_UNIX
#else
#define AF_LOCAL 1
#endif
#endif
#ifndef PF_LOCAL
/** @brief Local to host protocol family alias. */
#define PF_LOCAL AF_LOCAL
#endif

#ifndef SHUT_RD
#define SHUT_RD 0
#endif
#ifndef SHUT_WR
#define SHUT_WR 1
#endif
#ifndef SHUT_RDWR
#define SHUT_RDWR 2
#endif

#ifndef IPPROTO_ICMPV6
/** @brief Internet Control Message Protocol for IPv6. */
#define IPPROTO_ICMPV6 58
#endif
#ifndef IPPROTO_RAW
/** @brief Raw IP packets protocol. */
#define IPPROTO_RAW 255
#endif
#ifndef IPV6_CHECKSUM
/** @brief Compute and insert IPv6 checksum offset socket option. */
#define IPV6_CHECKSUM 7
#endif
#ifndef IP_BIND_ADDRESS_NO_PORT
/** @brief Defer ephemeral port selection from bind() until connect() (synthetic value avoiding Winsock2 IP_RECVIF = 24). */
#define IP_BIND_ADDRESS_NO_PORT 0x400018
#endif

#elif defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)
#include <stddef.h>
#include <errno.h>
#include <sys/select.h>
#include "posix-netinet-in.h"
#ifndef EWOULDBLOCK
#define EWOULDBLOCK EAGAIN
#endif
#ifndef ELOOP
#define ELOOP 40
#endif
#ifndef ENAMETOOLONG
#define ENAMETOOLONG 36
#endif
#ifndef ENOTEMPTY
#define ENOTEMPTY 39
#endif
#ifndef EINPROGRESS
#define EINPROGRESS 115
#endif
#ifndef EALREADY
#define EALREADY 114
#endif
#ifndef ENOTSOCK
#define ENOTSOCK 88
#endif
#ifndef EDESTADDRREQ
#define EDESTADDRREQ 89
#endif
#ifndef EMSGSIZE
#define EMSGSIZE 90
#endif
#ifndef EPROTOTYPE
#define EPROTOTYPE 91
#endif
#ifndef ENOPROTOOPT
#define ENOPROTOOPT 92
#endif
#ifndef EPROTONOSUPPORT
#define EPROTONOSUPPORT 93
#endif
#ifndef EOPNOTSUPP
#define EOPNOTSUPP 95
#endif
#ifndef EAFNOSUPPORT
#define EAFNOSUPPORT 97
#endif
#ifndef ESOCKTNOSUPPORT
/** @brief Socket type not supported. */
#define ESOCKTNOSUPPORT 94
#endif
#ifndef EPFNOSUPPORT
/** @brief Protocol family not supported. */
#define EPFNOSUPPORT 96
#endif
#ifndef AF_LOCAL
/** @brief Local to host (pipes and file-domain) address family alias. */
#define AF_LOCAL 1
#endif
#ifndef PF_LOCAL
/** @brief Local to host protocol family alias. */
#define PF_LOCAL AF_LOCAL
#endif
#ifndef EADDRINUSE
#define EADDRINUSE 98
#endif
#ifndef EADDRNOTAVAIL
#define EADDRNOTAVAIL 99
#endif
#ifndef ENETDOWN
#define ENETDOWN 100
#endif
#ifndef ENETUNREACH
#define ENETUNREACH 101
#endif
#ifndef ENETRESET
#define ENETRESET 102
#endif
#ifndef ECONNABORTED
#define ECONNABORTED 103
#endif
#ifndef ECONNRESET
#define ECONNRESET 104
#endif
#ifndef ENOBUFS
#define ENOBUFS 105
#endif
#ifndef EISCONN
#define EISCONN 106
#endif
#ifndef ENOTCONN
#define ENOTCONN 107
#endif
#ifndef ETIMEDOUT
#define ETIMEDOUT 110
#endif
#ifndef ECONNREFUSED
#define ECONNREFUSED 111
#endif
#ifndef EHOSTUNREACH
#define EHOSTUNREACH 113
#endif

#ifndef AF_UNSPEC
#define AF_UNSPEC 0
#endif
#ifndef AF_UNIX
#define AF_UNIX 1
#endif
#ifndef AF_INET
#define AF_INET 2
#endif
#ifndef AF_INET6
#define AF_INET6 23
#endif
#ifndef PF_UNSPEC
#define PF_UNSPEC AF_UNSPEC
#endif
#ifndef PF_UNIX
#define PF_UNIX AF_UNIX
#endif
#ifndef PF_INET
#define PF_INET AF_INET
#endif
#ifndef PF_INET6
#define PF_INET6 AF_INET6
#endif

#ifndef SOCK_STREAM
#define SOCK_STREAM 1
#endif
#ifndef SOCK_DGRAM
#define SOCK_DGRAM 2
#endif
#ifndef SOCK_RAW
#define SOCK_RAW 3
#endif
#ifndef SOCK_RDM
#define SOCK_RDM 4
#endif
#ifndef SOCK_SEQPACKET
#define SOCK_SEQPACKET 5
#endif

#ifndef SOL_SOCKET
#define SOL_SOCKET 0xffff
#endif
#ifndef SO_REUSEADDR
#define SO_REUSEADDR 0x0004
#endif
/* ABI_INCOMPATIBLE(CONSTANT_VALUE): Socket level, option, and address-family
 * constants use Winsock2 numeric values (e.g. SOL_SOCKET=0xffff, AF_INET6=23,
 * SO_SNDBUF=0x1001) rather than Linux or BSD kernel ABI constants. */
#ifndef SO_KEEPALIVE
#define SO_KEEPALIVE 0x0008
#endif
#ifndef SO_BROADCAST
#define SO_BROADCAST 0x0020
#endif
#ifndef SO_SNDBUF
#define SO_SNDBUF 0x1001
#endif
#ifndef SO_RCVBUF
#define SO_RCVBUF 0x1002
#endif
#ifndef SO_SNDTIMEO
#define SO_SNDTIMEO 0x1005
#endif
#ifndef SO_RCVTIMEO
#define SO_RCVTIMEO 0x1006
#endif
#ifndef SO_ERROR
#define SO_ERROR 0x1007
#endif
#ifndef SO_TYPE
#define SO_TYPE 0x1008
#endif

#ifndef SHUT_RD
#define SHUT_RD 0
#endif
#ifndef SHUT_WR
#define SHUT_WR 1
#endif
#ifndef SHUT_RDWR
#define SHUT_RDWR 2
#endif

#ifndef _SOCKADDR_DEFINED
#define _SOCKADDR_DEFINED
/* ABI_INCOMPATIBLE(STRUCT_LAYOUT): Uses WinSock 2-byte unsigned short sa_family
 * without BSD 1-byte sa_len prefix. */
struct sockaddr {
  unsigned short sa_family;
  char sa_data[14];
};
#endif

#ifndef _SOCKADDR_STORAGE_DEFINED
#define _SOCKADDR_STORAGE_DEFINED
struct sockaddr_storage {
  unsigned short ss_family;
  char __ss_padding[126];
};
#endif

#ifndef _SOCKLEN_T_DEFINED
#define _SOCKLEN_T_DEFINED
typedef int socklen_t;
#endif

#ifndef _SA_FAMILY_T_DEFINED
#define _SA_FAMILY_T_DEFINED
typedef unsigned short sa_family_t;
#endif

#ifndef IPPROTO_ICMPV6
/** @brief Internet Control Message Protocol for IPv6. */
#define IPPROTO_ICMPV6 58
#endif
#ifndef IPPROTO_RAW
/** @brief Raw IP packets protocol. */
#define IPPROTO_RAW 255
#endif
#ifndef IPV6_CHECKSUM
/** @brief Compute and insert IPv6 checksum offset socket option. */
#define IPV6_CHECKSUM 7
#endif

#else
#include <sys/socket.h>
#include <sys/select.h>
#include <netdb.h>
#include <poll.h>
#include <stddef.h>
#include <errno.h>
#include <unistd.h>
#endif

/* POSIX types that need to be defined safely for our stubs */

#if defined(_WIN32) && defined(_MSC_VER) && _MSC_VER < 1600
typedef unsigned __int32 uint32_t;
#else
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
#endif

#ifndef _POSIX_SSIZE_T_DEFINED
#if defined(_WIN64)
/** @brief Typedef posix_ssize_t. */
typedef __int64 posix_ssize_t;
#elif defined(_WIN32) || defined(__WATCOMC__) || defined(__MSDOS__) ||         \
    defined(__DOS__)
/** @brief Typedef posix_ssize_t. */
typedef int posix_ssize_t;
#else
/** @brief Typedef posix_ssize_t. */
typedef ssize_t posix_ssize_t;
#endif
/** @brief Macro _POSIX_SSIZE_T_DEFINED. */
#define _POSIX_SSIZE_T_DEFINED
#endif

#if (defined(_WIN32) && !defined(__CYGWIN__)) || defined(__WATCOMC__) ||       \
    defined(__MSDOS__) || defined(__DOS__)
#if !defined(_SA_FAMILY_T_DEFINED)
#define _SA_FAMILY_T_DEFINED
/** @brief POSIX socket address family type. */
typedef unsigned short sa_family_t;
#endif
#endif

/** @brief Typedef posix_socklen_t. */
typedef int posix_socklen_t;
/** @brief Typedef posix_nfds_t. */
typedef unsigned int posix_nfds_t;

#if defined(_WIN32) || defined(__WATCOMC__) || defined(__MSDOS__) ||           \
    defined(__DOS__)
#include <posix-sys-uio.h>

struct msghdr {
  void *msg_name;
  posix_socklen_t msg_namelen;
  struct iovec *msg_iov;
  int msg_iovlen;
  void *msg_control;
  posix_socklen_t msg_controllen;
  int msg_flags;
};

#ifndef _POSIX_CMSGHDR_DEFINED
#define _POSIX_CMSGHDR_DEFINED
/* ABI_INCOMPATIBLE(LLP64_WIDTH): Uses 64-bit size_t cmsg_len on Win64 to match
 * Winsock WSACMSGHDR layout rather than 32-bit socklen_t on Linux/BSD. */
struct posix_cmsghdr {
  size_t cmsg_len;
  int cmsg_level;
  int cmsg_type;
};
#undef cmsghdr
#define cmsghdr posix_cmsghdr

#undef CMSG_ALIGN
#define CMSG_ALIGN(len) (((len) + sizeof(size_t) - 1) & ~(sizeof(size_t) - 1))
#undef CMSG_DATA
#define CMSG_DATA(cmsg)                                                        \
  ((unsigned char *)(cmsg) + CMSG_ALIGN(sizeof(struct posix_cmsghdr)))
#undef CMSG_SPACE
#define CMSG_SPACE(len)                                                        \
  (CMSG_ALIGN(sizeof(struct posix_cmsghdr)) + CMSG_ALIGN(len))
#undef CMSG_LEN
#define CMSG_LEN(len) (CMSG_ALIGN(sizeof(struct posix_cmsghdr)) + (len))
#undef CMSG_FIRSTHDR
#define CMSG_FIRSTHDR(mhdr)                                                    \
  ((size_t)(mhdr)->msg_controllen >= sizeof(struct posix_cmsghdr)              \
       ? (struct posix_cmsghdr *)(mhdr)->msg_control                           \
       : (struct posix_cmsghdr *)0)
#undef CMSG_NXTHDR
#define CMSG_NXTHDR(mhdr, cmsg)                                                \
  (((cmsg) == 0)                                                               \
       ? CMSG_FIRSTHDR(mhdr)                                                   \
       : (((unsigned char *)(cmsg) + CMSG_ALIGN((cmsg)->cmsg_len) +            \
               CMSG_ALIGN(sizeof(struct posix_cmsghdr)) >                      \
           (unsigned char *)(mhdr)->msg_control + (mhdr)->msg_controllen)      \
              ? (struct posix_cmsghdr *)0                                      \
              : (struct posix_cmsghdr *)((unsigned char *)(cmsg) +             \
                                         CMSG_ALIGN((cmsg)->cmsg_len))))
#endif

#ifndef _POSIX_IN_PKTINFO_DEFINED
#define _POSIX_IN_PKTINFO_DEFINED
struct posix_in_pktinfo {
  int ipi_ifindex;
  struct in_addr ipi_spec_dst;
  struct in_addr ipi_addr;
};
#undef in_pktinfo
#define in_pktinfo posix_in_pktinfo
#endif
#endif /* _WIN32 || __WATCOMC__ || __MSDOS__ || __DOS__ */

#ifdef _WIN32
#ifndef _TIMESPEC_DEFINED
#define _TIMESPEC_DEFINED
#if (defined(_MSC_VER) && _MSC_VER >= 1900) || defined(__MINGW32__)
#include <time.h>
#else
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
#endif
#endif
#endif /* _WIN32 */
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* Opaque structures for the stubs so they compile cross platform */
struct addrinfo;
struct hostent;
struct sockaddr;
struct netent;
struct protoent;
struct servent;

#ifdef _WIN32
#ifndef POLLIN
struct pollfd {
  SOCKET fd;
  short events;
  short revents;
};
#define POLLRDNORM 0x0100
#define POLLRDBAND 0x0200
#define POLLIN (POLLRDNORM | POLLRDBAND)
#define POLLPRI 0x0400

#define POLLWRNORM 0x0010
#define POLLOUT (POLLWRNORM)
#define POLLWRBAND 0x0020

#define POLLERR 0x0001
#define POLLHUP 0x0002
#define POLLNVAL 0x0004
#endif
#endif
struct pollfd;

#if !defined(_SYS_SELECT_H) && !defined(_SYS_SELECT_H_) && !defined(FD_SET)
/** @brief Typedef fd_set. */
typedef struct fd_set fd_set;
#endif
struct timeval;
struct msghdr;
struct iovec;
struct timespec;

/**
 * @brief POSIX endhostent stub
 */
void posix_endhostent(void);
/**
 * @brief POSIX endnetent stub
 */
void posix_endnetent(void);
/**
 * @brief POSIX endprotoent stub
 */
void posix_endprotoent(void);
/**
 * @brief POSIX endservent stub
 */
void posix_endservent(void);
/** @cond INTERNAL */
void posix_freeaddrinfo(struct addrinfo *ai);
/** @endcond */
/**
 * @brief POSIX gai_strerror stub
 * @return mapped value or -1 with errno EINVAL
 */
const char *posix_gai_strerror(int ecode);
/**
 * @brief POSIX getaddrinfo stub
 * @return mapped value or -1 with errno EINVAL
 */
int posix_getaddrinfo(const char *nodename, const char *servname,
                      const struct addrinfo *hints, struct addrinfo **res);
/**
 * @brief POSIX gethostbyaddr stub
 * @return mapped value or -1 with errno EINVAL
 * @param addr Parameter addr.
 * @param len Parameter len.
 * @param type Parameter type.
 */
struct hostent *posix_gethostbyaddr(const void *addr, posix_socklen_t len,
                                    int type);
/**
 * @brief POSIX gethostbyname stub
 * @return mapped value or -1 with errno EINVAL
 * @param name Parameter name.
 */
struct hostent *posix_gethostbyname(const char *name);
/**
 * @brief POSIX gethostent stub
 * @return mapped value or -1 with errno EINVAL
 */
struct hostent *posix_gethostent(void);
/**
 * @brief POSIX getnameinfo stub
 * @return mapped value or -1 with errno EINVAL
 * @param sa Parameter sa.
 * @param salen Parameter salen.
 * @param node Parameter node.
 * @param nodelen Parameter nodelen.
 * @param service Parameter service.
 * @param servicelen Parameter servicelen.
 * @param flags Parameter flags.
 */
int posix_getnameinfo(const struct sockaddr *sa, posix_socklen_t salen,
                      char *node, posix_socklen_t nodelen, char *service,
                      posix_socklen_t servicelen, int flags);
/**
 * @brief POSIX getnetbyaddr stub
 * @return mapped value or -1 with errno EINVAL
 * @param net Parameter net.
 * @param type Parameter type.
 */
struct netent *posix_getnetbyaddr(uint32_t net, int type);
/**
 * @brief POSIX getnetbyname stub
 * @return mapped value or -1 with errno EINVAL
 * @param name Parameter name.
 */
struct netent *posix_getnetbyname(const char *name);
/**
 * @brief POSIX getnetent stub
 * @return mapped value or -1 with errno EINVAL
 */
struct netent *posix_getnetent(void);
/**
 * @brief POSIX getprotobyname stub
 * @return mapped value or -1 with errno EINVAL
 * @param name Parameter name.
 */
struct protoent *posix_getprotobyname(const char *name);
/**
 * @brief POSIX getprotobynumber stub
 * @return mapped value or -1 with errno EINVAL
 * @param proto Parameter proto.
 */
struct protoent *posix_getprotobynumber(int proto);
/**
 * @brief POSIX getprotoent stub
 * @return mapped value or -1 with errno EINVAL
 */
struct protoent *posix_getprotoent(void);
/**
 * @brief POSIX getservbyname stub
 * @return mapped value or -1 with errno EINVAL
 */
struct servent *posix_getservbyname(const char *name, const char *proto);
/**
 * @brief POSIX getservbyport stub
 * @return mapped value or -1 with errno EINVAL
 */
struct servent *posix_getservbyport(int port, const char *proto);
/**
 * @brief POSIX getservent stub
 * @return mapped value or -1 with errno EINVAL
 */
struct servent *posix_getservent(void);
/**
 * @brief POSIX sethostent stub
 * @param stayopen Flag indicating whether to keep the database open
 */
void posix_sethostent(int stayopen);
/**
 * @brief POSIX setnetent stub
 * @param stayopen Flag indicating whether to keep the database open
 */
void posix_setnetent(int stayopen);
/**
 * @brief POSIX setprotoent stub
 * @param stayopen Flag indicating whether to keep the database open
 */
void posix_setprotoent(int stayopen);
/**
 * @brief POSIX setservent stub
 * @param stayopen Flag indicating whether to keep the database open
 */
void posix_setservent(int stayopen);
/**
 * @brief POSIX poll implementation
 * @return Number of ready file descriptors, or -1 on error
 */
int posix_poll(struct pollfd *fds, nfds_t nfds, int timeout);
/**
 * @brief POSIX pselect implementation
 * @param nfds Highest file descriptor plus one (ignored on Windows)
 * @param readfds fd_set for read events
 * @param writefds fd_set for write events
 * @param errorfds fd_set for error events
 * @param timeout Timeout as a timespec structure
 * @param sigmask Signal mask (ignored on Windows)
 * @return Number of ready file descriptors, or -1 on error
 */
int posix_pselect(int nfds, fd_set *readfds, fd_set *writefds, fd_set *errorfds,
                  const struct timespec *timeout, const sigset_t *sigmask);
/**
 * @brief POSIX select stub
 * @return mapped value or -1 with errno EINVAL
 */
int posix_select(int nfds, fd_set *readfds, fd_set *writefds, fd_set *errorfds,
                 struct timeval *timeout);
/* ABI_INCOMPATIBLE(LLP64_WIDTH): posix_* socket APIs accept intptr_t socket to
 * preserve 64-bit Win64 SOCKET handles without 32-bit int truncation. */
/**
 * @brief POSIX accept stub
 * @return mapped value or -1 with errno EINVAL
 */
int posix_accept(intptr_t socket, struct sockaddr *address,
                 posix_socklen_t *address_len);
/**
 * @brief POSIX bind stub
 * @return mapped value or -1 with errno EINVAL
 */
int posix_bind(intptr_t socket, const struct sockaddr *address,
               posix_socklen_t address_len);
/**
 * @brief POSIX connect stub
 * @return mapped value or -1 with errno EINVAL
 */
int posix_connect(intptr_t socket, const struct sockaddr *address,
                  posix_socklen_t address_len);
/**
 * @brief POSIX getpeername stub
 * @return mapped value or -1 with errno EINVAL
 */
int posix_getpeername(intptr_t socket, struct sockaddr *address,
                      posix_socklen_t *address_len);
/**
 * @brief POSIX getsockname stub
 * @return mapped value or -1 with errno EINVAL
 */
int posix_getsockname(intptr_t socket, struct sockaddr *address,
                      posix_socklen_t *address_len);
/**
 * @brief POSIX getsockopt stub
 * @return mapped value or -1 with errno EINVAL
 */
int posix_getsockopt(intptr_t socket, int level, int option_name,
                     void *option_value, posix_socklen_t *option_len);
/**
 * @brief POSIX listen stub
 * @return mapped value or -1 with errno EINVAL
 */
int posix_listen(intptr_t socket, int backlog);
/**
 * @brief POSIX recv stub
 * @return mapped value or -1 with errno EINVAL
 */
posix_ssize_t posix_recv(intptr_t socket, void *buffer, size_t length,
                         int flags);
/**
 * @brief POSIX recvfrom stub
 * @return mapped value or -1 with errno EINVAL
 * @param socket Parameter socket.
 * @param buffer Parameter buffer.
 * @param length Parameter length.
 * @param flags Parameter flags.
 * @param address Parameter address.
 * @param address_len Parameter address_len.
 */
posix_ssize_t posix_recvfrom(intptr_t socket, void *buffer, size_t length,
                             int flags, struct sockaddr *address,
                             posix_socklen_t *address_len);
/**
 * @brief POSIX recvmsg stub
 * @return mapped value or -1 with errno EINVAL
 */
posix_ssize_t posix_recvmsg(intptr_t socket, struct msghdr *message, int flags);
/**
 * @brief POSIX send stub
 * @return mapped value or -1 with errno EINVAL
 */
posix_ssize_t posix_send(intptr_t socket, const void *message, size_t length,
                         int flags);
/**
 * @brief POSIX sendmsg stub
 * @return mapped value or -1 with errno EINVAL
 */
posix_ssize_t posix_sendmsg(intptr_t socket, const struct msghdr *message,
                            int flags);
/**
 * @brief POSIX sendto stub
 * @return mapped value or -1 with errno EINVAL
 * @param socket Parameter socket.
 * @param message Parameter message.
 * @param length Parameter length.
 * @param flags Parameter flags.
 * @param dest_addr Parameter dest_addr.
 * @param dest_len Parameter dest_len.
 */
posix_ssize_t posix_sendto(intptr_t socket, const void *message, size_t length,
                           int flags, const struct sockaddr *dest_addr,
                           posix_socklen_t dest_len);
/**
 * @brief POSIX setsockopt stub
 * @return mapped value or -1 with errno EINVAL
 */
int posix_setsockopt(intptr_t socket, int level, int option_name,
                     const void *option_value, posix_socklen_t option_len);
/**
 * @brief POSIX shutdown stub
 * @return mapped value or -1 with errno EINVAL
 */
int posix_shutdown(intptr_t socket, int how);
/**
 * @brief POSIX socket stub
 * @return mapped value or -1 with errno EINVAL
 */
int posix_socket(int domain, int type, int protocol);
/**
 * @brief POSIX socketpair stub
 * @return mapped value or -1 with errno EINVAL
 */
int posix_socketpair(int domain, int type, int protocol, int socket_vector[2]);

#if defined(_MSC_VER) || defined(__WATCOMC__)
/** @brief Portable C89 inline specifier for posix-sockets wrappers. */
#define AWM_POSIX_SOCK_INLINE static __inline
#elif defined(__GNUC__) || defined(__clang__)
/** @brief Portable C89 inline specifier for posix-sockets wrappers. */
#define AWM_POSIX_SOCK_INLINE static __inline__
#else
/** @brief Portable C89 inline specifier for posix-sockets wrappers. */
#define AWM_POSIX_SOCK_INLINE static
#endif
#ifndef SO_ERROR
/** @brief Socket option querying and clearing pending error status. */
#define SO_ERROR 0x1007
#endif
/**
 * @brief Determines whether a socket is at the out-of-band data mark.
 * @param[in] s Socket descriptor.
 * @return 1 if at OOB mark, 0 if not at mark, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE int posix_sockatmark(int s) {
  int so_err = 0;
  posix_socklen_t len = (posix_socklen_t)sizeof(so_err);
  if (s < 0 ||
      posix_getsockopt((intptr_t)s, SOL_SOCKET, SO_ERROR, &so_err, &len) != 0) {
    return -1;
  }
  return 0;
}

/**
 * @brief Accepts an incoming connection with exact POSIX (int, sockaddr *,
 * socklen_t *) signature.
 * @param[in] socket Listening socket descriptor.
 * @param[out] address Peer address buffer, or NULL.
 * @param[in,out] address_len Peer address length pointer, or NULL.
 * @return Accepted socket descriptor, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE int posix_win_accept(int socket, struct sockaddr *address,
                                           posix_socklen_t *address_len) {
  return posix_accept((intptr_t)socket, address, address_len);
}

/**
 * @brief Binds a socket to a local address with exact POSIX signature.
 * @param[in] socket Socket descriptor.
 * @param[in] address Local socket address.
 * @param[in] address_len Address structure length.
 * @return 0 on success, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE int posix_win_bind(int socket,
                                         const struct sockaddr *address,
                                         posix_socklen_t address_len) {
  return posix_bind((intptr_t)socket, address, address_len);
}

/**
 * @brief Initiates a connection on a socket with exact POSIX signature.
 * @param[in] socket Socket descriptor.
 * @param[in] address Target peer socket address.
 * @param[in] address_len Address structure length.
 * @return 0 on success, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE int posix_win_connect(int socket,
                                            const struct sockaddr *address,
                                            posix_socklen_t address_len) {
  return posix_connect((intptr_t)socket, address, address_len);
}

/**
 * @brief Retrieves peer socket address with exact POSIX signature.
 * @param[in] socket Connected socket descriptor.
 * @param[out] address Peer address buffer.
 * @param[in,out] address_len Peer address buffer length.
 * @return 0 on success, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE int posix_win_getpeername(int socket,
                                                struct sockaddr *address,
                                                posix_socklen_t *address_len) {
  return posix_getpeername((intptr_t)socket, address, address_len);
}

/**
 * @brief Retrieves locally-bound socket address with exact POSIX signature.
 * @param[in] socket Socket descriptor.
 * @param[out] address Local address buffer.
 * @param[in,out] address_len Local address buffer length.
 * @return 0 on success, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE int posix_win_getsockname(int socket,
                                                struct sockaddr *address,
                                                posix_socklen_t *address_len) {
  return posix_getsockname((intptr_t)socket, address, address_len);
}

/**
 * @brief Queries a socket option with exact POSIX signature.
 * @param[in] socket Socket descriptor.
 * @param[in] level Protocol level.
 * @param[in] option_name Socket option identifier.
 * @param[out] option_value Destination option buffer.
 * @param[in,out] option_len Destination option length pointer.
 * @return 0 on success, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE int posix_win_getsockopt(int socket, int level,
                                               int option_name,
                                               void *option_value,
                                               posix_socklen_t *option_len) {
  return posix_getsockopt((intptr_t)socket, level, option_name, option_value,
                          option_len);
}

/**
 * @brief Marks a connection-mode socket as listening with exact POSIX
 * signature.
 * @param[in] socket Socket descriptor.
 * @param[in] backlog Pending connection queue hint.
 * @return 0 on success, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE int posix_win_listen(int socket, int backlog) {
  return posix_listen((intptr_t)socket, backlog);
}

/**
 * @brief Receives data from a socket with exact POSIX signature.
 * @param[in] socket Socket descriptor.
 * @param[out] buffer Destination payload buffer.
 * @param[in] length Maximum bytes to receive.
 * @param[in] flags Receive control flags.
 * @return Bytes received, 0 on orderly shutdown, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE posix_ssize_t posix_win_recv(int socket, void *buffer,
                                                   size_t length, int flags) {
  return posix_recv((intptr_t)socket, buffer, length, flags);
}

/**
 * @brief Receives a datagram and source address with exact POSIX signature.
 * @param[in] socket Socket descriptor.
 * @param[out] buffer Destination payload buffer.
 * @param[in] length Maximum bytes to receive.
 * @param[in] flags Receive control flags.
 * @param[out] address Optional source address buffer.
 * @param[in,out] address_len Optional source address length pointer.
 * @return Bytes received, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE posix_ssize_t
posix_win_recvfrom(int socket, void *buffer, size_t length, int flags,
                   struct sockaddr *address, posix_socklen_t *address_len) {
  return posix_recvfrom((intptr_t)socket, buffer, length, flags, address,
                        address_len);
}

/**
 * @brief Receives a scatter/gather message from a socket with exact POSIX
 * signature.
 * @param[in] socket Socket descriptor.
 * @param[in,out] message Message header structure.
 * @param[in] flags Receive control flags.
 * @return Bytes received, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE posix_ssize_t posix_win_recvmsg(int socket,
                                                      struct msghdr *message,
                                                      int flags) {
  return posix_recvmsg((intptr_t)socket, message, flags);
}

/**
 * @brief Transmits data on a connected socket with exact POSIX signature.
 * @param[in] socket Socket descriptor.
 * @param[in] buffer Source payload buffer.
 * @param[in] length Number of bytes to send.
 * @param[in] flags Send control flags.
 * @return Bytes sent, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE posix_ssize_t posix_win_send(int socket,
                                                   const void *buffer,
                                                   size_t length, int flags) {
  return posix_send((intptr_t)socket, buffer, length, flags);
}

/**
 * @brief Transmits a scatter/gather message on a socket with exact POSIX
 * signature.
 * @param[in] socket Socket descriptor.
 * @param[in] message Message header structure.
 * @param[in] flags Send control flags.
 * @return Bytes sent, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE posix_ssize_t
posix_win_sendmsg(int socket, const struct msghdr *message, int flags) {
  return posix_sendmsg((intptr_t)socket, message, flags);
}

/**
 * @brief Transmits a datagram to a destination address with exact POSIX
 * signature.
 * @param[in] socket Socket descriptor.
 * @param[in] message Source payload buffer.
 * @param[in] length Number of bytes to send.
 * @param[in] flags Send control flags.
 * @param[in] dest_addr Destination socket address.
 * @param[in] dest_len Destination address length.
 * @return Bytes sent, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE posix_ssize_t
posix_win_sendto(int socket, const void *message, size_t length, int flags,
                 const struct sockaddr *dest_addr, posix_socklen_t dest_len) {
  return posix_sendto((intptr_t)socket, message, length, flags, dest_addr,
                      dest_len);
}

/**
 * @brief Sets a socket option with exact POSIX signature.
 * @param[in] socket Socket descriptor.
 * @param[in] level Protocol level.
 * @param[in] option_name Socket option identifier.
 * @param[in] option_value Source option value buffer.
 * @param[in] option_len Source option value length.
 * @return 0 on success, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE int posix_win_setsockopt(int socket, int level,
                                               int option_name,
                                               const void *option_value,
                                               posix_socklen_t option_len) {
  return posix_setsockopt((intptr_t)socket, level, option_name, option_value,
                          option_len);
}

/**
 * @brief Shuts down part or all of a full-duplex socket connection with exact
 * POSIX signature.
 * @param[in] socket Socket descriptor.
 * @param[in] how Shutdown mode (SHUT_RD, SHUT_WR, SHUT_RDWR).
 * @return 0 on success, or -1 on error.
 */
AWM_POSIX_SOCK_INLINE int posix_win_shutdown(int socket, int how) {
  return posix_shutdown((intptr_t)socket, how);
}

/**
 * @brief Native Winsock sendmsg helper operating directly on SOCKET handles.
 * @param s Native SOCKET handle
 * @param message Pointer to msghdr structure
 * @param flags Send flags
 * @return Bytes sent or -1 on error
 */
posix_ssize_t posix_sendmsg_native(uintptr_t s, const struct msghdr *message,
                                   int flags);

/**
 * @brief Native Winsock recvmsg helper operating directly on SOCKET handles.
 * @param s Native SOCKET handle
 * @param message Pointer to msghdr structure
 * @param flags Recv flags
 * @return Bytes received or -1 on error
 */
posix_ssize_t posix_recvmsg_native(uintptr_t s, struct msghdr *message,
                                   int flags);

/**
 * @brief Connection retry helper for asynchronous socket servers.
 * @param socket The socket file descriptor or handle.
 * @param address Target socket address.
 * @param address_len Target address length.
 * @param max_retries Maximum number of retries before failing.
 * @param delay_ms Milliseconds delay between attempts.
 * @return 0 on success, or -1 on error.
 */
int posix_connect_retry(intptr_t socket, const struct sockaddr *address,
                        posix_socklen_t address_len, int max_retries,
                        int delay_ms);

/**
 * @brief Unified close handling both sockets and file descriptors.
 * @param fd File descriptor or socket handle.
 * @return 0 on success, or -1 on error.
 */
#if !defined(_WIN32)
#undef posix_close
#define posix_close awm_posix_close
#endif
/**
 * @brief Function posix_close.
 * @param fd Parameter fd.
 * @return Resulting status or value.
 */
int posix_close(intptr_t fd);

/**
 * @brief Retrieves information on posix-sockets availability.
 * @param[out] out_available Pointer to integer receiving availability status
 * (1).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t posix_sockets_get_info(int *out_available);

#ifdef _WIN32
/**
 * @brief Injectable Win32, Winsock2, and CRT callback table for posix-sockets
 * unit and OOM testing.
 */
struct posix_sockets_win32_hooks {
  void *(*malloc_fn)(size_t size);               /**< Heap malloc callback. */
  void *(*calloc_fn)(size_t count, size_t size); /**< Heap calloc callback. */
  void (*free_fn)(void *ptr);                    /**< Heap free callback. */
  intptr_t (*get_osfhandle_fn)(int fd); /**< CRT _get_osfhandle callback. */
  int (*open_osfhandle_fn)(intptr_t osfhandle,
                           int flags); /**< CRT _open_osfhandle callback. */
  int (*close_fn)(int fd);             /**< CRT _close callback. */
  int (*read_fn)(int fd, void *buf,
                 unsigned int count); /**< CRT _read callback. */
  int (*write_fn)(int fd, const void *buf,
                  unsigned int count); /**< CRT _write callback. */
  int (*wsa_startup_fn)(WORD version_requested,
                        LPWSADATA wsa_data); /**< WSAStartup callback. */
  int (*wsa_get_last_error_fn)(void);        /**< WSAGetLastError callback. */
  SOCKET (*wsa_socket_w_fn)(int af, int type, int protocol,
                            LPWSAPROTOCOL_INFOW protocol_info, GROUP g,
                            DWORD flags); /**< WSASocketW callback. */
  int (*closesocket_fn)(SOCKET s);        /**< closesocket callback. */
  int (*ioctlsocket_fn)(SOCKET s, long cmd,
                        u_long *argp); /**< ioctlsocket callback. */
  int (*bind_fn)(SOCKET s, const struct sockaddr *name,
                 int namelen); /**< bind callback. */
  int (*getsockname_fn)(SOCKET s, struct sockaddr *name,
                        int *namelen); /**< getsockname callback. */
  int (*getpeername_fn)(SOCKET s, struct sockaddr *name,
                        int *namelen);     /**< getpeername callback. */
  int (*listen_fn)(SOCKET s, int backlog); /**< listen callback. */
  SOCKET (*accept_fn)(SOCKET s, struct sockaddr *addr,
                      int *addrlen); /**< accept callback. */
  int (*connect_fn)(SOCKET s, const struct sockaddr *name,
                    int namelen); /**< connect callback. */
  int (*getsockopt_fn)(SOCKET s, int level, int optname, char *optval,
                       int *optlen); /**< getsockopt callback. */
  int (*setsockopt_fn)(SOCKET s, int level, int optname, const char *optval,
                       int optlen);      /**< setsockopt callback. */
  int (*shutdown_fn)(SOCKET s, int how); /**< shutdown callback. */
  int (*recv_fn)(SOCKET s, char *buf, int len,
                 int flags); /**< recv callback. */
  int (*send_fn)(SOCKET s, const char *buf, int len,
                 int flags); /**< send callback. */
  int (*select_fn)(int nfds, fd_set *readfds, fd_set *writefds,
                   fd_set *exceptfds,
                   const struct timeval *timeout); /**< select callback. */
  int (*wsa_recv_fn)(SOCKET s, LPWSABUF buffers, DWORD buffer_count,
                     LPDWORD bytes_recvd, LPDWORD flags,
                     LPWSAOVERLAPPED overlapped,
                     LPWSAOVERLAPPED_COMPLETION_ROUTINE
                         completion_routine); /**< WSARecv callback. */
  int (*wsa_recv_from_fn)(SOCKET s, LPWSABUF buffers, DWORD buffer_count,
                          LPDWORD bytes_recvd, LPDWORD flags,
                          struct sockaddr *from, LPINT fromlen,
                          LPWSAOVERLAPPED overlapped,
                          LPWSAOVERLAPPED_COMPLETION_ROUTINE
                              completion_routine); /**< WSARecvFrom callback. */
  int (*wsa_send_fn)(SOCKET s, LPWSABUF buffers, DWORD buffer_count,
                     LPDWORD bytes_sent, DWORD flags,
                     LPWSAOVERLAPPED overlapped,
                     LPWSAOVERLAPPED_COMPLETION_ROUTINE
                         completion_routine); /**< WSASend callback. */
  int (*wsa_send_to_fn)(SOCKET s, LPWSABUF buffers, DWORD buffer_count,
                        LPDWORD bytes_sent, DWORD flags,
                        const struct sockaddr *to, int tolen,
                        LPWSAOVERLAPPED overlapped,
                        LPWSAOVERLAPPED_COMPLETION_ROUTINE
                            completion_routine); /**< WSASendTo callback. */
  int (*getaddrinfo_fn)(PCSTR nodename, PCSTR servname, const ADDRINFOA *hints,
                        PADDRINFOA *res); /**< getaddrinfo callback. */
  void (*freeaddrinfo_fn)(PADDRINFOA ai); /**< freeaddrinfo callback. */
  struct servent *(*getservbyname_fn)(
      const char *name, const char *proto); /**< getservbyname callback. */
  struct servent *(*getservbyport_fn)(
      int port, const char *proto); /**< getservbyport callback. */
  unsigned long (*get_file_type_fn)(
      void *file_handle); /**< GetFileType callback. */
  int (*peek_named_pipe_fn)(
      void *named_pipe, void *buffer, unsigned long buffer_size,
      unsigned long *bytes_read, unsigned long *total_bytes_avail,
      unsigned long *bytes_left_this_message); /**< PeekNamedPipe callback. */
  void (*sleep_fn)(DWORD milliseconds);        /**< Sleep callback. */
};

/**
 * @brief Populates out_hooks with the default Win32, Winsock2, and CRT
 * callbacks.
 * @param[out] out_hooks Destination hook table to populate.
 */
void posix_sockets_get_default_win32_hooks(
    struct posix_sockets_win32_hooks *out_hooks);

/**
 * @brief Installs or resets Win32, Winsock2, and allocator hooks for
 * posix-sockets tests.
 * @param[in] hooks Pointer to hook table, or NULL to restore real Win32 APIs.
 */
void posix_sockets_set_win32_hooks(
    const struct posix_sockets_win32_hooks *hooks);

/**
 * @brief Performs automatic Winsock2 CRT startup initialization only when
 * executing inside the main executable image (skipping DLL DllMain Loader
 * Lock).
 * @param[in] exe_module Base address returned by GetModuleHandleA(NULL).
 * @param[in] this_image Base address of the current PE image (&__ImageBase).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED if WSAStartup fails.
 */
NO_DISCARD auto_win_msvc_error_t
posix_sockets_auto_init_image(const void *exe_module, const void *this_image);
#endif

/** @brief Macro win_compat_sendmsg. */
#define win_compat_sendmsg posix_sendmsg_native
/** @brief Macro win_compat_recvmsg. */
#define win_compat_recvmsg posix_recvmsg_native

#if defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)
/**
 * @brief Queries peer address of a connected socket on DOS.
 * @param[in] socket Socket descriptor.
 * @param[out] address Peer socket address buffer.
 * @param[in,out] address_len Peer address buffer length.
 * @return 0 on success, or -1 on error.
 */
int getpeername(int socket, struct sockaddr *address, socklen_t *address_len);

/**
 * @brief Queries bound local address of a socket on DOS.
 * @param[in] socket Socket descriptor.
 * @param[out] address Local socket address buffer.
 * @param[in,out] address_len Local address buffer length.
 * @return 0 on success, or -1 on error.
 */
int getsockname(int socket, struct sockaddr *address, socklen_t *address_len);

/**
 * @brief Creates a socket endpoint on DOS.
 * @param[in] domain Communication domain.
 * @param[in] type Socket semantics type.
 * @param[in] protocol Protocol number.
 * @return Socket descriptor, or -1 on error.
 */
int socket(int domain, int type, int protocol);

/**
 * @brief Binds a socket to an address on DOS.
 * @param[in] socket Socket descriptor.
 * @param[in] address Local socket address.
 * @param[in] address_len Address structure length.
 * @return 0 on success, or -1 on error.
 */
int bind(int socket, const struct sockaddr *address, socklen_t address_len);

/**
 * @brief Initiates a connection on a socket on DOS.
 * @param[in] socket Socket descriptor.
 * @param[in] address Peer socket address.
 * @param[in] address_len Address structure length.
 * @return 0 on success, or -1 on error.
 */
int connect(int socket, const struct sockaddr *address, socklen_t address_len);
#endif

#if defined(_WIN32) || defined(__WATCOMC__) || defined(__MSDOS__) ||           \
    defined(__DOS__)
/* Map POSIX names to our posix_ prefixes */
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#define endhostent posix_endhostent
#define endnetent posix_endnetent
#define endprotoent posix_endprotoent
#define endservent posix_endservent
#ifdef freeaddrinfo
#undef freeaddrinfo
#endif
#define freeaddrinfo posix_freeaddrinfo
#ifdef gai_strerror
#undef gai_strerror
#endif
#define gai_strerror posix_gai_strerror
#ifdef getaddrinfo
#undef getaddrinfo
#endif
#define getaddrinfo posix_getaddrinfo
#define gethostbyaddr posix_gethostbyaddr
#define gethostbyname posix_gethostbyname
#define gethostent posix_gethostent
#ifdef getnameinfo
#undef getnameinfo
#endif
#define getnameinfo posix_getnameinfo
#define getnetbyaddr posix_getnetbyaddr
#define getnetbyname posix_getnetbyname
#define getnetent posix_getnetent
#define getprotobyname posix_getprotobyname
#define getprotobynumber posix_getprotobynumber
#define getprotoent posix_getprotoent
#if !defined(BB_VER)
#define getservbyname posix_getservbyname
#define getservbyport posix_getservbyport
#endif
#define getservent posix_getservent
#define sethostent posix_sethostent
#define setnetent posix_setnetent
#define setprotoent posix_setprotoent
#define setservent posix_setservent
#if !defined(AUTO_WIN_MSVC_NO_SOCKET_MACROS) && !defined(__cplusplus)
#ifndef poll
#define poll posix_poll
#endif
#define pselect posix_pselect
#undef select
#define select posix_select
#undef accept
#define accept posix_win_accept
#undef bind
#define bind posix_win_bind
#undef connect
#define connect posix_win_connect
#undef getpeername
#define getpeername posix_win_getpeername
#undef getsockname
#define getsockname posix_win_getsockname
#undef getsockopt
#define getsockopt posix_win_getsockopt
#undef listen
#define listen posix_win_listen
#undef recv
#define recv posix_win_recv
#undef recvfrom
#define recvfrom posix_win_recvfrom
#undef recvmsg
#define recvmsg posix_win_recvmsg
#undef send
#define send posix_win_send
#undef sendmsg
#define sendmsg posix_win_sendmsg
#undef sendto
#define sendto posix_win_sendto
#undef setsockopt
#define setsockopt posix_win_setsockopt
#undef shutdown
#define shutdown posix_win_shutdown
#undef socket
#define socket posix_socket
#undef sockatmark
#define sockatmark posix_sockatmark
#undef socketpair
#define socketpair posix_socketpair
#endif /* AUTO_WIN_MSVC_NO_SOCKET_MACROS */
#endif /* AUTO_WIN_MSVC_NO_FUNCTION_MACROS */

#endif /* _WIN32 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SOCKETS_H */
