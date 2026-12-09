/** Docstring: Host test for kernel/cred.c (make test-cred).
 *
 * Asserts the transition rules of docs/spec/users.md: root may set every
 * field, a non-root process may only move to an id it already holds, the
 * saved id is restored by setreuid, setfsuid never fails and never widens,
 * and a refused call leaves the credential untouched. A mutant that drops
 * a check returns success or widens a set where this test demands the
 * opposite, so it dies here with no QEMU boot.
 */

#include <stdio.h>

#include "cred.h"

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { \
        failures++; \
        fprintf(stderr, "FAIL: %s (line %d)\n", (msg), __LINE__); \
    } \
} while (0)

static void make(cred_t *c, uint32_t r, uint32_t e, uint32_t s) {
    cred_root(c);
    c->uid = r;
    c->euid = e;
    c->suid = s;
    c->fsuid = e;
    c->gid = r;
    c->egid = e;
    c->sgid = s;
    c->fsgid = e;
}

static void test_root_default(void) {
    cred_t c;
    cred_root(&c);
    CHECK(c.uid == 0 && c.euid == 0 && c.suid == 0 && c.fsuid == 0, "root uid fields");
    CHECK(c.gid == 0 && c.egid == 0 && c.sgid == 0 && c.fsgid == 0, "root gid fields");
    CHECK(cred_is_root(&c), "root is privileged");
}

static void test_setuid_root(void) {
    cred_t c;
    cred_root(&c);
    CHECK(cred_setuid(&c, 1000) == 0, "root setuid succeeds");
    CHECK(c.uid == 1000 && c.euid == 1000 && c.suid == 1000 && c.fsuid == 1000,
          "root setuid sets every uid field");
    CHECK(c.gid == 0 && c.egid == 0, "setuid never touches gid");
    CHECK(!cred_is_root(&c), "uid 1000 is not privileged");
}

static void test_setuid_unprivileged(void) {
    cred_t c;
    make(&c, 1000, 1000, 1000);
    CHECK(cred_setuid(&c, 1000) == 0, "setuid to real id succeeds");
    make(&c, 1000, 1000, 0);
    CHECK(cred_setuid(&c, 0) == 0, "setuid to saved id succeeds");
    CHECK(c.uid == 1000 && c.euid == 0 && c.suid == 0 && c.fsuid == 0,
          "unprivileged setuid only moves euid and fsuid");
    make(&c, 1000, 1000, 1000);
    CHECK(cred_setuid(&c, 2000) == CRED_EPERM, "setuid to foreign id refused");
    CHECK(c.uid == 1000 && c.euid == 1000 && c.fsuid == 1000, "refusal leaves ids");
}

static void test_setgid(void) {
    cred_t c;
    cred_root(&c);
    CHECK(cred_setgid(&c, 10) == 0, "root setgid succeeds");
    CHECK(c.gid == 10 && c.egid == 10 && c.sgid == 10 && c.fsgid == 10,
          "root setgid sets every gid field");
    CHECK(c.uid == 0 && c.euid == 0, "setgid never touches uid");
    make(&c, 1000, 1000, 0);
    CHECK(cred_setgid(&c, 0) == 0, "setgid to saved id succeeds");
    CHECK(c.gid == 1000 && c.egid == 0 && c.fsgid == 0,
          "unprivileged setgid only moves egid and fsgid");
    CHECK(cred_setgid(&c, 2000) == CRED_EPERM, "setgid to foreign id refused");
}

static void test_setresuid(void) {
    cred_t c;
    cred_root(&c);
    CHECK(cred_setresuid(&c, 1, 2, 3) == 0, "root setresuid succeeds");
    CHECK(c.uid == 1 && c.euid == 2 && c.suid == 3 && c.fsuid == 2,
          "root setresuid sets all and fsuid follows euid");
    make(&c, 1000, 0, 0);
    CHECK(cred_setresuid(&c, 1000, 1000, CRED_ID_NONE) == 0, "drop to real id");
    CHECK(c.uid == 1000 && c.euid == 1000 && c.suid == 0 && c.fsuid == 1000,
          "setresuid keeps untouched slots");
    CHECK(cred_setresuid(&c, 2000, CRED_ID_NONE, CRED_ID_NONE) == CRED_EPERM,
          "foreign real id refused");
    CHECK(c.uid == 1000 && c.euid == 1000, "refusal leaves ids");
    CHECK(cred_setresuid(&c, CRED_ID_NONE, CRED_ID_NONE, CRED_ID_NONE) == 0,
          "all-NONE succeeds");
    CHECK(c.suid == 0 && c.fsuid == c.euid, "all-NONE changes nothing but fsuid sync");
}

static void test_setresgid(void) {
    cred_t c;
    make(&c, 1000, 1000, 0);
    CHECK(cred_setresgid(&c, CRED_ID_NONE, 1000, CRED_ID_NONE) == 0,
          "egid may move to real gid");
    CHECK(c.gid == 1000 && c.egid == 1000 && c.sgid == 0 && c.fsgid == 1000,
          "setresgid tracks fields");
    CHECK(cred_setresgid(&c, CRED_ID_NONE, 2000, CRED_ID_NONE) == CRED_EPERM,
          "foreign egid refused");
    CHECK(c.egid == 1000, "refusal leaves egid");
}

static void test_setreuid_saved(void) {
    cred_t c;
    make(&c, 1000, 0, 0);
    CHECK(cred_setreuid(&c, 0, 0) == 0, "setreuid to euid succeeds");
    CHECK(c.uid == 0 && c.euid == 0 && c.suid == 0, "real change updates saved id");
    make(&c, 1000, 1000, 77);
    CHECK(cred_setreuid(&c, CRED_ID_NONE, 77) == 0, "euid may move to saved id");
    CHECK(c.suid == 77 && c.euid == 77, "saved id intact when real id unchanged");
    make(&c, 1000, 1000, 77);
    CHECK(cred_setreuid(&c, 2000, CRED_ID_NONE) == CRED_EPERM, "foreign real id refused");
    CHECK(c.uid == 1000, "refusal leaves real id");
}

static void test_setfsuid(void) {
    cred_t c;
    make(&c, 1000, 1000, 1000);
    CHECK(cred_setfsuid(&c, 0) == 1000, "setfsuid answers previous value");
    CHECK(c.fsuid == 1000, "foreign fsuid silently refused");
    CHECK(cred_setfsuid(&c, 1000) == 1000, "same fsuid accepted");
    cred_root(&c);
    CHECK(cred_setfsuid(&c, 55) == 0, "root setfsuid answers previous");
    CHECK(c.fsuid == 55, "root setfsuid updates");
    CHECK(cred_setfsgid(&c, 66) == 0, "root setfsgid answers previous");
    CHECK(c.fsgid == 66, "root setfsgid updates");
}

static void test_exec_setid(void) {
    cred_t c;
    cred_root(&c);
    cred_exec(&c, 1000, 1000, 0, 0);
    CHECK(c.uid == 0 && c.euid == 0, "plain exec keeps real and effective id");
    CHECK(c.fsuid == 0 && c.fsgid == 0, "plain exec resyncs filesystem ids");
    c.fsuid = 55;
    c.fsgid = 66;
    cred_exec(&c, 1000, 1000, 0, 0);
    CHECK(c.fsuid == c.euid && c.fsgid == c.egid,
          "plain exec resets stale filesystem ids");
    cred_root(&c);
    cred_exec(&c, 1000, 1001, 1, 1);
    CHECK(c.euid == 1000 && c.suid == 1000, "setuser-ID exec raises effective and saved");
    CHECK(c.egid == 1001 && c.sgid == 1001, "setgroup-ID exec raises effective and saved");
    CHECK(c.uid == 0 && c.gid == 0, "setid exec never moves the real ids");
    CHECK(c.fsuid == 1000 && c.fsgid == 1001, "setid exec moves filesystem ids too");
    make(&c, 1000, 1000, 1000);
    cred_exec(&c, 2000, 2000, 1, 0);
    CHECK(c.euid == 2000 && c.suid == 2000, "unprivileged setuid exec takes the owner");
    CHECK(c.egid == 1000 && c.sgid == 1000, "setuid bit alone leaves group ids");
    CHECK(c.uid == 1000, "real id survives the setuid exec");
}

static void test_groups(void) {
    cred_t c;
    uint32_t g[3] = { 10, 20, 30 };
    cred_root(&c);
    CHECK(cred_setgroups(&c, 3, g) == 0, "root sets supplementary groups");
    CHECK(c.ngroups == 3 && c.groups[1] == 20, "groups stored in order");
    CHECK(cred_in_group(&c, 20), "supplementary group matches");
    CHECK(cred_in_group(&c, c.egid), "primary group matches");
    CHECK(!cred_in_group(&c, 99), "unknown group does not match");
    c.uid = c.euid = c.suid = c.fsuid = 1000;
    CHECK(cred_setgroups(&c, 0, 0) == CRED_EPERM, "non-root cannot set groups");
    CHECK(c.ngroups == 3, "refused setgroups leaves the list intact");
    cred_root(&c);
    CHECK(cred_setgroups(&c, CRED_NGROUPS_MAX + 1, g) == CRED_EINVAL, "too many groups");
    g[0] = CRED_ID_NONE;
    CHECK(cred_setgroups(&c, 1, g) == CRED_EINVAL, "unrepresentable group id");
}

int main(void) {
    test_root_default();
    test_setuid_root();
    test_setuid_unprivileged();
    test_setgid();
    test_setresuid();
    test_setresgid();
    test_setreuid_saved();
    test_setfsuid();
    test_exec_setid();
    test_groups();
    if (failures) {
        fprintf(stderr, "test_cred: %d failure(s)\n", failures);
        return 1;
    }
    printf("test_cred: ok\n");
    return 0;
}
