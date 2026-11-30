#ifndef ACPI_HW_H
#define ACPI_HW_H

#include "acpi.h"

/** Docstring: Kernel-side ACPI platform contract (kernel/acpi_hw.c).
 *
 * acpi_init runs once at boot, before anything can reuse firmware memory:
 * it locates the RSDP (UEFI handoff, EBDA, BIOS ROM window, in that order),
 * parses the tables through the identity map or a device window, and prints
 * one `acpi:` line. A machine with no valid RSDP keeps legacy defaults and
 * acpi_platform returns 0.
 *
 * acpi_poweroff and acpi_reset return only on failure; platform_poweroff
 * and platform_reboot chain them with the legacy fallbacks (QEMU PM port;
 * PCI reset port, keyboard controller pulse, triple fault) and never
 * return. */

int acpi_init(void);
const acpi_info_t *acpi_platform(void);
int acpi_poweroff(void);
int acpi_reset(void);
void acpi_report(void);
void platform_poweroff(void) __attribute__((noreturn));
void platform_reboot(void) __attribute__((noreturn));

#endif
