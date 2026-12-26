/** Docstring: Flattened device tree reader (drivers/fdt.c).
 *
 * The firmware or emulator describes the machine in this structure; nothing
 * about a board is compiled in. The blob is untrusted input: every offset and
 * length is checked against the total size before use, and a malformed tree
 * yields "not found", never a wild read. No allocation, no kernel
 * dependencies (host test: make test-fdt).
 */
#ifndef FDT_H
#define FDT_H

/** Docstring: Largest blob accepted. */
#define FDT_MAX_BYTES (2u * 1024u * 1024u)

/** Docstring: Validate the header. Returns the total size, 0 when the blob is
 * not a device tree this reader understands. */
unsigned fdt_check(const void *blob);

/** Docstring: Region reg_index of the nth node whose "compatible" list holds
 * the given string. Returns 1 and fills base and size, 0 when there is no such
 * node or region. */
int fdt_find_compatible(const void *blob, const char *compatible, unsigned nth,
                        unsigned reg_index, unsigned long *base, unsigned long *size);

/** Docstring: Region reg_index of the first node with device_type "memory". */
int fdt_find_memory(const void *blob, unsigned reg_index,
                    unsigned long *base, unsigned long *size);

/** Docstring: The first property of this name anywhere in the tree that is one
 * 32-bit number. Returns 1 and fills value, or 0. */
int fdt_first_cell(const void *blob, const char *name, unsigned *value);

/** Docstring: Copy /chosen/bootargs, always terminated. Returns its length,
 * 0 when absent. */
unsigned fdt_bootargs(const void *blob, char *out, unsigned cap);

#endif
