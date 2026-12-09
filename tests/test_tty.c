/*
 * Host test for the terminal line discipline (kernel/tty.c).
 *
 * Drives tty_feed/tty_take with a collecting echo callback and asserts
 * the canonical editing rules (erase, kill, word erase, eof, CR-to-NL)
 * plus the termios attribute round-trip. Run with `make test-tty`.
 */

#include <stdio.h>
#include <string.h>

#include "tty.h"

static char echo_buf[512];
static unsigned echo_len;

static void collect(int c) {
    if (echo_len < sizeof(echo_buf) - 1) echo_buf[echo_len++] = (char)c;
    echo_buf[echo_len] = 0;
}

static int sig_pgid_seen;
static int sig_seen;

static void collect_sig(int pgid, int sig) {
    sig_pgid_seen = pgid;
    sig_seen = sig;
}

static int failures;

static void check(int cond, const char *what) {
    if (!cond) {
        printf("FAIL: %s\n", what);
        failures++;
    } else {
        printf("ok: %s\n", what);
    }
}

static void check_ready(tty_t *t, const char *want, const char *what) {
    char buf[TTY_LINE_MAX + 1];
    unsigned n = tty_take(t, buf, sizeof(buf));
    buf[n] = 0;
    check(strcmp(buf, want) == 0, what);
    if (strcmp(buf, want) != 0) printf("  got [%s] want [%s]\n", buf, want);
}

static void feed_str(tty_t *t, const char *s) {
    while (*s) tty_feed(t, (unsigned char)*s++);
}

int main(void) {
    tty_t t;

    tty_init(&t, collect);
    check(t.lflag == TTY_ECHO, "default lflag is ECHO only (raw delivery)");
    check((t.iflag & TTY_ICRNL) != 0, "default iflag translates CR to NL");

    echo_len = 0;
    feed_str(&t, "ab");
    check(tty_ready(&t) == 2, "raw mode delivers bytes immediately");
    check_ready(&t, "ab", "raw bytes come back unchanged");
    check(strcmp(echo_buf, "ab") == 0, "raw mode echoes input");

    t.lflag |= TTY_ICANON | TTY_ECHOE | TTY_ECHOCTL;
    echo_len = 0;
    feed_str(&t, "helX");
    tty_feed(&t, 127);
    feed_str(&t, "lo\n");
    check_ready(&t, "hello\n", "erase drops the previous character");
    check(strcmp(echo_buf, "helX\b \blo\n") == 0, "erase echoes backspace space backspace");

    echo_len = 0;
    feed_str(&t, "abc");
    tty_feed(&t, 21);
    feed_str(&t, "xy\n");
    check_ready(&t, "xy\n", "kill drops the whole line");

    echo_len = 0;
    feed_str(&t, "foo bar");
    tty_feed(&t, 23);
    feed_str(&t, "baz\n");
    check_ready(&t, "foo baz\n", "word erase drops the last word");

    tty_feed(&t, 4);
    check(tty_eof(&t) == 1, "eof on an empty line reports EOF");
    check(tty_eof(&t) == 0, "EOF flag is consumed by one check");
    feed_str(&t, "ab");
    tty_feed(&t, 4);
    check(tty_ready(&t) == 2, "eof flushes the pending line without a newline");
    check_ready(&t, "ab", "flushed line keeps its bytes");

    echo_len = 0;
    t.lflag &= ~TTY_ECHO;
    feed_str(&t, "q\n");
    check(echo_len == 0, "ECHO clear silences the discipline");
    check_ready(&t, "q\n", "silent input still delivers");

    t.lflag |= TTY_ECHO;
    feed_str(&t, "a\r");
    check_ready(&t, "a\n", "CR is translated to NL under ICRNL");

    t.sig_pgrp = collect_sig;
    t.fg_pgrp = 42;
    t.lflag |= TTY_ISIG;
    echo_len = 0;
    feed_str(&t, "partial");
    tty_feed(&t, 3);
    check(sig_seen == TTY_SIGINT && sig_pgid_seen == 42,
          "ISIG ^C signals the foreground group");
    check(tty_ready(&t) == 0, "ISIG ^C flushes the pending line");
    check(strcmp(echo_buf, "partial^C\n") == 0, "^C is echoed with ECHOCTL");
    sig_seen = 0;
    feed_str(&t, "x");
    tty_feed(&t, 26);
    check(sig_seen == TTY_SIGTSTP, "ISIG ^Z raises SIGTSTP");
    tty_feed(&t, 28);
    check(sig_seen == TTY_SIGQUIT, "ISIG ^\\ raises SIGQUIT");
    t.fg_pgrp = 0;
    t.sig_pgrp = 0;
    sig_seen = 0;
    tty_feed(&t, 3);
    check(sig_seen == 0 && tty_ready(&t) == 0, "no hook: ^C is still swallowed");
    t.lflag &= ~TTY_ISIG;
    tty_feed(&t, 3);
    feed_str(&t, "z\n");
    check_ready(&t, "\003z\n", "ISIG clear delivers ^C as an ordinary byte");
    feed_str(&t, "v\n");
    check_ready(&t, "v\n", "input keeps flowing after the signal chars");

    {
        unsigned char attrs[TTY_ATTRS_LEN];
        tty_t t2;
        tty_init(&t2, 0);
        t2.lflag |= TTY_ICANON;
        t2.cc[TTY_VERASE] = 8;
        t2.iflag = 0;
        check(tty_get_attrs(&t2, attrs) == 0, "attrs serialize");
        check(attrs[12] == (TTY_ECHO | TTY_ICANON) && attrs[13] == 0, "lflag is little-endian at offset 12");
        check(attrs[17 + TTY_VERASE] == 8, "cc lands at offset 17");
        attrs[12] = TTY_ECHO;
        check(tty_set_attrs(&t2, attrs) == 0, "attrs deserialize");
        check(t2.lflag == TTY_ECHO && !(t2.lflag & TTY_ICANON), "lflag round-trips");
    }

    if (failures) {
        printf("%d FAIL\n", failures);
        return 1;
    }
    printf("OK\n");
    return 0;
}
