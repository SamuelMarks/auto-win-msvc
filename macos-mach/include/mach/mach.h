/* UPSTREAM_REFERENCE: Mach | macOS 15 (Darwin 24 / XNU-11215) | <mach/mach.h>
 */
#ifndef MACH_MACH_H
#define MACH_MACH_H

/**
 * @file mach/mach.h
 * @brief Polyfill for macOS <mach/mach.h> (forwards to system header on Apple).
 * @par Upstream Standard:
 * Mach: macOS 15 (Darwin 24 / XNU-11215) (`<mach/mach.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#if defined(__APPLE__) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC system_header
#include_next <mach/mach.h>
#include <mach/mach_time.h>
#else
#include <stddef.h>
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
#include "mach/mach_time.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initializes macos-mach availability check.
 * @param[out] out_status Pointer receiving initialization status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or error code on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t macos_mach_init(int *out_status);

#if !(defined(__APPLE__) && (defined(__GNUC__) || defined(__clang__)))

#if defined(__I86__) || defined(_M_I86)
/** @brief Mach natural unsigned integer type (32-bit). */
typedef uint32_t natural_t;
/** @brief Mach signed integer type (32-bit). */
typedef int32_t integer_t;
/** @brief Mach scheduling policy identifier type (32-bit). */
typedef int32_t policy_t;
#else
/** @brief Mach natural unsigned integer type. */
typedef unsigned int natural_t;
/** @brief Mach signed integer type. */
typedef int integer_t;
/** @brief Mach scheduling policy identifier type. */
typedef int policy_t;
#endif
#ifndef _VM_SIZE_T_DEFINED
/** @brief Guard macro indicating vm_size_t is defined. */
#define _VM_SIZE_T_DEFINED
/** @brief Mach pointer-sized virtual memory size type. */
typedef uintptr_t vm_size_t;
#endif
/** @brief Mach 64-bit virtual memory size type. */
typedef uint64_t mach_vm_size_t;
/** @brief Typedef mach_port_t. */
typedef natural_t mach_port_t;
/** @brief Typedef task_t. */
typedef mach_port_t task_t;
#ifndef _MACH_KERN_RETURN_T_DEFINED
/** @brief Guard macro indicating kern_return_t is defined. */
#define _MACH_KERN_RETURN_T_DEFINED
/** @brief Typedef kern_return_t. */
typedef int kern_return_t;
#endif
/** @brief Typedef task_flavor_t. */
typedef natural_t task_flavor_t;
/** @brief Typedef task_info_t. */
typedef integer_t *task_info_t;
/** @brief Typedef mach_msg_type_number_t. */
typedef natural_t mach_msg_type_number_t;

/** @brief Mach elapsed time value in seconds and microseconds. */
struct time_value {
  /** @brief Whole seconds component. */
  integer_t seconds;
  /** @brief Microseconds component. */
  integer_t microseconds;
};
/** @brief Typedef time_value_t. */
typedef struct time_value time_value_t;

/** @brief Flavor selector for struct task_basic_info. */
#define TASK_BASIC_INFO 5
/** @brief Flavor selector for 64-bit struct mach_task_basic_info. */
#define MACH_TASK_BASIC_INFO 20

#pragma pack(push, 4)
/** @brief Mach basic task information structure. */
struct task_basic_info {
  /** @brief Current task suspend count. */
  integer_t suspend_count;
  /** @brief Virtual memory size in bytes. */
  vm_size_t virtual_size;
  /** @brief Resident memory size in bytes. */
  vm_size_t resident_size;
  /** @brief Total user run time for terminated threads. */
  time_value_t user_time;
  /** @brief Total system run time for terminated threads. */
  time_value_t system_time;
  /** @brief Default scheduling policy for task. */
  policy_t policy;
};
/** @brief Value alias for struct task_basic_info. */
typedef struct task_basic_info task_basic_info_data_t;
/** @brief Pointer alias for struct task_basic_info. */
typedef struct task_basic_info *task_basic_info_t;
/** @brief Count of natural_t words in task_basic_info_data_t. */
#define TASK_BASIC_INFO_COUNT                                                  \
  ((mach_msg_type_number_t)(sizeof(task_basic_info_data_t) / sizeof(natural_t)))

/** @brief Mach 64-bit basic task information structure. */
struct mach_task_basic_info {
  /** @brief Virtual memory size in bytes. */
  mach_vm_size_t virtual_size;
  /** @brief Resident memory size in bytes. */
  mach_vm_size_t resident_size;
  /** @brief Peak resident memory size in bytes. */
  mach_vm_size_t resident_size_max;
  /** @brief Total user run time for terminated threads. */
  time_value_t user_time;
  /** @brief Total system run time for terminated threads. */
  time_value_t system_time;
  /** @brief Default scheduling policy for task. */
  policy_t policy;
  /** @brief Current task suspend count. */
  integer_t suspend_count;
};
#pragma pack(pop)
/** @brief Value alias for struct mach_task_basic_info. */
typedef struct mach_task_basic_info mach_task_basic_info_data_t;
/** @brief Pointer alias for struct mach_task_basic_info. */
typedef struct mach_task_basic_info *mach_task_basic_info_t;
/** @brief Count of natural_t words in mach_task_basic_info_data_t. */
#define MACH_TASK_BASIC_INFO_COUNT                                             \
  ((mach_msg_type_number_t)(sizeof(mach_task_basic_info_data_t) /              \
                            sizeof(natural_t)))

/** @brief Host flavor selector for 64-bit struct vm_statistics64. */
#define HOST_VM_INFO64 4

/** @brief Mach 64-bit virtual memory statistics structure (XNU-11215). */
struct vm_statistics64 {
  /** @brief Number of free pages. */
  natural_t free_count;
  /** @brief Number of active pages. */
  natural_t active_count;
  /** @brief Number of inactive pages. */
  natural_t inactive_count;
  /** @brief Number of wired-down pages. */
  natural_t wire_count;
  /** @brief Number of zero-filled pages. */
  uint64_t zero_fill_count;
  /** @brief Number of reactivated pages. */
  uint64_t reactivations;
  /** @brief Lifetime pageins count. */
  uint64_t pageins;
  /** @brief Lifetime pageouts count. */
  uint64_t pageouts;
  /** @brief Total page faults count. */
  uint64_t faults;
  /** @brief Copy-on-write faults count. */
  uint64_t cow_faults;
  /** @brief Object cache lookups count. */
  uint64_t lookups;
  /** @brief Object cache hits count. */
  uint64_t hits;
  /** @brief Purged pages count. */
  uint64_t purges;
  /** @brief Purgeable pages count. */
  natural_t purgeable_count;
  /** @brief Speculative read-ahead pages count. */
  natural_t speculative_count;
  /** @brief Lifetime decompressed pages count. */
  uint64_t decompressions;
  /** @brief Lifetime compressed pages count. */
  uint64_t compressions;
  /** @brief Lifetime compressor swapins count. */
  uint64_t swapins;
  /** @brief Lifetime compressor swapouts count. */
  uint64_t swapouts;
  /** @brief Pages used by the VM compressor. */
  natural_t compressor_page_count;
  /** @brief Throttled pages count. */
  natural_t throttled_count;
  /** @brief File-backed (non-swap) pages count. */
  natural_t external_page_count;
  /** @brief Anonymous internal pages count. */
  natural_t internal_page_count;
  /** @brief Total uncompressed pages held within the compressor. */
  uint64_t total_uncompressed_pages_in_compressor;
  /** @brief Compressor-stored pages currently stored in swap. */
  uint64_t swapped_count;
};
/** @brief Pointer alias for struct vm_statistics64. */
typedef struct vm_statistics64 *vm_statistics64_t;
/** @brief Value alias for struct vm_statistics64. */
typedef struct vm_statistics64 vm_statistics64_data_t;
/** @brief Count of integer_t words in vm_statistics64_data_t. */
#define HOST_VM_INFO64_COUNT                                                   \
  ((mach_msg_type_number_t)(sizeof(vm_statistics64_data_t) / sizeof(integer_t)))

#ifndef KERN_SUCCESS
/** @brief Macro KERN_SUCCESS. */
#define KERN_SUCCESS 0
#endif

/**
 * @brief Retrieves task information for target_task.
 * @param target_task Parameter target_task.
 * @param flavor Parameter flavor.
 * @param task_info_out Parameter task_info_out.
 * @param task_info_outCnt Parameter task_info_outCnt.
 * @return Resulting status or value.
 */
kern_return_t task_info(task_t target_task, task_flavor_t flavor,
                        task_info_t task_info_out,
                        mach_msg_type_number_t *task_info_outCnt);
/**
 * @brief Returns the Mach port for the current task.
 * @return Task port handle for the calling process.
 */
task_t mach_task_self(void);
/**
 * @brief Obtains the Mach task port for a given process ID.
 * @param target_tport Parameter target_tport.
 * @param pid Parameter pid.
 * @param t Parameter t.
 * @return Resulting status or value.
 */
kern_return_t task_for_pid(mach_port_t target_tport, int pid, mach_port_t *t);

#endif /* !__APPLE__ */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MACH_MACH_H */
