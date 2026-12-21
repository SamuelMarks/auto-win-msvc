/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <vm/vm.h> */
#ifndef VM_VM_H
#define VM_VM_H

/**
 * @file vm.h
 * @brief FreeBSD virtual memory protection flags (<vm/vm.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<vm/vm.h>`).
 */

/* clang-format off */
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Typedef vm_prot_t. */
typedef uint8_t vm_prot_t;

#ifndef VM_PROT_NONE
/** @brief Macro VM_PROT_NONE. */
#define VM_PROT_NONE ((vm_prot_t)0x00)
/** @brief Macro VM_PROT_READ. */
#define VM_PROT_READ ((vm_prot_t)0x01)
/** @brief Macro VM_PROT_WRITE. */
#define VM_PROT_WRITE ((vm_prot_t)0x02)
/** @brief Macro VM_PROT_EXECUTE. */
#define VM_PROT_EXECUTE ((vm_prot_t)0x04)
/** @brief Macro VM_PROT_COPY. */
#define VM_PROT_COPY ((vm_prot_t)0x08)
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* VM_VM_H */
