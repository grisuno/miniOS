/** Docstring: cred.c -- Unix credential transitions shared by the syscall
 * handlers (docs/spec/users.md). Pure C with no kernel dependency so the
 * host test links it directly.
 */
#include "cred.h"

static int id_in(uint32_t id, uint32_t a, uint32_t b, uint32_t c) {
    return id == a || id == b || id == c;
}

void cred_root(cred_t *c) {
    c->uid = CRED_ROOT;
    c->euid = CRED_ROOT;
    c->suid = CRED_ROOT;
    c->fsuid = CRED_ROOT;
    c->gid = CRED_ROOT;
    c->egid = CRED_ROOT;
    c->sgid = CRED_ROOT;
    c->fsgid = CRED_ROOT;
    c->ngroups = 0;
}

int cred_is_root(const cred_t *c) {
    return c->euid == CRED_ROOT;
}

int cred_setgroups(cred_t *c, uint32_t n, const uint32_t *list) {
    uint32_t i;
    if (!cred_is_root(c)) return CRED_EPERM;
    if (n > CRED_NGROUPS_MAX) return CRED_EINVAL;
    if (n != 0 && !list) return CRED_EINVAL;
    for (i = 0; i < n; i++)
        if (list[i] == CRED_ID_NONE) return CRED_EINVAL;
    for (i = 0; i < n; i++) c->groups[i] = list[i];
    c->ngroups = n;
    return 0;
}

int cred_in_group(const cred_t *c, uint32_t gid) {
    uint32_t i;
    if (gid == c->egid || gid == c->fsgid) return 1;
    for (i = 0; i < c->ngroups; i++)
        if (c->groups[i] == gid) return 1;
    return 0;
}

int cred_setuid(cred_t *c, uint32_t uid) {
    if (cred_is_root(c)) {
        c->uid = uid;
        c->euid = uid;
        c->suid = uid;
        c->fsuid = uid;
        return 0;
    }
    if (uid == c->uid || uid == c->suid) {
        c->euid = uid;
        c->fsuid = uid;
        return 0;
    }
    return CRED_EPERM;
}

int cred_setgid(cred_t *c, uint32_t gid) {
    if (cred_is_root(c)) {
        c->gid = gid;
        c->egid = gid;
        c->sgid = gid;
        c->fsgid = gid;
        return 0;
    }
    if (gid == c->gid || gid == c->sgid) {
        c->egid = gid;
        c->fsgid = gid;
        return 0;
    }
    return CRED_EPERM;
}

int cred_setreuid(cred_t *c, uint32_t ruid, uint32_t euid) {
    uint32_t old_uid = c->uid;
    if (ruid != CRED_ID_NONE && !cred_is_root(c) &&
        ruid != c->uid && ruid != c->euid) return CRED_EPERM;
    if (euid != CRED_ID_NONE && !cred_is_root(c) &&
        !id_in(euid, c->uid, c->euid, c->suid)) return CRED_EPERM;
    if (ruid != CRED_ID_NONE) c->uid = ruid;
    if (euid != CRED_ID_NONE) c->euid = euid;
    if (ruid != CRED_ID_NONE && ruid != old_uid) c->suid = c->euid;
    c->fsuid = c->euid;
    return 0;
}

int cred_setregid(cred_t *c, uint32_t rgid, uint32_t egid) {
    uint32_t old_gid = c->gid;
    if (rgid != CRED_ID_NONE && !cred_is_root(c) &&
        rgid != c->gid && rgid != c->egid) return CRED_EPERM;
    if (egid != CRED_ID_NONE && !cred_is_root(c) &&
        !id_in(egid, c->gid, c->egid, c->sgid)) return CRED_EPERM;
    if (rgid != CRED_ID_NONE) c->gid = rgid;
    if (egid != CRED_ID_NONE) c->egid = egid;
    if (rgid != CRED_ID_NONE && rgid != old_gid) c->sgid = c->egid;
    c->fsgid = c->egid;
    return 0;
}

int cred_setresuid(cred_t *c, uint32_t ruid, uint32_t euid, uint32_t suid) {
    if (!cred_is_root(c)) {
        if (ruid != CRED_ID_NONE && !id_in(ruid, c->uid, c->euid, c->suid))
            return CRED_EPERM;
        if (euid != CRED_ID_NONE && !id_in(euid, c->uid, c->euid, c->suid))
            return CRED_EPERM;
        if (suid != CRED_ID_NONE && !id_in(suid, c->uid, c->euid, c->suid))
            return CRED_EPERM;
    }
    if (ruid != CRED_ID_NONE) c->uid = ruid;
    if (euid != CRED_ID_NONE) c->euid = euid;
    if (suid != CRED_ID_NONE) c->suid = suid;
    c->fsuid = c->euid;
    return 0;
}

int cred_setresgid(cred_t *c, uint32_t rgid, uint32_t egid, uint32_t sgid) {
    if (!cred_is_root(c)) {
        if (rgid != CRED_ID_NONE && !id_in(rgid, c->gid, c->egid, c->sgid))
            return CRED_EPERM;
        if (egid != CRED_ID_NONE && !id_in(egid, c->gid, c->egid, c->sgid))
            return CRED_EPERM;
        if (sgid != CRED_ID_NONE && !id_in(sgid, c->gid, c->egid, c->sgid))
            return CRED_EPERM;
    }
    if (rgid != CRED_ID_NONE) c->gid = rgid;
    if (egid != CRED_ID_NONE) c->egid = egid;
    if (sgid != CRED_ID_NONE) c->sgid = sgid;
    c->fsgid = c->egid;
    return 0;
}

uint32_t cred_setfsuid(cred_t *c, uint32_t uid) {
    uint32_t old = c->fsuid;
    if (cred_is_root(c) || uid == c->fsuid ||
        id_in(uid, c->uid, c->euid, c->suid)) c->fsuid = uid;
    return old;
}

uint32_t cred_setfsgid(cred_t *c, uint32_t gid) {
    uint32_t old = c->fsgid;
    if (cred_is_root(c) || gid == c->fsgid ||
        id_in(gid, c->gid, c->egid, c->sgid)) c->fsgid = gid;
    return old;
}

int cred_apply(cred_t *c, cred_op_t op, uint32_t a, uint32_t b, uint32_t d,
               uint32_t *old_id) {
    if (old_id) *old_id = 0;
    switch (op) {
    case CRED_OP_SETUID:    return cred_setuid(c, a);
    case CRED_OP_SETGID:    return cred_setgid(c, a);
    case CRED_OP_SETREUID:  return cred_setreuid(c, a, b);
    case CRED_OP_SETREGID:  return cred_setregid(c, a, b);
    case CRED_OP_SETRESUID: return cred_setresuid(c, a, b, d);
    case CRED_OP_SETRESGID: return cred_setresgid(c, a, b, d);
    case CRED_OP_SETFSUID:
        if (old_id) *old_id = cred_setfsuid(c, a);
        return 0;
    case CRED_OP_SETFSGID:
        if (old_id) *old_id = cred_setfsgid(c, a);
        return 0;
    }
    return CRED_EPERM;
}

/** Docstring: Exec-time id transition (users.md): a set-user-ID or
 * set-group-ID image raises the effective and saved id to the file
 * owner/group; the real ids never move, and the filesystem ids follow
 * the effective ones so the new image opens files as its new identity. */
void cred_exec(cred_t *c, uint32_t file_uid, uint32_t file_gid,
               int setuid_bit, int setgid_bit) {
    if (setuid_bit) {
        c->euid = file_uid;
        c->suid = file_uid;
    }
    if (setgid_bit) {
        c->egid = file_gid;
        c->sgid = file_gid;
    }
    c->fsuid = c->euid;
    c->fsgid = c->egid;
}
