/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <devstat.h> */
#ifndef BSD_DEVSTAT_H
#define BSD_DEVSTAT_H

/**
 * @file devstat.h
 * @brief FreeBSD device statistics (<devstat.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<devstat.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <stddef.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* ABI_INCOMPATIBLE(LLP64_WIDTH): struct statinfo cp_time[5] uses 32-bit long on
 * Win64 LLP64 vs 64-bit long on LP64 FreeBSD. */
/* ABI_INCOMPATIBLE(STRUCT_LAYOUT): Polyfill struct devstat exposes userland
 * counter fields without FreeBSD kernel bintime and internal queue links. */
/** @brief Macro DEVSTAT_NAME_LEN. */
#define DEVSTAT_NAME_LEN 16

/** @brief Device statistics record. */
struct devstat {
  /** @brief Field sequence0. */
  unsigned int sequence0;
  /** @brief Field allocated. */
  int allocated;
  /** @brief Field start_count. */
  unsigned int start_count;
  /** @brief Field end_count. */
  unsigned int end_count;
  /** @brief Field device_name. */
  char device_name[DEVSTAT_NAME_LEN];
  /** @brief Field unit_number. */
  int unit_number;
  /** @brief Field bytes. */
  uint64_t bytes[4];
  /** @brief Field operations. */
  uint64_t operations[4];
  /** @brief Field block_size. */
  uint32_t block_size;
  /** @brief Field device_type. */
  int device_type;
};

/** @brief Snapshot of system device statistics. */
struct statinfo {
  /** @brief Field cp_time. */
  long cp_time[5];
  /** @brief Field dinfo. */
  struct devinfo *dinfo;
};

/** @brief Device selection structure. */
struct device_selection {
  /** @brief Field device_number. */
  uint32_t device_number;
  /** @brief Field device_name. */
  char device_name[DEVSTAT_NAME_LEN];
  /** @brief Field unit_number. */
  int unit_number;
  /** @brief Field selected. */
  int selected;
};

/** @brief Devinfo container structure. */
struct devinfo {
  /** @brief Field devices. */
  struct devstat *devices;
  /** @brief Field mem_ptr. */
  unsigned char *mem_ptr;
  /** @brief Field generation. */
  long generation;
  /** @brief Field numdevs. */
  int numdevs;
};

/**
 * @brief Verify userland/kernel devstat version compatibility.
 * @param kd Parameter kd.
 * @return Resulting status or value.
 */
int devstat_checkversion(void *kd);
/**
 * @brief Return count of registered devices.
 * @param kd Parameter kd.
 * @return Resulting status or value.
 */
int devstat_getnumdevs(void *kd);
/**
 * @brief Fetch device statistics snapshot.
 * @param kd Parameter kd.
 * @param stats Parameter stats.
 * @return Resulting status or value.
 */
int devstat_getdevs(void *kd, struct statinfo *stats);
/**
 * @brief Filter and select devices for display.
 * @param dev_select Parameter dev_select.
 * @param num_selected Parameter num_selected.
 * @param num_selections Parameter num_selections.
 * @param select_generation Parameter select_generation.
 * @param current_generation Parameter current_generation.
 * @param devices Parameter devices.
 * @param numdevs Parameter numdevs.
 * @param matches Parameter matches.
 * @param num_matches Parameter num_matches.
 * @param dev_selections Parameter dev_selections.
 * @param num_dev_selections Parameter num_dev_selections.
 * @param select_mode Parameter select_mode.
 * @param maxshowdevs Parameter maxshowdevs.
 * @param perf_select Parameter perf_select.
 * @return Resulting status or value.
 */
int devstat_selectdevs(struct device_selection **dev_select, int *num_selected,
                       int *num_selections, long *select_generation,
                       long current_generation, struct devstat *devices,
                       int numdevs, void *matches, int num_matches,
                       char **dev_selections, int num_dev_selections,
                       int select_mode, int maxshowdevs, int perf_select);
/**
 * @brief Compute delta statistics between two device snapshots.
 * @param current Parameter current.
 * @param previous Parameter previous.
 * @param etime Parameter etime.
 * @param ... Parameter ....
 * @return Resulting status or value.
 */
int devstat_compute_statistics(struct devstat *current,
                               struct devstat *previous, long double etime,
                               ...);
/**
 * @brief Compute elapsed time between two bintime/timespec snapshots.
 * @param cur_time Parameter cur_time.
 * @param prev_time Parameter prev_time.
 * @return Resulting status or value.
 */
long double devstat_compute_etime(void *cur_time, void *prev_time);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_DEVSTAT_H */
