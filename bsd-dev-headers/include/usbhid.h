/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <usbhid.h> */
#ifndef BSD_USBHID_H
#define BSD_USBHID_H

/**
 * @file usbhid.h
 * @brief BSD USB Human Interface Device (<usbhid.h>) descriptor and data API.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<usbhid.h>`).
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

/** @brief Typedef report_desc_t. */
typedef struct report_desc *report_desc_t;
/** @brief Typedef hid_data_t. */
typedef struct hid_data *hid_data_t;

/** @brief Enumeration hid_kind. */
typedef enum hid_kind {
  /** @brief Enumerator hid_input. */ hid_input = 0,
  /** @brief Enumerator hid_output. */ hid_output = 1,
  /** @brief Enumerator hid_feature. */ hid_feature = 2,
  /** @brief Enumerator hid_collection. */ hid_collection = 3,
  /** @brief Enumerator hid_endcollection. */ hid_endcollection = 4
} hid_kind_t;

/** @brief Macro NO_REPORT_ID. */
#define NO_REPORT_ID 0
/**
 * @brief Macro HID_PAGE.
 * @param u Macro parameter u.
 */
#define HID_PAGE(u) ((((uint32_t)(u)) >> 16) & 0xffffU)
/**
 * @brief Macro HID_USAGE.
 * @param u Macro parameter u.
 */
#define HID_USAGE(u) ((u) & 0xffffU)
/** @brief Macro HID_HAS_GET_SET_REPORT. */
#define HID_HAS_GET_SET_REPORT 1

#if defined(__I86__)
typedef unsigned long awm_hid_usage_t;
typedef long awm_hid_susage_t;
#else
/** @brief Typedef awm_hid_usage_t. */
typedef unsigned int awm_hid_usage_t;
/** @brief Typedef awm_hid_susage_t. */
typedef int awm_hid_susage_t;
#endif

/** @brief Type hid_item. */
typedef struct hid_item {
  /** @brief Field _usage_page. */
  uint32_t _usage_page;
  /** @brief Field logical_minimum. */
  int32_t logical_minimum;
  /** @brief Field logical_maximum. */
  int32_t logical_maximum;
  /** @brief Field physical_minimum. */
  int32_t physical_minimum;
  /** @brief Field physical_maximum. */
  int32_t physical_maximum;
  /** @brief Field unit_exponent. */
  int32_t unit_exponent;
  /** @brief Field unit. */
  int32_t unit;
  /** @brief Field report_size. */
  int32_t report_size;
  /** @brief Field report_ID. */
  int32_t report_ID;
  /** @brief Field report_count. */
  int32_t report_count;
  /** @brief Field usage. */
  uint32_t usage;
  /** @brief Field usage_minimum. */
  int32_t usage_minimum;
  /** @brief Field usage_maximum. */
  int32_t usage_maximum;
  /** @brief Field designator_index. */
  int32_t designator_index;
  /** @brief Field designator_minimum. */
  int32_t designator_minimum;
  /** @brief Field designator_maximum. */
  int32_t designator_maximum;
  /** @brief Field string_index. */
  int32_t string_index;
  /** @brief Field string_minimum. */
  int32_t string_minimum;
  /** @brief Field string_maximum. */
  int32_t string_maximum;
  /** @brief Field set_delimiter. */
  int32_t set_delimiter;
  /** @brief Field collection. */
  int32_t collection;
  /** @brief Field collevel. */
  int collevel;
  /** @brief Field kind. */
  enum hid_kind kind;
  /** @brief Field flags. */
  uint32_t flags;
  /** @brief Field pos. */
  uint32_t pos;
  /** @brief Field next. */
  struct hid_item *next;
} hid_item_t;

/**
 * @brief Obtain USB HID report descriptor from an open device descriptor.
 * @param file Parameter file.
 * @return Resulting status or value.
 */
report_desc_t hid_get_report_desc(int file);
/**
 * @brief Wrap raw USB HID report descriptor bytes in a report_desc_t.
 * @param data Parameter data.
 * @param size Parameter size.
 * @return Resulting status or value.
 */
report_desc_t hid_use_report_desc(unsigned char *data, unsigned int size);
/**
 * @brief Free a USB HID report descriptor handle.
 * @param d Parameter d.
 */
void hid_dispose_report_desc(report_desc_t d);
/**
 * @brief Query the active USB HID report ID on a device descriptor.
 * @param file Parameter file.
 * @return Resulting status or value.
 */
int hid_get_report_id(int file);
/**
 * @brief Enable or disable immediate USB HID read mode on fd.
 * @param fd Parameter fd.
 * @param enable Parameter enable.
 * @return Resulting status or value.
 */
int hid_set_immed(int fd, int enable);
/**
 * @brief Start iterating items in a USB HID report descriptor.
 * @param d Parameter d.
 * @param kindset Parameter kindset.
 * @param id Parameter id.
 * @return Resulting status or value.
 */
hid_data_t hid_start_parse(report_desc_t d, int kindset, int id);
/**
 * @brief End iteration over a USB HID report descriptor.
 * @param s Parameter s.
 */
void hid_end_parse(hid_data_t s);
/**
 * @brief Fetch next item from an active USB HID parser state.
 * @param s Parameter s.
 * @param h Parameter h.
 * @return Resulting status or value.
 */
int hid_get_item(hid_data_t s, hid_item_t *h);
/**
 * @brief Compute total size in bytes of a USB HID report.
 * @param d Parameter d.
 * @param k Parameter k.
 * @param id Parameter id.
 * @return Resulting status or value.
 */
int hid_report_size(report_desc_t d, enum hid_kind k, int id);
/**
 * @brief Locate a specific usage item inside a USB HID report descriptor.
 * @param d Parameter d.
 * @param usage Parameter usage.
 * @param k Parameter k.
 * @param h Parameter h.
 * @param id Parameter id.
 * @return Resulting status or value.
 */
int hid_locate(report_desc_t d, unsigned int usage, enum hid_kind k,
               hid_item_t *h, int id);
/**
 * @brief Format a USB HID usage page number as a human-readable string.
 * @param i Parameter i.
 * @return Resulting status or value.
 */
const char *hid_usage_page(int i);
/**
 * @brief Format a combined USB HID usage code as a human-readable string.
 * @param u Parameter u.
 * @return Resulting status or value.
 */
const char *hid_usage_in_page(awm_hid_usage_t u);
/**
 * @brief Initialize USB HID usage table from an optional table path.
 * @param file Parameter file.
 */
void hid_init(const char *file);
/**
 * @brief Parse a symbolic usage-in-page name into a 32-bit usage value.
 * @param name Parameter name.
 * @return Resulting status or value.
 */
awm_hid_susage_t hid_parse_usage_in_page(const char *name);
/**
 * @brief Parse a symbolic usage page name into a usage page number.
 * @param name Parameter name.
 * @return Resulting status or value.
 */
int hid_parse_usage_page(const char *name);
/**
 * @brief Extract an integer field value from a raw USB HID report buffer.
 * @param p Parameter p.
 * @param h Parameter h.
 * @return Resulting status or value.
 */
int32_t hid_get_data(const void *p, const hid_item_t *h);
/**
 * @brief Encode an integer field value into a raw USB HID report buffer.
 * @param p Parameter p.
 * @param h Parameter h.
 * @param data Parameter data.
 */
void hid_set_data(void *p, const hid_item_t *h, int32_t data);
/**
 * @brief Read a USB HID report from an open device descriptor.
 * @param fd Parameter fd.
 * @param k Parameter k.
 * @param data Parameter data.
 * @param size Parameter size.
 * @return Resulting status or value.
 */
int hid_get_report(int fd, enum hid_kind k, unsigned char *data,
                   unsigned int size);
/**
 * @brief Send a USB HID report to an open device descriptor.
 * @param fd Parameter fd.
 * @param k Parameter k.
 * @param data Parameter data.
 * @param size Parameter size.
 * @return Resulting status or value.
 */
int hid_set_report(int fd, enum hid_kind k, unsigned char *data,
                   unsigned int size);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_USBHID_H */
