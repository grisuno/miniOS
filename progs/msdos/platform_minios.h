#ifndef MSDOS_PLATFORM_MINIOS_H
#define MSDOS_PLATFORM_MINIOS_H

#include "dos.h"

void platform_minios_init(dos_platform_t *platform);
void platform_minios_present(void);
void platform_minios_shutdown(void);

#endif
