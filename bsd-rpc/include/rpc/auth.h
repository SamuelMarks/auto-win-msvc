/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpc/auth.h> */
#ifndef RPC_AUTH_H
#define RPC_AUTH_H

/**
 * @file auth.h
 * @brief SunRPC authentication (<rpc/auth.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpc/auth.h>`).
 */

/* clang-format off */
#include <rpc/xdr.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Type opaque_auth. */
struct opaque_auth {
  /** @brief Field oa_flavor. */
  enum_t oa_flavor;
  /** @brief Field oa_base. */
  caddr_t oa_base;
  /** @brief Field oa_length. */
  u_int oa_length;
};

/** @brief Type __rpc_auth. */
typedef struct __rpc_auth {
  /** @brief Field ah_cred. */
  struct opaque_auth ah_cred;
  /** @brief Field ah_verf. */
  struct opaque_auth ah_verf;
  /** @brief Field ah_private. */
  void *ah_private;
} AUTH;

/**
 * @brief Function authunix_create_default.
 * @return Resulting status or value.
 */
AUTH *authunix_create_default(void);
/**
 * @brief Function authnone_create.
 * @return Resulting status or value.
 */
AUTH *authnone_create(void);
/**
 * @brief Function auth_destroy.
 * @param auth Parameter auth.
 */
void auth_destroy(AUTH *auth);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPC_AUTH_H */
