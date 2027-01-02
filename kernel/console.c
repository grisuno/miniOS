#include "kernel.h"
#include "sched.h"
#include "vga_fb.h"
#define XXH_STATIC_LINKING_ONLY
#include "xxhash.h"
#include "stb/stb_api.h"
#include "syscalls_desktop.h"

/* console.c -- Execution-context output: text console, capture, libc names.
 *
 * Bounded Context (DDD): all character-console output lives here. kernel.c
 * keeps only orchestration (kmain) and the syscall trampoline; it owns no
 * console state and no libc table. Consumers call vga_putc/vga_puts,
 * redirect_* and register_libc_symbols through kernel.h. */

static int vga_x, vga_y;
static char vga_color = 0x07;

int vga_get_x(void) { return vga_x; }
int vga_get_y(void) { return vga_y; }
void vga_set_xy(int x, int y) { vga_x = x; vga_y = y; }
char vga_get_color(void) { return vga_color; }

static inline unsigned vga_offset(int x, int y) { return (unsigned)(y * VGA_COLS + x) * 2; }

void vga_clear(void) {
    int i;
    for (i = 0; i < VGA_COLS * VGA_ROWS; i++) {
        VGA_BASE[i * 2]     = ' ';
        VGA_BASE[i * 2 + 1] = vga_color;
    }
    vga_x = vga_y = 0;
    vga_set_cursor(0, 0);
    sb_reset();
}

void vga_set_cursor(int x, int y) {
    unsigned short pos = (unsigned short)(y * VGA_COLS + x);
    arch_text_cursor_move(pos);
}

void vga_scroll(void) {
    int y, x;
    sb_capture_row0();
    for (y = 0; y < VGA_ROWS - 1; y++) {
        for (x = 0; x < VGA_COLS; x++) {
            unsigned src = vga_offset(x, y + 1);
            unsigned dst = vga_offset(x, y);
            VGA_BASE[dst]     = VGA_BASE[src];
            VGA_BASE[dst + 1] = VGA_BASE[src + 1];
        }
    }
    for (x = 0; x < VGA_COLS; x++) {
        unsigned off = vga_offset(x, VGA_ROWS - 1);
        VGA_BASE[off]     = ' ';
        VGA_BASE[off + 1] = vga_color;
    }
    vga_y = VGA_ROWS - 1;
}

void vga_newline(void) {
    vga_x = 0;
    vga_y++;
    if (vga_y >= VGA_ROWS) vga_scroll();
}

void vga_cursor_enable(int on) {
    arch_text_cursor_show(on);
}

static void vga_raw_space(void) {
    unsigned off = vga_offset(vga_x, vga_y);
    VGA_BASE[off]     = ' ';
    VGA_BASE[off + 1] = vga_color;
    vga_x++;
    if (vga_x >= VGA_COLS) vga_newline();
}

#define REDIR_INITIAL_CAP (16UL * 1024)
#define REDIR_MAX_BYTES   (16UL * 1024 * 1024)

/** Docstring: persistent bump arena for console captures. The block only
 * grows (16 KB seed, doubling to a 16 MB cap) and every begin/commit/
 * take/discard rewinds the length to zero without freeing, so repeated
 * Ctrl+R / Ctrl+L toolchain runs reuse one buffer instead of churning
 * the dlmalloc heap once per build. */
static char         *redir_buf;
static unsigned long  redir_len;
static unsigned long  redir_cap;
static int            redir_active;
static int            redir_overflow;

static int redir_grow(void) {
    unsigned long want = redir_cap ? redir_cap * 2 : REDIR_INITIAL_CAP;
    if (want > REDIR_MAX_BYTES) return 0;
    char *grown = krealloc(redir_buf, want);
    if (!grown) return 0;
    redir_buf = grown;
    redir_cap = want;
    return 1;
}

int redirect_active(void) { return redir_active; }

static int redirect_putc(char c) {
    if (!redir_active) return 0;
    if (redir_len < redir_cap || redir_grow()) redir_buf[redir_len++] = c;
    else redir_overflow = 1;
    return 1;
}

int redirect_suspend(void) {
    int was = redir_active;
    redir_active = 0;
    return was;
}

void redirect_resume(int was) {
    redir_active = was;
}

int redirect_begin(void) {
    redir_len      = 0;
    redir_overflow = 0;
    if (!redir_buf && !redir_grow()) return 0;
    redir_active = 1;
    return 1;
}

int redirect_commit(const char *path, int append_mode) {    KFILE *f;
    unsigned long written;
    int rc;

    redir_active = 0;
    if (redir_overflow) { redir_len = 0; return -1; }

    f = kfopen(path, append_mode ? "a" : "w");
    if (!f) { redir_len = 0; return -1; }
    written = redir_len ? kfwrite(redir_buf, 1, redir_len, f) : 0;
    rc = kfclose(f);
    if (redir_len && written != redir_len) rc = -1;
    redir_len = 0;
    return rc;
}

/** Docstring: Take the captured output as a heap buffer instead of
 * committing it to a file. Deactivates the capture, hands a malloc'd
 * copy (caller frees) with its length, and resets the ring. The shell
 * pipeline runner owns this: stage N's output becomes stage N+1's
 * stdin. Fail-closed: NULL with len 0 on empty capture or OOM. */
char *redirect_take(unsigned long *len_out) {    char *out = 0;
    unsigned long i;
    redir_active = 0;
    if (len_out) *len_out = 0;
    if (redir_overflow || redir_len == 0) { redir_len = 0; return 0; }
    out = kmalloc(redir_len + 1);
    if (!out) { redir_len = 0; return 0; }
    for (i = 0; i < redir_len; i++) out[i] = redir_buf[i];
    out[redir_len] = 0;
    if (len_out) *len_out = redir_len;
    redir_len = 0;
    return out;
}

/** Docstring: Bytes waiting in the capture, 0 when idle or overflowed.
 * Lets a caller size one arena block for the whole capture instead of
 * taking a throwaway heap copy first. */
unsigned long redirect_pending(void) {
    if (redir_overflow || redir_len == 0) return 0;
    return redir_len;
}

/** Docstring: Drain the capture into the caller's arena memory instead
 * of a fresh heap block. Copies at most cap bytes, deactivates the
 * capture and resets the ring exactly like redirect_take, but the
 * caller owns dst so a pipeline stage assembles its output with one
 * kmalloc instead of three. Reports the copied count in len_out;
 * 0 with len 0 on empty capture or overflow. */
unsigned long redirect_take_into(char *dst, unsigned long cap,
        unsigned long *len_out) {
    unsigned long n;
    unsigned long i;
    redir_active = 0;
    if (len_out) *len_out = 0;
    if (redir_overflow || redir_len == 0) { redir_len = 0; return 0; }
    n = redir_len < cap ? redir_len : cap;
    if (dst) {
        for (i = 0; i < n; i++) dst[i] = redir_buf[i];
    }
    if (len_out) *len_out = n;
    redir_len = 0;
    return n;
}

/** Docstring: Drop the capture without any allocation. The ring keeps
 * its backing block for the next Ctrl+R / Ctrl+L build, so repeated
 * toolchain runs reuse one persistent bump buffer instead of churning
 * the heap. */
void redirect_discard(void) {
    redir_active = 0;
    redir_len = 0;
}

spinlock_t console_lock = SPINLOCK_INIT;

static spinlock_t console_turn_lock = SPINLOCK_INIT;

/** Docstring: Attempts before printing without the turn: tens of
 * milliseconds, longer than any legitimate holder needs. */
#define CONSOLE_TURN_SPINS 1000000

void console_turn_begin(console_turn_t *turn) {
    int spins = 0;
    turn->flags = spin_save_irq();
    turn->held = spin_trylock(&console_turn_lock);
    while (!turn->held && spins++ < CONSOLE_TURN_SPINS) {
        arch_cpu_relax();
        turn->held = spin_trylock(&console_turn_lock);
    }
}

void console_turn_end(const console_turn_t *turn) {
    if (turn->held) spin_unlock_keep_irq(&console_turn_lock);
    spin_restore_irq(turn->flags);
}

/* Text-mode console line buffer. The framebuffer terminal owns its own
 * history; this is the text-mode half of the same history, so the boot log
 * (printed before the desktop comes up) is still reachable with PageUp. */
#define VGA_LINE_MAX 256
static char vga_line[VGA_LINE_MAX];
static int  vga_line_len;

/** Docstring: Push the buffered text-mode line into the terminal history. */
static void vga_line_feed(void) {
    if (vga_line_len <= 0) return;
    vga_fb_term_feed(vga_line, vga_line_len);
    vga_line_len = 0;
}

/** Docstring: Paint terminal text that is still waiting. now 0 respects the
 * repaint rate; 1 is for a reader about to wait for a key. Skipped while a
 * character is being printed: the next call paints it. */
void console_flush(int now) {
    if (!vga_fb_active || !vga_fb_term_stale(now) || !spin_trylock(&console_lock)) return;
    vga_fb_term_flush();
    spin_unlock_keep_irq(&console_lock);
}

/** Docstring: Print one character. The lock is taken without touching the
 * interrupt state, so it is released the same way: turning interrupts on here
 * let another process print in the middle of a console turn. */
void vga_putc(char c) {
    int locked = spin_trylock(&console_lock);
    if (redirect_putc(c)) { if (locked) spin_unlock_keep_irq(&console_lock); return; }
    serial_putc(c);
    if (vga_fb_active) {
        if (c == '\n') serial_putc('\r');
        vga_fb_putc_term(c);
        if (locked) spin_unlock_keep_irq(&console_lock);
        return;
    }
    if (vga_mode_is_active()) {
        if (c == '\n') serial_putc('\r');
        if (locked) spin_unlock_keep_irq(&console_lock);
        return;
    }
    if (c == '\n') { serial_putc('\r'); vga_newline(); vga_set_cursor(vga_x, vga_y); vga_line_feed(); if (locked) spin_unlock_keep_irq(&console_lock); return; }
    if (c == '\r') { vga_x = 0; vga_set_cursor(vga_x, vga_y); vga_line_feed(); if (locked) spin_unlock_keep_irq(&console_lock); return; }
    if (c == '\t') {
        int spaces = 8 - (vga_x & 7);
        while (spaces--) vga_raw_space();
        vga_set_cursor(vga_x, vga_y);
        if (locked) spin_unlock_keep_irq(&console_lock);
        return;
    }
    if (c == '\b') {
        if (vga_x > 0) {
            vga_x--;
            unsigned off = vga_offset(vga_x, vga_y);
            VGA_BASE[off] = ' ';
            VGA_BASE[off + 1] = vga_color;
            vga_set_cursor(vga_x, vga_y);
        }
        if (locked) spin_unlock_keep_irq(&console_lock);
        return;
    }
    if (vga_line_len < VGA_LINE_MAX - 1)
        vga_line[vga_line_len++] = c;
    unsigned off = vga_offset(vga_x, vga_y);
    VGA_BASE[off]     = c;
    VGA_BASE[off + 1] = vga_color;
    vga_x++;
    if (vga_x >= VGA_COLS) vga_newline();
    vga_set_cursor(vga_x, vga_y);
    if (locked) spin_unlock_keep_irq(&console_lock);
}

void vga_puts(const char *s) {
    while (*s) vga_putc(*s++);
}

void register_libc_symbols(void) {
    k_register_symbol("strlen",   (void *)kstrlen);
    k_register_symbol("strcpy",   (void *)kstrcpy);
    k_register_symbol("strncpy",  (void *)kstrncpy);
    k_register_symbol("strncat",  (void *)kstrncat);
    k_register_symbol("strcmp",   (void *)kstrcmp);
    k_register_symbol("strncmp",  (void *)kstrncmp);
    k_register_symbol("strchr",   (void *)kstrchr);
    k_register_symbol("strstr",   (void *)kstrstr);
    k_register_symbol("memcpy",   (void *)kmemcpy);
    k_register_symbol("memmove",  (void *)kmemmove);
    k_register_symbol("memset",   (void *)kmemset);
    k_register_symbol("memcmp",   (void *)kmemcmp);
    k_register_symbol("strlen",   (void *)kstrlen);

    k_register_symbol("malloc",   (void *)kmalloc);
    k_register_symbol("free",     (void *)kfree);
    k_register_symbol("calloc",   (void *)kcalloc);
    k_register_symbol("realloc",  (void *)krealloc);

    k_register_symbol("XXH64",    (void *)XXH64);

    k_register_symbol("stbi_load_file", (void *)stbi_load_file);
    k_register_symbol("stbi_load_from_memory", (void *)stbi_load_from_memory);
    k_register_symbol("stbi_image_free", (void *)stbi_image_free);

    k_register_symbol("fopen",    (void *)kfopen);
    k_register_symbol("fclose",   (void *)kfclose);
    k_register_symbol("fread",    (void *)kfread);
    k_register_symbol("fwrite",   (void *)kfwrite);
    k_register_symbol("fseek",    (void *)kfseek);
    k_register_symbol("ftell",    (void *)kftell);
    k_register_symbol("fputs",    (void *)kfputs);
    k_register_symbol("fputc",    (void *)kfputc);
    k_register_symbol("fgetc",    (void *)kfgetc);
    k_register_symbol("fgets",    (void *)kfgets);
    k_register_symbol("ungetc",   (void *)kfungetc);
    k_register_symbol("fflush",   (void *)kfflush);
    k_register_symbol("rewind",   (void *)krewind);
    k_register_symbol("fprintf",  (void *)kfprintf);

    k_register_symbol("printf",   (void *)kprintf);
    k_register_symbol("sprintf",  (void *)ksprintf);
    k_register_symbol("putchar",  (void *)vga_putc);
    k_register_symbol("puts",     (void *)vga_puts);

    k_register_symbol("stdin",    (void *)&kstdin);
    k_register_symbol("stdout",   (void *)&kstdout);
    k_register_symbol("stderr",   (void *)&kstderr);
    k_register_symbol("errno",    (void *)&kerrno);

    k_register_symbol("exit",     (void *)kexit);

    k_register_symbol("snprintf", (void *)ksnprintf);
    k_register_symbol("atol",     (void *)katol);
    k_register_symbol("strtol",   (void *)katol);
    k_register_symbol("abort",    (void *)kexit);

    k_register_symbol("sys_minios_time",        (void *)sys_minios_time);
    k_register_symbol("sys_minios_kbd",         (void *)sys_minios_kbd);
    k_register_symbol("sys_minios_kbd_raw",     (void *)sys_minios_kbd_raw);
    k_register_symbol("sys_minios_vga_mode",    (void *)sys_minios_vga_mode);
    k_register_symbol("sys_minios_gfx_present", (void *)sys_minios_gfx_present);
    k_register_symbol("sys_minios_gfx_zoom",    (void *)sys_minios_gfx_zoom);
    k_register_symbol("sys_minios_pcspk_vol",   (void *)sys_minios_pcspk_vol);
    k_register_symbol("vga_fb_set_gfx_palette", (void *)vga_fb_set_gfx_palette);
    k_register_symbol("pcspk_init",             (void *)pcspk_init);
    k_register_symbol("pcspk_tone",             (void *)pcspk_tone);
    k_register_symbol("gfx_win_title",          (void *)&gfx_win_title);
}
