/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpc/types.h> */
#ifndef RPC_TYPES_H
#define RPC_TYPES_H

/**
 * @file types.h
 * @brief SunRPC fundamental types (<rpc/types.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpc/types.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <sys/time.h>
#include <stdlib.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* ABI_INCOMPATIBLE(LLP64_WIDTH): struct netconfig unsigned long fields are
 * 32-bit on Win64 LLP64 vs 64-bit on LP64 FreeBSD. */
/* ABI_INCOMPATIBLE(SYMBOL_LINKAGE): mem_alloc and mem_free expand as calloc
 * and free preprocessor macros rather than external SunRPC symbols. */
/** @brief Typedef bool_t. */
typedef int bool_t;
/** @brief Typedef enum_t. */
typedef int enum_t;
/** @brief Typedef rpcprog_t. */
typedef uint32_t rpcprog_t;
/** @brief Typedef rpcvers_t. */
typedef uint32_t rpcvers_t;
/** @brief Typedef rpcproc_t. */
typedef uint32_t rpcproc_t;
/** @brief Typedef rpcprot_t. */
typedef uint32_t rpcprot_t;
/** @brief Typedef rpcport_t. */
typedef uint32_t rpcport_t;
/** @brief Typedef rpc_inline_t. */
typedef int32_t rpc_inline_t;

#ifndef FALSE
/** @brief Macro FALSE. */
#define FALSE 0
#endif
#ifndef TRUE
/** @brief Macro TRUE. */
#define TRUE 1
#endif

/**
 * @brief Macro mem_alloc.
 * @param bsize Macro parameter bsize.
 */
#define mem_alloc(bsize) calloc(1, (bsize))
/**
 * @brief Macro mem_free.
 * @param ptr Macro parameter ptr.
 * @param bsize Macro parameter bsize.
 */
#define mem_free(ptr, bsize) free((ptr))

/** @brief Type netconfig. */
struct netconfig {
  /** @brief Field nc_netid. */
  char *nc_netid;
  /** @brief Field nc_semantics. */
  unsigned long nc_semantics;
  /** @brief Field nc_flag. */
  unsigned long nc_flag;
  /** @brief Field nc_protofmly. */
  char *nc_protofmly;
  /** @brief Field nc_proto. */
  char *nc_proto;
  /** @brief Field nc_device. */
  char *nc_device;
  /** @brief Field nc_nlookups. */
  unsigned long nc_nlookups;
  /** @brief Field nc_lookups. */
  char **nc_lookups;
};

/** @brief Type netbuf. */
struct netbuf {
  /** @brief Field maxlen. */
  unsigned int maxlen;
  /** @brief Field len. */
  unsigned int len;
  /** @brief Field buf. */
  void *buf;
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPC_TYPES_H */
