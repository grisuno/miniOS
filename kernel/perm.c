/** Docstring: perm.c -- Unix permission decision shared by the VFS and the
 * syscall handlers (docs/spec/users.md). Host-testable pure C.
 */
#include "perm.h"

static int class_bits(unsigned short mode, int shift) {
    return (mode >> shift) & PERM_MASK;
}

static int in_list(uint32_t gid, const uint32_t *groups, uint32_t n) {
    uint32_t i;
    for (i = 0; i < n; i++)
        if (groups[i] == gid) return 1;
    return 0;
}

int perm_check_groups(unsigned short mode, uint32_t file_uid,
                      uint32_t file_gid, uint32_t uid, uint32_t gid,
                      const uint32_t *groups, uint32_t ngroups, int want) {
    int bits;
    if (uid == 0) {
        if ((want & PERM_X) && (mode & PERM_X_ANY) == 0) return -1;
        return 0;
    }
    if (uid == file_uid) bits = class_bits(mode, PERM_SHIFT_OWNER);
    else if (gid == file_gid || in_list(file_gid, groups, ngroups))
        bits = class_bits(mode, PERM_SHIFT_GROUP);
    else bits = class_bits(mode, PERM_SHIFT_OTHER);
    if ((bits & want) != want) return -1;
    return 0;
}

int perm_check(unsigned short mode, uint32_t file_uid, uint32_t file_gid,
               uint32_t uid, uint32_t gid, int want) {
    return perm_check_groups(mode, file_uid, file_gid, uid, gid, 0, 0, want);
}
