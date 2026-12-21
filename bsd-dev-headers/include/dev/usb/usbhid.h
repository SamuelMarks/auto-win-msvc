/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <dev/usb/usbhid.h> */
#ifndef BSD_DEV_USB_USBHID_H
#define BSD_DEV_USB_USBHID_H

/**
 * @file usbhid.h
 * @brief FreeBSD USB HID item flag definitions (<dev/usb/usbhid.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<dev/usb/usbhid.h>`).
 */

/* clang-format off */
#include <sys/cdefs.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro HIO_CONST. */
#define HIO_CONST 0x001
/** @brief Macro HIO_VARIABLE. */
#define HIO_VARIABLE 0x002
/** @brief Macro HIO_RELATIVE. */
#define HIO_RELATIVE 0x004
/** @brief Macro HIO_WRAP. */
#define HIO_WRAP 0x008
/** @brief Macro HIO_NONLINEAR. */
#define HIO_NONLINEAR 0x010
/** @brief Macro HIO_NOPREF. */
#define HIO_NOPREF 0x020
/** @brief Macro HIO_NULLSTATE. */
#define HIO_NULLSTATE 0x040
/** @brief Macro HIO_VOLATILE. */
#define HIO_VOLATILE 0x080
/** @brief Macro HIO_BUFFERED. */
#define HIO_BUFFERED 0x100

/** @brief Macro UHID_INPUT_REPORT. */
#define UHID_INPUT_REPORT 0x01
/** @brief Macro UHID_OUTPUT_REPORT. */
#define UHID_OUTPUT_REPORT 0x02
/** @brief Macro UHID_FEATURE_REPORT. */
#define UHID_FEATURE_REPORT 0x03

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_DEV_USB_USBHID_H */
