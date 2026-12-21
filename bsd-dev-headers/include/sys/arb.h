/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/arb.h> */
#ifndef SYS_ARB_H
#define SYS_ARB_H

/**
 * @file arb.h
 * @brief FreeBSD array-based red-black tree (<sys/arb.h>) header stub.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/arb.h>`).
 */

/* clang-format off */
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Macro ARB_HEAD.
 * @param name Macro parameter name.
 * @param type Macro parameter type.
 */
#define ARB_HEAD(name, type)                                                   \
  struct name {                                                                \
    int arb_root;                                                              \
  }
/**
 * @brief Macro ARB_ENTRY.
 * @param type Macro parameter type.
 */
#define ARB_ENTRY(type)                                                        \
  struct {                                                                     \
    int arb_parent;                                                            \
    int arb_left;                                                              \
    int arb_right;                                                             \
    int arb_color;                                                             \
  }

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_ARB_H */
