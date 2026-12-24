/** Docstring: settings.h - system settings, live and persistent.
 *
 * The running system is the only copy of a value: every row reads and
 * writes the subsystem that owns it, so the taskbar, the shell builtins and
 * the Settings application can never disagree. Whatever differs from the
 * saved file is written back by settings_poll. */
#ifndef SETTINGS_H
#define SETTINGS_H

/** Docstring: Saved file on MiniFS and its replacement while written. */
#define SETTINGS_PATH     "etc/settings.conf"
#define SETTINGS_PATH_TMP "etc/settings.new"

/** Docstring: Load the saved file and apply every valid line. Call once,
 * after the filesystem is mounted and before the desktop is drawn. */
void settings_init(void);
/** Docstring: Validate and apply one value. 0, -2 for an unknown key, -22
 * for a value the setting refuses. */
int settings_set(const char *key, const char *value);
/** Docstring: Current value of row id as text (SET_VALUE_MAX bytes). */
int settings_get(int id, char *value);
/** Docstring: Save when something changed since the last save. Process
 * context only: it writes to disk. now forces the check that is otherwise
 * made once per second. */
void settings_poll(int now);

/** Docstring: The taskbar clock as chosen: its text (SETTINGS_CLOCK_MAX
 * bytes, 0 without a clock) and the most characters it takes. */
#define SETTINGS_CLOCK_MAX 32
int settings_clock_text(char *out);
int settings_clock_chars(void);
/** Docstring: Every mouse driver passes its buttons (bit 0 left, bit 1 right)
 * and wheel steps through these. */
int settings_pointer_buttons(int buttons);
int settings_pointer_wheel(int ticks);
/** Docstring: Pixels for a raw movement; axis 0 is x, 1 is y. Fractions
 * carry over, so slow movements are never lost at a low speed. */
int settings_pointer_scale(int axis, int delta);
/** Docstring: One row as tab-separated text: section, key, label, kind,
 * spec ("-" when empty), min, max, step, value. out holds SETTINGS_ROW_MAX
 * bytes. Returns the length, -2 past the last row. */
#define SETTINGS_ROW_MAX 192
int settings_describe(int id, char *out);

#endif
