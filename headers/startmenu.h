/** Docstring: startmenu.h -- the desktop's start menu
 * (docs/spec/desktop.md, "Start menu"). */
#ifndef STARTMENU_H
#define STARTMENU_H

/** Docstring: Bytes startmenu_take needs, the longest command included. */
#define STARTMENU_CMD_MAX 64

/** Docstring: Keys the menu understands beside printable ASCII. */
enum {
    SM_KEY_UP = 0x101,
    SM_KEY_DOWN,
    SM_KEY_PGUP,
    SM_KEY_PGDN,
    SM_KEY_ENTER,
    SM_KEY_ESC,
    SM_KEY_BACKSPACE
};

/** Docstring: Read the catalogue; once, outside interrupt context. */
void startmenu_init(void);
/** Docstring: 32x32 RGBA icon of the entry called name, null when absent. */
const unsigned char *startmenu_icon(const char *name);
/** Docstring: 1 while the menu is on screen; it then owns the keyboard. */
int startmenu_is_open(void);
/** Docstring: Open a closed menu, close an open one. */
void startmenu_toggle(void);
/** Docstring: Close without launching. */
void startmenu_close(void);
/** Docstring: Feed one key (printable ASCII or SM_KEY_*). */
void startmenu_key(int key);
/** Docstring: Pointer and wheel step from the desktop tick. */
void startmenu_pointer(int x, int y, int wheel, int click);
/** Docstring: Paint the menu into the current render target. */
void startmenu_draw(void);
/** Docstring: Hand over the chosen command once, for the launch that must
 * run in the tick's context. Returns 1 when out was filled. */
int startmenu_take(char *out, int cap);
/** Docstring: One console line with the menu's state (`wm menu`). */
void startmenu_report(void);

#endif
