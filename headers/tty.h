#ifndef TTY_H
#define TTY_H

/* Terminal line discipline and termios state (docs/spec/users.md).
 * The struct round-trips the Linux x86_64 termios layout so ring-3
 * programs (glibc, libc-less ones with raw syscalls) share one ABI:
 *   [0..3] c_iflag [4..7] c_oflag [8..11] c_cflag [12..15] c_lflag
 *   [16] c_line [17..35] c_cc[NCCS]
 * Only the flags the MiniOS console honours are implemented (ICRNL,
 * ICANON, ECHO family); the rest round-trip as stored. */

#define TTY_NCCS 19
#define TTY_LINE_MAX 256
#define TTY_ATTRS_LEN 36

#define TTY_ICRNL 0x0100

/* Signal numbers the ISIG characters raise (Linux numbering); the tty
 * names them so the discipline stays free of kernel signal headers. */
#define TTY_SIGINT  2
#define TTY_SIGQUIT 3
#define TTY_SIGTSTP 20

#define TTY_ISIG   0x0001
#define TTY_ICANON 0x0002
#define TTY_ECHO   0x0008
#define TTY_ECHOE  0x0010
#define TTY_ECHOK  0x0020
#define TTY_ECHONL 0x0040
#define TTY_ECHOCTL 0x0200

#define TTY_VINTR 0
#define TTY_VQUIT 1
#define TTY_VERASE 2
#define TTY_VKILL 3
#define TTY_VEOF 4
#define TTY_VTIME 5
#define TTY_VMIN 6
#define TTY_VSTART 8
#define TTY_VSTOP 9
#define TTY_VSUSP 10
#define TTY_VEOL 11
#define TTY_VWERASE 14

typedef struct tty {
    unsigned iflag;
    unsigned oflag;
    unsigned cflag;
    unsigned lflag;
    unsigned char cc[TTY_NCCS];
    char canon[TTY_LINE_MAX];
    unsigned canon_len;
    char ready[TTY_LINE_MAX];
    unsigned ready_len;
    int eof;
    void (*putc)(int);
    /* Foreground process group and the kernel hook that signals it:
     * ISIG characters (^C, ^\, ^Z) go here instead of the read queue.
     * The host test injects its own collector. */
    int fg_pgrp;
    void (*sig_pgrp)(int pgid, int sig);
} tty_t;

extern tty_t console_tty;

void tty_init(tty_t *t, void (*putc)(int));
void tty_reset_input(tty_t *t);
void tty_feed(tty_t *t, int c);
unsigned tty_ready(const tty_t *t);
unsigned tty_take(tty_t *t, char *buf, unsigned n);
int tty_eof(tty_t *t);
int tty_get_attrs(const tty_t *t, unsigned char *out);
int tty_set_attrs(tty_t *t, const unsigned char *in);

#endif
