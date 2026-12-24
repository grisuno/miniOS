/** Docstring: Allocator names vendored code redirects to the kernel heap. */
#ifndef ARM64_LIBC_STDLIB_H
#define ARM64_LIBC_STDLIB_H
#include <stddef.h>
void *malloc(size_t n);
void *calloc(size_t n, size_t size);
void *realloc(void *p, size_t n);
void free(void *p);
void abort(void);
int abs(int v);
#endif
