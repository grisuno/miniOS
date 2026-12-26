/** Docstring: bsdsec.h -- pledge(2) and unveil(2) for C programs
 * (docs/spec/philosophy.md, "pledge and unveil").
 *
 * Both answer 0, or -1 with errno, like OpenBSD's. Where the kernel does not
 * have them (ENOSYS) they answer 0: a program keeps running on a system that
 * cannot confine it.
 */
#ifndef BSDSEC_H
#define BSDSEC_H

#include <errno.h>

#include "minios_abi.h"
#include "minios_call.h"

static inline int bsdsec_result(long r) {
    if (r == 0 || r == -ENOSYS) return 0;
    errno = (int)-r;
    return -1;
}

static inline int pledge(const char *promises, const char *execpromises) {
    return bsdsec_result(minios_call2(MINIOS_SYS_PLEDGE, promises, execpromises));
}

static inline int unveil(const char *path, const char *permissions) {
    return bsdsec_result(minios_call2(MINIOS_SYS_UNVEIL, path, permissions));
}

#endif
