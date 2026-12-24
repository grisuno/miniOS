# Index (page 2 of 2)
Previous: [INDEX.md](INDEX.md)

| File | Purpose | Subsystem | Symbols | Used by |
|------|---------|-----------|---------|---------|
| `progs/nuklear/nuklear_minios.c` | — MiniOS platform layer for Nuklear. | nuklear | 56 | 0 |
| `progs/nuklear/nuklear_minios.h` | — MiniOS platform layer for Nuklear. | nuklear | 32 | 9 |
| `progs/nuklear/nuklear_theme.c` | Docstring: shared Nuklear theme loader, linked by every NK app. | nuklear | 7 | 0 |
| `progs/nuklear/nuklear_theme.h` | Docstring: shared Nuklear theme contract for every MiniOS NK app. | nuklear | 13 | 9 |
| `progs/paint/paint.c` | Docstring: MiniOS paint program (Nuklear ring-3 app, MiniFS: paint/paint.elf). | misc | 53 | 0 |
| `progs/piano/piano.c` | — a Nuklear piano that plays FM sound through the SB16 driver. | misc | 65 | 0 |
| `progs/pokemon/fetch.sh` | clone the gb-recompiled tool into progs/pokemon/upstream. | pokemon | 0 | 0 |
| `progs/pokemon/minios_stubs/SDL.h` | stub for MiniOS cross-compilation | misc | 10 | 4 |
| `progs/pokemon/platform_minios.c` | push_332_palette: 3-3-2 RGB palette ramp, pushed ONCE at init (not per frame). * Pixel index =... | pokemon | 111 | 0 |
| `progs/quake2generic/q2generic_minios.c` | MiniOS platform layer for quake2generic. | quake2generic | 34 | 0 |
| `progs/quake2generic/snddma_minios.c` | Quake 2 DMA sound backend over the MiniOS pcm2 path. | quake2generic | 16 | 0 |
| `progs/settings/settings.c` | Docstring: MiniOS Settings (Nuklear ring-3 app, MiniFS: bin/settings). | misc | 36 | 0 |
| `progs/src/aes.c` | command path AES-256-CTR encryption tools: aes and unaes. | src | 54 | 0 |
| `progs/src/apsse.c` | SSE in glibc threads on every CPU (docs/spec/smp-sched.md, | src | 15 | 0 |
| `progs/src/aslr.c` | aslr -- userspace ASLR probe (self-exec chain). | src | 10 | 0 |
| `progs/src/audio.c` | - | src | 17 | 0 |
| `progs/src/burn.c` | burn -- SMP mixed-workload probe: brk plus mmap plus CPU burn with | src | 7 | 0 |
| `progs/src/cp.c` | - | src | 8 | 0 |
| `progs/src/cpl.c` | Ring-3 privilege probe. | src | 3 | 0 |
| `progs/src/cvmfmt.c` | CVM formatting probe. | src | 1 | 0 |
| `progs/src/execho.c` | execho -- fork(57) + execve(59) + wait4(61) probe. | src | 6 | 0 |
| `progs/src/execthr.c` | execthr -- execve kills sibling threads (Linux semantics). | src | 4 | 0 |
| `progs/src/fib.c` | - | src | 2 | 0 |
| `progs/src/forktest.c` | - | src | 14 | 0 |
| `progs/src/fptest.c` | FPU/SSE context-switch probe (Phase 0.1, ADR-0014). | src | 9 | 0 |
| `progs/src/freedom.c` | freedom - a headless text browser for MiniOS. | src | 61 | 0 |
| `progs/src/freedom_wl.c` | freedom_wl - Wayland to MiniOS intermediate layer for FreeDom. | src | 63 | 1 |
| `progs/src/ftest.c` | Exercises the kernel libc surface used by loaded .o programs: | src | 9 | 0 |
| `progs/src/getty.c` | gt_line_mode: Canonical terminal mode: the kernel line discipline owns echo, * erase, kill and... | src | 14 | 0 |
| `progs/src/grep.c` | command path fixed-string search: grep [-n] [-c] [-v] [-i] pat file... | src | 21 | 0 |
| `progs/src/head.c` | command path head: head [-n N] file... | src | 14 | 0 |
| `progs/src/hello.c` | MiniOS test program — compiled as relocatable .o, loaded by kernel ELF loader | src | 2 | 0 |
| `progs/src/hello.py` | - | src | 0 | 0 |
| `progs/src/http.c` | Minimal HTTP/1.0 GET through the Linux socket syscalls. | src | 13 | 0 |
| `progs/src/idtest.c` | - | src | 26 | 0 |
| `progs/src/json.c` | command path JSON tool: validate, pretty-print and query. | src | 41 | 0 |
| `progs/src/kmem.c` | Kernel-pointer rejection probe. | src | 3 | 0 |
| `progs/src/ldhello.c` | - | src | 1 | 0 |
| `progs/src/login.c` | lg_field: lg_syscall6(LG_SYS_nanosleep, 0, 0, 0, 0, 0, 0); } if (c == '\n') break; buf[n++] = c... | src | 49 | 0 |
| `progs/src/lxabi.c` | Linux process, thread and descriptor ABI probe (FreeDom | src | 61 | 0 |
| `progs/src/lxhello.c` | lmain: static void lx_write_int(long v) { char buf[24]; int i = (int)sizeof(buf); int neg = 0... | src | 7 | 0 |
| `progs/src/lxnet.c` | Linux socket ABI probe (FreeDom readiness step 6, | src | 16 | 0 |
| `progs/src/lxpair.c` | AF_UNIX socket pair probe (docs/spec/network.md, | src | 3 | 0 |
| `progs/src/lxproc.c` | foreground process-note probe (docs/spec/shell-fs.md, "Process | src | 9 | 0 |
| `progs/src/lxpty.c` | pseudo-terminal probe (docs/spec/users.md, "Pseudo-terminals"). | src | 3 | 0 |
| `progs/src/lxsecc.c` | Linux seccomp-bpf, prctl and /proc/self/exe probe (FreeDom | src | 30 | 0 |
| `progs/src/lxsel.c` | select(2)/pselect6(2) ABI probe (docs/spec/python.md). | src | 11 | 0 |
| `progs/src/lxtls.c` | libcurl/OpenSSL fetch probe (FreeDom readiness step 6, | src | 10 | 0 |
| `progs/src/lz4.c` | command path LZ4 (de)compression tools: lz4 and unlz4. | src | 26 | 0 |
| `progs/src/lzss.c` | command path LZSS (de)compression tools: lzss and unlzss. | src | 48 | 0 |
| `progs/src/mmreuse.c` | mmap/munmap reclaim stress test. | src | 5 | 0 |
| `progs/src/mprot.c` | mprotect probe. | src | 5 | 0 |
| `progs/src/mthreads.h` | Minimal pthread-like threads for MiniOS ELFs (roadmap | src | 20 | 3 |
| `progs/src/mtop.c` | ASCII real-time system monitor for MiniOS. | src | 39 | 0 |
| `progs/src/mvrn.c` | mvrn -- rename(82) syscall probe. | src | 5 | 0 |
| `progs/src/nx.c` | NX probe. | src | 3 | 0 |
| `progs/src/opl3.c` | opl3_set_instrument: } static long sys_open(long on) { long r; __asm__... | src | 18 | 1 |
| `progs/src/pcmap.c` | pcmap probe: file-backed MAP_PRIVATE mmap shares text. | src | 8 | 0 |
| `progs/src/pgrptest.c` | - | src | 16 | 0 |
| `progs/src/pip.c` | pip -- launcher for `python3 -m pip`, and pip3 as a copy of this image. | src | 7 | 0 |
| `progs/src/pollready.c` | lmain: int v = 0; int digits = 0; while (*s >= '0' && *s <= '9') { v = v * 10 + (*s - '0'); s++... | src | 6 | 0 |
| `progs/src/sbtone.c` | — headless SB16 diagnostic (ring-3, no GUI). | src | 8 | 0 |
| `progs/src/scfuzz.c` | scfuzz: deterministic syscall fuzzer (syzkaller spirit, BDD scale). | src | 19 | 0 |
| `progs/src/secprobe.c` | - | src | 11 | 0 |
| `progs/src/sh.c` | sh_line_mode: Canonical terminal mode: the kernel line discipline owns echo, * erase, kill and... | src | 19 | 0 |
| `progs/src/shell.py` | pybash: a Python shell layer on top of MiniOS's C shell. | src | 3 | 0 |
| `progs/src/sign.c` | in-OS Ed25519 code signer for MiniOS secure boot. | src | 83 | 0 |
| `progs/src/sigtest.c` | - | src | 27 | 0 |
| `progs/src/sort.c` | command path sort: sort [-r] [-u] [-n] [file...] | src | 17 | 0 |
| `progs/src/spin.c` | - | src | 19 | 0 |
| `progs/src/tail.c` | command path tail: tail [-n N] file... | src | 20 | 0 |
| `progs/src/tee.c` | command path tee: tee [-a] file... | src | 10 | 0 |
| `progs/src/test.c` | - | src | 2 | 0 |
| `progs/src/test.lua` | - | src | 20 | 0 |
| `progs/src/test.py` | in-OS test suite for MiniOS, driven by MicroPython. | src | 20 | 0 |
| `progs/src/test_all.sh` | comprehensive non-interactive test suite for MiniOS. | src | 0 | 0 |
| `progs/src/test_py.py` | in-OS Python checks for src/test_all.sh (docs/spec/python.md). | src | 5 | 0 |
| `progs/src/thdemo.c` | Producer-consumer over mthreads (roadmap Phase 1, M1). | src | 10 | 0 |
| `progs/src/uniq.c` | command path uniq: uniq [-c] [-d] [file] | src | 13 | 0 |
| `progs/src/w1.c` | - | src | 2 | 0 |
| `progs/src/wc.c` | command path line, word and byte counter: wc [-l] [-w] [-c] file... | src | 15 | 0 |
| `progs/tls_u/tls_u_main.c` | tlsget - minimal HTTPS GET over the ring-3 TLS stack. | tls_u | 5 | 0 |
| `progs/tls_u/tls_u_port.c` | ring-3 transport for the shared TLS stack (TLS_RING3). | tls_u | 14 | 0 |
| `progs/topogpt3/topogpt3.c` | FILE: topogpt3 -p "prompt" [-n N] [-t T]   Headless mode topogpt3 -i... | misc | 128 | 0 |
| `progs/utf8.h` | Docstring: UTF-8 decoding with a Latin-1 fallback, shared by the kernel | progs | 11 | 5 |
| `progs/vedit/vedit.c` | vedit IDE build and run contract. | misc | 245 | 0 |
| `progs/wl/wl_client.h` | Thin mailbox client for Wayland-mini (ADR-0026). | wl | 5 | 2 |
| `progs/wl/wl_mbox.h` | Mailbox file transport for Wayland-mini (ADR-0026). | wl | 26 | 4 |
| `progs/wl/wl_mini.h` | Wayland-mini subset contract (header-only, ADR-0024). | wl | 112 | 4 |
| `progs/wl/wl_pixbuf.h` | Docstring: heap pixel store for the Wayland-mini server. | wl | 18 | 2 |
| `progs/wl/wlcomp.c` | wlcomp - Wayland-mini ring-3 compositor (ADR-0024, ADR-0026). | wl | 47 | 0 |
| `qga.c` | MiniOS QEMU guest agent (QGA). | root | 27 | 0 |
| `smp.c` | SMP application-processor bring-up. | root | 53 | 0 |
| `tests/host_aes.sh` | host-side verification for the AES-256-CTR command tools. | tests | 3 | 0 |
| `tests/host_codecs.sh` | reusable host-side verification for the in-OS codec tools. | tests | 5 | 0 |
| `tests/stubs/kernel.h` | Docstring: Host-test stand-in for headers/kernel.h (tests/stubs first on | misc | 15 | 0 |
| `tests/test_abi.c` | Docstring: tests/test_abi.c -- Host test for the ABI manifest gate. | tests | 2 | 0 |
| `tests/test_acpi.c` | host suite for the pure ACPI parser in kernel/acpi.c | tests | 34 | 0 |
| `tests/test_arena.c` | Docstring: host test for the bump arena (make test-arena). | tests | 2 | 0 |
| `tests/test_batch.c` | Docstring: Host test for kernel/batch.c (make test-batch). | tests | 3 | 0 |
| `tests/test_blur.c` | Docstring: Host test for headers/wm_blur.h (make test-blur). | tests | 4 | 0 |
| `tests/test_chrome.c` | Docstring: Host test for headers/wm_chrome.h (make test-chrome). | tests | 2 | 0 |
| `tests/test_cred.c` | Docstring: Host test for kernel/cred.c (make test-cred). | tests | 13 | 0 |
| `tests/test_dhcp.c` | Docstring: test_dhcp.c -- host proof of the DHCP message code against good, damaged and hostile... | tests | 10 | 0 |
| `tests/test_dock.c` | Docstring: Host test for headers/wm_dock.h (make test-dock). | tests | 2 | 0 |
| `tests/test_doom_pwad.py` | host contract suite for tools/doom_pwad.py. | tests | 44 | 0 |
| `tests/test_driver.c` | Host test for the Strategy-pattern device registry. | tests | 5 | 0 |
| `tests/test_ext4.c` | Docstring: Host test for the ext4 loopback driver (make test-ext4). | tests | 31 | 0 |
| `tests/test_fat32.c` | Docstring: Host test for the FAT32 loopback driver (make test-fat). | tests | 29 | 0 |
| `tests/test_fault.c` | fault-injection suite (boyscout gap #10). | tests | 11 | 0 |
| `tests/test_fdt.c` | Docstring: Host test for drivers/fdt.c (make test-fdt). | tests | 14 | 0 |
| `tests/test_file_assoc.c` | Docstring: host test for the file browser assoc contract (make test-file). | tests | 10 | 0 |
| `tests/test_freedom_wl.c` | test_freedom_wl - host suite for the Wayland to MiniOS mapping. | tests | 3 | 0 |
| `tests/test_freedomui.c` | test_freedomui - host suite for the real FreeDom MiniOS backend. | tests | 2 | 0 |
| `tests/test_futex.c` | Docstring: Host test for kernel/futex.c (make test-futex). | tests | 7 | 0 |
| `tests/test_fx.c` | Docstring: Host test for headers/vga_fx.h (make test-fx). | tests | 2 | 0 |
| `tests/test_hal_io.c` | Docstring: Host test for arch/x86/hal_io.h (make test-hal). | tests | 3 | 0 |
| `tests/test_httpd.c` | Docstring: Host test for headers/httpd.h (make test-httpd). | tests | 2 | 0 |
| `tests/test_jelly.c` | Docstring: Host test for headers/wm_jelly.h (make test-jelly). | tests | 3 | 0 |
| `tests/test_ktime.c` | host test for the pure conversion math in ktime.h | tests | 2 | 0 |
| `tests/test_ldso.c` | Docstring: host test for the ld.so pure parser (make test-ldso). | tests | 12 | 0 |
| `tests/test_leakcheck.c` | Docstring: host test for the leak tracker (make test-leakcheck). | tests | 4 | 0 |
| `tests/test_minifs_tools.py` | Host suite for the MiniFS image tools (docs/spec/shell-fs.md).  tools/mkfs.minifs.py builds the... | tests | 12 | 0 |
| `tests/test_minios_png.c` | Docstring: host test for the shared ring-3 PNG helpers (make test-png). | tests | 10 | 0 |
| `tests/test_mip.py` | host test for the frozen MicroPython installer (make test-mip). | tests | 44 | 0 |
| `tests/test_modifiers.c` | Docstring: Designated initializers, so adding a member cannot silently | tests | 2 | 0 |
| `tests/test_notify.c` | - | tests | 3 | 0 |
| `tests/test_paint.c` | Docstring: host test for the paint canvas/PNG contract (make test-paint). | tests | 21 | 0 |
| `tests/test_panic.c` | Docstring: Host test for headers/panic.h (make test-panic). | tests | 5 | 0 |
| `tests/test_pcache.c` | Docstring: host test for the page cache store (make test-pcache). | tests | 5 | 0 |
| `tests/test_pci.c` | Docstring: Host test for headers/drivers/pci.h (make test-pci). | tests | 7 | 0 |
| `tests/test_pcm.c` | Host-side unit test for the PCM ring buffer (headers/pcm_ring.h). | tests | 9 | 0 |
| `tests/test_percpu_rq.c` | Docstring: Host test for kernel/percpu_rq.c (make test-percpu-rq). | tests | 2 | 0 |
| `tests/test_perm.c` | Docstring: Host test for kernel/perm.c (make test-perm). | tests | 11 | 0 |
| `tests/test_pipe.c` | Docstring: Host test for headers/pipe.h (make test-pipe). | tests | 2 | 0 |
| `tests/test_ps2_keymap.c` | test_ps2_keymap - host suite for the PS/2 set 1 to keysym translator. | tests | 15 | 0 |
| `tests/test_randmix.c` | host test for the getrandom mixer in randmix.h | tests | 3 | 0 |
| `tests/test_rcu.c` | Docstring: Host test for kernel/rcu.c (make test-rcu). | tests | 4 | 0 |
| `tests/test_rtc.c` | host test for the pure date math in drivers/rtc.c | tests | 2 | 0 |
| `tests/test_sanitize.c` | Docstring: Host test for sanitize.h (make test-sanitize). | tests | 9 | 0 |
| `tests/test_seccomp_bpf.c` | Docstring: Host test for kernel/seccomp_bpf.c (make test-seccomp-bpf). | tests | 17 | 0 |
| `tests/test_select_map.c` | Docstring: Host test for headers/select_map.h (make test-select-map). | tests | 9 | 0 |
| `tests/test_settings.c` | Docstring: test_settings.c -- host proof of the settings rules. | tests | 2 | 0 |
| `tests/test_sign.c` | Docstring: Host test for kernel/ed25519.c plus headers/sign.h. | tests | 4 | 0 |
| `tests/test_signal.c` | Docstring: Host test for the signal ABI and pure helpers | tests | 2 | 0 |
| `tests/test_startmenu.c` | Docstring: test_startmenu.c -- host proof of the start menu's decisions and of the interface... | tests | 7 | 0 |
| `tests/test_sync.c` | Host-side unit test for the blocking sync primitives (kernel/sync.c). | tests | 6 | 0 |
| `tests/test_theme.c` | Docstring: host test for the shared Nuklear theme contract. | tests | 8 | 0 |
| `tests/test_tick.c` | Docstring: Host test for kernel/tick.c (make test-tick). | tests | 6 | 0 |
| `tests/test_tty.c` | - | tests | 6 | 0 |
| `tests/test_usbblk.c` | Docstring: Host test for the USB mass-storage driver (make test-usbblk). | tests | 4 | 0 |
| `tests/test_usbhid.c` | Docstring: Host test for the USB HID driver (make test-usbhid). | tests | 5 | 0 |
| `tests/test_utf8.c` | Docstring: Host test for headers/utf8.h (make test-utf8). | tests | 3 | 0 |
| `tests/test_vedit_build.c` | Docstring: Host test for the vedit IDE build contract (make test-vedit). | tests | 16 | 0 |
| `tests/test_vma.c` | Host-side unit test for the VMA red-black tree (vma.c). | tests | 10 | 0 |
| `tests/test_vma_bench.c` | RB-tree vs sorted-list benchmark (boyscout gap #9). | tests | 6 | 0 |
| `tests/test_wl.c` | Host test for progs/wl/wl_mini.h (make test-wl). | tests | 2 | 0 |
| `tests/test_wm.c` | Docstring: Host test for wm_geom.h and wm_events.h (make test-wm). | tests | 4 | 0 |
| `tests/test_xhci.c` | Docstring: Host test for the xHCI controller driver (make test-xhci). | tests | 2 | 0 |
| `tls_test.c` | host-side tests for the kernel TLS stack. | root | 23 | 0 |
| `tools/abi_stamp.c` | Docstring: tools/abi_stamp.c -- Build-time ABI manifest generator. | tools | 1 | 0 |
| `tools/arm64_deps.sh` | Libraries for the arm64 programs that need more than the cross C library: the full FreeDom, the... | tools | 4 | 0 |
| `tools/boot_run.sh` | boot the MiniOS image in QEMU and drive the shell over the serial console with a list of... | tools | 1 | 0 |
| `tools/boot_wl.py` | boot the miniOS Wayland-mini desktop in one step. | tools | 15 | 0 |
| `tools/check_abi_numbers.py` | MiniOS syscall numbers vs Linux x86-64 truth. | tools | 5 | 0 |
| `tools/check_addons.py` | validate the MiniOS addon marketplace index. | tools | 2 | 0 |
| `tools/check_arch_coupling.py` | gate on x86 coupling outside the architecture layer. | tools | 4 | 0 |
| `tools/check_cohesion.py` | Architectural cohesion gate for MiniOS CI. | tools | 4 | 0 |
| `tools/check_complexity.py` | Kernel complexity gate for MiniOS CI. | tools | 3 | 0 |
| `tools/check_fork_stubs.py` | Fail-closed stub gate for unimplemented process syscalls.  vfork has no implementation in this... | tools | 4 | 0 |
| `tools/check_kb_sync.py` | Verify KNOWLEDGE_BASE.md is in sync with code. | tools | 2 | 0 |
| `tools/check_mutant_anchors.py` | Verify every mutate.sh mutant anchor matches its target file. | tools | 6 | 0 |
| `tools/check_no_telemetry.py` | No-telemetry gate for the first-party runtime sources. | tools | 4 | 0 |
| `tools/check_one_boot.py` | judge a transcript of `sh src/test_all.sh`. | tools | 4 | 0 |
| `tools/check_provenance.py` | Provenance gate for vendored dependencies. | tools | 6 | 0 |
| `tools/check_spin_discipline.py` | Check spinlock call-site discipline across kernel C sources. | tools | 4 | 0 |
| `tools/check_surprising.py` | Detect surprising architectural connections. | tools | 5 | 0 |
| `tools/check_syscall_sanitize.py` | Scoped audit gate for syscall user-pointer sanitization. | tools | 8 | 0 |
| `tools/clip_bridge.py` | Host to MiniOS clipboard bridge plan builder. | tools | 5 | 0 |
| `tools/doom_pwad.py` | grid map to vanilla Doom PWAD writer and checker. | tools | 25 | 1 |
| `tools/extract_shell.py` | tools/extract_shell.py -- Plan for Phase 6.1 shell extraction. | tools | 0 | 0 |
| `tools/filter_menu.py` | Keep only the dock and start-menu entries an image can run. | tools | 4 | 0 |
| `tools/gdb_repro.py` | — drive a graphics-program sequence under the GDB stub. | tools | 4 | 0 |
| `tools/gen_avatar.py` | Generate the desktop profile avatar as a C header. | tools | 19 | 0 |
| `tools/gen_desktop_pngs.py` | build MiniOS desktop art from user-supplied PNGs. | tools | 4 | 0 |
| `tools/gen_icons.py` | generate 32x32 RGBA PNG icon files for the MiniOS desktop. | tools | 3 | 0 |
| `tools/gen_minifs.py` | Generate minifs.c for MiniOS. | tools | 0 | 0 |
| `tools/gen_zip_fixtures.py` | generate the zip test fixtures shipped on the ramdisk. | tools | 2 | 0 |
| `tools/install.sh` | - | tools | 0 | 0 |
| `tools/kernel_feature_survey.py` | verify which C features the MiniOS kernel needs. | tools | 8 | 0 |
| `tools/lisp_scoped.sh` | Docstring: Scoped Lisp validation for the MiniOS interpreter contract. | tools | 5 | 0 |
| `tools/make_usb.sh` | Build the MiniOS bootable USB image and optionally write it to a device. | tools | 2 | 0 |
| `tools/mbr_table.py` | write the four primary entries of a disk image's MBR. | tools | 5 | 0 |
| `tools/minifs_dump.py` | Dump/inspect a MiniFS filesystem image. | tools | 12 | 0 |
| `tools/minifs_fsck.py` | Check MiniFS filesystem consistency. | tools | 19 | 0 |
| `tools/minifs_saves.py` | preserve the guest's saves/ dir across image rebuilds. | tools | 21 | 0 |
| `tools/minios_cli.py` | — drive MiniOS through the MCP bridge, not by hand. | tools | 6 | 0 |
| `tools/minios_gui.py` | — inject VGA-mode input and capture the framebuffer. | tools | 9 | 0 |
| `tools/minios_hyper.py` | host-side ring-minus-one debugger for MiniOS. | tools | 51 | 0 |
| `tools/mk_ui_font.py` | bake a TrueType face into the desktop's UI font file. | tools | 5 | 0 |
| `tools/mkcpyzip.py` | pack a CPython Lib tree into a zipimport stdlib. | tools | 2 | 0 |
| `tools/mkfs.minifs.py` | Create a MiniFS filesystem image for MiniOS. | tools | 25 | 0 |
| `tools/mkpak1.py` | Build baseq2/pak1.pak carrying the player model. | tools | 1 | 0 |
| `tools/mkramdisk.py` | Build a MiniOS ramdisk image from files in a directory tree. | tools | 3 | 0 |
| `tools/mkroots.sh` | regenerate tls_roots.h from the DER files in tls_roots_src/. | tools | 0 | 0 |
| `tools/mkvocab.py` | Build progs/topogpt3/vocab.bin from the GPT-2 encoder.json. | tools | 2 | 0 |
| `tools/mutate.sh` | Mutation testing for MiniOS. | tools | 5 | 0 |
| `tools/probe_compute_vga.py` | Docstring: VGA liveness probe during CPU-bound ring-3 compute. | tools | 6 | 0 |
| `tools/probe_minicraft.py` | numeric minicraft probe without any PNG. | tools | 6 | 0 |
| `tools/qga_client.py` | Minimal QEMU guest agent client for MiniOS. | tools | 4 | 0 |
| `tools/qga_test.sh` | Quick standalone smoke test for the QEMU guest agent: boots os.img once with the agent socket... | tools | 3 | 0 |
| `tools/repro_gui.py` | — reproduce the VGA/mouse state bug after ring-3 programs. | tools | 10 | 0 |
| `tools/sign_elf.py` | Sign MiniOS user binaries with Ed25519 (development key). . | tools | 23 | 0 |
| `tools/test_arm64.py` | boots arm64.img on QEMU virt and checks the port. | tools | 18 | 0 |
| `tools/test_bdd.sh` | BDD suite for MiniOS: boots the disk image in QEMU and drives the shell over the serial console... | tools | 19 | 0 |
| `tools/test_call_align.py` | verify stack alignment at call sites, both parities. | tools | 4 | 0 |
| `tools/test_codecs.sh` | exercise the lzss/lz4/aes command-pair tools inside the OS. | tools | 0 | 0 |
| `tools/test_gui_fashion.py` | GUI proof for the cursor/flicker/quit fixes. | tools | 18 | 0 |
| `tools/test_gui_freedom.py` | GUI proof that freedom-gui takes real input. | tools | 32 | 0 |
| `tools/test_gui_gfxview.py` | pixel + serial proof of the graphics view contract. | tools | 7 | 0 |
| `tools/test_gui_icon_cwd.py` | GUI proof that dock launches ignore shell cwd. | tools | 17 | 0 |
| `tools/test_gui_menu.py` | serial proof that the minicraft pause menu works. | tools | 1 | 0 |
| `tools/test_gui_pointer.py` | mouse buttons and wheel, and the options over them. | tools | 9 | 0 |
| `tools/test_gui_term.py` | the desktop stays live under a busy program. | tools | 3 | 0 |
| `tools/test_gui_wm.py` | GUI proof that graphics windows survive the WM. | tools | 17 | 6 |
| `tools/test_gui_zoom.py` | pixel proof that GFX_ZOOM doubles the game window. | tools | 1 | 0 |
| `tools/test_http_server.py` | - | tools | 3 | 0 |
| `tools/test_lisp.py` | Host test suite for the MiniOS Lisp interpreter. | tools | 16 | 0 |
| `tools/test_net_cards.py` | every network card MiniOS drives, on a real transfer. | tools | 17 | 0 |
| `tools/test_net_fixture.py` | host-side UDP and TCP echo fixture for lxnet. | tools | 5 | 0 |
| `tools/test_readme_shot.py` | verify the desktop and refresh the README image. | tools | 8 | 0 |
| `tools/test_sb16.sh` | — targeted BDD harness for the SB16 audio path. | tools | 1 | 0 |
| `tools/tls_test.py` | Host-side TLS test driver for the MiniOS kernel TLS client. | tools | 16 | 0 |
| `tools/update_sources.py` | Update the sibling source checkouts MiniOS builds against. | tools | 33 | 0 |
| `tools/wl_scoped.sh` | Docstring: Scoped Wayland-mini validation for the tiled ring-3 compositor. | tools | 4 | 0 |
| `tools/wm_layout_sync.py` | Docstring: Synchronize the WM layout manifest from source truth. | tools | 17 | 0 |
| `tools/wm_scoped.sh` | Docstring: Scoped WM validation for Alt-Tab and tile across all windows. | tools | 2 | 0 |
| `vma.c` | vma_node_in_tree: 1 when node n hangs in the tree rooted at root (live and free trees * share... | root | 18 | 0 |

