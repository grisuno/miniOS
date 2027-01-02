#ifndef MINIOS_ABI_H
#define MINIOS_ABI_H

/* minios_abi.h -- Single source of truth for the MiniOS user-kernel ABI.
 *
 * Both the kernel (kernel.c, vga_fb.h, kernel.h) and ring-3 programs (DOOM,
 * Quake 2, Nuklear, MicroPython, Lua) include this header so that memory
 * layout constants never drift apart.  When you change an address here, both
 * sides pick it up on the next build -- no manual cross-file synchronization
 * needed.
 *
 * RULE: every magic address that a ring-3 program hardcodes today MUST live
 * here instead.  Programs include this header; the kernel includes vga_fb.h
 * and kernel.h which derive their values from the same source.
 *
 * ABI versioning: MINIOS_ABI_VERSION is a monotonic integer bumped on every
 * backwards-incompatible change to layout constants or syscall numbers.
 * MINIOS_ABI_CHECKSUM is a compile-time hash of all layout constants.
 * Both are build-time drift instruments: the kernel proves its side with
 * _Static_asserts (kernel.c) and ring-3 programs include this same header,
 * so both sides pick up changes on rebuild. They are NOT load-time gates:
 * Linux-ABI binaries carry no MiniOS version note, so the loader cannot
 * reject on version without breaking Linux compatibility (a hard
 * requirement). Load-time ABI rejection is future work, tracked in
 * ARCHITECTURE_PLAN.md Phase 1.1.
 */

/* =========================================================================
 * ABI Version
 * =========================================================================
 * Bump MINIOS_ABI_VERSION on every backwards-incompatible change:
 *   - layout constant address or size change
 *   - syscall number addition, removal, or reordering
 *   - graphics back-buffer geometry change
 *   - kernel heap relocation
 *
 * MINIOS_ABI_CHECKSUM is computed at compile time from all layout constants.
 * It is verified at build time (kernel _Static_asserts), not at load time:
 * see the ABI Version note above for why the loader cannot gate on it.
 * ========================================================================= */
/* v13: lz4_decompress moved 217 -> 255 (217 is Linux getdents64; 248 was
 * already the pcm2 close number, so the two MiniOS numbers collided and
 * only the last table entry survived).
 * v14: MINIOS_SYS_LOGIN (256) hands a verified account identity to the
 * native shell.
 * v15: GFX_PRESENT buffer id 3, a caller-sized XRGB8888 surface at
 * MINIOS_GFX_XRGB_ADDR (large windows; the 800x360 buffers are unchanged).
 * v16: MINIOS_SYS_SETTING (340), the system settings call.
 * v17: MINIOS_SYS_PLEDGE (341) and MINIOS_SYS_UNVEIL (342).
 * v18: mouse (219 -> 335), sb16_open (221 -> 336), sb16_stream_submit
 * (232 -> 337), sb16_stream_volume (233 -> 338) and pcm2_write (247 ->
 * 339) leave the Linux numbers for restart_syscall, fadvise64, epoll_wait,
 * epoll_ctl and waitid. */
#define MINIOS_ABI_VERSION 18

/* Compile-time checksum: XOR-fold of all layout constants.
 * Recomputed by the kernel at load time for verification. */
#define MINIOS_ABI_CHECKSUM ( \
    MINIOS_USER_LOAD_BASE      ^ \
    MINIOS_USER_LOAD_END       ^ \
    MINIOS_USER_STACK_SIZE     ^ \
    MINIOS_USER_STACK_TOP      ^ \
    MINIOS_USER_STACK_BASE     ^ \
    MINIOS_USER_BRK_END        ^ \
    MINIOS_DOOM_BACKBUF_ADDR   ^ \
    MINIOS_DOOM_W              ^ \
    MINIOS_DOOM_H              ^ \
    MINIOS_FB_ADDR             ^ \
    MINIOS_NK_BACKBUF_ADDR     ^ \
    MINIOS_NK_W                ^ \
    MINIOS_NK_H                ^ \
    MINIOS_NK_RGB_ADDR         ^ \
    MINIOS_GFX_XRGB_ADDR       ^ \
    MINIOS_GFX_XRGB_MAX_BYTES  ^ \
    MINIOS_HEAP_BASE           ^ \
    MINIOS_HEAP_SIZE           ^ \
    MINIOS_DEV_MMIO_VBASE     ^ \
    MINIOS_PCI_MMIO_SIZE       ^ \
    MINIOS_FB_WIDTH_MAX        ^ \
    MINIOS_FB_HEIGHT_MAX       ^ \
    MINIOS_SYS_FUTEX_WAIT      ^ \
    MINIOS_SYS_FUTEX_WAKE      ^ \
    MINIOS_SYS_LZ4_COMPRESS    ^ \
    MINIOS_SYS_LZ4_DECOMPRESS  ^ \
    MINIOS_SYS_SUBMIT_BATCH    ^ \
    MINIOS_SYS_GETC_RAW      ^ \
    MINIOS_SYS_GFX_PRESENT     ^ \
    MINIOS_SYS_SECCOMP         ^ \
    MINIOS_SYS_NICE            ^ \
    MINIOS_SYS_FLOCK           ^ \
    MINIOS_SYS_FSYNC           ^ \
    MINIOS_SYS_FDATASYNC       ^ \
    MINIOS_SYS_SET_ROBUST_LIST ^ \
    MINIOS_SYS_STATX           ^ \
    MINIOS_SYS_RLIMIT            ^ \
    MINIOS_SYS_PCM2_OPEN         ^ \
    MINIOS_SYS_PCM2_WRITE        ^ \
    MINIOS_SYS_PCM2_CLOSE        ^ \
    MINIOS_SYS_CLIP_SET          ^ \
    MINIOS_SYS_CLIP_GET          ^ \
    MINIOS_SYS_MINFO               ^ \
    MINIOS_SYS_LOGIN               ^ \
    MINIOS_SYS_SETTING             ^ \
    MINIOS_SYS_PLEDGE              ^ \
    MINIOS_SYS_UNVEIL              ^ \
    MINIOS_SYS_RENAME              ^ \
    MINIOS_SYS_MOUSE               ^ \
    MINIOS_SYS_SB16_OPEN           ^ \
    MINIOS_SYS_SB16_STREAM_SUBMIT  ^ \
    MINIOS_SYS_SB16_STREAM_VOLUME  \
)

/* =========================================================================
 * Process entry contract
 *
 * The loader enters an ELF image at e_entry with rsp pointing at the SysV
 * initial stack: [argc][argv0..argvN][NULL][envp NULL][auxv...], 16-byte
 * aligned (the Linux x86-64 convention, so a static glibc _start works
 * unchanged).  A freestanding C entry function is NOT that _start: it
 * expects the post-call convention (rsp % 16 == 8) and argc/argv in
 * rdi/rsi.  MINIOS_ENTRY bridges the two in the one naked trampoline:
 * read argc/argv off the stack, realign, call the C entry, and park in a
 * hlt loop if it ever returns.  Link with -Wl,-e,_start, never -e,<fn>:
 * the default entry is .text start, which the function reordering of a
 * rebuild can silently change.
 * ========================================================================= */
#define MINIOS_ENTRY(fn) \
    __attribute__((naked)) void _start(void) { \
        __asm__ volatile( \
            "lea 8(%rsp), %rsi\n" \
            "mov (%rsp), %rdi\n" \
            "and $-16, %rsp\n" \
            "call " #fn "\n" \
            "1: hlt\n" \
            "jmp 1b\n"); \
    }

/* =========================================================================
 * User window geometry
 * =========================================================================
 * The user window is the virtual address range mapped for ring-3 programs:
 *   [USER_LOAD_BASE, USER_LOAD_END)
 *
 * Programs load at USER_LOAD_BASE (ET_EXEC base 0, ET_DYN base =
 * USER_LOAD_BASE).  The brk grows upward from the end of loaded segments.
 * The mmap region grows downward from USER_BRK_END toward the brk.
 * The stack grows downward from USER_STACK_TOP.
 *
 * Layout (low to high):
 *   USER_LOAD_BASE          program text/data start
 *   ...brk grows up...      heap (brk syscall)
 *   ...mmap grows down...   anonymous mmap allocations
 *   USER_BRK_END            hard ceiling for both brk and mmap
 *   DOOM_BACKBUF_ADDR       DOOM/Q2G 320x200 back-buffer (kernel-mapped)
 *   FB_ADDR                 linear framebuffer (kernel-mapped, VBE)
 *   NK_BACKBUF_ADDR         Nuklear 800x360 indexed back-buffer (kernel-mapped)
 *   NK_RGB_ADDR             Nuklear 800x360 RGB back-buffer (kernel-mapped,
 *                           3 bytes per pixel, same geometry as NK_BACKBUF)
 *   USER_STACK_BASE         stack region base (1 MB below top)
 *   USER_STACK_TOP          stack top (= USER_LOAD_END)
 *   HEAP_BASE               kernel heap (supervisor only, not in window)
 * ========================================================================= */
#define MINIOS_USER_LOAD_BASE   0x00400000UL
#define MINIOS_USER_LOAD_END    0x0C000000UL
#define MINIOS_USER_STACK_SIZE  (1024UL * 1024)
#define MINIOS_USER_STACK_TOP   MINIOS_USER_LOAD_END
#define MINIOS_USER_STACK_BASE  (MINIOS_USER_STACK_TOP - MINIOS_USER_STACK_SIZE)
#define MINIOS_USER_BRK_END     MINIOS_USER_STACK_BASE

/* =========================================================================
 * Graphics back-buffers (kernel-mapped into user window)
 * =========================================================================
 * The kernel allocates these from the kernel heap and maps them into the user
 * window via the 4 KB page tables at boot (mm_setup_protections).  A ring-3
 * program writes to these addresses and calls the corresponding SYS_*_FRAME
 * syscall; the kernel composites the buffer onto the desktop.
 *
 * All three sit in the reserved tail above DOOM_BACKBUF_ADDR (the brk cap),
 * so a growing heap or mmap region can never reach them.  NK_BACKBUF sits
 * HIGHER than the framebuffer's maximum span: at 1024x768x24/32 the
 * framebuffer needs up to 3 MB, so a back-buffer at 0x0B400000 would overlap
 * its tail and steal its bottom rows (the mapped back-buffer overwrote the
 * framebuffer's second page-table slot, rendering the dock/taskbar black).
 * ========================================================================= */
#define MINIOS_DOOM_BACKBUF_ADDR  0x0B000000UL
#define MINIOS_DOOM_W             320
#define MINIOS_DOOM_H             200
#define MINIOS_FB_ADDR            0x0B200000UL
#define MINIOS_NK_BACKBUF_ADDR    0x0B600000UL
#define MINIOS_NK_W               800
#define MINIOS_NK_H               360
/* =========================================================================
 * Shared-library region (T8 ld.so, functions only)
 * =========================================================================
 * Boot-global home for ET_DYN shared libraries. The kernel assigns each
 * library a base inside this region on first use (bump allocator, page
 * aligned, fail closed when full); every process maps the same virtual
 * address, and file-backed text pages are shared through the pcache
 * (one phys page, N mappings), so the second loader only bumps the
 * registry refcount and reuses the frames. brk and the mmap cursor are
 * capped at LDSO_BASE, the munmap path refuses the region, and the end
 * abuts DOOM_BACKBUF_ADDR (the graphics tail), so heap, mmap, stack
 * and framebuffers can never reach it. No fixed cross-repo addresses:
 * only the region bounds live here, per-boot bases stay in the kernel.
 * ========================================================================= */
#define MINIOS_LDSO_BASE            0x09000000UL
#define MINIOS_LDSO_SIZE            (32UL * 1024 * 1024)
#define MINIOS_LDSO_END             (MINIOS_LDSO_BASE + MINIOS_LDSO_SIZE)

/* RGB companion of NK_BACKBUF_ADDR: 800x360 x 3 bytes (R,G,B order), written
 * by ring-3 Nuklear apps that want full color depth and presented with
 * GFX_PRESENT + MINIOS_GFX_BUF_NK_RGB. Sits clear of the framebuffer's worst
 * span (FB + 3 MB = 0x0B500000), the indexed NK buffer (ends 0x0B646800)
 * and the 1 MB stack (base 0x0BF00000): 0x0B700000 + 864000 ends 0x0B7D2E00.
 * Same geometry as NK_W/NK_H, so no new dimension constants. */
#define MINIOS_NK_RGB_ADDR        0x0B700000UL
#define MINIOS_NK_RGB_BYTES       (800UL * 360UL * 3UL)

/* Caller-sized true-color surface: 0x00RRGGBB 32-bit pixels, rows packed at
 * width * 4 bytes, presented with GFX_PRESENT + MINIOS_GFX_BUF_XRGB and an
 * explicit width and height, so an app can be as large as the display. It
 * takes the free tail between the RGB buffer (ends 0x0B7D2E00) and the 2 MB
 * page-table slot that holds the user stack (0x0BE00000): three whole slots,
 * 6 MB, enough for 1600x900. The kernel backs only one screenful of it and
 * reports the real capacity through the present query. */
#define MINIOS_GFX_XRGB_ADDR      0x0B800000UL
#define MINIOS_GFX_XRGB_MAX_BYTES (6UL * 1024 * 1024)
#define MINIOS_GFX_XRGB_BPP       4UL

/* =========================================================================
 * Kernel heap (supervisor only)
 * ========================================================================= */
#define MINIOS_HEAP_BASE  0x0C000000UL
/* v12: 448 MB (was 192). Every user page and page table lives on this
 * heap, so it bounds all user memory; two FreeDom processes (browser and
 * tab worker, an 18 MB image each, plus TLS and fonts) outgrew 192 MB. The
 * kernel clamps it to the installed RAM at boot (CMOS), and the KASLR
 * window starts at its end (bootdefs.h). */
#define MINIOS_HEAP_SIZE  (448UL * 1024 * 1024)

/* =========================================================================
 * PCI MMIO relocation window
 * =========================================================================
 * Physical window the xHCI driver relocates BAR0 into, and the single
 * address at which a device register window is mapped. It is the identity
 * physical address: stage 2 already identity maps the first gigabyte, so
 * mapping needs no new page directory, only a 2 MB leaf split into 4 KB
 * page-table entries with PCD|PWT set (uncached, what Linux's ioremap
 * produces). A write-back mapping would let a register read be answered
 * from cache and a stale event-ring status read looks exactly like a
 * keyboard that never types.
 *
 * It sits in the gap above the heap and below the 1 GB identity limit:
 * the heap ends at 0x18000000 and nothing else claims the region up to
 * 0x40000000, so a driver cannot collide with the user window, the
 * graphics slots or the kernel image under KASLR. The window is sized for
 * the largest xHCI register block in the field (HCSPARAMS1 DB size capped
 * by the hardware) plus room for the MMIO region, and a device whose
 * probed BAR0 is larger than this is refused rather than truncated.
 *
 * Supervisor-only and outside [USER_LOAD_BASE, USER_LOAD_END): a ring-3
 * program can never see or forge a device address. */
#define MINIOS_PCI_MMIO_SIZE  0x00040000UL

/* Virtual address the kernel maps a PCI MMIO BAR to. It is a kernel-chosen
 * address with no relation to the BAR's physical one, which is the whole
 * point: a BAR lives in the host bridge's PCI hole above all of RAM, and the
 * region above the heap is guest RAM rather than a hole, so a BAR relocated
 * there reads back the heap. The window sits in PDPT slot 4, above the 1 GB
 * identity map and outside the user window, so nothing else can reach it.
 *
 * Supervisor-only: the KPTI clone copies this page directory into every
 * ring-3 process, and without the supervisor bits a user program could read
 * or write a device register through it. */
#define MINIOS_DEV_MMIO_VBASE  0x0000000100000000UL

/* =========================================================================
 * Framebuffer geometry (queried via SYS_FB_INFO)
 * ========================================================================= */
#define MINIOS_FB_WIDTH_MAX  256
#define MINIOS_FB_HEIGHT_MAX 128

/* =========================================================================
 * Canonical syscall table
 * =========================================================================
 * Single source of truth for all kernel syscall numbers.  CVM, Lua, and
 * MicroPython MUST reference these constants instead of defining their own.
 *
 * Layout:
 *   0-199   Linux ABI compatible syscalls (read, write, brk, mmap, ...)
 *   200-299 MiniOS custom syscalls (networking, audio, graphics, ...)
 *   300+    Reserved for future use
 *
 * RULE: never reorder or remove existing numbers.  Append new syscalls
 * at the end of their section.  Gaps are reserved and must not be reused.
 * ========================================================================= */

/* Added to every native number on arm64 and riscv64, where Linux uses 200-291 for its own
 * calls (progs/minios_call.h). */
#define MINIOS_PORT_CALL_BASE   0x10000

/* --- Linux ABI compatible syscalls (0-199) --- */
#define MINIOS_SYS_READ          0
#define MINIOS_SYS_WRITE         1
#define MINIOS_SYS_OPEN          2
#define MINIOS_SYS_CLOSE         3
#define MINIOS_SYS_FSTAT         5
#define MINIOS_SYS_POLL          7
#define MINIOS_SYS_LSEEK         8
#define MINIOS_SYS_MMAP          9
#define MINIOS_SYS_MPROTECT     10
#define MINIOS_SYS_MUNMAP       11
#define MINIOS_SYS_BRK          12
#define MINIOS_SYS_RT_SIGACTION 13
#define MINIOS_SYS_RT_SIGPROCMASK 14
#define MINIOS_SYS_IOCTL        16
#define MINIOS_SYS_WRITEV       20
#define MINIOS_SYS_ACCESS       21
#define MINIOS_SYS_SCHED_YIELD  24
#define MINIOS_SYS_GETPID       39
#define MINIOS_SYS_SOCKET       41
#define MINIOS_SYS_CONNECT      42
#define MINIOS_SYS_SENDTO       44
#define MINIOS_SYS_RECVFROM     45
#define MINIOS_SYS_SHUTDOWN     48
#define MINIOS_SYS_FORK         57
#define MINIOS_SYS_VFORK        58
#define MINIOS_SYS_EXECVE       59
#define MINIOS_SYS_EXIT         60
#define MINIOS_SYS_WAIT4        61
#define MINIOS_SYS_KILL         62
#define MINIOS_SYS_UNAME        63
#define MINIOS_SYS_UNLINK       87
#define MINIOS_SYS_RENAME       82
#define MINIOS_SYS_READLINK     89
#define MINIOS_SYS_GETTID      186
/* Phase 0.6 (ADR-0014): flock was 74, but Linux x86-64 74 is fsync
 * (73 is flock). A host-built static ELF trapping fsync got flock
 * semantics. 73/74/75 now match the Linux table exactly. */
#define MINIOS_SYS_FLOCK        73
#define MINIOS_SYS_FSYNC        74
#define MINIOS_SYS_FDATASYNC    75
#define MINIOS_SYS_GETCWD       79
#define MINIOS_SYS_GETTIMEOFDAY 96
#define MINIOS_SYS_ARCH_PRCTL  158
#define MINIOS_SYS_OPENAT      257
#define MINIOS_SYS_NEWFSTATAT  262
/* Phase 0.6 (ADR-0014): statx was 267, but Linux x86-64 267 is
 * readlinkat; statx is 332. The header now claims the true number. */
#define MINIOS_SYS_STATX       332
/* Phase 0.6 (ADR-0014): this was SET_MEMPOLICY 273, but Linux x86-64
 * 273 is set_robust_list (set_mempolicy is 238). The label now names
 * the number the kernel actually stubs. */
#define MINIOS_SYS_SET_ROBUST_LIST 273
/* 301 was a fossil alias of set_robust_list; the true number is 273.
 * The kernel still answers 0 there for old binaries (see syscalls.c),
 * but new code must use 273. */
#define MINIOS_SYS_PRLIMIT64   302
#define MINIOS_SYS_GETRANDOM   318
#define MINIOS_SYS_RSEQ        334
#define MINIOS_SYS_EXIT_GROUP  231
#define MINIOS_SYS_SET_TID_ADDRESS 218
#define MINIOS_SYS_CLOCK_GETTIME 228
#define MINIOS_SYS_TGKILL      234

/* --- MiniOS custom syscalls (200-299) --- */
#define MINIOS_SYS_DNS          200
/* 201/202/203: retired kernel-TLS numbers (the engine left ring 0).
 * 202 serves Linux futex(2) (glibc NPTL/malloc/resolver need __NR_futex;
 * -ENOSYS there aborts the process) and 201 serves Linux time(2) (static
 * glibc has no vDSO; OpenSSL validates certificate dates with it); 203
 * stays -ENOSYS. Values are frozen so the ABI checksum never moves. */
#define MINIOS_SYS_TLS_HANDSHAKE 201
#define MINIOS_SYS_TLS_SEND     202
#define MINIOS_SYS_TLS_RECV     203
/* v12: relocated from 204, which belongs to Linux sched_getaffinity
 * (glibc's get_nprocs read the millisecond clock as a CPU mask). */
#define MINIOS_SYS_TIME        254
#define MINIOS_SYS_KBD         205
#define MINIOS_SYS_PALETTE     206
#define MINIOS_SYS_KBD_RAW     207
#define MINIOS_SYS_VGA_MODE    208
#define MINIOS_SYS_PCSPK_INIT  209
#define MINIOS_SYS_PCSPK_TONE  210
#define MINIOS_SYS_DOOM_FRAME  211
#define MINIOS_SYS_RTC         212
#define MINIOS_SYS_FB_INFO     213
#define MINIOS_SYS_PCSPK_VOL   214
#define MINIOS_SYS_SPAWN       215
#define MINIOS_SYS_LZ4_COMPRESS   216
/* v13: lz4_decompress moved from 217 to 255. 217 is Linux getdents64,
 * which the kernel now serves (directory enumeration for readdir(3) and
 * CPython's os.scandir; see docs/spec/python.md). 255 is a free x86-64
 * number inside the MiniOS window and outside the pcm2 range (246-248). */
#define MINIOS_SYS_LZ4_DECOMPRESS 255
#define MINIOS_SYS_MOUSE       335
#define MINIOS_SYS_NK_FRAME    220
#define MINIOS_SYS_SB16_OPEN   336
#define MINIOS_SYS_SB16_SUBMIT 222
#define MINIOS_SYS_GFX_SET_TITLE 223
#define MINIOS_SYS_SB16_PUMP   224
/* v12: relocated from 229/230, which belong to Linux clock_getres and
 * clock_nanosleep (static glibc's sleep, usleep and nanosleep). */
#define MINIOS_SYS_SB16_STREAM_OPEN   252
#define MINIOS_SYS_SB16_STREAM_CLOSE  253
#define MINIOS_SYS_SB16_STREAM_SUBMIT 337
#define MINIOS_SYS_SB16_STREAM_VOLUME 338
#define MINIOS_SYS_THREAD_SPAWN  225
#define MINIOS_SYS_FUTEX_WAIT    226
#define MINIOS_SYS_FUTEX_WAKE    227
#define MINIOS_SYS_SUBMIT_BATCH  235
#define MINIOS_SYS_GETC_RAW      236
#define MINIOS_SYS_GFX_PRESENT   237
#define MINIOS_SYS_SECCOMP       238
#define MINIOS_SYS_NICE          239
#define MINIOS_SYS_RLIMIT        240
#define MINIOS_SYS_DIR_LIST      241
#define MINIOS_SYS_GFX_ZOOM      242
/* Wayland-mini reservations (ADR-0024): ATTACH/COMMIT/INPUT for the
 * ring-3 wlcomp compositor. Reserved only: the kernel answers -ENOSYS
 * until Phase 2 wires them, so they stay OUT of the checksum and the
 * ABI version does not move yet. */
#define MINIOS_SYS_WL_ATTACH     243
#define MINIOS_SYS_WL_COMMIT     244
#define MINIOS_SYS_WL_INPUT      245
/* Low-latency PCM path (pcm2, 8-bit mono 22050 Hz over SB16 single-cycle
 * DMA): OPEN takes flags (bit 0 NONBLOCK), WRITE returns bytes taken
 * (blocking unless NONBLOCK), CLOSE releases. Numbers 246-248 are
 * free in Linux x86-64 (no table entry), so no DEVIATION is needed.
 * The pcm2 range is exclusive: 255 carries lz4_decompress (v13). */
#define MINIOS_SYS_PCM2_OPEN     246
#define MINIOS_SYS_PCM2_WRITE   339
#define MINIOS_SYS_PCM2_CLOSE    248
/* Shared text clipboard (terminal copy, vedit paste): SET copies len
 * bytes in (refused past 4096, never truncated), GET copies out up to
 * the caller's cap (refused when empty or undersize). Linux x86-64
 * owns 249 (request_key) and 250 (keyctl); no ring-3 program MiniOS
 * runs calls either (no keyutils in the static set), so the MiniOS
 * window reuses them the same way 200+ reuses other Linux numbers.
 * Bumping the ABI version with the addition, per contract. */
#define MINIOS_SYS_CLIP_SET      249
#define MINIOS_SYS_CLIP_GET      250
/* Machine info (mtop, 251): multiplexed kernel-statistics read with a
 * selector in a1 and up to two out-words in a2/a3 (longs, KB unless
 * noted), so every call fits the three-argument inline-syscall form
 * miniGCC supports. 0 = heap used/free KB, 1 = ramdisk used/cap KB,
 * 2 = MiniFS free/total blocks (0/0 when unmounted), 3 = cpu total/idle
 * 100 Hz ticks (busy percent is (dt-didle)*100/dt between two reads of
 * the same call), 4 = cpu count/uptime seconds, 5 = clear the caller's
 * terminal view, 6 = sleep a2 milliseconds (0..60000, clamped; parks
 * the caller on a wait queue woken by the 100 Hz tick, -EIO when the
 * waker is missing so it fails closed instead of hanging). Unknown
 * selectors are -EINVAL, short/out-of-window pointers -EFAULT.
 * DEVIATION: Linux x86-64 owns 251 (ioprio_set). No ring-3 program
 * MiniOS runs traps ioprio (no ionice port, glibc never calls it
 * implicitly), and a trapped call fails closed on selector validation,
 * the same class as the CLIP reuse of 249/250. Listed in
 * tools/check_abi_numbers.py DEVIATIONS. */
#define MINIOS_SYS_MINFO         251

/* System settings (v16, 340: Linux never assigned 337-423 on x86-64).
 * ROW(row, buf, cap) reads one setting as tab-separated text: section,
 * key, label, kind (0 on/off, 1 word of a|b|c, 2 integer, 3 file name in
 * the spec directory), spec, min, max, step, value. SET(key, value)
 * validates, applies and saves. */
#define MINIOS_SYS_SETTING       340

/* The native sandbox (v17; docs/spec/philosophy.md, "pledge and unveil"):
 * PLEDGE(promises, execpromises) and UNVEIL(path, permissions), all strings,
 * null for "unchanged"; UNVEIL(0, 0) closes the list of paths. */
#define MINIOS_SYS_PLEDGE        341
#define MINIOS_SYS_UNVEIL        342
#define MINIOS_SETTING_ROW       0
#define MINIOS_SETTING_SET       1
/* Login session (docs/spec/users.md): args uid, gid, groups pointer,
 * group count. Root-only (-EPERM otherwise); posts the identity the
 * native shell adopts when it regains control, until `exit`. One
 * pending request or active session at a time (-EBUSY); a bad groups
 * range is -EFAULT and more than MINIOS group slots -EINVAL. 256 is
 * unassigned in Linux x86-64, so no DEVIATION is needed. */
#define MINIOS_SYS_LOGIN         256
#define MINIOS_PCM2_NONBLOCK     1
/* pcm2 geometry: 8-bit mono at MINIOS_PCM2_RATE, DMA fragments of
 * MINIOS_PCM2_FRAG bytes (~11.6 ms). A writer produces whole
 * fragments; the kernel refills finished ones from its ring. */
#define MINIOS_PCM2_RATE         22050
#define MINIOS_PCM2_FRAG         256

#define MINIOS_SYS_CLONE             300

/* Generic framebuffer/window present ABI (boyscout fix for app-specific
 * syscalls). DOOM_FRAME/NK_FRAME remain as compat numbers that route
 * through the same compositor; new code uses GFX_PRESENT with a buffer id:
 *   0 = 320x200 paletted game buffer (DOOM/Q2G path)
 *   1 = 800x360 indexed Nuklear buffer (NK path, 256-color compat)
 *   2 = 800x360 RGB Nuklear buffer (NK_RGB_ADDR, full color depth)
 * GFX_SET_TITLE is already generic (renamed from Q2G_SET_TITLE). */
#define MINIOS_GFX_BUF_GAME 0
#define MINIOS_GFX_BUF_NK   1
#define MINIOS_GFX_BUF_NK_RGB 2
/* Buffer 3 (v15): GFX_PRESENT(3, out, width, height, capacity). width and
 * height size the XRGB surface at MINIOS_GFX_XRGB_ADDR; both 0 is a query
 * that composites nothing. out is a user int[MINIOS_GFX_VIEW_WORDS] or 0:
 * content origin x, y, then the content area the window manager gives the
 * window (tiled cell or fullscreen display), which the app should adopt as
 * its size to stay 1:1, or 0, 0 while floating, where the app chooses.
 * capacity is a user int receiving the bytes the kernel backs, or 0. A
 * caller zeroes it first: a kernel that predates the buffer never writes
 * it. A size past the capacity is -EINVAL and paints nothing. */
#define MINIOS_GFX_BUF_XRGB   3
#define MINIOS_GFX_VIEW_WORDS 4
#define MINIOS_GFX_VIEW_X     0
#define MINIOS_GFX_VIEW_Y     1
#define MINIOS_GFX_VIEW_W     2
#define MINIOS_GFX_VIEW_H     3
#define MINIOS_SYS_FRAMEBUFFER_COMMIT MINIOS_SYS_DOOM_FRAME
#define MINIOS_SYS_WINDOW_PRESENT     MINIOS_SYS_NK_FRAME
#define MINIOS_SYS_WINDOW_TITLE       MINIOS_SYS_GFX_SET_TITLE

/* GFX_ZOOM (242) argument values. 0/1 are the original native/2x game
 * zoom; 2 asks the WM for true fullscreen (the app scales to the whole
 * display with its aspect kept, no chrome, keyboard focus taken) and 3
 * returns to the windowed view it came from. Kernels that predate the
 * fullscreen values answer -EINVAL, so a caller simply stays windowed. */
#define MINIOS_GFX_ZOOM_NATIVE     0
#define MINIOS_GFX_ZOOM_2X         1
#define MINIOS_GFX_ZOOM_FULLSCREEN 2
#define MINIOS_GFX_ZOOM_WINDOWED   3

/* --- Compatibility aliases for runtime bindings --- */
#define SYS_TIME_MS    MINIOS_SYS_TIME
#define SYS_PALETTE    MINIOS_SYS_PALETTE
#define SYS_PCSPK_INIT MINIOS_SYS_PCSPK_INIT
#define SYS_PCSPK_TONE MINIOS_SYS_PCSPK_TONE
#define SYS_RTC        MINIOS_SYS_RTC
#define SYS_FB_INFO    MINIOS_SYS_FB_INFO
#define SYS_PCSPK_VOL  MINIOS_SYS_PCSPK_VOL
#define SYS_SPAWN      MINIOS_SYS_SPAWN
#define SYS_TIME       MINIOS_SYS_TIME
#define SYS_WRITE      MINIOS_SYS_WRITE

/* --- Error codes --- */
/* Reserved for the load-time ABI gate (ARCHITECTURE_PLAN.md Phase 1.1):
 * no code path returns it yet, because Linux-ABI binaries carry no
 * MiniOS version note and rejecting them would break the Linux
 * compatibility requirement. */
#define MINIOS_EABI_MISMATCH (-100)

/* =========================================================================
 * Process note (ELF PT_NOTE)
 * =========================================================================
 * A foreground run normally executes in the shell's pid-0 exec frame, which
 * is not a process: fork, execve and anything built on them fail there. A
 * program that needs process semantics (threads plus fork/exec, like the
 * FreeDom browser) carries one ELF note with name MINIOS_NOTE_NAME, type
 * MINIOS_NOTE_PROCESS and a 4-byte descriptor; the shell then runs it as an
 * isolated process and waits for it in the foreground. Kernels that do not
 * know the note ignore it, so it needs no ABI bump.
 * ========================================================================= */
#define MINIOS_NOTE_NAME          "MiniOS"
#define MINIOS_NOTE_PROCESS       1U
#define MINIOS_NOTE_SIGN          2U

#endif
