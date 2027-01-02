# Users, credentials and file permissions

## Purpose

MiniOS starts every process as root and never checked who owned a file.
This document specifies the Unix credential model (F1 of
`philosophy.md`): what a process is, what it may become, and what the VFS
enforces. The model is BSD/POSIX in shape, not Linux-specific: no
capabilities, no ACLs, no security labels.

## Credential state

Each process slot carries one `cred_t` (`headers/cred.h`):

| Field | Meaning |
|-------|---------|
| `uid`, `gid` | real user and group |
| `euid`, `egid` | effective, used for permission and privilege checks |
| `suid`, `sgid` | saved, restored by `execve` |
| `fsuid`, `fsgid` | filesystem, used by VFS checks; normally follows `euid`/`egid` |

All fields are `uint32_t`, root is 0. Supplementary groups ride the same
credential (`cred_t.groups`, `CRED_NGROUPS_MAX` 16): `setgroups` is
root-only, `getgroups` reports them, and the group permission class
matches `egid`/`fsgid` or any supplementary group.

## Sharing and inheritance

- `proc_create` copies the parent's credentials; pid 0 and a parentless
  process get root.
- `fork`, `clone`, `spawn` and `execve` inherit the copy. `execve` keeps
  real/effective/saved and resets `fsuid`/`fsgid` to `euid`/`egid`.
- Threads (`CLONE_THREAD`) each hold a copy, but a credential change is
  applied to every process in the thread group (`tgid`), under
  `sched_lock`. A thread never observes a half-updated group.

## Transition rules

Privileged means `euid == 0`. A call succeeds with 0 or fails with
`-EPERM`; no call ever widens the set beyond root's.

- `setuid(uid)` / `setgid(gid)`: root sets real, effective, saved and
  filesystem ids. A non-root process may set the effective id to its real
  or saved id; the filesystem id follows the effective one.
- `setresuid(r, e, s)` / `setresgid(r, e, s)`: `(uint32_t)-1` leaves a slot
  unchanged. Root sets any value. A non-root process may set each slot to
  one of its current real, effective or saved values. On success the
  filesystem id follows the effective one.
- `setreuid(r, e)` / `setregid(r, e)`: POSIX rules; when the real id
  changes the saved id takes the new effective id. `(uint32_t)-1` leaves
  a slot unchanged.
- `execve` of a set-user-ID/set-group-ID image raises the effective and
  saved id to the file owner/group (`cred_exec`), never the real ids;
  the filesystem ids follow the effective ones.
- `setfsuid(uid)` / `setfsgid(gid)`: always answer the previous value and
  never fail (Linux ABI). A non-root process may only switch between its
  real, effective, saved or current filesystem id; anything else leaves
  the value unchanged.
- `getuid`, `getgid`, `geteuid`, `getegid`, `getresuid`, `getresgid`
  report the caller's credentials. The `getres*` handlers copy three
  `uint32_t` values through `SANITIZE_*` and answer `-EFAULT` on a bad
  pointer.

## Beside credentials: pledge and unveil
Owner and mode say what a user may do; a program can give up more than that with
`pledge` and `unveil` (`philosophy.md`). Both are checked for root too, the path
check before the owner check, so neither ever grants what a mode denies.

## VFS enforcement (landed for MiniFS)

- Every MiniFS inode records `uid`, `gid` and mode (`gid` lives in the
  sealed pad area, so old images read it as 0). Permission is owner,
  group, other for read, write and execute (`headers/perm.h`).
- Root bypasses read and write checks but needs at least one execute bit
  to execute a file.
- `open` checks read or write on both open paths (the VFS mount and
  `kfopen`, which every ring-3 `open` takes; a denial is EACCES); `create`, `mkdir`, `unlink`, `rmdir` and
  `rename` check write+execute on the parent directory; the sticky bit
  restricts deletion in shared directories.
- `chmod`/`chown` are restricted to the owner (or root); `umask` is
  per-process, inherited, and applied at creation.
- `execve`/spawn require an execute bit on a MiniFS image; the image
  packer marks ELF files 0755.
- `stat`/`fstat` report the recorded owner and mode (MiniFS inode), and
  mounted ext4 files report their inode owner through the VFS `owner`
  verb (`ext4_vfs_owner`). FAT32 has no owner fields, so its files answer
  root by the default the verb defines.

- `fchmod`, `fchown` and `lchown` reach the inode behind the descriptor;
  `access`/`faccessat` answer from the caller's real ids.

Session entry:

- The account database rides the MiniFS `/etc` directory: `passwd`
  (`name:x:uid:gid:gecos:home:shell`), `group`
  (`name:x:gid:member,member`) and `shadow`
  (`name:$pbkdf2-sha256$<rounds>$<salt hex>$<digest hex>:...`).
- Boot runs `minifetch` from `/etc/init` and lands on the shell/desktop
  prompt; `getty` starts on demand (`mrun getty`). It is not run at boot
  because it blocks the shell: desktop launches (dock icons) are
  executed by the shell, so a foreground getty would freeze them until
  someone logs in. With one shared console, the login session and the
  desktop cannot both own input.
  `getty` prompts `login:`, reads the name and execs `login <name>`;
  `login` asks the password, verifies PBKDF2-HMAC-SHA256 against
  `/etc/shadow` (a wrong user and a wrong password answer the same
  `Login incorrect`), collects supplementary groups from `/etc/group`
  (primary gid first, like initgroups), then posts the verified identity
  to the native shell (`MINIOS_SYS_LOGIN`, root-only): when the shell
  regains control it swaps in that account and every builtin keeps
  working under it until `exit` prints `logout` and restores root. One
  session at a time. When a session is already active (or the kernel
  refuses) login falls back to the old path: `setgroups`, `setgid`,
  `setuid` - refusing to exec if any fails - and execs the passwd shell
  field, `sh`, the minimal ring-3 shell.
- Seeded accounts: `root`/`minios` (uid 0) and `demo`/`demo` (uid 1000,
  group `demo`, member of `wheel`). They are teaching defaults: edit
  `/etc/shadow` to change them.
- Reproduce the whole chain with
  `tools/boot_run.sh "mrun getty" demo demo idtest.elf exit`.

## Terminal (termios + line discipline)

- The console is one tty (`headers/tty.h`, `kernel/tty.c`) carrying the
  Linux x86_64 termios layout: `TCGETS`/`TCGETS2` and
  `TCSETS`/`TCSETSW`/`TCSETSF` on fds 0-2 when not redirected; any other
  descriptor is not a terminal (ENOTTY).
- Default attributes reproduce the historical raw console: ICANON
  clear, ECHO on, ICRNL on. Programs opt into canonical editing or
  silence exactly like Unix: `getty`, `login` and `sh` set ICANON with
  ECHO/ECHOE/ECHOK, and `login` clears ECHO around the password so it
  never reaches the screen (the discipline keeps doing the erase
  editing while echo is off).
- Canonical mode implements erase, kill, word erase and EOF (^D
  flushes the pending line, or reports EOF on an empty one), plus the
  ECHO, ECHOE, ECHOK, ECHONL and ECHOCTL echo controls.
- ISIG is acted on: VINTR (^C), VQUIT (^\\) and VSUSP (^Z) are never
  queued for the reader - the discipline echoes them (`^C`), flushes the
  pending input and signals the foreground process group through the
  kernel hook (`console_tty.sig_pgrp` -> `signal_send_pgrp`). With no
  foreground job the group is 0, so the characters only flush input.
- Known limitations: no VTIME/VMIN, no IXON/IXOFF, no output
  post-processing (OPOST), one console (no per-terminal session or
  controlling-terminal assignment, no TIOCSCTTY or /dev/tty).

## Pseudo-terminals (/dev/ptmx, /dev/pts/N)

`headers/pty.h` + `kernel/pty.c` add `PTY_PAIRS` (4) pseudo-terminal
pairs: `open("/dev/ptmx")` takes a master end and makes
`/dev/pts/<index>` (one digit) its slave while the master is open; the
slave is a full tty running the same line discipline as the console
(canonical editing, echo flags, ISIG). The master is a plain byte
channel: what it writes enters the slave's input, and the slave's
output plus echo queues back for it to read. `ptsname`, `grantpt`,
`unlockpt`, `isatty`, `tcgetattr`/`tcsetattr` (both the classic and the
termios2 variants glibc prefers), `TIOCGWINSZ`/`TIOCSWINSZ`,
`TIOCGPGRP`/`TIOCSPGRP` (ISIG signals go to that group through
`signal_send_pgrp`) and `TIOCGPTN`/`TIOCSPTLCK` work through the
ordinary libc path. Closing the master gives the slave EOF; closing the
slave gives the master EOF and the slave's writer EPIPE. Pair reads and
writes block yielding, honour `O_NONBLOCK` (EAGAIN) and integrate with
`poll` (POLLIN/POLLOUT/POLLHUP). There is no `/dev` filesystem: the two
paths are synthetic names `kfopen` routes to the pty table before any
VFS lookup. Pinned by `progs/src/lxpty.c` in the one-boot suite
(`PASS: lxpty-ok`).

## Process groups and sessions

- Every process slot carries `pgid` and `sid` (`proc_t`,
  `headers/sched.h`). `fork`, `clone` and `spawn` inherit both; the
  parentless pid-0 shell leads session 0, and every job the shell spawns
  from pid 0 starts in its own group (`pgid == pid`) at creation, before
  the child can run. Pipelines are merged into the first member's group
  before the shell waits, and that group is the console's foreground
  group until the job ends.
- `getpgrp`, `getpgid`, `setpgid`, `getsid` and `setsid` follow the Linux
  ABI: a session leader cannot change group or start a new session,
  groups are joined only within the caller's session, and only the
  caller or its child can be moved. A new session carries no controlling
  terminal (none is tracked).
- `kill(0, sig)` targets the caller's group, `kill(-pgid, sig)` an
  explicit one, and signal 0 is the existence probe. The pid-0 shell is
  never signalable; its descendants are.

## Non-goals

- Linux capabilities, SELinux/AppArmor-style labels, ACLs. `capget` (125)
  and `capset` (126) are explicit `-ENOSYS` stubs so probes and libcap
  fail closed instead of reading forged masks.
- Per-thread credentials that diverge inside a thread group.

## Acceptance

- `make test-cred`: host test of every transition rule, including the
  refusal paths, root bypass and the saved-id restore.
- BDD: a ring-3 program reads its ids, drops to a non-root user with
  `setresuid`, fails to regain root, and a forked child inherits the drop.
- BDD: `mrun getty` + account login starts a native shell session with
  the account's ids, a spawned program inherits them, and `exit` logs out.
- `make test-tty`: the line discipline, ISIG dispatch included.
- `mrun bin/pgrptest.elf` (in `src/test_all.sh`): a ring-3 program proves
  its job group, setsid refusal as leader, the refused/unknown cases,
  and a forked child leading a new session.
- Mutants: every removed check in `kernel/cred.c` dies on the host test.
