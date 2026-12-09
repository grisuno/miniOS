#ifndef CRED_H
#define CRED_H

/** Docstring: cred.h -- Unix credentials and their transition rules.
 *
 * One cred_t per process slot (docs/spec/users.md). The transitions are
 * pure functions so the host test (tests/test_cred.c, make test-cred)
 * exercises every refusal path without booting. Privileged means
 * euid == CRED_ROOT; a transition can only narrow what a process holds.
 */

#include <stdint.h>

#define CRED_ROOT    0u
#define CRED_ID_NONE 0xFFFFFFFFu
#define CRED_EPERM   (-1)
#define CRED_EINVAL  (-22)
#define CRED_NGROUPS_MAX 16

typedef struct {
    uint32_t uid;
    uint32_t euid;
    uint32_t suid;
    uint32_t fsuid;
    uint32_t gid;
    uint32_t egid;
    uint32_t sgid;
    uint32_t fsgid;
    uint32_t ngroups;
    uint32_t groups[CRED_NGROUPS_MAX];
} cred_t;

typedef enum {
    CRED_OP_SETUID,
    CRED_OP_SETGID,
    CRED_OP_SETREUID,
    CRED_OP_SETREGID,
    CRED_OP_SETRESUID,
    CRED_OP_SETRESGID,
    CRED_OP_SETFSUID,
    CRED_OP_SETFSGID
} cred_op_t;

void cred_root(cred_t *c);
int cred_is_root(const cred_t *c);
int cred_setuid(cred_t *c, uint32_t uid);
int cred_setgid(cred_t *c, uint32_t gid);
int cred_setreuid(cred_t *c, uint32_t ruid, uint32_t euid);
int cred_setregid(cred_t *c, uint32_t rgid, uint32_t egid);
int cred_setresuid(cred_t *c, uint32_t ruid, uint32_t euid, uint32_t suid);
int cred_setresgid(cred_t *c, uint32_t rgid, uint32_t egid, uint32_t sgid);
uint32_t cred_setfsuid(cred_t *c, uint32_t uid);
uint32_t cred_setfsgid(cred_t *c, uint32_t gid);
int cred_setgroups(cred_t *c, uint32_t n, const uint32_t *list);
int cred_in_group(const cred_t *c, uint32_t gid);
int cred_apply(cred_t *c, cred_op_t op, uint32_t a, uint32_t b, uint32_t d,
               uint32_t *old_id);
void cred_exec(cred_t *c, uint32_t file_uid, uint32_t file_gid,
               int setuid_bit, int setgid_bit);

#endif
