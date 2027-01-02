/*
 * cvm_host.c — MiniOS host for the CVM.
 * Provides cvm_main() (invoked by the kernel shell for .cvm files) and
 * registers the kernel libc as CVM natives so modules produced by the
 * 'ld' assembler (miniGCC dialect) can run inside the OS.
 *
 * Only kernel-registered libc-compatible symbol names are used here,
 * so the kernel ELF loader can resolve them (fopen -> kfopen, ...).
 */

#include "cvm.h"
#include "minios_abi.h"
#include "arch/cpu_ops.h"
#ifdef CVM_JIT
#include "cvm_jit.h"
#endif

extern long sys_minios_time(long a1, long a2, long a3, long a4, long a5, long a6);
extern long sys_minios_kbd(long a1, long a2, long a3, long a4, long a5, long a6);
extern long sys_minios_kbd_raw(long a1, long a2, long a3, long a4, long a5, long a6);
extern long sys_minios_vga_mode(long a1, long a2, long a3, long a4, long a5, long a6);
extern long sys_minios_gfx_present(long a1, long a2, long a3, long a4, long a5, long a6);
extern long sys_minios_gfx_zoom(long a1, long a2, long a3, long a4, long a5, long a6);
extern long sys_minios_pcspk_vol(long a1, long a2, long a3, long a4, long a5, long a6);
extern void pcspk_init(void);
extern void pcspk_tone(unsigned freq);
extern void vga_fb_set_gfx_palette(const unsigned char *pal);
extern const char *gfx_win_title;

static int bx_range_ok(const CvmState *vm, uint64_t a, size_t s) {
    int ok = 0;
    const uint8_t *base;
    size_t len;
    if (s == 0) return 1;
    base = vm->heap; len = vm->heap_size;
    if (base && a >= (uint64_t)(uintptr_t)base && s <= len &&
        a - (uint64_t)(uintptr_t)base <= len - s) ok = 1;
    base = vm->globals; len = vm->globals_size;
    if (!ok && base && a >= (uint64_t)(uintptr_t)base && s <= len &&
        a - (uint64_t)(uintptr_t)base <= len - s) ok = 1;
    base = (const uint8_t *)vm->string_pool; len = vm->string_pool_size;
    if (!ok && base && a >= (uint64_t)(uintptr_t)base && s <= len &&
        a - (uint64_t)(uintptr_t)base <= len - s) ok = 1;
    for (size_t i = 0; !ok && i < vm->frame_count; i++) {
        const CvmFrame *f = &vm->frames[i];
        base = (const uint8_t *)f->slots; len = f->capacity * sizeof(uint64_t);
        if (base && a >= (uint64_t)(uintptr_t)base && s <= len &&
            a - (uint64_t)(uintptr_t)base <= len - s) ok = 1;
    }
    return ok;
}

static int bx_str_ok(const CvmState *vm, uint64_t a, size_t maxlen) {
    for (size_t i = 0; i < maxlen; i++) {
        if (!bx_range_ok(vm, a + i, 1)) return 0;
        if (((const char *)(uintptr_t)(a + i))[0] == 0) return 1;
    }
    return 0;
}

static int64_t n_bx_kbd(void *vm, int ac, uint64_t *av) {
    (void)vm; (void)ac; (void)av;
    return sys_minios_kbd(0, 0, 0, 0, 0, 0);
}

static int64_t n_bx_kbd_raw(void *vm, int ac, uint64_t *av) {
    (void)vm;
    return sys_minios_kbd_raw(ac > 0 ? (long)av[0] : 0, 0, 0, 0, 0, 0);
}

static int64_t n_bx_time(void *vm, int ac, uint64_t *av) {
    (void)vm; (void)ac; (void)av;
    return sys_minios_time(0, 0, 0, 0, 0, 0);
}

/* Frame pacing runs here, not as a CVM busy-loop: a game's while loop
 * around bx_now() compiled to millions of JIT function calls/allocations
 * per wait and could observe stale results under KVM. One native wait
 * returns the current millisecond once the deadline is reached. */
static int64_t n_bx_wait(void *vm, int ac, uint64_t *av) {
    long deadline = ac > 0 ? (long)av[0] : 0;
    long now;
    (void)vm;
    for (;;) {
        now = sys_minios_time(0, 0, 0, 0, 0, 0);
        if (now >= deadline) return now;
        arch_cpu_relax();
    }
}

static int64_t n_bx_vga_mode(void *vm, int ac, uint64_t *av) {
    (void)vm;
    return sys_minios_vga_mode(ac > 0 ? (long)av[0] : 0, 0, 0, 0, 0, 0);
}

static int64_t n_bx_gfx_present(void *vm, int ac, uint64_t *av) {
    (void)vm; (void)ac; (void)av;
    return sys_minios_gfx_present(MINIOS_GFX_BUF_GAME, 0, 0, 0, 0, 0);
}

static int64_t n_bx_gfx_zoom(void *vm, int ac, uint64_t *av) {
    (void)vm;
    return sys_minios_gfx_zoom(ac > 0 ? (long)av[0] : 0, 0, 0, 0, 0, 0);
}

static int64_t n_bx_gfx_palette(void *vm, int ac, uint64_t *av) {
    if (ac < 1 || !bx_range_ok((const CvmState *)vm, av[0], 768)) return -1;
    vga_fb_set_gfx_palette((const unsigned char *)(uintptr_t)av[0]);
    return 0;
}

static int64_t n_bx_gfx_blit(void *vm, int ac, uint64_t *av) {
    const size_t bytes = (size_t)MINIOS_DOOM_W * (size_t)MINIOS_DOOM_H;
    if (ac < 1 || !bx_range_ok((const CvmState *)vm, av[0], bytes)) return -1;
    memcpy((void *)(uintptr_t)MINIOS_DOOM_BACKBUF_ADDR,
           (const void *)(uintptr_t)av[0], bytes);
    return 0;
}

static int64_t n_bx_gfx_title(void *vm, int ac, uint64_t *av) {
    static char title_buf[32];
    int i;
    if (ac < 1 || !bx_str_ok((const CvmState *)vm, av[0], 32)) return -1;
    for (i = 0; i < 31 && ((const char *)(uintptr_t)av[0])[i]; i++)
        title_buf[i] = ((const char *)(uintptr_t)av[0])[i];
    title_buf[i] = 0;
    gfx_win_title = title_buf;
    return 0;
}

static int64_t n_bx_pcspk_init(void *vm, int ac, uint64_t *av) {
    (void)vm; (void)ac; (void)av;
    pcspk_init();
    return 0;
}

static int64_t n_bx_pcspk_tone(void *vm, int ac, uint64_t *av) {
    (void)vm;
    pcspk_tone((unsigned)(ac > 0 ? av[0] : 0));
    return 0;
}

static int64_t n_bx_pcspk_vol(void *vm, int ac, uint64_t *av) {
    (void)vm;
    return sys_minios_pcspk_vol(ac > 0 ? (long)av[0] : 0, 0, 0, 0, 0, 0);
}

static int64_t n_strlen(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 1) return -1;
    return (int64_t)strlen((const char *)(uintptr_t)av[0]);
}

static int64_t n_strcmp(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 2) return 0;
    return (int64_t)strcmp((const char *)(uintptr_t)av[0], (const char *)(uintptr_t)av[1]);
}

static int64_t n_strncmp(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 3) return 0;
    return (int64_t)strncmp((const char *)(uintptr_t)av[0],
                            (const char *)(uintptr_t)av[1], (unsigned long)av[2]);
}

static int64_t n_strcpy(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 2) return 0;
    return (int64_t)(uintptr_t)strcpy((char *)(uintptr_t)av[0], (const char *)(uintptr_t)av[1]);
}

static int64_t n_strncpy(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 3) return 0;
    return (int64_t)(uintptr_t)strncpy((char *)(uintptr_t)av[0],
                                       (const char *)(uintptr_t)av[1], (unsigned long)av[2]);
}

static int64_t n_memcpy(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 3) return 0;
    return (int64_t)(uintptr_t)memcpy((void *)(uintptr_t)av[0],
                                      (const void *)(uintptr_t)av[1], (unsigned long)av[2]);
}

static int64_t n_memset(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 3) return 0;
    return (int64_t)(uintptr_t)memset((void *)(uintptr_t)av[0], (int)av[1], (unsigned long)av[2]);
}

static int64_t n_memmove(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 3) return 0;
    return (int64_t)(uintptr_t)memmove((void *)(uintptr_t)av[0],
                                       (const void *)(uintptr_t)av[1], (unsigned long)av[2]);
}

static int64_t n_memcmp(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 3) return 0;
    return (int64_t)memcmp((const void *)(uintptr_t)av[0],
                           (const void *)(uintptr_t)av[1], (unsigned long)av[2]);
}

static int64_t n_strchr(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 2) return 0;
    return (int64_t)(uintptr_t)strchr((const char *)(uintptr_t)av[0], (int)av[1]);
}

static int64_t n_strstr(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 2) return 0;
    return (int64_t)(uintptr_t)strstr((const char *)(uintptr_t)av[0],
                                      (const char *)(uintptr_t)av[1]);
}

static int64_t n_malloc(void *vm, int ac, uint64_t *av) {
    if (ac < 1) return 0;
    return (int64_t)(uintptr_t)cvm_heap_alloc((CvmState *)vm, (size_t)av[0]);
}

static int64_t n_free(void *vm, int ac, uint64_t *av) {
    (void)vm; (void)ac; (void)av;
    return 0;
}

static int64_t n_calloc(void *vm, int ac, uint64_t *av) {
    if (ac < 2) return 0;
    size_t n = (size_t)av[0] * (size_t)av[1];
    void *p = cvm_heap_alloc((CvmState *)vm, n);
    if (p) memset(p, 0, n);
    return (int64_t)(uintptr_t)p;
}

static int64_t n_realloc(void *vm, int ac, uint64_t *av) {
    if (ac < 2) return 0;
    size_t n = (size_t)av[1];
    void *p = cvm_heap_alloc((CvmState *)vm, n);
    if (p) memcpy(p, (const void *)(uintptr_t)av[0], n);
    return (int64_t)(uintptr_t)p;
}

static int64_t n_exit(void *vm, int ac, uint64_t *av) {
    CvmState *v = (CvmState *)vm;
    v->running = 0;
    v->exit_code = (int64_t)(ac > 0 ? av[0] : 0);
    return 0;
}

static int64_t n_fopen(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 2) return 0;
    return (int64_t)(uintptr_t)fopen((const char *)(uintptr_t)av[0],
                                     (const char *)(uintptr_t)av[1]);
}

static int64_t n_fclose(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 1) return -1;
    return (int64_t)fclose((FILE *)(uintptr_t)av[0]);
}

static int64_t n_fread(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 4) return 0;
    return (int64_t)fread((void *)(uintptr_t)av[0], (unsigned long)av[1],
                          (unsigned long)av[2], (FILE *)(uintptr_t)av[3]);
}

static int64_t n_fwrite(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 4) return 0;
    return (int64_t)fwrite((const void *)(uintptr_t)av[0], (unsigned long)av[1],
                           (unsigned long)av[2], (FILE *)(uintptr_t)av[3]);
}

static int64_t n_fseek(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 3) return -1;
    return (int64_t)fseek((FILE *)(uintptr_t)av[0], (long)av[1], (int)av[2]);
}

static int64_t n_ftell(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 1) return -1;
    return (int64_t)ftell((FILE *)(uintptr_t)av[0]);
}

static int64_t n_rewind(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 1) return -1;
    rewind((FILE *)(uintptr_t)av[0]);
    return 0;
}

static int64_t n_fputs(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 2) return -1;
    return (int64_t)fputs((const char *)(uintptr_t)av[0], (FILE *)(uintptr_t)av[1]);
}

static int64_t n_fputc(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 2) return -1;
    return (int64_t)fputc((int)av[0], (FILE *)(uintptr_t)av[1]);
}

static int64_t n_fgetc(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 1) return -1;
    return (int64_t)fgetc((FILE *)(uintptr_t)av[0]);
}

static int64_t n_ungetc(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 2) return -1;
    return (int64_t)ungetc((int)av[0], (FILE *)(uintptr_t)av[1]);
}

static int64_t n_fflush(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 1) return -1;
    return (int64_t)fflush((FILE *)(uintptr_t)av[0]);
}

static int64_t n_putchar(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 1) return -1;
    fputc((int)(av[0] & 255), stdout);
    return 1;
}

static int64_t n_write(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 3) return -1;
    const unsigned char *p = (const unsigned char *)(uintptr_t)av[1];
    unsigned long n = (unsigned long)av[2];
    for (unsigned long i = 0; i < n; i++) fputc((int)p[i], stdout);
    return (int64_t)n;
}

static int64_t n_read(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 3) return -1;
    unsigned char *p = (unsigned char *)(uintptr_t)av[1];
    unsigned long n = (unsigned long)av[2];
    unsigned long got = 0;
    for (unsigned long i = 0; i < n; i++) {
        int c = fgetc(stdin);
        if (c < 0) break;
        p[i] = (unsigned char)c;
        got++;
    }
    return (int64_t)got;
}

static int64_t n_puts(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 1) return -1;
    fputs((const char *)(uintptr_t)av[0], stdout);
    fputc('\n', stdout);
    return 0;
}

static int64_t n_atol(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 1) return 0;
    const char *s = (const char *)(uintptr_t)av[0];
    long v = 0;
    int neg = 0;
    while (*s == ' ' || *s == '\t') s++;
    if (*s == '-') { neg = 1; s++; }
    else if (*s == '+') s++;
    while (*s >= '0' && *s <= '9') { v = v * 10 + (*s - '0'); s++; }
    return (int64_t)(neg ? -v : v);
}

static int64_t n_strtol(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 1) return 0;
    const char *s = (const char *)(uintptr_t)av[0];
    long v = 0;
    int neg = 0;
    while (*s == ' ' || *s == '\t') s++;
    if (*s == '-') { neg = 1; s++; }
    else if (*s == '+') s++;
    while (*s >= '0' && *s <= '9') { v = v * 10 + (*s - '0'); s++; }
    return (int64_t)(neg ? -v : v);
}

static int64_t n_stderr_addr(void *vm, int ac, uint64_t *av) {
    (void)vm; (void)ac; (void)av;
    return (int64_t)(uintptr_t)stderr;
}

static int64_t n_stdout_addr(void *vm, int ac, uint64_t *av) {
    (void)vm; (void)ac; (void)av;
    return (int64_t)(uintptr_t)stdout;
}

static int64_t n_stdin_addr(void *vm, int ac, uint64_t *av) {
    (void)vm; (void)ac; (void)av;
    return (int64_t)(uintptr_t)stdin;
}

/* Output sink for kformat: a stream (FILE*) or a bounded buffer. The
 * buffer form follows the C library: at most cap-1 characters plus a
 * terminating NUL are stored, while len keeps the length the whole
 * format would have produced (what sprintf and snprintf return). */
typedef struct {
    FILE *f;
    char *buf;
    size_t cap;
    size_t len;
} kout_sink;

static void kout_char(void *ctx, char c) {
    kout_sink *k = (kout_sink *)ctx;
    if (!k) { fputc(c, stdout); return; }
    if (k->buf) {
        if (k->len + 1 < k->cap) k->buf[k->len] = c;
        k->len++;
        return;
    }
    if (k->f) fputc(c, k->f);
    else fputc(c, stdout);
}

static void kout_uint(void *ctx, unsigned long long v, int base, int upper) {
    char tmp[24];
    int i = 23;
    tmp[i--] = 0;
    if (v == 0) tmp[i--] = '0';
    while (v) {
        int d = (int)(v % (unsigned long long)base);
        v /= (unsigned long long)base;
        tmp[i--] = (char)(d < 10 ? '0' + d : (upper ? 'A' : 'a') + d - 10);
    }
    for (int k = i + 1; k < 23; k++) kout_char(ctx, tmp[k]);
}

static void kformat(void *ctx, const char *fmt, uint64_t *argv, int argc) {
    int ai = 0;
    while (*fmt) {
        if (*fmt != '%') { kout_char(ctx, *fmt++); continue; }
        fmt++;
        if (*fmt == '%') { kout_char(ctx, '%'); fmt++; continue; }
        int left = 0, zero = 0, plus = 0, space = 0;
        for (;;) {
            if (*fmt == '-') { left = 1; fmt++; }
            else if (*fmt == '0') { zero = 1; fmt++; }
            else if (*fmt == '+') { plus = 1; fmt++; }
            else if (*fmt == ' ') { space = 1; fmt++; }
            else break;
        }
        int width = 0;
        while (*fmt >= '0' && *fmt <= '9') { width = width * 10 + (*fmt - '0'); fmt++; }
        int prec = -1;
        if (*fmt == '.') {
            fmt++;
            prec = 0;
            while (*fmt >= '0' && *fmt <= '9') { prec = prec * 10 + (*fmt - '0'); fmt++; }
        }
        while (*fmt == 'l') fmt++;
        char c = *fmt++;
        uint64_t val = ai < argc ? argv[ai++] : 0;
        if (c == 's') {
            const char *s = (const char *)(uintptr_t)val;
            if (!s) s = "(null)";
            unsigned long n = strlen(s);
            if (prec >= 0 && (unsigned long)prec < n) n = (unsigned long)prec;
            int pad = width - (int)n;
            if (pad > 0 && !left) while (pad-- > 0) kout_char(ctx, ' ');
            for (unsigned long i = 0; i < n; i++) kout_char(ctx, s[i]);
            if (pad > 0 && left) while (pad-- > 0) kout_char(ctx, ' ');
        } else if (c == 'd' || c == 'i') {
            long long sv = (long long)val;
            unsigned long long m = sv < 0 ? (unsigned long long)(-sv) : (unsigned long long)sv;
            int slen = (sv < 0 || plus || space) ? 1 : 0;
            int pad = width - 1 - slen;
            if (pad > 0 && !left && !zero) while (pad-- > 0) kout_char(ctx, ' ');
            if (sv < 0) kout_char(ctx, '-');
            else if (plus) kout_char(ctx, '+');
            else if (space) kout_char(ctx, ' ');
            if (pad > 0 && !left && zero) while (pad-- > 0) kout_char(ctx, '0');
            int d2 = 1;
            unsigned long long t = m;
            while (t >= 10) { t /= 10; d2++; }
            if (prec > 0) while (prec-- > d2) kout_char(ctx, '0');
            if (prec != 0 || m != 0) kout_uint(ctx, m, 10, 0);
            if (pad > 0 && left) while (pad-- > 0) kout_char(ctx, ' ');
        } else if (c == 'u') {
            int pad = width - 1;
            if (pad > 0 && !left && !zero) while (pad-- > 0) kout_char(ctx, ' ');
            kout_uint(ctx, val, 10, 0);
            if (pad > 0 && left) while (pad-- > 0) kout_char(ctx, ' ');
        } else if (c == 'x' || c == 'X') {
            int pad = width - 1;
            if (pad > 0 && !left && !zero) while (pad-- > 0) kout_char(ctx, ' ');
            kout_uint(ctx, val, 16, c == 'X');
            if (pad > 0 && left) while (pad-- > 0) kout_char(ctx, ' ');
        } else if (c == 'o') {
            kout_uint(ctx, val, 8, 0);
        } else if (c == 'p') {
            kout_char(ctx, '0');
            kout_char(ctx, 'x');
            kout_uint(ctx, val, 16, 0);
        } else if (c == 'c') {
            kout_char(ctx, (char)(val & 255));
        } else {
            kout_char(ctx, c);
        }
    }
}

/* Docstring: fprintf native. The stream is the first argument, the
 * format the second, the variadic values follow in the CVM argument
 * vector. */
static int64_t n_fprintf(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 2) return -1;
    kout_sink k;
    k.f = (FILE *)(uintptr_t)av[0];
    k.buf = 0;
    k.cap = 0;
    k.len = 0;
    kformat(&k, (const char *)(uintptr_t)av[1], av + 2, ac - 2);
    return 0;
}

/* Docstring: printf native. Writes to the standard output. */
static int64_t n_printf(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 1) return -1;
    kout_sink k;
    k.f = stdout;
    k.buf = 0;
    k.cap = 0;
    k.len = 0;
    kformat(&k, (const char *)(uintptr_t)av[0], av + 1, ac - 1);
    return 0;
}

/* Docstring: sprintf native. Formats into the caller's buffer and
 * returns the number of characters written. The buffer is the first
 * argument, the format the second, the variadic values follow. */
static int64_t n_sprintf(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 2) return -1;
    char *buf = (char *)(uintptr_t)av[0];
    kout_sink k;
    k.f = 0;
    k.buf = buf;
    k.cap = (size_t)-1;
    k.len = 0;
    kformat(&k, (const char *)(uintptr_t)av[1], av + 2, ac - 2);
    buf[k.len] = 0;
    return (int64_t)k.len;
}

/* Docstring: snprintf native. Formats into the caller's buffer, stores
 * at most size-1 characters plus the terminating NUL and returns the
 * length the whole format would have produced (the C library rule). The
 * buffer is the first argument, the size the second, the format the
 * third, the variadic values follow. */
static int64_t n_snprintf(void *vm, int ac, uint64_t *av) {
    (void)vm;
    if (ac < 3) return -1;
    char *buf = (char *)(uintptr_t)av[0];
    size_t n = (size_t)av[1];
    kout_sink k;
    k.f = 0;
    k.buf = buf;
    k.cap = n;
    k.len = 0;
    kformat(&k, (const char *)(uintptr_t)av[2], av + 3, ac - 3);
    if (n > 0) buf[k.len < n ? k.len : n - 1] = 0;
    return (int64_t)k.len;
}

static void register_host_natives(CvmState *vm) {
    cvm_register_native(vm, "strlen", n_strlen);
    cvm_register_native(vm, "strcmp", n_strcmp);
    cvm_register_native(vm, "strncmp", n_strncmp);
    cvm_register_native(vm, "strcpy", n_strcpy);
    cvm_register_native(vm, "strncpy", n_strncpy);
    cvm_register_native(vm, "strchr", n_strchr);
    cvm_register_native(vm, "strstr", n_strstr);
    cvm_register_native(vm, "memcpy", n_memcpy);
    cvm_register_native(vm, "memmove", n_memmove);
    cvm_register_native(vm, "memset", n_memset);
    cvm_register_native(vm, "memcmp", n_memcmp);
    cvm_register_native(vm, "malloc", n_malloc);
    cvm_register_native(vm, "free", n_free);
    cvm_register_native(vm, "calloc", n_calloc);
    cvm_register_native(vm, "realloc", n_realloc);
    cvm_register_native(vm, "exit", n_exit);
    cvm_register_native(vm, "abort", n_exit);
    cvm_register_native(vm, "fopen", n_fopen);
    cvm_register_native(vm, "fclose", n_fclose);
    cvm_register_native(vm, "fread", n_fread);
    cvm_register_native(vm, "fwrite", n_fwrite);
    cvm_register_native(vm, "fseek", n_fseek);
    cvm_register_native(vm, "ftell", n_ftell);
    cvm_register_native(vm, "rewind", n_rewind);
    cvm_register_native(vm, "fputs", n_fputs);
    cvm_register_native(vm, "fputc", n_fputc);
    cvm_register_native(vm, "fgetc", n_fgetc);
    cvm_register_native(vm, "ungetc", n_ungetc);
    cvm_register_native(vm, "fflush", n_fflush);
    cvm_register_native(vm, "putchar", n_putchar);
    cvm_register_native(vm, "write", n_write);
    cvm_register_native(vm, "read", n_read);
    cvm_register_native(vm, "puts", n_puts);
    cvm_register_native(vm, "atol", n_atol);
    cvm_register_native(vm, "strtol", n_strtol);
    cvm_register_native(vm, "fprintf", n_fprintf);
    cvm_register_native(vm, "printf", n_printf);
    cvm_register_native(vm, "sprintf", n_sprintf);
    cvm_register_native(vm, "snprintf", n_snprintf);
    cvm_register_native(vm, "stderr_addr", n_stderr_addr);
    cvm_register_native(vm, "stdout_addr", n_stdout_addr);
    cvm_register_native(vm, "stdin_addr", n_stdin_addr);
    cvm_register_native(vm, "bx_kbd", n_bx_kbd);
    cvm_register_native(vm, "bx_kbd_raw", n_bx_kbd_raw);
    cvm_register_native(vm, "bx_time", n_bx_time);
    cvm_register_native(vm, "bx_wait", n_bx_wait);
    cvm_register_native(vm, "bx_vga_mode", n_bx_vga_mode);
    cvm_register_native(vm, "bx_gfx_present", n_bx_gfx_present);
    cvm_register_native(vm, "bx_gfx_zoom", n_bx_gfx_zoom);
    cvm_register_native(vm, "bx_gfx_palette", n_bx_gfx_palette);
    cvm_register_native(vm, "bx_gfx_blit", n_bx_gfx_blit);
    cvm_register_native(vm, "bx_gfx_title", n_bx_gfx_title);
    cvm_register_native(vm, "bx_pcspk_init", n_bx_pcspk_init);
    cvm_register_native(vm, "bx_pcspk_tone", n_bx_pcspk_tone);
    cvm_register_native(vm, "bx_pcspk_vol", n_bx_pcspk_vol);
}

int cvm_main(int argc, char **argv) {
    if (argc < 1) return 1;
    const char *path = argv[0];
    FILE *f = fopen(path, "r");
    if (!f) {
        puts("cvm: cannot open module");
        return 1;
    }
    fseek(f, 0, 2);
    long sz = ftell(f);
    rewind(f);
    if (sz <= 0 || sz > (64L * 1024L * 1024L)) {
        puts("cvm: bad module size");
        fclose(f);
        return 1;
    }
    unsigned char *buf = (unsigned char *)malloc((unsigned long)sz);
    if (!buf) {
        fclose(f);
        return 1;
    }
    if (fread(buf, 1, (unsigned long)sz, f) != (unsigned long)sz) {
        puts("cvm: read error");
        free(buf);
        fclose(f);
        return 1;
    }
    fclose(f);

    CvmConfig cfg = cvm_config_default();
    CvmState *vm = cvm_create(&cfg);
    if (!vm) { free(buf); return 1; }
    register_host_natives(vm);
    int rc = cvm_load_module(vm, buf, (unsigned long)sz);
    free(buf);
    if (rc != CVM_OK) {
        puts("cvm: load error");
        cvm_destroy(vm);
        return 1;
    }
    /* Linux-style argv: argv[0] is the module path, the rest are the
     * program arguments. The ld-compiled startup reads them from the
     * stack cvm_set_args builds, so the full vector is passed here. */
    rc = cvm_set_args(vm, argc, argv);
    if (rc != CVM_OK) {
        cvm_destroy(vm);
        return 1;
    }
#ifdef CVM_JIT
    vm->jit = cvm_jit_create();
#endif
    if (vm->jit) {
        rc = cvm_jit_run(vm);
    } else
    {
        rc = cvm_run(vm);
    }
    if (rc != CVM_OK) {
        printf("cvm: runtime error: %s\n", cvm_strerror(rc));
        cvm_destroy(vm);
        return 1;
    }
    /* The JIT encodes runtime faults (division by zero, bad address, ...) as
     * a negative exit code because cvm_jit_error only stops the machine;
     * the interpreter would have returned them as rc. Report them the same
     * way instead of leaking a negative status to the shell. */
    int64_t ec = cvm_exit_code(vm);
    if (ec < 0) {
        printf("cvm: runtime error: %s\n", cvm_strerror((int)ec));
        cvm_destroy(vm);
        return 1;
    }
    cvm_destroy(vm);
    return (int)ec;
}
