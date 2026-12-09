/** Docstring: Host test for kernel/perm.c (make test-perm).
 *
 * Asserts the permission decision of docs/spec/users.md: owner, group and
 * other classes, owner precedence over group, combined requests, root
 * bypass for read and write, and the execute exception (root still needs
 * one execute bit). A mutant that drops a class or the exception returns
 * the wrong answer where this test pins it, so it dies on the host.
 */

#include <stdio.h>

#include "perm.h"

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { \
        failures++; \
        fprintf(stderr, "FAIL: %s (line %d)\n", (msg), __LINE__); \
    } \
} while (0)

#define OWNER 1000u
#define GROUP 100u
#define OTHER 2000u

static void test_owner(void) {
    unsigned short mode = 0644;
    CHECK(perm_check(mode, OWNER, GROUP, OWNER, GROUP, PERM_R) == 0, "owner read");
    CHECK(perm_check(mode, OWNER, GROUP, OWNER, GROUP, PERM_W) == 0, "owner write");
    CHECK(perm_check(mode, OWNER, GROUP, OWNER, GROUP, PERM_X) != 0, "owner exec denied");
    CHECK(perm_check(mode, OWNER, GROUP, OWNER, GROUP, PERM_R | PERM_W) == 0,
          "owner combined");
}

static void test_group(void) {
    unsigned short mode = 0640;
    CHECK(perm_check(mode, OWNER, GROUP, OTHER, GROUP, PERM_R) == 0, "group read");
    CHECK(perm_check(mode, OWNER, GROUP, OTHER, GROUP, PERM_W) != 0, "group write denied");
    CHECK(perm_check(mode, OWNER, GROUP, OTHER, OTHER, PERM_R) != 0, "other read denied");
}

static void test_other(void) {
    unsigned short mode = 0750;
    CHECK(perm_check(mode, OWNER, GROUP, OTHER, OTHER, PERM_R) != 0, "other read denied");
    CHECK(perm_check(mode, OWNER, GROUP, OTHER, OTHER, PERM_X) != 0, "other exec denied");
    mode = 0754;
    CHECK(perm_check(mode, OWNER, GROUP, OTHER, OTHER, PERM_R) == 0, "other read allowed");
}

static void test_owner_precedence(void) {
    unsigned short mode = 0040;
    CHECK(perm_check(mode, OWNER, GROUP, OWNER, GROUP, PERM_R) != 0,
          "owner class wins over group");
}

static void test_root(void) {
    CHECK(perm_check(0000, OWNER, GROUP, 0, 0, PERM_R) == 0, "root reads mode 0");
    CHECK(perm_check(0000, OWNER, GROUP, 0, 0, PERM_W) == 0, "root writes mode 0");
    CHECK(perm_check(0000, OWNER, GROUP, 0, 0, PERM_X) != 0, "root exec needs a bit");
    CHECK(perm_check(0100, OWNER, GROUP, 0, 0, PERM_X) == 0, "root exec with owner bit");
    CHECK(perm_check(0001, OWNER, GROUP, 0, 0, PERM_X) == 0, "root exec with other bit");
    CHECK(perm_check(0644, OWNER, GROUP, 0, 0, PERM_X) != 0, "root exec denied on 0644");
}

static void test_groups(void) {
    uint32_t g[2] = { GROUP, 9 };
    CHECK(perm_check_groups(0040, OWNER, GROUP, OWNER + 1, 7, g, 2, PERM_R) == 0,
          "supplementary group grants group bits");
    {
        uint32_t other[2] = { 9, 8 };
        CHECK(perm_check_groups(0004, OWNER, GROUP, OWNER + 1, 7, other, 2,
                                PERM_R) == 0,
              "other bits when no group matches");
    }
    CHECK(perm_check_groups(0040, OWNER, GROUP, OWNER + 1, 7, g, 2, PERM_W) != 0,
          "group bits still checked for members");
}

int main(void) {
    test_owner();
    test_group();
    test_other();
    test_owner_precedence();
    test_root();
    test_groups();
    if (failures) {
        fprintf(stderr, "test_perm: %d failure(s)\n", failures);
        return 1;
    }
    printf("test_perm: ok\n");
    return 0;
}
