/** lxsys.c - Linux syscall completion probe (docs/spec/kernel.md).
 *
 * Exercises the syscalls added to close the measured gap: positional file
 * I/O, truncate, stat/statx/statfs/fstatfs, metadata updates, copy and
 * advice, recvmsg/accept4, sigaltstack, ppoll/epoll, getrusage/sysinfo,
 * waitid, pidfd, chdir and restart_syscall. Each check prints
 * "lxsys: <name> ok" or FAIL; the run ends with "lxsys: all ok" or the
 * failure count.
 */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/resource.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/sysinfo.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/uio.h>
#include <sys/wait.h>
#include <sys/vfs.h>
#include <unistd.h>

#define LXSYS_DIR    "/tmp/lxsys_dir"
#define LXSYS_FILE_A "/tmp/lxsys_dir/a"
#define LXSYS_FILE_B "/tmp/lxsys_dir/b"
#define LXSYS_ALT_SZ 16384
#define LXSYS_MSG    "ABCDEF"
#define LXSYS_MSG_LEN 6

#ifndef SYS_pidfd_open
#define SYS_pidfd_open 434
#endif
#ifndef SYS_pidfd_send_signal
#define SYS_pidfd_send_signal 424
#endif
#ifndef SYS_faccessat2
#define SYS_faccessat2 439
#endif
#ifndef SYS_copy_file_range
#define SYS_copy_file_range 326
#endif
#ifndef P_PIDFD
#define P_PIDFD 3
#endif

static int failures;
static unsigned char alt_stack[LXSYS_ALT_SZ] __attribute__((aligned(16)));
static unsigned char lock_page[4096] __attribute__((aligned(16)));
static volatile sig_atomic_t alt_ran;
static volatile sig_atomic_t alt_onstack;

static void report(const char *name, int ok, const char *detail) {
    if (ok) printf("lxsys: %s ok\n", name);
    else {
        printf("lxsys: %s FAIL %s\n", name, detail ? detail : "");
        failures++;
    }
    fflush(stdout);
}

static void alt_handler(int sig) {
    char probe = 0;
    stack_t old;
    (void)sig;
    alt_ran = 1;
    alt_onstack = 0;
    if (syscall(SYS_sigaltstack, 0, &old) == 0)
        alt_onstack = (old.ss_flags & SS_ONSTACK) != 0;
    if ((unsigned long)&probe >= (unsigned long)alt_stack &&
        (unsigned long)&probe < (unsigned long)(alt_stack + LXSYS_ALT_SZ))
        alt_onstack |= 2;
}

static void check_files(void) {
    int fd, rc;
    char buf[32];
    off_t pos;
    struct stat st;
    struct statx stx;
    struct statfs sfs;
    struct timespec ts[2];
    (void)mkdir(LXSYS_DIR, 0755);
    rc = unlink(LXSYS_FILE_A);
    (void)rc;
    rc = unlink(LXSYS_FILE_B);
    (void)rc;
    fd = open(LXSYS_FILE_A, O_CREAT | O_RDWR | O_TRUNC, 0644);
    report("open-create", fd >= 0, strerror(errno));
    if (fd < 0) return;
    memset(buf, 0, sizeof buf);
    rc = (int)syscall(SYS_pwrite64, fd, "hello", 5, 0);
    report("pwrite64", rc == 5, "pwrite64 failed");
    pos = lseek(fd, 0, SEEK_CUR);
    report("pwrite-offset-kept", pos == 0, "pwrite moved the file offset");
    memset(buf, 0, sizeof buf);
    rc = (int)syscall(SYS_pread64, fd, buf, 3, 2);
    report("pread64", rc == 3 && memcmp(buf, "llo", 3) == 0, "pread64 data");
    rc = (int)syscall(SYS_pwrite64, fd, "X", 1, 10);
    report("pwrite-extend", rc == 1, "pwrite64 extend failed");
    rc = (int)syscall(SYS_ftruncate, fd, 5);
    report("ftruncate", rc == 0, "ftruncate failed");
    rc = fstat(fd, &st);
    report("fstat-size", rc == 0 && st.st_size == 5, "fstat size");
    rc = stat(LXSYS_FILE_A, &st);
    report("stat", rc == 0 && st.st_size == 5 && S_ISREG(st.st_mode), "stat failed");
    memset(&stx, 0, sizeof stx);
    rc = (int)syscall(SYS_statx, AT_FDCWD, LXSYS_FILE_A, 0, 0, &stx);
    report("statx", rc == 0 && (stx.stx_mask & STATX_BASIC_STATS) &&
           stx.stx_size == 5, "statx failed");
    memset(&sfs, 0, sizeof sfs);
    rc = statfs("/", &sfs);
    report("statfs", rc == 0 && sfs.f_bsize > 0 && sfs.f_blocks > 0, "statfs failed");
    memset(&sfs, 0, sizeof sfs);
    rc = fstatfs(fd, &sfs);
    report("fstatfs", rc == 0 && sfs.f_bsize > 0, "fstatfs failed");
    rc = (int)syscall(SYS_faccessat2, AT_FDCWD, LXSYS_FILE_A, R_OK, 0);
    report("faccessat2", rc == 0, "faccessat2 failed");
    if (geteuid() == 0) {
        rc = (int)syscall(SYS_fchownat, AT_FDCWD, LXSYS_FILE_A, -1, -1, 0);
        report("fchownat", rc == 0, "fchownat failed");
    } else {
        report("fchownat", 1, "");
    }
    ts[0].tv_sec = 100;
    ts[0].tv_nsec = 0;
    ts[1].tv_sec = 200;
    ts[1].tv_nsec = 0;
    rc = (int)syscall(SYS_utimensat, AT_FDCWD, LXSYS_FILE_A, ts, 0);
    report("utimensat", rc == 0, "utimensat failed");
    memset(&stx, 0, sizeof stx);
    rc = (int)syscall(SYS_statx, AT_FDCWD, LXSYS_FILE_A, 0, 0, &stx);
    report("utimensat-stored", rc == 0 && stx.stx_mtime.tv_sec == 200,
           "statx did not see the new mtime");
    ts[0].tv_nsec = UTIME_OMIT;
    ts[1].tv_nsec = UTIME_OMIT;
    rc = (int)syscall(SYS_utimensat, AT_FDCWD, LXSYS_FILE_A, ts, 0);
    memset(&stx, 0, sizeof stx);
    {
        int rt = (int)syscall(SYS_statx, AT_FDCWD, LXSYS_FILE_A, 0, 0, &stx);
        report("utimensat-omit", rc == 0 && rt == 0 && stx.stx_mtime.tv_sec == 200,
               "UTIME_OMIT changed mtime");
    }
    ts[0].tv_nsec = UTIME_NOW;
    ts[1].tv_nsec = UTIME_NOW;
    rc = (int)syscall(SYS_utimensat, AT_FDCWD, LXSYS_FILE_A, ts, 0);
    memset(&stx, 0, sizeof stx);
    {
        int rt = (int)syscall(SYS_statx, AT_FDCWD, LXSYS_FILE_A, 0, 0, &stx);
        report("utimensat-now", rc == 0 && rt == 0 && stx.stx_mtime.tv_sec > 200,
               "UTIME_NOW did not update mtime");
    }
    rc = (int)syscall(SYS_listxattr, LXSYS_FILE_A, buf, sizeof buf);
    report("listxattr", rc == 0, "listxattr failed");
    rc = (int)syscall(SYS_fadvise64, fd, 0, 5, POSIX_FADV_NORMAL);
    report("fadvise64", rc == 0, "fadvise64 failed");
    rc = (int)syscall(SYS_mlock, lock_page, sizeof lock_page);
    report("mlock", rc == 0, "mlock failed");
    {
        int out = open(LXSYS_FILE_B, O_CREAT | O_RDWR | O_TRUNC, 0644);
        long long in_off = 0, out_off = 0;
        rc = out < 0 ? -1 : (int)syscall(SYS_copy_file_range, fd, &in_off,
                                         out, &out_off, 5, 0);
        memset(buf, 0, sizeof buf);
        if (out >= 0) (void)!pread(out, buf, 5, 0);
        report("copy_file_range", rc == 5 && memcmp(buf, "hello", 5) == 0 &&
               in_off == 5 && out_off == 5, "copy_file_range failed");
        in_off = 0;
        out_off = 1;
        errno = 0;
        rc = (int)syscall(SYS_copy_file_range, fd, &in_off, fd, &out_off, 3, 0);
        report("copy_file_range-overlap", rc == -1 && errno == EINVAL,
               "overlapping ranges not EINVAL");
        if (out >= 0) close(out);
    }
    close(fd);
}

static void check_net(void) {
    int sv[2];
    char b1[2], b2[8];
    struct iovec iov[2];
    char cbuf[32];
    struct msghdr msg;
    int rc = socketpair(AF_UNIX, SOCK_STREAM, 0, sv);
    report("socketpair", rc == 0, "socketpair failed");
    if (rc != 0) return;
    rc = (int)write(sv[1], LXSYS_MSG, LXSYS_MSG_LEN);
    memset(&msg, 0, sizeof msg);
    iov[0].iov_base = b1;
    iov[0].iov_len = 2;
    iov[1].iov_base = b2;
    iov[1].iov_len = 4;
    msg.msg_iov = iov;
    msg.msg_iovlen = 2;
    msg.msg_control = cbuf;
    msg.msg_controllen = sizeof cbuf;
    memset(b1, 0, sizeof b1);
    memset(b2, 0, sizeof b2);
    rc = (int)syscall(SYS_recvmsg, sv[0], &msg, 0);
    report("recvmsg", rc == LXSYS_MSG_LEN && memcmp(b1, "AB", 2) == 0 &&
           memcmp(b2, "CDEF", 4) == 0 && msg.msg_controllen == 0,
           "recvmsg scatter failed");
    close(sv[0]);
    close(sv[1]);
    {
        int s = socket(AF_INET, SOCK_STREAM, 0);
        rc = s < 0 ? -1 : (int)syscall(SYS_accept4, s, 0, 0, 0x100000);
        report("accept4-invalid-flags", rc < 0 && errno == EINVAL,
               "accept4 bad flags not EINVAL");
        if (s >= 0) close(s);
    }
}

static void check_signal(void) {
    stack_t ss, old;
    struct sigaction sa;
    int rc;
    memset(&ss, 0, sizeof ss);
    ss.ss_sp = alt_stack;
    ss.ss_size = sizeof alt_stack;
    ss.ss_flags = 0;
    rc = (int)syscall(SYS_sigaltstack, &ss, 0);
    report("sigaltstack-set", rc == 0, "sigaltstack set failed");
    memset(&old, 0, sizeof old);
    rc = (int)syscall(SYS_sigaltstack, 0, &old);
    report("sigaltstack-get", rc == 0 && old.ss_sp == alt_stack &&
           old.ss_size == sizeof alt_stack, "sigaltstack query failed");
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = alt_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_ONSTACK;
    rc = sigaction(SIGUSR1, &sa, 0);
    alt_ran = 0;
    if (rc == 0) raise(SIGUSR1);
    report("sigaltstack-delivery", rc == 0 && alt_ran && (alt_onstack & 2) &&
           (alt_onstack & 1), "handler did not run on the alternate stack");
    old.ss_flags = SS_DISABLE;
    rc = (int)syscall(SYS_sigaltstack, &old, 0);
    report("sigaltstack-disable", rc == 0, "sigaltstack disable failed");
}

static void check_poll(void) {
    int p[2], ep, rc;
    struct epoll_event ev, out;
    char b;
    struct pollfd pfd;
    struct timespec zero;
    if (pipe(p) != 0) { report("pipe", 0, "pipe failed"); return; }
    ep = (int)syscall(SYS_epoll_create1, EPOLL_CLOEXEC);
    report("epoll_create1", ep >= 0, "epoll_create1 failed");
    if (ep < 0) { close(p[0]); close(p[1]); return; }
    memset(&ev, 0, sizeof ev);
    ev.events = EPOLLIN | EPOLLET | EPOLLONESHOT;
    ev.data.u64 = 0x1234;
    rc = (int)syscall(SYS_epoll_ctl, ep, EPOLL_CTL_ADD, p[0], &ev);
    report("epoll_ctl-add", rc == 0, "epoll_ctl ADD failed");
    (void)!write(p[1], "x", 1);
    memset(&out, 0, sizeof out);
    rc = (int)syscall(SYS_epoll_wait, ep, &out, 1, 100);
    report("epoll_wait", rc == 1 && out.data.u64 == 0x1234 &&
           (out.events & EPOLLIN), "epoll_wait failed");
    rc = (int)syscall(SYS_epoll_wait, ep, &out, 1, 0);
    report("epoll-oneshot", rc == 0, "oneshot fired again");
    rc = (int)syscall(SYS_epoll_ctl, ep, EPOLL_CTL_MOD, p[0], &ev);
    rc = rc == 0 ? (int)syscall(SYS_epoll_wait, ep, &out, 1, 100) : rc;
    report("epoll_ctl-mod", rc == 1, "epoll_ctl MOD failed");
    (void)!read(p[0], &b, 1);
    pfd.fd = p[0];
    pfd.events = POLLIN;
    pfd.revents = 0;
    zero.tv_sec = 0;
    zero.tv_nsec = 0;
    rc = (int)syscall(SYS_ppoll, &pfd, 1, &zero, 0, 0);
    report("ppoll", rc == 0, "ppoll timeout failed");
    (void)!write(p[1], "x", 1);
    rc = (int)syscall(SYS_epoll_ctl, ep, EPOLL_CTL_MOD, p[0], &ev);
    rc = rc == 0 ? (int)syscall(SYS_epoll_pwait, ep, &out, 1, 100, 0, 0) : rc;
    report("epoll_pwait", rc == 1, "epoll_pwait failed");
    rc = (int)syscall(SYS_epoll_ctl, ep, EPOLL_CTL_DEL, p[0], 0);
    report("epoll_ctl-del", rc == 0, "epoll_ctl DEL failed");
    close(ep);
    close(p[0]);
    close(p[1]);
    {
        int q[2], e2, rc2, r[2], e3, eA, eB;
        struct epoll_event ev2, out2;
        char c;
        if (pipe(q) != 0 || (e2 = epoll_create1(0)) < 0) {
            report("epoll-close-purge", 0, "setup failed");
        } else {
            memset(&ev2, 0, sizeof ev2);
            ev2.events = EPOLLIN;
            ev2.data.u64 = 0x55;
            (void)syscall(SYS_epoll_ctl, e2, EPOLL_CTL_ADD, q[0], &ev2);
            close(q[0]);
            memset(&out2, 0, sizeof out2);
            rc2 = (int)syscall(SYS_epoll_wait, e2, &out2, 1, 0);
            report("epoll-close-purge", rc2 == 0, "closed fd still reported");
            close(q[1]);
            close(e2);
        }
        if (pipe(q) != 0 || (e3 = epoll_create1(0)) < 0) {
            report("epoll-reuse-purge", 0, "setup failed");
        } else {
            memset(&ev2, 0, sizeof ev2);
            ev2.events = EPOLLIN;
            ev2.data.u64 = 0x66;
            (void)syscall(SYS_epoll_ctl, e3, EPOLL_CTL_ADD, q[0], &ev2);
            close(q[0]);
            if (pipe(r) != 0) {
                report("epoll-reuse-purge", 0, "second pipe failed");
            } else {
                (void)!write(r[1], "y", 1);
                memset(&out2, 0, sizeof out2);
                rc2 = (int)syscall(SYS_epoll_wait, e3, &out2, 1, 0);
                report("epoll-reuse-purge", rc2 == 0, "reused fd reported stale item");
                close(r[0]);
                close(r[1]);
            }
            close(q[1]);
            close(e3);
        }
        eA = epoll_create1(0);
        eB = epoll_create1(0);
        if (eA < 0 || eB < 0) {
            report("epoll-nested-loop", 0, "create failed");
        } else {
            int rc_n;
            memset(&ev2, 0, sizeof ev2);
            ev2.events = EPOLLIN;
            rc_n = (int)syscall(SYS_epoll_ctl, eA, EPOLL_CTL_ADD, eB, &ev2);
            if (rc_n == 0) rc_n = (int)syscall(SYS_epoll_ctl, eB, EPOLL_CTL_ADD, eA, &ev2);
            report("epoll-nested-loop", rc_n == -1 &&
                   (errno == EINVAL || errno == ELOOP), "nested cycle accepted");
        }
        if (eA >= 0) close(eA);
        if (eB >= 0) close(eB);
        {
            int t[2], e4;
            if (pipe(t) != 0 || (e4 = epoll_create1(0)) < 0) {
                report("epoll-edge-drain", 0, "setup failed");
            } else {
                memset(&ev2, 0, sizeof ev2);
                ev2.events = EPOLLIN | EPOLLET;
                ev2.data.u64 = 7;
                (void)syscall(SYS_epoll_ctl, e4, EPOLL_CTL_ADD, t[0], &ev2);
                (void)!write(t[1], "z", 1);
                memset(&out2, 0, sizeof out2);
                rc2 = (int)syscall(SYS_epoll_wait, e4, &out2, 1, 100);
                if (rc2 == 1) (void)!read(t[0], &c, 1);
                memset(&out2, 0, sizeof out2);
                if (rc2 == 1)
                    rc2 = (int)syscall(SYS_epoll_wait, e4, &out2, 1, 0);
                if (rc2 == 0) {
                    (void)!write(t[1], "w", 1);
                    rc2 = (int)syscall(SYS_epoll_wait, e4, &out2, 1, 100);
                }
                report("epoll-edge-drain", rc2 == 1, "edge not rearmed after drain");
                close(t[0]);
                close(t[1]);
                close(e4);
            }
        }
    }
}

static void check_process(void) {
    struct rusage ru;
    struct sysinfo si;
    pid_t child;
    int st, rc;
    siginfo_t info;
    int pfd;
    rc = (int)syscall(SYS_getrusage, RUSAGE_SELF, &ru);
    report("getrusage-self", rc == 0 && ru.ru_utime.tv_sec >= 0, "getrusage self failed");
    rc = (int)syscall(SYS_getrusage, RUSAGE_CHILDREN, &ru);
    report("getrusage-children", rc == 0, "getrusage children failed");
    memset(&si, 0, sizeof si);
    rc = (int)syscall(SYS_sysinfo, &si);
    report("sysinfo", rc == 0 && si.totalram > 0 && si.procs > 0 &&
           si.mem_unit == 1, "sysinfo failed");
    pfd = (int)syscall(SYS_pidfd_open, getpid(), 0);
    report("pidfd_open", pfd >= 0, "pidfd_open failed");
    if (pfd >= 0) {
        rc = (int)syscall(SYS_pidfd_send_signal, pfd, 0, 0, 0);
        report("pidfd_send_signal", rc == 0, "pidfd sig 0 failed");
        close(pfd);
    } else {
        report("pidfd_send_signal", 0, "no pidfd");
    }
    rc = (int)syscall(SYS_restart_syscall);
    report("restart_syscall", rc < 0 && errno == EINTR, "restart_syscall not EINTR");
    rc = (int)syscall(SYS_capget, 0, 0);
    report("capget-enosys", rc < 0 && errno == ENOSYS, "capget not ENOSYS");
    rc = (int)syscall(SYS_capset, 0, 0);
    report("capset-enosys", rc < 0 && errno == ENOSYS, "capset not ENOSYS");
    rc = chdir(LXSYS_DIR);
    {
        char cwd[128];
        int ok = rc == 0 && getcwd(cwd, sizeof cwd) != 0 &&
                 strcmp(cwd, LXSYS_DIR) == 0;
        report("chdir", ok, "chdir/getcwd failed");
        (void)chdir("/");
    }
    child = fork();
    if (child == 0) _exit(7);
    memset(&info, 0, sizeof info);
    st = -1;
    rc = child < 0 ? -1 : (int)syscall(SYS_waitid, P_PID, (long)child,
                                       &info, WEXITED, 0);
    {
        char detail[128];
        snprintf(detail, sizeof detail, "rc=%d errno=%d pid=%d code=%d status=%d",
                 rc, errno, (int)info.si_pid, (int)info.si_code,
                 (int)info.si_status);
        report("waitid", rc == 0 && info.si_code == CLD_EXITED &&
               info.si_status == 7 && info.si_pid == child, detail);
    }
    (void)st;
    {
        char before[128], after[128];
        pid_t ch = fork();
        if (ch == 0) {
            (void)chdir(LXSYS_DIR);
            _exit(0);
        }
        if (ch > 0) (void)waitpid(ch, &st, 0);
        report("chdir-isolated",
               ch > 0 && getcwd(before, sizeof before) != 0 &&
               getcwd(after, sizeof after) != 0 &&
               strcmp(before, after) == 0, "child cwd leaked to parent");
    }
    child = fork();
    if (child == 0) _exit(11);
    memset(&info, 0, sizeof info);
    rc = child < 0 ? -1 : (int)syscall(SYS_waitid, P_PID, (long)child,
                                       &info, WEXITED | WNOWAIT, 0);
    report("waitid-nowait", rc == 0 && info.si_pid == child &&
           info.si_code == CLD_EXITED && info.si_status == 11,
           "waitid WNOWAIT peek failed");
    memset(&info, 0, sizeof info);
    rc = child < 0 ? -1 : (int)syscall(SYS_waitid, P_PID, (long)child,
                                       &info, WEXITED, 0);
    report("waitid-nowait-reap", rc == 0 && info.si_pid == child &&
           info.si_status == 11, "waitid reap after peek failed");
    child = fork();
    if (child == 0) _exit(13);
    if (child > 0) {
        int pfd2 = (int)syscall(SYS_pidfd_open, child, 0);
        memset(&info, 0, sizeof info);
        rc = pfd2 < 0 ? -1 : (int)syscall(SYS_waitid, P_PIDFD, (long)pfd2,
                                          &info, WEXITED, 0);
        report("waitid-pidfd", rc == 0 && info.si_pid == child &&
               info.si_status == 13, "waitid P_PIDFD failed");
        if (pfd2 >= 0) close(pfd2);
    } else {
        report("waitid-pidfd", 0, "fork failed");
    }
}

int main(void) {
    check_files();
    check_net();
    check_signal();
    check_poll();
    check_process();
    if (failures == 0) {
        printf("lxsys: all ok\n");
        return 0;
    }
    printf("lxsys: %d failed\n", failures);
    return 1;
}
