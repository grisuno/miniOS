# Symbols (page 3 of 36)
Previous: [SYMBOLS_p2.md](SYMBOLS_p2.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `console_putc` | function | `boot/uefi_stub.c:226` | `static void console_putc(char c)` |
| `efi_block_io` | struct | `boot/uefi_stub.c:279` | `` |
| `efi_block_media` | struct | `boot/uefi_stub.c:289` | `` |
| `efi_boot_services` | struct | `boot/uefi_stub.c:127` | `` |
| `efi_config_table` | struct | `boot/uefi_stub.c:185` | `` |
| `efi_file` | type_alias | `boot/uefi_stub.c:322` | `typedef struct efi_file efi_file;` |
| `efi_file` | struct | `boot/uefi_stub.c:331` | `` |
| `efi_gop` | type_alias | `boot/uefi_stub.c:109` | `typedef struct efi_gop efi_gop;` |
| `efi_gop` | struct | `boot/uefi_stub.c:111` | `` |
| `efi_gop_mode` | struct | `boot/uefi_stub.c:101` | `` |
| `efi_gop_mode_info` | struct | `boot/uefi_stub.c:92` | `` |
| `efi_input_key` | struct | `boot/uefi_stub.c:64` | `` |
| `efi_loaded_image` | struct | `boot/uefi_stub.c:316` | `` |
| `efi_main` | function | `boot/uefi_stub.c:555` | `efi_status EFIABI efi_main(efi_handle image, efi_system_table *systab)` |
| `efi_mem_desc` | struct | `boot/uefi_stub.c:119` | `` |
| `efi_physical_addr` | type_alias | `boot/uefi_stub.c:37` | `typedef u64 efi_physical_addr;` |
| `efi_pixel_bitmask` | struct | `boot/uefi_stub.c:85` | `` |
| `efi_sfs` | struct | `boot/uefi_stub.c:345` | `` |
| `efi_simple_text_output` | type_alias | `boot/uefi_stub.c:68` | `typedef struct efi_simple_text_output efi_simple_text_output;` |
| `efi_simple_text_output` | struct | `boot/uefi_stub.c:72` | `` |
| `efi_status` | type_alias | `boot/uefi_stub.c:35` | `typedef uintn efi_status;` |
| `efi_system_table` | struct | `boot/uefi_stub.c:190` | `` |
| `efi_table_header` | struct | `boot/uefi_stub.c:56` | `` |
| `efi_virtual_addr` | type_alias | `boot/uefi_stub.c:38` | `typedef u64 efi_virtual_addr;` |
| `find_rsdp` | function | `boot/uefi_stub.c:385` | `static u64 find_rsdp(void)` |
| `halt_with` | function | `boot/uefi_stub.c:431` | `static void halt_with(const char *why)` |
| `leave_firmware` | function | `boot/uefi_stub.c:475` | `static int leave_firmware(efi_handle image)` |
| `put_hex` | function | `boot/uefi_stub.c:264` | `static void put_hex(u64 v)` |
| `put_number` | function | `boot/uefi_stub.c:253` | `static void put_number(uintn v)` |
| `puts_both` | function | `boot/uefi_stub.c:237` | `static void puts_both(const char *s)` |
| `puts_con` | function | `boot/uefi_stub.c:248` | `static void puts_con(const u16 *s)` |
| `range_is_ram` | function | `boot/uefi_stub.c:449` | `static int range_is_ram(u64 start, u64 end)` |
| `read_memory_map` | function | `boot/uefi_stub.c:438` | `static int read_memory_map(void)` |
| `u16` | type_alias | `boot/uefi_stub.c:30` | `typedef unsigned short u16;` |
| `u32` | type_alias | `boot/uefi_stub.c:29` | `typedef unsigned int u32;` |
| `u64` | type_alias | `boot/uefi_stub.c:27` | `typedef unsigned long long u64;` |
| `u8` | type_alias | `boot/uefi_stub.c:31` | `typedef unsigned char u8;` |
| `uintn` | type_alias | `boot/uefi_stub.c:34` | `typedef unsigned long uintn;` |
| `w_u16` | function | `boot/uefi_stub.c:409` | `static void w_u16(unsigned long addr, unsigned v)` |
| `w_u32` | function | `boot/uefi_stub.c:415` | `static void w_u32(unsigned long addr, unsigned long v)` |
| `w_u64` | function | `boot/uefi_stub.c:423` | `static void w_u64(unsigned long addr, unsigned long long v)` |
| `KSECTORS` | macro | `bootloader.c:19` | `#define KSECTORS` |
| `main` | function | `bootloader.c:21` | `void main(void)` |
| `AHCI_ABAR_INDEX` | macro | `drivers/ahci.c:41` | `#define AHCI_ABAR_INDEX` |
| `AHCI_ALL_ONES` | macro | `drivers/ahci.c:90` | `#define AHCI_ALL_ONES` |
| `AHCI_BOHC_BB` | macro | `drivers/ahci.c:58` | `#define AHCI_BOHC_BB` |
| `AHCI_BOHC_BOS` | macro | `drivers/ahci.c:56` | `#define AHCI_BOHC_BOS` |
| `AHCI_BOHC_OOS` | macro | `drivers/ahci.c:57` | `#define AHCI_BOHC_OOS` |
| `AHCI_CAP2_BOH` | macro | `drivers/ahci.c:55` | `#define AHCI_CAP2_BOH` |
| `AHCI_CAP_S64A` | macro | `drivers/ahci.c:51` | `#define AHCI_CAP_S64A` |
| `AHCI_CAP_SSS` | macro | `drivers/ahci.c:52` | `#define AHCI_CAP_SSS` |
| `AHCI_CH_BYTES` | macro | `drivers/ahci.c:111` | `#define AHCI_CH_BYTES` |
| `AHCI_CH_CFL_H2D` | macro | `drivers/ahci.c:113` | `#define AHCI_CH_CFL_H2D` |
| `AHCI_CH_PRDTL_SHIFT` | macro | `drivers/ahci.c:115` | `#define AHCI_CH_PRDTL_SHIFT` |
| `AHCI_CH_WRITE` | macro | `drivers/ahci.c:114` | `#define AHCI_CH_WRITE` |
| `AHCI_CLASS_BASE` | macro | `drivers/ahci.c:38` | `#define AHCI_CLASS_BASE` |
| `AHCI_CLASS_PI` | macro | `drivers/ahci.c:40` | `#define AHCI_CLASS_PI` |
| `AHCI_CLASS_SUB` | macro | `drivers/ahci.c:39` | `#define AHCI_CLASS_SUB` |
| `AHCI_CL_ALIGN` | macro | `drivers/ahci.c:104` | `#define AHCI_CL_ALIGN` |
| `AHCI_CL_BYTES` | macro | `drivers/ahci.c:103` | `#define AHCI_CL_BYTES` |
| `AHCI_CMD_CR` | macro | `drivers/ahci.c:82` | `#define AHCI_CMD_CR` |
| `AHCI_CMD_FR` | macro | `drivers/ahci.c:81` | `#define AHCI_CMD_FR` |
| `AHCI_CMD_FRE` | macro | `drivers/ahci.c:80` | `#define AHCI_CMD_FRE` |
| `AHCI_CMD_ICC_ACTIVE` | macro | `drivers/ahci.c:84` | `#define AHCI_CMD_ICC_ACTIVE` |
| `AHCI_CMD_ICC_MASK` | macro | `drivers/ahci.c:83` | `#define AHCI_CMD_ICC_MASK` |
| `AHCI_CMD_POD` | macro | `drivers/ahci.c:79` | `#define AHCI_CMD_POD` |
| `AHCI_CMD_ST` | macro | `drivers/ahci.c:77` | `#define AHCI_CMD_ST` |
| `AHCI_CMD_SUD` | macro | `drivers/ahci.c:78` | `#define AHCI_CMD_SUD` |
| `AHCI_CT_ALIGN` | macro | `drivers/ahci.c:108` | `#define AHCI_CT_ALIGN` |
| `AHCI_CT_BYTES` | macro | `drivers/ahci.c:107` | `#define AHCI_CT_BYTES` |
| `AHCI_CT_PRDT_OFF` | macro | `drivers/ahci.c:109` | `#define AHCI_CT_PRDT_OFF` |
| `AHCI_DMA_LIMIT_32` | macro | `drivers/ahci.c:142` | `#define AHCI_DMA_LIMIT_32` |
| `AHCI_FIS_ALIGN` | macro | `drivers/ahci.c:106` | `#define AHCI_FIS_ALIGN` |
| `AHCI_FIS_BYTES` | macro | `drivers/ahci.c:105` | `#define AHCI_FIS_BYTES` |
| `AHCI_FIS_BYTES_H2D` | macro | `drivers/ahci.c:121` | `#define AHCI_FIS_BYTES_H2D` |
| `AHCI_FIS_DEV_LBA` | macro | `drivers/ahci.c:120` | `#define AHCI_FIS_DEV_LBA` |
| `AHCI_FIS_H2D_CMD` | macro | `drivers/ahci.c:119` | `#define AHCI_FIS_H2D_CMD` |
| `AHCI_FIS_TYPE_H2D` | macro | `drivers/ahci.c:118` | `#define AHCI_FIS_TYPE_H2D` |
| `AHCI_GHC_AE` | macro | `drivers/ahci.c:53` | `#define AHCI_GHC_AE` |
| `AHCI_GHC_IE` | macro | `drivers/ahci.c:54` | `#define AHCI_GHC_IE` |
| `AHCI_IS_TFES` | macro | `drivers/ahci.c:89` | `#define AHCI_IS_TFES` |
| `AHCI_LBA48_LIMIT` | macro | `drivers/ahci.c:141` | `#define AHCI_LBA48_LIMIT` |
| `AHCI_MAX_PORTS` | macro | `drivers/ahci.c:60` | `#define AHCI_MAX_PORTS` |
| `AHCI_MAX_SECTORS` | macro | `drivers/ahci.c:138` | `#define AHCI_MAX_SECTORS` |
| `AHCI_PORT_BASE` | macro | `drivers/ahci.c:61` | `#define AHCI_PORT_BASE` |
| `AHCI_PORT_STRIDE` | macro | `drivers/ahci.c:62` | `#define AHCI_PORT_STRIDE` |
| `AHCI_PRD_BYTES` | macro | `drivers/ahci.c:110` | `#define AHCI_PRD_BYTES` |
| `AHCI_PRD_DBC_MASK` | macro | `drivers/ahci.c:116` | `#define AHCI_PRD_DBC_MASK` |
| `AHCI_PX_CI` | macro | `drivers/ahci.c:75` | `#define AHCI_PX_CI` |
| `AHCI_PX_CLB` | macro | `drivers/ahci.c:63` | `#define AHCI_PX_CLB` |
| `AHCI_PX_CLBU` | macro | `drivers/ahci.c:64` | `#define AHCI_PX_CLBU` |
| `AHCI_PX_CMD` | macro | `drivers/ahci.c:69` | `#define AHCI_PX_CMD` |
| `AHCI_PX_FB` | macro | `drivers/ahci.c:65` | `#define AHCI_PX_FB` |
| `AHCI_PX_FBU` | macro | `drivers/ahci.c:66` | `#define AHCI_PX_FBU` |
| `AHCI_PX_IE` | macro | `drivers/ahci.c:68` | `#define AHCI_PX_IE` |
| `AHCI_PX_IS` | macro | `drivers/ahci.c:67` | `#define AHCI_PX_IS` |
| `AHCI_PX_SCTL` | macro | `drivers/ahci.c:73` | `#define AHCI_PX_SCTL` |
| `AHCI_PX_SERR` | macro | `drivers/ahci.c:74` | `#define AHCI_PX_SERR` |
| `AHCI_PX_SIG` | macro | `drivers/ahci.c:71` | `#define AHCI_PX_SIG` |
| `AHCI_PX_SSTS` | macro | `drivers/ahci.c:72` | `#define AHCI_PX_SSTS` |
| `AHCI_PX_TFD` | macro | `drivers/ahci.c:70` | `#define AHCI_PX_TFD` |
| `AHCI_REG_BOHC` | macro | `drivers/ahci.c:49` | `#define AHCI_REG_BOHC` |
| `AHCI_REG_CAP` | macro | `drivers/ahci.c:43` | `#define AHCI_REG_CAP` |
| `AHCI_REG_CAP2` | macro | `drivers/ahci.c:48` | `#define AHCI_REG_CAP2` |
| `AHCI_REG_GHC` | macro | `drivers/ahci.c:44` | `#define AHCI_REG_GHC` |
| `AHCI_REG_IS` | macro | `drivers/ahci.c:45` | `#define AHCI_REG_IS` |
| `AHCI_REG_PI` | macro | `drivers/ahci.c:46` | `#define AHCI_REG_PI` |
| `AHCI_REG_VS` | macro | `drivers/ahci.c:47` | `#define AHCI_REG_VS` |
| `AHCI_SCTL_DET_COMRESET` | macro | `drivers/ahci.c:99` | `#define AHCI_SCTL_DET_COMRESET` |
| `AHCI_SCTL_DET_MASK` | macro | `drivers/ahci.c:98` | `#define AHCI_SCTL_DET_MASK` |
| `AHCI_SECTOR` | macro | `drivers/ahci.c:137` | `#define AHCI_SECTOR` |
| `AHCI_SIG_ATA` | macro | `drivers/ahci.c:101` | `#define AHCI_SIG_ATA` |
| `AHCI_SSTS_DET_MASK` | macro | `drivers/ahci.c:92` | `#define AHCI_SSTS_DET_MASK` |
| `AHCI_SSTS_DET_ONLINE` | macro | `drivers/ahci.c:94` | `#define AHCI_SSTS_DET_ONLINE` |
| `AHCI_SSTS_DET_PRESENT` | macro | `drivers/ahci.c:93` | `#define AHCI_SSTS_DET_PRESENT` |
| `AHCI_SSTS_IPM_ACTIVE` | macro | `drivers/ahci.c:97` | `#define AHCI_SSTS_IPM_ACTIVE` |
| `AHCI_SSTS_IPM_MASK` | macro | `drivers/ahci.c:96` | `#define AHCI_SSTS_IPM_MASK` |
| `AHCI_SSTS_IPM_SHIFT` | macro | `drivers/ahci.c:95` | `#define AHCI_SSTS_IPM_SHIFT` |
| `AHCI_STAGE_ALIGN` | macro | `drivers/ahci.c:140` | `#define AHCI_STAGE_ALIGN` |
| `AHCI_STAGE_BYTES` | macro | `drivers/ahci.c:139` | `#define AHCI_STAGE_BYTES` |
| `AHCI_TFD_BSY` | macro | `drivers/ahci.c:88` | `#define AHCI_TFD_BSY` |
| `AHCI_TFD_DRQ` | macro | `drivers/ahci.c:87` | `#define AHCI_TFD_DRQ` |
| `AHCI_TFD_ERR` | macro | `drivers/ahci.c:86` | `#define AHCI_TFD_ERR` |
| `AHCI_TMO_CMD_MS` | macro | `drivers/ahci.c:148` | `#define AHCI_TMO_CMD_MS` |
| `AHCI_TMO_COMRESET_HOLD_MS` | macro | `drivers/ahci.c:147` | `#define AHCI_TMO_COMRESET_HOLD_MS` |
| `AHCI_TMO_ENGINE_MS` | macro | `drivers/ahci.c:145` | `#define AHCI_TMO_ENGINE_MS` |
| `AHCI_TMO_HANDOFF_MS` | macro | `drivers/ahci.c:144` | `#define AHCI_TMO_HANDOFF_MS` |
| `AHCI_TMO_LINK_MS` | macro | `drivers/ahci.c:146` | `#define AHCI_TMO_LINK_MS` |
| `ATA_CMD_FLUSH_EXT` | macro | `drivers/ahci.c:126` | `#define ATA_CMD_FLUSH_EXT` |
| `ATA_CMD_IDENTIFY` | macro | `drivers/ahci.c:123` | `#define ATA_CMD_IDENTIFY` |
| `ATA_CMD_READ_DMA_EXT` | macro | `drivers/ahci.c:124` | `#define ATA_CMD_READ_DMA_EXT` |
| `ATA_CMD_WRITE_DMA_EXT` | macro | `drivers/ahci.c:125` | `#define ATA_CMD_WRITE_DMA_EXT` |
| `ATA_ID_CMDSET2` | macro | `drivers/ahci.c:129` | `#define ATA_ID_CMDSET2` |
| `ATA_ID_LBA48_BIT` | macro | `drivers/ahci.c:130` | `#define ATA_ID_LBA48_BIT` |
| `ATA_ID_LBA48_SECTORS` | macro | `drivers/ahci.c:131` | `#define ATA_ID_LBA48_SECTORS` |
| `ATA_ID_SECTOR_SIZE` | macro | `drivers/ahci.c:132` | `#define ATA_ID_SECTOR_SIZE` |
| `ATA_ID_SS_LONG` | macro | `drivers/ahci.c:135` | `#define ATA_ID_SS_LONG` |
| `ATA_ID_SS_VALID` | macro | `drivers/ahci.c:134` | `#define ATA_ID_SS_VALID` |
| `ATA_ID_SS_VALID_MASK` | macro | `drivers/ahci.c:133` | `#define ATA_ID_SS_VALID_MASK` |
| `ATA_ID_WORDS` | macro | `drivers/ahci.c:128` | `#define ATA_ID_WORDS` |
| `ahc_alloc` | function | `drivers/ahci.c:452` | `static int ahc_alloc(void)` |
| `ahc_claim_port` | function | `drivers/ahci.c:480` | `static int ahc_claim_port(void)` |
| `ahc_dma_ok` | function | `drivers/ahci.c:321` | `static int ahc_dma_ok(const void *p, unsigned long len)` |
| `ahc_handoff` | function | `drivers/ahci.c:255` | `static int ahc_handoff(void)` |
| `ahc_id_word` | function | `drivers/ahci.c:211` | `static unsigned ahc_id_word(const unsigned char *id, unsigned idx)` |
| `ahc_identify` | function | `drivers/ahci.c:417` | `static int ahc_identify(void)` |
| `ahc_inl` | function | `drivers/ahci.c:176` | `static unsigned ahc_inl(unsigned short port)` |
| `ahc_link_up` | function | `drivers/ahci.c:285` | `static int ahc_link_up(volatile unsigned char *px)` |
| `ahc_ops_present` | function | `drivers/ahci.c:651` | `static int ahc_ops_present(device_t *dev)` |
| `ahc_ops_read` | function | `drivers/ahci.c:631` | `static int ahc_ops_read(device_t *dev, unsigned lba, unsigned count,                         void...` |
| `ahc_ops_total` | function | `drivers/ahci.c:645` | `static unsigned ahc_ops_total(device_t *dev)` |
| `ahc_ops_write` | function | `drivers/ahci.c:638` | `static int ahc_ops_write(device_t *dev, unsigned lba, unsigned count,                          co...` |
| `ahc_outl` | function | `drivers/ahci.c:171` | `static void ahc_outl(unsigned short port, unsigned val)` |
| `ahc_port_link` | function | `drivers/ahci.c:296` | `static int ahc_port_link(volatile unsigned char *px)` |
| `ahc_port_start` | function | `drivers/ahci.c:330` | `static int ahc_port_start(volatile unsigned char *px)` |
| `ahc_port_stop` | function | `drivers/ahci.c:270` | `static int ahc_port_stop(volatile unsigned char *px)` |
| `ahc_pr32` | function | `drivers/ahci.c:193` | `static unsigned ahc_pr32(volatile unsigned char *px, unsigned off)` |
| `ahc_put32` | function | `drivers/ahci.c:203` | `static void ahc_put32(unsigned char *p, unsigned v)` |
| `ahc_pw32` | function | `drivers/ahci.c:198` | `static void ahc_pw32(volatile unsigned char *px, unsigned off, unsigned val)` |
| `ahc_r32` | function | `drivers/ahci.c:183` | `static unsigned ahc_r32(unsigned off)` |
| `ahc_range_ok` | function | `drivers/ahci.c:580` | `static int ahc_range_ok(unsigned lba, unsigned count, const void *buf)` |
| `ahc_w32` | function | `drivers/ahci.c:188` | `static void ahc_w32(unsigned off, unsigned val)` |
| `ahc_wait_port` | function | `drivers/ahci.c:241` | `static int ahc_wait_port(volatile unsigned char *px, unsigned off,                          unsig...` |
| `ahci_init` | function | `drivers/ahci.c:507` | `int ahci_init(void)` |
| `ahci_note` | function | `drivers/ahci.c:231` | `const char *ahci_note(void)` |
| `ahci_port` | function | `drivers/ahci.c:223` | `int ahci_port(void)` |
| `ahci_ports_implemented` | function | `drivers/ahci.c:227` | `unsigned ahci_ports_implemented(void)` |
| `ahci_present` | function | `drivers/ahci.c:215` | `int ahci_present(void)` |
| `ahci_read_sectors` | function | `drivers/ahci.c:587` | `int ahci_read_sectors(unsigned lba, unsigned count, void *buf)` |
| `ahci_register_device` | function | `drivers/ahci.c:673` | `void ahci_register_device(void)` |
| `ahci_sectors` | function | `drivers/ahci.c:235` | `unsigned long ahci_sectors(void)` |
| `ahci_version` | function | `drivers/ahci.c:219` | `unsigned ahci_version(void)` |
| `ahci_write_sectors` | function | `drivers/ahci.c:607` | `int ahci_write_sectors(unsigned lba, unsigned count, const void *buf)` |
| `BC_LINE` | macro | `drivers/block.c:75` | `#define BC_LINE(idx)` |
| `BC_MASK` | macro | `drivers/block.c:67` | `#define BC_MASK` |
| `BC_WAYS` | macro | `drivers/block.c:66` | `#define BC_WAYS` |
| `BLOCK_CMD_SECTORS` | macro | `drivers/block.c:236` | `#define BLOCK_CMD_SECTORS` |
| `BLOCK_FS_LBA` | macro | `drivers/block.c:29` | `#define BLOCK_FS_LBA` |
| `bc_index` | function | `drivers/block.c:77` | `static unsigned int bc_index(unsigned int block_num)` |
| `bc_invalidate` | function | `drivers/block.c:86` | `static void bc_invalidate(unsigned int block_num)` |
| `bc_invalidate_locked` | function | `drivers/block.c:81` | `static void bc_invalidate_locked(unsigned int block_num)` |
| `block_backend_read` | function | `drivers/block.c:177` | `static int block_backend_read(unsigned lba, unsigned count, void *buf)` |
| `block_backend_write` | function | `drivers/block.c:201` | `static int block_backend_write(unsigned lba, unsigned count, const void *buf)` |
| `block_dev_read` | function | `drivers/block.c:238` | `static int block_dev_read(unsigned lba, unsigned count, void *buf)` |
| `block_dev_write` | function | `drivers/block.c:255` | `static int block_dev_write(unsigned lba, unsigned count, const void *buf)` |
| `block_disk_sectors` | function | `drivers/block.c:371` | `unsigned long block_disk_sectors(void)` |
| `block_flush` | function | `drivers/block.c:341` | `void block_flush(void)` |
| `block_has_minifs` | function | `drivers/block.c:97` | `static int block_has_minifs(int (*rd)(unsigned, unsigned, void *))` |
| `block_init` | function | `drivers/block.c:106` | `void block_init(void)` |
| `block_read` | function | `drivers/block.c:272` | `int block_read(unsigned int block_num, void *buf)` |
| `block_read_multi` | function | `drivers/block.c:321` | `int block_read_multi(unsigned int block_num, unsigned int count, void *buf)` |
| `block_read_sectors` | function | `drivers/block.c:351` | `int block_read_sectors(unsigned lba, unsigned count, void *buf)` |
| `block_set_base` | function | `drivers/block.c:162` | `void block_set_base(unsigned int lba_base)` |
| `block_total` | function | `drivers/block.c:343` | `unsigned int block_total(void)` |
| `block_write` | function | `drivers/block.c:312` | `int block_write(unsigned int block_num, const void *buf)` |
| `block_write_multi` | function | `drivers/block.c:326` | `int block_write_multi(unsigned int block_num, unsigned int count, const void *buf)` |
| `table` | function | `drivers/block.c:171` | `* ops table (dev->ops->read/write), never straight at the hardware. The * virtio queue wins when block_init...` |
| `dev_copy` | function | `drivers/driver.c:20` | `static void dev_copy(char *dst, const char *src, unsigned cap)` |
| `dev_eq` | function | `drivers/driver.c:27` | `static int dev_eq(const char *a, const char *b)` |
| `dev_len` | function | `drivers/driver.c:14` | `static unsigned dev_len(const char *s)` |
| `device_count` | function | `drivers/driver.c:85` | `int device_count(void)` |
| `device_find` | function | `drivers/driver.c:66` | `device_t *device_find(const char *name)` |
| `device_find_by_type` | function | `drivers/driver.c:76` | `device_t *device_find_by_type(int type)` |
| `device_register` | function | `drivers/driver.c:44` | `int device_register(device_t *dev)` |
| `device_reset` | function | `drivers/driver.c:32` | `void device_reset(void)` |
| `FDT_BEGIN_NODE` | macro | `drivers/fdt.c:7` | `#define FDT_BEGIN_NODE` |
| `FDT_COMPAT_VERSION` | macro | `drivers/fdt.c:6` | `#define FDT_COMPAT_VERSION` |
| `FDT_DEFAULT_ADDR_CELLS` | macro | `drivers/fdt.c:13` | `#define FDT_DEFAULT_ADDR_CELLS` |
| `FDT_DEFAULT_SIZE_CELLS` | macro | `drivers/fdt.c:14` | `#define FDT_DEFAULT_SIZE_CELLS` |
| `FDT_END` | macro | `drivers/fdt.c:11` | `#define FDT_END` |
| `FDT_END_NODE` | macro | `drivers/fdt.c:8` | `#define FDT_END_NODE` |
| `FDT_HEADER_BYTES` | macro | `drivers/fdt.c:5` | `#define FDT_HEADER_BYTES` |
| `FDT_MAGIC` | macro | `drivers/fdt.c:4` | `#define FDT_MAGIC` |
| `FDT_MAX_CELLS` | macro | `drivers/fdt.c:15` | `#define FDT_MAX_CELLS` |
| `FDT_MAX_DEPTH` | macro | `drivers/fdt.c:12` | `#define FDT_MAX_DEPTH` |
| `FDT_NOP` | macro | `drivers/fdt.c:10` | `#define FDT_NOP` |
| `FDT_PROP` | macro | `drivers/fdt.c:9` | `#define FDT_PROP` |
| `fdt_be32` | function | `drivers/fdt.c:42` | `static unsigned fdt_be32(const unsigned char *p)` |
| `fdt_bootargs` | function | `drivers/fdt.c:217` | `unsigned fdt_bootargs(const void *blob, char *out, unsigned cap)` |
| `fdt_cells` | function | `drivers/fdt.c:72` | `static unsigned long fdt_cells(const unsigned char *p, unsigned cells)` |
| `fdt_check` | function | `drivers/fdt.c:81` | `unsigned fdt_check(const void *blob)` |
| `fdt_find_compatible` | function | `drivers/fdt.c:191` | `int fdt_find_compatible(const void *blob, const char *compatible, unsigned nth,                  ...` |
| `fdt_find_memory` | function | `drivers/fdt.c:200` | `int fdt_find_memory(const void *blob, unsigned reg_index,                     unsigned long *base...` |
| `fdt_first_cell` | function | `drivers/fdt.c:209` | `int fdt_first_cell(const void *blob, const char *name, unsigned *value)` |
| `fdt_level_t` | struct | `drivers/fdt.c:33` | `` |
| `fdt_list_has` | function | `drivers/fdt.c:63` | `static int fdt_list_has(const char *list, unsigned len, const char *want)` |
| `fdt_node_done` | function | `drivers/fdt.c:99` | `static int fdt_node_done(const fdt_level_t *node, const fdt_level_t *parent, fdt_query_t *q)` |
| `fdt_node_prop` | function | `drivers/fdt.c:115` | `static void fdt_node_prop(fdt_level_t *node, const char *name, unsigned name_max,                ...` |
| `fdt_query_t` | struct | `drivers/fdt.c:18` | `` |
| `fdt_streq` | function | `drivers/fdt.c:53` | `static int fdt_streq(const char *a, const char *b, unsigned limit)` |
| `fdt_strnlen` | function | `drivers/fdt.c:47` | `static unsigned fdt_strnlen(const char *s, unsigned limit)` |
| `fdt_walk` | function | `drivers/fdt.c:140` | `static int fdt_walk(const void *blob, fdt_query_t *q)` |
| `IDE_BM_CMD_START` | macro | `drivers/ide.c:24` | `#define IDE_BM_CMD_START` |
| `IDE_BM_CMD_TO_MEMORY` | macro | `drivers/ide.c:25` | `#define IDE_BM_CMD_TO_MEMORY` |
| `IDE_BM_IO_MASK` | macro | `drivers/ide.c:20` | `#define IDE_BM_IO_MASK` |
| `IDE_BM_REG_CMD` | macro | `drivers/ide.c:21` | `#define IDE_BM_REG_CMD` |
| `IDE_BM_REG_PRDT` | macro | `drivers/ide.c:23` | `#define IDE_BM_REG_PRDT` |
| `IDE_BM_REG_STATUS` | macro | `drivers/ide.c:22` | `#define IDE_BM_REG_STATUS` |
| `IDE_BM_ST_ACTIVE` | macro | `drivers/ide.c:26` | `#define IDE_BM_ST_ACTIVE` |
| `IDE_BM_ST_ERROR` | macro | `drivers/ide.c:27` | `#define IDE_BM_ST_ERROR` |
| `IDE_BM_ST_INTR` | macro | `drivers/ide.c:28` | `#define IDE_BM_ST_INTR` |
| `IDE_CMD_READ_DMA` | macro | `drivers/ide.c:29` | `#define IDE_CMD_READ_DMA` |
| `IDE_CMD_WRITE_DMA` | macro | `drivers/ide.c:30` | `#define IDE_CMD_WRITE_DMA` |
| `IDE_DMA_BYTES` | macro | `drivers/ide.c:41` | `#define IDE_DMA_BYTES` |
| `IDE_DMA_POLLS` | macro | `drivers/ide.c:43` | `#define IDE_DMA_POLLS` |
| `IDE_DMA_SECTORS` | macro | `drivers/ide.c:40` | `#define IDE_DMA_SECTORS` |
| `IDE_ID_CAPS` | macro | `drivers/ide.c:32` | `#define IDE_ID_CAPS` |
| `IDE_ID_CAPS_DMA` | macro | `drivers/ide.c:33` | `#define IDE_ID_CAPS_DMA` |
| `IDE_ID_MODE_SELECTED` | macro | `drivers/ide.c:36` | `#define IDE_ID_MODE_SELECTED` |
| `IDE_ID_MWDMA` | macro | `drivers/ide.c:34` | `#define IDE_ID_MWDMA` |
| `IDE_ID_UDMA` | macro | `drivers/ide.c:35` | `#define IDE_ID_UDMA` |
| `IDE_PCI_BAR4` | macro | `drivers/ide.c:19` | `#define IDE_PCI_BAR4` |
| `IDE_PCI_CLASS` | macro | `drivers/ide.c:15` | `#define IDE_PCI_CLASS` |
| `IDE_PCI_PI_MASTER` | macro | `drivers/ide.c:17` | `#define IDE_PCI_PI_MASTER` |
| `IDE_PCI_PI_NATIVE` | macro | `drivers/ide.c:18` | `#define IDE_PCI_PI_NATIVE` |
| `IDE_PCI_SUBCLASS` | macro | `drivers/ide.c:16` | `#define IDE_PCI_SUBCLASS` |
| `IDE_PRDT_ALIGN` | macro | `drivers/ide.c:42` | `#define IDE_PRDT_ALIGN` |
| `IDE_PRD_LAST` | macro | `drivers/ide.c:31` | `#define IDE_PRD_LAST` |
| `IDE_STATUS_FLOATING` | macro | `drivers/ide.c:170` | `#define IDE_STATUS_FLOATING` |
| `ide_address` | function | `drivers/ide.c:107` | `static void ide_address(unsigned int lba, unsigned int count)` |
| `ide_delay` | function | `drivers/ide.c:53` | `static void ide_delay(void)` |
| `ide_dma_exec` | function | `drivers/ide.c:250` | `static int ide_dma_exec(unsigned int lba, unsigned int count, int to_disk)` |
| `ide_dma_init` | function | `drivers/ide.c:145` | `static void ide_dma_init(void)` |
| `ide_flush` | function | `drivers/ide.c:319` | `static int ide_flush(void)` |
| `ide_identify` | function | `drivers/ide.c:116` | `static int ide_identify(void)` |
| `ide_init` | function | `drivers/ide.c:172` | `void ide_init(void)` |
| `ide_issue` | function | `drivers/ide.c:237` | `static int ide_issue(unsigned int lba, unsigned int count, unsigned char command)` |
| `ide_ops_present` | function | `drivers/ide.c:212` | `static int ide_ops_present(device_t *dev)` |
| `ide_ops_read` | function | `drivers/ide.c:197` | `static int ide_ops_read(device_t *dev, unsigned lba, unsigned count, void *buf)` |
| `ide_ops_total` | function | `drivers/ide.c:207` | `static unsigned ide_ops_total(device_t *dev)` |
| `ide_ops_write` | function | `drivers/ide.c:202` | `static int ide_ops_write(device_t *dev, unsigned lba, unsigned count, const void *buf)` |
| `ide_present` | function | `drivers/ide.c:194` | `int ide_present(void)` |
| `ide_range_ok` | function | `drivers/ide.c:282` | `static int ide_range_ok(unsigned int lba, unsigned int count)` |
| `ide_read_sector` | function | `drivers/ide.c:352` | `int ide_read_sector(unsigned int lba, void *buf)` |
| `ide_read_sectors` | function | `drivers/ide.c:286` | `int ide_read_sectors(unsigned int lba, unsigned int count, void *buf)` |
| `ide_read_status` | function | `drivers/ide.c:63` | `static unsigned char ide_read_status(void)` |
| `ide_register_device` | function | `drivers/ide.c:232` | `void ide_register_device(void)` |
| `ide_select_drive` | function | `drivers/ide.c:93` | `static void ide_select_drive(unsigned char drive)` |
| `ide_soft_reset` | function | `drivers/ide.c:99` | `static void ide_soft_reset(void)` |
| `ide_total_sectors` | function | `drivers/ide.c:195` | `unsigned int ide_total_sectors(void)` |
| `ide_wait_drq` | function | `drivers/ide.c:80` | `static int ide_wait_drq(unsigned int timeout)` |
| `ide_wait_not_busy` | function | `drivers/ide.c:67` | `static int ide_wait_not_busy(unsigned int timeout)` |
| `ide_write_sector` | function | `drivers/ide.c:356` | `int ide_write_sector(unsigned int lba, const void *buf)` |
| `ide_write_sectors` | function | `drivers/ide.c:325` | `int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf)` |
| `ADDRESS_VALID` | macro | `drivers/intel_nic.c:53` | `#define ADDRESS_VALID` |
| `ALL_ONES` | macro | `drivers/intel_nic.c:81` | `#define ALL_ONES` |
| `BUF_LEN` | macro | `drivers/intel_nic.c:69` | `#define BUF_LEN` |
| `CARDS_MAX` | macro | `drivers/intel_nic.c:18` | `#define CARDS_MAX` |
| `CLASS_NETWORK` | macro | `drivers/intel_nic.c:16` | `#define CLASS_NETWORK` |
| `CTRL_AUTO_SPEED` | macro | `drivers/intel_nic.c:45` | `#define CTRL_AUTO_SPEED` |
| `CTRL_LINK_UP` | macro | `drivers/intel_nic.c:46` | `#define CTRL_LINK_UP` |
| `CTRL_RESET` | macro | `drivers/intel_nic.c:47` | `#define CTRL_RESET` |
| `DESC_DONE` | macro | `drivers/intel_nic.c:78` | `#define DESC_DONE` |
| `DESC_END` | macro | `drivers/intel_nic.c:79` | `#define DESC_END` |
| `DESC_LEN` | macro | `drivers/intel_nic.c:66` | `#define DESC_LEN` |
| `FORMAT_2K` | macro | `drivers/intel_nic.c:64` | `#define FORMAT_2K` |
| `FORMAT_ONE_BUFFER` | macro | `drivers/intel_nic.c:63` | `#define FORMAT_ONE_BUFFER` |
| `FRAME_MAX` | macro | `drivers/intel_nic.c:72` | `#define FRAME_MAX` |
| `FRAME_MIN` | macro | `drivers/intel_nic.c:71` | `#define FRAME_MIN` |
| `LINE_NEGOTIATE` | macro | `drivers/intel_nic.c:51` | `#define LINE_NEGOTIATE` |
| `LINE_READY` | macro | `drivers/intel_nic.c:52` | `#define LINE_READY` |
| `Q_BASE_HIGH` | macro | `drivers/intel_nic.c:38` | `#define Q_BASE_HIGH` |
| `Q_BASE_LOW` | macro | `drivers/intel_nic.c:37` | `#define Q_BASE_LOW` |
| `Q_CONTROL` | macro | `drivers/intel_nic.c:43` | `#define Q_CONTROL` |
| `Q_CONTROL_ENABLE` | macro | `drivers/intel_nic.c:61` | `#define Q_CONTROL_ENABLE` |
| `Q_FORMAT` | macro | `drivers/intel_nic.c:40` | `#define Q_FORMAT` |
| `Q_HEAD` | macro | `drivers/intel_nic.c:41` | `#define Q_HEAD` |
| `Q_LENGTH` | macro | `drivers/intel_nic.c:39` | `#define Q_LENGTH` |
| `Q_TAIL` | macro | `drivers/intel_nic.c:42` | `#define Q_TAIL` |
| `RCTL_BROADCAST` | macro | `drivers/intel_nic.c:55` | `#define RCTL_BROADCAST` |
| `RCTL_ENABLE` | macro | `drivers/intel_nic.c:54` | `#define RCTL_ENABLE` |
| `RCTL_STRIP_CRC` | macro | `drivers/intel_nic.c:56` | `#define RCTL_STRIP_CRC` |
| `REG_ADDRESS_HIGH` | macro | `drivers/intel_nic.c:30` | `#define REG_ADDRESS_HIGH` |
| `REG_ADDRESS_LOW` | macro | `drivers/intel_nic.c:29` | `#define REG_ADDRESS_LOW` |
| `REG_CTRL` | macro | `drivers/intel_nic.c:20` | `#define REG_CTRL` |
| `REG_IMC` | macro | `drivers/intel_nic.c:23` | `#define REG_IMC` |
| `REG_LINE` | macro | `drivers/intel_nic.c:22` | `#define REG_LINE` |
| `REG_MULTICAST` | macro | `drivers/intel_nic.c:27` | `#define REG_MULTICAST` |
| `REG_MULTICAST_WORDS` | macro | `drivers/intel_nic.c:28` | `#define REG_MULTICAST_WORDS` |
| `REG_RCTL` | macro | `drivers/intel_nic.c:24` | `#define REG_RCTL` |
| `REG_STATUS` | macro | `drivers/intel_nic.c:21` | `#define REG_STATUS` |
| `REG_TCTL` | macro | `drivers/intel_nic.c:25` | `#define REG_TCTL` |
| `REG_TIPG` | macro | `drivers/intel_nic.c:26` | `#define REG_TIPG` |
| `RESET_SETTLE_MS` | macro | `drivers/intel_nic.c:83` | `#define RESET_SETTLE_MS` |
| `RESET_WAIT_MS` | macro | `drivers/intel_nic.c:82` | `#define RESET_WAIT_MS` |
| `RING_ALIGN` | macro | `drivers/intel_nic.c:70` | `#define RING_ALIGN` |
| `RXQ_FIRST` | macro | `drivers/intel_nic.c:33` | `#define RXQ_FIRST` |
| `RXQ_MOVED` | macro | `drivers/intel_nic.c:35` | `#define RXQ_MOVED` |
| `RX_COUNT` | macro | `drivers/intel_nic.c:68` | `#define RX_COUNT` |
| `SEND_WAIT_MS` | macro | `drivers/intel_nic.c:84` | `#define SEND_WAIT_MS` |
| `SPINS_PER_YIELD` | macro | `drivers/intel_nic.c:85` | `#define SPINS_PER_YIELD` |
| `STATUS_LINK_UP` | macro | `drivers/intel_nic.c:48` | `#define STATUS_LINK_UP` |
| `SUBCLASS_ETHERNET` | macro | `drivers/intel_nic.c:17` | `#define SUBCLASS_ETHERNET` |
| `TCTL_COLLISIONS` | macro | `drivers/intel_nic.c:59` | `#define TCTL_COLLISIONS` |
| `TCTL_ENABLE` | macro | `drivers/intel_nic.c:57` | `#define TCTL_ENABLE` |
| `TCTL_PAD` | macro | `drivers/intel_nic.c:58` | `#define TCTL_PAD` |
| `TIPG_COPPER` | macro | `drivers/intel_nic.c:60` | `#define TIPG_COPPER` |
| `TXQ_CONTROL_EXPRESS` | macro | `drivers/intel_nic.c:62` | `#define TXQ_CONTROL_EXPRESS` |
| `TXQ_FIRST` | macro | `drivers/intel_nic.c:34` | `#define TXQ_FIRST` |
| `TXQ_MOVED` | macro | `drivers/intel_nic.c:36` | `#define TXQ_MOVED` |
| `TX_COUNT` | macro | `drivers/intel_nic.c:67` | `#define TX_COUNT` |
| `TX_EOP_FCS_REPORT` | macro | `drivers/intel_nic.c:75` | `#define TX_EOP_FCS_REPORT` |
| `TX_MOVED_DATA` | macro | `drivers/intel_nic.c:76` | `#define TX_MOVED_DATA` |
| `TX_MOVED_TOTAL` | macro | `drivers/intel_nic.c:77` | `#define TX_MOVED_TOTAL` |
| `VENDOR_INTEL` | macro | `drivers/intel_nic.c:15` | `#define VENDOR_INTEL` |
| `allocate` | function | `drivers/intel_nic.c:245` | `static int allocate(void)` |
| `attach` | function | `drivers/intel_nic.c:295` | `static int attach(const pci_bdf_t *b, const card_t *found)` |
| `card_t` | struct | `drivers/intel_nic.c:91` | `` |
| `desc` | function | `drivers/intel_nic.c:137` | `static volatile unsigned *desc(unsigned char *ring, unsigned i)` |
| `intel_nic_counters` | function | `drivers/intel_nic.c:386` | `void intel_nic_counters(unsigned int *tx, unsigned int *rx)` |
| `intel_nic_describe` | function | `drivers/intel_nic.c:393` | `void intel_nic_describe(void)` |
| `intel_nic_get_mac` | function | `drivers/intel_nic.c:384` | `void intel_nic_get_mac(unsigned char out[6])` |
| `intel_nic_init` | function | `drivers/intel_nic.c:328` | `int intel_nic_init(void)` |
| `intel_nic_link_up` | function | `drivers/intel_nic.c:391` | `int intel_nic_link_up(void)` |
| `intel_nic_poll` | function | `drivers/intel_nic.c:362` | `void intel_nic_poll(void)` |
| `intel_nic_send` | function | `drivers/intel_nic.c:341` | `int intel_nic_send(const unsigned char *frame, unsigned len)` |
| `known` | function | `drivers/intel_nic.c:285` | `static const card_t *known(unsigned id)` |
| `negotiate` | function | `drivers/intel_nic.c:229` | `static void negotiate(void)` |
| `pause_ms` | function | `drivers/intel_nic.c:141` | `static void pause_ms(unsigned ms)` |
| `queue_enable` | function | `drivers/intel_nic.c:201` | `static int queue_enable(unsigned q)` |
| `queue_setup` | function | `drivers/intel_nic.c:191` | `static void queue_setup(unsigned q, const unsigned char *ring, unsigned count)` |
| `quiesce` | function | `drivers/intel_nic.c:210` | `static int quiesce(void)` |
| `rd` | function | `drivers/intel_nic.c:129` | `static unsigned rd(unsigned reg)` |
| `read_address` | function | `drivers/intel_nic.c:236` | `static int read_address(void)` |
| `rx_done` | function | `drivers/intel_nic.c:158` | `static int rx_done(unsigned i, unsigned *len)` |
| `rx_fill` | function | `drivers/intel_nic.c:147` | `static void rx_fill(unsigned i)` |
| `start` | function | `drivers/intel_nic.c:255` | `static const char *start(void)` |
| `tx_fill` | function | `drivers/intel_nic.c:176` | `static void tx_fill(unsigned i, unsigned len)` |
| `wr` | function | `drivers/intel_nic.c:132` | `static void wr(unsigned reg, unsigned val)` |
| `KBD_QUEUE_LEN` | macro | `drivers/kbd.c:122` | `#define KBD_QUEUE_LEN` |
| `KBD_RAW_LEN` | macro | `drivers/kbd.c:143` | `#define KBD_RAW_LEN` |
| `KBD_SCAN_DEL` | macro | `drivers/kbd.c:124` | `#define KBD_SCAN_DEL` |
| `KBD_SCAN_ESC` | macro | `drivers/kbd.c:123` | `#define KBD_SCAN_ESC` |
| `bare` | function | `drivers/kbd.c:344` | `* second byte is not a WM combo is delivered bare (keypad alias): games map  * both, so play surv...` |
| `kbd_alt` | macro | `drivers/kbd.c:118` | `#define kbd_alt` |
| `kbd_altgr` | macro | `drivers/kbd.c:120` | `#define kbd_altgr` |
| `kbd_available` | function | `drivers/kbd.c:177` | `int kbd_available(void)` |
| `kbd_ctrl` | macro | `drivers/kbd.c:117` | `#define kbd_ctrl` |
| `kbd_drop_counts` | function | `drivers/kbd.c:134` | `void kbd_drop_counts(unsigned long *cooked, unsigned long *raw)` |
| `kbd_e0_get` | function | `drivers/kbd.c:193` | `int kbd_e0_get(void)` |
| `kbd_e0_set` | function | `drivers/kbd.c:194` | `void kbd_e0_set(int v)` |
| `kbd_flush_all` | function | `drivers/kbd.c:195` | `void kbd_flush_all(void)` |
| `kbd_get_layout` | function | `drivers/kbd.c:101` | `int kbd_get_layout(void)` |
| `kbd_q_empty` | function | `drivers/kbd.c:168` | `int kbd_q_empty(void)` |
| `kbd_q_pop` | function | `drivers/kbd.c:170` | `int kbd_q_pop(void)` |
| `kbd_q_push` | function | `drivers/kbd.c:148` | `void kbd_q_push(unsigned char c)` |
| `kbd_raw_empty` | function | `drivers/kbd.c:185` | `int kbd_raw_empty(void)` |
| `kbd_raw_flush` | function | `drivers/kbd.c:202` | `void kbd_raw_flush(void)` |
| `kbd_raw_mode_get` | function | `drivers/kbd.c:183` | `int kbd_raw_mode_get(void)` |
| `kbd_raw_mode_set` | function | `drivers/kbd.c:184` | `void kbd_raw_mode_set(int on)` |
| `kbd_raw_pop` | function | `drivers/kbd.c:186` | `int kbd_raw_pop(void)` |
| `kbd_raw_push_byte` | function | `drivers/kbd.c:192` | `void kbd_raw_push_byte(unsigned char c)` |
| `kbd_raw_push_internal` | function | `drivers/kbd.c:158` | `static void kbd_raw_push_internal(unsigned char c)` |
| `kbd_read` | function | `drivers/kbd.c:501` | `int kbd_read(void)` |
| `kbd_reset_for_shell` | function | `drivers/kbd.c:515` | `void kbd_reset_for_shell(void)` |
| `kbd_set_layout` | function | `drivers/kbd.c:102` | `void kbd_set_layout(int layout)` |
| `kbd_shift` | macro | `drivers/kbd.c:116` | `#define kbd_shift` |
| `kbd_super` | macro | `drivers/kbd.c:119` | `#define kbd_super` |
| `kbd_toggle_layout` | function | `drivers/kbd.c:106` | `void kbd_toggle_layout(void)` |
| `key` | function | `drivers/kbd.c:381` | `* navigation key (which is pushed to the cooked queue as an escape sequence  * instead) or a key ...` |
| `paths` | function | `drivers/kbd.c:212` | `* keeps the modifier state in sync on both paths (the old raw branch never * tracked Alt/Super, so a modifier held...` |
| `raw_track_mods` | function | `drivers/kbd.c:223` | `static int raw_track_mods(int code, int brk, int e0)` |
| `start_menu_key` | function | `drivers/kbd.c:295` | `static int start_menu_key(int code, int e0)` |
| `start_menu_stage` | function | `drivers/kbd.c:317` | `static int start_menu_stage(int code, int brk, int e0)` |
| `too` | function | `drivers/kbd.c:217` | `* too (DOOM strafes with Alt+arrows);` |
| `wm_combo_dispatch` | function | `drivers/kbd.c:228` | `static int wm_combo_dispatch(int action, int zone)` |
| `wm_raw_combo` | function | `drivers/kbd.c:280` | `static int wm_raw_combo(int code, int e0)` |
| `MOUSE_REPLY_BUDGET_MS` | macro | `drivers/mouse.c:16` | `#define MOUSE_REPLY_BUDGET_MS` |
| `MOUSE_SILENT_REPLY_BUDGET_MS` | macro | `drivers/mouse.c:17` | `#define MOUSE_SILENT_REPLY_BUDGET_MS` |
| `mouse_disable` | function | `drivers/mouse.c:124` | `void mouse_disable(void)` |
| `mouse_enable` | function | `drivers/mouse.c:125` | `void mouse_enable(void)` |
| `mouse_hw_init` | function | `drivers/mouse.c:41` | `void mouse_hw_init(void)` |
| `mouse_read` | function | `drivers/mouse.c:36` | `static unsigned char mouse_read(void)` |
| `mouse_wait_cmd` | function | `drivers/mouse.c:21` | `static void mouse_wait_cmd(void)` |
| `mouse_wait_data` | function | `drivers/mouse.c:25` | `static int mouse_wait_data(void)` |
| `mouse_write` | function | `drivers/mouse.c:29` | `static void mouse_write(unsigned char data)` |
| `wrong` | function | `drivers/mouse.c:88` | `* later packet is framed wrong (a left press reads back as bit 1, * motion warps), permanently. */...` |
| `NVME_ALL_ONES` | macro | `drivers/nvme.c:49` | `#define NVME_ALL_ONES` |
| `NVME_CAP_MPSMIN_SHIFT` | macro | `drivers/nvme.c:48` | `#define NVME_CAP_MPSMIN_SHIFT` |
| `NVME_CAP_TO_SHIFT` | macro | `drivers/nvme.c:46` | `#define NVME_CAP_TO_SHIFT` |
| `NVME_CAP_TO_UNIT_MS` | macro | `drivers/nvme.c:47` | `#define NVME_CAP_TO_UNIT_MS` |
| `NVME_CC_EN` | macro | `drivers/nvme.c:20` | `#define NVME_CC_EN` |
| `NVME_CC_IOCQES` | macro | `drivers/nvme.c:22` | `#define NVME_CC_IOCQES` |
| `NVME_CC_IOSQES` | macro | `drivers/nvme.c:21` | `#define NVME_CC_IOSQES` |
| `NVME_CLASS_BASE` | macro | `drivers/nvme.c:7` | `#define NVME_CLASS_BASE` |
| `NVME_CLASS_PI` | macro | `drivers/nvme.c:9` | `#define NVME_CLASS_PI` |
| `NVME_CLASS_SUB` | macro | `drivers/nvme.c:8` | `#define NVME_CLASS_SUB` |
| `NVME_CNS_CTRL` | macro | `drivers/nvme.c:42` | `#define NVME_CNS_CTRL` |
| `NVME_CNS_NS` | macro | `drivers/nvme.c:41` | `#define NVME_CNS_NS` |
| `NVME_CQE_LEN` | macro | `drivers/nvme.c:27` | `#define NVME_CQE_LEN` |
| `NVME_CSTS_RDY` | macro | `drivers/nvme.c:23` | `#define NVME_CSTS_RDY` |
| `NVME_DB_BASE` | macro | `drivers/nvme.c:18` | `#define NVME_DB_BASE` |
| `NVME_ID_MDTS` | macro | `drivers/nvme.c:45` | `#define NVME_ID_MDTS` |
| `NVME_LBADS_512` | macro | `drivers/nvme.c:50` | `#define NVME_LBADS_512` |
| `NVME_NSID` | macro | `drivers/nvme.c:40` | `#define NVME_NSID` |
| `NVME_OPC_CREATE_IOCQ` | macro | `drivers/nvme.c:38` | `#define NVME_OPC_CREATE_IOCQ` |
| `NVME_OPC_CREATE_IOSQ` | macro | `drivers/nvme.c:34` | `#define NVME_OPC_CREATE_IOSQ` |
| `NVME_OPC_FLUSH` | macro | `drivers/nvme.c:35` | `#define NVME_OPC_FLUSH` |
| `NVME_OPC_IDENTIFY` | macro | `drivers/nvme.c:39` | `#define NVME_OPC_IDENTIFY` |
| `NVME_OPC_READ` | macro | `drivers/nvme.c:37` | `#define NVME_OPC_READ` |
| `NVME_OPC_WRITE` | macro | `drivers/nvme.c:36` | `#define NVME_OPC_WRITE` |
| `NVME_PAGE` | macro | `drivers/nvme.c:28` | `#define NVME_PAGE` |
| `NVME_PAGE_SECTORS` | macro | `drivers/nvme.c:53` | `#define NVME_PAGE_SECTORS` |
| `NVME_QPAGES` | macro | `drivers/nvme.c:32` | `#define NVME_QPAGES` |
| `NVME_QSIZE` | macro | `drivers/nvme.c:25` | `#define NVME_QSIZE` |
| `NVME_REG_ACQ` | macro | `drivers/nvme.c:17` | `#define NVME_REG_ACQ` |
| `NVME_REG_AQA` | macro | `drivers/nvme.c:15` | `#define NVME_REG_AQA` |
| `NVME_REG_ASQ` | macro | `drivers/nvme.c:16` | `#define NVME_REG_ASQ` |
| `NVME_REG_CAP` | macro | `drivers/nvme.c:12` | `#define NVME_REG_CAP` |
| `NVME_REG_CC` | macro | `drivers/nvme.c:13` | `#define NVME_REG_CC` |
| `NVME_REG_CSTS` | macro | `drivers/nvme.c:14` | `#define NVME_REG_CSTS` |
| `NVME_REG_VS` | macro | `drivers/nvme.c:11` | `#define NVME_REG_VS` |
| `NVME_SECTOR` | macro | `drivers/nvme.c:52` | `#define NVME_SECTOR` |
| `NVME_SQE_LEN` | macro | `drivers/nvme.c:26` | `#define NVME_SQE_LEN` |
| `NVME_STAGE_PAGES` | macro | `drivers/nvme.c:30` | `#define NVME_STAGE_PAGES` |
| `NVME_TMO_MS` | macro | `drivers/nvme.c:54` | `#define NVME_TMO_MS` |
| `nvme_init` | function | `drivers/nvme.c:445` | `int nvme_init(void)` |
| `nvme_note` | function | `drivers/nvme.c:81` | `const char *nvme_note(void)` |
| `nvme_present` | function | `drivers/nvme.c:73` | `int nvme_present(void)` |
| `nvme_read_sectors` | function | `drivers/nvme.c:357` | `int nvme_read_sectors(unsigned lba, unsigned count, void *buf)` |
| `nvme_register_device` | function | `drivers/nvme.c:441` | `void nvme_register_device(void)` |
| `nvme_sectors` | function | `drivers/nvme.c:327` | `unsigned long nvme_sectors(void)` |
| `nvme_version` | function | `drivers/nvme.c:77` | `unsigned nvme_version(void)` |
| `nvme_write_sectors` | function | `drivers/nvme.c:376` | `int nvme_write_sectors(unsigned lba, unsigned count, const void *buf)` |
| `xnv_cmd` | function | `drivers/nvme.c:191` | `static int xnv_cmd(unsigned char *sq, unsigned sq_db, unsigned char *cq,         unsigned cq_db, ...` |
| `xnv_get32` | function | `drivers/nvme.c:147` | `static unsigned long xnv_get32(const unsigned char *p)` |
| `xnv_inl` | function | `drivers/nvme.c:67` | `static unsigned xnv_inl(unsigned short port)` |
| `xnv_io` | function | `drivers/nvme.c:332` | `static int xnv_io(unsigned opc, unsigned lba, unsigned cdw12,                   unsigned long lon...` |
| `xnv_next_cid` | function | `drivers/nvme.c:161` | `static unsigned short xnv_next_cid(void)` |
| `xnv_ops_present` | function | `drivers/nvme.c:419` | `static int xnv_ops_present(device_t *dev)` |
| `xnv_ops_read` | function | `drivers/nvme.c:399` | `static int xnv_ops_read(device_t *dev, unsigned lba, unsigned count,                         void...` |
| `xnv_ops_total` | function | `drivers/nvme.c:413` | `static unsigned xnv_ops_total(device_t *dev)` |
| `xnv_ops_write` | function | `drivers/nvme.c:406` | `static int xnv_ops_write(device_t *dev, unsigned lba, unsigned count,                          co...` |
| `xnv_outl` | function | `drivers/nvme.c:63` | `static void xnv_outl(unsigned short port, unsigned val)` |
| `xnv_poll` | function | `drivers/nvme.c:167` | `static int xnv_poll(unsigned char *cq, unsigned cq_db, unsigned short *head,         unsigned sho...` |
| `xnv_put16` | function | `drivers/nvme.c:126` | `static void xnv_put16(unsigned char *p, unsigned short v)` |
| `xnv_put32` | function | `drivers/nvme.c:131` | `static void xnv_put32(unsigned char *p, unsigned long v)` |
| `xnv_put64` | function | `drivers/nvme.c:138` | `static void xnv_put64(unsigned char *p, unsigned long long v)` |
| `xnv_queues` | function | `drivers/nvme.c:218` | `static int xnv_queues(void)` |
| `xnv_r32` | function | `drivers/nvme.c:109` | `static unsigned xnv_r32(unsigned off)` |
| `xnv_r64` | function | `drivers/nvme.c:117` | `static unsigned long long xnv_r64(unsigned off)` |
| `xnv_range_ok` | function | `drivers/nvme.c:353` | `static int xnv_range_ok(unsigned lba, unsigned count, const void *buf)` |
| `xnv_rw` | function | `drivers/nvme.c:342` | `static int xnv_rw(unsigned opc, unsigned lba, unsigned count)` |
| `xnv_w32` | function | `drivers/nvme.c:113` | `static void xnv_w32(unsigned off, unsigned val)` |
| `xnv_w64` | function | `drivers/nvme.c:122` | `static void xnv_w64(unsigned off, unsigned long long val)` |
| `xnv_wait_rdy` | function | `drivers/nvme.c:151` | `static int xnv_wait_rdy(unsigned want)` |
| `PCM2_BASE_PORT` | macro | `drivers/pcm2.c:26` | `#define PCM2_BASE_PORT` |
| `PCM2_BLOCK_MS` | macro | `drivers/pcm2.c:59` | `#define PCM2_BLOCK_MS` |
| `PCM2_BLOCK_SLACK_MS` | macro | `drivers/pcm2.c:60` | `#define PCM2_BLOCK_SLACK_MS` |
| `PCM2_CMD_PLAY8` | macro | `drivers/pcm2.c:34` | `#define PCM2_CMD_PLAY8` |
| `PCM2_CMD_SET_FREQ` | macro | `drivers/pcm2.c:32` | `#define PCM2_CMD_SET_FREQ` |
| `PCM2_CMD_SPK_ON` | macro | `drivers/pcm2.c:33` | `#define PCM2_CMD_SPK_ON` |
| `PCM2_CMD_STOP_NOW` | macro | `drivers/pcm2.c:35` | `#define PCM2_CMD_STOP_NOW` |

Next: [SYMBOLS_p4.md](SYMBOLS_p4.md)
