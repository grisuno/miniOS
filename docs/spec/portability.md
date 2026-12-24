# Portability (x86-64 today, RISC-V and BSD-style next)

Goal: MiniOS runs on a laptop, resembles BSD in structure and can host a second
architecture without a rewrite. Linux compatibility stays a hard requirement for
user programs (see `kernel.md`).

## Measured coupling
`tools/check_arch_coupling.py` counts, per source file outside `arch/`,
`headers/arch/`, `progs/`, `third_party/` and `tools/`, the lines that use inline
assembly, port I/O, MSR or control-register names. The committed baseline
(`tools/arch_coupling_baseline.json`) is a ratchet: `make lint` fails when a file
grows, and `--update` is run only after a file shrinks. `--report` prints the
table; the largest offenders are `kernel/sched.c`, `kernel/mm/paging.c`, `smp.c`
and `headers/kernel.h`.

## Rule
New code reaches hardware only through `headers/arch/<arch>/` (HAL) or
`arch/<arch>/`. A change that moves lines from a kernel file into the HAL lowers
its baseline in the same commit.

## AArch64 port (`arch/arm64`, `make arm64`, `make run-arm64`)
`arm64.img` is a kernel in the arm64 Linux Image format, cross-compiled by clang
and lld. It is the same kernel, not a second one: shell, desktop, start menu,
settings, MiniFS, FAT/ext4 readers, VFS and the TCP/IP stack are the files the
x86 build uses. What the port adds:

| File | Role |
|------|------|
| `start.S` | Image header, EL2 to EL1, vectors, MMU enable |
| `platform.c` | identity map (kernel text read-only, the rest no-execute), PL011, GICv2 and GICv3, generic timer, PL031, PSCI |
| `devices.c`, `net_mmio.c` | virtio disk, keyboard, pointer and network; `ramfb` display |
| `process.c` | the process services that do not exist yet, each failing with a reason |
| `absent.c` | PC devices, all "not present" |
| `drivers/fdt.c` | device tree reader; every base address comes from it |
| `drivers/virtio_mmio.c` | transport, register versions 1 and 2 |

Verified on QEMU `virt`: entry at EL1 and EL2, GICv2 and GICv3, Cortex-A72 and
Neoverse N1, 256 MB to 4 GB, both virtio versions, ping, DNS, settings that
survive a restart, power-off. `make test-fdt` runs the tree reader against
truncated and corrupted blobs under AddressSanitizer.

### Programs on arm64
`user.c` runs static AArch64 Linux executables at EL0, started from the shell
like any other command; `linux_sys.c` answers the asm-generic system
calls (files, directories, terminal, memory, time, TCP/UDP sockets). A Debian
arm64 `busybox-static` runs unmodified, including `wget`, `awk` and `ls`.

- Two windows of the address space belong to the program: image and heap at
  0x400000-0x8000000, mappings and stack at 300 GB. Pages are allocated on first
  touch and all returned at exit.
- A page is never writable and executable. Kernel memory has no EL0 permission.
  A bad access ends the program (139), an illegal instruction 132, Ctrl+C 130.
- `make arm64 ARM64_PROGRAMS=/path/to/busybox` adds executables to the image;
  `progs/arm64/a64test.c` is always there and checks the environment from inside.

### Several programs at once
`task.c` gives the programs turns on the one processor. `run x &`, `mrun`,
`jobs`, `wait` and `kill` work as on x86-64, and so does `MINIOS_SYS_SPAWN`, with
which the file manager and the editor start other programs.

- Slot 0 is the shell with its foreground program. Each other slot has its own
  translation table, kernel stack, descriptors, sockets and working directory.
- The kernel is not preempted. Turns change in `yield()`, reached from waiting
  code (`arch_wait`, sleeps, network waits) and from the tick when it interrupts a
  program. Kernel code must not call it half way through a change.
- Address spaces carry no hardware tag (ASID): a change of space drops the TLB.
- An ended program is unwound at its next turn, except while it waits for a
  child: then the child ends first, so no redirection is left open.
- A background program reads end of file from the terminal.

#### fork, exec and threads
`clone`, `execve`, `wait4`, `pipe2`, `socketpair`, `eventfd2` and `futex` have
Linux's meaning for what the C library asks: `fork`, `vfork`/`posix_spawn` and
`pthread_create`. Any other mix of `clone` flags answers `EINVAL`.

- A task is one slot of `procs[]`. Tasks of one program share a group: the slot
  of its first thread, which is the pid programs see (1 for the shell's slot).
- An address space and a descriptor table are counted objects. A thread shares
  both; `fork` copies both. The copy is made at once, page by page: there is no
  copy on write, so a program needs its size free again to fork. `vfork` lends
  the space and the parent waits until the child runs `execve` or ends.
- Sockets are numbered for the whole machine; each table notes which it holds
  and the last holder closes one.
- `execve` loads into a new space and changes over only when that worked. A
  program with more than one thread cannot call it (`EAGAIN`).
- A futex waiter does not get turns until it is woken, its time is up or its
  program ends. Waiters are found by space and address.
- `exit_group`, a fault in any thread and a fatal signal end every thread. The
  first thread's slot stays until the others are gone; then its parent collects
  it. Children of an ended program run on and are collected by nobody.
- A call that waits on a file holds it, so another thread may close it.
- Ctrl+C ends the foreground program and the processes it forked.
- One graphics window at a time. Another program that asks for it ends with a
  message, unless the window's owner started it and waits for it.

### Desktop programs on arm64
`kernel/syscalls_desktop.c` holds the display, input, clipboard, settings and
directory calls for both architectures. A program reaches them through
`progs/minios_call.h`, which adds `MINIOS_ARM64_CALL_BASE` to the number on
arm64: Linux gives 200-291 another meaning there. The drawing buffers keep their
ABI addresses, as program memory with no execute permission.

With the cross C library installed (Debian: `libc6-dev-arm64-cross` and
`libgcc-*-dev-arm64-cross`) `make arm64` also builds and ships `settings`,
`vedit`, `file`, `paint`, `minicraft`, `lisp`, `lua`, `micropython` and DOOM
(silent: there is no sound device; its WAD comes from the disk); with an arm64 `liblexbor_static.a`
(`ARM64_LEXBOR`, `ARM64_LEXBOR_CFLAGS`) it adds `freedomui`, the light FreeDom
over HTTP and HTTPS. `ARM64_SYSROOT` and `ARM64_GCC_DIR` move the paths. Without
them the image is built without those programs. `tools/filter_menu.py` leaves
only programs that exist in the dock and the start menu.

The full FreeDom (`freedom-gui`) needs cairo, curl, harfbuzz and others.
`tools/arm64_deps.sh` fetches pinned Debian packages, checks their SHA-256 and
builds the rest into `build/arm64-deps`, which `make arm64` then uses, also for
libgcc and lexbor. It is FreeDom's own Makefile with another compiler;
`progs/freedomui/wasm_call_arm64.S` is the WebAssembly call bridge it lacks.
Each page lives in a forked, re-executed process as on x86-64, confined by the
same filter: `kernel/proc_sec.c` judges every arm64 system call, with the arm64
call numbers and audit value. `RLIMIT_DATA`, `close_range` and
`madvise(MADV_DONTNEED)` do what Linux does; Landlock and namespaces are absent,
as on x86-64.

The device tree is copied into the kernel image at boot. The boot loader leaves
it in ordinary memory, which the heap hands out: the first program big enough
used to overwrite it, and devices looked up later were gone.

While a program runs in the shell's place nobody waits for a key, so
`arm64_desktop_turn` runs the desktop at the end of system calls, in waits and
on timer interrupts. Otherwise the clock, dock and task buttons freeze.

Nuklear memory is declared `NK_MINIOS_MEMORY`: an unaligned block draws an empty
window, and only x86-64 compilers align a large array by themselves.

Random numbers come from the processor (`RNDR`) or a virtio entropy device
(`-device virtio-rng-device`). Without either, `getrandom` fails and HTTPS is
refused: guessable keys would look secure and not be.

`make test-arm64` boots four machine variants and checks all of the above
(`QEMU_ARM64` names the emulator).

Limits today:
- No signal handlers, no Ctrl+Z, and no dynamic linking. A signal sent to a
  program ends it unless Linux ignores it by default.
- CPython and Quake 2 stay x86-64 only. x86-64 programs on the disk are refused
  with a message.
- One CPU. The kernel is linked for RAM at 0x40000000 (QEMU `virt`); a board
  with another map needs a relocatable image.
- No PCI, so no NVMe or USB on Arm.

Architecture selectors: `headers/arch/{cpu_ops,port_io,platform,hal_io}.h` pick
the port; neutral code includes those, never `arch/<arch>/` directly.

## Roadmap
1. Split `kernel/sched.c`, `kernel/exec.c`, `kernel/signal.c` and
   `kernel/mm/paging.c` into neutral logic and `arch/` primitives (context
   switch, trap frame, page-table format).
2. An arm64 backend in miniGCC, and CPython on arm64.
3. PCI over ECAM on arm64, which brings NVMe and xHCI with the drivers as they
   are (they use MMIO and `drivers/pci.h`).
4. A relocatable arm64 image and a UEFI entry, for boards other than `virt`.
5. RISC-V (boot, trap entry, Sv39, SBI timer) on the same selectors.
