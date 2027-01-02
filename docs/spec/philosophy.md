# Philosophy: BSD-first native design, Linux as a compatibility surface

## Purpose

MiniOS is a Unix-like teaching and workstation OS with its own x86-64
kernel. It runs Linux binaries unmodified (hard requirement) and it also
carries its own ABI, toolchain and security model. This document fixes which
lineage owns what, so the two never blur: BSD ideas shape the native kernel
and userland, Linux shapes only the compatibility ABI.

## Two layers

| Layer | Owner | Examples |
|-------|-------|----------|
| Native | MiniOS, BSD-first | `minios_abi.h` layout, VFS, scheduler, security model, shell, desktop, CVM |
| Compatibility | Linux ABI | syscall numbers 0..199, ELF `ET_EXEC`/`ET_DYN` loading, `prctl`, `seccomp-bpf`, `/proc/self/exe` |

A Linux binary may use the compatibility layer. Native MiniOS programs use
the native ABI. The compatibility layer never defines the native security
model, and the native model never breaks a Linux binary that runs today.

## Prohibitions

- No SELinux, AppArmor, Smack, Tomoyo, or any pluggable LSM/MAC framework.
  No security labels, domains, or policy modules. Security decisions are
  explicit code in the syscall dispatcher and the VFS, as in OpenBSD.
- No code, library, or language runtime adopted because it comes from
  NSA/CIA programs. Provenance is recorded in `PROVENANCE.json` and gated
  by `tools/check_provenance.py` in `make lint`.
- No third-party dependency without a manifest entry naming its origin and
  license.
- `seccomp-bpf` is not a native security mechanism. It is a Linux ABI
  surface implemented in-house (`kernel/seccomp_bpf.c`,
  `kernel/proc_sec.c`) so Linux binaries that sandbox themselves keep
  working. Native sandboxing is pledge/unveil/capsicum.

## Native security model (contracts)

The model is explicit, per-process and monotonic: a process can only lose
privileges, never gain them.

- `pledge(promises, execpromises)` (OpenBSD): a process declares the
  syscall classes it needs. The dispatcher denies anything outside the set.
  `execpromises` applies after `execve`. The call can only narrow.
- `unveil(path, flags)` (OpenBSD): a process declares which paths it may
  see. Path resolution fails for anything not unveiled. `unveil(NULL, NULL)`
  locks the set. The call can only narrow.
- `cap_enter()` and per-fd rights (FreeBSD Capsicum): in capability mode a
  process may use its descriptors and a small whitelist of syscalls, and
  may not resolve new names.
- `chroot` remains the classic coarse confinement primitive.

`pledge` and `unveil` exist (next section); Capsicum and `chroot` are planned.

Every service runs pledged and unveiled. Privilege separation is the
default, not an add-on. There is no global policy file and no bypass flag:
the sandbox belongs to the process that enters it.

### pledge and unveil (`kernel/pledge.c`, `headers/pledge.h`)

`MINIOS_SYS_PLEDGE(promises, execpromises)` and `MINIOS_SYS_UNVEIL(path,
permissions)`; C programs use `progs/bsdsec.h`. They work the same on every
architecture: the promises are neutral, only the table that maps system call
numbers to them differs. State belongs to the process (its thread group), not to
one thread. A null string leaves its half unchanged.

| Promise | Allows |
|---------|--------|
| `stdio` | open descriptors, memory, time, identity queries, signals to itself, threads, pipes |
| `rpath` `wpath` `cpath` | open and look at files; open for writing; create, delete, rename |
| `fattr` `chown` | change permissions; change owner |
| `inet` `unix` `dns` | network sockets; local sockets; name lookup |
| `proc` `exec` | fork, wait, signal others; run another program |
| `tty` | change terminal settings |
| `id` | change user or group |
| `prot_exec` | map or make memory executable |
| `video` `audio` | screen, windows, keyboard, pointer, clipboard; sound |
| `unveil` | call unveil |
| `error` | a refused call answers `ENOSYS` instead of ending the program |

- A call no promise covers ends the whole program with SIGABRT and one console
  line that names the promise it lacked. A system call missing from the table is
  refused, so a new one is unusable under pledge until somebody classifies it.
- A second pledge may only drop promises (`EPERM` otherwise); an unknown word is
  `EINVAL` and changes nothing.
- `execve`, and `MINIOS_SYS_SPAWN` for its child, replace the promises by
  `execpromises` and keep the unveiled paths. Without them the new program
  starts unpledged and sees every path, as on OpenBSD: a program that must not
  hand out more than it has does not promise `exec`. `spawn` needs `proc` and
  `exec`, and `wpath` and `cpath` when it redirects output to a file.
- A program under pledge or unveil cannot spawn a kernel object (`ET_REL`):
  such code calls the kernel directly, where no promise holds.
- `readlink` is part of `stdio`: without symbolic links it only tells a program
  its own name, which a static glibc asks before `main`.
- After the first `unveil` only unveiled paths exist. The longest unveiled prefix
  decides: outside all of them `ENOENT`, inside without the permission (`r` `w`
  `x` `c`) `EACCES`. A path's permissions can only shrink (`EPERM`).
  `unveil(NULL, NULL)` closes the list, and so does a pledge without `unveil`.
- Both survive `fork`. The kernel follows no symbolic links and names are
  compared after `..` is resolved, so a prefix cannot be walked out of.
- System settings, login, batches and window-server surfaces have no promise:
  a pledged program cannot use them.

Under pledge today: `tlsget`, `freedom` (`stdio inet dns`), `freedomui`
(`stdio inet dns video`) and `paint` (`stdio rpath wpath cpath video`). FreeDom's
full browser confines its page workers with seccomp-bpf, its upstream sandbox.

Pinned by `progs/src/bsdsec.c` (`mrun bin/bsdsec`, one line per check), the same
source on x86-64, arm64 and riscv64. `bin/bsdsec violate` breaks a promise in the
foreground: the shell reports exit code 134.

## Design principles

Taken from the BSD tradition:

- Least privilege: daemons split into a privileged monitor and a sandboxed
  worker.
- Secure by default: the restrictive path is the default path; opt in to
  more, never opt out of the sandbox.
- Simplicity: plain-text configuration (`/etc/rc.conf`, `fstab`), one tool
  per job, no binary service manager.
- Correctness before features: every loader input validated, every size
  overflow checked (already a contract in `CLAUDE.md`).
- Open documentation and reproducible builds: the source is the system.

## Dependency and language policy

- The kernel and base system stay in C, built by the project toolchain
  (miniGCC, `ld`, CVM). Existing runtimes (Lua, Lisp, MicroPython, CPython)
  are product features, not a reason to adopt another runtime.
- No language or runtime is adopted because an intelligence agency
  recommends it. Technical merit decides; "recommended by X" is never a
  reason. Recorded in ADR-0029.
- A new library is accepted only with a `PROVENANCE.json` entry, a
  compatible license, and a reason. The gate fails on an unclassified
  dependency.
- Vendored trees are classified at their root: `third_party/*` plus the
  vendored program roots listed in `PROVENANCE.json`.

## Roadmap

Phases execute in order. Each item follows the project methodology: spec
first, failing test, implementation, mutants, validation gate.

| Phase | Scope | Status |
|-------|-------|--------|
| F0 | This spec, ADR, provenance manifest and gate | done |
| F1 | Credentials (uid/gid/euid/egid/suid/sgid/fsuid/fsgid, groups) and VFS permission enforcement | partial: credentials, MiniFS ownership/permissions, chmod/chown, umask, exec-x, fd metadata and access landed (`users.md`); setuid exec bits, groups and login next |
| F2 | Native BSD security: pledge, unveil, Capsicum, chroot | partial: pledge and unveil landed; Capsicum and chroot next |
| F3 | Unix completeness: ring-3 signals, procfs/devfs, AF_UNIX, socketpair, SCM_RIGHTS, epoll, signalfd, timerfd, sessions, controlling tty | partial: ring-3 signal core (sigaction/sigprocmask/sigreturn, sigaltstack, handlers, blocking, SIGCHLD, default actions, FPU in the frame) and job control (SIGINT/SIGTSTP from the tty, SIGSTOP/SIGTSTP/SIGCONT, wait4 WUNTRACED/WCONTINUED, -EINTR on blocking calls; `ksignal.h`); AF_UNIX socket pairs, ptmx/devpts, read-only `/proc` text files, epoll (create1/ctl/wait/pwait, fd-identity watched, no nested epoll, poll-backed edges; `kernel.md`) and ppoll landed; devfs, sessions, signalfd/timerfd next |
| F4 | Persistence: swap wiring, writable data filesystem, fsck, mounts, automount | planned |
| F5 | Networking: UDP, server sockets, IPv6, TCP retransmission and windowing, TLS 1.3 | planned |
| F6 | Init as pid 1, rc.d services, getty/login, signed package manager, base userland | planned |
| F7 | Hardening: kernel W^X, SMEP/SMAP, KPTI, fuzzing, privilege separation, reproducible builds, SBOM | planned |
| F8 | Toolchain and SDK: native ABI manual, miniGCC growth, debugging, BSD userland ports | planned |

## Acceptance milestones

- M1 Unix base: multi-user login, real permission checks, init as pid 1.
- M2 BSD sandbox: pledge, unveil and Capsicum proven by BDD scenarios,
  with no LSM in the tree.
- M3 Small Linux: procfs, AF_UNIX, epoll, ring-3 signals, package manager.
- M4 Workstation: complete network stack, writable data filesystem, swap.
- M5 1.0: hardening, reproducible builds, SBOM, full validation gate.

## Non-goals

- A pluggable security-module framework.
- Binary-compatible Linux kernel internals: only the user-visible ABI is
  emulated.
- Any security policy that lives outside the process it constrains.

## No telemetry

MiniOS reports to nobody. No kernel path and no shipped program opens a
connection on its own: every network action is a command the user typed
(`freedom <url>`, `mip install`, `tlsget`). `tools/check_no_telemetry.py`
enforces it in `make lint`: the first-party runtime sources may not contain
a URL literal outside a short placeholder allowlist, nor telemetry
vocabulary. A new host is a reviewed change to `Config.allowed_hosts`, with
the reason recorded next to it.
