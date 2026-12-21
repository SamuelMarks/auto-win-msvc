/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-netinet-in.h> */
#ifndef POSIX_NETINET_IN_H
#define POSIX_NETINET_IN_H

/**
 * @file posix-netinet-in.h
 * @brief POSIX netinet/in.h compatibility layer for MSVC.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-netinet-in.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#if defined(_MSC_VER) || defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
#elif defined(__MSDOS__) || defined(__WATCOMC__)
#include <stddef.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
#else
#include <netinet/in.h>
#endif
#include <stddef.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_MSC_VER) && _MSC_VER < 1600
#ifndef _A_W_M_STDINT_TYPES_DEFINED
#define _A_W_M_STDINT_TYPES_DEFINED
typedef __int8 int8_t;
typedef unsigned __int8 uint8_t;
typedef __int16 int16_t;
typedef unsigned __int16 uint16_t;
typedef __int32 int32_t;
typedef unsigned __int32 uint32_t;
typedef __int64 int64_t;
typedef unsigned __int64 uint64_t;
#ifdef _WIN64
typedef int64_t intptr_t;
typedef uint64_t uintptr_t;
#else
typedef int32_t intptr_t;
typedef uint32_t uintptr_t;
#endif
#endif
#endif

#if defined(_MSC_VER) || defined(_WIN32) || defined(__MSDOS__) ||              \
    defined(__WATCOMC__) || defined(__DOS__)
#if !defined(_IN_PORT_T_DEFINED) && !defined(__in_port_t_defined)
#define _IN_PORT_T_DEFINED
/** @brief 16-bit TCP/UDP network port type. */
typedef uint16_t in_port_t;
#endif
#if !defined(_IN_ADDR_T_DEFINED) && !defined(__in_addr_t_defined)
#define _IN_ADDR_T_DEFINED
/** @brief 32-bit IPv4 network address type. */
typedef uint32_t in_addr_t;
#endif
#endif

#ifndef IPPROTO_IP
/** @brief Dummy IP protocol for IPv4. */
#define IPPROTO_IP 0
#endif
#ifndef IPPROTO_ICMP
/** @brief Internet Control Message Protocol. */
#define IPPROTO_ICMP 1
#endif
#ifndef IPPROTO_TCP
/** @brief Transmission Control Protocol. */
#define IPPROTO_TCP 6
#endif
#ifndef IPPROTO_UDP
/** @brief User Datagram Protocol. */
#define IPPROTO_UDP 17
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
/* ABI_INCOMPATIBLE(STRUCT_LAYOUT): Winsock struct sockaddr_in and sockaddr_in6
 * use signed short sin_family/sin6_family (without BSD sin_len) and
 * union-backed in_addr/in6_addr definitions. */
/* ABI_INCOMPATIBLE(LLP64_WIDTH): Winsock in_addr.s_addr, sin6_flowinfo, and
 * sin6_scope_id use 32-bit unsigned long (u_long) rather than uint32_t. */
/* ABI_INCOMPATIBLE(CONSTANT_VALUE): IP_BIND_ADDRESS_NO_PORT uses synthetic
 * value 0x400018 on Windows to avoid colliding with Winsock2 IP_RECVIF (24). */
/* ABI_INCOMPATIBLE(CALLING_CONVENTION): Direct <winsock2.h> byte-order
 * declarations use WSAAPI (__stdcall on 32-bit x86) and u_long unless
 * <arpa/inet.h> __cdecl POSIX wrappers are included. */
#if defined(_MSC_VER) || defined(_WIN32) || defined(__MSDOS__) ||              \
    defined(__WATCOMC__) || defined(__DOS__)
#ifndef IP_BIND_ADDRESS_NO_PORT
/** @brief Defer ephemeral port selection from bind() until connect() (synthetic
 * value avoiding Winsock2 IP_RECVIF = 24). */
#define IP_BIND_ADDRESS_NO_PORT 0x400018
#endif
#endif
#ifndef INADDR_ANY
/** @brief Bind to any incoming address. */
#define INADDR_ANY ((unsigned long)0x00000000)
#endif
#ifndef INADDR_LOOPBACK
/** @brief Localhost IPv4 address. */
#define INADDR_LOOPBACK ((unsigned long)0x7f000001)
#endif

#if defined(__MSDOS__) || defined(__WATCOMC__) || defined(__DOS__)
#ifndef _IN_ADDR_DEFINED
#define _IN_ADDR_DEFINED
struct in_addr {
  unsigned long s_addr;
};
#endif

#ifndef _SOCKADDR_IN_DEFINED
#define _SOCKADDR_IN_DEFINED
struct sockaddr_in {
  short sin_family;
  unsigned short sin_port;
  struct in_addr sin_addr;
  char sin_zero[8];
};
#endif

#ifndef _IN6_ADDR_DEFINED
#define _IN6_ADDR_DEFINED
struct in6_addr {
  unsigned char s6_addr[16];
};
#endif

#ifndef _SOCKADDR_IN6_DEFINED
#define _SOCKADDR_IN6_DEFINED
struct sockaddr_in6 {
  short sin6_family;
  unsigned short sin6_port;
  unsigned long sin6_flowinfo;
  struct in6_addr sin6_addr;
  unsigned long sin6_scope_id;
};
#endif

#ifndef htonl
#define htonl(x)                                                               \
  ((((unsigned long)(x) & 0xff000000UL) >> 24) |                               \
   (((unsigned long)(x) & 0x00ff0000UL) >> 8) |                                \
   (((unsigned long)(x) & 0x0000ff00UL) << 8) |                                \
   (((unsigned long)(x) & 0x000000ffUL) << 24))
#endif
#ifndef ntohl
#define ntohl(x) htonl(x)
#endif
#ifndef htons
#define htons(x)                                                               \
  ((unsigned short)((((unsigned short)(x) & 0xff00U) >> 8) |                   \
                    (((unsigned short)(x) & 0x00ffU) << 8)))
#endif
#ifndef ntohs
#define ntohs(x) htons(x)
#endif
#endif

/**
 * @brief Retrieves information on posix-netinet availability.
 * @param[out] out_available Pointer to integer receiving availability status
 * (1).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t posix_netinet_get_info(int *out_available);

/**
 * @brief Checks if an IPv4 address (in host byte order) is in the loopback
 * range (127.0.0.0/8).
 * @param[in] addr IPv4 address in host byte order.
 * @param[out] out_is_loopback Pointer to integer receiving 1 if loopback, 0
 * otherwise.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t
posix_netinet_is_ipv4_loopback(unsigned long addr, int *out_is_loopback);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_NETINET_IN_H */
