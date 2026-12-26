/** Docstring: bsdsec.c -- pledge and unveil probe (docs/spec/philosophy.md).
 *
 * Every check runs in a child of its own, because neither call can be undone.
 * Prints "bsdsec: <check> ok" or "FAIL" with what happened, then "bsdsec: all
 * ok". A check that must end the program expects death by SIGABRT. The same
 * source runs on every architecture. Exit code 0 when all pass. It forks: start
 * it with mrun.
 *
 * "bsdsec violate" breaks its own promise at once, to see a foreground program
 * end; "read", "ran" and "regrow" are what the exec checks turn into.
 */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../bsdsec.h"

#define SELF "/proc/self/exe"
#define FILE_IN "/tmp/bsdsec/in.txt"
#define FILE_NEW "/tmp/bsdsec/new.txt"
#define FILE_LIKE "/tmp/bsdsec-like.txt"
#define UNCLASSIFIED_CALL 1999
#define PAGE 4096UL
#define FILE_MODE 0644
#define DIR_MODE 0755
#define EXIT_RAN 77

static int failures;

static int opens(const char *path, int flags) {
    int fd = open(path, flags, FILE_MODE);
    if (fd < 0) return errno;
    close(fd);
    return 0;
}

static int only_stdio_runs(void) {
    char *p;
    if (pledge("stdio", 0)) return 1;
    p = malloc(PAGE * 64);
    if (!p) return 2;
    memset(p, 1, PAGE * 64);
    free(p);
    return getpid() > 0 ? 0 : 3;
}

static int open_without_rpath(void) {
    return pledge("stdio", 0) ? 1 : opens(FILE_IN, O_RDONLY);
}

static int read_with_rpath(void) {
    return pledge("stdio rpath", 0) ? 1 : opens(FILE_IN, O_RDONLY);
}

static int write_without_wpath(void) {
    return pledge("stdio rpath", 0) ? 1 : opens(FILE_IN, O_WRONLY);
}

static int create_without_cpath(void) {
    return pledge("stdio rpath wpath", 0) ? 1 : opens(FILE_NEW, O_WRONLY | O_CREAT);
}

static int socket_without_inet(void) {
    return pledge("stdio unix", 0) ? 1 : socket(AF_INET, SOCK_STREAM, 0) >= 0;
}

static int socket_with_inet(void) {
    return pledge("stdio inet", 0) ? 1 : socket(AF_INET, SOCK_STREAM, 0) < 0;
}

static int fork_without_proc(void) {
    return pledge("stdio", 0) ? 1 : fork() == 0 ? 0 : 2;
}

static int code_without_prot_exec(void) {
    void *p = mmap(0, PAGE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == MAP_FAILED || pledge("stdio", 0)) return 1;
    return mprotect(p, PAGE, PROT_READ | PROT_EXEC) != 0;
}

static int unknown_call(void) {
    return pledge("stdio rpath wpath cpath inet proc exec", 0) ? 1 : syscall(UNCLASSIFIED_CALL) == 0;
}

static int error_promise(void) {
    if (pledge("stdio error", 0)) return 1;
    return opens(FILE_IN, O_RDONLY) == ENOSYS ? 0 : 2;
}

static int never_widens(void) {
    if (pledge("stdio rpath", 0)) return 1;
    if (pledge("stdio rpath inet", 0) != -1 || errno != EPERM) return 2;
    if (pledge("stdio", 0)) return 3;
    return pledge("stdio rpath", 0) == -1 && errno == EPERM ? 0 : 4;
}

static int bad_word(void) {
    if (pledge("stdio nonsense", 0) != -1 || errno != EINVAL) return 1;
    return opens(FILE_IN, O_RDONLY);
}

static void *thread_opens(void *unused) {
    (void)unused;
    (void)opens(FILE_IN, O_RDONLY);
    return 0;
}

static int threads_share(void) {
    pthread_t t;
    if (pledge("stdio", 0)) return 1;
    if (pthread_create(&t, 0, thread_opens, 0)) return 2;
    pthread_join(t, 0);
    return 3;
}

static int run_self(const char *mode) {
    char *argv[] = { "bsdsec", (char *)mode, 0 };
    char *envp[] = { 0 };
    execve(SELF, argv, envp);
    return 9;
}

static int exec_restricted(void) {
    return pledge("stdio exec", "stdio") ? 1 : run_self("read");
}

static int exec_free(void) {
    return pledge("stdio exec", 0) ? 1 : run_self("read");
}

static int fork_inherits(void) {
    int status = 0;
    pid_t pid;
    if (pledge("stdio proc", 0)) return 1;
    pid = fork();
    if (pid == 0) _exit(opens(FILE_IN, O_RDONLY));
    if (pid < 0 || waitpid(pid, &status, 0) != pid) return 2;
    return WIFSIGNALED(status) && WTERMSIG(status) == SIGABRT ? 0 : 3;
}

static int unveil_hides(void) {
    struct stat st;
    if (unveil("/tmp/bsdsec", "r")) return 1;
    if (opens(FILE_IN, O_RDONLY) != 0) return 2;
    if (opens(FILE_LIKE, O_RDONLY) != ENOENT) return 3;
    if (opens("/tmp/bsdsec/../bsdsec-like.txt", O_RDONLY) != ENOENT) return 4;
    if (stat(FILE_LIKE, &st) == 0 || errno != ENOENT) return 5;
    if (opens("/tmp", O_RDONLY | O_DIRECTORY) != ENOENT) return 6;
    return 0;
}

static int unveil_limits(void) {
    if (unveil("/tmp/bsdsec", "r")) return 1;
    if (opens(FILE_IN, O_WRONLY) != EACCES) return 2;
    if (opens(FILE_NEW, O_WRONLY | O_CREAT) != EACCES) return 3;
    if (unlink(FILE_IN) == 0 || errno != EACCES) return 4;
    if (rename(FILE_IN, FILE_NEW) == 0 || errno != EACCES) return 5;
    return 0;
}

static int unveil_longest(void) {
    if (unveil("/tmp", "r") || unveil(FILE_IN, "")) return 1;
    if (opens(FILE_IN, O_RDONLY) != EACCES) return 2;
    return opens(FILE_LIKE, O_RDONLY);
}

static int unveil_shrinks(void) {
    if (unveil("/tmp/bsdsec", "r")) return 1;
    if (unveil("/tmp/bsdsec", "rw") != -1 || errno != EPERM) return 2;
    if (unveil(0, 0)) return 3;
    return unveil("/tmp/bsdsec", "r") == -1 && errno == EPERM ? 0 : 4;
}

static int unveil_exec(void) {
    if (unveil("/tmp", "r")) return 1;
    return run_self("ran") == 9 && errno == ENOENT ? 0 : 2;
}

/* What a program closed stays closed for the one it becomes, even when its
 * exec promises allow the call. */
static int unveil_stays_closed(void) {
    if (unveil("/tmp/bsdsec", "r") || unveil("/", "x")) return 1;
    return pledge("stdio exec", "stdio rpath unveil") ? 2 : run_self("regrow");
}

static int pledge_closes_unveil(void) {
    if (unveil("/tmp/bsdsec", "r") || pledge("stdio rpath", 0)) return 1;
    if (opens(FILE_IN, O_RDONLY) != 0 || opens(FILE_LIKE, O_RDONLY) != ENOENT) return 2;
    (void)unveil("/", "r");
    return 3;
}

static const struct {
    const char *name;
    int       (*run)(void);
    int         dies;
} checks[] = {
    { "stdio-is-enough", only_stdio_runs, 0 },
    { "open-needs-rpath", open_without_rpath, 1 },
    { "rpath-reads", read_with_rpath, 0 },
    { "write-needs-wpath", write_without_wpath, 1 },
    { "create-needs-cpath", create_without_cpath, 1 },
    { "socket-needs-inet", socket_without_inet, 1 },
    { "inet-connects", socket_with_inet, 0 },
    { "fork-needs-proc", fork_without_proc, 1 },
    { "code-needs-prot-exec", code_without_prot_exec, 1 },
    { "unknown-call-refused", unknown_call, 1 },
    { "error-promise", error_promise, 0 },
    { "never-widens", never_widens, 0 },
    { "bad-word", bad_word, 0 },
    { "threads-share", threads_share, 1 },
    { "exec-promises", exec_restricted, 1 },
    { "exec-without-promises", exec_free, 0 },
    { "fork-inherits", fork_inherits, 0 },
    { "unveil-hides", unveil_hides, 0 },
    { "unveil-limits", unveil_limits, 0 },
    { "unveil-longest-prefix", unveil_longest, 0 },
    { "unveil-only-shrinks", unveil_shrinks, 0 },
    { "unveil-covers-exec", unveil_exec, 0 },
    { "pledge-closes-unveil", pledge_closes_unveil, 1 },
    { "exec-keeps-unveil-closed", unveil_stays_closed, 0 },
};

static void check(unsigned i) {
    int status = 0, good;
    pid_t pid;
    fflush(stdout);
    pid = fork();
    if (pid == 0) _exit(checks[i].run());
    if (pid < 0 || waitpid(pid, &status, 0) != pid) {
        printf("bsdsec: %s FAIL no child (%d)\n", checks[i].name, errno);
        failures++;
        return;
    }
    good = checks[i].dies ? WIFSIGNALED(status) && WTERMSIG(status) == SIGABRT
                          : WIFEXITED(status) && WEXITSTATUS(status) == 0;
    if (good) printf("bsdsec: %s ok\n", checks[i].name);
    else printf("bsdsec: %s FAIL status %x\n", checks[i].name, status);
    failures += !good;
}

static int write_file(const char *path) {
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, FILE_MODE);
    if (fd < 0 || write(fd, "text\n", 5) != 5) return -1;
    return close(fd);
}

int main(int argc, char **argv) {
    unsigned i;
    if (argc > 1 && strcmp(argv[1], "read") == 0) return opens(FILE_IN, O_RDONLY);
    if (argc > 1 && strcmp(argv[1], "ran") == 0) return EXIT_RAN;
    if (argc > 1 && strcmp(argv[1], "regrow") == 0)
        return unveil("/tmp", "r") == -1 && errno == EPERM ? 0 : EXIT_RAN;
    if (argc > 1 && strcmp(argv[1], "violate") == 0) {
        (void)open_without_rpath();
        printf("bsdsec: violate survived\n");
        return 1;
    }
    (void)mkdir("/tmp", DIR_MODE);
    (void)mkdir("/tmp/bsdsec", DIR_MODE);
    if (write_file(FILE_IN) || write_file(FILE_LIKE)) {
        printf("bsdsec: FAIL cannot write under /tmp (%d)\n", errno);
        return 1;
    }
    for (i = 0; i < sizeof(checks) / sizeof(checks[0]); i++) check(i);
    if (!failures) printf("bsdsec: all ok\n");
    return failures != 0;
}
