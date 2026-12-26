/** Docstring: procfs.h -- the read-only /proc files (fs/procfs.c,
 * docs/spec/kernel.md). kfopen offers every path here first; a file is a
 * snapshot built at open and released by kfclose.
 */
#ifndef PROCFS_H
#define PROCFS_H

#include "kernel.h"

/* Longest line of a maps file, terminator included. */
#define PROC_MAPS_LINE 96U
/* Pending nodes of an in-order walk: a red-black tree of VMA_MAX nodes is
 * at most twice its binary logarithm deep. */
#define VMA_WALK_DEPTH 32

/* 1 when path names something under /proc/, with the open file in *out, or
 * 0 there and kerrno set (ENOENT, EACCES, ENOMEM); 0 for any other path. */
int procfs_kfopen(const char *path, int reading, KFILE **out);

/* The caller's own memory map as text; its length, 0 when unavailable. */
unsigned arch_proc_maps(char *buf, unsigned cap);

#endif
