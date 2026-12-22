/** lxpair.c - AF_UNIX socket pair probe (docs/spec/network.md,
 * "socketpair".
 *
 * Exercises what static glibc needs from socketpair(2) through the
 * ordinary libc wrappers: a stream pair with a roundtrip in both
 * directions, poll(POLLIN) readiness, EAGAIN on a non-blocking empty
 * read, EOF and EPIPE after the peer closes (send with MSG_NOSIGNAL),
 * a datagram pair keeping message boundaries and truncating like Linux,
 * and the refused family. No host fixture is needed: the pair is local.
 *
 * Usage: lxpair
 * Prints "lxpair: <check> ok" or "lxpair: <check> FAIL <detail>", then
 * "PASS: lxpair-ok" with exit 0, or "lxpair: <n> failed" with exit 1.
 */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static int failures;

#define CHECK(cond, what) do {                                    \
    if (cond) {                                                   \
        printf("lxpair: %s ok\n", (what));                         \
    } else {                                                      \
        printf("lxpair: %s FAIL errno=%d\n", (what), errno);       \
        failures++;                                               \
    }                                                             \
} while (0)

int main(void) {
    int sv[2] = { -1, -1 };
    int dg[2] = { -1, -1 };
    int bad[2] = { -1, -1 };
    char buf[16];
    struct pollfd pfd;
    ssize_t n;

    CHECK(socketpair(AF_UNIX, SOCK_STREAM, 0, sv) == 0, "stream-pair");
    CHECK(write(sv[0], "ping", 4) == 4, "write-a");
    n = read(sv[1], buf, sizeof(buf));
    CHECK(n == 4 && memcmp(buf, "ping", 4) == 0, "read-b");
    CHECK(write(sv[1], "pong", 4) == 4, "write-b");
    n = read(sv[0], buf, sizeof(buf));
    CHECK(n == 4 && memcmp(buf, "pong", 4) == 0, "read-a");

    CHECK(write(sv[0], "x", 1) == 1, "write-a2");
    pfd.fd = sv[1];
    pfd.events = POLLIN;
    pfd.revents = 0;
    CHECK(poll(&pfd, 1, 0) == 1 && (pfd.revents & POLLIN) != 0, "poll-in");
    CHECK(read(sv[1], buf, 1) == 1, "read-x");

    CHECK(fcntl(sv[0], F_SETFL, O_NONBLOCK) == 0, "set-nonblock");
    errno = 0;
    n = read(sv[0], buf, 1);
    CHECK(n == -1 && errno == EAGAIN, "read-empty-eagain");

    CHECK(close(sv[0]) == 0, "close-a");
    CHECK(read(sv[1], buf, sizeof(buf)) == 0, "read-eof");
    errno = 0;
    n = send(sv[1], "z", 1, MSG_NOSIGNAL);
    CHECK(n == -1 && errno == EPIPE, "send-epipe");
    CHECK(close(sv[1]) == 0, "close-b");

    CHECK(socketpair(AF_UNIX, SOCK_DGRAM, 0, dg) == 0, "dgram-pair");
    CHECK(write(dg[0], "hello", 5) == 5, "dgram-write");
    CHECK(write(dg[0], "second", 6) == 6, "dgram-write2");
    n = read(dg[1], buf, 3);
    CHECK(n == 3 && memcmp(buf, "hel", 3) == 0, "dgram-truncates");
    n = read(dg[1], buf, sizeof(buf));
    CHECK(n == 6 && memcmp(buf, "second", 6) == 0, "dgram-boundary");
    CHECK(close(dg[0]) == 0 && close(dg[1]) == 0, "dgram-close");

    errno = 0;
    CHECK(socketpair(AF_INET, SOCK_STREAM, 0, bad) == -1, "refused-family");
    CHECK(bad[0] == -1 && bad[1] == -1, "refused-no-fds");

    if (failures) {
        printf("lxpair: %d failed\n", failures);
        return 1;
    }
    printf("PASS: lxpair-ok\n");
    return 0;
}
