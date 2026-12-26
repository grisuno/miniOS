/** Docstring: exec_image.h -- the image half of execve (kernel/exec_image.c,
 * docs/spec/performance.md "Shared program images").
 *
 * A static program already running from the same unchanged MiniFS file is not
 * read, verified and copied again: the new process gets a copy-on-write view
 * of a pristine window kept since its first execve.
 */
#ifndef EXEC_IMAGE_H
#define EXEC_IMAGE_H

#include "kernel.h"

typedef struct {
    unsigned char *data;   /* file bytes, 0 when served from a kept window */
    unsigned       size;
    int            ino;
    unsigned       version;
    int            slot;   /* kept window behind window, -1 for none */
    uint64_t       window;    /* the new process's own window */
    void          *entry;
    unsigned long  brk;
    unsigned long  base;
} exec_image_t;

/* Find or read the image at path. Call with interrupts on: it may wait for
 * the disk. 0, or a negative errno with nothing held. */
int exec_image_open(const char *path, exec_image_t *img);

/* Build the window. 0, or a negative errno; close the image either way. */
int exec_image_map(exec_image_t *img);

/* Free the file bytes; on failure (keep_window 0) the window too. */
void exec_image_close(exec_image_t *img, int keep_window);

/* Which processes run from a kept window. The last one to leave frees it. */
void exec_image_bind(int pid, const exec_image_t *img);
void exec_image_inherit(int child, int parent);
void exec_image_release(int pid);

#endif
