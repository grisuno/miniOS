/** Docstring: Self test of processes and threads for the device-tree ports, built
 * on the C library so that it asks for them the way real programs do.
 *
 *     portproc              run every check; exit code is the number of failures
 *     portproc threads N    N threads that never end (for kill and Ctrl+C)
 *     portproc MODE ...     what the checks run in a child
 */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <linux/audit.h>
#include <linux/filter.h>
#include <linux/seccomp.h>
#include <stddef.h>
#include <sys/eventfd.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#if defined(__riscv)
#define OWN_AUDIT_ARCH AUDIT_ARCH_RISCV64
#else
#define OWN_AUDIT_ARCH AUDIT_ARCH_AARCH64
#endif

#define THREADS 8
#define ROUNDS 2000
#define BIG_BYTES 300000
#define FORK_ROUNDS 40
#define EXIT_CHILD 5
#define SHORT_MS 30

extern char **environ;
static int failures;
static volatile int shared = 1;

static void check(int ok, const char *what) {
    printf("%s %s\n", ok ? "PASS" : "FAIL", what);
    fflush(stdout);
    if (!ok) failures++;
}

static int wait_for(pid_t pid) {
    int st = -1;
    return waitpid(pid, &st, 0) == pid ? st : -1;
}

static void forks(void) {
    int p[2], st, i, bad = 0;
    char buf[16] = "";
    pid_t pid, me = getpid();
    pid = fork();
    if (pid == 0) {
        shared = 2;
        _exit(getppid() == me && getpid() != me ? EXIT_CHILD : 1);
    }
    st = wait_for(pid);
    check(pid > 0 && WIFEXITED(st) && WEXITSTATUS(st) == EXIT_CHILD, "fork, and wait for the exit code");
    check(shared == 1, "the child wrote to its own copy");
    check(waitpid(-1, 0, 0) < 0 && errno == ECHILD, "no child is left");
    if (pipe(p) != 0) return check(0, "make a pipe");
    pid = fork();
    if (pid == 0) {
        close(p[0]);
        usleep(SHORT_MS * 1000);
        _exit(write(p[1], "hello", 6) != 6);
    }
    close(p[1]);
    check(read(p[0], buf, sizeof(buf)) == 6 && strcmp(buf, "hello") == 0, "a read waits for the child's write");
    check(read(p[0], buf, sizeof(buf)) == 0, "end of file when the writer ended");
    close(p[0]);
    wait_for(pid);
    pid = fork();
    if (pid == 0) abort();
    st = wait_for(pid);
    check(WIFSIGNALED(st) && WTERMSIG(st) == SIGABRT, "abort is seen as a signal");
    pid = fork();
    if (pid == 0) for (;;) shared++;
    check(waitpid(pid, &st, WNOHANG) == 0, "WNOHANG does not wait");
    kill(pid, SIGTERM);
    st = wait_for(pid);
    check(WIFSIGNALED(st) && WTERMSIG(st) == SIGTERM, "kill ends a busy child");
    for (i = 0; i < FORK_ROUNDS; i++) {
        pid = fork();
        if (pid == 0) _exit(i);
        st = wait_for(pid);
        if (pid < 0 || WEXITSTATUS(st) != i) bad = 1;
    }
    check(!bad, "many children, one after another");
}

static void big_pipe(void) {
    static char data[BIG_BYTES];
    int p[2], i, st;
    long got = 0, n, sum = 0;
    pid_t pid;
    if (pipe(p) != 0) return check(0, "make a pipe");
    pid = fork();
    if (pid == 0) {
        memset(data, 3, sizeof(data));
        for (i = 0; i < BIG_BYTES;) {
            n = write(p[1], data + i, (size_t)(BIG_BYTES - i));
            if (n <= 0) _exit(1);
            i += (int)n;
        }
        _exit(0);
    }
    close(p[1]);
    while ((n = read(p[0], data, 1000)) > 0) {
        got += n;
        for (i = 0; i < n; i++) sum += data[i];
    }
    st = wait_for(pid);
    check(got == BIG_BYTES && sum == 3L * BIG_BYTES && st == 0, "a full pipe makes the writer wait");
    close(p[0]);
}

static void execs(const char *self) {
    char exe[128] = "", line[64] = "";
    char *args[] = { (char *)self, "env", 0 }, *env[] = { "GREETING=hi", 0 };
    int p[2], q[2], st;
    ssize_t n = readlink("/proc/self/exe", exe, sizeof(exe) - 1);
    pid_t pid;
    FILE *f;
    check(n > 0 && access(exe, F_OK) == 0, "/proc/self/exe names this file");
    if (pipe(p) != 0 || pipe2(q, O_CLOEXEC) != 0) return check(0, "make pipes");
    pid = fork();
    if (pid == 0) {
        char fd[16];
        snprintf(fd, sizeof(fd), "%d", q[1]);
        execl("/proc/self/exe", self, "closed", fd, (char *)0);
        _exit(1);
    }
    check(wait_for(pid) == 0, "execve closes what it should");
    check(posix_spawn(&pid, "/proc/self/exe", 0, 0, args, env) == 0 && wait_for(pid) == 0,
          "posix_spawn passes the environment");
    check(posix_spawn(&pid, "/bin/no-such-file", 0, 0, args, env) == ENOENT, "a missing program is reported");
    pid = fork();
    if (pid == 0) {
        dup2(p[1], 1);
        close(p[0]);
        close(p[1]);
        execl(exe, self, "say", (char *)0);
        _exit(1);
    }
    close(p[1]);
    f = fdopen(p[0], "r");
    check(f && fgets(line, sizeof(line), f) && strcmp(line, "said\n") == 0, "output through a pipe");
    if (f) fclose(f);
    st = wait_for(pid);
    check(WEXITSTATUS(st) == EXIT_CHILD, "exit code of an executed program");
    close(q[0]);
    close(q[1]);
}

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t ready = PTHREAD_COND_INITIALIZER;
static long counter;
static int gate;
static __thread int mine;

static void *count(void *arg) {
    int i;
    mine = (int)(long)arg;
    for (i = 0; i < ROUNDS; i++) {
        pthread_mutex_lock(&lock);
        counter++;
        pthread_mutex_unlock(&lock);
        if (i % 500 == 0) sched_yield();
    }
    pthread_mutex_lock(&lock);
    while (!gate) pthread_cond_wait(&ready, &lock);
    pthread_mutex_unlock(&lock);
    return (void *)(long)(mine == (int)(long)arg ? mine * 2 : -1);
}

static void *late_write(void *arg) {
    unsigned long long one = 1;
    usleep(SHORT_MS * 1000);
    return (void *)(long)write(*(int *)arg, &one, sizeof(one));
}

static void *leave_program(void *arg) {
    (void)arg;
    usleep(SHORT_MS * 1000);
    exit(EXIT_CHILD);
}

static void *work_memory(void *arg) {
    int i;
    (void)arg;
    for (i = 0; i < 300; i++) {
        char *p = malloc(5000);
        if (!p) return (void *)1;
        memset(p, i, 5000);
        free(p);
    }
    return 0;
}

static void threads(void) {
    pthread_t t[THREADS];
    struct timespec until;
    long i, bad = 0;
    void *got;
    int sv[2], efd, st;
    char c = 0;
    struct pollfd pf;
    pid_t pid;
    for (i = 0; i < THREADS; i++)
        if (pthread_create(&t[i], 0, count, (void *)(i + 1)) != 0) return check(0, "start threads");
    usleep(SHORT_MS * 1000);
    pthread_mutex_lock(&lock);
    gate = 1;
    pthread_cond_broadcast(&ready);
    pthread_mutex_unlock(&lock);
    for (i = 0; i < THREADS; i++) {
        pthread_join(t[i], &got);
        if ((long)got != (i + 1) * 2) bad = 1;
    }
    check(counter == (long)THREADS * ROUNDS, "a mutex keeps the count");
    check(!bad, "thread variables and results");
    clock_gettime(CLOCK_REALTIME, &until);
    until.tv_nsec += SHORT_MS * 1000000L;
    if (until.tv_nsec >= 1000000000L) {
        until.tv_nsec -= 1000000000L;
        until.tv_sec++;
    }
    pthread_mutex_lock(&lock);
    check(pthread_cond_timedwait(&ready, &lock, &until) == ETIMEDOUT, "a wait gives up in time");
    pthread_mutex_unlock(&lock);
    efd = eventfd(0, EFD_CLOEXEC);
    pthread_create(&t[0], 0, late_write, &efd);
    pf.fd = efd;
    pf.events = POLLIN;
    check(poll(&pf, 1, 2000) == 1 && (pf.revents & POLLIN), "poll wakes for another thread's event");
    pthread_join(t[0], 0);
    close(efd);
    check(socketpair(AF_UNIX, SOCK_STREAM, 0, sv) == 0, "make a socket pair");
    pid = fork();
    if (pid == 0) _exit(write(sv[1], "x", 1) != 1);
    check(read(sv[0], &c, 1) == 1 && c == 'x' && wait_for(pid) == 0, "a socket pair crosses fork");
    close(sv[0]);
    close(sv[1]);
    for (i = 0; i < THREADS; i++) pthread_create(&t[i], 0, work_memory, 0);
    for (bad = 0, i = 0; i < THREADS; i++) {
        pthread_join(t[i], &got);
        if (got) bad = 1;
    }
    check(!bad, "threads use the heap");
    pid = fork();
    if (pid == 0) {
        pthread_create(&t[0], 0, leave_program, 0);
        for (;;) pause();
    }
    st = wait_for(pid);
    check(WIFEXITED(st) && WEXITSTATUS(st) == EXIT_CHILD, "exit in a thread ends the program");
}

/** Docstring: Install a filter that ends getuid, refuses getgid and lets the
 * rest pass. */
static int confine(void) {
    struct sock_filter code[] = {
        BPF_STMT(BPF_LD | BPF_W | BPF_ABS, offsetof(struct seccomp_data, arch)),
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, OWN_AUDIT_ARCH, 1, 0),
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_KILL_PROCESS),
        BPF_STMT(BPF_LD | BPF_W | BPF_ABS, offsetof(struct seccomp_data, nr)),
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, 174, 0, 1),
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_KILL_PROCESS),
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, 176, 0, 1),
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ERRNO | EPERM),
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ALLOW),
    };
    struct sock_fprog prog = { sizeof(code) / sizeof(code[0]), code };
    if (prctl(PR_SET_SECCOMP, SECCOMP_MODE_FILTER, &prog, 0, 0) == 0) return 0;
    return prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0) == 0 && prctl(PR_SET_SECCOMP, SECCOMP_MODE_FILTER, &prog, 0, 0) == 0;
}

static void limits(void) {
    struct rlimit small = { 32UL << 20, 32UL << 20 };
    const size_t big = 64UL << 20, page = 4096;
    char *p = mmap(0, page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    pid_t pid;
    int st;
    p[5] = 1;
    check(madvise(p, page, MADV_DONTNEED) == 0 && p[5] == 0, "discarded memory reads as zero");
    munmap(p, page);
    pid = fork();
    if (pid == 0) {
        if (setrlimit(RLIMIT_DATA, &small) != 0) _exit(1);
        _exit(mmap(0, big, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0) != MAP_FAILED);
    }
    check(wait_for(pid) == 0, "the memory limit holds");
    pid = fork();
    if (pid == 0) {
        if (!confine() || (int)syscall(176) != -1 || errno != EPERM) _exit(1);
        pid = fork();
        if (pid == 0) _exit((int)syscall(174));
        st = wait_for(pid);
        _exit(!(WIFSIGNALED(st) && WTERMSIG(st) == SIGSYS));
    }
    check(wait_for(pid) == 0, "a system call filter holds, in children too");
}

static void *forever(void *arg) {
    pthread_mutex_lock(&lock);
    for (;;) pthread_cond_wait(&ready, &lock);
    return arg;
}

int main(int argc, char **argv) {
    const char *mode = argc > 1 ? argv[1] : "";
    if (strcmp(mode, "closed") == 0) return fcntl(atoi(argv[2]), F_GETFD) != -1;
    if (strcmp(mode, "env") == 0) return !getenv("GREETING") || getenv("HOME") || !environ[0];
    if (strcmp(mode, "say") == 0) return puts("said"), EXIT_CHILD;
    if (strcmp(mode, "threads") == 0) {
        pthread_t t;
        int i, n = argc > 2 ? atoi(argv[2]) : 1;
        for (i = 0; i < n; i++) pthread_create(&t, 0, forever, 0);
        puts("waiting");
        pthread_join(t, 0);
    }
    if (isatty(0)) check(isatty(1), "the C library sees a terminal");
    forks();
    big_pipe();
    execs(argv[0]);
    threads();
    limits();
    puts(failures ? "portproc: FAILED" : "portproc: all passed");
    return failures;
}
