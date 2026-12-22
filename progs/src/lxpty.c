/** lxpty.c - pseudo-terminal probe (docs/spec/users.md, "Pseudo-terminals").
 *
 * Exercises the pty pair through the ordinary glibc path a real program
 * takes: posix_openpt, grantpt, unlockpt, ptsname, open on the slave,
 * isatty, termios (raw and canonical), a master-to-slave roundtrip,
 * slave-to-master output, echo, window size, and EOF after the master
 * closes. Prints "lxpty: <check> ok" or "lxpty: <check> FAIL <detail>",
 * then "PASS: lxpty-ok" with exit 0 or "lxpty: <n> failed" with exit 1.
 */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>

static int failures;

#define CHECK(cond, what) do {                                    \
    if (cond) {                                                   \
        printf("lxpty: %s ok\n", (what));                          \
    } else {                                                      \
        printf("lxpty: %s FAIL errno=%d\n", (what), errno);        \
        failures++;                                               \
    }                                                             \
} while (0)

int main(void) {
    int m = -1, s = -1;
    char *name = 0;
    char buf[32];
    struct termios tio;
    struct winsize ws;
    ssize_t n;
    struct pollfd pfd;

    m = posix_openpt(O_RDWR | O_NOCTTY);
    CHECK(m >= 0, "openpt");
    if (m < 0) goto done;
    CHECK(grantpt(m) == 0, "grantpt");
    CHECK(unlockpt(m) == 0, "unlockpt");
    name = ptsname(m);
    CHECK(name != 0 && strncmp(name, "/dev/pts/", 9) == 0, "ptsname");
    if (!name) goto done;
    s = open(name, O_RDWR | O_NOCTTY);
    CHECK(s >= 0, "open-slave");
    if (s < 0) goto done;
    CHECK(isatty(s), "slave-is-tty");
    CHECK(isatty(m), "master-is-tty");

    CHECK(tcgetattr(s, &tio) == 0, "tcgetattr");
    cfmakeraw(&tio);
    CHECK(tcsetattr(s, TCSANOW, &tio) == 0, "tcsetattr-raw");

    CHECK(write(m, "abc", 3) == 3, "master-write");
    n = read(s, buf, 3);
    CHECK(n == 3 && memcmp(buf, "abc", 3) == 0, "slave-read");

    CHECK(write(s, "xyz", 3) == 3, "slave-write");
    n = read(m, buf, 3);
    CHECK(n == 3 && memcmp(buf, "xyz", 3) == 0, "master-read");

    pfd.fd = s;
    pfd.events = POLLIN;
    pfd.revents = 0;
    CHECK(write(m, "q", 1) == 1, "master-write2");
    CHECK(poll(&pfd, 1, 0) == 1 && (pfd.revents & POLLIN), "poll-slave-in");
    CHECK(read(s, buf, 1) == 1, "slave-read2");

    tio.c_lflag |= ICANON | ECHO;
    CHECK(tcsetattr(s, TCSANOW, &tio) == 0, "tcsetattr-canon");
    CHECK(write(m, "hi\n", 3) == 3, "master-write-line");
    n = read(s, buf, sizeof(buf));
    CHECK(n == 3 && memcmp(buf, "hi\n", 3) == 0, "slave-read-line");

    ws.ws_row = 33;
    ws.ws_col = 111;
    ws.ws_xpixel = 0;
    ws.ws_ypixel = 0;
    CHECK(ioctl(m, TIOCSWINSZ, &ws) == 0, "master-set-winsz");
    memset(&ws, 0, sizeof(ws));
    CHECK(ioctl(s, TIOCGWINSZ, &ws) == 0 && ws.ws_row == 33 && ws.ws_col == 111,
          "slave-get-winsz");

    CHECK(close(m) == 0, "master-close");
    m = -1;
    n = read(s, buf, sizeof(buf));
    CHECK(n == 0, "slave-read-eof");

done:
    if (s >= 0) close(s);
    if (m >= 0) close(m);
    if (failures) {
        printf("lxpty: %d failed\n", failures);
        return 1;
    }
    printf("PASS: lxpty-ok\n");
    return 0;
}
