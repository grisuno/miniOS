# Portability (x86-64, arm64 and RISC-V)

Goal: MiniOS runs on a laptop, resembles BSD in structure and hosts more than one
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

## Device-tree ports (`arch/common`, `arch/arm64`, `arch/riscv64`)
`arm64.img` and `riscv64.img` are kernels in the Linux Image format of their
processor, cross-compiled by clang and lld. They are the same kernel, not a
second one: shell, desktop, start menu, settings, MiniFS, FAT/ext4 readers, VFS
and the TCP/IP stack are the files the x86 build uses. Both ports share nearly
all of what they add; a port of its own is four files.

| File | Role |
|------|------|
| `arch/<port>/start.S` | image header, entry, trap vector, translation on, task switch |
| `arch/<port>/platform.c` | traps, serial line, timer, wall clock, firmware calls |
| `arch/<port>/kernel.ld`, `config.mk` | link address; compiler flags and library paths |
| `headers/arch/<port>/` | HAL plus `machine.h`: trap frame, page-table entries, TLB and cache upkeep |
| `arch/common/memory.c`, `clock.c`, `main.c` | boot memory map, time, boot sequence |
| `arch/common/user.c`, `task.c`, `clone.c`, `linux_sys.c` | address spaces and ELF loader, turns, fork/exec/threads, system calls |
| `arch/common/devices.c`, `net_mmio.c` | virtio disk, keyboard, pointer and network; `ramfb` display |
| `arch/common/process.c`, `absent.c` | process services that do not exist yet, each failing with a reason; PC devices, all "not present" |
| `arch/common/port.h`, `port.mk` | interface between the shared part and a port; build rules for both |
| `drivers/fdt.c` | device tree reader; every base address comes from it |
| `drivers/virtio_mmio.c` | transport, register versions 1 and 2 |

Shared code includes `headers/arch/machine.h`, which selects the port's own, and
names nothing after a processor (`port_*`, `PORT_*`).

### Build, run, test
```bash
make                                # os.img, the disk both ports use
make arm64 riscv64                  # arm64.img, riscv64.img
make run-arm64                      # or run-riscv64: QEMU virt with a display
make test-arm64 test-riscv64        # four machines each (tools/test_port.py)
python3 tools/test_port.py riscv64 --only "256 MB"
make test-fdt                       # tree reader against hostile blobs (host)
```
`QEMU_ARM64` and `QEMU_RISCV64` name the emulators; without one the suite prints
`SKIP` and exits 0, which is not a pass. `ARM64_SYSROOT`/`RISCV64_SYSROOT` and
`ARM64_GCC_DIR`/`RISCV64_GCC_DIR` locate the cross C library and libgcc (Debian:
`libc6-dev-<arch>-cross`, `libgcc-*-dev-<arch>-cross`); without them the image is
built with the self test only, and the suite skips the missing programs.
`ARM64_PROGRAMS` and `RISCV64_PROGRAMS` add static executables.

Verified on QEMU only, 152 checks passed on each port over its four machines:
- arm64: entry at EL1 and EL2, GICv2 and GICv3, Cortex-A72 and Neoverse N1,
  256 MB to 4 GB, both virtio versions.
- riscv64: 256 MB, 1 GB and 4 GB, both virtio versions, and four harts without
  the `sstc` and vector extensions.

No real board of either kind has been tried.

### RISC-V (`arch/riscv64`)
- **Entry** as the RISC-V Linux boot protocol says: supervisor mode, translation
  off, hart in `a0`, device tree in `a1`, 0x80200000 under OpenSBI. The firmware
  starts one hart and the others stay with it.
- **Memory**: Sv39, 4 KB pages, RAM at its own address. Static executables are
  linked at 0x10000, so the low program window starts there and the high one is
  at 200 GB. The first gigabyte, where QEMU keeps its clock, is mapped a second
  time at 128 GB because programs occupy its low addresses.
- **Firmware**: the timer and power-off go through SBI (`TIME`, `SRST`). The
  timer is the only interrupt; devices are polled on the tick and the PLIC is
  left alone.
- **Console and clock**: `ns16550a`, polled, and the Goldfish clock.
- **Registers**: `sscratch` is 0 while the kernel runs and its stack pointer
  while a program does, which tells a trap where it came from. `tp` is the
  per-CPU pointer in the kernel. The kernel is built without floating point,
  except for the PNG decoder.
- **Not there**: the full FreeDom (`freedom-gui`). Its own sandbox knows the
  x86-64 and AArch64 call numbers only, and there is no script that builds its
  libraries for RISC-V. `freedomui` is built when a riscv64 lexbor is given;
  that has not been tried. The kernel side is ready: seccomp filters see
  `AUDIT_ARCH_RISCV64`, and `pledge` and `unveil` work.

### Programs on the ports
`user.c` runs static Linux executables of the processor, unprivileged, started
from the shell like any other command; `linux_sys.c` answers the asm-generic system
calls (files, directories, terminal, memory, time, TCP/UDP sockets). A Debian
arm64 `busybox-static` runs unmodified, including `wget`, `awk` and `ls`.

- Two windows of the address space belong to the program: image and heap at
  0x400000-0x8000000, mappings and stack at 300 GB (arm64; RISC-V above). Pages are allocated on first
  touch and all returned at exit.
- A page is never writable and executable. Kernel memory has no program permission.
  A bad access ends the program (139), an illegal instruction 132, Ctrl+C 130.
- `make arm64 ARM64_PROGRAMS=/path/to/busybox` adds executables to the image;
  `progs/port/porttest.c` is always there and checks the environment from
  inside, and `progs/port/portproc.c` checks fork, exec and threads through the
  C library.
- `pledge`, `unveil` and seccomp filters judge every call as on x86-64
  (`philosophy.md`, `kernel.md`). The ABI v18 syscall set (positional file
  I/O, stat/statx/statfs, metadata updates, copy_file_range, recvmsg,
  accept4, ppoll, epoll, getrusage, sysinfo, waitid, pidfd, sigaltstack,
  chdir, restart_syscall) is wired on the asm-generic numbers; signals
  beyond ending a program remain a documented port limit.
- The port `waitid` matches x86-64 validation (`P_ALL/P_PID/P_PGID/
  P_PIDFD`, WEXITED/WSTOPPED/WCONTINUED/WNOHANG/WNOWAIT, error rules),
  honors `WNOWAIT` as a peek and fills `si_uid`; because the ports have
  no stopped state, WSTOPPED/WCONTINUED report no events. Port
  `getrusage` converts the scheduler's 100 Hz ticks for both self and
  children; `statx` clears the time bits when the backing store has no
  timestamps; `utimensat` on a ramdisk file returns `-EOPNOTSUPP` and a
  failing `minifs_set_times` returns `-EIO`; `copy_file_range` pins both
  descriptions and rejects overlapping same-file ranges with `-EINVAL`.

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

### Desktop programs on the ports
`kernel/syscalls_desktop.c` holds the display, input, clipboard, settings and
directory calls for every architecture. A program reaches them through
`progs/minios_call.h`, which adds `MINIOS_PORT_CALL_BASE` to the number on
the ports: Linux gives 200-291 another meaning there. The drawing buffers keep their
ABI addresses, as program memory with no execute permission.

With the cross C library installed a port also builds and ships `settings`,
`vedit`, `file`, `paint`, `minicraft`, `lisp`, `lua`, `micropython` and DOOM
(silent: there is no sound device; its WAD comes from the disk); with `liblexbor_static.a`
(`ARM64_LEXBOR`, `ARM64_LEXBOR_CFLAGS`) it adds `freedomui`, the light FreeDom
over HTTP and HTTPS. `tools/filter_menu.py` leaves
only programs that exist in the dock and the start menu.

On arm64 the full FreeDom (`freedom-gui`) can be built too. It needs cairo, curl, harfbuzz and others.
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
`port_desktop_turn` runs the desktop at the end of system calls, in waits and
on timer interrupts. Otherwise the clock, dock and task buttons freeze.

Nuklear memory is declared `NK_MINIOS_MEMORY`: an unaligned block draws an empty
window, and only x86-64 compilers align a large array by themselves.

Random numbers come from the processor (arm64 `RNDR`) or a virtio entropy device
(`-device virtio-rng-device`). Without either, `getrandom` fails and HTTPS is
refused: guessable keys would look secure and not be.

Limits today:
- No signal handlers, no Ctrl+Z, and no dynamic linking. A signal sent to a
  program ends it unless Linux ignores it by default.
- CPython and Quake 2 stay x86-64 only. x86-64 programs on the disk are refused
  with a message.
- One CPU. The kernels are linked for the RAM of QEMU `virt` (0x40000000 on
  arm64, 0x80000000 on RISC-V); a board with another map needs a relocatable
  image.
- No PCI, so no NVMe or USB.

Architecture selectors: `headers/arch/{cpu_ops,port_io,platform,hal_io}.h` pick
the port; neutral code includes those, never `arch/<arch>/` directly.

## Roadmap
1. Split `kernel/sched.c`, `kernel/exec.c`, `kernel/signal.c` and
   `kernel/mm/paging.c` into neutral logic and `arch/` primitives (context
   switch, trap frame, page-table format).
2. arm64 and RISC-V backends in miniGCC, and CPython on the ports.
3. PCI over ECAM on the ports, which brings NVMe and xHCI with the drivers as they
   are (they use MMIO and `drivers/pci.h`).
4. Relocatable images and a UEFI entry, for boards other than `virt`.
5. RISC-V on the same selectors: done. Next there: the full FreeDom, which needs
   its sandbox taught the RISC-V call numbers, and more than one hart.
