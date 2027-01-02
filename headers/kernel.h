#ifndef KERNEL_H
#define KERNEL_H

#define EFAULT  (-14)

/* The user-window memory layout (load base, stack, brk cap, graphics
 * back-buffers, framebuffer, kernel heap) is defined ONCE in the ABI header
 * shared with ring-3 programs. The kernel derives its own constants from it,
 * so growing the window or moving a back-buffer cannot leave the two sides
 * disagreeing -- that mismatch is what made the lua/MicroPython in-OS tests
 * and DOOM's window go dark when the layout moved. Do not hardcode a layout
 * address in the kernel or in a ring-3 program; put it in minios_abi.h. */
#include "minios_abi.h"
#include "ldso.h"
#include "vma.h"
#include "spinlock.h"
#include "pipe.h"

/* ========== Port I/O helpers ========== */
#define ALIGN_UP(x, a) (((x) + (a) - 1) & ~((a) - 1))
#include "arch/port_io.h"
#include "arch/platform.h"

/* ========== VGA text mode ========== */
#define VGA_BASE    ARCH_TEXT_BASE
#define VGA_COLS    80
#define VGA_ROWS    25

void vga_clear(void);
void vga_putc(char c);
void vga_puts(const char *s);
void vga_scroll(void);
void vga_set_cursor(int x, int y);
void vga_newline(void);
void vga_cursor_enable(int on);

/* Console output lock (kernel/console.c): serializes SMP console output
 * across CPUs. Held across the whole vga_putc body; try-or-race so an ISR
 * dump prints rather than deadlocks on a lock held by interrupted context. */
extern spinlock_t console_lock;

/** Docstring: One whole message on the console. console_lock keeps single
 * bytes intact; a turn keeps a kprintf or a program's write together when
 * several CPUs or a program and the kernel print at once. Interrupts stay off
 * for its duration, so turns are short. The wait is bounded: a fault raised
 * while this CPU holds the turn must still be able to print its report. */
typedef struct {
    irqflags_t flags;
    int held;
} console_turn_t;
/* Paint terminal text still waiting to be shown; now 1 ignores the pace. */
void console_flush(int now);
void console_turn_begin(console_turn_t *turn);
void console_turn_end(const console_turn_t *turn);

/* VGA state getters (kernel/console.c, for scrollback renderer) */
int  vga_get_x(void);
int  vga_get_y(void);
void vga_set_xy(int x, int y);
char vga_get_color(void);

/* MINFO sleep support (kernel/syscalls.c): timed park for ring-3
 * monitors. sched_init passes the tick-registration result; without a
 * registered waker sel 6 fails closed instead of hanging. */
void minfo_sleep_init(int tick_ok);
void minfo_tick_wake(void *ctx);

/* ========== Scrollback ring (kernel/scrollback.c) ========== */
void sb_init(void);
void sb_capture_row0(void);
void sb_reset(void);
int  sb_get_count(void);
int  sb_get_head(void);
char sb_get_char(int row, int col);

/* ========== Serial console (COM1) ========== */
void serial_init(void);
void serial_putc(char c);
void serial_puts(const char *s);
void sc_record_dump(int pid);
unsigned long serial_e_count(void);          /* E-flood tracer (serial.c) */
extern unsigned long ser_e_ra, ser_e_cpu;    /* first 'E' writer's RA/CPU */
int  serial_available(void);
void serial_irq_enable(void);
int  serial_getc(void);

/* ========== Keyboard (PS/2) ========== */
#define KEY_BACKSPACE 0x0E
#define KEY_ENTER     0x1C
#define KEY_LSHIFT    0x2A
#define KEY_RSHIFT    0x36
#define KEY_CAPS      0x3A
#define KEY_E0        0xE0
#define KEY_UP        0x48
#define KEY_DOWN      0x50
#define KEY_PGUP      0x49
#define KEY_PGDN      0x51
#define KEY_ESC       0x1B
#define KEY_CSI       '['
#define KEY_ARR_UP    'A'
#define KEY_ARR_DOWN  'B'
#define KEY_ARR_RIGHT 'C'
#define KEY_ARR_LEFT  'D'
#define KEY_HOME_SEQ  'H'
#define KEY_END_SEQ   'F'
#define KEY_PGUP_SEQ  '5'
#define KEY_PGDN_SEQ  '6'
#define KEY_LEFT      0x4B
#define KEY_RIGHT     0x4D
#define KEY_LCTRL     0x1D
#define KEY_RCTRL     0x1D
#define KEY_F5        0x3F
#define KEY_F11       0x57
#define KEY_TILDE     '~'
#define KEY_LALT      0x38
#define KEY_RALT      0x38
#define KEY_HOME      0x47
#define KEY_END       0x4F
#define KEY_TAB       0x0F
#define KEY_SUPER_L   0x5B
#define KEY_SUPER_R   0x5C

int  kbd_read(void);
int  kbd_available(void);
void kbd_reset_for_shell(void);

/* ========== VGA cursor ========== */
void vga_cursor_enable(int on);

/* ========== User window and memory allocator ==========
 * All values derive from progs/minios_abi.h (single source of truth for the
 * kernel-ABI memory layout). USER_WIN_LO/HI are the asm-safe (no UL suffix)
 * mirrors the syscall return discriminator string-literal needs; static
 * asserts in kernel.c prove they cannot drift from the ABI header. */
#define USER_LOAD_BASE   MINIOS_USER_LOAD_BASE
#define USER_LOAD_END    MINIOS_USER_LOAD_END
#define USER_STACK_SIZE  MINIOS_USER_STACK_SIZE
#define USER_STACK_TOP   MINIOS_USER_STACK_TOP
#define USER_STACK_BASE  MINIOS_USER_STACK_BASE
#define USER_BRK_END     MINIOS_USER_BRK_END

/* Shared-library region (T8 ld.so): mirrors of the ABI header, the same
 * drift-proof pattern as the user-window defines above. */
#define LDSO_REGION_BASE MINIOS_LDSO_BASE
#define LDSO_REGION_SIZE MINIOS_LDSO_SIZE
#define LDSO_REGION_END  MINIOS_LDSO_END

/* Syscall kernel stack: a dedicated region below the kernel image, exchanged
 * on syscall entry so the kernel never runs on a user stack. The 32 KB region
 * [0x80000, 0x88000) also holds the per-SPAWN-child stack carved by k_exec_user. */
#define SYS_KSTK_TOP    0x00088000UL
#define SYS_KSTK_BASE   (SYS_KSTK_TOP - 0x8000)

#define HEAP_BASE  ARCH_HEAP_BASE
#define HEAP_SIZE  MINIOS_HEAP_SIZE

/* Kernel-owned virtual window for PCI MMIO BARs, and the largest BAR the
 * window can hold. The BAR's physical address is firmware's choice; this is
 * where the kernel maps it. */
#define DEV_MMIO_VBASE  MINIOS_DEV_MMIO_VBASE
#define PCI_MMIO_SIZE  MINIOS_PCI_MMIO_SIZE

void *kmalloc(unsigned long size);
#ifdef KHEAP_GUARD
void kheap_guard_scan(long call);
#else
#define kheap_guard_scan(call) ((void)0)
#endif
extern long kmalloc_fail_after;
void  kfree(void *ptr);
void *kcalloc(unsigned long nmemb, unsigned long size);
void *krealloc(void *ptr, unsigned long size);
void  kallocator_init(void);
void *kmalloc_aligned(unsigned long size, unsigned long align);
#define KMALLOC_PAGE 0x1000UL
void *kmalloc_page(void);
void  kfree_aligned(void *ptr);

/* dlmalloc backend (third_party/dlmalloc): an mspace rooted over the fixed
 * kernel heap. The kernel's allocator delegates to these. */
void  dlmalloc_init(unsigned long size);
/* Bytes of kernel heap actually in use as the dlmalloc space: HEAP_SIZE
 * clamped to the RAM installed above HEAP_BASE. */
extern unsigned long kheap_size;
void *dlmalloc_malloc(unsigned long size);
void *dlmalloc_memalign(unsigned long align, unsigned long size);
void  dlmalloc_free(void *ptr);
void *dlmalloc_calloc(unsigned long nmemb, unsigned long size);
void *dlmalloc_realloc(void *ptr, unsigned long size);
/** Docstring: Heap usage snapshot for the mem builtin. */
void dlmalloc_usage(unsigned long *used, unsigned long *free_b, unsigned long *arena);

/* =========================================================================
 * Ramdisk file system
 * =========================================================================
 * Flat namespace: files are identified by name (including path separators).
 * The ramdisk is a contiguous region in memory with a header, entry table,
 * and data area.  File names are at most RAMDISK_FNAME_LEN - 1 characters.
 *
 * Boot image: tools/mkramdisk.py writes each payload deflate compressed
 * (zlib stream) when that is smaller, with a raw flag otherwise; the
 * entry carries raw_size, stored_size, data_offset and flags.
 * ramdisk_setup_from decompresses every entry once at boot into the
 * working rd_data area, so open/read/write/resize below always see
 * plain bytes and the runtime pays nothing per access: only the
 * embedded image shrinks. A payload that fails to inflate aborts the
 * whole setup (count 0) instead of publishing a torn file.
 *
 * Contract (RDFile):
 *   name:   NUL-terminated file name, at most RAMDISK_FNAME_LEN - 1 chars.
 *   size:   file size in bytes.  0 for empty files.
 *   offset: byte offset into the ramdisk data area.  Validated at load time
 *           to lie within [RD_DATA_START, RD_DATA_START + RD_DATA_MAX).
 *
 * Invariants:
 *   1. ramdisk_open returns a valid RDFile on success, NULL on failure.
 *   2. ramdisk_read/write validate offset + len against size before access.
 *   3. ramdisk_create allocates from the data area; returns NULL if full.
 *   4. ramdisk_delete marks the entry as free; the name is zeroed.
 *   5. ramdisk_setup_from validates the entire image before publishing.
 *   6. RAMDISK_MAX_FILES (128) limits concurrent entries.
 *   7. RAMDISK_FNAME_LEN (below) limits name length; truncation is a bug.
 * ========================================================================= */
#define RAMDISK_MAX_FILES 128
/* Longest kernel-side path buffer (resolve, open, spawn, cwd). 96 covers
 * the real Python layouts with the current prefix: the deepest module pip
 * imports lives at
 * /usr/local/lib/python3.12/site-packages/pip/_vendor/urllib3/contrib/
 * securetransport.py (82) and a wheel's dist-info RECORD lands at 65; the
 * old 64 made every such open fail ENAMETOOLONG (docs/spec/python.md).
 * Kept at 96, not 256, so stack frames stay inside the 2 KB gate. The
 * ramdisk on-disk name slot (tools/mkramdisk.py) derives its width from
 * this define, so the packer and RDFile can never drift. */
#define RAMDISK_FNAME_LEN 96

typedef struct {
    char     name[RAMDISK_FNAME_LEN];
    unsigned size;
    unsigned offset;
} RDFile;

void     ramdisk_init(void);
RDFile  *ramdisk_open(const char *name);
int      ramdisk_read(RDFile *f, void *buf, unsigned offset, unsigned len);
int      ramdisk_write(RDFile *f, const void *buf, unsigned offset, unsigned len);
RDFile  *ramdisk_create(const char *name, unsigned size);
int      ramdisk_resize(RDFile *f, unsigned newsize);
int      ramdisk_delete(RDFile *f);
/** Docstring: In-place rename of one ramdisk entry. Both names fit
 * RAMDISK_FNAME_LEN (fs_resolve guarantees it); missing src or an
 * existing dst refuses, never overwrites. Returns 0 on success. */
int      ramdisk_rename(const char *oldname, const char *newname);
int      ramdisk_list(RDFile **out, int max);
void     ramdisk_setup_from(void *data, unsigned size);
int      ramdisk_count(void);
const char *ramdisk_file_name(int idx);
/** Docstring: Ramdisk usage snapshot for the mem builtin. */
void ramdisk_usage(unsigned *used, unsigned *cap, unsigned *max);

#define RD_DATA_MAX (48UL * 1024 * 1024)

/* Path resolution choke point shared by the shell builtins and the zip
 * builtins. fs_resolve resolves a path against the cwd into `out`
 * (cap >= RAMDISK_FNAME_LEN); a name that does not fit is rejected like a
 * missing file, never truncated. */
int fs_resolve(const char *path, char *out, unsigned cap);
int fs_dir_exists(const char *dir);
int fs_is_dir(const char *resolved);

/* ET_REL trust root (single source of truth for the ring-0 trust gate).
 * Relocatables execute as kernel extensions, so only this ramdisk prefix
 * owns them. shell.c, syscalls.c (SPAWN) and docs/ABI.md all reference
 * this macro; fs_resolve() normalises "..", "." and duplicate slashes
 * before the gate ever sees a path, so "objects/../../x" collapses and
 * cannot escape. MiniFS carries no symlinks (readlink returns -EINVAL),
 * so there is no alias the prefix check can miss. */
#define ETREL_TRUSTED_DIR "objects/"
#define ETREL_TRUSTED_LEN 8

/* =========================================================================
 * VFS (Virtual File System) abstraction
 * =========================================================================
 * Registration-based filesystem dispatch.  Drivers register a prefix and a
 * set of operations; vfs_open matches the path prefix and dispatches to the
 * matching driver.
 *
 * Contract (vfs_ops_t):
 *   open:   path is non-NULL, NUL-terminated, within the user window.
 *           mode: 0=read, 1=write (truncate), 2=append.
 *           On success, *handle is set to driver-private state.
 *           On failure, returns negative errno; *handle is undefined.
 *   read:   handle is the value returned by open.  pos is the file offset,
 *           len is the byte count.  Returns bytes read (0 = EOF).
 *           Must not read past the file's actual size.
 *   write:  handle is the value returned by open.  pos is the file offset,
 *           len is the byte count.  Returns bytes written.
 *           For mode=1 (truncate), pos=0 on first write.
 *           For mode=2 (append), pos is ignored (appended at end).
 *   close:  handle is the value returned by open.  Releases all resources.
 *           Always called exactly once per open, even on error paths.
 *   fstat:  handle is the value returned by open.
 *           *size_out receives the file size in bytes.
 *           Returns 0 on success, negative errno on failure.
 *   truncate: handle is the value returned by open.  size is the new size.
 *             Files may grow (zero-filled) or shrink.
 *             Returns 0 on success, negative errno on failure.
 *   readdir: path is the driver-relative directory ("" or "/" is root).
 *            Fills up to cap entries, returns the count (>= 0) or a
 *            negative errno. A NULL verb means the driver lists nothing.
 *            VFS_NAME_MAX covers the longest leaf on every driver
 *            (ext4, 255), so a listing never truncates a name.
 *
 * Contract (vfs_file_t):
 *   ops:    non-NULL after vfs_open succeeds.  NULL before open or after
 *           close.  Never modified after open.
 *   handle: driver-private state, valid between open and close.
 *   pos:    current file position.  Updated by read/write.  Never exceeds
 *           the file's size after a read.
 *   mode:   0=read, 1=write, 2=append.  Set by open, immutable after.
 *   is_console: 1 for stdin/stdout/stderr (console I/O path).
 *   mount_idx: vfs_mounts slot holding this handle's driver, -1 after
 *           close. Lets close drop the mount's open refcount, so an
 *           unmount with live handles refuses with -EBUSY (-16)
 *           instead of stranding them on a dead ops table.
 *
 * Invariants:
 *   1. vfs_open returns a vfs_file_t with ops != NULL on success.
 *   2. Every successful open must be paired with exactly one close.
 *   3. read/write on a closed handle is undefined (debug builds assert).
 *   4. VFS_MAX_MOUNTS (8) limits concurrent registrations.
 *   5. Prefix matching is longest-prefix-first.
 *   6. The root mount ("", ramdisk) is pinned: unregister refuses it,
 *      so the system always has a filesystem.
 * ========================================================================= */
/** Docstring: one directory entry behind the readdir verb. Defined
 * before vfs_ops_t so the verb names the type directly. */
#define VFS_NAME_MAX 255
typedef struct vfs_dirent {
    char name[VFS_NAME_MAX + 1];
    int isdir;
} vfs_dirent_t;

typedef struct vfs_ops {
    int      (*open)(const char *path, int mode, void **handle);
    int      (*read)(void *handle, void *buf, unsigned long pos, unsigned long len);
    int      (*write)(void *handle, const void *buf, unsigned long pos, unsigned long len);
    int      (*close)(void *handle);
    int      (*fstat)(void *handle, unsigned long *size_out);
    int      (*truncate)(void *handle, unsigned long size);
    int      (*readdir)(const char *path, vfs_dirent_t *ents, int cap);
    int      (*owner)(void *handle, unsigned *uid, unsigned *gid);
} vfs_ops_t;

typedef struct vfs_file {
    const vfs_ops_t *ops;
    void            *handle;
    unsigned         pos;
    int              mode;       /* 0=read, 1=write, 2=append */
    int              is_console;
    int              mount_idx;  /* vfs_mounts slot, -1 when closed */
} vfs_file_t;

/* Facade aliases (thesis correction 2B, 4.4BSD/Linux vnode model): vfs_ops_t
 * IS the file_operations table, and vnode is the object it operates on. New
 * code uses these names; vfs_ops_t/vfs_file_t remain as compat aliases.
 * Open/Closed Principle: adding a filesystem means registering a new ops
 * table, never editing a dispatch cascade. No caller branches on which
 * filesystem backs a handle; vfs_read/write/close/fstat dispatch purely
 * through ops. */
typedef vfs_ops_t file_operations;
typedef vfs_file_t vnode_t;

int  vfs_register(const char *prefix, const vfs_ops_t *ops, const char *driver);
int  vfs_unregister(const char *prefix);
#define VFS_MAX_MOUNTS 8
#define VFS_PREFIX_LEN 32
#define VFS_DRIVER_LEN 16
int  vfs_list(char prefixes[][VFS_PREFIX_LEN], char drivers[][VFS_DRIVER_LEN],
        int refs[], int cap);
int  vfs_mount_driver(const char *prefix, const char *driver);
int  vfs_open(const char *path, int mode, vfs_file_t *f);
int  vfs_read(vfs_file_t *f, void *buf, unsigned long len);
int  vfs_write(vfs_file_t *f, const void *buf, unsigned long len);
int  vfs_close(vfs_file_t *f);
int  vfs_fstat(vfs_file_t *f, unsigned long *size_out);
int  vfs_owner(vfs_file_t *f, unsigned *uid, unsigned *gid);
int  vfs_readdir(const char *path, vfs_dirent_t *ents, int cap);
void vfs_init(void);
void vfs_register_builtins(void);
int  minifs_mkdir_p(const char *resolved);
extern char fs_cwd[];

/* =========================================================================
 * Simple FILE interface (for libc compat)
 * =========================================================================
 * Contract:
 *   KFILE wraps either a ramdisk file, a MiniFS file, or a VFS-backed file.
 *   Exactly one of {rf, vfs, minifs_ino} is active per open file.
 *
 *   rf:          non-NULL when backed by ramdisk.  NULL otherwise.
 *   pos:         current file position.  Updated by read/write/seek.
 *   wbuf/wsize:  write buffer for created files.  Flushed on close.
 *                NULL when reading or when backed by MiniFS/VFS.
 *   mode:        0=read, 1=write (truncate), 2=append.
 *   is_console:  1 for stdin/stdout/stderr.  Routed to console I/O.
 *   minifs_ino:  >= 0 when backed by MiniFS.  -1 when ramdisk or VFS.
 *   minifs_size: cached file size for MiniFS files.
 *   vfs:         non-NULL when backed by VFS driver.  When non-NULL,
 *                dispatch goes through vfs->ops instead of ramdisk/MiniFS.
 *
 * Invariants:
 *   1. kfopen returns a valid KFILE on success, NULL on failure.
 *   2. Every successful kfopen must be paired with exactly one kfclose.
 *   3. After kfclose, the KFILE is invalid and must not be reused.
 *   4. wbuf is allocated on write-mode open, freed on kfclose.
 *   5. For VFS-backed files, pos tracks the logical offset, not the
 *      driver's internal position (driver maintains its own state).
 *   6. ref counts table membership plus live users: kfopen sets 1,
 *      kfd_get adds one per snapshot, kfd_put drops one and frees
 *      through kfclose at zero. Direct kernel users (never in the
 *      table) keep the plain open/close pairing; only the syscall
 *      layer uses get/put, so a close racing a read can never free
 *      under it. The table itself mutates only under fd_lock.
 * ========================================================================= */
#define EOF (-1)

struct epoll_state;

typedef struct kfile {
    RDFile  *rf;
    unsigned pos;
    char    *wbuf;    /* write buffer for created files */
    unsigned wsize;
    unsigned wbase;   /* file offset of wbuf[0] */
    unsigned wcap;
    int      mode;       /* 0=read, 1=write (truncate), 2=append */
    int      is_console; /* 1 = stdin/stdout/stderr, routed to the console */
    int      minifs_ino; /* >=0 when backed by minifs, -1 = ramdisk */
    unsigned minifs_size;
    struct vfs_file *vfs; /* VFS backend (when non-NULL, dispatch via ops) */
    int      ref;         /* table + snapshot references, see invariant 6 */
    int      is_pipe;     /* 1 = pipe end, dispatch via pipe_ring below */
    int      pipe_write;  /* 1 = write end, 0 = read end */
    pipe_ring_t *pring;   /* shared ring, refcounted, see pipe.h */
    int      *pring_ref;  /* shared refcount, freed with the ring */
    int      nonblock;    /* Linux O_NONBLOCK on this open description */
    int      is_eventfd;  /* 1 = eventfd counter, see kevent_* */
    int      efd_semaphore; /* EFD_SEMAPHORE: reads take 1, not all */
    unsigned long long efd_count;
    int      is_dir;      /* 1 = directory handle read by getdents64(217) */
    unsigned dir_off;     /* next entry index in the directory listing */
    char     dir_path[RAMDISK_FNAME_LEN]; /* resolved dir path, trailing '/' */
    int      is_pty;      /* 1 = end of a pty pair (kernel/pty.c) */
    int      pty_idx;     /* pair index when is_pty */
    int      pty_master;  /* 1 = master end, 0 = slave (tty) end */
    char    *text;        /* read-only snapshot (fs/procfs.c), owned */
    unsigned text_len;
    int      is_epoll;    /* 1 = epoll instance descriptor */
    struct epoll_state *epoll;
    int      is_pidfd;    /* 1 = pidfd descriptor */
    int      pidfd_pid;
    int      pidfd_nonblock;
} KFILE;

KFILE *kfopen(const char *path, const char *mode);
/* Directory handle for getdents64: kfopen refuses directories (EISDIR),
 * so open(2) on a directory takes this path instead. resolved must be a
 * directory path; trailing '/' is added by the helper. */
KFILE *kfopen_dir(const char *resolved);
/** Docstring: Fill out with Linux linux_dirent64 records from a directory
 * handle, resuming where the last call stopped. Returns the bytes used, 0 at
 * the end. The caller has validated out. */
long  kfile_getdents64(KFILE *f, char *out, unsigned long cap);
int  kfile_load_persistent(const char *path, char *buf, unsigned cap);
int  kfile_save_persistent(const char *path, const char *tmp, const char *buf, unsigned len);
int    kfclose(KFILE *f);
/* POSIX codes reported through kerrno ("errno" for ET_REL toolchain
 * programs, which name it extern like stdout; glibc ELFs keep their
 * own %fs errno and never touch this cell). Set-on-failure-only:
 * success leaves the previous value, exactly like libc. One global
 * cell is correct today (single shared ET_REL window, no miniGCC
 * threads); per-thread moves with miniGCC threads, never before.
 * Guarded: host test TUs include system headers beside kernel.h. */
#ifndef ENOENT
#define EPERM 1
#define ENOENT 2
#define ESRCH 3
#define EIO 5
#define EBADF 9
#define ENOMEM 12
#define EACCES 13
#define EEXIST 17
#define EBUSY 16
#define ENOTDIR 20
#define EISDIR 21
#define EINVAL 22
#define EFBIG 27
#define ENOSPC 28
#define EAGAIN 11
#define ENODEV 19
#define EMFILE 24
#define ENOTTY 25
#define ESPIPE 29
#define EPIPE 32
#define ENAMETOOLONG 36
#endif
extern int kerrno;
/* Rename one file within its filesystem; see fs/kfile.c for the contract:
 * 0 ok, -2 missing src, -21 directory, -17 existing dst, -18 cross-fs. */
int    fs_rename(const char *oldr, const char *newr);
int    kfgetc(KFILE *f);
char  *kfgets(char *buf, int size, KFILE *f);
int    kfungetc(int c, KFILE *f);
unsigned long kfread(void *ptr, unsigned long size, unsigned long nmemb, KFILE *f);
unsigned long kfwrite(const void *ptr, unsigned long size, unsigned long nmemb, KFILE *f);
int    kfseek(KFILE *f, long offset, int whence);
long   kftell(KFILE *f);
int    kfputs(const char *s, KFILE *f);
int    kfputc(int c, KFILE *f);
int    kfflush(KFILE *f);
void   krewind(KFILE *f);

extern KFILE *kstdin;
extern KFILE *kstdout;
extern KFILE *kstderr;
KFILE *kfile_stdin(void);
KFILE *kfile_stdout(void);
KFILE *kfile_stderr(void);

/* ========== String functions ========== */
unsigned long kstrlen(const char *s);
char *kstrcpy(char *dst, const char *src);
char *kstrncpy(char *dst, const char *src, unsigned long n);
char *kstrncat(char *dst, const char *src, unsigned long n);
int   kstrcmp(const char *a, const char *b);
int   kstrncmp(const char *a, const char *b, unsigned long n);
char *kstrchr(const char *s, int c);
char *kstrstr(const char *hay, const char *ndl);
void *kmemcpy(void *dst, const void *src, unsigned long n);
void *kmemset(void *dst, int c, unsigned long n);
int   kmemcmp(const void *a, const void *b, unsigned long n);
void *kmemmove(void *dst, const void *src, unsigned long n);
long   katol(const char *s);

/* ========== printf ========== */
int kprintf(const char *fmt, ...);
int kfprintf(KFILE *f, const char *fmt, ...);
int ksprintf(char *buf, const char *fmt, ...);
int ksnprintf(char *buf, unsigned long size, const char *fmt, ...);

/* ========== Structured logging (kernel/klog.c) ========== */
typedef enum {
    LOG_EMERG = 0, LOG_ALERT, LOG_CRIT, LOG_ERR,
    LOG_WARNING, LOG_NOTICE, LOG_INFO, LOG_DEBUG
} log_level_t;

typedef enum {
    LOG_SUBSYS_MM = 0, LOG_SUBSYS_SCHED, LOG_SUBSYS_VFS,
    LOG_SUBSYS_NET, LOG_SUBSYS_DRIVER, LOG_SUBSYS_SYSCALL,
    LOG_SUBSYS_SHELL, LOG_SUBSYS_BOOT, LOG_SUBSYS_GENERAL,
    LOG_SUBSYS_COUNT
} log_subsystem_t;

void klog(log_level_t level, log_subsystem_t subsys,
          const char *fmt, ...);
void klog_hexdump(log_level_t level, log_subsystem_t subsys,
                  const void *data, unsigned long len, const char *label);
void klog_set_level(log_level_t level);
void klog_set_subsys_level(log_subsystem_t subsys, log_level_t level);
void klog_disable(void);
void klog_enable(void);

/* ========== Shell ========== */
void shell_init(void);
void shell_run(void);
int  console_getc(void);
long console_tty_read(char *buf, unsigned cnt);
int  console_peek(void);
int  console_input_pending(void);
int  redirect_suspend(void);
void redirect_resume(int was);
int  redirect_begin(void);
int  redirect_commit(const char *path, int append_mode);
char *redirect_take(unsigned long *len_out);
unsigned long redirect_pending(void);
unsigned long redirect_take_into(char *dst, unsigned long cap,
        unsigned long *len_out);
void redirect_discard(void);
int  redirect_active(void);
int console_stdin_push(const char *data, unsigned long len);
void console_stdin_clear(void);
int console_stdin_active(void);

/* ========== Panic screen (kernel/panic.c) ========== */
void panic_screen(unsigned long vector, unsigned long err,
        unsigned long rip, unsigned long rsp, unsigned long rbp, int halt);

/* ========== Shared clipboard (kernel/clip.c) ========== */
int clip_set(const char *data, unsigned long len);
int clip_get(char *out, unsigned long cap);
void clip_clear(void);
int clip_len_get(void);
int  shell_take_redirect(int *argc, char **argv, char **path, int *append_mode);
int  shell_run_any(const char *name, int argc, char **argv);
int  shell_read_elf_bytes(const char *name, unsigned char **out, unsigned *out_size);
void shell_exec_builtin(int argc, char **argv);
void shell_report_exit(int code);
void shell_report_crash(const char *name);
void shell_report(const char *what, const char *detail);

/* ========== Symbol table and program registry ========== */
typedef int (*prog_entry_t)(int argc, char **argv);

#define KSYM_MAX 256
#define KPROG_MAX 64

typedef struct {
    const char *name;
    void       *addr;
} KSym;

typedef struct {
    char         name[31];
    prog_entry_t entry;
    void        *proc_entry;
    int          is_proc;
} KProg;

extern KSym  ksym_table[];
extern int   ksym_count;
extern KProg kprog_table[];
extern int   kprog_count;

KProg *kprog_slot(const char *name);
KProg *kprog_lookup(const char *name);
void  *ksym_resolve(const char *name);
int  k_spawn(const char *name, int argc, char **argv);
void k_register_program(const char *name, prog_entry_t entry);
void k_register_process(const char *name, void *proc_entry);
void k_register_symbol(const char *name, void *addr);

/* Libc name table for ET_REL programs (kernel/console.c). Called once
 * from kmain; the table itself lives in kernel/symtab.c. */
void register_libc_symbols(void);

/* ========== Process execution (Linux ELF binaries) ========== */
int  k_exec_user(void *entry, int argc, char **argv);
int  k_run_rel(prog_entry_t entry, int argc, char **argv);
void kexit(int code);
/* ET_REL stack switch (arch/x86/ctx_sw.S): runs entry(argc, argv) on
 * the 64 KB stack ending at stack_top. See the asm contract there. */
int  k_run_on_stack(void *stack_top, prog_entry_t entry, int argc,
                    char **argv);

/* ========== Execution infrastructure (kernel/exec.c) ========== */
typedef struct { unsigned long v[8]; } kjmpbuf;
int  ksetjmp(void *buf) __attribute__((returns_twice));
void klongjmp(void *buf, int val) __attribute__((noreturn));
extern kjmpbuf exec_return;
extern int     exec_exit_code;
unsigned long *setup_user_stack(char *sbase, unsigned long ssize,
                                int argc, char **argv);
void vga_mode_set(int on);
int  vga_mode_is_active(void);
void vga_gfx_ran_set(int on);

/* ========== Desktop shortcut launch ========== */
void desktop_launch(const char *cmd);
void shell_queue_launch(const char *cmd);

/* ========== Multi-window manager (vga_fb.c) ========== */
void vga_fb_focus_next(void);
int  vga_fb_focus_id(int id);
int  vga_fb_focus_get(void);
int  vga_fb_nterms_get(void);
int  vga_fb_term_split(void);
int  vga_fb_term_close_focused(void);
void vga_fb_tile_all(void);
void vga_fb_list_windows(void);
void vga_fb_park_line(const char *b, int p);
int  vga_fb_unpark_line(char *b, int *p);
void vga_fb_set_gfx_program(const char *name);
int  vga_fb_act_empty(void);
int  vga_fb_prompt_live(void);
void vga_fb_note_prompt(void);
void vga_fb_clear_prompt(void);
int  vga_fb_prompted(void);

/* Shell side of window focus: park/restore the half-typed input line so it
 * travels with its window. Implemented in shell.c, called from vga_fb.c. */
int  shell_readline_active(void);
void shell_focus_park(void);
void shell_focus_restore(void);
/** Docstring: Nonzero while the shell blocks in a foreground wait. */
extern volatile int shell_fg_active;

/* ========== User-pointer validation (kernel.c) ========== */
int user_range_ok(unsigned long p, unsigned long len);
int user_str_ok(unsigned long p, unsigned long maxlen);

/* ========== Page table helpers (kernel/mm/paging.c) ========== */
void  mm_setup_protections(void);
void *pt_page_alloc(void);
void  pt_page_free(void *ptr);
void  mm_user_pte_update(unsigned long vaddr, int exec, unsigned long cr3);
void  mm_user_set_exec(unsigned long start, unsigned long end, unsigned long cr3);

/* ========== Swap (kernel/mm/swap.c) ========== */
int   swap_out(unsigned long window_sz);
int   swap_in(void);

/* brk/mmap globals (loader.c) */
extern unsigned long g_brk;
extern unsigned long g_brk_limit;
extern unsigned long user_mmap_cur;

/* ========== ELF loader (loader.c) ========== */

/* Minimal ELF64 definitions (used by shell_load, shell_run_elf_buf, SPAWN) */
#define EI_NIDENT 16
typedef unsigned long long Elf64_Addr;
typedef unsigned long long Elf64_Off;
typedef unsigned int       Elf64_Word;
typedef unsigned short     Elf64_Half;
typedef unsigned long long Elf64_Xword;
typedef long long          Elf64_Sxword;

typedef struct {
    unsigned char e_ident[EI_NIDENT];
    Elf64_Half    e_type;
    Elf64_Half    e_machine;
    Elf64_Word    e_version;
    Elf64_Addr    e_entry;
    Elf64_Off     e_phoff;
    Elf64_Off     e_shoff;
    Elf64_Word    e_flags;
    Elf64_Half    e_ehsize;
    Elf64_Half    e_phentsize;
    Elf64_Half    e_phnum;
    Elf64_Half    e_shentsize;
    Elf64_Half    e_shnum;
    Elf64_Half    e_shstrndx;
} Elf64_Ehdr;

#define ET_REL      1
#define ET_EXEC     2
#define ET_DYN      3

/* Heap/mmap ceiling: the shared-library region starts here with the
 * graphics tail above it, so brk growth and the mmap cursor can reach
 * neither. Replaces bare USER_BRK_END wherever a fresh user view is
 * seeded; the DOOM_BACKBUF_ADDR clamp stays alongside as the graphics
 * pin, a no-op today and a guard if the region ever moves. */
#define USER_HEAP_CEIL LDSO_REGION_BASE

void *elf_load(void *data, unsigned size, void **base_out);       /* ET_REL relocatable .o */
void *load_exec_elf(void *data, unsigned size);  /* ET_EXEC / ET_DYN */
int elf_wants_process(const void *data, unsigned size);  /* process note */
unsigned long exec_initial_brk(unsigned long end);
unsigned long elf_static_end(const void *data);
void *load_exec_elf_into(void *data, unsigned size, unsigned long cr3,
                         unsigned long *brk_out, unsigned long *base_out);

/* Minimal dynamic linker (T8 ld.so, kernel/loader.c). bind_into maps the
 * DT_NEEDED libraries of an already-copied image into the target window
 * (live legacy view when vma is 0 and cr3 is the current one, isolated
 * window otherwise) and resolves its GLOB_DAT slots; the pseudo_* hooks
 * serve registry file bytes to the page-fault path under ldso pseudo
 * inodes, so text stays shared through the pcache. */
int ldso_bind_into(void *data, unsigned size, unsigned long base,
                   unsigned long cr3, vma_ctx_t *vma);
int ldso_pseudo_stat(int ino, unsigned long *size_out);
int ldso_pseudo_read(int ino, void *dst, unsigned long off, unsigned len);
unsigned long pt_clone_user_empty(void);
int mm_user_ensure_page(unsigned long cr3, unsigned long va);
int mm_user_map_page(unsigned long cr3, unsigned long va,
    unsigned long phys, int write, int exec);
int mm_file_fault(unsigned long cr3, unsigned long va);
int mm_file_break(unsigned long cr3, unsigned long va);
unsigned long mm_file_page_phys(unsigned long cr3, unsigned long va);
void mm_file_range_release(unsigned long cr3, unsigned long base,
    unsigned long len, int ino, unsigned long off, int unmap);

/* Anonymous demand paging (docs/spec/kernel.md): a reserved page is a
 * non-present PTE carrying PTE_DEMAND and the protection the mapping asked
 * for, in bits the MMU ignores while the present bit is clear (bits 0 and
 * 1 stay clear, so every "present" test keeps reading it as absent). The
 * first touch, from ring 3 or a kernel copy into a user buffer, maps a
 * zeroed page with that protection; PROT_NONE never maps. */
#define PTE_DEMAND        0x200UL
#define PTE_DEMAND_READ   0x100UL
#define PTE_DEMAND_WRITE  0x400UL
#define PTE_DEMAND_EXEC   0x800UL
#define LINUX_PROT_READ   1UL
#define LINUX_PROT_WRITE  2UL
#define LINUX_PROT_EXEC   4UL
unsigned long mm_demand_pte(unsigned long prot);
int mm_anon_reserve(unsigned long cr3, unsigned long base, unsigned long len,
    unsigned long prot);
int mm_anon_fault(unsigned long cr3, unsigned long va, int write);
int pt_page_owned(unsigned long phys);
void mm_anon_release(unsigned long cr3, unsigned long base, unsigned long len);
int cow_drop_ref(unsigned long phys);

/* Map a physical device region uncached into the kernel-owned virtual device
 * window at DEV_MMIO_VBASE and return that virtual address, so a PCI MMIO BAR
 * living in the host bridge's hole above all of RAM can be read as a register
 * file. The returned address is not the physical one. 0 means the request was
 * refused (see kernel/mm/paging.c for the fail-closed list). */
unsigned long kmm_map_device(unsigned long phys, unsigned long len);
int kmm_make_uncached(unsigned long phys, unsigned long len);
int mm_copy_user_page(unsigned long dst_cr3, unsigned long src_cr3,
                      unsigned long va);
/* Copy-on-write fork (kernel/mm/cow.c): share on fork, privatize on
 * first write. cow_fork_window builds the child window, cow_resolve
 * fixes one write fault (0 = resume), cow_release_window drops a
 * dying window's shares ahead of pt_free_user. */
unsigned long cow_fork_window(unsigned long parent_cr3);
int cow_resolve(unsigned long cr3, unsigned long va);
int user_page_present(unsigned long cr3, unsigned long va);
void cow_release_window(unsigned long cr3);
int cow_shared(void);
int cow_page_shared(unsigned long phys);

/* ========== Linux syscall interface ========== */
void syscall_init(void);

/* ========== Syscall table ========== */
void *ksym_resolve(const char *name);
long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6);
long syscall_trace_enabled(void);
void syscall_trace_set(int on);
long syscall_trace_verbose_enabled(void);
void syscall_trace_verbose_set(int on);
unsigned long syscall_trace_shown(void);
const char *syscall_name(long n);
#define KFD_MAX 64
/** Docstring: Per-process file-descriptor view.
 *
 * Each process owns one view (heap-allocated, shared on CLONE_FILES with
 * a refcount, deep-copied on fork/spawn/exec-parent with one KFILE ref
 * bump per live entry). f[fd] is the table; cloexec carries one
 * close-on-exec bit per fd; ref counts view owners (never the entries:
 * those keep their own KFILE ref). The shell and every pid without its
 * own view (pid 0, AP idle) use the static root view, which is never
 * freed. All membership mutates only under fd_lock. */
typedef struct kfd_view {
    KFILE   *f[KFD_MAX];
    unsigned long cloexec;
    int      ref;
} kfd_view_t;
/* Leaf lock for every view's membership plus KFILE refcounts (never
 * nested, never held across yields); heavy IO may delay a tick, which
 * beats torn metadata. Lock order: sched_lock -> fd_lock (views are
 * attached under sched_lock, mutated under fd_lock alone). */
extern spinlock_t fd_lock;
KFILE *kfd_get(int fd);
void kfd_put(KFILE *f);
/** Docstring: 1 when fd currently names exactly f in the caller's view. */
int kfd_same_file(int fd, KFILE *f);
long kfd_claim_file(KFILE *f, int cloexec);
int epoll_poll_revents(KFILE *f);
void epoll_release(struct epoll_state *st);
long sys_linux_ppoll(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_linux_epoll_create1(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_linux_epoll_ctl(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_linux_epoll_wait(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_linux_epoll_pwait(long a1, long a2, long a3, long a4, long a5, long a6);
KFILE *kfd_override(int fd, KFILE *f);
int kpipe_pair(KFILE **rend_out, KFILE **wend_out);
int kpipe_empty_wopen(KFILE *f);
int kpipe_is_write_end(KFILE *f);
/* Pipe snapshot for poll and the blocking syscall layer: bytes waiting,
 * free space, writer open, reader open. -1 on a non-pipe file. */
int kpipe_state(KFILE *f, unsigned *avail, unsigned *space, int *wopen, int *ropen);
/* poll(2) readiness bits of a non-socket descriptor (kernel/syscalls.c):
 * pipes, eventfds, files and the console; POLLNVAL for a closed fd. */
int kfd_poll_revents(int fd);
/** Docstring: kernel/kfd_io.c: Linux read, write and poll on an open
 * description. They wait unless it is O_NONBLOCK. */
long kfile_user_read(KFILE *f, char *buf, long cnt);
long kfile_user_write(KFILE *f, const char *buf, long cnt);
long kfile_pread(KFILE *f, char *buf, long cnt, unsigned long long off);
long kfile_pwrite(KFILE *f, const char *buf, long cnt, unsigned long long off);
long kfile_truncate(KFILE *f, unsigned long long size);
int kfile_revents(KFILE *f);
/* eventfd(2) descriptions (docs/spec/smp-sched.md): create with an initial
 * counter, read (0 or -EAGAIN when the counter is 0), write (0, -EAGAIN on
 * overflow past KEVENT_MAX, -EINVAL for the all-ones value), and the
 * readiness poll consults. */
#define KEVENT_MAX 0xfffffffffffffffeULL
KFILE *kevent_create(unsigned long long initval, int semaphore);
long kevent_read(KFILE *f, unsigned long long *out);
long kevent_write(KFILE *f, unsigned long long v);
int kevent_readable(KFILE *f);
int kevent_writable(KFILE *f);
/* Big filesystem lock, defined in fs/kfile.c: serializes whole kf*
 * bodies plus unlink and dir_list against each other. Leaf like
 * fd_lock (never nested, never held across yields); heavy IO may
 * delay a tick, which beats torn metadata. */
extern spinlock_t fs_lock;

/* ========== Kernel info ========== */
extern unsigned long kernel_end;
extern char ramdisk_start[];
extern char ramdisk_end[];
extern char ramdisk_size[];
/* The same bytes on the device-tree ports (arch/common/ramdisk.S), which run
 * where they are linked and so can subtract. */
extern char port_ramdisk[], port_ramdisk_end[];

/* ramdisk_size is an absolute linker symbol (kernel.ld computes it as
 * ramdisk_end - ramdisk_start, where the subtraction is legal). Its
 * ADDRESS is the size: declare char[], never size_t (that would read
 * memory at that address), read it by address only, and never recompute
 * it with pointer subtraction in C (undefined behaviour). The value is
 * a link-time difference, so it is invariant under the KASLR slide:
 * ramdisk_start and ramdisk_end move together inside the contiguous
 * image span. */
static inline unsigned long ramdisk_image_size(void) {
#if defined(__x86_64__)
    return (unsigned long)ramdisk_size;
#else
    return (unsigned long)port_ramdisk_end - (unsigned long)port_ramdisk;
#endif
}

/* ========== Kernel clock ========== */
unsigned long ktime_ms(void);
unsigned long ktime_us(void);
unsigned long wall_us_now(void);

/* ========== Boot-phase log (kernel.c, `bootlog` builtin) ========== */
void bootlog_mark(const char *name);
void bootlog_report(void);

/* ========== PC speaker ========== */
void     pcspk_init(void);
void     pcspk_tone(unsigned freq);
void     pcspk_off(void);
void     pcspk_set_volume(unsigned volume);
unsigned pcspk_get_volume(void);
void     pcspk_set_owner(int pid);
void     pcspk_release(int pid);

/* ========== RTC time-of-day ========== */
int rtc_read_tod(int *hour, int *min, int *sec);

/* ========== IDE driver ========== */
void ide_init(void);
int  ide_read_sectors(unsigned int lba, unsigned int count, void *buf);
int  ide_write_sectors(unsigned int lba, unsigned int count, const void *buf);
int  ide_read_sector(unsigned int lba, void *buf);
int  ide_write_sector(unsigned int lba, const void *buf);
unsigned int ide_total_sectors(void);
int  ide_present(void);

/* ========== Block device layer ========== */
void block_init(void);
int  block_read(unsigned int block_num, void *buf);
int  block_write(unsigned int block_num, const void *buf);
int  block_read_multi(unsigned int block_num, unsigned int count, void *buf);
int  block_write_multi(unsigned int block_num, unsigned int count, const void *buf);
unsigned int block_total(void);

/* ========== User-mode fault recovery ========== */
void k_user_fault_return(void);

#endif
