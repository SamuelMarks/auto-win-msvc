/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <net/bpf.h> */
#ifndef NET_BPF_H
#define NET_BPF_H

/**
 * @file bpf.h
 * @brief BSD Packet Filter (<net/bpf.h>) definitions.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<net/bpf.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Type bpf_insn. */
struct bpf_insn {
  /** @brief Field code. */
  unsigned short code;
  /** @brief Field jt. */
  unsigned char jt;
  /** @brief Field jf. */
  unsigned char jf;
  /** @brief Field k. */
  uint32_t k;
};

/** @brief Type bpf_program. */
struct bpf_program {
  /** @brief Field bf_len. */
  unsigned int bf_len;
  /** @brief Field bf_insns. */
  struct bpf_insn *bf_insns;
};

/** @brief Type bpf_stat. */
struct bpf_stat {
  /** @brief Field bs_recv. */
  unsigned int bs_recv;
  /** @brief Field bs_drop. */
  unsigned int bs_drop;
};

/** @brief Type bpf_version. */
struct bpf_version {
  /** @brief Field bv_major. */
  unsigned short bv_major;
  /** @brief Field bv_minor. */
  unsigned short bv_minor;
};

/** @brief Macro DLT_NULL. */
#define DLT_NULL 0
/** @brief Macro DLT_EN10MB. */
#define DLT_EN10MB 1
/** @brief Macro DLT_RAW. */
#define DLT_RAW 12

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* NET_BPF_H */
