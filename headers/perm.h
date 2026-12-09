#ifndef PERM_H
#define PERM_H

/** Docstring: perm.h -- Unix permission bits, checked once.
 *
 * The VFS and the syscall handlers share this decision (docs/spec/
 * users.md): owner, group, other, root bypass for read and write, and
 * the execute exception (root still needs one execute bit to run a
 * regular file). Pure C so tests/test_perm.c exercises every branch on
 * the host.
 */

#include <stdint.h>

#define PERM_R 4
#define PERM_W 2
#define PERM_X 1

#define PERM_SHIFT_OWNER 6
#define PERM_SHIFT_GROUP 3
#define PERM_SHIFT_OTHER 0
#define PERM_MASK        7
#define PERM_X_ANY       ((PERM_X << PERM_SHIFT_OWNER) | \
                          (PERM_X << PERM_SHIFT_GROUP) | \
                          (PERM_X << PERM_SHIFT_OTHER))

int perm_check(unsigned short mode, uint32_t file_uid, uint32_t file_gid,
               uint32_t uid, uint32_t gid, int want);
int perm_check_groups(unsigned short mode, uint32_t file_uid,
                      uint32_t file_gid, uint32_t uid, uint32_t gid,
                      const uint32_t *groups, uint32_t ngroups, int want);

#endif
