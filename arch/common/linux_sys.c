/** Docstring: Linux system calls of the device-tree ports. Process calls are in
 * clone.c.
 *
 * The numbers are the asm-generic table every 64-bit port newer than x86-64
 * uses. Files, terminal and sockets go to the same kernel layers as the x86
 * dispatcher (fs/kfile.c, kernel/tty.c, net/net.c). A call that is not listed
 * answers -ENOSYS: C libraries probe and fall back on it. Program pointers
 * pass SANITIZE_* or user_write_ok before use.
 */
#include "kernel.h"
#include "sched.h"
#include "sanitize.h"
#include "minifs.h"
#include "net.h"
#include "tty.h"
#include "ktime.h"
#include "select_map.h"
#include "proc_sec.h"
#include "pledge.h"
#include "vga_fb.h"
#include "syscalls_desktop.h"
#include "arch/common/user.h"
#include "arch/common/task.h"

#define E_NOENT (-2)
#define E_SRCH (-3)
#define E_CHILD (-10)
#define E_BADF (-9)
#define E_AGAIN (-11)
#define E_NOMEM (-12)
#define E_ACCES (-13)
#define E_NOTDIR (-20)
#define E_ISDIR (-21)
#define E_INVAL (-22)
#define E_MFILE (-24)
#define E_NOTTY (-25)
#define E_SPIPE (-29)
#define E_ROFS (-30)
#define E_RANGE (-34)
#define E_NAMETOOLONG (-36)
#define E_NOSYS (-38)
#define E_NOTEMPTY (-39)
#define E_IO (-5)
#define E_OPNOTSUPP (-95)

#define AT_FDCWD (-100)
#define AT_REMOVEDIR 0x200
#define AT_EMPTY_PATH 0x1000
#define O_WRONLY 0x1
#define O_RDWR 0x2
#define O_CREAT 0x40
#define O_APPEND 0x400

/** Docstring: Files are numbered below NET_FD_BASE, where sockets begin. */
#define UFD_MAX 96
#define SOCKETS (NET_UNIX_FD_BASE + 2 * NET_UNIX_PAIRS - NET_FD_BASE)
#define POLL_MAX 256
#define O_CLOEXEC 0x80000
#define O_NONBLOCK 0x800
#define FD_CLOEXEC 1
#define EFD_SEMAPHORE 1
#define IOV_MAX 64
#define DENTS_MAX 65536
#define STAT_BYTES 128UL
#define STAT_BLOCK 512UL
#define S_IFCHR_TTY 0020620u
#define S_IFIFO_PIPE 0010600u
#define S_IFREG_DEFAULT 0100644u
#define S_IFREG_EXEC 0100755u
#define S_IFDIR_DEFAULT 0040755u
#define UTS_FIELD 65
#define TERMIOS_BYTES 36UL
#define TCGETS 0x5401
#define TCSETS 0x5402
#define TCSETSF 0x5404
/** Docstring: The requests newer C libraries use: termios with two speeds. */
#define TCGETS2 0x802C542AL
#define TCSETS2 0x402C542BL
#define TCSETSF2 0x402C542DL
#define TERMIOS2_BYTES 44UL
#define TERMIOS2_SPEED_AT 36UL
#define TERMINAL_SPEED 38400u
#define TIOCGWINSZ 0x5413
#define F_DUPFD 0
#define F_GETFD 1
#define F_SETFD 2
#define F_GETFL 3
#define F_SETFL 4
#define F_DUPFD_CLOEXEC 1030
#define MAP_FIXED 0x10
#define MAP_ANONYMOUS 0x20
#define CLOCK_REALTIME 0
#define CLOCK_REALTIME_COARSE 5
#define CLOCK_MAX 7
#define NS_PER_US 1000UL
#define US_PER_S 1000000UL
#define RLIMIT_DATA 2
#define RLIMIT_STACK 3
#define RLIMIT_CORE 4
#define MADV_DONTNEED 4
#define CLOSE_RANGE_CLOEXEC 4
#define RLIMIT_NOFILE 7
#define RLIMIT_STACK_BYTES (8UL << 20)
#define POLL_IN 0x1
#define POLL_OUT 0x4
#define POLL_NVAL 0x20
/** Docstring: clone flags that name a place for the thread id. */
#define CLONE_PARENT_TID 0x100000UL
#define CLONE_CHILD_TID 0x1200000UL
#define SPAWN_ARGS_MAX 1024
#define SPAWN_TEXT_MAX 32768UL
#define GAME_BUFFER_BYTES (320UL * 200UL)

/** Docstring: A descriptor is the terminal or an open file; f->ref counts the
 * descriptors that share the file. */
typedef struct {
    int used, cloexec;
    KFILE *f;
} ufd_t;

/** Docstring: Descriptors of a program. Its threads use the same table. */
typedef struct {
    int refs;
    ufd_t fd[UFD_MAX];
    unsigned char socket[SOCKETS];
} files_t;

static files_t shell_files;
static files_t *files_of[MAX_PROCS] = { &shell_files };
#define ufd (files_of[current_pid]->fd)
/** Docstring: Tables that hold each socket: the network layer numbers sockets
 * for the whole machine. */
static unsigned char socket_refs[SOCKETS];
/** Docstring: File a task is waiting on; another thread may close it. */
static KFILE *held[MAX_PROCS];
static char saved_cwd[RAMDISK_FNAME_LEN];
static unsigned char saved_tty[TERMIOS_BYTES];

static int is_socket(long fd) {
    return fd >= NET_FD_BASE && fd < NET_FD_BASE + SOCKETS && (net_sys_is_socket(fd) || net_sys_is_unix(fd));
}

/** Docstring: 1 when fd is a socket of the current program. */
static int socket_mine(long fd) {
    return is_socket(fd) && files_of[current_pid]->socket[fd - NET_FD_BASE];
}

static long socket_take(long fd) {
    if (fd >= NET_FD_BASE && fd < NET_FD_BASE + SOCKETS) {
        files_of[current_pid]->socket[fd - NET_FD_BASE] = 1;
        socket_refs[fd - NET_FD_BASE] = 1;
    }
    return fd;
}

static long socket_drop(files_t *files, long fd) {
    files->socket[fd - NET_FD_BASE] = 0;
    if (socket_refs[fd - NET_FD_BASE] > 1) {
        socket_refs[fd - NET_FD_BASE]--;
        return 0;
    }
    socket_refs[fd - NET_FD_BASE] = 0;
    return net_sys_close(fd);
}

static ufd_t *fd_slot(long fd) {
    return fd >= 0 && fd < UFD_MAX && ufd[fd].used ? &ufd[fd] : 0;
}

static void file_release(KFILE *f) {
    if (f && --f->ref <= 0) kfclose(f);
}

static long fd_lowest(long from);
static long stat_path(const char *resolved, unsigned char *st);
static long sys_fstat(long fd, long out);

/** Docstring: Borrow the KFILE behind fd with one extra reference. */
KFILE *kfd_get(int fd) {
    ufd_t *u = fd_slot(fd);
    if (!u || !u->f) return 0;
    u->f->ref++;
    return u->f;
}

/** Docstring: 1 when fd still maps to f in the current descriptor table. */
int kfd_same_file(int fd, KFILE *f) {
    ufd_t *u = fd_slot(fd);
    return u && u->f == f;
}

/** Docstring: Install a kernel-created description (epoll, pidfd) as a
 * descriptor, honoring close-on-exec. */
long kfd_claim_file(KFILE *f, int cloexec) {
    long fd = fd_lowest(0);
    if (fd < 0) return fd;
    f->ref = 1;
    ufd[fd].used = 1;
    ufd[fd].cloexec = cloexec != 0;
    ufd[fd].f = f;
    return fd;
}

static long fd_lowest(long from) {
    if (from < 0) return E_INVAL;
    for (; from < UFD_MAX; from++)
        if (!ufd[from].used) return from;
    return E_MFILE;
}

static void slot_close(ufd_t *u) {
    KFILE *f = u->f;
    kmemset(u, 0, sizeof(*u));
    file_release(f);
}

static long fd_close(long fd) {
    ufd_t *u = fd_slot(fd);
    if (socket_mine(fd)) return socket_drop(files_of[current_pid], fd);
    if (!u) return E_BADF;
    slot_close(u);
    return 0;
}

static void files_clear(files_t *files) {
    int i;
    kmemset(files, 0, sizeof(*files));
    files->refs = 1;
    for (i = 0; i < 3; i++) files->fd[i].used = 1;
}

int port_files_new(int pid) {
    files_of[pid] = kmalloc(sizeof(files_t));
    if (!files_of[pid]) return 0;
    files_clear(files_of[pid]);
    return 1;
}

int port_files_fork(int pid) {
    const files_t *from = files_of[current_pid];
    files_t *to = kmalloc(sizeof(*to));
    int i;
    files_of[pid] = to;
    if (!to) return 0;
    *to = *from;
    to->refs = 1;
    for (i = 0; i < UFD_MAX; i++)
        if (to->fd[i].f) to->fd[i].f->ref++;
    for (i = 0; i < SOCKETS; i++)
        if (to->socket[i]) socket_refs[i]++;
    return 1;
}

void port_files_share(int pid) {
    files_of[pid] = files_of[current_pid];
    files_of[pid]->refs++;
}

void port_files_drop(int pid) {
    files_t *files = files_of[pid];
    long i;
    if (!files) return;
    files_of[pid] = pid ? 0 : &shell_files;
    if (--files->refs > 0) return;
    for (i = 0; i < UFD_MAX; i++)
        if (files->fd[i].used) slot_close(&files->fd[i]);
    for (i = 0; i < SOCKETS; i++)
        if (files->socket[i]) socket_drop(files, NET_FD_BASE + i);
    if (files != &shell_files) kfree(files);
}

void port_files_exec(void) {
    long i;
    for (i = 0; i < UFD_MAX; i++)
        if (ufd[i].used && ufd[i].cloexec) slot_close(&ufd[i]);
    for (i = NET_FD_BASE; i < NET_FD_BASE + SOCKETS; i++)
        if (socket_mine(i) && (net_sys_fcntl(i, F_GETFD, 0) & FD_CLOEXEC)) fd_close(i);
}

/** Docstring: Make descriptor `to` share what `from` refers to. */
static long fd_share(long from, long to) {
    ufd_t *u = fd_slot(from);
    if (!u) return E_BADF;
    if (to < 0 || to >= UFD_MAX) return E_BADF;
    if (from == to) return to;
    if (ufd[to].used) fd_close(to);
    ufd[to] = *u;
    ufd[to].cloexec = 0;
    if (u->f) u->f->ref++;
    return to;
}

static long fd_dup_from(long fd, long lowest) {
    long to;
    if (!fd_slot(fd)) return E_BADF;
    to = fd_lowest(lowest);
    return to < 0 ? to : fd_share(fd, to);
}

/** Docstring: A foreground program starts with the terminal as a Linux login
 * leaves it: line editing, echo and Ctrl+C. The shell's own mode returns
 * afterwards. */
void port_syscall_start(int terminal) {
    if (!terminal) return;
    files_clear(&shell_files);
    kstrncpy(saved_cwd, fs_cwd, sizeof(saved_cwd) - 1);
    kmemset(saved_tty, 0, sizeof(saved_tty));
    tty_get_attrs(&console_tty, saved_tty);
    console_tty.iflag |= TTY_ICRNL;
    console_tty.lflag = TTY_ISIG | TTY_ICANON | TTY_ECHO | TTY_ECHOE | TTY_ECHOK | TTY_ECHOCTL;
    tty_reset_input(&console_tty);
}

void port_syscall_finish(int terminal) {
    file_release(held[current_pid]);
    held[current_pid] = 0;
    port_files_drop(current_pid);
    if (!terminal) return;
    kstrcpy(fs_cwd, saved_cwd);
    tty_set_attrs(&console_tty, saved_tty);
    tty_reset_input(&console_tty);
}

/** Docstring: Like user_range_ok, for memory the kernel is about to write. */
static int user_write_ok(unsigned long p, unsigned long len) {
    return user_range_ok(p, len) && port_user_writable(p, len);
}

int port_user_out_ok(unsigned long p, unsigned long len) {
    return user_write_ok(p, len);
}

/** Docstring: Resolve the path of an *at call to the kernel's form. */
static long at_join(long dirfd, long upath, char *out) {
    const char *path = (const char *)upath;
    SANITIZE_STR(path, RAMDISK_FNAME_LEN);
    if (path[0] == '/' || (int)dirfd == AT_FDCWD)
        return fs_resolve(path, out, RAMDISK_FNAME_LEN) ? 0 : E_NAMETOOLONG;
    {
        ufd_t *u = fd_slot((int)dirfd);
        char joined[RAMDISK_FNAME_LEN];
        if (!u) return E_BADF;
        if (!u->f || !u->f->is_dir) return E_NOTDIR;
        if (kstrlen(u->f->dir_path) + kstrlen(path) + 2U > sizeof(joined)) return E_NAMETOOLONG;
        ksprintf(joined, "/%s%s", u->f->dir_path, path);
        return fs_resolve(joined, out, RAMDISK_FNAME_LEN) ? 0 : E_NAMETOOLONG;
    }
}

/** Docstring: The same, checked against what the program unveiled: want is
 * what the call is about to do to the path. */
static long at_resolve(long dirfd, long upath, char *out, unsigned want) {
    long rc = at_join(dirfd, upath, out);
    return rc ? rc : unveil_check(out, want);
}

/** Docstring: What an open does to its path, in unveil's terms. */
static unsigned open_wants(long flags) {
    unsigned want = (flags & 3) != O_WRONLY ? UNVEIL_R : 0;
    if (flags & (O_WRONLY | O_RDWR)) want |= UNVEIL_W;
    if (flags & O_CREAT) want |= UNVEIL_C;
    return want;
}

/** Docstring: Put an open description in the lowest free descriptor. */
static long fd_install(KFILE *f, long flags) {
    long fd = fd_lowest(0);
    if (fd < 0) return fd;
    f->ref = 1;
    if (flags & O_NONBLOCK) f->nonblock = 1;
    ufd[fd].used = 1;
    ufd[fd].cloexec = (flags & O_CLOEXEC) != 0;
    ufd[fd].f = f;
    return fd;
}

/** Docstring: kfopen and friends take paths relative to the working
 * directory; a resolved name becomes absolute again with its slash. */
static KFILE *open_resolved(const char *resolved, const char *mode) {
    char path[RAMDISK_FNAME_LEN + 1];
    path[0] = '/';
    kstrcpy(path + 1, resolved[0] == '/' ? resolved + 1 : resolved);
    return kfopen(path, mode);
}

static long sys_openat(long dirfd, long upath, long flags) {
    char resolved[RAMDISK_FNAME_LEN];
    long fd, rc = at_resolve(dirfd, upath, resolved, open_wants(flags));
    int writes = (flags & (O_WRONLY | O_CREAT)) != 0;
    KFILE *f;
    if (rc) return rc;
    fd = fd_lowest(0);
    if (fd < 0) return fd;
    if (kstrcmp((const char *)upath, "/dev/tty") == 0) {
        ufd[fd].used = 1;
        return fd;
    }
    if (fs_is_dir(resolved)) {
        if (writes || (flags & O_RDWR)) return E_ISDIR;
        f = kfopen_dir(resolved);
    } else {
        f = open_resolved(resolved, !writes ? "r" : (flags & O_APPEND) ? "a" : "w");
    }
    if (!f) {
        if (kerrno == EACCES) return E_ACCES;
        if (kerrno == ENOMEM) return E_NOMEM;
        return E_NOENT;
    }
    return fd_install(f, flags & O_CLOEXEC);
}

static long sys_pipe2(long out, long flags) {
    KFILE *ends[2];
    int fd[2], i;
    if (flags & ~(long)(O_CLOEXEC | O_NONBLOCK)) return E_INVAL;
    if (!user_write_ok((unsigned long)out, sizeof(fd))) return EFAULT;
    if (kpipe_pair(&ends[0], &ends[1]) != 0) return E_NOMEM;
    for (i = 0; i < 2; i++) {
        fd[i] = (int)fd_install(ends[i], flags);
        if (fd[i] >= 0) continue;
        if (i) fd_close(fd[0]);
        else kfclose(ends[0]);
        kfclose(ends[1]);
        return E_MFILE;
    }
    kmemcpy((void *)out, fd, sizeof(fd));
    return 0;
}

static long sys_eventfd2(long start, long flags) {
    KFILE *f;
    long fd;
    if (flags & ~(long)(O_CLOEXEC | O_NONBLOCK | EFD_SEMAPHORE)) return E_INVAL;
    f = kevent_create((unsigned long long)(unsigned)start, (flags & EFD_SEMAPHORE) != 0);
    if (!f) return E_NOMEM;
    fd = fd_install(f, flags);
    if (fd < 0) kfclose(f);
    return fd;
}

/** Docstring: Read or write a description that may make the caller wait. */
static long file_wait(KFILE *f, char *buf, long len, int writing) {
    long n;
    held[current_pid] = f;
    f->ref++;
    n = writing ? kfile_user_write(f, buf, len) : kfile_user_read(f, buf, len);
    held[current_pid] = 0;
    file_release(f);
    return n;
}

static long fd_read(long fd, char *buf, long len) {
    ufd_t *u = fd_slot(fd);
    if (len < 0) return E_INVAL;
    if (!user_write_ok((unsigned long)buf, (unsigned long)len)) return EFAULT;
    if (socket_mine(fd)) return net_sys_recvfrom(fd, (long)buf, len, 0, 0, 0);
    if (!u) return E_BADF;
    if (len == 0) return 0;
    if (!u->f) return port_task_has_terminal() ? console_tty_read(buf, (unsigned)len) : 0;
    if (u->f->is_dir) return E_ISDIR;
    if (!u->f->is_eventfd && (u->f->is_pipe ? u->f->pipe_write : u->f->mode)) return E_BADF;
    return file_wait(u->f, buf, len, 0);
}

static long fd_write(long fd, const char *buf, long len) {
    ufd_t *u = fd_slot(fd);
    long i;
    if (len < 0) return E_INVAL;
    if (len == 0) return u ? 0 : E_BADF;
    SANITIZE_RANGE(buf, len);
    if (socket_mine(fd)) return net_sys_sendto(fd, (long)buf, len, 0, 0, 0);
    if (!u) return E_BADF;
    if (u->f) {
        if (u->f->is_dir || (!u->f->is_eventfd && !(u->f->is_pipe ? u->f->pipe_write : u->f->mode))) return E_BADF;
        return file_wait(u->f, (char *)buf, len, 1);
    }
    for (i = 0; i < len; i++) vga_putc(buf[i]);
    return len;
}

/** Docstring: readv and writev: stop at the first short transfer. */
static long fd_vector(long fd, long uvec, long count, int writing) {
    const unsigned long *v = (const unsigned long *)uvec;
    long i, total = 0;
    if (count < 0 || count > IOV_MAX) return E_INVAL;
    SANITIZE_RANGE(uvec, (unsigned long)count * 16UL);
    for (i = 0; i < count; i++) {
        long len = (long)v[i * 2 + 1], n;
        if (len == 0) continue;
        n = writing ? fd_write(fd, (const char *)v[i * 2], len) : fd_read(fd, (char *)v[i * 2], len);
        if (n < 0) return total ? total : n;
        total += n;
        if (n < len) break;
    }
    return total;
}

#define PORT_UTIME_NOW 0x3fffffffL
#define PORT_UTIME_OMIT 0x3ffffffeL
#define PORT_STATFS_BYTES 120UL
#define PORT_STATX_BYTES 256UL
#define PORT_RUSAGE_BYTES 144UL
#define PORT_SYSINFO_BYTES 112UL
#define PORT_SIGINFO_BYTES 128UL
#define PORT_AT_SYMLINK_NOFOLLOW 0x100
#define PORT_AT_EACCESS 0x200
#define PORT_PIDFD_NONBLOCK 0x800
#define PORT_RAMFS_MAGIC 0x858458F6UL
#define PORT_RLIMIT_HZ 100UL

struct port_statfs {
    long f_type;
    long f_bsize;
    unsigned long f_blocks;
    unsigned long f_bfree;
    unsigned long f_bavail;
    unsigned long f_files;
    unsigned long f_ffree;
    int f_fsid[2];
    long f_namelen;
    long f_frsize;
    long f_flags;
    long f_spare[4];
};

struct port_statx_ts {
    long long sec;
    unsigned int nsec;
    int reserved;
};

struct port_statx {
    unsigned int mask;
    unsigned int blksize;
    unsigned long long attributes;
    unsigned int nlink;
    unsigned int uid;
    unsigned int gid;
    unsigned short mode;
    unsigned short spare0;
    unsigned long long ino;
    unsigned long long size;
    unsigned long long blocks;
    unsigned long long attributes_mask;
    struct port_statx_ts atime;
    struct port_statx_ts btime;
    struct port_statx_ts ctime;
    struct port_statx_ts mtime;
    unsigned int rdev_major;
    unsigned int rdev_minor;
    unsigned int dev_major;
    unsigned int dev_minor;
    unsigned long long mnt_id;
    unsigned int dio_mem_align;
    unsigned int dio_offset_align;
    unsigned long long spare3[12];
};

struct port_sysinfo {
    long uptime;
    unsigned long loads[3];
    unsigned long totalram;
    unsigned long freeram;
    unsigned long sharedram;
    unsigned long bufferram;
    unsigned long totalswap;
    unsigned long freeswap;
    unsigned short procs;
    unsigned short pad;
    unsigned long totalhigh;
    unsigned long freehigh;
    unsigned int mem_unit;
};

struct port_timespec {
    long tv_sec;
    long tv_nsec;
};

/** Docstring: pread64(67) without moving the file offset. */
static long sys_pread64(long fd, long buf, long len, long off) {
    ufd_t *u;
    if (len < 0 || off < 0) return E_INVAL;
    if (len && !user_write_ok((unsigned long)buf, (unsigned long)len))
        return EFAULT;
    if (socket_mine(fd)) return E_SPIPE;
    u = fd_slot(fd);
    if (!u || !u->f) return E_BADF;
    return kfile_pread(u->f, (char *)buf, len, (unsigned long long)off);
}

/** Docstring: pwrite64(68) without moving the file offset. */
static long sys_pwrite64(long fd, long buf, long len, long off) {
    ufd_t *u;
    if (len < 0 || off < 0) return E_INVAL;
    if (len) SANITIZE_RANGE(buf, (unsigned long)len);
    if (socket_mine(fd)) return E_SPIPE;
    u = fd_slot(fd);
    if (!u || !u->f) return E_BADF;
    return kfile_pwrite(u->f, (const char *)buf, len, (unsigned long long)off);
}

/** Docstring: ftruncate(46) one open description. */
static long sys_ftruncate(long fd, long len) {
    ufd_t *u;
    if (len < 0) return E_INVAL;
    if (socket_mine(fd)) return E_SPIPE;
    u = fd_slot(fd);
    if (!u || !u->f) return E_BADF;
    return kfile_truncate(u->f, (unsigned long long)len);
}

/** Docstring: Fill asm-generic statfs from MiniFS or the ramdisk. */
static void port_statfs_fill(struct port_statfs *fs, int minifs) {
    kmemset(fs, 0, sizeof(*fs));
    fs->f_bsize = MINIFS_BLOCK_SIZE;
    fs->f_frsize = MINIFS_BLOCK_SIZE;
    if (minifs && minifs_is_mounted()) {
        unsigned int fb = 0, tb = 0, fi = 0, ti = 0;
        minifs_usage(&fb, &tb, &fi, &ti);
        fs->f_type = (long)MINIFS_MAGIC;
        fs->f_blocks = tb;
        fs->f_bfree = fb;
        fs->f_bavail = fb;
        fs->f_files = ti;
        fs->f_ffree = fi;
        fs->f_namelen = MINIFS_MAX_FILENAME;
    } else {
        unsigned used = 0, cap = 0;
        ramdisk_usage(&used, &cap, 0);
        fs->f_type = (long)PORT_RAMFS_MAGIC;
        fs->f_blocks = cap / MINIFS_BLOCK_SIZE;
        fs->f_bfree = (cap - used) / MINIFS_BLOCK_SIZE;
        fs->f_bavail = fs->f_bfree;
        fs->f_namelen = RAMDISK_FNAME_LEN;
    }
}

static long sys_statfs(long upath, long out) {
    char resolved[RAMDISK_FNAME_LEN];
    struct port_statfs fs;
    long rc = at_resolve(AT_FDCWD, upath, resolved, 0);
    int minifs;
    if (rc) return rc;
    if (!user_write_ok((unsigned long)out, PORT_STATFS_BYTES)) return EFAULT;
    minifs = minifs_is_mounted() &&
             (resolved[0] == 0 || minifs_resolve_path(resolved) >= 0 ||
              fs_is_dir(resolved));
    port_statfs_fill(&fs, minifs);
    kmemcpy((void *)out, &fs, sizeof(fs));
    return 0;
}

static long sys_fstatfs(long fd, long out) {
    struct port_statfs fs;
    int minifs = 0;
    if (!user_write_ok((unsigned long)out, PORT_STATFS_BYTES)) return EFAULT;
    if (socket_mine(fd)) minifs = 0;
    else {
        ufd_t *u = fd_slot(fd);
        if (!u) return E_BADF;
        minifs = u->f && u->f->minifs_ino >= 0;
    }
    port_statfs_fill(&fs, minifs);
    kmemcpy((void *)out, &fs, sizeof(fs));
    return 0;
}

/** Docstring: Translate the port's stat layout into a Linux statx buffer. */
static void port_statx_from(const unsigned char *st, struct port_statx *x,
                            const MiniFSInode *mi) {
    unsigned int mode = 0, uid = 0, gid = 0;
    unsigned long ino = 0, size = 0, blocks = 0;
    kmemset(x, 0, sizeof(*x));
    kmemcpy(&ino, st + 8, 8);
    kmemcpy(&mode, st + 16, 4);
    kmemcpy(&uid, st + 24, 4);
    kmemcpy(&gid, st + 28, 4);
    kmemcpy(&size, st + 48, 8);
    kmemcpy(&blocks, st + 64, 8);
    x->mask = mi ? 0x7ffU : (0x7ffU & ~(0x20U | 0x40U | 0x80U));
    x->blksize = (unsigned int)MINIFS_BLOCK_SIZE;
    x->nlink = mi ? (unsigned int)mi->link_count : 1U;
    x->mode = (unsigned short)mode;
    x->uid = uid;
    x->gid = gid;
    x->ino = ino;
    x->size = size;
    x->blocks = blocks;
    if (mi) {
        x->atime.sec = mi->atime;
        x->mtime.sec = mi->mtime;
        x->ctime.sec = mi->ctime;
    }
}

static long sys_statx(long dirfd, long upath, long flags, long mask, long out) {
    char resolved[RAMDISK_FNAME_LEN];
    unsigned char st[STAT_BYTES];
    struct port_statx x;
    MiniFSInode mi;
    int have_mi = 0;
    long rc;
    (void)mask;
    if (flags & ~(long)(AT_EMPTY_PATH | PORT_AT_SYMLINK_NOFOLLOW | 0x6000))
        return E_INVAL;
    if (((unsigned long)flags & 0x6000UL) == 0x6000UL) return E_INVAL;
    if (!user_write_ok((unsigned long)out, PORT_STATX_BYTES)) return EFAULT;
    SANITIZE_STR(upath, RAMDISK_FNAME_LEN);
    if ((flags & AT_EMPTY_PATH) && !*(const char *)upath) {
        rc = sys_fstat(dirfd, (long)st);
        if (rc) return rc;
        {
            ufd_t *u = fd_slot(dirfd);
            if (u && u->f && u->f->minifs_ino >= 0 &&
                minifs_stat(u->f->minifs_ino, &mi) >= 0) have_mi = 1;
        }
    } else {
        rc = at_resolve(dirfd, upath, resolved, 0);
        if (rc) return rc;
        rc = stat_path(resolved, st);
        if (rc) return rc;
        if (minifs_is_mounted() && minifs_resolve_path(resolved) >= 0) {
            int ino = minifs_resolve_path(resolved);
            if (ino >= 0 && minifs_stat(ino, &mi) >= 0) have_mi = 1;
        }
    }
    port_statx_from(st, &x, have_mi ? &mi : 0);
    kmemcpy((void *)out, &x, sizeof(x));
    return 0;
}

static long sys_fchownat(long dirfd, long upath, long uid, long gid,
                         long flags) {
    char resolved[RAMDISK_FNAME_LEN];
    long rc;
    if (flags & ~(long)(PORT_AT_SYMLINK_NOFOLLOW | AT_EMPTY_PATH)) return E_INVAL;
    SANITIZE_STR(upath, RAMDISK_FNAME_LEN);
    if ((flags & AT_EMPTY_PATH) && !*(const char *)upath) {
        ufd_t *u = fd_slot(dirfd);
        if (!u || !u->f) return E_BADF;
        if (u->f->minifs_ino >= 0)
            return minifs_chown_ino(u->f->minifs_ino, (unsigned)uid,
                                    (unsigned)gid) == 0 ? 0 : -1;
        return 0;
    }
    rc = at_resolve(dirfd, upath, resolved, 0);
    if (rc) return rc;
    if (!minifs_is_mounted()) return E_ROFS;
    if (minifs_resolve_path(resolved) >= 0)
        return minifs_chown(resolved, (unsigned)uid, (unsigned)gid) == 0 ? 0 : -1;
    if (fs_is_dir(resolved) || ramdisk_open(resolved)) return 0;
    return E_NOENT;
}

static long port_utimens_pick(const struct port_timespec *ts, unsigned int cur,
                              unsigned int *out) {
    if (ts->tv_nsec == PORT_UTIME_OMIT) { *out = cur; return 0; }
    if (ts->tv_nsec == PORT_UTIME_NOW) {
        *out = (unsigned int)(wall_us_now() / 1000000UL);
        return 0;
    }
    if (ts->tv_sec < 0 || ts->tv_nsec < 0 || ts->tv_nsec > 999999999L ||
        (unsigned long)ts->tv_sec > 0xffffffffUL) return E_INVAL;
    *out = (unsigned int)ts->tv_sec;
    return 0;
}

static long sys_utimensat(long dirfd, long upath, long upts, long flags) {
    char resolved[RAMDISK_FNAME_LEN];
    struct port_timespec ts[2];
    unsigned int at = 0, mt = 0, ca = 0, cm = 0;
    int have = upts != 0;
    long rc;
    if (flags & ~(long)(PORT_AT_SYMLINK_NOFOLLOW | AT_EMPTY_PATH)) return E_INVAL;
    SANITIZE_STR(upath, RAMDISK_FNAME_LEN);
    if (have) {
        if (!user_range_ok((unsigned long)upts, sizeof(ts))) return EFAULT;
        kmemcpy(ts, (const void *)upts, sizeof(ts));
    }
    if ((flags & AT_EMPTY_PATH) && !*(const char *)upath) {
        ufd_t *u = fd_slot(dirfd);
        MiniFSInode mi;
        int ino;
        if (!u || !u->f) return E_BADF;
        ino = u->f->minifs_ino;
        if (ino < 0) return E_OPNOTSUPP;
        if (minifs_stat(ino, &mi) >= 0) { ca = mi.atime; cm = mi.mtime; }
        if (!have) {
            at = mt = (unsigned int)(wall_us_now() / 1000000UL);
        } else {
            rc = port_utimens_pick(&ts[0], ca, &at);
            if (!rc) rc = port_utimens_pick(&ts[1], cm, &mt);
            if (rc) return rc;
        }
        return minifs_set_times(ino, at, mt) == 0 ? 0 : E_IO;
    }
    rc = at_resolve(dirfd, upath, resolved, UNVEIL_W);
    if (rc) return rc;
    if (minifs_is_mounted()) {
        int ino = minifs_resolve_path(resolved);
        if (ino >= 0) {
            MiniFSInode mi;
            if (minifs_stat(ino, &mi) >= 0) { ca = mi.atime; cm = mi.mtime; }
            if (!have) {
                at = mt = (unsigned int)(wall_us_now() / 1000000UL);
            } else {
                rc = port_utimens_pick(&ts[0], ca, &at);
                if (!rc) rc = port_utimens_pick(&ts[1], cm, &mt);
                if (rc) return rc;
            }
            return minifs_set_times(ino, at, mt) == 0 ? 0 : E_IO;
        }
    }
    if (fs_is_dir(resolved) || ramdisk_open(resolved)) return E_OPNOTSUPP;
    return E_NOENT;
}

static long sys_listxattr(long upath, long buf, long size) {
    char resolved[RAMDISK_FNAME_LEN];
    unsigned char st[STAT_BYTES];
    long rc;
    if (size < 0) return E_INVAL;
    SANITIZE_STR(upath, RAMDISK_FNAME_LEN);
    if (size > 0 && !user_range_ok((unsigned long)buf, (unsigned long)size))
        return EFAULT;
    rc = at_resolve(AT_FDCWD, upath, resolved, 0);
    if (rc) return rc;
    rc = stat_path(resolved, st);
    return rc ? rc : 0;
}

static long sys_faccessat2(long dirfd, long upath, long mode, long flags) {
    char resolved[RAMDISK_FNAME_LEN];
    unsigned char st[STAT_BYTES];
    long rc;
    if (flags & ~(long)(PORT_AT_EACCESS | PORT_AT_SYMLINK_NOFOLLOW |
                        AT_EMPTY_PATH)) return E_INVAL;
    rc = at_resolve(dirfd, upath, resolved, 0);
    return rc ? rc : stat_path(resolved, st);
}

/** Docstring: copy_file_range(285) over two pinned KFILE descriptions,
 * rejecting overlapping ranges inside one file with EINVAL. */
static long sys_copy_file_range(const unsigned long *a) {
    KFILE *fin = 0, *fout = 0;
    long long in_off, out_off, done = 0;
    long len = (long)a[4];
    char *kbuf;
    long rc = 0;
    int in_exp = a[1] != 0, out_exp = a[3] != 0;
    if (a[5] != 0 || len < 0) return E_INVAL;
    if (len == 0) return 0;
    fin = kfd_get((long)a[0]);
    if (!fin) return E_BADF;
    fout = kfd_get((long)a[2]);
    if (!fout) { kfd_put(fin); return E_BADF; }
    if (fin->is_dir || fout->is_dir || fin->is_pipe || fout->is_pipe ||
        fin->is_eventfd || fout->is_eventfd || fin->is_console || fout->is_console) {
        kfd_put(fin);
        kfd_put(fout);
        return E_INVAL;
    }
    if (in_exp) {
        if (!user_write_ok(a[1], sizeof(long long))) {
            kfd_put(fin); kfd_put(fout); return EFAULT;
        }
        kmemcpy(&in_off, (const void *)a[1], sizeof(in_off));
    } else in_off = (long long)fin->pos;
    if (out_exp) {
        if (!user_write_ok(a[3], sizeof(long long))) {
            kfd_put(fin); kfd_put(fout); return EFAULT;
        }
        kmemcpy(&out_off, (const void *)a[3], sizeof(out_off));
    } else out_off = (long long)fout->pos;
    if (in_off < 0 || out_off < 0) {
        kfd_put(fin); kfd_put(fout); return E_INVAL;
    }
    {
        int same = (fin == fout) ||
            (fin->minifs_ino >= 0 && fin->minifs_ino == fout->minifs_ino) ||
            (fin->rf && fin->rf == fout->rf);
        if (same) {
            unsigned long long inf = (unsigned long long)in_off;
            unsigned long long outf = (unsigned long long)out_off;
            unsigned long long l = (unsigned long long)len;
            unsigned long long lo = inf < outf ? inf : outf;
            unsigned long long hi = inf < outf ? outf : inf;
            if (hi - lo < l) {
                kfd_put(fin); kfd_put(fout); return E_INVAL;
            }
        }
    }
    kbuf = (char *)kmalloc(4096);
    if (!kbuf) { kfd_put(fin); kfd_put(fout); return E_NOMEM; }
    while (done < len) {
        long chunk = len - done;
        long r, w;
        if (chunk > 4096) chunk = 4096;
        r = kfile_pread(fin, kbuf, chunk, (unsigned long long)in_off);
        if (r <= 0) { if (r < 0) rc = r; break; }
        w = kfile_pwrite(fout, kbuf, r, (unsigned long long)out_off);
        if (w < 0) { rc = w; break; }
        in_off += w;
        out_off += w;
        done += w;
        if (w < r) break;
    }
    kfree(kbuf);
    if (done > 0) rc = done;
    if (!in_exp) fin->pos = (unsigned)in_off;
    if (!out_exp) fout->pos = (unsigned)out_off;
    if (in_exp) kmemcpy((void *)a[1], &in_off, sizeof(in_off));
    if (out_exp) kmemcpy((void *)a[3], &out_off, sizeof(out_off));
    kfd_put(fin);
    kfd_put(fout);
    return rc;
}

static long sys_fadvise64(long fd, long off, long len, long advice) {
    ufd_t *u = fd_slot(fd);
    (void)len;
    if (advice < 0 || advice > 5 || off < 0) return E_INVAL;
    if (socket_mine(fd)) return E_SPIPE;
    if (!u) return E_BADF;
    if (!u->f || u->f->is_pipe || u->f->is_eventfd) return E_SPIPE;
    return 0;
}

static long sys_mlock(long addr, long len) {
    if (len < 0) return E_INVAL;
    if (len == 0) return 0;
    if (!user_range_ok((unsigned long)addr, (unsigned long)len)) return E_NOMEM;
    return 0;
}

/** Docstring: Basic per-task alternate signal stack state on the ports,
 * which carry no ring-3 signal handlers yet. */
static struct {
    unsigned long sp;
    unsigned long size;
    unsigned int flags;
} port_alt[MAX_PROCS];

static long sys_sigaltstack(long in, long out) {
    struct {
        unsigned long sp;
        int flags;
        unsigned pad;
        unsigned long size;
    } ss, old;
    if (in && !user_range_ok((unsigned long)in, sizeof(ss))) return EFAULT;
    if (out && !user_write_ok((unsigned long)out, sizeof(old))) return EFAULT;
    if (in) kmemcpy(&ss, (const void *)in, sizeof(ss));
    old.sp = port_alt[current_pid].sp;
    old.size = port_alt[current_pid].size;
    old.flags = port_alt[current_pid].flags;
    if (in) {
        if (ss.flags & ~2) return E_INVAL;
        if (ss.flags & 2) {
            port_alt[current_pid].sp = 0;
            port_alt[current_pid].size = 0;
            port_alt[current_pid].flags = 2;
        } else {
            if (ss.size < 2048 || !ss.sp ||
                !user_range_ok(ss.sp, ss.size)) return E_NOMEM;
            port_alt[current_pid].sp = ss.sp;
            port_alt[current_pid].size = ss.size;
            port_alt[current_pid].flags = 0;
        }
    }
    if (out) kmemcpy((void *)out, &old, sizeof(old));
    return 0;
}

/** Docstring: Fill one asm-generic rusage buffer from 100 Hz ticks. */
static void port_rusage_fill(unsigned long *ru, unsigned long ticks) {
    unsigned i;
    for (i = 0; i < PORT_RUSAGE_BYTES / sizeof(unsigned long); i++) ru[i] = 0;
    ru[0] = ticks / PORT_RLIMIT_HZ;
    ru[1] = (ticks % PORT_RLIMIT_HZ) * (1000000UL / PORT_RLIMIT_HZ);
}

static long sys_getrusage(long who, long out) {
    unsigned long ru[PORT_RUSAGE_BYTES / sizeof(unsigned long)];
    unsigned int w = (unsigned int)who;
    proc_t *p;
    unsigned long ticks;
    if (w != 0 && w != (unsigned int)-1 && w != 1) return E_INVAL;
    if (out && !user_write_ok((unsigned long)out, PORT_RUSAGE_BYTES))
        return EFAULT;
    p = proc_get(current_pid);
    if (!p) return E_SRCH;
    ticks = w == (unsigned int)-1 ? p->child_cpu_ticks : p->cpu_ticks;
    port_rusage_fill(ru, ticks);
    if (out) kmemcpy((void *)out, ru, PORT_RUSAGE_BYTES);
    return 0;
}

static long sys_sysinfo(long out) {
    struct port_sysinfo si;
    unsigned long used = 0, free_b = 0, arena = 0, live = 0;
    int i;
    if (!user_write_ok((unsigned long)out, PORT_SYSINFO_BYTES)) return EFAULT;
    kmemset(&si, 0, sizeof(si));
    dlmalloc_usage(&used, &free_b, &arena);
    for (i = 0; i < MAX_PROCS; i++)
        if (procs[i].state != PROC_FREE) live++;
    si.uptime = (long)(sys_ticks / PORT_RLIMIT_HZ);
    si.totalram = kheap_size;
    si.freeram = free_b + (kheap_size > arena ? kheap_size - arena : 0);
    si.procs = (unsigned short)(live > 65535 ? 65535 : live);
    si.mem_unit = 1;
    kmemcpy((void *)out, &si, sizeof(si));
    return 0;
}

static long sys_pidfd_open(long pid, long flags) {
    KFILE *f;
    long fd;
    if (flags & ~(long)PORT_PIDFD_NONBLOCK) return E_INVAL;
    if (pid <= 0 || pid >= MAX_PROCS || !port_alive((int)pid)) return E_SRCH;
    f = (KFILE *)kmalloc(sizeof(*f));
    if (!f) return E_NOMEM;
    kmemset(f, 0, sizeof(*f));
    f->minifs_ino = -1;
    f->is_pidfd = 1;
    f->pidfd_pid = (int)pid;
    f->pidfd_nonblock = (flags & PORT_PIDFD_NONBLOCK) != 0;
    fd = kfd_claim_file(f, 1);
    if (fd < 0) kfree(f);
    return fd;
}

static long sys_pidfd_send_signal(long pfd, long sig, long info, long flags) {
    KFILE *f;
    int pid;
    if (flags & ~(long)3) return E_INVAL;
    if (sig < 0 || sig > 64) return E_INVAL;
    if (info && !user_range_ok((unsigned long)info, PORT_SIGINFO_BYTES))
        return EFAULT;
    f = kfd_get((int)pfd);
    if (!f || !f->is_pidfd) {
        if (f) kfd_put(f);
        return E_BADF;
    }
    pid = f->pidfd_pid;
    kfd_put(f);
    if (sig == 0) return port_alive(pid) ? 0 : E_SRCH;
    return port_kill(pid, sig);
}

static long sys_waitid(long idtype, long id, long out, long options) {
    unsigned char info[PORT_SIGINFO_BYTES];
    int found = 0, code = 0, exited = 0, uid = 0;
    long rc;
    if (out && !user_write_ok((unsigned long)out, PORT_SIGINFO_BYTES))
        return EFAULT;
    if (idtype != LINUX_P_ALL && idtype != LINUX_P_PID &&
        idtype != LINUX_P_PGID && idtype != LINUX_P_PIDFD) return E_INVAL;
    if (options & ~(long)(LINUX_WNOHANG | LINUX_WSTOPPED | LINUX_WEXITED |
                          LINUX_WCONTINUED | LINUX_WNOWAIT)) return E_INVAL;
    if (!(options & (LINUX_WSTOPPED | LINUX_WEXITED | LINUX_WCONTINUED)))
        return E_INVAL;
    if (idtype == LINUX_P_PIDFD) {
        KFILE *f;
        if (id < 0) return E_BADF;
        f = kfd_get((int)id);
        if (!f || !f->is_pidfd) {
            if (f) kfd_put(f);
            return E_BADF;
        }
        id = f->pidfd_pid;
        kfd_put(f);
        idtype = LINUX_P_PID;
    } else if (idtype == LINUX_P_PID && id <= 0) return E_INVAL;
    else if (idtype == LINUX_P_PGID && id < 0) return E_INVAL;
    rc = port_waitid((int)idtype, id, (int)options, &found, &code,
                     &exited, &uid);
    if (rc < 0) return rc == -10 ? E_CHILD : rc;
    kmemset(info, 0, sizeof(info));
    if (found > 0) {
        int si_code, si_status;
        if (code < 0) {
            si_code = 2;
            si_status = code == -1 ? 9 : -code;
        } else {
            si_code = 1;
            si_status = code & 0xff;
        }
        {
            int signo = 17, sc = si_code, pid = found, st = si_status;
            unsigned int u = (unsigned int)uid;
            kmemcpy(info + 0, &signo, sizeof(int));
            kmemcpy(info + 8, &sc, sizeof(int));
            kmemcpy(info + 16, &pid, sizeof(int));
            kmemcpy(info + 20, &u, sizeof(unsigned int));
            kmemcpy(info + 24, &st, sizeof(int));
        }
    }
    if (out) kmemcpy((void *)out, info, sizeof(info));
    return 0;
}

static long sys_restart_syscall(void) {
    return -4;
}

static long sys_lseek(long fd, long off, long whence) {
    ufd_t *u = fd_slot(fd);
    if (!u) return E_BADF;
    if (!u->f || u->f->is_pipe || u->f->is_eventfd) return E_SPIPE;
    if (u->f->is_dir) {
        if (off != 0 || whence != 0) return E_INVAL;
        u->f->dir_off = 0;
        return 0;
    }
    if (kfseek(u->f, off, (int)whence) != 0) return E_INVAL;
    return kftell(u->f);
}

/** Docstring: struct stat of the asm-generic ABI. */
static void stat_fill(unsigned char *st, unsigned long ino, unsigned mode, unsigned uid,
                      unsigned gid, unsigned long size) {
    unsigned one = 1, block = (unsigned)UPAGE;
    unsigned long blocks = (size + STAT_BLOCK - 1UL) / STAT_BLOCK;
    kmemset(st, 0, STAT_BYTES);
    kmemcpy(st + 8, &ino, 8);
    kmemcpy(st + 16, &mode, 4);
    kmemcpy(st + 20, &one, 4);
    kmemcpy(st + 24, &uid, 4);
    kmemcpy(st + 28, &gid, 4);
    kmemcpy(st + 48, &size, 8);
    kmemcpy(st + 56, &block, 4);
    kmemcpy(st + 64, &blocks, 8);
}

static long stat_path(const char *resolved, unsigned char *st) {
    MiniFSInode in;
    int ino = minifs_is_mounted() ? minifs_resolve_path(resolved) : -1;
    RDFile *rf = ramdisk_open(resolved);
    if (rf) {
        stat_fill(st, 1, S_IFREG_EXEC, 0, 0, rf->size);
        return 0;
    }
    if (ino >= 0 && minifs_stat(ino, &in) >= 0) {
        stat_fill(st, (unsigned long)ino + 2UL, in.mode, in.uid, in.gid, in.size);
        return 0;
    }
    if (fs_is_dir(resolved)) {
        stat_fill(st, 1, S_IFDIR_DEFAULT, 0, 0, 0);
        return 0;
    }
    return E_NOENT;
}

static long sys_fstat(long fd, long out) {
    ufd_t *u = fd_slot(fd);
    unsigned char *st = (unsigned char *)out;
    if (!u) return E_BADF;
    if (!user_write_ok((unsigned long)out, STAT_BYTES)) return EFAULT;
    if (!u->f) stat_fill(st, 1, S_IFCHR_TTY, 0, 0, 0);
    else if (u->f->is_pipe || u->f->is_eventfd) stat_fill(st, 1, S_IFIFO_PIPE, 0, 0, 0);
    else if (u->f->is_dir) stat_fill(st, 1, S_IFDIR_DEFAULT, 0, 0, 0);
    else if (u->f->rf) stat_fill(st, 1, S_IFREG_EXEC, 0, 0, u->f->rf->size);
    else {
        MiniFSInode in;
        if (u->f->minifs_ino >= 0 && minifs_stat(u->f->minifs_ino, &in) >= 0)
            stat_fill(st, (unsigned long)u->f->minifs_ino + 2UL, in.mode, in.uid, in.gid, in.size);
        else stat_fill(st, 1, S_IFREG_DEFAULT, 0, 0, 0);
    }
    return 0;
}

static long sys_newfstatat(long dirfd, long upath, long out, long flags) {
    char resolved[RAMDISK_FNAME_LEN];
    long rc;
    SANITIZE_STR(upath, RAMDISK_FNAME_LEN);
    if ((flags & AT_EMPTY_PATH) && !*(const char *)upath) return sys_fstat(dirfd, out);
    rc = at_resolve(dirfd, upath, resolved, 0);
    if (rc) return rc;
    if (!user_write_ok((unsigned long)out, STAT_BYTES)) return EFAULT;
    return stat_path(resolved, (unsigned char *)out);
}

static long sys_unlinkat(long dirfd, long upath, long flags) {
    char resolved[RAMDISK_FNAME_LEN];
    long rc = at_resolve(dirfd, upath, resolved, UNVEIL_C);
    int isdir;
    RDFile *rf;
    if (rc) return rc;
    isdir = fs_is_dir(resolved);
    if (flags & AT_REMOVEDIR) {
        if (!isdir) return E_NOTDIR;
        if (!minifs_is_mounted() || minifs_resolve_path(resolved) < 0) return E_ROFS;
        return minifs_rmdir(resolved) < 0 ? E_NOTEMPTY : 0;
    }
    if (isdir) return E_ISDIR;
    rf = ramdisk_open(resolved);
    if (rf) {
        ramdisk_delete(rf);
        return 0;
    }
    return minifs_is_mounted() && minifs_unlink(resolved) == 0 ? 0 : E_NOENT;
}

static long sys_mkdirat(long dirfd, long upath, long mode) {
    char resolved[RAMDISK_FNAME_LEN];
    long rc = at_resolve(dirfd, upath, resolved, UNVEIL_C);
    if (rc) return rc;
    if (fs_is_dir(resolved)) return -17;
    if (!minifs_is_mounted()) return E_ROFS;
    return minifs_mkdir(resolved, (unsigned short)(mode & 0777)) < 0 ? E_NOENT : 0;
}

static long sys_renameat(long from_dir, long from, long to_dir, long to) {
    char a[RAMDISK_FNAME_LEN], b[RAMDISK_FNAME_LEN];
    long rc = at_resolve(from_dir, from, a, UNVEIL_R | UNVEIL_W | UNVEIL_C);
    if (!rc) rc = at_resolve(to_dir, to, b, UNVEIL_W | UNVEIL_C);
    return rc ? rc : fs_rename(a, b);
}

static long sys_chdir(long upath) {
    char resolved[RAMDISK_FNAME_LEN];
    unsigned n;
    long rc = at_resolve(AT_FDCWD, upath, resolved, UNVEIL_R);
    if (rc) return rc;
    if (!fs_is_dir(resolved)) return E_NOENT;
    n = (unsigned)kstrlen(resolved);
    while (n && resolved[n - 1] == '/') resolved[--n] = 0;
    if (n + 2U > RAMDISK_FNAME_LEN) return E_NAMETOOLONG;
    fs_cwd[0] = '/';
    kstrcpy(fs_cwd + 1, resolved);
    port_cwd_changed();
    return 0;
}

static long sys_getcwd(long buf, long size) {
    unsigned long n = kstrlen(fs_cwd) + 1UL;
    if (size < 0 || (unsigned long)size < n) return E_RANGE;
    if (!user_write_ok((unsigned long)buf, n)) return EFAULT;
    kmemcpy((void *)buf, fs_cwd, n);
    return (long)n;
}

static long sys_getdents64(long fd, long buf, long cap) {
    ufd_t *u = fd_slot(fd);
    if (!u) return E_BADF;
    if (!u->f || !u->f->is_dir) return E_NOTDIR;
    if (cap <= 0) return E_INVAL;
    if (cap > DENTS_MAX) cap = DENTS_MAX;
    if (!user_write_ok((unsigned long)buf, (unsigned long)cap)) return EFAULT;
    return kfile_getdents64(u->f, (char *)buf, (unsigned long)cap);
}

static long sys_ioctl(long fd, long req, long arg) {
    ufd_t *u = fd_slot(fd);
    if (socket_mine(fd)) return net_sys_ioctl(fd, req, arg);
    if (!u) return E_BADF;
    if (u->f) return E_NOTTY;
    if (req == TCGETS || req == TCGETS2) {
        const unsigned long bytes = req == TCGETS ? TERMIOS_BYTES : TERMIOS2_BYTES;
        const unsigned speed[2] = { TERMINAL_SPEED, TERMINAL_SPEED };
        if (!user_write_ok((unsigned long)arg, bytes)) return EFAULT;
        kmemset((void *)arg, 0, bytes);
        tty_get_attrs(&console_tty, (unsigned char *)arg);
        if (req == TCGETS2) kmemcpy((char *)arg + TERMIOS2_SPEED_AT, speed, sizeof(speed));
        return 0;
    }
    if ((req >= TCSETS && req <= TCSETSF) || (req >= TCSETS2 && req <= TCSETSF2)) {
        SANITIZE_RANGE(arg, TERMIOS_BYTES);
        tty_set_attrs(&console_tty, (const unsigned char *)arg);
        if (req == TCSETSF || req == TCSETSF2) tty_reset_input(&console_tty);
        return 0;
    }
    if (req == TIOCGWINSZ) {
        unsigned short ws[4] = { (unsigned short)term_rows, (unsigned short)term_cols, 0, 0 };
        if (!user_write_ok((unsigned long)arg, sizeof(ws))) return EFAULT;
        kmemcpy((void *)arg, ws, sizeof(ws));
        return 0;
    }
    return E_NOTTY;
}

static long sys_fcntl(long fd, long cmd, long arg) {
    ufd_t *u = fd_slot(fd);
    if (socket_mine(fd)) return net_sys_fcntl(fd, cmd, arg);
    if (!u) return E_BADF;
    if (cmd == F_DUPFD || cmd == F_DUPFD_CLOEXEC) {
        long to = fd_dup_from(fd, arg);
        if (to >= 0) ufd[to].cloexec = cmd == F_DUPFD_CLOEXEC;
        return to;
    }
    if (cmd == F_GETFD) return u->cloexec;
    if (cmd == F_SETFD) {
        u->cloexec = (arg & FD_CLOEXEC) != 0;
        return 0;
    }
    if (cmd == F_SETFL) {
        if (u->f) u->f->nonblock = (arg & O_NONBLOCK) != 0;
        return 0;
    }
    if (cmd == F_GETFL) {
        if (!u->f || u->f->is_eventfd) return O_RDWR | (u->f && u->f->nonblock ? O_NONBLOCK : 0);
        return ((u->f->is_pipe ? u->f->pipe_write : u->f->mode) ? O_WRONLY : 0) | (u->f->nonblock ? O_NONBLOCK : 0);
    }
    return E_INVAL;
}

/** Docstring: Anonymous memory, or a private copy of a file's bytes: shared
 * file mappings do not exist here and are refused. */
static long sys_mmap(long addr, long len, long prot, long flags, long fd, long off) {
    long base;
    ufd_t *u;
    unsigned char *chunk;
    unsigned long done = 0, old;
    if (len <= 0 || (off & (long)(UPAGE - 1UL))) return E_INVAL;
    if (!(flags & MAP_ANONYMOUS)) {
        u = fd_slot(fd);
        if (!u || !u->f || u->f->is_dir || u->f->is_pipe || u->f->is_eventfd || u->f->mode != 0) return E_BADF;
        if ((flags & 3) != 2 && (prot & (long)UPROT_WRITE)) return E_ACCES;
    }
    base = port_user_map((unsigned long)addr, (unsigned long)len, (unsigned)prot & 7u,
                          (flags & MAP_FIXED) != 0);
    if (base < 0 || (flags & MAP_ANONYMOUS)) return base;
    u = fd_slot(fd);
    chunk = kmalloc(UPAGE);
    if (!chunk) {
        port_user_unmap((unsigned long)base, (unsigned long)len);
        return E_NOMEM;
    }
    old = (unsigned long)kftell(u->f);
    if (kfseek(u->f, off, 0) == 0)
        while (done < (unsigned long)len) {
            unsigned long want = (unsigned long)len - done, n;
            if (want > UPAGE) want = UPAGE;
            n = kfread(chunk, 1, want, u->f);
            if (n == 0 || !port_user_poke((unsigned long)base + done, chunk, n)) break;
            done += n;
        }
    kfseek(u->f, (long)old, 0);
    kfree(chunk);
    port_user_mark_file((unsigned long)base);
    return base;
}

static long put_time(long out, unsigned long us, unsigned long unit) {
    unsigned long t[2] = { us / US_PER_S, (us % US_PER_S) * unit };
    if (!user_write_ok((unsigned long)out, sizeof(t))) return EFAULT;
    kmemcpy((void *)out, t, sizeof(t));
    return 0;
}

static long sys_clock_gettime(long clock, long out) {
    if (clock < 0 || clock > CLOCK_MAX) return E_INVAL;
    return put_time(out, clock == CLOCK_REALTIME || clock == CLOCK_REALTIME_COARSE
                             ? wall_us_now() : ktime_us(), NS_PER_US);
}

/** Docstring: Sleep on the tick; Ctrl+C ends the program from here too. */
static long sys_nanosleep(long ureq) {
    const unsigned long *req = (const unsigned long *)ureq;
    unsigned long start = ktime_us(), us;
    SANITIZE_RANGE(ureq, 16);
    if (req[0] > (unsigned long)-1 / US_PER_S / 2UL || req[1] >= US_PER_S * NS_PER_US) return E_INVAL;
    us = req[0] * US_PER_S + req[1] / NS_PER_US;
    while (ktime_us() - start < us) {
        yield();
        port_check_interrupt();
        if (port_task_alone() && ktime_us() - start < us && us - (ktime_us() - start) > US_PER_S / 100UL)
            arch_halt();
    }
    return 0;
}

static long sys_uname(long out) {
    static const char *const field[6] = { "Linux", "minios", "6.1.0-minios", "#1 MiniOS", PORT_UTS_MACHINE, "(none)" };
    char *u = (char *)out;
    int i;
    if (!user_write_ok((unsigned long)out, 6UL * UTS_FIELD)) return EFAULT;
    kmemset(u, 0, 6UL * UTS_FIELD);
    for (i = 0; i < 6; i++) kstrcpy(u + i * UTS_FIELD, field[i]);
    return 0;
}

/** Docstring: Random bytes from hardware only. A machine without a source
 * answers "try again": a program then fails instead of making guessable keys. */
static long sys_getrandom(long out, long len) {
    if (len < 0) return E_INVAL;
    if (!user_write_ok((unsigned long)out, (unsigned long)len)) return EFAULT;
    return port_entropy((void *)out, (unsigned long)len) ? len : E_AGAIN;
}

/** Docstring: Show the back buffer the program names. Its pages are given
 * before the compositor reads them. */
static long native_present(const unsigned long *a) {
    unsigned long from, len;
    switch (a[0]) {
    case MINIOS_GFX_BUF_GAME: from = MINIOS_DOOM_BACKBUF_ADDR; len = GAME_BUFFER_BYTES; break;
    case MINIOS_GFX_BUF_NK: from = MINIOS_NK_BACKBUF_ADDR; len = MINIOS_NK_W * MINIOS_NK_H; break;
    case MINIOS_GFX_BUF_NK_RGB: from = MINIOS_NK_RGB_ADDR; len = MINIOS_NK_RGB_BYTES; break;
    case MINIOS_GFX_BUF_XRGB: from = MINIOS_GFX_XRGB_ADDR; len = gfx_xrgb_bytes; break;
    default: return E_INVAL;
    }
    if (len && !user_range_ok(from, len)) return E_NOMEM;
    if (a[1] && !user_write_ok(a[1], (a[0] == MINIOS_GFX_BUF_XRGB ? MINIOS_GFX_VIEW_WORDS : 2UL) * sizeof(int)))
        return EFAULT;
    return sys_minios_gfx_present((long)a[0], (long)a[1], (long)a[2], (long)a[3], (long)a[4], 0);
}

/** Docstring: Copy a program's argument vector. The result is one block, 0
 * when it is not valid or too long. */
static char **spawn_args(long argc, unsigned long uargv) {
    char **out, *text;
    unsigned long used = 0;
    long i;
    if (argc < 1 || argc > SPAWN_ARGS_MAX || !user_range_ok(uargv, (unsigned long)argc * sizeof(char *))) return 0;
    out = kmalloc(((unsigned long)argc + 1UL) * sizeof(char *) + SPAWN_TEXT_MAX);
    if (!out) return 0;
    text = (char *)(out + argc + 1);
    for (i = 0; i < argc; i++) {
        const char *word = ((const char *const *)uargv)[i];
        unsigned long n;
        if (!user_str_ok((unsigned long)word, SPAWN_TEXT_MAX) ||
            (n = kstrlen(word) + 1UL) > SPAWN_TEXT_MAX - used) {
            kfree(out);
            return 0;
        }
        kmemcpy(text + used, word, n);
        out[i] = text + used;
        used += n;
    }
    out[argc] = 0;
    return out;
}

/** Docstring: Run another program and wait for it: (path, output file or 0,
 * argc, argv). Returns its exit code. */
/** Docstring: Check a kernel copy of a program's path against unveil. */
static long name_check(const char *path, unsigned want) {
    char resolved[RAMDISK_FNAME_LEN];
    return fs_resolve(path, resolved, sizeof(resolved)) ? unveil_check(resolved, want) : E_NAMETOOLONG;
}

static long native_spawn(const unsigned long *a) {
    char path[RAMDISK_FNAME_LEN], redirect[RAMDISK_FNAME_LEN];
    unsigned char *data = 0;
    unsigned size = 0;
    char **argv;
    int pid = EFAULT;
    SANITIZE_STR(a[0], RAMDISK_FNAME_LEN);
    kstrcpy(path, (const char *)a[0]);
    redirect[0] = 0;
    if (a[1]) {
        SANITIZE_STR(a[1], RAMDISK_FNAME_LEN);
        kstrcpy(redirect, (const char *)a[1]);
    }
    if (name_check(path, UNVEIL_X) || (redirect[0] && name_check(redirect, UNVEIL_W | UNVEIL_C))) return EFAULT;
    argv = spawn_args((long)a[2], a[3]);
    if (!argv) return EFAULT;
    if (!shell_read_elf_bytes(path, &data, &size)) {
        if (size >= sizeof(Elf64_Ehdr) && data[0] == 0x7F && data[1] == 'E')
            pid = proc_spawn_elf(path, data, size, (int)a[2], argv);
        kfree(data);
    }
    kfree(argv);
    return pid < 0 ? pid : port_task_wait(pid, redirect);
}

/** Docstring: Copy a list that ends in a null pointer. An empty one, or none,
 * gives a list with no words. */
static char **exec_args(unsigned long list, int *count) {
    long n = 0;
    char **out;
    if (list)
        for (;; n++) {
            if (n > SPAWN_ARGS_MAX || !user_range_ok(list + (unsigned long)n * sizeof(char *), sizeof(char *))) return 0;
            if (!((const char *const *)list)[n]) break;
        }
    *count = (int)n;
    if (n) return spawn_args(n, list);
    out = kmalloc(sizeof(char *));
    if (out) out[0] = 0;
    return out;
}

static long sys_execve(port_frame_t *fr) {
    char path[RAMDISK_FNAME_LEN];
    char **argv, **envp;
    int argc = 0, envc = 0;
    long rc = EFAULT;
    SANITIZE_STR(PORT_ARGS(fr)[0], RAMDISK_FNAME_LEN);
    kstrcpy(path, (const char *)PORT_ARGS(fr)[0]);
    rc = name_check(kstrcmp(path, "/proc/self/exe") == 0 ? port_exe_path() : path, UNVEIL_X);
    if (rc) return rc;
    rc = EFAULT;
    argv = exec_args(PORT_ARGS(fr)[1], &argc);
    envp = exec_args(PORT_ARGS(fr)[2], &envc);
    if (argv && envp) rc = argc ? port_exec(fr, path, argc, argv, envp) : E_INVAL;
    kfree(argv);
    kfree(envp);
    return rc;
}

static long sys_clone(const port_frame_t *fr) {
    const unsigned long *a = PORT_ARGS(fr);
    if ((a[0] & CLONE_PARENT_TID) && !user_write_ok(a[2], sizeof(int))) return EFAULT;
    if ((a[0] & CLONE_CHILD_TID) && !user_write_ok(a[4], sizeof(int))) return EFAULT;
    return port_clone(fr, a[0], a[1], a[2], a[3], a[4]);
}

static long sys_wait4(long pid, long out, long options) {
    int status = 0;
    long got;
    if (out && !user_write_ok((unsigned long)out, sizeof(status))) return EFAULT;
    got = port_wait4(pid, &status, options);
    if (got > 0 && out) kmemcpy((void *)out, &status, sizeof(status));
    return got;
}

/** Docstring: tkill and tgkill: a signal to one thread. Without handlers that
 * can only be the caller ending the program (abort). */
static long thread_kill(long tid, long sig) {
    if (sig == 0) return 0;
    if (tid != port_thread_id()) return -1;
    return port_kill(port_group_pid(), sig);
}

static long sys_setpgid(long pid, long pgid) {
    int target = pid <= 1 ? (pid ? 0 : current_pid) : (int)pid;
    return do_setpgid(target, pgid ? (int)pgid : target);
}

/** Docstring: Graphics mode belongs to one program at a time. */
static long native_graphics(long on) {
    if (on && !port_graphics_claim()) {
        kprintf("%s: another graphics program is open\n", procs[current_pid].name);
        port_user_exit(1);
    }
    return sys_minios_vga_mode(on, 0, 0, 0, 0, 0);
}

/** Docstring: MiniOS's own calls (progs/minios_call.h), without the base. */
static long native_call(long nr, const unsigned long *a) {
    static const struct {
        long nr;
        long (*fn)(long, long, long, long, long, long);
    } table[] = {
        { MINIOS_SYS_TIME, sys_minios_time }, { MINIOS_SYS_KBD, sys_minios_kbd },
        { MINIOS_SYS_PALETTE, sys_minios_palette }, { MINIOS_SYS_KBD_RAW, sys_minios_kbd_raw },
        { MINIOS_SYS_FB_INFO, sys_minios_fb_info },
        { MINIOS_SYS_MOUSE, sys_minios_mouse }, { MINIOS_SYS_GFX_SET_TITLE, sys_minios_gfx_title },
        { MINIOS_SYS_GFX_ZOOM, sys_minios_gfx_zoom }, { MINIOS_SYS_MINFO, sys_minios_minfo },
        { MINIOS_SYS_DIR_LIST, sys_minios_dir_list }, { MINIOS_SYS_CLIP_SET, sys_minios_clip_set },
        { MINIOS_SYS_CLIP_GET, sys_minios_clip_get }, { MINIOS_SYS_SETTING, sys_minios_setting },
        { MINIOS_SYS_DNS, sys_minios_dns }, { MINIOS_SYS_RTC, sys_minios_rtc },
        { MINIOS_SYS_PCSPK_VOL, sys_minios_pcspk_vol }, { MINIOS_SYS_GETC_RAW, sys_minios_getc_raw },
    };
    unsigned i;
    if (nr == MINIOS_SYS_GFX_PRESENT) return native_present(a);
    if (nr == MINIOS_SYS_VGA_MODE) return native_graphics((long)a[0]);
    if (nr == MINIOS_SYS_SPAWN) return native_spawn(a);
    if (nr == MINIOS_SYS_PLEDGE) return sys_pledge((long)a[0], (long)a[1]);
    if (nr == MINIOS_SYS_UNVEIL) return sys_unveil((long)a[0], (long)a[1]);
    if (nr == MINIOS_SYS_GETPID) return port_group_pid();
    if (nr == MINIOS_SYS_SCHED_YIELD) return yield(), 0;
    for (i = 0; i < sizeof(table) / sizeof(table[0]); i++)
        if (table[i].nr == nr) return table[i].fn((long)a[0], (long)a[1], (long)a[2], (long)a[3], (long)a[4], 0);
    return E_NOSYS;
}

static long sys_prlimit(long which, long fresh, long old) {
    unsigned long v[2];
    if (fresh) {
        const unsigned long *limit = (const unsigned long *)fresh;
        SANITIZE_RANGE(fresh, sizeof(v));
        if (limit[0] > limit[1]) return E_INVAL;
        if (which == RLIMIT_DATA) port_user_data_max(limit[0] == ~0UL ? 0 : limit[0] ? limit[0] : 1UL);
        else if (which != RLIMIT_CORE) return -1;
    }
    if (!old) return 0;
    v[0] = v[1] = which == RLIMIT_STACK ? RLIMIT_STACK_BYTES : which == RLIMIT_NOFILE ? UFD_MAX : ~0UL;
    if (!user_write_ok((unsigned long)old, sizeof(v))) return EFAULT;
    kmemcpy((void *)old, v, sizeof(v));
    return 0;
}

static long sys_close_range(unsigned long first, unsigned long last, long flags) {
    unsigned long fd;
    if (first > last || (flags & ~(long)CLOSE_RANGE_CLOEXEC)) return E_INVAL;
    for (fd = first; fd <= last && fd < NET_FD_BASE + SOCKETS; fd++) {
        if (!fd_slot((long)fd) && !socket_mine((long)fd)) continue;
        if (flags) sys_fcntl((long)fd, F_SETFD, FD_CLOEXEC);
        else fd_close((long)fd);
    }
    return 0;
}

/** Docstring: One processor. */
static long sys_getaffinity(long size, long out) {
    unsigned long mask = 1;
    if (size < (long)sizeof(mask)) return E_INVAL;
    if (!user_write_ok((unsigned long)out, sizeof(mask))) return EFAULT;
    kmemcpy((void *)out, &mask, sizeof(mask));
    return (long)sizeof(mask);
}

/** Docstring: There are no symbolic links; /proc/self/exe reads like one. */
static long sys_readlinkat(long dirfd, long upath, long out, long cap) {
    char resolved[RAMDISK_FNAME_LEN];
    unsigned char st[STAT_BYTES];
    long rc = at_resolve(dirfd, upath, resolved, 0);
    if (rc) return rc;
    if (kstrcmp((const char *)upath, "/proc/self/exe") == 0) {
        long n = (long)kstrlen(port_exe_path());
        if (cap <= 0) return E_INVAL;
        if (n > cap) n = cap;
        if (!user_write_ok((unsigned long)out, (unsigned long)n)) return EFAULT;
        kmemcpy((void *)out, port_exe_path(), (unsigned long)n);
        return n;
    }
    rc = stat_path(resolved, st);
    return rc ? rc : E_INVAL;
}

/** Docstring: The shared code checks that the sets can be read; the answer is
 * written into them too. */
static long sys_pselect6(const unsigned long *a) {
    unsigned long bytes = (a[0] + 7UL) / 8UL;
    int i;
    if (a[0] > SELECT_FD_SETSIZE) return E_INVAL;
    for (i = 1; i <= 3; i++)
        if (a[i] && bytes && !user_write_ok(a[i], bytes)) return EFAULT;
    return select_common((long)a[0], (long)a[1], (long)a[2], (long)a[3], (long)a[4], 1);
}

/** Docstring: Readiness of a descriptor for net_sys_poll. */
int kfd_poll_revents(int fd) {
    ufd_t *u = fd_slot(fd);
    if (!u) return POLL_NVAL;
    if (u->f && u->f->is_epoll) return epoll_poll_revents(u->f);
    if (u->f && u->f->is_pidfd) {
        proc_t *tp = proc_get(u->f->pidfd_pid);
        return (!tp || tp->state == PROC_ZOMBIE) ? (POLL_IN | 0x10) : 0;
    }
    if (u->f) return kfile_revents(u->f);
    return POLL_OUT | (tty_ready(&console_tty) || console_peek() >= 0 ? POLL_IN : 0);
}

static long sys_socket_call(long nr, const unsigned long *a) {
    if (nr == 199) {
        long rc;
        if (!user_write_ok(a[3], 2 * sizeof(int))) return EFAULT;
        rc = net_sys_unix_socketpair((long)a[0], (long)a[1], (long)a[2], (long)a[3]);
        if (rc == 0) {
            socket_take(((const int *)a[3])[0]);
            socket_take(((const int *)a[3])[1]);
        }
        return rc;
    }
    if (nr != 198 && !socket_mine((long)a[0])) return E_BADF;
    switch (nr) {
    case 198: return socket_take(net_sys_socket((long)a[0], (long)a[1], (long)a[2]));
    case 200: SANITIZE_RANGE(a[1], 16); return net_sys_bind((long)a[0], (long)a[1], (long)a[2]);
    case 201: return net_sys_listen((long)a[0], (long)a[1]);
    case 202:
        if (a[1] && (!user_write_ok(a[1], 16) || !user_write_ok(a[2], 4))) return EFAULT;
        return socket_take(net_sys_accept((long)a[0], (long)a[1], (long)a[2]));
    case 203: SANITIZE_RANGE(a[1], 16); return net_sys_connect((long)a[0], (long)a[1], (long)a[2]);
    case 204:
    case 205:
        if (!user_write_ok(a[1], 16) || !user_write_ok(a[2], 4)) return EFAULT;
        return nr == 204 ? net_sys_getsockname((long)a[0], (long)a[1], (long)a[2])
                         : net_sys_getpeername((long)a[0], (long)a[1], (long)a[2]);
    case 206:
        SANITIZE_RANGE(a[1], a[2]);
        if (a[4]) SANITIZE_RANGE(a[4], 16);
        return net_sys_sendto((long)a[0], (long)a[1], (long)a[2], (long)a[3], (long)a[4], (long)a[5]);
    case 207:
        if (!user_write_ok(a[1], a[2])) return EFAULT;
        if (a[4] && (!user_write_ok(a[4], 16) || !user_write_ok(a[5], 4))) return EFAULT;
        return net_sys_recvfrom((long)a[0], (long)a[1], (long)a[2], (long)a[3], (long)a[4], (long)a[5]);
    case 208:
        if (a[4]) SANITIZE_RANGE(a[3], a[4]);
        return net_sys_setsockopt((long)a[0], (long)a[1], (long)a[2], (long)a[3], (long)a[4]);
    case 209:
        if (!user_write_ok(a[4], 4) || !user_write_ok(a[3], *(const unsigned *)a[4])) return EFAULT;
        return net_sys_getsockopt((long)a[0], (long)a[1], (long)a[2], (long)a[3], (long)a[4]);
    case 242: {
        long rc;
        if (a[1] && (!user_write_ok(a[1], 16) || !user_write_ok(a[2], 4))) return EFAULT;
        rc = net_sys_accept4((long)a[0], (long)a[1], (long)a[2], (long)a[3]);
        return rc < 0 ? rc : socket_take(rc);
    }
    default: return net_sys_shutdown((long)a[0], (long)a[1]);
    }
}

long port_syscall(port_frame_t *fr) {
    const unsigned long *u = PORT_ARGS(fr);
    const long a0 = (long)u[0], a1 = (long)u[1], a2 = (long)u[2], a3 = (long)u[3];
    const long nr = (long)u[PORT_NR_ARG];
    const cred_t *cred = &procs[current_pid].cred;
    long verdict = 0, own = 0;
    if (proc_sec_filter(nr, a0, a1, a2, a3, (long)u[4], (long)u[5], &verdict)) return verdict;
    if (pledge_check(nr, a0, a1, a2, &verdict)) return verdict;
    if (port_own_call(nr, &own)) return own;
    if (nr >= MINIOS_PORT_CALL_BASE) return native_call(nr - MINIOS_PORT_CALL_BASE, u);
    if (nr >= 198 && nr <= 210) return sys_socket_call(nr, u);
    switch (nr) {
    case 11: return sys_listxattr(a0, a1, a2);
    case 17: return sys_getcwd(a0, a1);
    case 20: return sys_linux_epoll_create1(a0, 0, 0, 0, 0, 0);
    case 21: return sys_linux_epoll_ctl(a0, a1, a2, a3, 0, 0);
    case 22: return sys_linux_epoll_pwait(a0, a1, a2, a3, (long)u[4], (long)u[5]);
    case 43: return sys_statfs(a0, a1);
    case 44: return sys_fstatfs(a0, a1);
    case 46: return sys_ftruncate(a0, a1);
    case 54: return sys_fchownat(a0, a1, a2, a3, u[4]);
    case 67: return sys_pread64(a0, a1, a2, a3);
    case 68: return sys_pwrite64(a0, a1, a2, a3);
    case 23: return fd_dup_from(a0, 0);
    case 19: return sys_eventfd2(a0, a1);
    case 24: {
        long to = a0 == a1 ? E_INVAL : fd_share(a0, a1);
        if (to >= 0) ufd[to].cloexec = (a2 & O_CLOEXEC) != 0;
        return to;
    }
    case 25: return sys_fcntl(a0, a1, a2);
    case 29: return sys_ioctl(a0, a1, a2);
    case 34: return sys_mkdirat(a0, a1, a2);
    case 35: return sys_unlinkat(a0, a1, a2);
    case 38:
    case 276: return sys_renameat(a0, a1, a2, a3);
    case 48: return sys_faccessat2(a0, a1, a2, 0);
    case 439: return sys_faccessat2(a0, a1, a2, a3);
    case 49: return sys_chdir(a0);
    case 56: return sys_openat(a0, a1, a2);
    case 57: return fd_close(a0);
    case 59: return sys_pipe2(a0, a1);
    case 61: return sys_getdents64(a0, a1, a2);
    case 62: return sys_lseek(a0, a1, a2);
    case 63: return fd_read(a0, (char *)a1, a2);
    case 64: return fd_write(a0, (const char *)a1, a2);
    case 65: return fd_vector(a0, a1, a2, 0);
    case 66: return fd_vector(a0, a1, a2, 1);
    case 72: return sys_pselect6(u);
    case 73: {
        if (a1 < 0 || a1 > POLL_MAX) return E_INVAL;
        if (a1 && !user_write_ok(a0, (unsigned long)a1 * 8UL)) return EFAULT;
        if (u[3] && u[4] != 8) return E_INVAL;
        return sys_linux_ppoll(a0, a1, a2, a3, (long)u[4], 0);
    }
    case 78: return sys_readlinkat(a0, a1, a2, a3);
    case 79: return sys_newfstatat(a0, a1, a2, a3);
    case 80: return sys_fstat(a0, a1);
    case 88: return sys_utimensat(a0, a1, a2, a3);
    case 95: return sys_waitid(a0, a1, a2, a3);
    case 128: return sys_restart_syscall();
    case 132: return sys_sigaltstack(a0, a1);
    case 165: return sys_getrusage(a0, a1);
    case 179: return sys_sysinfo(a0);
    case 93: port_task_exit((int)(a0 & 0xFF), 0);
    case 94: port_task_exit((int)(a0 & 0xFF), 1);
    case 96: port_clear_tid(u[0]); return port_thread_id();
    case 98: return port_futex(u);
    case 101: return sys_nanosleep(a0);
    case 115: return sys_nanosleep(a2);
    case 113: return sys_clock_gettime(a0, a1);
    case 123: return sys_getaffinity(a1, a2);
    case 124: yield(); return 0;
    case 129: return port_kill(a0, a1);
    case 130: return thread_kill(a0, a1);
    case 131: return thread_kill(a1, a2);
    case 134:
    case 135: return 0;
    case 154: return sys_setpgid(a0, a1);
    case 155: return procs[current_pid].pgid ? procs[current_pid].pgid : 1;
    case 157: return do_setpgid(current_pid, current_pid) ? -1 : port_group_pid();
    case 167: return proc_sec_prctl(a0, a1, a2, a3, (long)u[4]);
    case 160: return sys_uname(a0);
    case 169: return a0 ? put_time(a0, wall_us_now(), 1UL) : 0;
    case 172: return port_group_pid();
    case 178: return port_thread_id();
    case 173: return port_parent_pid();
    case 174: return (long)cred->uid;
    case 175: return (long)cred->euid;
    case 176: return (long)cred->gid;
    case 177: return (long)cred->egid;
    case 214: return port_user_brk((unsigned long)a0);
    case 215: return port_user_unmap((unsigned long)a0, (unsigned long)a1);
    case 220: return sys_clone(fr);
    case 221: return sys_execve(fr);
    case 222: return sys_mmap(a0, a1, a2, a3, (long)u[4], (long)u[5]);
    case 226: return port_user_protect((unsigned long)a0, (unsigned long)a1, (unsigned)a2 & 7u);
    case 233: return a2 == MADV_DONTNEED ? port_user_discard(u[0], u[1]) : 0;
    case 260: return sys_wait4(a0, a1, a2);
    case 261: return sys_prlimit(a1, a2, a3);
    case 277: return proc_sec_seccomp(a0, a1, a2);
    case 436: return sys_close_range(u[0], u[1], a2);
    case 278: return sys_getrandom(a0, a1);
    case 212:
        if (!socket_mine(a0)) return E_BADF;
        if (!user_write_ok(a1, NET_MSGHDR_LEN)) return EFAULT;
        return net_sys_recvmsg(a0, a1, a2);
    case 223: return sys_fadvise64(a0, a1, a2, a3);
    case 228: return sys_mlock(a0, a1);
    case 242: return sys_socket_call(242, u);
    case 285: return sys_copy_file_range(u);
    case 291: return sys_statx(a0, a1, a2, a3, u[4]);
    case 424: return sys_pidfd_send_signal(a0, a1, a2, a3);
    case 434: return sys_pidfd_open(a0, a1);
    default: return E_NOSYS;
    }
}
