/** Docstring: porttest -- checks the program environment of a device-tree port from inside
 * (docs/spec/portability.md, "Programs on
 * the ports").
 *
 * Freestanding: Linux system calls only, no C library. Prints one PASS or
 * FAIL line per property and exits with the number of failures. With an
 * argument it misbehaves on purpose, to show how the kernel ends a program:
 *   porttest write-text | read-kernel | illegal | spin
 * `porttest echo` reads one line from the terminal and prints it.
 * `porttest keep N` fills memory and registers with N for a while and checks
 * that no other program changed them; `porttest child` starts another program.
 */
#include "minios_abi.h"

#define SYS_getcwd 17
#define SYS_mkdirat 34
#define SYS_unlinkat 35
#define SYS_openat 56
#define SYS_close 57
#define SYS_lseek 62
#define SYS_read 63
#define SYS_write 64
#define SYS_exit 93
#define SYS_clock_gettime 113
#define SYS_uname 160
#define SYS_brk 214
#define SYS_munmap 215
#define SYS_mmap 222
#define SYS_mprotect 226
#define SYS_getrandom 278
#define SYS_nanosleep 101
#define SYS_getpid 172
#define SYS_nosuch 999
#define KEEP_ROUNDS 40L
#define KEEP_WORDS 4096L
#define CHILD_OUTPUT "/tmp/portchild.txt"
#define CALL_SPAWN (MINIOS_PORT_CALL_BASE + MINIOS_SYS_SPAWN)
#define AT_FDCWD (-100)
#define EFAULT 14
#define EACCES 13
#define ENOSYS 38
#if defined(__riscv)
#define KERNEL_ADDRESS 0x80200000UL
#else
#define KERNEL_ADDRESS 0x40200000UL
#endif
#define PAGE 4096L
#define BIG (8L << 20)
#define TEST_FILE "/tmp/porttest.txt.00"
#define TEST_FILE_DIGITS 2

#if defined(__aarch64__)
static long call6(long n, long a, long b, long c, long d, long e, long f) {
    register long x8 __asm__("x8") = n;
    register long x0 __asm__("x0") = a;
    register long x1 __asm__("x1") = b;
    register long x2 __asm__("x2") = c;
    register long x3 __asm__("x3") = d;
    register long x4 __asm__("x4") = e;
    register long x5 __asm__("x5") = f;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x8), "r"(x1), "r"(x2), "r"(x3), "r"(x4), "r"(x5) : "memory");
    return x0;
}
#define ILLEGAL_INSTRUCTION "udf #0"
__asm__(".global _start\n_start:\n    mov x0, sp\n    b start\n");
#elif defined(__riscv)
static long call6(long n, long a, long b, long c, long d, long e, long f) {
    register long a7 __asm__("a7") = n;
    register long a0 __asm__("a0") = a;
    register long a1 __asm__("a1") = b;
    register long a2 __asm__("a2") = c;
    register long a3 __asm__("a3") = d;
    register long a4 __asm__("a4") = e;
    register long a5 __asm__("a5") = f;
    __asm__ volatile("ecall" : "+r"(a0) : "r"(a7), "r"(a1), "r"(a2), "r"(a3), "r"(a4), "r"(a5) : "memory");
    return a0;
}
#define ILLEGAL_INSTRUCTION "unimp"
__asm__(".global _start\n_start:\n    mv a0, sp\n    j start\n");
#endif
#define call3(n, a, b, c) call6(n, (long)(a), (long)(b), (long)(c), 0, 0, 0)

static int failures;
static volatile int zeroed[1024];
static volatile int data_word = 7;

static long length(const char *s) {
    long n = 0;
    while (s[n]) n++;
    return n;
}

static void print(const char *s) {
    call3(SYS_write, 1, s, length(s));
}

static void check(int ok, const char *what) {
    print(ok ? "PASS " : "FAIL ");
    print(what);
    print("\n");
    if (!ok) failures++;
}

static int same(const char *a, const char *b) {
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

static void files(void) {
    char buf[32];
    long fd, n, i;
    static const char text[] = "written on a port";
    char name[] = TEST_FILE;
    long pid = call3(SYS_getpid, 0, 0, 0);
    int digit;
    for (digit = 0; digit < TEST_FILE_DIGITS; digit++, pid /= 10)
        name[sizeof(name) - 2 - (unsigned long)digit] = (char)('0' + pid % 10);
    fd = call6(SYS_openat, AT_FDCWD, (long)name, 0x241, 0644, 0, 0);
    check(fd >= 3, "create a file");
    check(call3(SYS_write, fd, text, sizeof(text)) == (long)sizeof(text), "write it");
    check(call3(SYS_close, fd, 0, 0) == 0, "close it");
    fd = call6(SYS_openat, AT_FDCWD, (long)name, 0, 0, 0, 0);
    for (i = 0; i < (long)sizeof(buf); i++) buf[i] = 0;
    n = call3(SYS_read, fd, buf, sizeof(buf));
    check(n == (long)sizeof(text) && same(buf, text), "read it back");
    check(call3(SYS_lseek, fd, 8, 0) == 8, "seek");
    check(call3(SYS_read, fd, "const", 5) == -EFAULT, "read into read-only memory is refused");
    check(call3(SYS_read, fd, KERNEL_ADDRESS, 5) == -EFAULT, "read into kernel memory is refused");
    call3(SYS_close, fd, 0, 0);
    check(call3(SYS_unlinkat, AT_FDCWD, (long)name, 0) == 0, "delete it");
    check(call6(SYS_openat, AT_FDCWD, (long)name, 0, 0, 0, 0) == -2, "it is gone");
}

static void memory(void) {
    long top = call3(SYS_brk, 0, 0, 0), map, i, sum = 0;
    char *p = (char *)top;
    check(call3(SYS_brk, top + 3 * PAGE, 0, 0) == top + 3 * PAGE, "grow the heap");
    p[2 * PAGE] = 5;
    check(p[0] == 0 && p[2 * PAGE] == 5, "heap pages are zero and writable");
    map = call6(SYS_mmap, 0, BIG, 3, 0x22, -1, 0);
    check(map > 0, "map 8 MB");
    for (i = 0; i < BIG; i += PAGE) ((char *)map)[i] = 1;
    for (i = 0; i < BIG; i += PAGE) sum += ((char *)map)[i];
    check(sum == BIG / PAGE, "touch every page");
    check(call6(SYS_mmap, 0, PAGE, 7, 0x22, -1, 0) == -EACCES, "writable and executable is refused");
    check(call3(SYS_mprotect, map, PAGE, 1) == 0, "make a page read-only");
    check(call3(SYS_uname, map, 0, 0) == -EFAULT, "the kernel respects it");
    check(call3(SYS_munmap, map, BIG, 0) == 0, "unmap");
    check(call3(SYS_write, 1, map, 1) == -EFAULT, "unmapped memory is refused");
}

/** Docstring: Vector registers and callee state across system calls and
 * timer interrupts. */
static void registers(void) {
    double x = 1.0;
    long t0[2], t1[2], i;
    call3(SYS_clock_gettime, 1, t0, 0);
    do {
        for (i = 0; i < 1000; i++) x = x * 1.0000001 / 1.0000001;
        call3(SYS_clock_gettime, 1, t1, 0);
    } while ((t1[0] - t0[0]) * 1000000000L + t1[1] - t0[1] < 100000000L);
    check(x > 0.999 && x < 1.001, "floating point survives 100 ms of interrupts");
}

/** Docstring: Memory, registers and descriptors belong to this program alone
 * while others run between the rounds. */
static int keep(long n) {
    static volatile long words[KEEP_WORDS];
    long own = call3(SYS_getpid, 0, 0, 0), round, i, bad = 0, nap[2] = { 0, 2000000 };
    double x = (double)n, y = x;
    for (i = 0; i < KEEP_WORDS; i++) words[i] = n * i;
    for (round = 0; round < KEEP_ROUNDS; round++) {
        if (round & 1) call3(SYS_nanosleep, nap, 0, 0);
        else for (i = 0; i < 2000000; i++) y = y + x - x;
        for (i = 0; i < KEEP_WORDS; i++) if (words[i] != n * i) bad = 1;
        if (y != (double)n || call3(SYS_getpid, 0, 0, 0) != own) bad = 1;
    }
    print(bad ? "keep: FAILED\n" : "keep: ok\n");
    return (int)bad;
}

/** Docstring: Start another program with its output in a file, and read it. */
static int child(char *self) {
    char *args[3], buf[64];
    long code, fd, n;
    args[0] = self;
    args[1] = "say";
    args[2] = 0;
    code = call6(CALL_SPAWN, (long)self, (long)CHILD_OUTPUT, 2, (long)args, 0, 0);
    check(code == 7, "a child's exit code comes back");
    fd = call6(SYS_openat, AT_FDCWD, (long)CHILD_OUTPUT, 0, 0, 0, 0);
    n = call3(SYS_read, fd, buf, sizeof(buf) - 1);
    buf[n > 0 ? n : 0] = 0;
    check(same(buf, "said by a child\n"), "its output is in the file");
    call3(SYS_close, fd, 0, 0);
    call3(SYS_unlinkat, AT_FDCWD, CHILD_OUTPUT, 0);
    print(failures ? "child: FAILED\n" : "child: ok\n");
    return failures;
}

static long run(long argc, char **argv) {
    const char *mode = argc > 1 ? argv[1] : "";
    long i, sum = 0;
    if (same(mode, "write-text")) *(volatile int *)(unsigned long)run = 0;
    if (same(mode, "read-kernel")) sum = *(volatile int *)KERNEL_ADDRESS;
    if (same(mode, "illegal")) __asm__ volatile(ILLEGAL_INSTRUCTION);
    if (same(mode, "spin")) for (;;) __asm__ volatile("nop");
    if (same(mode, "keep")) return keep(argc > 2 ? argv[2][0] - '0' : 1);
    if (same(mode, "child")) return child(argv[0]);
    if (same(mode, "say")) {
        print("said by a child\n");
        return 7;
    }
    if (same(mode, "echo")) {
        char line[64];
        long n = call3(SYS_read, 0, line, sizeof(line));
        print("line: ");
        if (n > 0) call3(SYS_write, 1, line, n);
        return n <= 0;
    }
    if (*mode) return (int)sum & 1;
    for (i = 0; i < 1024; i++) sum += zeroed[i];
    check(sum == 0 && data_word == 7, "bss is zero and data is loaded");
    check(argv[argc] == 0 && argv[0][0] != 0, "arguments");
    files();
    memory();
    registers();
    {
        unsigned long key[4] = { 0, 0, 0, 0 };
        long first = call3(SYS_getrandom, key, 16, 0), second = call3(SYS_getrandom, key + 2, 16, 0);
        check(first == 16 && second == 16 && (key[0] != key[2] || key[1] != key[3]) && key[0] != 0,
              "random numbers come from hardware");
    }
    check(call3(SYS_nosuch, 0, 0, 0) == -ENOSYS, "an unknown call answers ENOSYS");
    print(failures ? "porttest: FAILED\n" : "porttest: all passed\n");
    return failures;
}

__attribute__((used)) static void start(long *sp) {
    call3(SYS_exit, run(sp[0], (char **)(sp + 1)), 0, 0);
}
