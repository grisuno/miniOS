/** platform_minios.c - MiniOS implementation of FreeDom's gui/platform.h.
 *
 * Contract: FreeDom spec/platform.md plus docs/spec/network.md (freedom-gui).
 * The caller-sized XRGB surface (MINIOS_GFX_XRGB_ADDR) is the only one a
 * process owns, so the most recently opened window is the visible one and
 * receives input; the window manager draws the chrome and the pointer. The
 * floating window takes almost the whole display and the browser adopts the
 * content area the window manager reports, so a tile or fullscreen re-flows
 * the page at 1:1 instead of stretching it. FreeDom paints into a heap ARGB32
 * Cairo surface; present copies it out and hands it to GFX_PRESENT. Every
 * MiniOS call goes through the Linux syscall ABI with numbers from
 * minios_abi.h.
 */
#define _GNU_SOURCE

#include "platform.h"

#include <errno.h>
#include <limits.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "minios_call.h"
#include "ps2_keymap.h"

/** Granularity of the input wait loop, in milliseconds. */
#define FREEDOM_GUI_TICK_MS 10L
/** Keyboard bytes drained per input pump, so a stuck controller cannot spin. */
#define FREEDOM_GUI_KBD_DRAIN_MAX 64
/** GFX_SET_TITLE accepts at most this many bytes. */
#define FREEDOM_GUI_TITLE_MAX 31
/** Kernel clipboard capacity (kernel/clip.c CLIP_MAX); longer text is refused. */
#define FREEDOM_GUI_CLIP_MAX 4096L
/** malloc arenas: one, the main arena (see minios_malloc_single_arena). */
#define FREEDOM_GUI_MALLOC_ARENAS 1

/** SYS_MOUSE reply: x, y, buttons, wheel delta. */
#define FREEDOM_GUI_MOUSE_WORDS 4
#define FREEDOM_GUI_MOUSE_X 0
#define FREEDOM_GUI_MOUSE_Y 1
#define FREEDOM_GUI_MOUSE_BUTTONS 2
#define FREEDOM_GUI_MOUSE_WHEEL 3
/** SYS_MOUSE button bits in PF_BUTTON order. */
#define FREEDOM_GUI_BUTTONS 3
/** X11 keysym of F4: Alt+F4 asks the visible window to close. */
#define FREEDOM_GUI_KEY_F4 0xffc1u
/** Display pixels the floating window leaves free on each axis, so the
 * title bar, the taskbar and an edge of the desktop stay reachable. */
#define FREEDOM_GUI_FLOAT_MARGIN_X 32
#define FREEDOM_GUI_FLOAT_MARGIN_Y 72
/** Smallest layout size the chrome is usable at; a tinier tile is presented
 * at this size and scaled down by the window manager. */
#define FREEDOM_GUI_MIN_W 480
#define FREEDOM_GUI_MIN_H 300

/** One step of shrinking a size the surface cannot hold: keep 31/32 of each
 * axis, so the shape stays and the window manager scales it back up. */
#define FREEDOM_GUI_FIT_NUM 31
#define FREEDOM_GUI_FIT_DEN 32

static const uint32_t freedom_gui_buttons[FREEDOM_GUI_BUTTONS] = {
    PF_BUTTON_LEFT, PF_BUTTON_RIGHT, PF_BUTTON_MIDDLE
};

struct pf_window {
    pf_display        *d;
    pf_window         *below;   /* the window shown again when this one closes */
    pf_window_handlers h;
    void              *ud;
    cairo_surface_t   *cairo;
    int                width, height;
    unsigned           states;  /* PF_STATE_* */
    int                pending; /* configure + ready not yet delivered */
    char               title[FREEDOM_GUI_TITLE_MAX + 1];
};

struct pf_display {
    pf_window *top;
    ps2_state  kbd;
    uint8_t    held[PS2_CODE_LIMIT];       /* key currently down */
    uint8_t    repeat_ok[PS2_CODE_LIMIT];  /* handler asked to repeat it */
    pf_key     down[PS2_CODE_LIMIT];       /* the press of each held key, replayed on its release */
    unsigned   mods;                       /* KE_MOD_* as of the last key event */
    int        origin[2];                  /* content origin from GFX_PRESENT */
    int        float_w, float_h;           /* size of the floating window */
    int        capacity;                   /* bytes behind the XRGB surface */
    int        ptr_inside;
    int        ptr_x, ptr_y;
    int        buttons;
    int        zoomed;
    int        frame_reported;
};

/* ---------------------------------------------------------------- syscalls */

/* Presents a w x h frame of the XRGB surface, or only queries the view when
 * both are 0. view receives the content origin and the area the window
 * manager dictates (0 x 0 while floating). Returns the kernel's answer. */
static long gfx_view(int w, int h, int view[MINIOS_GFX_VIEW_WORDS], int *capacity) {
    return minios_call5(MINIOS_SYS_GFX_PRESENT, (long)MINIOS_GFX_BUF_XRGB, (long)(view), (long)w, (long)h, (long)(capacity));
}

static int clamp_int(int v, int lo, int hi) {
    return v < lo ? lo : v > hi ? hi : v;
}

static long now_ms(void) {
    return minios_call1(MINIOS_SYS_TIME, 0L);
}

static void set_title(const char *title) {
    char buf[FREEDOM_GUI_TITLE_MAX + 1];
    size_t n = strlen(title);
    if (n > FREEDOM_GUI_TITLE_MAX) {
        n = FREEDOM_GUI_TITLE_MAX;
        while (n > 0 && ((unsigned char)title[n] & 0xC0u) == 0x80u) n--;
    }
    memcpy(buf, title, n);
    buf[n] = '\0';
    (void)minios_call1(MINIOS_SYS_GFX_SET_TITLE, buf);
}

/* ---------------------------------------------------------------- display */

/* One malloc arena for every thread, set before main (and so before any
 * thread exists, in the browser and in every exec'd tab worker). glibc
 * gives each new thread arena a 64 MB address-space reservation; the
 * MiniOS user window leaves brk and mmap about 140 MB together, so a
 * single extra arena starved the browser until malloc returned NULL. */
__attribute__((constructor)) static void minios_malloc_single_arena(void) {
    (void)mallopt(M_ARENA_MAX, FREEDOM_GUI_MALLOC_ARENAS);
}

/* Run as a process, never in the shell's pid-0 exec frame: the browser's
 * fetch threads, renderer fork and /proc/self/exe tab workers need real
 * process semantics (minios_abi.h, process note). */
struct minios_process_note {
    uint32_t namesz;
    uint32_t descsz;
    uint32_t type;
    char     name[sizeof MINIOS_NOTE_NAME];
    uint32_t desc;
};

__attribute__((section(".note.minios.process"), used, aligned(4)))
static const struct minios_process_note freedom_gui_process_note = {
    sizeof MINIOS_NOTE_NAME, sizeof(uint32_t), MINIOS_NOTE_PROCESS, MINIOS_NOTE_NAME, 1u
};

/* Largest size of the same shape as w x h that the surface can hold. */
static void fit_surface(int *w, int *h, long capacity) {
    while ((long)*w * *h * (long)MINIOS_GFX_XRGB_BPP > capacity) {
        *w = (int)((long)*w * FREEDOM_GUI_FIT_NUM / FREEDOM_GUI_FIT_DEN);
        *h = (int)((long)*h * FREEDOM_GUI_FIT_NUM / FREEDOM_GUI_FIT_DEN);
    }
}

pf_status pf_display_open(pf_display **out) {
    if (out == NULL) return PF_ERR_NULL_ARG;
    *out = NULL;
    int view[MINIOS_GFX_VIEW_WORDS] = { 0, 0, 0, 0 };
    int fb_w = 0, fb_h = 0, pitch = 0, capacity = 0;
    if (minios_call4(MINIOS_SYS_FB_INFO, &fb_w, &fb_h, &pitch, 0L) != 0) return PF_ERR_UNSUPPORTED;
    if (gfx_view(0, 0, view, &capacity) != 0 || capacity <= 0) return PF_ERR_UNSUPPORTED;
    int fw = clamp_int(fb_w - FREEDOM_GUI_FLOAT_MARGIN_X, FREEDOM_GUI_MIN_W, INT_MAX);
    int fh = clamp_int(fb_h - FREEDOM_GUI_FLOAT_MARGIN_Y, FREEDOM_GUI_MIN_H, INT_MAX);
    if ((long)FREEDOM_GUI_MIN_W * FREEDOM_GUI_MIN_H * (long)MINIOS_GFX_XRGB_BPP > (long)capacity)
        return PF_ERR_UNSUPPORTED;
    fit_surface(&fw, &fh, capacity);
    pf_display *d = (pf_display *)calloc(1, sizeof *d);
    if (d == NULL) return PF_ERR_OOM;
    d->float_w = fw;
    d->float_h = fh;
    d->capacity = capacity;
    ps2_init(&d->kbd);
    d->ptr_x = -1;
    d->ptr_y = -1;
    (void)minios_call1(MINIOS_SYS_VGA_MODE, 1L);
    (void)minios_call1(MINIOS_SYS_KBD_RAW, 1L);
    *out = d;
    return PF_OK;
}

void pf_display_close(pf_display *d) {
    if (d == NULL) return;
    while (d->top != NULL) pf_window_close(d->top);
    if (d->zoomed) (void)minios_call1(MINIOS_SYS_GFX_ZOOM, (long)MINIOS_GFX_ZOOM_WINDOWED);
    (void)minios_call1(MINIOS_SYS_KBD_RAW, 0L);
    (void)minios_call1(MINIOS_SYS_VGA_MODE, 0L);
    free(d);
}

unsigned pf_display_mods(const pf_display *d) {
    return d != NULL ? d->mods : 0;
}

void pf_display_flush(pf_display *d) {
    (void)d;
}

void pf_display_set_cursor(pf_display *d, pf_cursor c) {
    (void)d;
    (void)c;
}

/* ---------------------------------------------------------------- input */

static int deliver_pending(pf_display *d) {
    pf_window *w = d->top;
    if (w == NULL || !w->pending) return 0;
    w->pending = 0;
    if (w->h.decoration) w->h.decoration(w->ud, 0);
    if (w->h.configure) w->h.configure(w->ud, w->width, w->height, w->states);
    if (w->h.ready) w->h.ready(w->ud);
    return 1;
}

static void key_event(pf_display *d, const ps2_key *k, int kind) {
    if (k->code >= PS2_CODE_LIMIT) return;
    d->mods = k->mods;
    if (kind == PS2_EV_RELEASE) {
        int was_held = d->held[k->code];
        d->held[k->code] = 0;
        d->repeat_ok[k->code] = 0;
        pf_window *top = d->top;
        if (was_held && top != NULL && top->h.key_up != NULL) top->h.key_up(top->ud, &d->down[k->code]);
        return;
    }
    pf_window *w = d->top;
    if (w == NULL) return;
    if (k->sym == FREEDOM_GUI_KEY_F4 && (k->mods & KE_MOD_ALT)) {
        if (w->h.close) w->h.close(w->ud);
        return;
    }
    int repeat = d->held[k->code];
    if (repeat && !d->repeat_ok[k->code]) return;
    d->held[k->code] = 1;
    if (w->h.key == NULL) { d->repeat_ok[k->code] = 0; return; }
    pf_key pk;
    memset(&pk, 0, sizeof pk);
    pk.sym = k->sym;
    memcpy(pk.text, k->text, sizeof k->text);
    pk.text_len = k->text_len;
    pk.mods = k->mods;
    pk.repeat = repeat;
    pk.code = k->code;
    d->down[k->code] = pk;
    d->down[k->code].repeat = 0;
    d->repeat_ok[k->code] = (uint8_t)(w->h.key(w->ud, &pk) != 0);
}

/* Adopts the window manager's view: the origin follows a window dragged while
 * the page is idle, and a new content area (tile, fullscreen, back to
 * floating) reconfigures the visible window so the page re-flows. */
static void adopt_view(pf_display *d, const int view[MINIOS_GFX_VIEW_WORDS]) {
    pf_window *w = d->top;
    d->origin[0] = view[MINIOS_GFX_VIEW_X];
    d->origin[1] = view[MINIOS_GFX_VIEW_Y];
    if (w == NULL) return;
    int width = d->float_w, height = d->float_h;
    int managed = view[MINIOS_GFX_VIEW_W] > 0 && view[MINIOS_GFX_VIEW_H] > 0;
    if (managed) {
        width = clamp_int(view[MINIOS_GFX_VIEW_W], FREEDOM_GUI_MIN_W, INT_MAX);
        height = clamp_int(view[MINIOS_GFX_VIEW_H], FREEDOM_GUI_MIN_H, INT_MAX);
        fit_surface(&width, &height, d->capacity);
    } else if (d->zoomed) {
        d->zoomed = 0;
        w->states &= ~(PF_STATE_MAXIMIZED | PF_STATE_FULLSCREEN);
        w->pending = 1;
    }
    if (width == w->width && height == w->height) return;
    w->width = width;
    w->height = height;
    w->pending = 1;
}

static void poll_view(pf_display *d) {
    int view[MINIOS_GFX_VIEW_WORDS] = { 0, 0, 0, 0 };
    if (d->frame_reported && gfx_view(0, 0, view, NULL) == 0) adopt_view(d, view);
}

static int pump_keyboard(pf_display *d) {
    int handled = 0;
    for (int i = 0; i < FREEDOM_GUI_KBD_DRAIN_MAX; ++i) {
        long sc = minios_call1(MINIOS_SYS_KBD, 0L);
        if (sc < 0) break;
        ps2_key k;
        int kind = ps2_feed(&d->kbd, (uint8_t)sc, &k);
        if (kind == PS2_EV_NONE) continue;
        key_event(d, &k, kind);
        handled = 1;
    }
    return handled;
}

static int pump_mouse(pf_display *d) {
    int m[FREEDOM_GUI_MOUSE_WORDS] = { 0, 0, 0, 0 };
    pf_window *w = d->top;
    if (w == NULL || minios_call1(MINIOS_SYS_MOUSE, m) != 0) return 0;
    int handled = 0;
    int x = m[FREEDOM_GUI_MOUSE_X] - d->origin[0];
    int y = m[FREEDOM_GUI_MOUSE_Y] - d->origin[1];
    int inside = x >= 0 && y >= 0 && x < w->width && y < w->height;
    if (inside && !d->ptr_inside) {
        d->ptr_inside = 1;
        d->ptr_x = x;
        d->ptr_y = y;
        if (w->h.pointer_enter) w->h.pointer_enter(w->ud, x, y);
        handled = 1;
    } else if (!inside && d->ptr_inside) {
        d->ptr_inside = 0;
        if (w->h.pointer_leave) w->h.pointer_leave(w->ud);
        handled = 1;
    } else if (inside && (x != d->ptr_x || y != d->ptr_y)) {
        d->ptr_x = x;
        d->ptr_y = y;
        if (w->h.pointer_motion) w->h.pointer_motion(w->ud, x, y);
        handled = 1;
    }
    int b = m[FREEDOM_GUI_MOUSE_BUTTONS];
    for (int i = 0; i < FREEDOM_GUI_BUTTONS; ++i) {
        int bit = 1 << i;
        if ((b & bit) == (d->buttons & bit)) continue;
        int pressed = (b & bit) != 0;
        if (pressed && !inside) continue;
        d->buttons = pressed ? (d->buttons | bit) : (d->buttons & ~bit);
        if (d->top != w) return 1;
        if (w->h.pointer_button) w->h.pointer_button(w->ud, freedom_gui_buttons[i], pressed);
        handled = 1;
    }
    int wheel = m[FREEDOM_GUI_MOUSE_WHEEL];
    if (wheel != 0 && inside && d->top == w) {
        /* kernel stores one up tick as -1 (PS/2 Intelli bytes, HID mirrored) */
        if (w->h.pointer_axis) w->h.pointer_axis(w->ud, (double)wheel, 0);
        handled = 1;
    }
    return handled;
}

int pf_display_wait(pf_display *d, struct pollfd *extra, int n, int timeout_ms) {
    if (d == NULL || n < 0 || n > PF_WAIT_MAX_EXTRA || (n > 0 && extra == NULL))
        return PF_WAIT_FATAL;
    for (int i = 0; i < n; ++i) extra[i].revents = 0;
    if (deliver_pending(d)) return PF_WAIT_EVENTS;
    long start = now_ms();
    for (;;) {
        poll_view(d);
        int handled = pump_keyboard(d);
        handled |= pump_mouse(d);
        handled |= deliver_pending(d);
        if (n > 0) {
            int pr = poll(extra, (nfds_t)n, 0);
            if (pr > 0) return PF_WAIT_EVENTS;
            if (pr < 0 && errno != EINTR) return PF_WAIT_FATAL;
        }
        if (handled) return PF_WAIT_EVENTS;
        long elapsed = now_ms() - start;
        if (timeout_ms >= 0 && elapsed >= (long)timeout_ms) return PF_WAIT_TIMEOUT;
        /* The descriptors end the pause early; input is polled each slice. */
        long slice = FREEDOM_GUI_TICK_MS;
        if (timeout_ms >= 0 && (long)timeout_ms - elapsed < slice) slice = (long)timeout_ms - elapsed;
        (void)poll(extra, (nfds_t)n, (int)slice);
    }
}

/* ---------------------------------------------------------------- clipboard */

int pf_clipboard_available(const pf_display *d) {
    return d != NULL;
}

pf_status pf_clipboard_set_text(pf_display *d, const char *text) {
    if (d == NULL || text == NULL) return PF_ERR_NULL_ARG;
    size_t len = strlen(text);
    if (len > (size_t)FREEDOM_GUI_CLIP_MAX) return PF_ERR_IO;
    return minios_call2(MINIOS_SYS_CLIP_SET, text, (long)len) == 0 ? PF_OK : PF_ERR_IO;
}

/* The kernel clipboard carries text only. */
pf_status pf_clipboard_set_png(pf_display *d, const char *png, size_t len) {
    if (d == NULL || png == NULL || len == 0) return PF_ERR_NULL_ARG;
    return PF_ERR_UNSUPPORTED;
}

pf_status pf_clipboard_get_text(pf_display *d, char **out, size_t *out_len) {
    if (out != NULL) *out = NULL;
    if (out_len != NULL) *out_len = 0;
    if (d == NULL || out == NULL) return PF_ERR_NULL_ARG;
    char *buf = (char *)malloc((size_t)FREEDOM_GUI_CLIP_MAX + 1);
    if (buf == NULL) return PF_ERR_OOM;
    long got = minios_call2(MINIOS_SYS_CLIP_GET, buf, FREEDOM_GUI_CLIP_MAX);
    if (got <= 0) { free(buf); return PF_ERR_UNSUPPORTED; }
    buf[got] = '\0';
    *out = buf;
    if (out_len != NULL) *out_len = (size_t)got;
    return PF_OK;
}

/* ---------------------------------------------------------------- window */

pf_status pf_window_open(pf_display *d, const pf_window_opts *o,
                         const pf_window_handlers *h, void *ud, pf_window **out) {
    if (out != NULL) *out = NULL;
    if (d == NULL || o == NULL || h == NULL || out == NULL) return PF_ERR_NULL_ARG;
    pf_window *w = (pf_window *)calloc(1, sizeof *w);
    if (w == NULL) return PF_ERR_OOM;
    w->d = d;
    w->h = *h;
    w->ud = ud;
    w->width = (d->top != NULL) ? d->top->width : d->float_w;
    w->height = (d->top != NULL) ? d->top->height : d->float_h;
    w->states = (d->top != NULL) ? d->top->states : 0u;
    w->pending = 1;
    snprintf(w->title, sizeof w->title, "%s", o->title != NULL ? o->title : "");
    w->below = d->top;
    d->top = w;
    d->ptr_inside = 0;
    set_title(w->title);
    *out = w;
    return PF_OK;
}

void pf_window_close(pf_window *w) {
    if (w == NULL) return;
    pf_display *d = w->d;
    for (pf_window **pp = &d->top; *pp != NULL; pp = &(*pp)->below) {
        if (*pp == w) { *pp = w->below; break; }
    }
    if (w->cairo != NULL) cairo_surface_destroy(w->cairo);
    free(w);
    memset(d->held, 0, sizeof d->held);
    memset(d->repeat_ok, 0, sizeof d->repeat_ok);
    d->ptr_inside = 0;
    if (d->top != NULL) {
        d->top->pending = 1;
        set_title(d->top->title);
    }
}

cairo_surface_t *pf_window_surface(pf_window *w, int width, int height) {
    if (w == NULL || width <= 0 || height <= 0) return NULL;
    if (w->cairo != NULL && cairo_image_surface_get_width(w->cairo) == width &&
        cairo_image_surface_get_height(w->cairo) == height)
        return w->cairo;
    if (w->cairo != NULL) { cairo_surface_destroy(w->cairo); w->cairo = NULL; }
    cairo_surface_t *s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, width, height);
    if (cairo_surface_status(s) != CAIRO_STATUS_SUCCESS) {
        cairo_surface_destroy(s);
        return NULL;
    }
    w->cairo = s;
    return s;
}

int pf_window_busy(const pf_window *w) {
    (void)w;
    return 0;
}

void pf_window_present(pf_window *w) {
    if (w == NULL || w->cairo == NULL || w->d->top != w) return;
    pf_display *d = w->d;
    cairo_surface_flush(w->cairo);
    const unsigned char *src = cairo_image_surface_get_data(w->cairo);
    int stride = cairo_image_surface_get_stride(w->cairo);
    int sw = cairo_image_surface_get_width(w->cairo);
    int sh = cairo_image_surface_get_height(w->cairo);
    size_t row = (size_t)sw * MINIOS_GFX_XRGB_BPP;
    if (row * (size_t)sh > (size_t)d->capacity) return;
    unsigned char *dst = (unsigned char *)MINIOS_GFX_XRGB_ADDR;
    if ((size_t)stride == row) {
        memcpy(dst, src, row * (size_t)sh);
    } else {
        for (int y = 0; y < sh; ++y)
            memcpy(dst + (size_t)y * row, src + (size_t)y * (size_t)stride, row);
    }
    int view[MINIOS_GFX_VIEW_WORDS] = { 0, 0, 0, 0 };
    if (gfx_view(sw, sh, view, NULL) != 0) return;
    adopt_view(d, view);
    if (!d->frame_reported) {
        d->frame_reported = 1;
        printf("freedom: frame ok (%dx%d)\n", sw, sh);
        fflush(stdout);
    }
}

void pf_window_set_title(pf_window *w, const char *title) {
    if (w == NULL || title == NULL) return;
    snprintf(w->title, sizeof w->title, "%s", title);
    if (w->d->top == w) set_title(w->title);
}

static void set_zoom_state(pf_window *w, unsigned bit, int on) {
    long arg = on ? (long)MINIOS_GFX_ZOOM_FULLSCREEN : (long)MINIOS_GFX_ZOOM_WINDOWED;
    long r = minios_call1(MINIOS_SYS_GFX_ZOOM, arg);
    if (r != 0) return;
    w->d->zoomed = on;
    w->states &= ~(PF_STATE_MAXIMIZED | PF_STATE_FULLSCREEN);
    if (on) w->states |= bit;
    w->pending = 1;
}

void pf_window_set_maximized(pf_window *w, int on) {
    if (w != NULL) set_zoom_state(w, PF_STATE_MAXIMIZED, on);
}

void pf_window_set_fullscreen(pf_window *w, int on) {
    if (w != NULL) set_zoom_state(w, PF_STATE_FULLSCREEN, on);
}

void pf_window_minimize(pf_window *w) {
    (void)w;
}

void pf_window_begin_move(pf_window *w) {
    (void)w;
}

void pf_window_begin_resize(pf_window *w, pf_edge edge) {
    (void)w;
    (void)edge;
}
