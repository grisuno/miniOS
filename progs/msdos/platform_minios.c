/** Docstring: MiniOS ring-3 platform layer for the MS-DOS interpreter. */
#include "platform_minios.h"

#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>

#include "minios_abi.h"
#include "minios_call.h"

#define DOSRUN_W 640u
#define DOSRUN_H 480u
#define DOSRUN_FB_SIZE (DOSRUN_W * DOSRUN_H)
#define DOSRUN_PATH_MAX 768u
#define DOSRUN_NAME_MAX 256u
#define DOSRUN_FIND_SLOTS 16u
#define DOSRUN_FIND_PATTERN_MAX 256u

typedef struct {
    DIR *dir;
    unsigned phase;
    char pattern[DOSRUN_FIND_PATTERN_MAX];
    char dir_path[DOSRUN_PATH_MAX];
} find_slot_t;

typedef struct {
    uint8_t framebuffer[DOSRUN_FB_SIZE];
    uint8_t palette[256][3];
    unsigned pal_index;
    unsigned pal_component;
    int video_active;
    int capacity;
    int view[MINIOS_GFX_VIEW_WORDS];
    find_slot_t finds[DOSRUN_FIND_SLOTS];
    uint8_t shift_down;
    int e0_prefix;
} platform_state_t;

static platform_state_t g_platform;

static long sys_time_ms(void) {
    return minios_call1(MINIOS_SYS_TIME, 0L);
}

static long sys_kbd(void) {
    return minios_call1(MINIOS_SYS_KBD, 0L);
}

static int host_is_dir_char(char c) {
    return c == '/' || c == '\\';
}

static int build_host_path(const char *dos_path, char *out, size_t cap,
                           int allow_create) {
    char raw[DOSRUN_PATH_MAX];
    char cwd[DOSRUN_PATH_MAX];
    size_t n = 0;
    size_t i;
    if (!dos_path || !out || cap == 0) return -1;
    if (dos_path[0] && dos_path[1] == ':')
        dos_path += 2;
    for (i = 0; dos_path[i] != 0; i++) {
        if (n + 1 >= sizeof(raw)) return -1;
        raw[n++] = host_is_dir_char(dos_path[i]) ? '/' : dos_path[i];
    }
    raw[n] = 0;
    while (raw[0] == '/') memmove(raw, raw + 1, strlen(raw));
    for (i = 0; raw[i] != 0;) {
        size_t start;
        while (raw[i] == '/') i++;
        start = i;
        while (raw[i] != 0 && raw[i] != '/') i++;
        if (i - start == 2 && raw[start] == '.' && raw[start + 1] == '.')
            return -1;
    }
    if (!getcwd(cwd, sizeof(cwd))) snprintf(cwd, sizeof(cwd), ".");
    if (snprintf(out, cap, "%s/%s", cwd, raw) >= (int)cap) return -1;
    (void)allow_create;
    return 0;
}

static int path_exists(const char *path) {
    struct stat st;
    return stat(path, &st) == 0;
}

static int find_entry_ci(const char *dir_path, const char *name, char *found,
                         size_t cap) {
    DIR *dir;
    struct dirent *entry;
    char candidate[DOSRUN_PATH_MAX];
    if (snprintf(candidate, sizeof(candidate),
                 dir_path[strlen(dir_path) - 1] == '/' ? "%s%s" : "%s/%s",
                 dir_path, name) < (int)sizeof(candidate) &&
        path_exists(candidate)) {
        if (snprintf(found, cap, "%s", name) >= (int)cap) return -1;
        return 0;
    }
    dir = opendir(dir_path);
    if (!dir) return -1;
    while ((entry = readdir(dir)) != NULL) {
        if (strcasecmp(entry->d_name, name) == 0) {
            snprintf(found, cap, "%s", entry->d_name);
            closedir(dir);
            return 0;
        }
    }
    closedir(dir);
    return -1;
}

static int resolve_path_ci(const char *path, char *out, size_t cap,
                           int allow_missing_last) {
    char prefix[DOSRUN_PATH_MAX];
    char component[DOSRUN_NAME_MAX];
    char found[DOSRUN_NAME_MAX];
    size_t plen = 0;
    size_t i = 0;
    if (!path || !out || cap == 0 || path[0] != '/') return -1;
    prefix[plen++] = '/';
    prefix[plen] = 0;
    while (path[i] != 0) {
        size_t start;
        size_t len;
        int last;
        while (path[i] == '/') i++;
        if (path[i] == 0) break;
        start = i;
        while (path[i] != 0 && path[i] != '/') i++;
        len = i - start;
        if (len >= sizeof(component)) return -1;
        memcpy(component, path + start, len);
        component[len] = 0;
        if (strcmp(component, ".") == 0) continue;
        if (strcmp(component, "..") == 0) return -1;
        last = path[i] == 0;
        if (find_entry_ci(prefix, component, found, sizeof(found)) != 0) {
            if (!(last && allow_missing_last)) return -1;
            snprintf(found, sizeof(found), "%s", component);
        }
        if (plen > 1) {
            if (plen + 1 >= sizeof(prefix)) return -1;
            prefix[plen++] = '/';
        }
        if (plen + strlen(found) >= sizeof(prefix)) return -1;
        memcpy(prefix + plen, found, strlen(found) + 1);
        plen += strlen(found);
    }
    if (snprintf(out, cap, "%s", prefix) >= (int)cap) return -1;
    return 0;
}

static long open_resolved(const char *path, int flags, mode_t mode,
                          int allow_create) {
    char resolved[DOSRUN_PATH_MAX];
    if (resolve_path_ci(path, resolved, sizeof(resolved), allow_create) != 0)
        return -1;
    return (long)open(resolved, flags, mode);
}

static long file_open(void *ctx, const char *path, unsigned mode) {
    char host[DOSRUN_PATH_MAX];
    int flags;
    (void)ctx;
    if (build_host_path(path, host, sizeof(host), (mode & DOS_OPEN_CREATE) != 0) != 0)
        return -1;
    flags = O_RDONLY;
    if (mode & DOS_OPEN_WRITE)
        flags = (mode & DOS_OPEN_READ) ? O_RDWR : O_WRONLY;
    if (mode & DOS_OPEN_CREATE) flags |= O_CREAT;
    if (mode & DOS_OPEN_TRUNC) flags |= O_TRUNC;
    return open_resolved(host, flags, 0644,
                         (mode & DOS_OPEN_CREATE) != 0);
}

static long file_read(void *ctx, long handle, uint8_t *buf, unsigned len) {
    (void)ctx;
    return (long)read((int)handle, buf, len);
}

static long file_write(void *ctx, long handle, const uint8_t *buf,
                       unsigned len) {
    (void)ctx;
    return (long)write((int)handle, buf, len);
}

static int64_t file_seek(void *ctx, long handle, int64_t offset, int whence) {
    off_t result;
    (void)ctx;
    result = lseek((int)handle, (off_t)offset,
                   whence == 1 ? SEEK_CUR : whence == 2 ? SEEK_END : SEEK_SET);
    return result < 0 ? -1 : (int64_t)result;
}

static int file_close(void *ctx, long handle) {
    (void)ctx;
    return close((int)handle);
}

static int file_unlink(void *ctx, const char *path) {
    char host[DOSRUN_PATH_MAX];
    (void)ctx;
    if (build_host_path(path, host, sizeof(host), 0) != 0) return -1;
    if (resolve_path_ci(host, host, sizeof(host), 0) != 0) return -1;
    return unlink(host);
}

static int file_rename(void *ctx, const char *old_path, const char *new_path) {
    char old_host[DOSRUN_PATH_MAX];
    char new_host[DOSRUN_PATH_MAX];
    (void)ctx;
    if (build_host_path(old_path, old_host, sizeof(old_host), 0) != 0)
        return -1;
    if (resolve_path_ci(old_host, old_host, sizeof(old_host), 0) != 0)
        return -1;
    if (build_host_path(new_path, new_host, sizeof(new_host), 0) != 0)
        return -1;
    if (resolve_path_ci(new_host, new_host, sizeof(new_host), 1) != 0)
        return -1;
    return rename(old_host, new_host);
}

static int file_mkdir(void *ctx, const char *path) {
    char host[DOSRUN_PATH_MAX];
    (void)ctx;
    if (build_host_path(path, host, sizeof(host), 1) != 0) return -1;
    if (resolve_path_ci(host, host, sizeof(host), 1) != 0) return -1;
    return mkdir(host, 0755);
}

static int file_chdir(void *ctx, const char *path) {
    char host[DOSRUN_PATH_MAX];
    (void)ctx;
    if (build_host_path(path, host, sizeof(host), 0) != 0) return -1;
    if (resolve_path_ci(host, host, sizeof(host), 0) != 0) return -1;
    return chdir(host);
}

static int file_getcwd(void *ctx, char *buf, unsigned cap) {
    (void)ctx;
    if (!buf || cap < 2) return -1;
    snprintf(buf, cap, "/");
    return 0;
}

static int wildcard_match(const char *pattern, const char *name) {
    unsigned pc = 0;
    if (strcmp(pattern, "*.*") == 0) return 1;
    unsigned nc = 0;
    while (pattern[pc] != 0) {
        if (pattern[pc] == '*') {
            while (pattern[pc] == '*') pc++;
            if (pattern[pc] == 0) return 1;
            while (name[nc] != 0) {
                if (wildcard_match(pattern + pc, name + nc)) return 1;
                nc++;
            }
            return 0;
        }
        if (name[nc] == 0) return 0;
        if (pattern[pc] != '?' &&
            toupper((unsigned char)pattern[pc]) !=
                toupper((unsigned char)name[nc]))
            return 0;
        pc++;
        nc++;
    }
    return name[nc] == 0;
}

static void entry_meta(const char *dir_path, const char *name,
                       unsigned *attrs, uint32_t *size) {
    char full[DOSRUN_PATH_MAX];
    struct stat st;
    if (attrs) *attrs = 0;
    if (size) *size = 0;
    if (snprintf(full, sizeof(full), "%s/%s", dir_path, name) >=
        (int)sizeof(full))
        return;
    if (stat(full, &st) != 0) return;
    if (attrs) *attrs = S_ISDIR(st.st_mode) ? 0x10u : 0u;
    if (size && S_ISREG(st.st_mode)) {
        if (st.st_size < 0) *size = 0;
        else if ((uint64_t)st.st_size > 0xffffffffull)
            *size = 0xffffffffu;
        else
            *size = (uint32_t)st.st_size;
    }
}

static find_slot_t *find_slot_alloc(void) {
    unsigned i;
    for (i = 0; i < DOSRUN_FIND_SLOTS; i++) {
        if (!g_platform.finds[i].dir) return &g_platform.finds[i];
    }
    return NULL;
}

static long find_slot_index(const find_slot_t *slot) {
    return (long)(slot - g_platform.finds) + 1L;
}

static find_slot_t *find_slot_from_handle(long handle) {
    unsigned index;
    if (handle <= 0 || (unsigned long)handle > DOSRUN_FIND_SLOTS) return NULL;
    index = (unsigned)(handle - 1L);
    if (!g_platform.finds[index].dir) return NULL;
    return &g_platform.finds[index];
}

static int find_slot_next(find_slot_t *slot, char *name, unsigned cap,
                          unsigned *attrs, uint32_t *size) {
    struct dirent *entry;
    for (;;) {
        while ((entry = readdir(slot->dir)) != NULL) {
            unsigned found_attrs = 0;
            if (strcmp(entry->d_name, ".") == 0 ||
                strcmp(entry->d_name, "..") == 0)
                continue;
            if (!wildcard_match(slot->pattern, entry->d_name))
                continue;
            entry_meta(slot->dir_path, entry->d_name, &found_attrs, size);
            if (slot->phase == 0u && (found_attrs & 0x10u)) continue;
            if (slot->phase != 0u && !(found_attrs & 0x10u)) continue;
            if (!name || cap == 0) return -1;
            snprintf(name, cap, "%s", entry->d_name);
            for (char *q = name; *q; q++)
                *q = (char)toupper((unsigned char)*q);
            if (attrs) *attrs = found_attrs;
            return 0;
        }
        if (slot->phase == 0u) {
            closedir(slot->dir);
            slot->dir = opendir(slot->dir_path);
            slot->phase = 1u;
            if (!slot->dir) return -1;
            continue;
        }
        closedir(slot->dir);
        slot->dir = NULL;
        return -1;
    }
}

static int file_findfirst(void *ctx, const char *pattern, char *name,
                          unsigned cap, unsigned *attrs, uint32_t *size,
                          long *handle) {
    char host[DOSRUN_PATH_MAX];
    char dir_path[DOSRUN_PATH_MAX];
    const char *base;
    const char *slash;
    find_slot_t *slot;
    (void)ctx;
    if (!pattern || !name || cap == 0 || !attrs || !size || !handle)
        return -1;
    slot = find_slot_alloc();
    if (!slot) return -1;
    if (build_host_path(pattern, host, sizeof(host), 0) != 0) return -1;
    slash = strrchr(host, '/');
    base = slash ? slash + 1 : host;
    if (strlen(base) >= sizeof(slot->pattern)) return -1;
    if (slash) {
        size_t n = (size_t)(slash - host);
        if (n == 0) n = 1;
        if (n >= sizeof(dir_path)) return -1;
        memcpy(dir_path, host, n);
        dir_path[n] = 0;
    } else {
        snprintf(dir_path, sizeof(dir_path), ".");
    }
    {
        char resolved[DOSRUN_PATH_MAX];
        if (resolve_path_ci(dir_path, resolved, sizeof(resolved), 0) != 0)
            return -1;
        snprintf(dir_path, sizeof(dir_path), "%s", resolved);
    }
    slot->dir = opendir(dir_path);
    if (!slot->dir) return -1;
    slot->phase = 0;
    snprintf(slot->pattern, sizeof(slot->pattern), "%s", base);
    snprintf(slot->dir_path, sizeof(slot->dir_path), "%s", dir_path);
    if (find_slot_next(slot, name, cap, attrs, size) < 0) return -1;
    *handle = find_slot_index(slot);
    return 0;
}

static int file_findnext(void *ctx, long handle, char *name, unsigned cap,
                         unsigned *attrs, uint32_t *size) {
    find_slot_t *slot = find_slot_from_handle(handle);
    (void)ctx;
    if (!slot) return -1;
    return find_slot_next(slot, name, cap, attrs, size);
}

static int file_findclose(void *ctx, long handle) {
    find_slot_t *slot = find_slot_from_handle(handle);
    (void)ctx;
    if (!slot) return 0;
    closedir(slot->dir);
    slot->dir = NULL;
    return 0;
}

static uint32_t time_ms(void *ctx) {
    (void)ctx;
    return (uint32_t)sys_time_ms();
}

static uint8_t *video_set_mode(void *ctx, unsigned width, unsigned height,
                               unsigned bpp) {
    (void)ctx;
    if (width != DOSRUN_W || height != DOSRUN_H || bpp != 8)
        return NULL;
    memset(g_platform.framebuffer, 0, sizeof(g_platform.framebuffer));
    g_platform.video_active = 1;
    return g_platform.framebuffer;
}

static void video_set_palette(void *ctx, unsigned index, unsigned r,
                              unsigned g, unsigned b) {
    (void)ctx;
    index &= 0xffu;
    g_platform.palette[index][0] = (uint8_t)(r & 0x3fu);
    g_platform.palette[index][1] = (uint8_t)(g & 0x3fu);
    g_platform.palette[index][2] = (uint8_t)(b & 0x3fu);
}

static void port_out(void *ctx, uint16_t port, unsigned width,
                     uint32_t value) {
    (void)ctx;
    (void)width;
    if (port == 0x3c7 || port == 0x3c8) {
        g_platform.pal_index = value & 0xffu;
        g_platform.pal_component = 0;
    } else if (port == 0x3c9) {
        unsigned idx = g_platform.pal_index & 0xffu;
        unsigned comp = g_platform.pal_component % 3u;
        g_platform.palette[idx][comp] = (uint8_t)(value & 0x3fu);
        g_platform.pal_component++;
        if (g_platform.pal_component >= 3u) {
            g_platform.pal_component = 0;
            g_platform.pal_index = (g_platform.pal_index + 1u) & 0xffu;
        }
    }
}

static uint32_t port_in(void *ctx, uint16_t port, unsigned width) {
    static unsigned toggle;
    (void)ctx;
    (void)width;
    if (port == 0x3da) {
        toggle++;
        return (toggle & 1u) ? 0x09u : 0x00u;
    }
    if (port == 0x3c7 || port == 0x3c8)
        return g_platform.pal_index & 0xffu;
    if (port == 0x3c9) {
        unsigned idx = g_platform.pal_index & 0xffu;
        unsigned comp = g_platform.pal_component % 3u;
        unsigned value = g_platform.palette[idx][comp] & 0x3fu;
        g_platform.pal_component++;
        if (g_platform.pal_component >= 3u) {
            g_platform.pal_component = 0;
            g_platform.pal_index = (g_platform.pal_index + 1u) & 0xffu;
        }
        return value;
    }
    if (port == 0x3c6) return 0x3fu;
    return 0xffu;
}

static int scancode_to_ascii(unsigned code, int shift, int ctrl) {
    static const char normal[128] = {
        0, 27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
        '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\r',
        0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0,
        '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' '
    };
    static const char shifted[128] = {
        0, 27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
        '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\r',
        0, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~', 0,
        '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0, '*', 0, ' '
    };
    char ch;
    if (code >= sizeof(normal)) return -1;
    ch = shift ? shifted[code] : normal[code];
    if (!ch) return -1;
    if (ctrl && ch >= 'a' && ch <= 'z') ch = (char)(ch - 'a' + 1);
    return (unsigned char)ch;
}

static int poll_key_event(int *out_ch, unsigned *out_scan) {
    long raw;
    unsigned code;
    while ((raw = sys_kbd()) >= 0) {
        code = (unsigned)raw & 0xffu;
        if (code == 0xe0u) {
            g_platform.e0_prefix = 1;
            continue;
        }
        if (code == 0xe1u) {
            g_platform.e0_prefix = 0;
            continue;
        }
        if (g_platform.e0_prefix) {
            g_platform.e0_prefix = 0;
            if (code & 0x80u) continue;
            *out_ch = 0;
            *out_scan = code;
            return 0;
        }
        if (code & 0x80u) {
            unsigned make = code & 0x7fu;
            if (make == 0x2au || make == 0x36u)
                g_platform.shift_down = 0;
            continue;
        }
        if (code == 0x2au || code == 0x36u) {
            g_platform.shift_down = 1;
            continue;
        }
        {
            int ch = scancode_to_ascii(code, g_platform.shift_down, 0);
            if (ch >= 0) {
                *out_ch = ch;
                *out_scan = 0;
                return 0;
            }
        }
    }
    return -1;
}

static int console_read_key(void *ctx, int wait, int *out_ch,
                            unsigned *out_scan) {
    int rc;
    (void)ctx;
    if (!out_ch || !out_scan) return -1;
    rc = poll_key_event(out_ch, out_scan);
    if (rc >= 0) return rc;
    if (!wait) return -1;
    for (;;) {
        platform_minios_present();
        rc = poll_key_event(out_ch, out_scan);
        if (rc >= 0) return rc;
        usleep(1000);
    }
}

static int console_read(void *ctx, int wait) {
    int ch = 0;
    unsigned scan = 0;
    if (console_read_key(ctx, wait, &ch, &scan) < 0) return -1;
    return ch;
}

static void console_write(void *ctx, const uint8_t *data, unsigned len) {
    (void)ctx;
    if (data && len) (void)write(1, data, len);
}

static int mouse_query(void *ctx, int function, uint16_t *ax, uint16_t *bx,
                       uint16_t *cx, uint16_t *dx) {
    int m[4] = { 0, 0, 0, 0 };
    (void)ctx;
    if (minios_call1(MINIOS_SYS_MOUSE, m) != 0) return 0;
    if (function == 0x0000) {
        *ax = 0xffffu;
        *bx = 3;
        return 1;
    }
    if (function == 0x0001 || function == 0x0002) {
        *ax = 0;
        return 1;
    }
    if (function == 0x0003) {
        int x = m[0] - g_platform.view[MINIOS_GFX_VIEW_X];
        int y = m[1] - g_platform.view[MINIOS_GFX_VIEW_Y];
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        *bx = (uint16_t)((m[2] & 1) ? 1 : 0);
        *cx = (uint16_t)x;
        *dx = (uint16_t)y;
        *ax = (uint16_t)((m[2] & 1) ? 1 : 0);
        return 1;
    }
    return 0;
}

static void present_frame(void) {
    uint32_t *dst;
    unsigned i;
    if (!g_platform.video_active) return;
    if (g_platform.capacity < (int)(DOSRUN_FB_SIZE * 4u)) return;
    dst = (uint32_t *)(uintptr_t)MINIOS_GFX_XRGB_ADDR;
    if (!dst) return;
    for (i = 0; i < DOSRUN_FB_SIZE; i++) {
        unsigned idx = g_platform.framebuffer[i];
        unsigned r = g_platform.palette[idx][0];
        unsigned g = g_platform.palette[idx][1];
        unsigned b = g_platform.palette[idx][2];
        uint32_t pixel = 0xff000000u |
                         ((r << 2 | r >> 4) << 16) |
                         ((g << 2 | g >> 4) << 8) |
                         (b << 2 | b >> 4);
        dst[i] = pixel;
    }
    g_platform.view[0] = 0;
    g_platform.view[1] = 0;
    g_platform.view[2] = 0;
    g_platform.view[3] = 0;
    (void)minios_call5(MINIOS_SYS_GFX_PRESENT, MINIOS_GFX_BUF_XRGB,
                       (long)g_platform.view, (long)DOSRUN_W,
                       (long)DOSRUN_H, (long)&g_platform.capacity);
}

void platform_minios_present(void) {
    present_frame();
}

void platform_minios_init(dos_platform_t *platform) {
    memset(&g_platform, 0, sizeof(g_platform));
    g_platform.capacity = 0;
    if (minios_call1(MINIOS_SYS_VGA_MODE, 1L) == 0) {
        (void)minios_call1(MINIOS_SYS_KBD_RAW, 1L);
        (void)minios_call1(MINIOS_SYS_GFX_SET_TITLE, (long)"MiniOS DOS");
        (void)minios_call5(MINIOS_SYS_GFX_PRESENT, MINIOS_GFX_BUF_XRGB,
                           (long)g_platform.view, 0L, 0L,
                           (long)&g_platform.capacity);
    }
    memset(platform, 0, sizeof(*platform));
    platform->console_write = console_write;
    platform->console_read = console_read;
    platform->console_read_key = console_read_key;
    platform->file_open = file_open;
    platform->file_read = file_read;
    platform->file_write = file_write;
    platform->file_seek = file_seek;
    platform->file_close = file_close;
    platform->file_unlink = file_unlink;
    platform->file_rename = file_rename;
    platform->file_mkdir = file_mkdir;
    platform->file_chdir = file_chdir;
    platform->file_getcwd = file_getcwd;
    platform->file_findfirst = file_findfirst;
    platform->file_findnext = file_findnext;
    platform->file_findclose = file_findclose;
    platform->time_ms = time_ms;
    platform->port_in = port_in;
    platform->port_out = port_out;
    platform->mouse_query = mouse_query;
    platform->video_set_mode = video_set_mode;
    platform->video_set_palette = video_set_palette;
}

void platform_minios_shutdown(void) {
    for (unsigned i = 0; i < DOSRUN_FIND_SLOTS; i++) {
        if (g_platform.finds[i].dir) {
            closedir(g_platform.finds[i].dir);
            g_platform.finds[i].dir = NULL;
        }
    }
    (void)minios_call1(MINIOS_SYS_KBD_RAW, 0L);
    (void)minios_call1(MINIOS_SYS_VGA_MODE, 0L);
}
