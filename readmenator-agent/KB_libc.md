# Subsystem: libc

## arch/common/libc/assert.h
- Doc: Docstring: Freestanding stand-in for vendored code: asserts compile away.
- Layer: utility
- Language: h
- Symbols:
  - `PORT_LIBC_ASSERT_H` (macro, line 3) `#define PORT_LIBC_ASSERT_H`
  - `assert` (macro, line 5) `#define assert(x)`
- Imported by: `progs/doomgeneric/sha1.c`, `tests/test_driver.c`

## arch/common/libc/errno.h
- Doc: Docstring: Error codes vendored code names.
- Layer: utility
- Language: h
- Symbols:
  - `PORT_LIBC_ERRNO_H` (macro, line 3) `#define PORT_LIBC_ERRNO_H`
  - `ENOMEM` (macro, line 4) `#define ENOMEM`
  - `EINVAL` (macro, line 5) `#define EINVAL`
- Imported by: `progs/bsdsec.h`, `progs/doomgeneric/m_config.c`, `progs/doomgeneric/m_misc.c`, `progs/freedomui/media_unavailable.c`, `progs/freedomui/platform_minios.c`, `progs/lisp/lisp.c`, `progs/port/portproc.c`, `progs/src/bsdsec.c`, `progs/src/lxabi.c`, `progs/src/lxnet.c`, `progs/src/lxpair.c`, `progs/src/lxproc.c`, `progs/src/lxpty.c`, `progs/src/lxsecc.c`, `progs/src/lxsel.c`, `progs/src/lxsys.c`, `progs/src/pip.c`

## arch/common/libc/stdio.h
- Doc: Docstring: Names vendored code declares but never calls.
- Layer: utility
- Language: h
- Symbols:
  - `FILE` (type_alias, line 5) `typedef struct port_file FILE;`
  - `PORT_LIBC_STDIO_H` (macro, line 3) `#define PORT_LIBC_STDIO_H`
- Imported by: `headers/leakcheck.h`, `headers/tls_port.h`, `progs/bx3dedit/bx3dedit.c`, `progs/bxplay/bxplay.c`, `progs/doomedit/doomedit.c`, `progs/doomgeneric/am_map.c`, `progs/doomgeneric/d_iwad.c`, `progs/doomgeneric/d_main.c`, `progs/doomgeneric/deh_str.h`, `progs/doomgeneric/doomdef.h`, `progs/doomgeneric/doomgeneric_minios.c`, `progs/doomgeneric/doomgeneric_sdl.c`, `progs/doomgeneric/doomgeneric_soso.c`, `progs/doomgeneric/doomgeneric_sosox.c`, `progs/doomgeneric/doomgeneric_win.c`, `progs/doomgeneric/doomgeneric_xlib.c`, `progs/doomgeneric/doomstat.c`, `progs/doomgeneric/f_finale.c`, `progs/doomgeneric/gusconf.c`, `progs/doomgeneric/i_cdmus.c`, `progs/doomgeneric/i_endoom.c`, `progs/doomgeneric/i_input.c`, `progs/doomgeneric/i_joystick.c`, `progs/doomgeneric/i_main.c`, `progs/doomgeneric/i_minios_sound.c`, `progs/doomgeneric/i_scale.c`, `progs/doomgeneric/i_sound.c`, `progs/doomgeneric/i_system.c`, `progs/doomgeneric/info.c`, `progs/doomgeneric/m_argv.c`, `progs/doomgeneric/m_config.c`, `progs/doomgeneric/m_controls.c`, `progs/doomgeneric/m_misc.c`, `progs/doomgeneric/m_misc.h`, `progs/doomgeneric/memio.c`, `progs/doomgeneric/net_defs.h`, `progs/doomgeneric/p_enemy.c`, `progs/doomgeneric/p_map.c`, `progs/doomgeneric/p_mobj.c`, `progs/doomgeneric/p_plats.c`, `progs/doomgeneric/p_saveg.c`, `progs/doomgeneric/p_saveg.h`, `progs/doomgeneric/p_switch.c`, `progs/doomgeneric/r_data.c`, `progs/doomgeneric/r_plane.c`, `progs/doomgeneric/r_segs.c`, `progs/doomgeneric/r_things.c`, `progs/doomgeneric/s_sound.c`, `progs/doomgeneric/sha1.c`, `progs/doomgeneric/st_lib.c`, `progs/doomgeneric/st_stuff.c`, `progs/doomgeneric/statdump.c`, `progs/doomgeneric/v_video.c`, `progs/doomgeneric/w_checksum.c`, `progs/doomgeneric/w_file.c`, `progs/doomgeneric/w_file.h`, `progs/doomgeneric/w_file_stdc.c`, `progs/doomgeneric/w_wad.c`, `progs/doomgeneric/w_wad.h`, `progs/doomgeneric/wi_stuff.c`, `progs/doomgeneric/z_zone.h`, `progs/file/file.c`, `progs/freedomui/freedomui_minios.c`, `progs/freedomui/platform_minios.c`, `progs/lisp/lisp.c`, `progs/lua/lua_main.c`, `progs/minicraft/minicraft.c`, `progs/minios_png.h`, `progs/nuklear/cvm_emit.c`, `progs/nuklear/node_editor.c`, `progs/nuklear/nuklear_minios.c`, `progs/nuklear/nuklear_theme.c`, `progs/paint/paint.c`, `progs/piano/piano.c`, `progs/pokemon/platform_minios.c`, `progs/port/portproc.c`, `progs/settings/settings.c`, `progs/src/apsse.c`, `progs/src/bsdsec.c`, `progs/src/cvmfmt.c`, `progs/src/fptest.c`, `progs/src/freedom.c`, `progs/src/freedom_wl.c`, `progs/src/lxabi.c`, `progs/src/lxnet.c`, `progs/src/lxpair.c`, `progs/src/lxproc.c`, `progs/src/lxpty.c`, `progs/src/lxsecc.c`, `progs/src/lxsel.c`, `progs/src/lxsys.c`, `progs/src/lxtls.c`, `progs/src/opl3.c`, `progs/src/pip.c`, `progs/src/sbtone.c`, `progs/src/thdemo.c`, `progs/tls_u/tls_u_main.c`, `progs/tls_u/tls_u_port.c`, `progs/topogpt3/topogpt3.c`, `progs/vedit/vedit.c`, `progs/wl/wlcomp.c`, `tests/stubs/kernel.h`, `tests/test_abi.c`, `tests/test_acpi.c`, `tests/test_arena.c`, `tests/test_batch.c`, `tests/test_blur.c`, `tests/test_chrome.c`, `tests/test_cred.c`, `tests/test_dhcp.c`, `tests/test_dock.c`, `tests/test_driver.c`, `tests/test_ext4.c`, `tests/test_fat32.c`, `tests/test_fault.c`, `tests/test_fdt.c`, `tests/test_file_assoc.c`, `tests/test_freedom_wl.c`, `tests/test_freedomui.c`, `tests/test_futex.c`, `tests/test_fx.c`, `tests/test_hal_io.c`, `tests/test_httpd.c`, `tests/test_jelly.c`, `tests/test_ktime.c`, `tests/test_ldso.c`, `tests/test_leakcheck.c`, `tests/test_minios_png.c`, `tests/test_modifiers.c`, `tests/test_notify.c`, `tests/test_paint.c`, `tests/test_panic.c`, `tests/test_pcache.c`, `tests/test_pci.c`, `tests/test_pcm.c`, `tests/test_percpu_rq.c`, `tests/test_perm.c`, `tests/test_pipe.c`, `tests/test_ps2_keymap.c`, `tests/test_randmix.c`, `tests/test_rcu.c`, `tests/test_rtc.c`, `tests/test_sanitize.c`, `tests/test_seccomp_bpf.c`, `tests/test_select_map.c`, `tests/test_settings.c`, `tests/test_sign.c`, `tests/test_signal.c`, `tests/test_startmenu.c`, `tests/test_sync.c`, `tests/test_theme.c`, `tests/test_tick.c`, `tests/test_tty.c`, `tests/test_usbblk.c`, `tests/test_usbhid.c`, `tests/test_utf8.c`, `tests/test_vedit_build.c`, `tests/test_vma.c`, `tests/test_vma_bench.c`, `tests/test_wl.c`, `tests/test_wm.c`, `tests/test_xhci.c`, `tls_test.c`, `tools/abi_stamp.c`

## arch/common/libc/stdlib.h
- Doc: Docstring: Allocator names vendored code redirects to the kernel heap.
- Layer: utility
- Language: h
- Symbols:
  - `malloc` (function, line 5) `void *malloc(size_t n);`
  - `calloc` (function, line 6) `void *calloc(size_t n, size_t size);`
  - `realloc` (function, line 7) `void *realloc(void *p, size_t n);`
  - `free` (function, line 8) `void free(void *p);`
  - `abort` (function, line 9) `void abort(void);`
  - `abs` (function, line 10) `int abs(int v);`
  - `PORT_LIBC_STDLIB_H` (macro, line 3) `#define PORT_LIBC_STDLIB_H`
- Imported by: `headers/leakcheck.h`, `headers/tls_port.h`, `progs/bx3dedit/bx3dedit.c`, `progs/bxplay/bxplay.c`, `progs/doomedit/doomedit.c`, `progs/doomgeneric/d_event.c`, `progs/doomgeneric/d_iwad.c`, `progs/doomgeneric/d_loop.c`, `progs/doomgeneric/d_main.c`, `progs/doomgeneric/d_net.c`, `progs/doomgeneric/doomgeneric.h`, `progs/doomgeneric/doomgeneric_minios.c`, `progs/doomgeneric/g_game.c`, `progs/doomgeneric/gusconf.c`, `progs/doomgeneric/i_input.c`, `progs/doomgeneric/i_joystick.c`, `progs/doomgeneric/i_minios_sound.c`, `progs/doomgeneric/i_scale.c`, `progs/doomgeneric/i_sound.c`, `progs/doomgeneric/i_system.c`, `progs/doomgeneric/i_video.c`, `progs/doomgeneric/info.c`, `progs/doomgeneric/m_argv.c`, `progs/doomgeneric/m_config.c`, `progs/doomgeneric/m_fixed.c`, `progs/doomgeneric/m_menu.c`, `progs/doomgeneric/m_misc.c`, `progs/doomgeneric/memio.c`, `progs/doomgeneric/p_enemy.c`, `progs/doomgeneric/p_map.c`, `progs/doomgeneric/p_maputl.c`, `progs/doomgeneric/p_saveg.c`, `progs/doomgeneric/p_spec.c`, `progs/doomgeneric/r_main.c`, `progs/doomgeneric/r_plane.c`, `progs/doomgeneric/r_segs.c`, `progs/doomgeneric/r_things.c`, `progs/doomgeneric/s_sound.c`, `progs/doomgeneric/sha1.c`, `progs/doomgeneric/sounds.c`, `progs/doomgeneric/statdump.c`, `progs/doomgeneric/w_checksum.c`, `progs/doomgeneric/w_wad.c`, `progs/file/file.c`, `progs/file/file_assoc.h`, `progs/freedomui/freedomui_minios.c`, `progs/freedomui/platform_minios.c`, `progs/lisp/lisp.c`, `progs/lua/lua_main.c`, `progs/minicraft/minicraft.c`, `progs/minios_png.h`, `progs/nuklear/cvm_emit.c`, `progs/nuklear/node_editor.c`, `progs/paint/paint.c`, `progs/piano/piano.c`, `progs/pokemon/platform_minios.c`, `progs/port/portproc.c`, `progs/quake2generic/q2generic_minios.c`, `progs/quake2generic/snddma_minios.c`, `progs/settings/settings.c`, `progs/src/bsdsec.c`, `progs/src/lxabi.c`, `progs/src/lxnet.c`, `progs/src/lxpty.c`, `progs/src/lxsecc.c`, `progs/src/lxsys.c`, `progs/src/pip.c`, `progs/tls_u/tls_u_main.c`, `progs/tls_u/tls_u_port.c`, `progs/topogpt3/topogpt3.c`, `progs/vedit/vedit.c`, `progs/wl/wl_pixbuf.h`, `progs/wl/wlcomp.c`, `tests/stubs/kernel.h`, `tests/test_dhcp.c`, `tests/test_ext4.c`, `tests/test_fat32.c`, `tests/test_fdt.c`, `tests/test_minios_png.c`, `tests/test_pcache.c`, `tests/test_pcm.c`, `tests/test_vma.c`, `tests/test_xhci.c`, `tls_test.c`

## arch/common/libc/string.h
- Doc: Docstring: Memory and string functions the kernel provides (kernel/string.c).
- Layer: utility
- Language: h
- Symbols:
  - `memcpy` (function, line 5) `void *memcpy(void *dst, const void *src, size_t n);`
  - `memmove` (function, line 6) `void *memmove(void *dst, const void *src, size_t n);`
  - `memset` (function, line 7) `void *memset(void *dst, int c, size_t n);`
  - `memcmp` (function, line 8) `int memcmp(const void *a, const void *b, size_t n);`
  - `strlen` (function, line 9) `size_t strlen(const char *s);`
  - `PORT_LIBC_STRING_H` (macro, line 3) `#define PORT_LIBC_STRING_H`
- Imported by: `headers/leakcheck.h`, `headers/tls_port.h`, `progs/bx3dedit/bx3dedit.c`, `progs/bxplay/bxplay.c`, `progs/doomedit/doomedit.c`, `progs/doomgeneric/d_iwad.c`, `progs/doomgeneric/d_loop.c`, `progs/doomgeneric/d_main.c`, `progs/doomgeneric/doomdef.h`, `progs/doomgeneric/doomgeneric_minios.c`, `progs/doomgeneric/doomgeneric_soso.c`, `progs/doomgeneric/doomgeneric_sosox.c`, `progs/doomgeneric/doomgeneric_xlib.c`, `progs/doomgeneric/f_wipe.c`, `progs/doomgeneric/g_game.c`, `progs/doomgeneric/gusconf.c`, `progs/doomgeneric/i_endoom.c`, `progs/doomgeneric/i_input.c`, `progs/doomgeneric/i_joystick.c`, `progs/doomgeneric/i_minios_sound.c`, `progs/doomgeneric/i_scale.c`, `progs/doomgeneric/i_system.c`, `progs/doomgeneric/m_argv.c`, `progs/doomgeneric/m_cheat.c`, `progs/doomgeneric/m_config.c`, `progs/doomgeneric/m_misc.c`, `progs/doomgeneric/memio.c`, `progs/doomgeneric/sha1.c`, `progs/doomgeneric/statdump.c`, `progs/doomgeneric/v_video.c`, `progs/doomgeneric/w_checksum.c`, `progs/doomgeneric/w_wad.c`, `progs/file/file.c`, `progs/file/file_assoc.h`, `progs/freedomui/freedomui_minios.c`, `progs/freedomui/media_unavailable.c`, `progs/freedomui/platform_minios.c`, `progs/freedomui/ps2_keymap.c`, `progs/lisp/lisp.c`, `progs/lua/lua_main.c`, `progs/minicraft/minicraft.c`, `progs/nuklear/cvm_emit.c`, `progs/nuklear/node_editor.c`, `progs/nuklear/nuklear_minios.c`, `progs/nuklear/nuklear_theme.c`, `progs/paint/paint.c`, `progs/piano/piano.c`, `progs/pokemon/platform_minios.c`, `progs/port/portproc.c`, `progs/quake2generic/q2generic_minios.c`, `progs/quake2generic/snddma_minios.c`, `progs/settings/settings.c`, `progs/src/apsse.c`, `progs/src/bsdsec.c`, `progs/src/cvmfmt.c`, `progs/src/freedom.c`, `progs/src/freedom_wl.c`, `progs/src/lxabi.c`, `progs/src/lxnet.c`, `progs/src/lxpair.c`, `progs/src/lxpty.c`, `progs/src/lxsecc.c`, `progs/src/lxsys.c`, `progs/src/lxtls.c`, `progs/src/opl3.c`, `progs/src/pip.c`, `progs/tls_u/tls_u_main.c`, `progs/tls_u/tls_u_port.c`, `progs/topogpt3/topogpt3.c`, `progs/vedit/vedit.c`, `progs/wl/wl_pixbuf.h`, `progs/wl/wlcomp.c`, `tests/stubs/kernel.h`, `tests/test_acpi.c`, `tests/test_arena.c`, `tests/test_blur.c`, `tests/test_dhcp.c`, `tests/test_driver.c`, `tests/test_ext4.c`, `tests/test_fat32.c`, `tests/test_fault.c`, `tests/test_fdt.c`, `tests/test_file_assoc.c`, `tests/test_freedomui.c`, `tests/test_httpd.c`, `tests/test_ldso.c`, `tests/test_leakcheck.c`, `tests/test_minios_png.c`, `tests/test_paint.c`, `tests/test_pcache.c`, `tests/test_pcm.c`, `tests/test_ps2_keymap.c`, `tests/test_sanitize.c`, `tests/test_seccomp_bpf.c`, `tests/test_select_map.c`, `tests/test_settings.c`, `tests/test_sign.c`, `tests/test_startmenu.c`, `tests/test_theme.c`, `tests/test_tty.c`, `tests/test_usbhid.c`, `tests/test_vedit_build.c`, `tests/test_wl.c`, `tests/test_xhci.c`, `tls_test.c`

## arch/common/libc/strings.h
- Doc: Docstring: Present because vendored code includes it.
- Layer: utility
- Language: h
- Symbols:
  - `PORT_LIBC_STRINGS_H` (macro, line 3) `#define PORT_LIBC_STRINGS_H`
- Imported by: `progs/doomgeneric/doomtype.h`

## arch/common/libc/time.h
- Doc: Docstring: Time type for archive headers.
- Layer: utility
- Language: h
- Symbols:
  - `time_t` (type_alias, line 4) `typedef long time_t;`
  - `PORT_LIBC_TIME_H` (macro, line 3) `#define PORT_LIBC_TIME_H`
- Imported by: `headers/tls_port.h`, `progs/doomgeneric/doomgeneric_xlib.c`, `progs/freedomui/freedomui_minios.c`, `progs/port/portproc.c`, `progs/src/lxabi.c`, `progs/src/lxsel.c`, `progs/src/lxsys.c`, `progs/tls_u/tls_u_port.c`, `tests/test_vma_bench.c`
