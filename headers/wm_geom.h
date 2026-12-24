/** Docstring: Window geometry contract for the MiniOS desktop.
 *
 * Single-file header-only contract owning every rectangle computation the
 * window manager performs. All dimensions arrive through wm_geom_config_t
 * so no caller hardcodes font metrics, title height or scrollbar width.
 * Every predicate fails closed on degenerate rectangles and every
 * constructor clamps negative extents to zero instead of producing
 * inverted ranges that a hit test could misread.
 */
#ifndef WM_GEOM_H
#define WM_GEOM_H

/** Docstring: Centralized geometry configuration for one WM layout engine. */
typedef struct {
    int font_w;
    int font_h;
    int scrollbar_w;
    int title_h;
} wm_geom_config_t;

/** Docstring: Default geometry matching the kernel 8x8 font layout. */
#define WM_GEOM_CONFIG_DEFAULT { 8, 8, 8, 8 }

/** Docstring: Axis-aligned rectangle in framebuffer pixels. */
typedef struct {
    int x;
    int y;
    int w;
    int h;
} wm_rect_t;

/** Docstring: True when the rectangle can contain any point. */
static inline int wm_rect_valid(const wm_rect_t *r)
{
    return r != 0 && r->w > 0 && r->h > 0;
}

/** Docstring: True when point px,py lies inside rectangle r. */
static inline int wm_rect_contains(const wm_rect_t *r, int px, int py)
{
    if (!wm_rect_valid(r)) {
        return 0;
    }
    return px >= r->x && px < r->x + r->w && py >= r->y && py < r->y + r->h;
}

/** Docstring: Title bar strip for a window at px,py with total width w. */
static inline wm_rect_t wm_title_bar_rect(const wm_geom_config_t *cfg, int px, int py, int w)
{
    wm_rect_t r;
    r.x = px;
    r.y = py;
    r.w = w > 0 ? w : 0;
    r.h = (cfg != 0 && cfg->title_h > 0) ? cfg->title_h : 0;
    return r;
}

/** Docstring: Text content area below the title bar. */
static inline wm_rect_t wm_content_rect(const wm_geom_config_t *cfg, int px, int py, int w, int h)
{
    wm_rect_t r;
    int th = (cfg != 0 && cfg->title_h > 0) ? cfg->title_h : 0;
    r.x = px;
    r.y = py + th;
    r.w = w > 0 ? w : 0;
    r.h = h - th > 0 ? h - th : 0;
    return r;
}

/** Docstring: Scrollbar strip at the right edge of the content area. */
static inline wm_rect_t wm_scrollbar_rect(const wm_geom_config_t *cfg, int px, int py, int content_w, int content_h)
{
    wm_rect_t r;
    int th = (cfg != 0 && cfg->title_h > 0) ? cfg->title_h : 0;
    int sw = (cfg != 0 && cfg->scrollbar_w > 0) ? cfg->scrollbar_w : 0;
    r.x = px + content_w;
    r.y = py + th;
    r.w = sw;
    r.h = content_h > 0 ? content_h : 0;
    return r;
}

/** Docstring: True when point px,py hits the title bar of a window at wx,wy with total width w. */
static inline int wm_hit_title_bar(const wm_geom_config_t *cfg, int wx, int wy, int w, int px, int py)
{
    wm_rect_t r = wm_title_bar_rect(cfg, wx, wy, w);
    return wm_rect_contains(&r, px, py);
}

/** Docstring: Clamp a point into the framebuffer bounds. */
static inline void wm_clamp_point(int *px, int *py, int fb_w, int fb_h)
{
    if (px == 0 || py == 0) {
        return;
    }
    if (fb_w <= 0 || fb_h <= 0) {
        return;
    }
    if (*px < 0) {
        *px = 0;
    }
    if (*px >= fb_w) {
        *px = fb_w - 1;
    }
    if (*py < 0) {
        *py = 0;
    }
    if (*py >= fb_h) {
        *py = fb_h - 1;
    }
}

/** Docstring: Most pieces left when one rectangle is cut from another. */
#define WM_RECT_SUB_MAX 4

/** Docstring: 1 when two rectangles share at least one pixel. */
static inline int wm_rect_overlap(const wm_rect_t *a, const wm_rect_t *b)
{
    if (a == 0 || b == 0 || a->w <= 0 || a->h <= 0 || b->w <= 0 || b->h <= 0) {
        return 0;
    }
    return a->x < b->x + b->w && b->x < a->x + a->w &&
           a->y < b->y + b->h && b->y < a->y + a->h;
}

/** Docstring: Store one piece when it is not empty. */
static inline int wm_rect_emit(wm_rect_t *out, int n, int x0, int y0, int x1, int y1)
{
    if (x1 <= x0 || y1 <= y0) {
        return n;
    }
    out[n].x = x0;
    out[n].y = y0;
    out[n].w = x1 - x0;
    out[n].h = y1 - y0;
    return n + 1;
}

/** Docstring: The parts of a that b does not cover, as disjoint bands (top,
 * bottom, left, right). Returns how many; out holds WM_RECT_SUB_MAX. */
static inline int wm_rect_subtract(const wm_rect_t *a, const wm_rect_t *b, wm_rect_t *out)
{
    int ax1, ay1, bx1, by1, y0, y1;
    int n = 0;
    if (a == 0 || out == 0 || a->w <= 0 || a->h <= 0) {
        return 0;
    }
    if (!wm_rect_overlap(a, b)) {
        out[0] = *a;
        return 1;
    }
    ax1 = a->x + a->w;
    ay1 = a->y + a->h;
    bx1 = b->x + b->w;
    by1 = b->y + b->h;
    y0 = b->y > a->y ? b->y : a->y;
    y1 = by1 < ay1 ? by1 : ay1;
    n = wm_rect_emit(out, n, a->x, a->y, ax1, y0);
    n = wm_rect_emit(out, n, a->x, y1, ax1, ay1);
    n = wm_rect_emit(out, n, a->x, y0, b->x, y1);
    n = wm_rect_emit(out, n, bx1, y0, ax1, y1);
    return n;
}

#endif
