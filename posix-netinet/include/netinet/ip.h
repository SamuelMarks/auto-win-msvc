/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <netinet/ip.h> */
/* netinet/ip.h - Strict C89 Header */
#ifndef POSIX_NETINET_IP_H
#define POSIX_NETINET_IP_H

/**
 * @file ip.h
 * @brief POSIX netinet/ip.h implementation for MSVC and non-Linux targets.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<netinet/ip.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <netinet/ip.h>
#else
#include <netinet/ip.h>
#endif
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
#elif defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
#include "../posix-netinet-in.h"
#else
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
#include "../posix-netinet-in.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef _POSIX_NETINET_IP_BF_EXT
#if defined(__GNUC__) || defined(__clang__)
/** @brief GNU C89 extension qualifier for byte-sized wire bit-fields. */
#define _POSIX_NETINET_IP_BF_EXT __extension__
#else
/** @brief Empty bit-field qualifier on MSVC and OpenWatcom. */
#define _POSIX_NETINET_IP_BF_EXT
#endif
#endif

#if defined(_WIN32) || defined(_MSC_VER) || defined(__APPLE__) ||              \
    defined(__CYGWIN__) || defined(__WATCOMC__) || defined(__MSDOS__) ||       \
    defined(__DOS__)
#ifndef _STRUCT_IPHDR_DEFINED
/** @brief Guard macro indicating Linux struct iphdr is defined. */
#define _STRUCT_IPHDR_DEFINED 1
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4214)
#endif
/**
 * @brief Linux-compatible 20-byte IPv4 header structure (RFC 791).
 */
struct iphdr {
#if defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) &&                \
    (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
  _POSIX_NETINET_IP_BF_EXT uint8_t version : 4; /**< IP version */
  _POSIX_NETINET_IP_BF_EXT uint8_t ihl : 4;     /**< Internet header length */
#else
  _POSIX_NETINET_IP_BF_EXT uint8_t ihl : 4;     /**< Internet header length */
  _POSIX_NETINET_IP_BF_EXT uint8_t version : 4; /**< IP version */
#endif
  uint8_t tos;       /**< Type of service */
  uint16_t tot_len;  /**< Total length */
  uint16_t id;       /**< Identification */
  uint16_t frag_off; /**< Fragment offset field */
  uint8_t ttl;       /**< Time to live */
  uint8_t protocol;  /**< Protocol */
  uint16_t check;    /**< Checksum */
  uint32_t saddr;    /**< Source IPv4 address */
  uint32_t daddr;    /**< Destination IPv4 address */
};
#if defined(_MSC_VER)
#pragma warning(pop)
#endif
#endif /* _STRUCT_IPHDR_DEFINED */
#endif /* _WIN32 || _MSC_VER || __APPLE__ */

#if defined(_WIN32) || defined(_MSC_VER) || defined(__WATCOMC__) ||            \
    defined(__MSDOS__) || defined(__DOS__)

#ifndef _STRUCT_IP_DEFINED
/** @brief Guard macro indicating BSD struct ip is defined. */
#define _STRUCT_IP_DEFINED 1
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4214)
#endif
/**
 * @brief BSD/POSIX 20-byte IPv4 internet header structure (RFC 791).
 */
struct ip {
#if defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) &&                \
    (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
  _POSIX_NETINET_IP_BF_EXT uint8_t ip_v : 4; /**< IP version */
  _POSIX_NETINET_IP_BF_EXT uint8_t ip_hl
      : 4; /**< Header length in 32-bit words */
#else
  _POSIX_NETINET_IP_BF_EXT uint8_t ip_hl
      : 4; /**< Header length in 32-bit words */
  _POSIX_NETINET_IP_BF_EXT uint8_t ip_v : 4; /**< IP version */
#endif
  uint8_t ip_tos;        /**< Type of service */
  unsigned short ip_len; /**< Total length */
  unsigned short ip_id;  /**< Identification */
  unsigned short ip_off; /**< Fragment offset field */
  uint8_t ip_ttl;        /**< Time to live */
  uint8_t ip_p;          /**< Protocol */
  unsigned short ip_sum; /**< Header checksum */
  struct in_addr ip_src; /**< Source IPv4 address */
  struct in_addr ip_dst; /**< Destination IPv4 address */
};
#if defined(_MSC_VER)
#pragma warning(pop)
#endif
#endif /* _STRUCT_IP_DEFINED */

#ifndef IP_RF
/** @brief Reserved IPv4 fragment flag. */
#define IP_RF 0x8000
#endif
#ifndef IP_DF
/** @brief Don't fragment IPv4 flag. */
#define IP_DF 0x4000
#endif
#ifndef IP_MF
/** @brief More fragments IPv4 flag. */
#define IP_MF 0x2000
#endif
#ifndef IP_OFFMASK
/** @brief Mask for IPv4 fragmenting offset bits. */
#define IP_OFFMASK 0x1fff
#endif
#ifndef IP_MAXPACKET
/** @brief Maximum IPv4 packet size in bytes. */
#define IP_MAXPACKET 65535
#endif

#ifndef IPTOS_LOWDELAY
/** \brief Minimize delay. */
#define IPTOS_LOWDELAY 0x10
#endif
#ifndef IPTOS_THROUGHPUT
/** \brief Maximize throughput. */
#define IPTOS_THROUGHPUT 0x08
#endif
#ifndef IPTOS_RELIABILITY
/** \brief Maximize reliability. */
#define IPTOS_RELIABILITY 0x04
#endif
#ifndef IPTOS_MINCOST
/** \brief Minimize monetary cost. */
#define IPTOS_MINCOST 0x02
#endif

#ifndef IPVERSION
/** \brief IP version number. */
#define IPVERSION 4
#endif

#endif /* defined(_WIN32) || defined(_MSC_VER) */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_NETINET_IP_H */
