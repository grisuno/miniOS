/** Docstring: bochs_vbe.h - DISPI mode setting (QEMU, Bochs, VirtualBox). */
#ifndef BOCHS_VBE_H
#define BOCHS_VBE_H

/** Docstring: 1 when the display answers the DISPI identifier. */
int bochs_vbe_present(void);
/** Docstring: Switch to w x h at 32 bits. Returns 0 and the row pitch in
 * bytes, or -1 with the previous mode restored. */
int bochs_vbe_set(int w, int h, int *pitch);

#endif
