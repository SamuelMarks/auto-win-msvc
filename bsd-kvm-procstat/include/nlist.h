/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <nlist.h> */
#ifndef BSD_NLIST_H
#define BSD_NLIST_H

/**
 * @file nlist.h
 * @brief BSD symbol table name list (<nlist.h>) structure.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<nlist.h>`).
 */

/* clang-format off */
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Symbol table entry for FreeBSD 14.2 kvm_nlist / nlist. */
struct nlist {
  /** @brief Field n_name. */
  const char *n_name;
  /** @brief Field n_value. */
  unsigned long n_value;
  /** @brief Field n_type. */
  unsigned char n_type;
  /** @brief Field n_other. */
  char n_other;
  /** @brief Field n_desc. */
  short n_desc;
};

/** @brief Macro N_UNDF. */
#define N_UNDF 0x00
/** @brief Macro N_ABS. */
#define N_ABS 0x02
/** @brief Macro N_TEXT. */
#define N_TEXT 0x04
/** @brief Macro N_DATA. */
#define N_DATA 0x06
/** @brief Macro N_BSS. */
#define N_BSS 0x08
/** @brief Macro N_EXT. */
#define N_EXT 0x01

/**
 * @brief Populate symbol table entries from an executable file.
 * @param filename Parameter filename.
 * @param nl Parameter nl.
 * @return Resulting status or value.
 */
int nlist(const char *filename, struct nlist *nl);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_NLIST_H */
