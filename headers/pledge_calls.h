/** Docstring: pledge_calls.h -- which promise each system call needs, for the
 * numbers of the architecture being compiled. Included by kernel/pledge.c.
 *
 * A row lists promises of which any one is enough; PLEDGE_ALWAYS needs none.
 * readlink is stdio: there are no symbolic links, so it only tells a program its
 * own name (/proc/self/exe), which a static glibc asks before main.
 * Calls whose arguments matter are refined in pledge.c. A number without a row
 * is refused to every pledged program.
 */
#ifndef PLEDGE_CALLS_H
#define PLEDGE_CALLS_H

#include "minios_abi.h"

typedef struct {
    int         nr;
    unsigned    any;
    const char *name;
} pledge_call_t;

#if defined(__x86_64__)
#define NATIVE(n) (n)
#else
#define NATIVE(n) (MINIOS_PORT_CALL_BASE + (n))
#endif

#define P_SOCKET (P_INET | P_UNIX)

static const pledge_call_t pledge_calls[] = {
#if defined(__x86_64__)
    { 0, P_STDIO, "read" }, { 1, P_STDIO, "write" },
    { 2, P_RPATH | P_WPATH | P_CPATH, "open" }, { 3, P_STDIO, "close" },
    { 4, P_RPATH, "stat" }, { 5, P_STDIO, "fstat" }, { 7, P_STDIO, "poll" }, { 8, P_STDIO, "lseek" },
    { 9, P_STDIO, "mmap" }, { 10, P_STDIO, "mprotect" }, { 11, P_STDIO, "munmap" },
    { 12, P_STDIO, "brk" }, { 13, P_STDIO, "sigaction" }, { 14, P_STDIO, "sigprocmask" },
    { 15, PLEDGE_ALWAYS, "rt_sigreturn" }, { 16, P_STDIO, "ioctl" },
    { 17, P_STDIO, "pread64" }, { 18, P_STDIO, "pwrite64" },
    { 20, P_STDIO, "writev" }, { 21, P_RPATH, "access" }, { 22, P_STDIO, "pipe" },
    { 23, P_STDIO, "select" }, { 24, P_STDIO, "yield" }, { 25, P_STDIO, "mremap" },
    { 28, P_STDIO, "madvise" }, { 32, P_STDIO, "dup" }, { 33, P_STDIO, "dup2" },
    { 34, P_STDIO, "pause" }, { 35, P_STDIO, "nanosleep" }, { 39, P_STDIO, "getpid" },
    { 41, P_SOCKET, "socket" }, { 42, P_SOCKET, "connect" }, { 43, P_SOCKET, "accept" },
    { 44, P_STDIO | P_SOCKET, "sendto" }, { 45, P_STDIO | P_SOCKET, "recvfrom" },
    { 46, P_STDIO | P_SOCKET, "sendmsg" }, { 47, P_STDIO | P_SOCKET, "recvmsg" },
    { 48, P_STDIO | P_SOCKET, "shutdown" },
    { 49, P_SOCKET, "bind" }, { 50, P_SOCKET, "listen" },
    { 51, P_SOCKET, "getsockname" }, { 52, P_SOCKET, "getpeername" },
    { 53, P_STDIO | P_UNIX, "socketpair" }, { 54, P_SOCKET, "setsockopt" },
    { 55, P_STDIO | P_SOCKET, "getsockopt" }, { 56, P_PROC, "clone" },
    { 57, P_PROC, "fork" }, { 58, P_PROC, "vfork" }, { 59, P_EXEC, "execve" },
    { 60, PLEDGE_ALWAYS, "exit" }, { 61, P_PROC, "wait4" }, { 62, P_PROC, "kill" },
    { 63, P_STDIO, "uname" }, { 72, P_STDIO, "fcntl" }, { 73, P_STDIO, "flock" },
    { 74, P_STDIO, "fsync" }, { 75, P_STDIO, "fdatasync" }, { 77, P_STDIO, "ftruncate" },
    { 79, P_RPATH, "getcwd" }, { 80, P_RPATH, "chdir" },
    { 82, P_CPATH, "rename" }, { 83, P_CPATH, "mkdir" }, { 84, P_CPATH, "rmdir" },
    { 86, P_CPATH, "link" }, { 87, P_CPATH, "unlink" }, { 88, P_CPATH, "symlink" },
    { 89, P_STDIO | P_RPATH, "readlink" }, { 90, P_FATTR, "chmod" }, { 91, P_FATTR, "fchmod" },
    { 92, P_CHOWN, "chown" }, { 93, P_CHOWN, "fchown" }, { 94, P_CHOWN, "lchown" },
    { 95, P_STDIO, "umask" }, { 96, P_STDIO, "gettimeofday" },
    { 98, P_STDIO, "getrusage" }, { 99, P_STDIO, "sysinfo" },
    { 102, P_STDIO, "getuid" }, { 104, P_STDIO, "getgid" }, { 105, P_ID, "setuid" },
    { 125, P_STDIO, "capget" }, { 126, P_STDIO, "capset" },
    { 131, P_STDIO, "sigaltstack" },
    { 106, P_ID, "setgid" }, { 107, P_STDIO, "geteuid" }, { 108, P_STDIO, "getegid" },
    { 109, P_PROC, "setpgid" }, { 110, P_STDIO, "getppid" }, { 111, P_STDIO, "getpgrp" },
    { 112, P_PROC, "setsid" }, { 113, P_ID, "setreuid" }, { 114, P_ID, "setregid" },
    { 115, P_STDIO, "getgroups" }, { 116, P_ID, "setgroups" }, { 117, P_ID, "setresuid" },
    { 118, P_STDIO, "getresuid" }, { 119, P_ID, "setresgid" }, { 120, P_STDIO, "getresgid" },
    { 121, P_STDIO, "getpgid" }, { 122, P_ID, "setfsuid" }, { 123, P_ID, "setfsgid" },
    { 124, P_STDIO, "getsid" }, { 137, P_RPATH, "statfs" }, { 138, P_STDIO, "fstatfs" }, { 149, P_STDIO, "mlock" },
    { 157, P_STDIO, "prctl" }, { 158, P_STDIO, "arch_prctl" },
    { 186, P_STDIO, "gettid" }, { 194, P_RPATH, "listxattr" },
    { 201, P_STDIO, "time" }, { 202, P_STDIO, "futex" },
    { 204, P_STDIO, "sched_getaffinity" }, { 217, P_STDIO, "getdents64" },
    { 218, P_STDIO, "set_tid_address" }, { 219, P_STDIO, "restart_syscall" },
    { 221, P_STDIO, "fadvise64" }, { 228, P_STDIO, "clock_gettime" },
    { 229, P_STDIO, "clock_getres" }, { 230, P_STDIO, "clock_nanosleep" },
    { 231, PLEDGE_ALWAYS, "exit_group" }, { 232, P_STDIO, "epoll_wait" },
    { 233, P_STDIO, "epoll_ctl" }, { 234, P_PROC, "tgkill" },
    { 247, P_PROC, "waitid" }, { 257, P_RPATH | P_WPATH | P_CPATH, "openat" },
    { 260, P_CHOWN, "fchownat" }, { 262, P_RPATH, "newfstatat" },
    { 263, P_CPATH, "unlinkat" }, { 267, P_STDIO | P_RPATH, "readlinkat" },
    { 271, P_STDIO, "ppoll" }, { 280, P_FATTR, "utimensat" }, { 281, P_STDIO, "epoll_pwait" },
    { 269, P_RPATH, "faccessat" }, { 270, P_STDIO, "pselect6" },
    { 272, P_STDIO, "unshare" }, { 273, P_STDIO, "set_robust_list" },
    { 284, P_STDIO, "eventfd" }, { 288, P_SOCKET, "accept4" }, { 290, P_STDIO, "eventfd2" },
    { 291, P_STDIO, "epoll_create1" }, { 292, P_STDIO, "dup3" },
    { 293, P_STDIO, "pipe2" }, { 302, P_STDIO, "prlimit64" },
    { 307, P_STDIO | P_SOCKET, "sendmmsg" }, { 317, P_STDIO, "seccomp" },
    { 326, P_STDIO, "copy_file_range" },
    { 318, P_STDIO, "getrandom" }, { 332, P_RPATH, "statx" },
    { 334, P_STDIO, "rseq" }, { 424, P_PROC, "pidfd_send_signal" },
    { 434, P_PROC, "pidfd_open" }, { 435, P_STDIO, "clone3" }, { 436, P_STDIO, "close_range" },
    { 439, P_RPATH, "faccessat2" },
    { 444, P_STDIO, "landlock_create_ruleset" }, { 445, P_STDIO, "landlock_add_rule" },
    { 446, P_STDIO, "landlock_restrict_self" },
#else
    { 11, P_RPATH, "listxattr" }, { 17, P_RPATH, "getcwd" },
    { 19, P_STDIO, "eventfd2" }, { 20, P_STDIO, "epoll_create1" },
    { 21, P_STDIO, "epoll_ctl" }, { 22, P_STDIO, "epoll_pwait" },
    { 23, P_STDIO, "dup" },
    { 24, P_STDIO, "dup3" }, { 25, P_STDIO, "fcntl" }, { 29, P_STDIO, "ioctl" },
    { 34, P_CPATH, "mkdirat" }, { 35, P_CPATH, "unlinkat" }, { 38, P_CPATH, "renameat" },
    { 43, P_RPATH, "statfs" }, { 44, P_STDIO, "fstatfs" },
    { 46, P_STDIO, "ftruncate" },
    { 48, P_RPATH, "faccessat" }, { 49, P_RPATH, "chdir" },
    { 54, P_CHOWN, "fchownat" },
    { 56, P_RPATH | P_WPATH | P_CPATH, "openat" }, { 57, P_STDIO, "close" },
    { 59, P_STDIO, "pipe2" }, { 61, P_STDIO, "getdents64" }, { 62, P_STDIO, "lseek" },
    { 63, P_STDIO, "read" }, { 64, P_STDIO, "write" }, { 65, P_STDIO, "readv" },
    { 66, P_STDIO, "writev" }, { 67, P_STDIO, "pread64" }, { 68, P_STDIO, "pwrite64" },
    { 72, P_STDIO, "pselect6" }, { 73, P_STDIO, "ppoll" },
    { 88, P_FATTR, "utimensat" }, { 90, P_STDIO, "capget" }, { 91, P_STDIO, "capset" },
    { 95, P_PROC, "waitid" },
    { 78, P_STDIO | P_RPATH, "readlinkat" }, { 79, P_RPATH, "newfstatat" }, { 80, P_STDIO, "fstat" },
    { 93, PLEDGE_ALWAYS, "exit" }, { 94, PLEDGE_ALWAYS, "exit_group" },
    { 96, P_STDIO, "set_tid_address" }, { 98, P_STDIO, "futex" },
    { 99, P_STDIO, "set_robust_list" }, { 101, P_STDIO, "nanosleep" },
    { 113, P_STDIO, "clock_gettime" }, { 115, P_STDIO, "clock_nanosleep" },
    { 123, P_STDIO, "sched_getaffinity" }, { 124, P_STDIO, "sched_yield" },
    { 128, P_STDIO, "restart_syscall" }, { 129, P_PROC, "kill" },
    { 130, P_PROC, "tkill" }, { 131, P_PROC, "tgkill" },
    { 132, P_STDIO, "sigaltstack" }, { 165, P_STDIO, "getrusage" },
    { 179, P_STDIO, "sysinfo" },
    { 134, P_STDIO, "rt_sigaction" }, { 135, P_STDIO, "rt_sigprocmask" },
    { 154, P_PROC, "setpgid" }, { 155, P_STDIO, "getpgid" }, { 157, P_PROC, "setsid" },
    { 160, P_STDIO, "uname" }, { 167, P_STDIO, "prctl" }, { 169, P_STDIO, "gettimeofday" },
    { 172, P_STDIO, "getpid" }, { 173, P_STDIO, "getppid" }, { 174, P_STDIO, "getuid" },
    { 175, P_STDIO, "geteuid" }, { 176, P_STDIO, "getgid" }, { 177, P_STDIO, "getegid" },
    { 178, P_STDIO, "gettid" }, { 198, P_SOCKET, "socket" },
    { 199, P_STDIO | P_UNIX, "socketpair" }, { 200, P_SOCKET, "bind" },
    { 201, P_SOCKET, "listen" }, { 202, P_SOCKET, "accept" }, { 203, P_SOCKET, "connect" },
    { 204, P_SOCKET, "getsockname" }, { 205, P_SOCKET, "getpeername" },
    { 206, P_STDIO | P_SOCKET, "sendto" }, { 207, P_STDIO | P_SOCKET, "recvfrom" },
    { 208, P_SOCKET, "setsockopt" }, { 209, P_STDIO | P_SOCKET, "getsockopt" },
    { 210, P_STDIO | P_SOCKET, "shutdown" }, { 214, P_STDIO, "brk" },
    { 215, P_STDIO, "munmap" }, { 220, P_PROC, "clone" }, { 221, P_EXEC, "execve" },
    { 222, P_STDIO, "mmap" }, { 226, P_STDIO, "mprotect" }, { 233, P_STDIO, "madvise" },
    { 259, P_PROT_EXEC, "riscv_flush_icache" }, { 260, P_PROC, "wait4" },
    { 261, P_STDIO, "prlimit64" }, { 276, P_CPATH, "renameat2" }, { 277, P_STDIO, "seccomp" },
    { 258, P_STDIO, "riscv_hwprobe" },
    { 278, P_STDIO, "getrandom" }, { 285, P_STDIO, "copy_file_range" },
    { 291, P_RPATH, "statx" }, { 293, P_STDIO, "rseq" },
    { 424, P_PROC, "pidfd_send_signal" }, { 434, P_PROC, "pidfd_open" },
    { 435, P_STDIO, "clone3" },
    { 436, P_STDIO, "close_range" }, { 439, P_RPATH, "faccessat2" },
#endif
    { NATIVE(MINIOS_SYS_PLEDGE), PLEDGE_ALWAYS, "pledge" },
    { NATIVE(MINIOS_SYS_UNVEIL), P_UNVEIL, "unveil" },
    { NATIVE(MINIOS_SYS_DNS), P_DNS | P_INET, "dns" },
    { NATIVE(MINIOS_SYS_TIME), P_STDIO, "time" },
    { NATIVE(MINIOS_SYS_RTC), P_STDIO, "rtc" },
    { NATIVE(MINIOS_SYS_MINFO), P_STDIO, "minfo" },
    { NATIVE(MINIOS_SYS_LZ4_COMPRESS), P_STDIO, "lz4_compress" },
    { NATIVE(MINIOS_SYS_LZ4_DECOMPRESS), P_STDIO, "lz4_decompress" },
    { NATIVE(MINIOS_SYS_THREAD_SPAWN), P_STDIO, "thread_spawn" },
    { NATIVE(MINIOS_SYS_FUTEX_WAIT), P_STDIO, "futex_wait" },
    { NATIVE(MINIOS_SYS_FUTEX_WAKE), P_STDIO, "futex_wake" },
    { NATIVE(MINIOS_SYS_DIR_LIST), P_RPATH, "dir_list" },
    { NATIVE(MINIOS_SYS_SPAWN), P_EXEC, "spawn" },
    { NATIVE(MINIOS_SYS_CLONE), P_PROC, "clone" },
    { NATIVE(MINIOS_SYS_NICE), P_PROC, "nice" },
    { NATIVE(MINIOS_SYS_RLIMIT), P_PROC, "rlimit" },
    { NATIVE(MINIOS_SYS_KBD), P_VIDEO, "kbd" },
    { NATIVE(MINIOS_SYS_KBD_RAW), P_VIDEO, "kbd_raw" },
    { NATIVE(MINIOS_SYS_GETC_RAW), P_VIDEO | P_TTY, "getc_raw" },
    { NATIVE(MINIOS_SYS_MOUSE), P_VIDEO, "mouse" },
    { NATIVE(MINIOS_SYS_PALETTE), P_VIDEO, "palette" },
    { NATIVE(MINIOS_SYS_VGA_MODE), P_VIDEO, "vga_mode" },
    { NATIVE(MINIOS_SYS_FB_INFO), P_VIDEO, "fb_info" },
    { NATIVE(MINIOS_SYS_DOOM_FRAME), P_VIDEO, "doom_frame" },
    { NATIVE(MINIOS_SYS_NK_FRAME), P_VIDEO, "nk_frame" },
    { NATIVE(MINIOS_SYS_GFX_SET_TITLE), P_VIDEO, "gfx_title" },
    { NATIVE(MINIOS_SYS_GFX_PRESENT), P_VIDEO, "gfx_present" },
    { NATIVE(MINIOS_SYS_GFX_ZOOM), P_VIDEO, "gfx_zoom" },
    { NATIVE(MINIOS_SYS_CLIP_SET), P_VIDEO, "clip_set" },
    { NATIVE(MINIOS_SYS_CLIP_GET), P_VIDEO, "clip_get" },
    { NATIVE(MINIOS_SYS_PCSPK_INIT), P_AUDIO, "pcspk_init" },
    { NATIVE(MINIOS_SYS_PCSPK_TONE), P_AUDIO, "pcspk_tone" },
    { NATIVE(MINIOS_SYS_PCSPK_VOL), P_AUDIO, "pcspk_vol" },
    { NATIVE(MINIOS_SYS_SB16_OPEN), P_AUDIO, "sb16_open" },
    { NATIVE(MINIOS_SYS_SB16_SUBMIT), P_AUDIO, "sb16_submit" },
    { NATIVE(MINIOS_SYS_SB16_PUMP), P_AUDIO, "sb16_pump" },
    { NATIVE(MINIOS_SYS_SB16_STREAM_OPEN), P_AUDIO, "sb16_stream_open" },
    { NATIVE(MINIOS_SYS_SB16_STREAM_CLOSE), P_AUDIO, "sb16_stream_close" },
    { NATIVE(MINIOS_SYS_SB16_STREAM_SUBMIT), P_AUDIO, "sb16_stream_submit" },
    { NATIVE(MINIOS_SYS_SB16_STREAM_VOLUME), P_AUDIO, "sb16_stream_volume" },
    { NATIVE(MINIOS_SYS_PCM2_OPEN), P_AUDIO, "pcm2_open" },
    { NATIVE(MINIOS_SYS_PCM2_WRITE), P_AUDIO, "pcm2_write" },
    { NATIVE(MINIOS_SYS_PCM2_CLOSE), P_AUDIO, "pcm2_close" },
};

/* Calls judged by their arguments too. */
#if defined(__x86_64__)
#define NR_OPEN 2
#define NR_OPENAT 257
#define NR_MMAP 9
#define NR_MPROTECT 10
#define NR_IOCTL 16
#define NR_SOCKET 41
#define NR_CLONE 56
#define NR_KILL 62
#define NR_TGKILL 234
#define NR_TKILL (-1)
#else
#define NR_OPEN (-1)
#define NR_OPENAT 56
#define NR_MMAP 222
#define NR_MPROTECT 226
#define NR_IOCTL 29
#define NR_SOCKET 198
#define NR_CLONE 220
#define NR_KILL 129
#define NR_TGKILL 131
#define NR_TKILL 130
#endif

#endif
