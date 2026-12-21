/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/font.h> */
#ifndef SYS_FONT_H
#define SYS_FONT_H

/**
 * @file font.h
 * @brief FreeBSD vt(4) console font definitions (<sys/font.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/font.h>`).
 */

/* clang-format off */
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
#include <sys/cdefs.h>
#include <sys/queue.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Enumeration vfnt_map_type. */
enum vfnt_map_type {
  /** @brief Enumerator VFNT_MAP_NORMAL. */ VFNT_MAP_NORMAL = 0,
  /** @brief Enumerator VFNT_MAP_NORMAL_RIGHT. */ VFNT_MAP_NORMAL_RIGHT,
  /** @brief Enumerator VFNT_MAP_BOLD. */ VFNT_MAP_BOLD,
  /** @brief Enumerator VFNT_MAP_BOLD_RIGHT. */ VFNT_MAP_BOLD_RIGHT,
  /** @brief Enumerator VFNT_MAPS. */ VFNT_MAPS
};

/** @brief Type font_info. */
struct font_info {
  /** @brief Field fi_checksum. */
  int32_t fi_checksum;
  /** @brief Field fi_width. */
  uint32_t fi_width;
  /** @brief Field fi_height. */
  uint32_t fi_height;
  /** @brief Field fi_bitmap_size. */
  uint32_t fi_bitmap_size;
  /** @brief Field fi_map_count. */
  uint32_t fi_map_count[VFNT_MAPS];
};

#if defined(_MSC_VER) || defined(__WATCOMC__)
#pragma pack(push, 1)
#endif
/** @brief Type vfnt_map. */
struct vfnt_map {
  /** @brief Field vfm_src. */
  uint32_t vfm_src;
  /** @brief Field vfm_dst. */
  uint16_t vfm_dst;
  /** @brief Field vfm_len. */
  uint16_t vfm_len;
} __packed; /**< Variable __packed. */
#if defined(_MSC_VER) || defined(__WATCOMC__)
#pragma pack(pop)
#endif
/** @brief Typedef vfnt_map_t. */
typedef struct vfnt_map vfnt_map_t;

/** @brief Type vt_font. */
struct vt_font {
  /** @brief Field vf_map. */
  vfnt_map_t *vf_map[VFNT_MAPS];
  /** @brief Field vf_bytes. */
  uint8_t *vf_bytes;
  /** @brief Field vf_height. */
  uint32_t vf_height;
  /** @brief Field vf_width. */
  uint32_t vf_width;
  /** @brief Field vf_map_count. */
  uint32_t vf_map_count[VFNT_MAPS];
  /** @brief Field vf_refcount. */
  uint32_t vf_refcount;
};

/** @brief Type vt_font_bitmap_data. */
typedef struct vt_font_bitmap_data {
  /** @brief Field vfbd_width. */
  uint32_t vfbd_width;
  /** @brief Field vfbd_height. */
  uint32_t vfbd_height;
  /** @brief Field vfbd_compressed_size. */
  uint32_t vfbd_compressed_size;
  /** @brief Field vfbd_uncompressed_size. */
  uint32_t vfbd_uncompressed_size;
  /** @brief Field vfbd_compressed_data. */
  uint8_t *vfbd_compressed_data;
  /** @brief Field vfbd_font. */
  struct vt_font *vfbd_font;
} vt_font_bitmap_data_t;

/** @brief Enumeration FONT_FLAGS. */
typedef enum { /** @brief Enumerator FONT_AUTO. */ FONT_AUTO,
               /** @brief Enumerator FONT_MANUAL. */ FONT_MANUAL,
               /** @brief Enumerator FONT_BUILTIN. */ FONT_BUILTIN,
               /** @brief Enumerator FONT_RELOAD. */ FONT_RELOAD } FONT_FLAGS;

/** @brief Type fontlist. */
struct fontlist {
  /** @brief Field font_name. */
  char *font_name;
  /** @brief Field font_flags. */
  FONT_FLAGS font_flags;
  /** @brief Field font_data. */
  vt_font_bitmap_data_t *font_data;
  /** @brief Field font_load. */
  vt_font_bitmap_data_t *(*font_load)(char *);
  /** @brief Field STAILQ_ENTRY. */
  STAILQ_ENTRY(fontlist) font_next;
};

/**
 * @brief Function STAILQ_HEAD.
 * @return Resulting status or value.
 */
typedef STAILQ_HEAD(font_list, fontlist) font_list_t;

/** @brief Macro FONT_HEADER_MAGIC. */
#define FONT_HEADER_MAGIC "VFNT0002"
#if defined(_MSC_VER) || defined(__WATCOMC__)
#pragma pack(push, 1)
#endif
/** @brief Type font_header. */
struct font_header {
  /** @brief Field fh_magic. */
  uint8_t fh_magic[8];
  /** @brief Field fh_width. */
  uint8_t fh_width;
  /** @brief Field fh_height. */
  uint8_t fh_height;
  /** @brief Field fh_pad. */
  uint16_t fh_pad;
  /** @brief Field fh_glyph_count. */
  uint32_t fh_glyph_count;
  /** @brief Field fh_map_count. */
  uint32_t fh_map_count[VFNT_MAPS];
} __packed;
#if defined(_MSC_VER) || defined(__WATCOMC__)
#pragma pack(pop)
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_FONT_H */
