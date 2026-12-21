/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/vmmeter.h> */
#ifndef SYS_VMMETER_H
#define SYS_VMMETER_H

/**
 * @file vmmeter.h
 * @brief FreeBSD virtual memory meter (<sys/vmmeter.h>) structure.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/vmmeter.h>`).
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

/** @brief System-wide virtual memory and paging statistics. */
struct vmmeter {
  /** @brief Field v_swtch. */
  unsigned int v_swtch;
  /** @brief Field v_trap. */
  unsigned int v_trap;
  /** @brief Field v_syscall. */
  unsigned int v_syscall;
  /** @brief Field v_intr. */
  unsigned int v_intr;
  /** @brief Field v_soft. */
  unsigned int v_soft;
  /** @brief Field v_vm_faults. */
  unsigned int v_vm_faults;
  /** @brief Field v_io_faults. */
  unsigned int v_io_faults;
  /** @brief Field v_cow_faults. */
  unsigned int v_cow_faults;
  /** @brief Field v_cow_optim. */
  unsigned int v_cow_optim;
  /** @brief Field v_zfod. */
  unsigned int v_zfod;
  /** @brief Field v_ozfod. */
  unsigned int v_ozfod;
  /** @brief Field v_swapin. */
  unsigned int v_swapin;
  /** @brief Field v_swapout. */
  unsigned int v_swapout;
  /** @brief Field v_swappgsin. */
  unsigned int v_swappgsin;
  /** @brief Field v_swappgsout. */
  unsigned int v_swappgsout;
  /** @brief Field v_vnodein. */
  unsigned int v_vnodein;
  /** @brief Field v_vnodeout. */
  unsigned int v_vnodeout;
  /** @brief Field v_vnodepgsin. */
  unsigned int v_vnodepgsin;
  /** @brief Field v_vnodepgsout. */
  unsigned int v_vnodepgsout;
  /** @brief Field v_intrans. */
  unsigned int v_intrans;
  /** @brief Field v_reactivated. */
  unsigned int v_reactivated;
  /** @brief Field v_pdwakeups. */
  unsigned int v_pdwakeups;
  /** @brief Field v_pdpages. */
  unsigned int v_pdpages;
  /** @brief Field v_pdshortfalls. */
  unsigned int v_pdshortfalls;
  /** @brief Field v_dfree. */
  unsigned int v_dfree;
  /** @brief Field v_pfree. */
  unsigned int v_pfree;
  /** @brief Field v_tfree. */
  unsigned int v_tfree;
  /** @brief Field v_page_size. */
  unsigned int v_page_size;
  /** @brief Field v_page_count. */
  unsigned int v_page_count;
  /** @brief Field v_free_reserved. */
  unsigned int v_free_reserved;
  /** @brief Field v_free_target. */
  unsigned int v_free_target;
  /** @brief Field v_free_min. */
  unsigned int v_free_min;
  /** @brief Field v_free_count. */
  unsigned int v_free_count;
  /** @brief Field v_wire_count. */
  unsigned int v_wire_count;
  /** @brief Field v_active_count. */
  unsigned int v_active_count;
  /** @brief Field v_inactive_target. */
  unsigned int v_inactive_target;
  /** @brief Field v_inactive_count. */
  unsigned int v_inactive_count;
  /** @brief Field v_laundry_count. */
  unsigned int v_laundry_count;
  /** @brief Field v_forks. */
  unsigned int v_forks;
  /** @brief Field v_vforks. */
  unsigned int v_vforks;
  /** @brief Field v_rforks. */
  unsigned int v_rforks;
  /** @brief Field v_kthreads. */
  unsigned int v_kthreads;
  /** @brief Field v_forkpages. */
  unsigned int v_forkpages;
  /** @brief Field v_vforkpages. */
  unsigned int v_vforkpages;
  /** @brief Field v_rforkpages. */
  unsigned int v_rforkpages;
  /** @brief Field v_kthreadpages. */
  unsigned int v_kthreadpages;
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_VMMETER_H */
