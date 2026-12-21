/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <linux/magic.h> */
/**
 * @file magic.h
 * @brief Portability declarations for magic.h (linux-magic).
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<linux/magic.h>`).
 */

/* clang-format off */
#if !defined(LINUX_MAGIC_H_)
#if defined(__has_include_next)
#if __has_include_next(<linux/magic.h>)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#endif
#include_next <linux/magic.h>
#endif
#elif defined(__linux__) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC system_header
#include_next <linux/magic.h>
#endif
#endif
/* clang-format on */

#ifndef LINUX_MAGIC_H_
/** @brief Header guard for <linux/magic.h>. */
#define LINUX_MAGIC_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifndef ADFS_SUPER_MAGIC
/** @brief ADFS filesystem magic number. */
#define ADFS_SUPER_MAGIC 0xadf5
#endif
#ifndef AFFS_SUPER_MAGIC
/** @brief AFFS filesystem magic number. */
#define AFFS_SUPER_MAGIC 0xadff
#endif
#ifndef AUTOFS_SUPER_MAGIC
/** @brief autofs filesystem magic number. */
#define AUTOFS_SUPER_MAGIC 0x0187
#endif
#ifndef BINFMTFS_MAGIC
/** @brief binfmt_misc filesystem magic number. */
#define BINFMTFS_MAGIC 0x42494e4dUL
#endif
#ifndef BPF_FS_MAGIC
/** @brief BPF filesystem magic number. */
#define BPF_FS_MAGIC 0xcafe4a11UL
#endif
#ifndef BTRFS_SUPER_MAGIC
/** @brief Btrfs filesystem magic number. */
#define BTRFS_SUPER_MAGIC 0x9123683eUL
#endif
#ifndef CGROUP_SUPER_MAGIC
/** @brief cgroup v1 filesystem magic number. */
#define CGROUP_SUPER_MAGIC 0x27e0ebUL
#endif
#ifndef CGROUP2_SUPER_MAGIC
/** @brief cgroup v2 filesystem magic number. */
#define CGROUP2_SUPER_MAGIC 0x63677270UL
#endif
#ifndef CODA_SUPER_MAGIC
/** @brief Coda filesystem magic number. */
#define CODA_SUPER_MAGIC 0x73757245UL
#endif
#ifndef CRAMFS_MAGIC
/** @brief cramfs filesystem magic number. */
#define CRAMFS_MAGIC 0x28cd3d45UL
#endif
#ifndef DEBUGFS_MAGIC
/** @brief debugfs filesystem magic number. */
#define DEBUGFS_MAGIC 0x64626720UL
#endif
#ifndef DEVPTS_SUPER_MAGIC
/** @brief devpts filesystem magic number. */
#define DEVPTS_SUPER_MAGIC 0x1cd1
#endif
#ifndef EFS_SUPER_MAGIC
/** @brief EFS filesystem magic number. */
#define EFS_SUPER_MAGIC 0x414a53UL
#endif
#ifndef EXT2_SUPER_MAGIC
/** @brief ext2 filesystem magic number. */
#define EXT2_SUPER_MAGIC 0xef53
#endif
#ifndef EXT3_SUPER_MAGIC
/** @brief ext3 filesystem magic number. */
#define EXT3_SUPER_MAGIC 0xef53
#endif
#ifndef EXT4_SUPER_MAGIC
/** @brief ext4 filesystem magic number. */
#define EXT4_SUPER_MAGIC 0xef53
#endif
#ifndef F2FS_SUPER_MAGIC
/** @brief F2FS filesystem magic number. */
#define F2FS_SUPER_MAGIC 0xf2f52010UL
#endif
#ifndef FUSE_SUPER_MAGIC
/** @brief FUSE filesystem magic number. */
#define FUSE_SUPER_MAGIC 0x65735546UL
#endif
#ifndef HOSTFS_SUPER_MAGIC
/** @brief hostfs filesystem magic number. */
#define HOSTFS_SUPER_MAGIC 0x00c0ffeeUL
#endif
#ifndef HPFS_SUPER_MAGIC
/** @brief HPFS filesystem magic number. */
#define HPFS_SUPER_MAGIC 0xf995e849UL
#endif
#ifndef HUGETLBFS_MAGIC
/** @brief hugetlbfs filesystem magic number. */
#define HUGETLBFS_MAGIC 0x958458f6UL
#endif
#ifndef ISOFS_SUPER_MAGIC
/** @brief ISO 9660 filesystem magic number. */
#define ISOFS_SUPER_MAGIC 0x9660
#endif
#ifndef JFFS2_SUPER_MAGIC
/** @brief JFFS2 filesystem magic number. */
#define JFFS2_SUPER_MAGIC 0x72b6
#endif
#ifndef MINIX_SUPER_MAGIC
/** @brief Minix v1 filesystem magic number. */
#define MINIX_SUPER_MAGIC 0x137f
#endif
#ifndef MSDOS_SUPER_MAGIC
/** @brief FAT/MS-DOS filesystem magic number. */
#define MSDOS_SUPER_MAGIC 0x4d44
#endif
#ifndef NCP_SUPER_MAGIC
/** @brief NCP filesystem magic number. */
#define NCP_SUPER_MAGIC 0x564c
#endif
#ifndef NFS_SUPER_MAGIC
/** @brief NFS filesystem magic number. */
#define NFS_SUPER_MAGIC 0x6969
#endif
#ifndef NILFS_SUPER_MAGIC
/** @brief NILFS2 filesystem magic number. */
#define NILFS_SUPER_MAGIC 0x3434
#endif
#ifndef NSFS_MAGIC
/** @brief nsfs namespace filesystem magic number. */
#define NSFS_MAGIC 0x6e736673UL
#endif
#ifndef OVERLAYFS_SUPER_MAGIC
/** @brief OverlayFS filesystem magic number. */
#define OVERLAYFS_SUPER_MAGIC 0x794c7630UL
#endif
#ifndef PIPEFS_MAGIC
/** @brief pipefs magic number. */
#define PIPEFS_MAGIC 0x50495045UL
#endif
#ifndef PROC_SUPER_MAGIC
/** @brief procfs filesystem magic number. */
#define PROC_SUPER_MAGIC 0x9fa0
#endif
#ifndef PSTOREFS_MAGIC
/** @brief pstore filesystem magic number. */
#define PSTOREFS_MAGIC 0x6165676cUL
#endif
#ifndef QNX4_SUPER_MAGIC
/** @brief QNX4 filesystem magic number. */
#define QNX4_SUPER_MAGIC 0x002f
#endif
#ifndef RAMFS_MAGIC
/** @brief ramfs filesystem magic number. */
#define RAMFS_MAGIC 0x858458f6UL
#endif
#ifndef REISERFS_SUPER_MAGIC
/** @brief ReiserFS filesystem magic number. */
#define REISERFS_SUPER_MAGIC 0x52654973UL
#endif
#ifndef SECURITYFS_MAGIC
/** @brief securityfs filesystem magic number. */
#define SECURITYFS_MAGIC 0x73636673UL
#endif
#ifndef SELINUX_MAGIC
/** @brief SELinux filesystem magic number. */
#define SELINUX_MAGIC 0xf97cff8cUL
#endif
#ifndef SMACK_MAGIC
/** @brief Smack filesystem magic number. */
#define SMACK_MAGIC 0x43415d53UL
#endif
#ifndef SMB_SUPER_MAGIC
/** @brief SMB filesystem magic number. */
#define SMB_SUPER_MAGIC 0x517b
#endif
#ifndef SOCKFS_MAGIC
/** @brief sockfs magic number. */
#define SOCKFS_MAGIC 0x534f434bUL
#endif
#ifndef SQUASHFS_MAGIC
/** @brief SquashFS filesystem magic number. */
#define SQUASHFS_MAGIC 0x73717368UL
#endif
#ifndef SYSFS_MAGIC
/** @brief sysfs filesystem magic number. */
#define SYSFS_MAGIC 0x62656572UL
#endif
#ifndef TMPFS_MAGIC
/** @brief tmpfs filesystem magic number. */
#define TMPFS_MAGIC 0x01021994UL
#endif
#ifndef TRACEFS_MAGIC
/** @brief tracefs filesystem magic number. */
#define TRACEFS_MAGIC 0x74726163UL
#endif
#ifndef USBDEVICE_SUPER_MAGIC
/** @brief usbdevfs filesystem magic number. */
#define USBDEVICE_SUPER_MAGIC 0x9fa2
#endif
#ifndef V9FS_MAGIC
/** @brief Plan 9 9p filesystem magic number. */
#define V9FS_MAGIC 0x01021997UL
#endif
#ifndef XENFS_SUPER_MAGIC
/** @brief xenfs filesystem magic number. */
#define XENFS_SUPER_MAGIC 0xabba1974UL
#endif
#ifndef XFS_SUPER_MAGIC
/** @brief XFS filesystem magic number. */
#define XFS_SUPER_MAGIC 0x58465342UL
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LINUX_MAGIC_H_ */
