# Subsystem: headers (page 2 of 9)
Previous: [KB_headers.md](KB_headers.md)

## headers/ide.h
- Doc: IDE/ATA PIO driver for MiniOS.
- Layer: utility
- Language: h
- Symbols:
  - `ide_init` (function, line 49) `void ide_init(void);`
  - `ide_read_sectors` (function, line 53) `int ide_read_sectors(unsigned int lba, unsigned int count, void *buf);`
  - `ide_write_sectors` (function, line 54) `int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf);`
  - `ide_read_sector` (function, line 57) `int ide_read_sector(unsigned int lba, void *buf);`
  - `ide_write_sector` (function, line 58) `int ide_write_sector(unsigned int lba, const void *buf);`
  - `ide_total_sectors` (function, line 61) `unsigned int ide_total_sectors(void);`
  - `ide_present` (function, line 64) `int ide_present(void);`
  - `ide_register_device` (function, line 68) `void ide_register_device(void);`
  - `IDE_H` (macro, line 2) `#define IDE_H`
  - `IDE_PRIMARY_BASE` (macro, line 9) `#define IDE_PRIMARY_BASE`
  - `IDE_PRIMARY_CTRL` (macro, line 10) `#define IDE_PRIMARY_CTRL`
  - `IDE_REG_DATA` (macro, line 13) `#define IDE_REG_DATA`
  - `IDE_REG_ERROR` (macro, line 14) `#define IDE_REG_ERROR`
  - `IDE_REG_SECCOUNT` (macro, line 15) `#define IDE_REG_SECCOUNT`
  - `IDE_REG_LBA_LO` (macro, line 16) `#define IDE_REG_LBA_LO`
  - `IDE_REG_LBA_MID` (macro, line 17) `#define IDE_REG_LBA_MID`
  - `IDE_REG_LBA_HI` (macro, line 18) `#define IDE_REG_LBA_HI`
  - `IDE_REG_DRIVE` (macro, line 19) `#define IDE_REG_DRIVE`
  - `IDE_REG_STATUS` (macro, line 20) `#define IDE_REG_STATUS`
  - `IDE_REG_ALTSTATUS` (macro, line 21) `#define IDE_REG_ALTSTATUS`
  - `IDE_STATUS_ERR` (macro, line 24) `#define IDE_STATUS_ERR`
  - `IDE_STATUS_DRQ` (macro, line 25) `#define IDE_STATUS_DRQ`
  - `IDE_STATUS_SRV` (macro, line 26) `#define IDE_STATUS_SRV`
  - `IDE_STATUS_DF` (macro, line 27) `#define IDE_STATUS_DF`
  - `IDE_STATUS_RDY` (macro, line 28) `#define IDE_STATUS_RDY`
  - `IDE_STATUS_BSY` (macro, line 29) `#define IDE_STATUS_BSY`
  - `IDE_CMD_READ` (macro, line 32) `#define IDE_CMD_READ`
  - `IDE_CMD_WRITE` (macro, line 33) `#define IDE_CMD_WRITE`
  - `IDE_CMD_IDENTIFY` (macro, line 34) `#define IDE_CMD_IDENTIFY`
  - `IDE_CMD_FLUSH` (macro, line 35) `#define IDE_CMD_FLUSH`
  - `IDE_DRIVE_LBA` (macro, line 38) `#define IDE_DRIVE_LBA`
  - `IDE_DRIVE_MASTER` (macro, line 39) `#define IDE_DRIVE_MASTER`
  - `IDE_DRIVE_SLAVE` (macro, line 40) `#define IDE_DRIVE_SLAVE`
  - `IDE_TIMEOUT` (macro, line 43) `#define IDE_TIMEOUT`
  - `IDE_SECTOR_SIZE` (macro, line 46) `#define IDE_SECTOR_SIZE`
- Imported by: `arch/common/absent.c`, `drivers/block.c`, `drivers/ide.c`, `fs/minifs.c`, `kernel.c`, `kernel/mm/swap.c`, `kernel/syscalls.c`


Next: [KB_headers_p3.md](KB_headers_p3.md)
