/** Docstring: Native system calls of a desktop program: display, keyboard,
 * pointer, clipboard, settings, machine figures, directory lists and names.
 *
 * Shared by every architecture. Each dispatcher (kernel/syscalls.c on x86-64,
 * arch/arm64/linux_sys.c) maps its own numbers here. Pointers come from the
 * program and pass a SANITIZE_* check before use.
 */
#include "kernel.h"
#include "sched.h"
#include "pledge.h"
#include "minifs.h"
#include "net.h"
#include "vga_fb.h"
#include "settings_model.h"
#include "settings.h"
#include "drivers/kbd.h"
#include "kernel/console_in.h"
#include "arch/hal_io.h"
#include "sanitize.h"
#include "sync.h"
#include "ktime.h"
#include "syscalls_desktop.h"

/* Attribute a composited frame to its program for the taskbar button: a
 * background job frames as itself (procs name), a legacy foreground run as
 * the launch name the shell recorded. Last frame wins, same as the pixels. */
static void gfx_note_compositor(void) {
    int pid = current_pid;
    if (user_program_active) return;
    if (pid > 0 && pid < MAX_PROCS && procs[pid].state != PROC_FREE &&
        procs[pid].name[0])
        vga_fb_set_gfx_program(procs[pid].name);
}

long sys_minios_time(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return (long)ktime_ms();
}

long sys_minios_kbd(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    (void)a1;
    /* Focus-owned PS/2: an unfocused reader touches no hardware, so a
     * background game and the shell never split the scancode stream. A
     * legacy foreground program owns everything (its shell is blocked). */
    if (!vga_fb_ps2_owner(current_pid)) return -1;
    if (kbd_raw_mode_get()) {
        if (!kbd_raw_empty()) return kbd_raw_pop();
        if (!kbd_available()) return -1;
        unsigned char sc;
        sc = hal_inb(HAL_PS2_DATA);
        /* WM-first: Alt+Tab / Super+Tab / Super+arrows / Alt+close work
         * while a game owns the keyboard; consumed bytes never reach it. */
        if (kbd_sys_raw_filter(sc)) return -1;
        return (long)sc;
    }
    if (kbd_q_empty()) return -1;
    return kbd_q_pop();
}

long sys_minios_palette(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    unsigned char *pal = (unsigned char *)a1;
    unsigned char tmp[768];
    int i;
    SANITIZE_RANGE(a1, 768);
    /* Copy in once: the caller must not mutate the palette between the
     * range check and the DAC/palette update. */
    for (i = 0; i < 768; i++) tmp[i] = pal[i];
    vga_fb_set_gfx_palette(tmp);
    return 0;
}

long sys_minios_kbd_raw(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    kbd_raw_mode_set((int)a1);
    kbd_flush_all();
    return 0;
}

long sys_minios_vga_mode(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    vga_mode_set((int)a1);
    if (a1) vga_gfx_ran_set(1);
    vga_fb_set_gfx_mode((int)a1);
    return 0;
}

long sys_minios_doom_frame(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    gfx_note_compositor();
    vga_fb_blit_gfx_window(); return 0;
}

/* Graphics window scale request (a1): 0 native, 1 2x nearest-neighbour
 * zoom for the 320x200 game window, 2 true fullscreen (aspect-fit to the
 * whole display, the WM view contract in wm_gfxview.h), 3 leave
 * fullscreen. Scalar only, no pointer to validate; anything else is
 * EINVAL, and 2/3 without a graphics program are EINVAL too, so an old
 * caller probing the call keeps its windowed behaviour. */
long sys_minios_gfx_zoom(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    extern int gfx_zoom_2x;
    if (a1 == MINIOS_GFX_ZOOM_FULLSCREEN || a1 == MINIOS_GFX_ZOOM_WINDOWED)
        return vga_fb_gfx_set_fullscreen(a1 == MINIOS_GFX_ZOOM_FULLSCREEN) ? -22 : 0;
    if (a1 < MINIOS_GFX_ZOOM_NATIVE || a1 > MINIOS_GFX_ZOOM_2X) return -22;
    gfx_zoom_2x = (int)a1;
    return 0;
}

long sys_minios_fb_info(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a5; (void)a6;
    int *wp = (int *)(unsigned long)a1;
    int *hp = (int *)(unsigned long)a2;
    int *pp = (int *)(unsigned long)a3;
    SANITIZE_RANGE(a1, sizeof(int));
    SANITIZE_RANGE(a2, sizeof(int));
    SANITIZE_RANGE(a3, sizeof(int));
    *wp = fb_width; *hp = fb_height; *pp = fb_pitch;
    /* Optional 4th out-word: 1 when the NK RGB back-buffer (NK_RGB_ADDR,
     * presented with GFX_PRESENT id 2) is mapped. Old kernels ignore a4
     * and leave the caller's word untouched, so ring 3 pre-zeroes it and
     * treats nonzero as available: full backwards compatibility. */
    if (a4) {
        int *rp = (int *)(unsigned long)a4;
        SANITIZE_RANGE(a4, sizeof(int));
        *rp = 1;
    }
    return 0;
}

/* MINFO sleep support: a timed park for ring-3 monitors, so a refresh
 * loop does not burn its whole quantum polling the clock (which would
 * pin the very CPU meter it draws at 100%). The sleeper arms a flag
 * and blocks on minfo_sleep_q; the 100 Hz audio tick listener wakes
 * the queue every tick and each sleeper re-checks its own deadline,
 * so concurrent sleepers with different deadlines and spurious wakes
 * are all harmless. The flag is set once and never cleared: after the
 * first sleep every tick pays one empty-queue wake_up_all, which
 * returns on the head check. Queue and tick registration happen at
 * boot (minfo_sleep_init from sched_init); without them sel 6 fails
 * closed with -EIO instead of hanging. Same block/wake discipline as
 * futex_wait (PROC_BLOCKED + schedule, woken to PROC_READY). */
static wait_queue_t minfo_sleep_q;
static volatile int minfo_sleep_armed;
static int minfo_sleep_ready;

void minfo_sleep_init(int tick_ok) {
    wq_init(&minfo_sleep_q);
    minfo_sleep_ready = tick_ok ? 1 : 0;
}

void minfo_tick_wake(void *ctx) {
    (void)ctx;
    if (minfo_sleep_armed)
        wake_up_all(&minfo_sleep_q);
}
/* MINFO (251): multiplexed kernel-statistics read for ring-3 monitors.
 * a1 selects, a2/a3 take two long out-words (two only, so every call
 * fits the three-argument inline-syscall form miniGCC supports):
 * 0 = heap used/free KB, 1 = ramdisk used/cap KB, 2 = MiniFS
 * free/total blocks (0/0 when unmounted), 3 = cpu total/idle 100 Hz
 * ticks, 4 = cpu count/uptime seconds, 5 = clear the caller's terminal
 * view (same as the `clear` builtin). Anything else is -EINVAL. Each
 * out-word is range-checked before it is written, so a bad pointer is
 * -EFAULT with nothing stored. Snapshot discipline like schedtop:
 * counters are read without locks (single aligned words) and values
 * may skew by one tick, never corrupt. */
long sys_minios_minfo(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a4; (void)a5; (void)a6;
    if (a1 == 0) {
        unsigned long *used = (unsigned long *)(unsigned long)a2;
        unsigned long *freeb = (unsigned long *)(unsigned long)a3;
        unsigned long hu = 0, hf = 0, ha = 0;
        SANITIZE_RANGE(a2, sizeof(unsigned long));
        SANITIZE_RANGE(a3, sizeof(unsigned long));
        dlmalloc_usage(&hu, &hf, &ha);
        (void)ha;
        *used = hu / 1024;
        *freeb = hf / 1024;
        return 0;
    }
    if (a1 == 1) {
        unsigned long *rd_used = (unsigned long *)(unsigned long)a2;
        unsigned long *rd_cap = (unsigned long *)(unsigned long)a3;
        unsigned ru = 0, rc = 0, rm = 0;
        SANITIZE_RANGE(a2, sizeof(unsigned long));
        SANITIZE_RANGE(a3, sizeof(unsigned long));
        ramdisk_usage(&ru, &rc, &rm);
        (void)rm;
        *rd_used = ru / 1024;
        *rd_cap = rc / 1024;
        return 0;
    }
    if (a1 == 2) {
        unsigned long *fs_free = (unsigned long *)(unsigned long)a2;
        unsigned long *fs_total = (unsigned long *)(unsigned long)a3;
        SANITIZE_RANGE(a2, sizeof(unsigned long));
        SANITIZE_RANGE(a3, sizeof(unsigned long));
        *fs_free = 0;
        *fs_total = 0;
        if (minifs_is_mounted()) {
            unsigned int fb = 0, tb = 0, fi = 0, ti = 0;
            minifs_usage(&fb, &tb, &fi, &ti);
            (void)fi; (void)ti;
            *fs_free = fb;
            *fs_total = tb;
        }
        return 0;
    }
    if (a1 == 3) {
        unsigned long *ticks = (unsigned long *)(unsigned long)a2;
        unsigned long *idle = (unsigned long *)(unsigned long)a3;
        unsigned long id = 0;
        int c;
        SANITIZE_RANGE(a2, sizeof(unsigned long));
        SANITIZE_RANGE(a3, sizeof(unsigned long));
        for (c = 0; c < cpu_count && c < MAX_CPUS; c++)
            id += cpu_idle_ticks[c];
        *ticks = (unsigned long)sys_ticks;
        *idle = id;
        return 0;
    }
    if (a1 == 4) {
        unsigned long *count = (unsigned long *)(unsigned long)a2;
        unsigned long *up = (unsigned long *)(unsigned long)a3;
        SANITIZE_RANGE(a2, sizeof(unsigned long));
        SANITIZE_RANGE(a3, sizeof(unsigned long));
        *count = (unsigned long)cpu_count;
        *up = (unsigned long)(sys_ticks / 100);
        return 0;
    }
    if (a1 == 5) {
        if (vga_fb_active)
            term_clear();
        else
            vga_clear();
        return 0;
    }
    if (a1 == 6) {
        long ms = a2;
        unsigned long until;
        if (!minfo_sleep_ready) return -5;
        if (ms < 0) ms = 0;
        if (ms > 60000) ms = 60000;
        if (ms == 0) return 0;
        until = (unsigned long)sys_ticks + (unsigned long)(ms / 10) + 1;
        minfo_sleep_armed = 1;
        while ((long)((unsigned long)sys_ticks - until) < 0)
            sleep_on(&minfo_sleep_q);
        return 0;
    }
    return -22;
}

long sys_minios_mouse(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    int *m = (int *)(unsigned long)a1;
    int mx;
    int my;
    int mb;
    int mw;
    irqflags_t flags;
    SANITIZE_RANGE(a1, 4 * sizeof(int));
    if (!vga_fb_ps2_owner(current_pid)) return -1;
    flags = spin_save_irq();
    mx = mouse_state.x;
    my = mouse_state.y;
    mb = mouse_state.buttons;
    mw = mouse_state.wheel;
    mouse_state.wheel = 0;
    spin_restore_irq(flags);
    vga_fb_gfx_map_mouse(&mx, &my);
    m[0] = mx;
    m[1] = my;
    m[2] = mb;
    m[3] = mw;
    return 0;
}

long sys_minios_nk_frame(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    if (a1)
        SANITIZE_RANGE(a1, 2 * sizeof(int));
    gfx_note_compositor();
    vga_fb_blit_nk_window();
    if (a1) {
        int *o = (int *)(unsigned long)a1;
        vga_fb_gfx_origin(&o[0], &o[1]);
    }
    return 0;
}

long sys_minios_gfx_title(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    const char *t = (const char *)(unsigned long)a1;
    if (!t) return EFAULT;
    SANITIZE_STR(t, 32);
    extern const char *gfx_win_title;
    static char title_buf[32];
    int i;
    for (i = 0; i < 31 && ((const char *)t)[i]; i++)
        title_buf[i] = ((const char *)t)[i];
    title_buf[i] = 0;
    gfx_win_title = title_buf;
    return 0;
}

/* Generic window present (boyscout fix for app-specific syscalls):
 * a1 = buffer id (0 = 320x200 game buffer, 1 = 800x360 indexed NK buffer,
 *      2 = 800x360 RGB NK buffer at NK_RGB_ADDR,
 *      3 = caller-sized XRGB surface, a3 x a4 pixels, see minios_abi.h),
 * a2 = optional user int[2] for the content origin (NK paths only).
 * DOOM_FRAME (211) and NK_FRAME (220) stay as compat aliases. */
long sys_minios_gfx_present(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a6;
    if (a1 == MINIOS_GFX_BUF_XRGB) {
        if (a2) SANITIZE_RANGE(a2, MINIOS_GFX_VIEW_WORDS * sizeof(int));
        if (a5) SANITIZE_RANGE(a5, sizeof(int));
        if (a3 != 0 || a4 != 0) {
            gfx_note_compositor();
            if (!vga_fb_blit_xrgb_window(a3, a4)) return -EINVAL;
        }
        if (a2) {
            int *o = (int *)(unsigned long)a2;
            vga_fb_gfx_origin(&o[MINIOS_GFX_VIEW_X], &o[MINIOS_GFX_VIEW_Y]);
            vga_fb_gfx_area(&o[MINIOS_GFX_VIEW_W], &o[MINIOS_GFX_VIEW_H]);
        }
        if (a5) *(int *)(unsigned long)a5 = (int)gfx_xrgb_bytes;
        return 0;
    }
    if (a1 == 1) {
        if (a2)
            SANITIZE_RANGE(a2, 2 * sizeof(int));
        gfx_note_compositor();
        vga_fb_blit_nk_window();
        if (a2) {
            int *o = (int *)(unsigned long)a2;
            vga_fb_gfx_origin(&o[0], &o[1]);
        }
        return 0;
    }
    if (a1 == MINIOS_GFX_BUF_NK_RGB) {
        if (a2)
            SANITIZE_RANGE(a2, 2 * sizeof(int));
        gfx_note_compositor();
        vga_fb_blit_nk_rgb_window();
        if (a2) {
            int *o = (int *)(unsigned long)a2;
            vga_fb_gfx_origin(&o[0], &o[1]);
        }
        return 0;
    }
    gfx_note_compositor();
    vga_fb_blit_gfx_window();
    return 0;
}

long sys_minios_dir_list(long a1, long a2, long a3, long a4, long a5, long a6) {
    char resolved[RAMDISK_FNAME_LEN];
    char dir[RAMDISK_FNAME_LEN];
    char *out;
    unsigned long cap;
    unsigned long used = 0;
    long count = 0;
    int i, n;
    irqflags_t flags;
    (void)a4; (void)a5; (void)a6;
    SANITIZE_STR(a1, RAMDISK_FNAME_LEN);
    if (a3 <= 0 || a3 > 65536) return -22;
    cap = (unsigned long)a3;
    SANITIZE_RANGE(a2, cap);
    if (!fs_resolve((const char *)a1, resolved, sizeof(resolved))) return -36;
    {
        long veiled = unveil_check(resolved, UNVEIL_R);
        if (veiled) return veiled;
    }
    {
        unsigned len = (unsigned)kstrlen(resolved);
        if (len + 2 >= sizeof(dir)) return -36;
        kmemcpy(dir, resolved, len + 1);
        if (len > 0 && dir[len - 1] != '/') { dir[len] = '/'; dir[len + 1] = 0; len++; }
        else if (len == 0) { dir[0] = 0; len = 0; }
        if (!fs_dir_exists(len ? dir : "")) {
            if (len == 0) { }
            else return -2;
        }
    }
    out = (char *)a2;
    {
        unsigned plen;
        RDFile *files[RAMDISK_MAX_FILES];
        spin_lock_irqsave(&fs_lock, &flags);
        plen = (unsigned)kstrlen(dir);
        n = ramdisk_list(files, RAMDISK_MAX_FILES);
        for (i = 0; i < n; i++) {
            const char *nm = files[i]->name;
            unsigned long nl;
            const char *rel;
            const char *slash;
            unsigned long comp_len;
            int k, dup = 0;
            if (plen && kstrncmp(nm, dir, plen) != 0) continue;
            rel = nm + plen;
            if (!rel[0]) continue;
            slash = kstrchr(rel, '/');
            if (slash) comp_len = (unsigned long)(slash - rel) + 1;
            else comp_len = (unsigned long)kstrlen(rel);
            if (comp_len == 0 || comp_len >= RAMDISK_FNAME_LEN) continue;
            for (k = 0; k < (int)used; ) {
                unsigned long el = kstrlen(out + k) + 1;
                if (el == comp_len + 1 && kstrncmp(out + k, rel, comp_len) == 0) { dup = 1; break; }
                k += (int)el;
            }
            if (dup) continue;
            nl = comp_len + 1;
            if (used + nl > cap) break;
            kmemcpy(out + used, rel, comp_len);
            out[used + comp_len] = 0;
            used += nl;
            count++;
        }
    }
    if (minifs_is_mounted()) {
        char bare[RAMDISK_FNAME_LEN];
        unsigned dl = (unsigned)kstrlen(dir);
        int ino = MINIFS_ROOT_INODE;
        kmemcpy(bare, dir, dl + 1);
        while (dl > 0 && bare[dl - 1] == '/') bare[--dl] = 0;
        if (dl > 0) {
            int r = minifs_resolve_path(bare);
            MiniFSInode st;
            if (r < 0 || minifs_stat(r, &st) < 0 ||
                (st.mode & MINIFS_S_IFDIR) != MINIFS_S_IFDIR)
                ino = -1;
            else ino = r;
        }
        if (ino >= 0) {
            MiniFSDirEntry de;
            char mname[RAMDISK_FNAME_LEN];
            int idx = 0;
            while (minifs_dir_read(ino, idx, &de, mname) == 0) {
                MiniFSInode st;
                int isdir = 0;
                unsigned long ml, nl;
                int k, dup = 0;
                idx++;
                if (de.inode == 0 || !mname[0]) continue;
                if (minifs_stat(de.inode, &st) < 0) continue;
                isdir = ((st.mode & MINIFS_S_IFDIR) == MINIFS_S_IFDIR);
                ml = (unsigned long)kstrlen(mname);
                if (ml == 0 || ml + (unsigned long)(isdir ? 1 : 0) >= RAMDISK_FNAME_LEN) continue;
                for (k = 0; k < (int)used; ) {
                    unsigned long el = kstrlen(out + k) + 1;
                    unsigned long base = el - ((out[k + el - 2] == '/') ? 1 : 0) - 1;
                    if (base == ml && kstrncmp(out + k, mname, ml) == 0) { dup = 1; break; }
                    k += (int)el;
                }
                if (dup) continue;
                nl = ml + (unsigned long)(isdir ? 1 : 0) + 1;
                if (used + nl > cap) break;
                kmemcpy(out + used, mname, ml);
                if (isdir) out[used + ml] = '/';
                out[used + nl - 1] = 0;
                used += nl;
                count++;
            }
        }
    }
    spin_unlock_irqrestore(&fs_lock, flags);
    return count;
}

/* Shared text clipboard (syscalls 249-250): SET copies len bytes in
 * (refused past 4096, never truncated), GET copies out up to cap
 * (refused when empty or undersize, never a partial paste). All
 * pointers validated at the boundary; kernel addresses fail with
 * -EFAULT before entry. */
long sys_minios_clip_set(long a1, long a2, long a3, long a4, long a5, long a6) {
    const char *data = (const char *)a1;
    long len = a2;
    (void)a3; (void)a4; (void)a5; (void)a6;
    SANITIZE_LEN_NEG(len);
    if (len == 0) { clip_clear(); return 0; }
    SANITIZE_RANGE(a1, len);
    if ((unsigned long)len > 4096u) return -22;
    return clip_set(data, (unsigned long)len);
}

long sys_minios_clip_get(long a1, long a2, long a3, long a4, long a5, long a6) {
    char *out = (char *)a1;
    long cap = a2;
    char *kbuf;
    int n;
    (void)a3; (void)a4; (void)a5; (void)a6;
    SANITIZE_LEN_NEG(cap);
    if (cap == 0) return -22;
    SANITIZE_RANGE(a1, cap);
    kbuf = kmalloc((unsigned)cap);
    if (!kbuf) return -12;
    n = clip_get(kbuf, (unsigned long)cap);
    if (n >= 0) kmemcpy(out, kbuf, (unsigned long)n);
    kfree(kbuf);
    return n;
}

/** Docstring: System settings (340). a1 = MINIOS_SETTING_ROW: a2 row, a3
 * buffer of a4 bytes, returns the row's length or -2 past the last one.
 * a1 = MINIOS_SETTING_SET: a2 key, a3 value; applied and saved at once. */
long sys_minios_setting(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a5; (void)a6;
    if (a1 == MINIOS_SETTING_ROW) {
        char row[SETTINGS_ROW_MAX];
        int n;
        SANITIZE_LEN_NEG(a4);
        SANITIZE_RANGE(a3, a4);
        n = settings_describe((int)a2, row);
        if (n < 0) return n;
        if (n >= a4) return -34;
        kmemcpy((void *)a3, row, (unsigned)n + 1);
        return n;
    }
    if (a1 == MINIOS_SETTING_SET) {
        char key[SET_KEY_MAX], value[SET_VALUE_MAX];
        int i, rc;
        SANITIZE_STR(a2, SET_KEY_MAX);
        SANITIZE_STR(a3, SET_VALUE_MAX);
        for (i = 0; i < SET_KEY_MAX - 1 && ((const char *)a2)[i]; i++) key[i] = ((const char *)a2)[i];
        key[i] = 0;
        for (i = 0; i < SET_VALUE_MAX - 1 && ((const char *)a3)[i]; i++) value[i] = ((const char *)a3)[i];
        value[i] = 0;
        rc = settings_set(key, value);
        if (rc == 0) settings_poll(1);
        return rc;
    }
    return -22;
}

long sys_minios_dns(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    SANITIZE_STR(a1, 255);
    return net_sys_dns(a1);
}

/* Raw keystroke read for fullscreen ring-3 programs (vedit): one byte
 * from the serial + PS/2 multiplexer with no line buffering, no echo and
 * no scrollback detour. a1 == 0 polls (-1 when idle, so user space can
 * bound its own escape-sequence timeout); otherwise blocks until a byte.
 * Bytes are the same CSI form both consoles carry, PS/2 included. */
long sys_minios_getc_raw(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    if (!vga_fb_ps2_owner(current_pid)) return -1;
    if (current_pid == 0 || user_program_active || shell_fg_active) {
        if (a1 == 0) return (long)console_raw_try();
        return (long)console_raw_get();
    }
    if (a1 == 0) return (long)console_job_try();
    return (long)console_job_get();
}

long sys_minios_rtc(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a4; (void)a5; (void)a6;
    int *hp = (int *)(unsigned long)a1;
    int *mp = (int *)(unsigned long)a2;
    int *sp = (int *)(unsigned long)a3;
    SANITIZE_RANGE(a1, sizeof(int));
    SANITIZE_RANGE(a2, sizeof(int));
    SANITIZE_RANGE(a3, sizeof(int));
    int h, m, s;
    if (!rtc_read_tod(&h, &m, &s)) return -5;
    *hp = h; *mp = m; *sp = s;
    return 0;
}

long sys_minios_pcspk_vol(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    int v = (int)a1;
    if (v < 0) return (long)pcspk_get_volume();
    if (v > 100) v = 100;
    pcspk_set_volume((unsigned)v);
    return (long)pcspk_get_volume();
}
