/** Docstring: Desktop system calls shared by the architectures
 * (kernel/syscalls_desktop.c). Arguments and results follow
 * progs/minios_abi.h; errors are negative Linux errno values. */
#ifndef SYSCALLS_DESKTOP_H
#define SYSCALLS_DESKTOP_H

long sys_minios_time(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_kbd(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_palette(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_kbd_raw(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_vga_mode(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_doom_frame(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_gfx_zoom(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_fb_info(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_minfo(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_mouse(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_nk_frame(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_gfx_title(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_gfx_present(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_dir_list(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_clip_set(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_clip_get(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_setting(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_dns(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_rtc(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_pcspk_vol(long a1, long a2, long a3, long a4, long a5, long a6);
long sys_minios_getc_raw(long a1, long a2, long a3, long a4, long a5, long a6);

/** Docstring: Linux select (pselect 0, timeval written back) and pselect6
 * (pselect 1); in kernel/select.c. */
long select_common(long nfds, long rp, long wp, long ep, long tp, int pselect);

#endif
