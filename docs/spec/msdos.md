# MS-DOS and Win16 compatibility

MiniOS runs MS-DOS MZ/COM programs through a portable 16-bit CPU
interpreter and a DOS/BIOS service layer, without an external emulator or a
guest DOS. The interpreter is an ordinary ring-3 program (`bin/dosrun.elf`);
the kernel stays in long mode and keeps its normal syscall and memory
isolation.

### Architecture

- `progs/msdos/cpu16.c` is a freestanding 16-bit x86-64 interpreter core:
  real-mode segmentation, 20-bit guest memory, flags, 8/16/32-bit operand
  forms, prefixes, string operations, software interrupts and I/O hooks.
- `progs/msdos/dos.c` owns the guest machine around the CPU: 1 MiB guest
  RAM, IVT, PSP, MZ loading and relocations, MCB-style memory allocation,
  DOS file handles, DOS/BIOS interrupt dispatch and the CMOS/RTC clock.
- `progs/msdos/platform_minios.c` is the ring-3 platform: MiniOS file
  syscalls with case-insensitive path resolution, keyboard (PS/2 set 1 with
  extended `E0` keys), mouse, RTC, VGA DAC ports, and the graphics present
  path.
- `progs/msdos/dosrun.c` is the command entry point. It accepts a DOS
  program path and arguments, maps the program into guest RAM and runs it.
- Guest software interrupts go through the guest IVT. A built-in vector is
  represented by a deterministic sentinel far pointer; INT and chained
  handlers both execute the sentinel's service and return through IRET.
  Guest-installed handlers run as interpreted code in the same deterministic
  machine.

### Guest memory and execution state

Guest RAM is one ring-3 anonymous mapping of 1 MiB. The address mask is
20 bits, matching real-mode wrap on an 8086 without A20. The layout is:

| Range | Use |
|-------|-----|
| `0000:0000` | interrupt vector table, 256 far pointers |
| `0040:0000` | BIOS data area (keyboard, video mode, tick counter) |
| `A000:0000` | VGA aperture / banked graphics window |
| `B800:0000` | text-mode video memory |
| `F000:0000` | built-in service sentinels, never backed by guest code |

MZ loading uses a PSP at segment `0x1000`, the load module at `0x1010`, the
MZ header's `CS:IP` and `SS:SP` relocated by the load segment, and every MZ
relocation entry (its 4-byte offset:segment table item) patched by the same
load segment at module offset `segment * 16 + offset`. The PSP carries the command
tail at `0x80`, the default FCBs and the parent/environment words. COM
programs load at `0x100` with the stack at the top of the 64 KiB segment.
All size arithmetic is overflow checked before touching guest memory.
LZEXE v0.91 packed MZ programs unpack in guest memory by executing their own
stub; no host unpacker is involved.

The DOS memory allocator uses conventional memory between the end of the
loaded image and `0x9FFF`, with DOS paragraph granularity. `INT 21h`
functions `48h` (allocate), `49h` (free), `4Ah` (resize) and `58h`
(allocation strategy) operate on it. The guest PSP and MCB chain remain
ordinary guest bytes so programs can inspect them.

### CPU scope

The core implements the 8086/80186/286 instruction set used by the DOS
installer and its Fastgraph runtime, including:

- 8/16/32-bit operands, segment overrides, `REP`/`REPE`/`REPNE`, `LOCK`
- ALU, shifts/rotates, multiply/divide, decimal adjust, flags and condition
  codes
- near/far calls and jumps, returns, interrupts, `IRET`, loops and `JCXZ`
- `PUSH`/`POP`, `PUSHF`/`POPF`, `LDS`/`LES`, `LEA`, `XLAT`, `CBW`/`CWD`
  and 32-bit `CWDE`/`CDQ`
- string moves, stores, loads, compares and scans
- `IN`/`OUT`, `CLI`/`STI` and halt handling through platform hooks
- guest I/O ports through a virtual VGA/PIC/PIT/CMOS device model

Unsupported opcodes fail closed with a documented exit diagnostic; they
never execute arbitrary host code. Instruction and interrupt budgets prevent
a guest from spinning without yielding.

### DOS and BIOS services

The service layer maps guest interrupts to MiniOS capabilities:

- **INT 21h**: console I/O, drive/current-directory queries, handle-based
  file open/read/write/seek/close/delete/create/rename, find first/next,
  memory allocation, interrupt vector get/set, handle-count/IOCTL basics and
  process terminate. Paths are translated from DOS drive letters and backslash
  separators to MiniOS paths inside the configured DOS root; `..` escapes are
  rejected before any host syscall. Find state is kept per DTA address so
  nested directory walks resume correctly, `CX` attribute masks filter
  directories, and the DTA result writes exactly the 43-byte DOS record with
  size and attribute fields, preserving the reserved search-state prefix.
  Directory enumeration returns regular files before subdirectories, matching
  the ordering expected by the InstallShield/Aftershock installer walkers.
- **INT 10h**: text/graphics mode state, cursor, scroll, character and pixel
  I/O, palette/DAC, VESA 4Fh information/mode queries, 8x8/8x16 font tables
  and VBE window banking, plus vendor probes (5Fh/6Fh/FAh/F1h) that fail
  closed so the caller takes its standard VGA fallback unless the matching
  emulation exists. Both VBE windows alias `A000:0000` because the installer
  uses the window function pointer without reading the window segment fields.
- **INT 16h**: keyboard translations and BIOS shift flags, including the
  multibyte key queue, extended scan-code prefix handling and modifier state.
  INT 21h `01h/07h/08h` clear the full `AX` on return; `AH=0Bh` keeps the
  pending key for the following read.
- **INT 33h**: the standard mouse reset, show/hide, position, range,
  mickey and interrupt-mask functions mapped to `MINIOS_SYS_MOUSE`.
- **INT 1Ah**: RTC tick counter and time-of-day through the MiniOS RTC.
- **INT 20h / 27h**: program termination or TSR stop; the interpreter stops
  at a clean boundary and reports the exit code.

### Video and presentation

The guest sees a VGA-compatible device: mode registers, DAC ports
(`3C7`/`3C8`/`3C9` read and write), sequencer map mask, graphics-controller
write mode/bit mask/read map select, CRTC offset, palette state, `A000` and
`B800` memory, bank selection, and a VESA mode table containing standard
modes including 640x480x8. `INT 10h AH=00h AL=13h` selects mode 13h with
shared `A000:0000`, and the installer's subsequent sequencer/GPIO/CRTC
programming switches the same aperture to planar mode X (four 80-byte planes,
320x240), which is scaled to the 640x480 output. Text mode 80x25 is rendered
from `B800:0000` with an 8x16 cell expansion, CP437 block/box glyphs and the
standard 16-color palette; cursor row/column live in the BDA (`0450h`/`0451h`)
and font height (`0485h`) is published at mode initialization. BIOS teletype
and DOS console output share this text screen, and `dos_vesa_flush` renders
both text and graphics before blocking on keyboard input. The display layer
owns an 8-bit indexed framebuffer in guest memory and converts it to a
caller-sized XRGB surface in the user window (`MINIOS_GFX_BUF_XRGB`, syscall
`GFX_PRESENT`). Palette updates follow the guest DAC. Dirtied frames are
presented on service boundaries and at the platform frame cadence; a guest
that never presents cannot spin the compositor.

### Filesystem and environment

A DOS drive map lives in guest configuration: `C:` is the writable MiniOS
DOS root (MiniFS/ramdisk paths), and one or more read-only drive letters
point at installer media directories. The default map is configured by
`dosrun` arguments/environment; paths are normalized to slash form with
case-insensitive matching for 8.3 names. File handles and directory search
state live in the guest DOS layer, never as raw MiniOS fds exposed to guest
code.

### Win16 phase

The 16-bit protected-mode Win16 loader is a later layer on the same CPU
core. It loads NE executables into guest paragraphs, applies NE relocations,
installs callbacks/task queues and exposes the KERNEL/USER/GDI API subset
needed by the installer (`SETUP.EXE`, InstallShield). Win16 API calls enter
through deterministic selector/call gates and map to the same DOS file,
graphics and input services where they overlap. The DOS interpreter and the
Win16 layer share guest memory, video, mouse and file abstractions so a DOS
installer and a Win16 installer see one coherent machine.

### Verification

- Host tests pin the CPU core (flags, addressing, string ops, interrupt
  return flags, I/O), MZ parsing, relocation, find/DTA semantics, nested
  searches, attribute filtering, `INT 21h AH=47h`, extended keys and VESA
  banking without booting QEMU. Run `make test-msdos-cpu` and
  `make test-msdos-dos`; `progs/bin/dosrun.elf` is the ring-3 entry point.
- One-boot scenarios run a deterministic test MZ/COM program in `dosrun`
  and assert its INT 21h console output and exit code.
- The installer acceptance scenario runs `INSTALL.EXE` from a prepared DOS
  media tree (`DOS_MEDIA=...`) in MiniOS, drives it with PS/2 keys
  (`c`, Enter, Enter, Enter), verifies every installed file under the
  writable DOS root, then runs the installed LZEXE-packed `ASDOS\INST.EXE`
  to its mode-X menu (which writes `as.cfg`). A Win16 scenario runs
  `SETUP.EXE` once the NE/API layer is present.
- A DOS game scenario runs a provided game binary with the same media and
  input hooks; it is skipped, never silently accepted, when the required
  external game files are absent.
