/*
 * tty - the console line discipline and termios state.
 *
 * Pure logic: no console driver, no kernel services beyond plain
 * memory moves, so the host test (tests/test_tty.c) drives it with its
 * own echo collector. kernel/console_in.c supplies the bytes and
 * headers/kernel.h the console; this file decides what a byte means.
 *
 * Defaults reproduce the historical MiniOS console: raw delivery with
 * echo (ICANON clear, ECHO set) and CR-to-NL translation. Programs opt
 * into canonical editing (ICANON) or silence (clear ECHO) through
 * TCSETS, exactly like a Unix terminal. ISIG characters (VINTR, VQUIT,
 * VSUSP) are never queued for the reader: they signalled the foreground
 * process group and flush the pending input, like a real tty.
 */

#include "tty.h"

tty_t console_tty;

static void put32(unsigned char *p, unsigned v) {
    p[0] = (unsigned char)v;
    p[1] = (unsigned char)(v >> 8);
    p[2] = (unsigned char)(v >> 16);
    p[3] = (unsigned char)(v >> 24);
}

static unsigned get32(const unsigned char *p) {
    return (unsigned)p[0] | ((unsigned)p[1] << 8) |
           ((unsigned)p[2] << 16) | ((unsigned)p[3] << 24);
}

void tty_init(tty_t *t, void (*putc)(int)) {
    unsigned i;
    for (i = 0; i < sizeof(*t); i++) ((unsigned char *)t)[i] = 0;
    t->putc = putc;
    t->iflag = TTY_ICRNL;
    t->lflag = TTY_ECHO;
    t->cc[TTY_VINTR] = 3;
    t->cc[TTY_VQUIT] = 28;
    t->cc[TTY_VERASE] = 127;
    t->cc[TTY_VKILL] = 21;
    t->cc[TTY_VEOF] = 4;
    t->cc[TTY_VMIN] = 1;
    t->cc[TTY_VSTART] = 17;
    t->cc[TTY_VSTOP] = 19;
    t->cc[TTY_VSUSP] = 26;
    t->cc[TTY_VWERASE] = 23;
}

void tty_reset_input(tty_t *t) {
    t->canon_len = 0;
    t->ready_len = 0;
    t->eof = 0;
}

static void push_ready(tty_t *t, int c) {
    if (t->ready_len < TTY_LINE_MAX) t->ready[t->ready_len++] = (char)c;
}

static void echo_char(tty_t *t, int c) {
    if (!(t->lflag & TTY_ECHO) || !t->putc) return;
    if ((t->lflag & TTY_ECHOCTL) && c < 0x20 && c != '\n' && c != '\t') {
        t->putc('^');
        t->putc(c + '@');
    } else {
        t->putc(c);
    }
}

static void echo_erase(tty_t *t) {
    if (!(t->lflag & TTY_ECHO) || !t->putc) return;
    if (t->lflag & TTY_ECHOE) {
        t->putc('\b');
        t->putc(' ');
        t->putc('\b');
    }
}

static void flush_canon(tty_t *t, int newline) {
    unsigned i;
    for (i = 0; i < t->canon_len; i++) push_ready(t, t->canon[i]);
    t->canon_len = 0;
    if (newline) push_ready(t, '\n');
}

void tty_feed(tty_t *t, int c) {
    if ((t->iflag & TTY_ICRNL) && c == '\r') c = '\n';
    if (t->lflag & TTY_ISIG) {
        int sig = 0;
        if (t->cc[TTY_VINTR] && c == t->cc[TTY_VINTR]) sig = TTY_SIGINT;
        else if (t->cc[TTY_VQUIT] && c == t->cc[TTY_VQUIT]) sig = TTY_SIGQUIT;
        else if (t->cc[TTY_VSUSP] && c == t->cc[TTY_VSUSP]) sig = TTY_SIGTSTP;
        if (sig) {
            if ((t->lflag & TTY_ECHO) && t->putc) {
                if (t->lflag & TTY_ECHOCTL) {
                    t->putc('^');
                    t->putc(c + '@');
                } else {
                    t->putc(c);
                }
                t->putc('\n');
            }
            t->canon_len = 0;
            t->ready_len = 0;
            if (t->sig_pgrp) t->sig_pgrp(t->fg_pgrp, sig);
            return;
        }
    }
    if (!(t->lflag & TTY_ICANON)) {
        echo_char(t, c);
        push_ready(t, c);
        return;
    }
    if (c == '\n' || (t->cc[TTY_VEOL] && c == t->cc[TTY_VEOL])) {
        echo_char(t, c);
        flush_canon(t, 1);
    } else if (t->cc[TTY_VERASE] && c == t->cc[TTY_VERASE]) {
        if (t->canon_len) { t->canon_len--; echo_erase(t); }
    } else if (t->cc[TTY_VKILL] && c == t->cc[TTY_VKILL]) {
        while (t->canon_len) { t->canon_len--; echo_erase(t); }
    } else if (t->cc[TTY_VWERASE] && c == t->cc[TTY_VWERASE]) {
        while (t->canon_len && t->canon[t->canon_len - 1] == ' ') {
            t->canon_len--;
            echo_erase(t);
        }
        while (t->canon_len && t->canon[t->canon_len - 1] != ' ') {
            t->canon_len--;
            echo_erase(t);
        }
    } else if (t->cc[TTY_VEOF] && c == t->cc[TTY_VEOF]) {
        if (t->canon_len == 0) t->eof = 1;
        else flush_canon(t, 0);
    } else {
        if (t->canon_len < TTY_LINE_MAX) {
            t->canon[t->canon_len++] = (char)c;
            echo_char(t, c);
        }
    }
}

unsigned tty_ready(const tty_t *t) {
    return t->ready_len;
}

unsigned tty_take(tty_t *t, char *buf, unsigned n) {
    unsigned i;
    if (n > t->ready_len) n = t->ready_len;
    for (i = 0; i < n; i++) buf[i] = t->ready[i];
    for (i = n; i < t->ready_len; i++) t->ready[i - n] = t->ready[i];
    t->ready_len -= n;
    return n;
}

int tty_eof(tty_t *t) {
    if (!t->eof) return 0;
    t->eof = 0;
    return 1;
}

int tty_get_attrs(const tty_t *t, unsigned char *out) {
    unsigned i;
    if (!out) return -1;
    for (i = 0; i < TTY_ATTRS_LEN; i++) out[i] = 0;
    put32(out, t->iflag);
    put32(out + 4, t->oflag);
    put32(out + 8, t->cflag);
    put32(out + 12, t->lflag);
    out[16] = 0;
    for (i = 0; i < TTY_NCCS; i++) out[17 + i] = t->cc[i];
    return 0;
}

int tty_set_attrs(tty_t *t, const unsigned char *in) {
    unsigned i;
    if (!in) return -1;
    t->iflag = get32(in);
    t->oflag = get32(in + 4);
    t->cflag = get32(in + 8);
    t->lflag = get32(in + 12);
    for (i = 0; i < TTY_NCCS; i++) t->cc[i] = in[17 + i];
    return 0;
}
