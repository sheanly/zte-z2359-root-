/* CALIBRATED FOR Linux 5.4.276-android12-9-gb3b92685b181 (ZTE Z2359): struct offsets
   verified from kernel image disassembly (zword), init_task literal and v5.4 headers.
   UNVERIFIED (inherited from rodin template): FAKE_TASK_TASK_GROUP_OFF,
   FAKE_TASK_UCLAMP_REQ_OFF, FAKE_TASK_UCLAMP_OFF, PSELECT_* and payload offsets
   (LOCK_OFF/W0_OFF/.../WAITERS). */
/* WARNING: BTF was not available. Struct/layout macros not recovered from this image; values not overwritten above were inherited from template rodin/target.h. BTF error: 有效 vmlinux BTF 候选不唯一: [] */
/* Generated for zte_z2359 from boot_a.img without BTF; template=rodin. */
#ifndef TARGET_H
#define TARGET_H

#define BUILD_VARIANT_LABEL "zte_z2359_no_btf"
#ifndef BUILD_FINGERPRINT
#define BUILD_FINGERPRINT "unknown"
#endif

#define KIMAGE_TEXT_BASE 0xffffffc010080000ULL
#define P0_PAGE_OFFSET 0xffffff8000000000ULL
#define P0_PHYS_OFFSET 0x80000000ULL
#define P0_KERNEL_PHYS_LOAD 0x80080000ULL
#define KERNELSNITCH_IDENTITY_START 0xffffff8000000000ULL
#define KERNELSNITCH_IDENTITY_END 0xffffff9000000000ULL
#define DIRECT_MAP_BASE 0xffffff8000000000ULL
#define DIRECT_MAP_END 0xffffff9000000000ULL
/* VA_BITS=39 (4 KiB pages): VMEMMAP_SIZE = (_PAGE_END(39) - PAGE_OFFSET) >>
 * (PAGE_SHIFT - STRUCT_PAGE_MAX_SHIFT) = 0x4000000000 >> 6 = 4 GiB;
 * VMEMMAP_START = -(4 GiB) - SZ_2M = 0xfffffffeffe00000. Reading struct page
 * through the old 0xfffffffe00000000 alias caused a level-1 translation
 * fault (pstore console-ramoops: Oops 96000005 in __arch_copy_to_user from
 * configfs_read_file, x1=0xfffffffe00e3bc08). */
#define VMEMMAP_START 0xfffffffeffe00000ULL

#define PSELECT_WAITER_WORD_SHIFT 0
/* mm_cache_init (0x20d353c): kmem_cache_create("mm_struct", 0x398, 0,
 * SLAB_ACCOUNT|SLAB_PANIC|SLAB_HWCACHE_ALIGN, ...) -> 0x3c0 aligned object.
 * SLUB calculate_order(960) with 8/16 CPUs: min_objects = 4*(fls(nr_cpus)+1)
 * clamped to order-3 capacity (34); get_order(20*960)=3, 32768%960=128 ->
 * ORDER 3 (32 KiB), 34 objects/slab, cpu_partial=13, min_partial=5.
 * Empirical: KernelSnitch grid with order=3 (sz 0x3c0) finds the mm_struct on
 * the first attempt; order=0 fails ~90% of attempts (5/34 coverage). */
#define MM_STRUCT_SZ 0x3c0
#define MM_SLAB_ORDER 3
#define MM_SLAB_SIZE 0x8000
#define SKB_DATA_DELTA 0
/* alloc_skb_with_frags: 0xe00 + SKB_DATA_ALIGN(skb_shared_info 0x140) = 0xf40
 * -> kmalloc-4k, whose SLUB slab is ORDER 3 (32 KiB, 8 pages/objects).
 * The freed order-3 mm_struct block is recycled as one kmalloc-4k slab:
 * every 4 KiB page becomes an skb data object -> the identical payload lands
 * on all 8 pages, including the block base used for fake_fops/fake_lock. */
#define SKB_SEND_SIZE 0xe00
/* kmalloc-4k had ~90 free objects in node/cpu partial slabs on the real
 * device; 64 sends never reached new_slab (slabinfo stayed at 235 slabs).
 * The freed order-3 block can merge with a free buddy (order 4..10); each
 * kmalloc-4k new_slab takes one 32 KiB sub-block (8 sends). 1024 sends
 * allocate 128 new slabs, covering every merge order up to MAX_ORDER. */
#define SKB_RECLAIM_SENDS 4096
#define KSNITCH_COLLISIONS 12
#define PSELECT_CFI_ROUTE_ATTEMPTS 12
#define PSELECT_CFI_REPREPARE_EVERY 4

#define ASHMEM_MISC_FOPS_OFF 0x23a5de0ULL
#define ASHMEM_FOPS_OFF 0x1e536b8ULL
#define ASHMEM_IOCTL_OFF 0xf7d8fcULL
#define ASHMEM_COMPAT_IOCTL_OFF 0xf7e810ULL
#define ASHMEM_MMAP_OFF 0xf7e864ULL
#define ASHMEM_OPEN_OFF 0xf7ead4ULL
#define ASHMEM_RELEASE_OFF 0xf7eb6cULL
#define ASHMEM_SHOW_FDINFO_OFF 0xf7ed3cULL
#define CONFIGFS_READ_ITER_OFF 0x5af488ULL
#define CONFIGFS_BIN_WRITE_ITER_OFF 0x5affccULL
#define COPY_SPLICE_READ_OFF 0x4ea4f8ULL
#define NOOP_LLSEEK_OFF 0x479608ULL
#define INIT_TASK_OFF 0x22eac80ULL
#define INIT_UTS_NS_OFF 0x22eaa28ULL
#define EMPTY_ZERO_PAGE_OFF 0x2484000ULL
#define ROOT_TASK_GROUP_OFF 0x248adc0ULL
#define SELINUX_BLOB_SIZES_OFF 0x1e92724ULL
/* struct selinux_state (0x260a328): +0 bool disabled, +1 bool enforcing,
 * +2 bool checkreqprot, +3 bool initialized, +0x10 avc, +0x18 ss.
 * Verified in IDA: sel_read_enforce 0x7e0c38 (LDRB [X8,#1]),
 * sel_write_enforce 0x7e0d58 (STRB W8,[X21,#1]),
 * avc_denied 0x7cceb0 (LDRB W12,[X0,#1]); selinux_init 0x21012c8 STRB [X20,#1]. */
#define SELINUX_STATE_OFF 0x260a328ULL
#define SELINUX_ENFORCING_OFF (SELINUX_STATE_OFF + 1ULL) /* 0x260a329 */
#define SECURITY_HOOK_HEADS_OFF 0x1e920a0ULL
#define KMALLOC_CACHES_OFF 0x1e91bf0ULL
#define ANON_PIPE_BUF_OPS_OFF 0x1d19438ULL

#define ASHMEM_MISC_FOPS (KIMAGE_TEXT_BASE + ASHMEM_MISC_FOPS_OFF)
#define ASHMEM_FOPS (KIMAGE_TEXT_BASE + ASHMEM_FOPS_OFF)
#define ASHMEM_IOCTL (KIMAGE_TEXT_BASE + ASHMEM_IOCTL_OFF)
#define ASHMEM_COMPAT_IOCTL (KIMAGE_TEXT_BASE + ASHMEM_COMPAT_IOCTL_OFF)
#define ASHMEM_MMAP (KIMAGE_TEXT_BASE + ASHMEM_MMAP_OFF)
#define ASHMEM_OPEN (KIMAGE_TEXT_BASE + ASHMEM_OPEN_OFF)
#define ASHMEM_RELEASE (KIMAGE_TEXT_BASE + ASHMEM_RELEASE_OFF)
#define ASHMEM_SHOW_FDINFO (KIMAGE_TEXT_BASE + ASHMEM_SHOW_FDINFO_OFF)
#define CONFIGFS_READ_ITER (KIMAGE_TEXT_BASE + CONFIGFS_READ_ITER_OFF)
#define CONFIGFS_BIN_WRITE_ITER (KIMAGE_TEXT_BASE + CONFIGFS_BIN_WRITE_ITER_OFF)
#define COPY_SPLICE_READ (KIMAGE_TEXT_BASE + COPY_SPLICE_READ_OFF)
#define NOOP_LLSEEK (KIMAGE_TEXT_BASE + NOOP_LLSEEK_OFF)
#define INIT_TASK (KIMAGE_TEXT_BASE + INIT_TASK_OFF)
#define INIT_UTS_NS (KIMAGE_TEXT_BASE + INIT_UTS_NS_OFF)
#define EMPTY_ZERO_PAGE (KIMAGE_TEXT_BASE + EMPTY_ZERO_PAGE_OFF)
#define ROOT_TASK_GROUP (KIMAGE_TEXT_BASE + ROOT_TASK_GROUP_OFF)
#define SELINUX_BLOB_SIZES (KIMAGE_TEXT_BASE + SELINUX_BLOB_SIZES_OFF)
#define SELINUX_ENFORCING (KIMAGE_TEXT_BASE + SELINUX_ENFORCING_OFF)
#define SECURITY_HOOK_HEADS (KIMAGE_TEXT_BASE + SECURITY_HOOK_HEADS_OFF)
#define KMALLOC_CACHES (KIMAGE_TEXT_BASE + KMALLOC_CACHES_OFF)
#define ANON_PIPE_BUF_OPS (KIMAGE_TEXT_BASE + ANON_PIPE_BUF_OPS_OFF)

#define SLIDE_NFULNL_LOGGER_OFF 0x22e0a80ULL
#define SLIDE_LOGGERS_0_1_OFF 0x22e09b0ULL
#define SLIDE_RANDOM_BOOT_ID_DATA_OFF 0x236e570ULL
#define SLIDE_INIT_TASK_OFF INIT_TASK_OFF
#define SLIDE_ROOT_TASK_GROUP_OFF ROOT_TASK_GROUP_OFF
#define SLIDE_SYSCTL_BOOTID_OFF 0x271ae89ULL

#define SLIDE_NFULNL_LOGGER_IMAGE (KIMAGE_TEXT_BASE + SLIDE_NFULNL_LOGGER_OFF)
#define SLIDE_LOGGERS_0_1_IMAGE (KIMAGE_TEXT_BASE + SLIDE_LOGGERS_0_1_OFF)
#define SLIDE_RANDOM_BOOT_ID_DATA_IMAGE (KIMAGE_TEXT_BASE + SLIDE_RANDOM_BOOT_ID_DATA_OFF)
#define SLIDE_INIT_TASK_IMAGE (KIMAGE_TEXT_BASE + SLIDE_INIT_TASK_OFF)
#define SLIDE_ROOT_TASK_GROUP_IMAGE (KIMAGE_TEXT_BASE + SLIDE_ROOT_TASK_GROUP_OFF)
#define SLIDE_SYSCTL_BOOTID_IMAGE (KIMAGE_TEXT_BASE + SLIDE_SYSCTL_BOOTID_OFF)

/* Order-0 (4 KiB) payload layout: all fields fit in one 4 KiB slab page. */
#define FOPS_OFF 0x000
#define LOCK_OFF 0x100
#define W0_OFF 0x180
#define FAKE_TASK_OFF 0x200
#define RIGHT_OFF 0xa50
#define LEFT_OFF 0xa80
#define SCRATCH_OFF 0xb00

#define WAITER_LOCAL_OFF 0x90
#define WAITER_TREE_ENTRY_OFF 0x0
#define WAITER_PI_TREE_ENTRY_OFF 0x18
#define WAITER_TASK_OFF 0x30
#define WAITER_LOCK_OFF 0x38
#define WAITER_WAKE_STATE_OFF 0x50
#define WAITER_PRIO_OFF 0x40
#define WAITER_DEADLINE_OFF 0x48
#define WAITER_WW_CTX_OFF 0x58
#define FAKE_WAITER_TREE_PRIO_OFF 0x40
#define FAKE_WAITER_TREE_DEADLINE_OFF 0x48
#define FAKE_WAITER_PI_TREE_ENTRY_OFF 0x18
#define FAKE_WAITER_PI_TREE_PRIO_OFF 0x40
#define FAKE_WAITER_PI_TREE_DEADLINE_OFF 0x48
#define FAKE_WAITER_TASK_OFF 0x30
#define FAKE_WAITER_LOCK_OFF 0x38
#define FAKE_WAITER_WAKE_STATE_OFF 0x50
#define FAKE_WAITER_WW_CTX_OFF 0x58
#define FAKE_TASK_USAGE_OFF 0x38
#define FAKE_TASK_PRIO_OFF 0x7c
#define FAKE_TASK_NORMAL_PRIO_OFF 0x84
#define FAKE_TASK_TASK_GROUP_OFF 0x348
#define FAKE_TASK_PI_LOCK_OFF 0x81c
#define FAKE_TASK_PI_WAITERS_OFF 0x828
#define FAKE_TASK_PI_TOP_TASK_OFF 0x838
#define FAKE_TASK_PI_BLOCKED_ON_OFF 0x840
#define FAKE_TASK_UCLAMP_REQ_OFF 0x350
#define FAKE_TASK_UCLAMP_OFF 0x358

#define CFG_PAGE_OFF 0x10
#define CFG_NEEDS_READ_FILL_OFF 0x40
#define CFG_BIN_BUFFER_OFF 0x48
#define CFG_BIN_BUFFER_SIZE_OFF 0x50
#define CFG_CB_MAX_SIZE_OFF 0x54
#define MM_OWNER_OFF 0x320
#define TASK_PID_OFF 0x590
#define TASK_TGID_OFF 0x594
#define TASK_REAL_PARENT_OFF 0x5a0
#define TASK_ATOMIC_FLAGS_OFF 0x558
#define TASK_REAL_CRED_OFF 0x740
#define TASK_CRED_OFF 0x748
#define TASK_COMM_OFF 0x758
#define TASK_TASKS_OFF 0x490
#define TASK_SECCOMP_OFF 0x7f8
#define CRED_UID_OFF 0x4
#define CRED_SECUREBITS_OFF 0x24
#define CRED_CAPS_OFF 0x28
#define CRED_SECURITY_OFF 0x78
#define SECCOMP_MODE_OFF 0x0
#define SECCOMP_FILTER_COUNT_OFF 0x4
#define SECCOMP_FILTER_OFF 0x8
#define TASK_THREAD_INFO_FLAGS_OFF 0x0
#define SELINUX_CRED_BLOB_OFF 0x0
#define SELINUX_CRED_OSID_OFF 0x0
#define SELINUX_CRED_SID_OFF 0x4
#define TIF_SECCOMP_BIT 11
#define PFA_NO_NEW_PRIVS_BIT 0

#define STRUCT_PAGE_SIZE 0x40
#define STRUCT_PAGE_COMPOUND_HEAD_OFF 0x8
#define STRUCT_SLAB_CACHE_OFF 0x18
#define STRUCT_PAGE_TYPE_OFF 0x30

#define PIPE_BUFFER_SIZE 0x28
#define PIPE_BUFFER_SLOTS 32
#define PIPE_BUF_FLAG_CAN_MERGE 0x10
#define PIPE_INODE_INFO_STRUCT_SIZE 0x88
#define PIPE_INODE_INFO_SIZE 0x88
#define PIPE_INODE_INFO_SLOTS_PER_PAGE 18
#define PIPE_HEAD_OFF 0x38
#define PIPE_TAIL_OFF 0x3c
#define PIPE_MAX_USAGE_OFF 0x40
#define PIPE_RING_SIZE_OFF 0x44
#define PIPE_NR_ACCOUNTED_OFF 0x48
#define PIPE_READERS_OFF 0x4c
#define PIPE_WRITERS_OFF 0x50
#define PIPE_FILES_OFF 0x54
#define PIPE_TMP_PAGE_OFF 0x60
#define PIPE_BUFS_OFF 0x78
#define PIPE_USER_OFF 0x80

#define FOPS_OWNER_OFF 0x0
#define FOPS_LLSEEK_OFF 0x8
#define FOPS_READ_OFF 0x10
#define FOPS_WRITE_OFF 0x18
#define FOPS_READ_ITER_OFF 0x20
#define FOPS_WRITE_ITER_OFF 0x28
#define FOPS_IOCTL_OFF 0x50
#define FOPS_COMPAT_IOCTL_OFF 0x58
#define FOPS_MMAP_OFF 0x60
#define FOPS_OPEN_OFF 0x70
#define FOPS_RELEASE_OFF 0x80
#define FOPS_SPLICE_READ_OFF 0xc8
#define FOPS_SHOW_FDINFO_OFF 0xe0

/* ---- CFI_CLANG (LTO) canonical jump-table slots.
 * CONFIG_CFI_CLANG=y, CONFIG_CFI_CLANG_SHADOW=y, CONFIG_CFI_PERMISSIVE unset.
 * Function-pointer tables in this image hold addresses of 4-byte `B` stubs
 * (each verified to branch to the real function), not raw function
 * addresses. An indirect call through a raw function address fails
 * __cfi_slowpath -> panic. Fake fops slots and pointer comparisons must use
 * these canonical slot addresses (image offsets, relocated by KASLR slide).
 *   noop_llseek             0x1628fe4 -> 0x479608
 *   ashmem_llseek           0x162903c -> 0xf7d4b4
 *   ashmem_read_iter        0x162a298 -> 0xf7d6c8
 *   ashmem_ioctl            0x16356c0 -> 0xf7d8fc
 *   compat_ashmem_ioctl     0x16356c4 -> 0xf7e810
 *   ashmem_mmap             0x162a320 -> 0xf7e864
 *   ashmem_open             0x1635318 -> 0xf7ead4
 *   ashmem_release          0x163531c -> 0xf7eb6c
 *   ashmem_show_fdinfo      0x1627bfc -> 0xf7ed3c
 *   copy_splice_read        0x162a3a8 -> 0x4ea4f8
 *   configfs_read_file      0x163477c -> 0x5af488
 *   configfs_write_bin_file 0x1634a28 -> 0x5affcc
 *   configfs_read_bin_file  0x1634a28+4 -> 0x5afcf8
 */
#define CFI_NOOP_LLSEEK_OFF 0x1628fe4ULL
#define CFI_ASHMEM_LLSEEK_OFF 0x162903cULL
#define CFI_ASHMEM_READ_ITER_OFF 0x162a298ULL
#define CFI_ASHMEM_IOCTL_OFF 0x16356c0ULL
#define CFI_COMPAT_ASHMEM_IOCTL_OFF 0x16356c4ULL
#define CFI_ASHMEM_MMAP_OFF 0x162a320ULL
#define CFI_ASHMEM_OPEN_OFF 0x1635318ULL
#define CFI_ASHMEM_RELEASE_OFF 0x163531cULL
#define CFI_ASHMEM_SHOW_FDINFO_OFF 0x1627bfcULL
#define CFI_COPY_SPLICE_READ_OFF 0x162a3a8ULL
#define CFI_CONFIGFS_READ_FILE_OFF 0x163477cULL
#define CFI_CONFIGFS_WRITE_BIN_FILE_OFF 0x1634a28ULL
#define CFI_CONFIGFS_READ_BIN_FILE_OFF 0x1634780ULL
#define CFI_NOOP_LLSEEK (KIMAGE_TEXT_BASE + CFI_NOOP_LLSEEK_OFF)
#define CFI_ASHMEM_LLSEEK (KIMAGE_TEXT_BASE + CFI_ASHMEM_LLSEEK_OFF)
#define CFI_ASHMEM_READ_ITER (KIMAGE_TEXT_BASE + CFI_ASHMEM_READ_ITER_OFF)
#define CFI_ASHMEM_IOCTL (KIMAGE_TEXT_BASE + CFI_ASHMEM_IOCTL_OFF)
#define CFI_COMPAT_ASHMEM_IOCTL (KIMAGE_TEXT_BASE + CFI_COMPAT_ASHMEM_IOCTL_OFF)
#define CFI_ASHMEM_MMAP (KIMAGE_TEXT_BASE + CFI_ASHMEM_MMAP_OFF)
#define CFI_ASHMEM_OPEN (KIMAGE_TEXT_BASE + CFI_ASHMEM_OPEN_OFF)
#define CFI_ASHMEM_RELEASE (KIMAGE_TEXT_BASE + CFI_ASHMEM_RELEASE_OFF)
#define CFI_ASHMEM_SHOW_FDINFO (KIMAGE_TEXT_BASE + CFI_ASHMEM_SHOW_FDINFO_OFF)
#define CFI_COPY_SPLICE_READ (KIMAGE_TEXT_BASE + CFI_COPY_SPLICE_READ_OFF)
#define CFI_CONFIGFS_READ_FILE (KIMAGE_TEXT_BASE + CFI_CONFIGFS_READ_FILE_OFF)
#define CFI_CONFIGFS_WRITE_BIN_FILE (KIMAGE_TEXT_BASE + CFI_CONFIGFS_WRITE_BIN_FILE_OFF)
#define CFI_CONFIGFS_READ_BIN_FILE (KIMAGE_TEXT_BASE + CFI_CONFIGFS_READ_BIN_FILE_OFF)

#endif
