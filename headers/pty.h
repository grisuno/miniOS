/** Docstring: Pseudo-terminal pair contract (/dev/ptmx, /dev/pts/N), the
 * users.md terminal layer applied to a master-driven tty.
 *
 * A pair is one slave line discipline (tty.h: canon/erase/kill/ISIG, termios
 * round-trip) whose input comes from the master end and whose output (the
 * program's writes plus the discipline's echo) queues back to it. The master
 * end is a plain byte channel like a pipe end: no discipline of its own,
 * which is exactly what a terminal multiplexer or a shell-over-pty expects.
 * Paths are synthetic: the filesystem carries no /dev, so kfopen routes the
 * pty namespace here before any VFS lookup. Bounded table, heap-owned pairs,
 * fail-closed on every limit.
 */
#ifndef PTY_H
#define PTY_H

/* Forward declaration: KFILE carries a tag in kernel.h so this contract
 * stays usable without pulling the whole kernel header in. */
struct kfile;

/** Docstring: Pairs the table can hold at once (each is a slave tty plus a
 * 4 KB output ring, allocated on first open and freed with the last end). */
#define PTY_PAIRS 4

/** Docstring: Slave output ring capacity, one pipe ring's worth. */
#define PTY_CAP 4096

/** Docstring: Master device path. */
#define PTY_PATH_MASTER "/dev/ptmx"

/** Docstring: Slave device path prefix, followed by the pair index. */
#define PTY_PATH_SLAVE "/dev/pts/"

/** Docstring: Largest slave index the path parser accepts as one digit. */
#define PTY_INDEX_MAX 9

/** Docstring: Slave window size before anyone sets one (a classic 80x24). */
#define PTY_DEF_COLS 80
#define PTY_DEF_ROWS 24

/** Docstring: Reserve the pair table. Called once at boot. */
void pty_init(void);

/** Docstring: Open hook for kfopen. Returns 1 when path belongs to the pty
 * namespace, storing the new handle in *out (null with kerrno set on
 * failure); 0 when the path is an ordinary filesystem name. */
int pty_kfopen(const char *path, struct kfile **out);

/** Docstring: 1 when the handle is a pty end (either side). */
int pty_is_pty(const struct kfile *f);

/** Docstring: 1 when the handle is the master end. */
int pty_is_master(const struct kfile *f);

/** Docstring: Read from a pty end. Master: slave output bytes, 0 at EOF
 * once the slave is closed. Slave: line-discipline input. Blocks yielding
 * while empty, returns 0 at EOF, and with O_NONBLOCK returns 0 with kerrno
 * EAGAIN when nothing is ready. Never negative: the syscall layer turns the
 * would-block case into -EAGAIN. */
unsigned long pty_read(struct kfile *f, void *buf, unsigned long n);

/** Docstring: Write to a pty end. Master: bytes enter the slave discipline
 * (echo lands in the master's read ring). Slave: bytes queue for the
 * master. Blocks yielding while the peer ring is full unless O_NONBLOCK,
 * in which case it stores what fits (0 with kerrno EAGAIN, or EPIPE when
 * the peer end is closed). */
unsigned long pty_write(struct kfile *f, const void *buf, unsigned long n);

/** Docstring: poll(2) revents for a pty end: POLLIN when readable,
 * POLLOUT when writable, POLLHUP once the peer end is closed. */
int pty_poll(struct kfile *f);

/** Docstring: ioctl on a pty end, the terminal requests a slave answers
 * (TCGETS/TCSETS/TCSETSF, TIOCGWINSZ/TIOCSWINSZ, TIOCGPGRP/TIOCSPGRP) and
 * the master requests a multiplexer needs (TIOCGPTN, TIOCSPTLCK,
 * TIOCGWINSZ, FIONREAD). Returns 0, or a negative Linux errno. */
long pty_ioctl(struct kfile *f, unsigned long req, unsigned long arg);

/** Docstring: Bytes a read would return now (FIONREAD). */
int pty_readable(const struct kfile *f);

/** Docstring: 1 when a read would report end of file (no more bytes can
 * ever arrive): the peer end is closed and the buffer drained. The syscall
 * layer tells a would-block zero (nonblocking, peer still open) from EOF
 * with this. */
int pty_at_eof(const struct kfile *f);

/** Docstring: Release one end; the last end frees the pair. */
void pty_release(struct kfile *f);

#endif
