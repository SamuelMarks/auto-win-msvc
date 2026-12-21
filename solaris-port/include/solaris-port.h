/* UPSTREAM_REFERENCE: Solaris | Oracle Solaris 11.4 / illumos-gate |
 * <solaris-port.h> */
#ifndef SOLARIS_PORT_H
#define SOLARIS_PORT_H

/**
 * @file solaris-port.h
 * @brief Solaris event ports compatibility layer for MSVC.
 * @par Upstream Standard:
 * Solaris: Oracle Solaris 11.4 / illumos-gate (`<solaris-port.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#include <stddef.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Retrieves information on solaris-port availability.
 * @param[out] out_available Pointer to integer receiving availability status (0
 * for stub).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t solaris_port_get_info(int *out_available);

#if defined(_MSC_VER) || defined(_WIN32)

/**
 * @struct port_event
 * @brief Solaris port event notification structure.
 */
struct port_event {
  /** @brief Event types that occurred. */
  int portev_events;
  /** @brief Event source. */
  unsigned short portev_source;
  /** @brief Padding. */
  unsigned short portev_pad;
  /** @brief Event object pointer or identifier. */
  uintptr_t portev_object;
  /** @brief User pointer associated with object. */
  void *portev_user;
};

/** @brief Typedef alias for Solaris port_event notification structure. */
typedef struct port_event port_event_t;

/**
 * @brief Forward declaration of struct timespec.
 */
struct timespec;

/**
 * @brief Creates a new event port.
 * @return File descriptor for the new port, or -1 on failure with errno set.
 */
int port_create(void);

/**
 * @brief Associates a specific event source and object with an event port.
 * @param port Port descriptor.
 * @param source Event source type.
 * @param object Object identifier.
 * @param events Monitored events mask.
 * @param user User data associated with the association.
 * @return 0 on success, or -1 on error with errno set.
 */
int port_associate(int port, int source, uintptr_t object, int events,
                   void *user);

/**
 * @brief Retrieves one or more events from an event port.
 * @param port Port descriptor.
 * @param list Pointer to an array of port_event structures.
 * @param max_events Maximum number of events to retrieve (renamed from `max`
 * to prevent Win32 SDK min/max macro expansion hazards).
 * @param nget In/out pointer specifying desired count and receiving retrieved
 * count.
 * @param timeout Maximum duration to wait.
 * @return 0 on success, or -1 on error with errno set.
 */
int port_getn(int port, struct port_event *list, unsigned int max_events,
              unsigned int *nget, const struct timespec *timeout);

#endif /* defined(_MSC_VER) || defined(_WIN32) */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SOLARIS_PORT_H */
