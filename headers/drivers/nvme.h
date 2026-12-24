#ifndef DRIVERS_NVME_H
#define DRIVERS_NVME_H

int nvme_init(void);
int nvme_present(void);
unsigned nvme_version(void);
const char *nvme_note(void);
unsigned long nvme_sectors(void);
/** Docstring: Any count is accepted and split into device commands. 0 on
 * success, -1 on a bad range, a device error or a timeout. */
int nvme_read_sectors(unsigned lba, unsigned count, void *buf);
/** Docstring: Same contract; ends with FLUSH so the data survives a power
 * cut. */
int nvme_write_sectors(unsigned lba, unsigned count, const void *buf);
/** Docstring: Publish namespace 1 as "nvme0" in the device registry. */
void nvme_register_device(void);

#endif
