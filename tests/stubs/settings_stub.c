/** Docstring: tests/stubs/settings_stub.c -- Host-test stand-in for the
 * pointer helpers of kernel/settings.c. Provides the default behaviour
 * (no left-handed swap, no natural scroll, 100% pointer speed with the
 * kernel POINTER_BASE of 2) so tests/test_usbhid.c can link drivers/usbhid.c
 * without dragging in the filesystem-backed settings engine, which itself
 * depends on the whole kernel VFS on the host.
 */

int settings_pointer_buttons(int buttons) { return buttons; }

int settings_pointer_wheel(int ticks) { return ticks; }

int settings_pointer_scale(int axis, int delta) { return delta * 2; }
