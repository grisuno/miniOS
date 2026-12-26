/** Docstring: Flattened device tree reader; see fdt.h for the contract. */
#include "fdt.h"

#define FDT_MAGIC 0xd00dfeedu
#define FDT_HEADER_BYTES 40u
#define FDT_COMPAT_VERSION 16u
#define FDT_BEGIN_NODE 1u
#define FDT_END_NODE 2u
#define FDT_PROP 3u
#define FDT_NOP 4u
#define FDT_END 9u
#define FDT_MAX_DEPTH 16u
#define FDT_DEFAULT_ADDR_CELLS 2u
#define FDT_DEFAULT_SIZE_CELLS 1u
#define FDT_MAX_CELLS 2u

/** Docstring: What one walk looks for and what the current node offered. */
typedef struct {
    const char *compatible;
    unsigned nth;
    unsigned reg_index;
    unsigned long base;
    unsigned long size;
    const char *args;
    unsigned args_len;
    const char *cell_name;
    unsigned cell;
    int cell_found;
} fdt_query_t;

/** Docstring: One open node: the cell counts its children use, and the
 * properties of the node itself. */
typedef struct {
    unsigned addr_cells;
    unsigned size_cells;
    const unsigned char *reg;
    unsigned reg_len;
    int match;
    int chosen;
} fdt_level_t;

static unsigned fdt_be32(const unsigned char *p) {
    return ((unsigned)p[0] << 24) | ((unsigned)p[1] << 16) | ((unsigned)p[2] << 8) | p[3];
}

/** Docstring: Length of a string that must end before limit, or limit. */
static unsigned fdt_strnlen(const char *s, unsigned limit) {
    unsigned n = 0;
    while (n < limit && s[n]) n++;
    return n;
}

static int fdt_streq(const char *a, const char *b, unsigned limit) {
    unsigned i;
    for (i = 0; i < limit; i++) {
        if (a[i] != b[i]) return 0;
        if (!a[i]) return 1;
    }
    return 0;
}

/** Docstring: True when a NUL-separated string list holds want. */
static int fdt_list_has(const char *list, unsigned len, const char *want) {
    unsigned off = 0;
    while (off < len) {
        if (fdt_streq(list + off, want, len - off)) return 1;
        off += fdt_strnlen(list + off, len - off) + 1u;
    }
    return 0;
}

static unsigned long fdt_cells(const unsigned char *p, unsigned cells) {
    unsigned long v = 0;
    while (cells--) {
        v = (v << 32) | fdt_be32(p);
        p += 4;
    }
    return v;
}

unsigned fdt_check(const void *blob) {
    const unsigned char *b = (const unsigned char *)blob;
    unsigned total, off_struct, off_strings, size_strings, size_struct;
    if (!b || ((unsigned long)b & 3UL) || fdt_be32(b) != FDT_MAGIC) return 0;
    total = fdt_be32(b + 4);
    off_struct = fdt_be32(b + 8);
    off_strings = fdt_be32(b + 12);
    if (total < FDT_HEADER_BYTES || total > FDT_MAX_BYTES) return 0;
    if (fdt_be32(b + 24) > FDT_COMPAT_VERSION + 1u) return 0;
    size_strings = fdt_be32(b + 32);
    size_struct = fdt_be32(b + 36);
    if ((off_struct & 3u) || off_struct > total || size_struct > total - off_struct) return 0;
    if (off_strings > total || size_strings > total - off_strings) return 0;
    return total;
}

/** Docstring: Decide whether a finished node answers the query. reg is laid
 * out with the parent's cell counts. */
static int fdt_node_done(const fdt_level_t *node, const fdt_level_t *parent, fdt_query_t *q) {
    unsigned ac = parent->addr_cells, sc = parent->size_cells;
    unsigned entry = (ac + sc) * 4u;
    if (!node->match) return 0;
    if (q->nth) {
        q->nth--;
        return 0;
    }
    if (ac == 0 || ac > FDT_MAX_CELLS || sc > FDT_MAX_CELLS) return -1;
    if (q->reg_index >= node->reg_len / entry) return -1;
    q->base = fdt_cells(node->reg + q->reg_index * entry, ac);
    q->size = fdt_cells(node->reg + q->reg_index * entry + ac * 4u, sc);
    return 1;
}

/** Docstring: Record one property of the open node. */
static void fdt_node_prop(fdt_level_t *node, const char *name, unsigned name_max,
                          const unsigned char *val, unsigned len, fdt_query_t *q) {
    if (q->cell_name && !q->cell_found && len == 4 && fdt_streq(name, q->cell_name, name_max)) {
        q->cell = fdt_be32(val);
        q->cell_found = 1;
    }
    if (fdt_streq(name, "#address-cells", name_max) && len == 4) {
        node->addr_cells = fdt_be32(val);
    } else if (fdt_streq(name, "#size-cells", name_max) && len == 4) {
        node->size_cells = fdt_be32(val);
    } else if (fdt_streq(name, "reg", name_max)) {
        node->reg = val;
        node->reg_len = len;
    } else if (q->args == 0 && node->chosen && fdt_streq(name, "bootargs", name_max)) {
        q->args = (const char *)val;
        q->args_len = fdt_strnlen((const char *)val, len);
    } else if (q->compatible && fdt_streq(name, "compatible", name_max)) {
        if (fdt_list_has((const char *)val, len, q->compatible)) node->match = 1;
    } else if (!q->compatible && fdt_streq(name, "device_type", name_max)) {
        if (fdt_list_has((const char *)val, len, "memory")) node->match = 1;
    }
}

/** Docstring: Walk the structure block. 1 when the query is answered, 0 when
 * the tree ends without an answer or is malformed. */
static int fdt_walk(const void *blob, fdt_query_t *q) {
    const unsigned char *b = (const unsigned char *)blob;
    const unsigned char *st;
    const char *strings;
    unsigned size, strings_size, off = 0, depth = 0;
    fdt_level_t level[FDT_MAX_DEPTH + 1];
    if (!fdt_check(blob)) return 0;
    st = b + fdt_be32(b + 8);
    size = fdt_be32(b + 36);
    strings = (const char *)b + fdt_be32(b + 12);
    strings_size = fdt_be32(b + 32);
    level[0].addr_cells = FDT_DEFAULT_ADDR_CELLS;
    level[0].size_cells = FDT_DEFAULT_SIZE_CELLS;
    while (off + 4u <= size) {
        unsigned token = fdt_be32(st + off);
        off += 4u;
        if (token == FDT_NOP) continue;
        if (token == FDT_BEGIN_NODE) {
            unsigned n = fdt_strnlen((const char *)st + off, size - off);
            fdt_level_t *l;
            if (n == size - off || depth >= FDT_MAX_DEPTH) return 0;
            l = &level[++depth];
            l->addr_cells = FDT_DEFAULT_ADDR_CELLS;
            l->size_cells = FDT_DEFAULT_SIZE_CELLS;
            l->reg = 0;
            l->reg_len = 0;
            l->match = 0;
            l->chosen = depth == 2u && fdt_streq((const char *)st + off, "chosen", n + 1u);
            off += (n + 4u) & ~3u;
        } else if (token == FDT_PROP) {
            unsigned len, name;
            if (depth == 0 || size - off < 8u) return 0;
            len = fdt_be32(st + off);
            name = fdt_be32(st + off + 4u);
            off += 8u;
            if (len > size - off || name >= strings_size) return 0;
            fdt_node_prop(&level[depth], strings + name, strings_size - name, st + off, len, q);
            off += (len + 3u) & ~3u;
        } else if (token == FDT_END_NODE) {
            int r;
            if (depth == 0) return 0;
            r = fdt_node_done(&level[depth], &level[depth - 1], q);
            if (r) return r > 0;
            depth--;
        } else {
            return 0;
        }
    }
    return 0;
}

int fdt_find_compatible(const void *blob, const char *compatible, unsigned nth,
                        unsigned reg_index, unsigned long *base, unsigned long *size) {
    fdt_query_t q = { compatible, nth, reg_index, 0, 0, 0, 0, 0, 0, 0 };
    if (!compatible || !fdt_walk(blob, &q)) return 0;
    *base = q.base;
    *size = q.size;
    return 1;
}

int fdt_find_memory(const void *blob, unsigned reg_index,
                    unsigned long *base, unsigned long *size) {
    fdt_query_t q = { 0, 0, reg_index, 0, 0, 0, 0, 0, 0, 0 };
    if (!fdt_walk(blob, &q)) return 0;
    *base = q.base;
    *size = q.size;
    return 1;
}

int fdt_first_cell(const void *blob, const char *name, unsigned *value) {
    fdt_query_t q = { "", ~0u, 0, 0, 0, 0, 0, name, 0, 0 };
    if (!name || !value) return 0;
    (void)fdt_walk(blob, &q);
    if (q.cell_found) *value = q.cell;
    return q.cell_found;
}

unsigned fdt_bootargs(const void *blob, char *out, unsigned cap) {
    fdt_query_t q = { "", ~0u, 0, 0, 0, 0, 0, 0, 0, 0 };
    unsigned i;
    if (!out || !cap) return 0;
    out[0] = 0;
    (void)fdt_walk(blob, &q);
    for (i = 0; q.args && i < q.args_len && i + 1u < cap; i++) out[i] = q.args[i];
    out[i] = 0;
    return i;
}
