# Subsystem: headers (page 1 of 8)
Pages: [KB_headers.md](KB_headers.md), [KB_headers_p2.md](KB_headers_p2.md), [KB_headers_p3.md](KB_headers_p3.md), [KB_headers_p4.md](KB_headers_p4.md), [KB_headers_p5.md](KB_headers_p5.md), [KB_headers_p6.md](KB_headers_p6.md), [KB_headers_p7.md](KB_headers_p7.md), [KB_headers_p8.md](KB_headers_p8.md)

## headers/abi.h
- Doc: Docstring: abi.h -- Boot-time ABI manifest gate contract.
- Layer: utility
- Language: h
- Symbols:
  - `abi_verify` (function, line 25) `int abi_verify(const char *text, long version, unsigned long checksum);`
  - `abi_check_manifest` (function, line 28) `int abi_check_manifest(void);`
  - `ABI_H` (macro, line 14) `#define ABI_H`
  - `ABI_OK` (macro, line 16) `#define ABI_OK`
  - `ABI_NO_MANIFEST` (macro, line 17) `#define ABI_NO_MANIFEST`
  - `ABI_BAD_FORMAT` (macro, line 18) `#define ABI_BAD_FORMAT`
  - `ABI_VERSION_MISMATCH` (macro, line 19) `#define ABI_VERSION_MISMATCH`
  - `ABI_CHECKSUM_MISMATCH` (macro, line 20) `#define ABI_CHECKSUM_MISMATCH`
  - `ABI_MANIFEST_NAME` (macro, line 22) `#define ABI_MANIFEST_NAME`
  - `ABI_MANIFEST_MAX` (macro, line 23) `#define ABI_MANIFEST_MAX`
- Imported by: `kernel.c`, `kernel/abi.c`, `tests/test_abi.c`

## headers/acpi.h
- Doc: Docstring: ACPI platform discovery contract.
- Layer: utility
- Language: h
- Symbols:
  - `acpi_cpu_t` (struct, line 66)
  - `acpi_ioapic_t` (struct, line 72)
  - `acpi_iso_t` (struct, line 81)
  - `acpi_info_t` (struct, line 90)
  - `acpi_checksum` (function, line 135) `uint8_t acpi_checksum(const void *p, uint32_t len);`
  - `acpi_rsdp_valid` (function, line 140) `int acpi_rsdp_valid(const void *p, uint32_t avail);`
  - `acpi_rsdp_scan` (function, line 144) `long acpi_rsdp_scan(const void *buf, uint32_t len);`
  - `stream` (function, line 147) `* byte stream (the DSDT body). Accepts the NameOp form with or without the * root prefix, PkgLength encodings of one...`
  - `acpi_pm1_sleep_value` (function, line 156) `uint16_t acpi_pm1_sleep_value(uint16_t cur, uint8_t typ);`
  - `otherwise` (function, line 160) `* 0 otherwise (out->valid stays 0). Individual bad tables are rejected and * counted without failing the parse. */...`
  - `ACPI_H` (macro, line 2) `#define ACPI_H`
  - `ACPI_SIG_LEN` (macro, line 31) `#define ACPI_SIG_LEN`
  - `ACPI_OEM_ID_LEN` (macro, line 32) `#define ACPI_OEM_ID_LEN`
  - `ACPI_HEADER_LEN` (macro, line 33) `#define ACPI_HEADER_LEN`
  - `ACPI_RSDP_V1_LEN` (macro, line 34) `#define ACPI_RSDP_V1_LEN`
  - `ACPI_RSDP_V2_LEN` (macro, line 35) `#define ACPI_RSDP_V2_LEN`
  - `ACPI_RSDP_ALIGN` (macro, line 36) `#define ACPI_RSDP_ALIGN`
  - `ACPI_TABLE_MAX` (macro, line 37) `#define ACPI_TABLE_MAX`
  - `ACPI_MAX_TABLES` (macro, line 38) `#define ACPI_MAX_TABLES`
  - `ACPI_MAX_CPUS` (macro, line 39) `#define ACPI_MAX_CPUS`
  - `ACPI_MAX_IOAPICS` (macro, line 40) `#define ACPI_MAX_IOAPICS`
  - `ACPI_MAX_ISOS` (macro, line 41) `#define ACPI_MAX_ISOS`
  - `ACPI_MADT_FLAG_PCAT_COMPAT` (macro, line 43) `#define ACPI_MADT_FLAG_PCAT_COMPAT`
  - `ACPI_LAPIC_FLAG_ENABLED` (macro, line 44) `#define ACPI_LAPIC_FLAG_ENABLED`
  - `ACPI_LAPIC_FLAG_ONLINE_CAP` (macro, line 45) `#define ACPI_LAPIC_FLAG_ONLINE_CAP`
  - `ACPI_GAS_SPACE_MEMORY` (macro, line 47) `#define ACPI_GAS_SPACE_MEMORY`
  - `ACPI_GAS_SPACE_IO` (macro, line 48) `#define ACPI_GAS_SPACE_IO`
  - `ACPI_FADT_RESET_REG_SUP` (macro, line 49) `#define ACPI_FADT_RESET_REG_SUP`
  - `ACPI_FADT_HW_REDUCED` (macro, line 50) `#define ACPI_FADT_HW_REDUCED`
  - `ACPI_BOOT_ARCH_8042` (macro, line 51) `#define ACPI_BOOT_ARCH_8042`
  - `ACPI_PM1_SLP_TYP_SHIFT` (macro, line 53) `#define ACPI_PM1_SLP_TYP_SHIFT`
  - `ACPI_PM1_SLP_TYP_MASK` (macro, line 54) `#define ACPI_PM1_SLP_TYP_MASK`
  - `ACPI_PM1_SLP_EN` (macro, line 55) `#define ACPI_PM1_SLP_EN`
  - `ACPI_PM1_SCI_EN` (macro, line 56) `#define ACPI_PM1_SCI_EN`
- Imported by: `headers/acpi_hw.h`, `kernel/acpi.c`, `kernel/acpi_hw.c`, `tests/test_acpi.c`

## headers/acpi_hw.h
- Doc: Docstring: Kernel-side ACPI platform contract (kernel/acpi_hw.c).
- Layer: utility
- Language: h
- Symbols:
  - `acpi_init` (function, line 19) `int acpi_init(void);`
  - `acpi_platform` (function, line 20) `const acpi_info_t *acpi_platform(void);`
  - `acpi_poweroff` (function, line 21) `int acpi_poweroff(void);`
  - `acpi_reset` (function, line 22) `int acpi_reset(void);`
  - `acpi_report` (function, line 23) `void acpi_report(void);`
  - `platform_poweroff` (function, line 24) `void platform_poweroff(void) __attribute__((noreturn));`
  - `platform_reboot` (function, line 25) `void platform_reboot(void) __attribute__((noreturn));`
  - `ACPI_HW_H` (macro, line 2) `#define ACPI_HW_H`
- Depends on: `headers/acpi.h`
- Imported by: `kernel.c`, `kernel/acpi_hw.c`, `kernel/shell.c`, `smp.c`

## headers/ap_stub.h
- Doc: generated from ap_stub.bin - do not edit
- Layer: testing
- Language: h
- Imported by: `smp.c`

## headers/arena.h
- Doc: Docstring: bump arena for MiniOS, kernel and ring-3 alike.
- Layer: utility
- Language: h
- Symbols:
  - `minios_arena` (struct, line 41)
  - `arena_init` (function, line 48) `static inline void arena_init(arena_t *a, void *block, size_t size)`
  - `arena_align_up` (function, line 62) `static inline size_t arena_align_up(size_t n, size_t align)`
  - `arena_bytes_for` (function, line 74) `static inline size_t arena_bytes_for(size_t count, size_t elem_size)`
  - `arena_alloc` (function, line 81) `static inline void *arena_alloc(arena_t *a, size_t size, size_t align)`
  - `arena_used` (function, line 95) `static inline size_t arena_used(const arena_t *a)`
  - `arena_free_bytes` (function, line 101) `static inline size_t arena_free_bytes(const arena_t *a)`
  - `arena_reset` (function, line 107) `static inline void arena_reset(arena_t *a)`
  - `arena_checkpoint` (function, line 113) `static inline size_t arena_checkpoint(const arena_t *a)`
  - `arena_rewind` (function, line 119) `static inline int arena_rewind(arena_t *a, size_t checkpoint)`
  - `arena_contains` (function, line 128) `static inline int arena_contains(const arena_t *a, const void *ptr)`
  - `kmalloc` (function, line 3) `* * A bump arena serves one kmalloc (kernel) or malloc (ring-3) with pointer * bumps instead of N allocator round...`
  - `kfree` (function, line 25) `* kfree(back);`
  - `MINIOS_ARENA_H` (macro, line 33) `#define MINIOS_ARENA_H`
  - `ARENA_DEFAULT_ALIGN` (macro, line 38) `#define ARENA_DEFAULT_ALIGN`
- Imported by: `kernel/spawn.c`, `tests/test_arena.c`

## headers/audio.h
- Doc: Unified audio API for MiniOS.
- Layer: utility
- Language: h
- Symbols:
  - `audio_init` (function, line 21) `int audio_init(void);`
  - `audio_tone` (function, line 24) `void audio_tone(unsigned freq);`
  - `audio_pcm_open` (function, line 27) `int audio_pcm_open(unsigned rate, unsigned channels, unsigned format);`
  - `audio_pcm_submit` (function, line 28) `int audio_pcm_submit(const void *buf, unsigned len);`
  - `audio_pcm_pump` (function, line 29) `void audio_pcm_pump(void);`
  - `audio_pcm_close` (function, line 30) `void audio_pcm_close(void);`
  - `audio_set_volume` (function, line 33) `void audio_set_volume(unsigned volume);`
  - `audio_get_volume` (function, line 34) `unsigned audio_get_volume(void);`
  - `audio_sb16_present` (function, line 37) `int audio_sb16_present(void);`
  - `audio_stream_open` (function, line 40) `int audio_stream_open(void);`
  - `audio_stream_close` (function, line 41) `void audio_stream_close(int id);`
  - `audio_stream_submit` (function, line 42) `int audio_stream_submit(int id, const void *buf, unsigned len);`
  - `audio_stream_volume` (function, line 43) `void audio_stream_volume(int id, unsigned char vol);`
  - `AUDIO_H` (macro, line 2) `#define AUDIO_H`
  - `AUDIO_RATE_DEFAULT` (macro, line 15) `#define AUDIO_RATE_DEFAULT`
  - `AUDIO_CHANNELS_MONO` (macro, line 16) `#define AUDIO_CHANNELS_MONO`
  - `AUDIO_FORMAT_U8` (macro, line 17) `#define AUDIO_FORMAT_U8`
  - `AUDIO_FORMAT_S16` (macro, line 18) `#define AUDIO_FORMAT_S16`
- Imported by: `progs/pokemon/platform_minios.c`

## headers/avatar_data.h
- Doc: Docstring: Desktop profile avatar, generated by tools/gen_avatar.py.
- Layer: data_access
- Language: h
- Symbols:
  - `AVATAR_DATA_H` (macro, line 6) `#define AVATAR_DATA_H`
  - `AVATAR_SIZE` (macro, line 8) `#define AVATAR_SIZE`
- Imported by: `kernel/vga_fb.c`

## headers/batch.h
- Doc: Docstring: batch.h -- Batched synchronous syscall submission.
- Layer: utility
- Language: h
- Symbols:
  - `batch_op_t` (struct, line 53)
  - `batch_exec` (function, line 62) `long batch_exec(const batch_op_t *ops, long *results, int count, int *completed, batch_handler_t dispatch);`
  - `BATCH_H` (macro, line 2) `#define BATCH_H`
  - `BATCH_MAX_OPS` (macro, line 41) `#define BATCH_MAX_OPS`
  - `BATCH_OP_NOP` (macro, line 43) `#define BATCH_OP_NOP`
  - `BATCH_OP_YIELD` (macro, line 44) `#define BATCH_OP_YIELD`
  - `BATCH_OP_TIME` (macro, line 45) `#define BATCH_OP_TIME`
  - `BATCH_OP_GETPID` (macro, line 46) `#define BATCH_OP_GETPID`
  - `BATCH_OK` (macro, line 48) `#define BATCH_OK`
  - `BATCH_ERR_COUNT` (macro, line 49) `#define BATCH_ERR_COUNT`
  - `BATCH_ERR_PTR` (macro, line 50) `#define BATCH_ERR_PTR`
  - `BATCH_ERR_OPCODE` (macro, line 51) `#define BATCH_ERR_OPCODE`
- Imported by: `kernel/batch.c`, `kernel/syscalls.c`, `tests/test_batch.c`

## headers/block.h
- Doc: Block device abstraction for MiniFS.
- Layer: utility
- Language: h
- Symbols:
  - `block_init` (function, line 12) `void block_init(void);`
  - `block_set_base` (function, line 15) `void block_set_base(unsigned int lba_base);`
  - `block_read` (function, line 18) `int block_read(unsigned int block_num, void *buf);`
  - `block_write` (function, line 19) `int block_write(unsigned int block_num, const void *buf);`
  - `block_read_multi` (function, line 23) `int block_read_multi(unsigned int block_num, unsigned int count, void *buf);`
  - `block_write_multi` (function, line 24) `int block_write_multi(unsigned int block_num, unsigned int count, const void *buf);`
  - `block_flush` (function, line 27) `void block_flush(void);`
  - `block_total` (function, line 30) `unsigned int block_total(void);`
  - `block_read_sectors` (function, line 37) `int block_read_sectors(unsigned lba, unsigned count, void *buf);`
  - `block_write_sectors` (function, line 38) `int block_write_sectors(unsigned lba, unsigned count, const void *buf);`
  - `block_disk_sectors` (function, line 41) `unsigned long block_disk_sectors(void);`
  - `BLOCK_H` (macro, line 2) `#define BLOCK_H`
  - `BLOCK_SIZE` (macro, line 7) `#define BLOCK_SIZE`
  - `BLOCK_SHIFT` (macro, line 8) `#define BLOCK_SHIFT`
  - `SECTORS_PER_BLOCK` (macro, line 9) `#define SECTORS_PER_BLOCK`
- Imported by: `arch/arm64/main.c`, `drivers/block.c`, `fs/ext4.c`, `fs/fat32.c`, `fs/fsimg.c`, `fs/minifs.c`, `kernel.c`, `kernel/mm/swap.c`, `kernel/syscalls.c`

## headers/cred.h
- Doc: Docstring: cred.h -- Unix credentials and their transition rules.
- Layer: utility
- Language: h
- Symbols:
  - `cred_t` (struct, line 20)
  - `cred_root` (function, line 44) `void cred_root(cred_t *c);`
  - `cred_is_root` (function, line 45) `int cred_is_root(const cred_t *c);`
  - `cred_setuid` (function, line 46) `int cred_setuid(cred_t *c, uint32_t uid);`
  - `cred_setgid` (function, line 47) `int cred_setgid(cred_t *c, uint32_t gid);`
  - `cred_setreuid` (function, line 48) `int cred_setreuid(cred_t *c, uint32_t ruid, uint32_t euid);`
  - `cred_setregid` (function, line 49) `int cred_setregid(cred_t *c, uint32_t rgid, uint32_t egid);`
  - `cred_setresuid` (function, line 50) `int cred_setresuid(cred_t *c, uint32_t ruid, uint32_t euid, uint32_t suid);`
  - `cred_setresgid` (function, line 51) `int cred_setresgid(cred_t *c, uint32_t rgid, uint32_t egid, uint32_t sgid);`
  - `cred_setfsuid` (function, line 52) `uint32_t cred_setfsuid(cred_t *c, uint32_t uid);`
  - `cred_setfsgid` (function, line 53) `uint32_t cred_setfsgid(cred_t *c, uint32_t gid);`
  - `cred_setgroups` (function, line 54) `int cred_setgroups(cred_t *c, uint32_t n, const uint32_t *list);`
  - `cred_in_group` (function, line 55) `int cred_in_group(const cred_t *c, uint32_t gid);`
  - `cred_apply` (function, line 56) `int cred_apply(cred_t *c, cred_op_t op, uint32_t a, uint32_t b, uint32_t d, uint32_t *old_id);`
  - `cred_exec` (function, line 58) `void cred_exec(cred_t *c, uint32_t file_uid, uint32_t file_gid, int setuid_bit, int setgid_bit);`
  - `CRED_H` (macro, line 2) `#define CRED_H`
  - `CRED_ROOT` (macro, line 14) `#define CRED_ROOT`
  - `CRED_ID_NONE` (macro, line 15) `#define CRED_ID_NONE`
  - `CRED_EPERM` (macro, line 16) `#define CRED_EPERM`
  - `CRED_EINVAL` (macro, line 17) `#define CRED_EINVAL`
  - `CRED_NGROUPS_MAX` (macro, line 18) `#define CRED_NGROUPS_MAX`
- Imported by: `headers/sched.h`, `headers/shell.h`, `kernel/cred.c`, `tests/test_cred.c`

## headers/desktop_icons.h
- Doc: embedded icon pixel data for desktop shortcuts.
- Layer: utility
- Language: h
- Symbols:
  - `DESKTOP_ICONS_H` (macro, line 8) `#define DESKTOP_ICONS_H`
  - `ICON_EMBEDDED_W` (macro, line 12) `#define ICON_EMBEDDED_W`
  - `ICON_EMBEDDED_H` (macro, line 13) `#define ICON_EMBEDDED_H`
- Imported by: `kernel/vga_fb.c`

## headers/desktop_shortcuts.h
- Doc: configurable desktop icon shortcuts.
- Layer: utility
- Language: h
- Symbols:
  - `desktop_shortcut` (struct, line 73)
  - `desktop_shortcuts_load` (function, line 83) `void desktop_shortcuts_load(void);`
  - `desktop_shortcuts_draw` (function, line 86) `void desktop_shortcuts_draw(void);`
  - `desktop_shortcuts_hit_test` (function, line 90) `const char *desktop_shortcuts_hit_test(int mx, int my);`
  - `DESKTOP_SHORTCUTS_H` (macro, line 13) `#define DESKTOP_SHORTCUTS_H`
  - `MAX_SHORTCUTS` (macro, line 18) `#define MAX_SHORTCUTS`
  - `SHORTCUT_NAME_LEN` (macro, line 19) `#define SHORTCUT_NAME_LEN`
  - `SHORTCUT_CMD_LEN` (macro, line 20) `#define SHORTCUT_CMD_LEN`
  - `SHORTCUT_PATH_LEN` (macro, line 21) `#define SHORTCUT_PATH_LEN`
  - `ICON_W` (macro, line 24) `#define ICON_W`
  - `ICON_H` (macro, line 25) `#define ICON_H`
  - `ICON_PAD_X` (macro, line 26) `#define ICON_PAD_X`
  - `ICON_PAD_Y` (macro, line 27) `#define ICON_PAD_Y`
  - `ICON_LABEL_H` (macro, line 28) `#define ICON_LABEL_H`
  - `DOCK_PAD_X` (macro, line 33) `#define DOCK_PAD_X`
  - `DOCK_PAD_Y` (macro, line 34) `#define DOCK_PAD_Y`
  - `DOCK_GAP` (macro, line 35) `#define DOCK_GAP`
  - `DOCK_LABEL_GAP` (macro, line 36) `#define DOCK_LABEL_GAP`
  - `DOCK_CRYSTAL_STEP` (macro, line 41) `#define DOCK_CRYSTAL_STEP`
  - `DOCK_MAG_W` (macro, line 49) `#define DOCK_MAG_W`
  - `DOCK_MAG_H` (macro, line 50) `#define DOCK_MAG_H`
  - `DOCK_MAG_REACH_CELLS` (macro, line 51) `#define DOCK_MAG_REACH_CELLS`
  - `DOCK_MAG_TICKS` (macro, line 52) `#define DOCK_MAG_TICKS`
  - `DOCK_BOUNCE_H` (macro, line 58) `#define DOCK_BOUNCE_H`
  - `DOCK_BOUNCE_TICKS` (macro, line 59) `#define DOCK_BOUNCE_TICKS`
  - `ICON_PAL_BASE` (macro, line 66) `#define ICON_PAL_BASE`
  - `ICON_PAL_SIZE` (macro, line 67) `#define ICON_PAL_SIZE`
- Imported by: `kernel/vga_fb.c`

## headers/dhcp_msg.h
- Doc: Docstring: dhcp_msg.h - DHCP client messages (RFC 2131, RFC 2132).
- Layer: utility
- Language: h
- Symbols:
  - `dhcp_reply_t` (struct, line 40)
  - `dhcp_get32` (function, line 50) `static inline unsigned int dhcp_get32(const unsigned char *p)`
  - `dhcp_put32` (function, line 54) `static inline void dhcp_put32(unsigned char *p, unsigned int v)`
  - `dhcp_host_ok` (function, line 62) `static inline int dhcp_host_ok(const unsigned char ip[4])`
  - `dhcp_mask_ok` (function, line 67) `static inline int dhcp_mask_ok(const unsigned char mask[4])`
  - `dhcp_same_net` (function, line 72) `static inline int dhcp_same_net(const unsigned char a[4], const unsigned char b[4], const unsigne...`
  - `dhcp_build` (function, line 79) `static inline void dhcp_build(unsigned char out[DHCP_REQUEST_LEN], int type, unsigned int xid,
  ...`
  - `dhcp_parse` (function, line 115) `static inline int dhcp_parse(const unsigned char *p, unsigned len, unsigned int xid,
            ...`
  - `DHCP_MSG_H` (macro, line 9) `#define DHCP_MSG_H`
  - `DHCP_CLIENT_PORT` (macro, line 11) `#define DHCP_CLIENT_PORT`
  - `DHCP_SERVER_PORT` (macro, line 12) `#define DHCP_SERVER_PORT`
  - `DHCP_DISCOVER` (macro, line 13) `#define DHCP_DISCOVER`
  - `DHCP_OFFER` (macro, line 14) `#define DHCP_OFFER`
  - `DHCP_REQUEST` (macro, line 15) `#define DHCP_REQUEST`
  - `DHCP_ACK` (macro, line 16) `#define DHCP_ACK`
  - `DHCP_NAK` (macro, line 17) `#define DHCP_NAK`
  - `DHCP_FIXED_LEN` (macro, line 21) `#define DHCP_FIXED_LEN`
  - `DHCP_REQUEST_LEN` (macro, line 22) `#define DHCP_REQUEST_LEN`
  - `DHCP_LEASE_MIN_S` (macro, line 24) `#define DHCP_LEASE_MIN_S`
  - `DHCP_LEASE_DEFAULT_S` (macro, line 25) `#define DHCP_LEASE_DEFAULT_S`
  - `DHCP_OPT_PAD` (macro, line 27) `#define DHCP_OPT_PAD`
  - `DHCP_OPT_MASK` (macro, line 28) `#define DHCP_OPT_MASK`
  - `DHCP_OPT_ROUTER` (macro, line 29) `#define DHCP_OPT_ROUTER`
  - `DHCP_OPT_DNS` (macro, line 30) `#define DHCP_OPT_DNS`
  - `DHCP_OPT_WANTED_IP` (macro, line 31) `#define DHCP_OPT_WANTED_IP`
  - `DHCP_OPT_LEASE` (macro, line 32) `#define DHCP_OPT_LEASE`
  - `DHCP_OPT_TYPE` (macro, line 33) `#define DHCP_OPT_TYPE`
  - `DHCP_OPT_SERVER` (macro, line 34) `#define DHCP_OPT_SERVER`
  - `DHCP_OPT_LIST` (macro, line 35) `#define DHCP_OPT_LIST`
  - `DHCP_OPT_END` (macro, line 36) `#define DHCP_OPT_END`
- Imported by: `net/net.c`, `net/net_config.c`, `tests/test_dhcp.c`

## headers/driver.h
- Doc: Strategy pattern for hardware drivers (thesis correction 2).
- Layer: infrastructure
- Language: h
- Symbols:
  - `device` (struct, line 48)
  - `block_ops_t` (struct, line 28)
  - `audio_ops_t` (struct, line 37)
  - `device_t` (type_alias, line 25) `typedef struct device device_t;`
  - `device_register` (function, line 56) `int device_register(device_t *dev);`
  - `device_find` (function, line 57) `device_t *device_find(const char *name);`
  - `device_find_by_type` (function, line 58) `device_t *device_find_by_type(int type);`
  - `device_count` (function, line 59) `int device_count(void);`
  - `device_reset` (function, line 60) `void device_reset(void);`
  - `DRIVER_H` (macro, line 2) `#define DRIVER_H`
  - `DEV_NAME_LEN` (macro, line 18) `#define DEV_NAME_LEN`
  - `DEV_MAX` (macro, line 19) `#define DEV_MAX`
  - `DEV_TYPE_BLOCK` (macro, line 21) `#define DEV_TYPE_BLOCK`
  - `DEV_TYPE_AUDIO` (macro, line 22) `#define DEV_TYPE_AUDIO`
  - `DEV_TYPE_NET` (macro, line 23) `#define DEV_TYPE_NET`
  - `DEV_TYPE_CHAR` (macro, line 24) `#define DEV_TYPE_CHAR`
- Imported by: `arch/arm64/devices.c`, `drivers/ahci.c`, `drivers/block.c`, `drivers/driver.c`, `drivers/ide.c`, `drivers/nvme.c`, `drivers/pcspk.c`, `drivers/sb16.c`, `drivers/usbblk.c`, `drivers/virtio_blk.c`, `kernel/syscalls.c`, `tests/test_driver.c`, `tests/test_usbblk.c`

## headers/editor.h
- Doc: the built-in line editor contract.
- Layer: utility
- Language: h
- Symbols:
  - `shell_cmd_edit` (function, line 15) `void shell_cmd_edit(int argc, char **argv);`
  - `EDITOR_H` (macro, line 2) `#define EDITOR_H`
- Depends on: `headers/kernel.h`
- Imported by: `kernel/editor.c`, `kernel/shell.c`

## headers/ext4.h
- Doc: Read-only ext4 loopback/device driver.
- Layer: utility
- Language: h
- Symbols:
  - `ext4_handle_t` (struct, line 22)
  - `ext4_list` (function, line 37) `int ext4_list(const char *imgpath, const char *dirpath, char names[][EXT4_NAME_MAX + 1], int *isdir, int cap);`
  - `ext4_vfs_open` (function, line 42) `int ext4_vfs_open(const char *path, int mode, void **handle);`
  - `ext4_vfs_read` (function, line 43) `int ext4_vfs_read(void *handle, void *buf, unsigned long pos, unsigned long len);`
  - `ext4_vfs_write` (function, line 45) `int ext4_vfs_write(void *handle, const void *buf, unsigned long pos, unsigned long len);`
  - `ext4_vfs_close` (function, line 47) `int ext4_vfs_close(void *handle);`
  - `ext4_vfs_fstat` (function, line 48) `int ext4_vfs_fstat(void *handle, unsigned long *size_out);`
  - `ext4_vfs_owner` (function, line 49) `int ext4_vfs_owner(void *handle, unsigned *uid, unsigned *gid);`
  - `ext4_vfs_truncate` (function, line 50) `int ext4_vfs_truncate(void *handle, unsigned long size);`
  - `first` (function, line 53) `* MBR 0x83 entry first (proven by a superblock read), then a magic * scan over 2048-aligned LBAs for superfloppy...`
  - `ext4_vfs_ops` (variable, line 58) `extern const vfs_ops_t ext4_vfs_ops;`
  - `EXT4_H` (macro, line 2) `#define EXT4_H`
  - `EXT4_NAME_MAX` (macro, line 16) `#define EXT4_NAME_MAX`
  - `EXT4_MAX_DEPTH` (macro, line 17) `#define EXT4_MAX_DEPTH`
  - `EXT4_LIST_CAP` (macro, line 18) `#define EXT4_LIST_CAP`
  - `EXT4_PATH_MAX` (macro, line 19) `#define EXT4_PATH_MAX`
- Imported by: `fs/ext4.c`, `fs/vfs.c`, `kernel/shell.c`, `tests/test_ext4.c`

## headers/fat32.h
- Doc: Read-only FAT32 loopback driver over ramdisk/MiniFS images.
- Layer: utility
- Language: h
- Symbols:
  - `fat32_handle_t` (struct, line 25)
  - `file` (function, line 6) `* * A FAT32 disk image stored as a regular file (built on the host with * mkfs.vfat, packed into minifs.bin) is...`
  - `fat32_list` (function, line 45) `int fat32_list(const char *imgpath, const char *dirpath, char names[][FAT32_NAME_MAX], int *isdir, int cap);`
  - `fat_dev_base` (function, line 54) `long fat_dev_base(void);`
  - `fat32_vfs_open` (function, line 58) `int fat32_vfs_open(const char *path, int mode, void **handle);`
  - `fat32_vfs_read` (function, line 59) `int fat32_vfs_read(void *handle, void *buf, unsigned long pos, unsigned long len);`
  - `fat32_vfs_write` (function, line 61) `int fat32_vfs_write(void *handle, const void *buf, unsigned long pos, unsigned long len);`
  - `fat32_vfs_close` (function, line 63) `int fat32_vfs_close(void *handle);`
  - `fat32_vfs_fstat` (function, line 64) `int fat32_vfs_fstat(void *handle, unsigned long *size_out);`
  - `fat32_vfs_truncate` (function, line 65) `int fat32_vfs_truncate(void *handle, unsigned long size);`
  - `fat32_vfs_ops` (variable, line 67) `extern const vfs_ops_t fat32_vfs_ops;`
  - `FAT32_H` (macro, line 2) `#define FAT32_H`
  - `FAT32_NAME_MAX` (macro, line 16) `#define FAT32_NAME_MAX`
  - `FAT32_MAX_DEPTH` (macro, line 17) `#define FAT32_MAX_DEPTH`
  - `FAT32_LIST_CAP` (macro, line 18) `#define FAT32_LIST_CAP`
  - `FAT32_CLUS_MAX` (macro, line 19) `#define FAT32_CLUS_MAX`
- Imported by: `fs/fat32.c`, `fs/vfs.c`, `kernel/shell.c`, `tests/test_fat32.c`

## headers/fdt.h
- Doc: Docstring: Flattened device tree reader (drivers/fdt.c).
- Layer: utility
- Language: h
- Symbols:
  - `dependencies` (function, line 7) `* dependencies (host test: make test-fdt). */ #ifndef FDT_H #define FDT_H /** Docstring: Largest blob accepted. */...`
  - `fdt_find_compatible` (function, line 22) `int fdt_find_compatible(const void *blob, const char *compatible, unsigned nth, unsigned reg_index, unsigned long...`
  - `fdt_find_memory` (function, line 26) `int fdt_find_memory(const void *blob, unsigned reg_index, unsigned long *base, unsigned long *size);`
  - `fdt_bootargs` (function, line 31) `unsigned fdt_bootargs(const void *blob, char *out, unsigned cap);`
  - `FDT_H` (macro, line 10) `#define FDT_H`
  - `FDT_MAX_BYTES` (macro, line 13) `#define FDT_MAX_BYTES`
- Imported by: `arch/arm64/devices.c`, `arch/arm64/main.c`, `arch/arm64/net_mmio.c`, `arch/arm64/platform.c`, `drivers/fdt.c`, `tests/test_fdt.c`

## headers/fsimg.h
- Doc: One image backend for read-only filesystem drivers.
- Layer: utility
- Language: h
- Symbols:
  - `fsimg_t` (struct, line 13)
  - `fsimg_open_file` (function, line 23) `int fsimg_open_file(const char *resolved, fsimg_t *img);`
  - `fsimg_open_dev` (function, line 27) `int fsimg_open_dev(unsigned long base_lba, unsigned long nsec, fsimg_t *img);`
  - `fsimg_read` (function, line 32) `int fsimg_read(const fsimg_t *img, unsigned long off, void *buf, unsigned long len);`
  - `fsimg_split` (function, line 40) `int fsimg_split(const char *path, char *left, unsigned llen, char *right, unsigned rlen);`
  - `FSIMG_H` (macro, line 2) `#define FSIMG_H`
- Imported by: `fs/ext4.c`, `fs/fat32.c`, `fs/fsimg.c`, `tests/test_ext4.c`, `tests/test_fat32.c`

## headers/futex.h
- Doc: Docstring: futex.h -- Fast userspace mutex sleep/wake contract.
- Layer: utility
- Language: h
- Symbols:
  - `futex_bucket_t` (struct, line 80)
  - `futex_init` (function, line 86) `void futex_init(void);`
  - `futex_wait` (function, line 87) `long futex_wait(unsigned long uaddr, int val);`
  - `futex_wake` (function, line 88) `long futex_wake(unsigned long uaddr, int n);`
  - `futex_forget` (function, line 91) `void futex_forget(int pid);`
  - `FUTEX_CLOCK_REALTIME` (function, line 96) `* FUTEX_CLOCK_REALTIME (it only selects the clock of a BITSET deadline). * Returns -1 for anything unserved...`
  - `futex_linux_cmd` (function, line 100) `int futex_linux_cmd(long op);`
  - `futex_timeout_remaining_us` (function, line 107) `long futex_timeout_remaining_us(int cmd, long sec, long nsec, unsigned long now_us);`
  - `FUTEX_H` (macro, line 2) `#define FUTEX_H`
  - `FUTEX_BUCKETS` (macro, line 51) `#define FUTEX_BUCKETS`
  - `FUTEX_BUCKET_MASK` (macro, line 52) `#define FUTEX_BUCKET_MASK`
  - `FUTEX_HASH_GOLDEN` (macro, line 53) `#define FUTEX_HASH_GOLDEN`
  - `FUTEX_OK` (macro, line 55) `#define FUTEX_OK`
  - `FUTEX_NOMATCH` (macro, line 56) `#define FUTEX_NOMATCH`
  - `FUTEX_NOPROC` (macro, line 57) `#define FUTEX_NOPROC`
  - `FUTEX_WAKE_ALL` (macro, line 58) `#define FUTEX_WAKE_ALL`
  - `LINUX_FUTEX_WAIT` (macro, line 65) `#define LINUX_FUTEX_WAIT`
  - `LINUX_FUTEX_WAKE` (macro, line 66) `#define LINUX_FUTEX_WAKE`
  - `LINUX_FUTEX_WAIT_BITSET` (macro, line 67) `#define LINUX_FUTEX_WAIT_BITSET`
  - `LINUX_FUTEX_WAKE_BITSET` (macro, line 68) `#define LINUX_FUTEX_WAKE_BITSET`
  - `LINUX_FUTEX_PRIVATE_FLAG` (macro, line 69) `#define LINUX_FUTEX_PRIVATE_FLAG`
  - `LINUX_FUTEX_CLOCK_REALTIME` (macro, line 70) `#define LINUX_FUTEX_CLOCK_REALTIME`
  - `LINUX_FUTEX_BITSET_MATCH_ANY` (macro, line 71) `#define LINUX_FUTEX_BITSET_MATCH_ANY`
  - `FUTEX_US_PER_S` (macro, line 72) `#define FUTEX_US_PER_S`
  - `FUTEX_NS_PER_US` (macro, line 73) `#define FUTEX_NS_PER_US`
  - `FUTEX_NS_PER_S` (macro, line 74) `#define FUTEX_NS_PER_S`
  - `FUTEX_TIMEOUT_INVALID` (macro, line 77) `#define FUTEX_TIMEOUT_INVALID`
  - `FUTEX_TIMEOUT_FOREVER` (macro, line 78) `#define FUTEX_TIMEOUT_FOREVER`
- Depends on: `headers/sched.h`, `headers/spinlock.h`, `headers/sync.h`
- Imported by: `arch/arm64/clone.c`, `kernel/futex.c`, `kernel/sched.c`, `kernel/syscalls.c`, `tests/test_futex.c`

## headers/httpd.h
- Doc: Docstring: httpd.h -- Minimal static HTTP/1.0 server contract.
- Layer: presentation
- Language: h
- Symbols:
  - `httpd_ctype` (function, line 28) `static inline const char *httpd_ctype(const char *path)`
  - `httpd_header` (function, line 121) `static inline int httpd_header(int code, const char *reason,
        const char *ctype, unsigned ...`
  - `HTTPD_H` (macro, line 15) `#define HTTPD_H`
  - `HTTPD_MAX_PATH` (macro, line 17) `#define HTTPD_MAX_PATH`
  - `HTTPD_MAX_REQ` (macro, line 18) `#define HTTPD_MAX_REQ`
  - `HTTPD_HEAD_MAX` (macro, line 19) `#define HTTPD_HEAD_MAX`
  - `HTTPD_ERR_BOUND` (macro, line 21) `#define HTTPD_ERR_BOUND`
  - `HTTPD_ERR_METHOD` (macro, line 22) `#define HTTPD_ERR_METHOD`
  - `HTTPD_ERR_PATH` (macro, line 23) `#define HTTPD_ERR_PATH`
  - `HTTPD_ERR_VERSION` (macro, line 24) `#define HTTPD_ERR_VERSION`
- Imported by: `kernel/shell.c`, `tests/test_httpd.c`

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
- Imported by: `arch/arm64/absent.c`, `drivers/block.c`, `drivers/ide.c`, `fs/minifs.c`, `kernel.c`, `kernel/mm/swap.c`, `kernel/syscalls.c`


Next: [KB_headers_p2.md](KB_headers_p2.md)
