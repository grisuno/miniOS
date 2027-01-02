# Subsystem: kernel (page 1 of 6)
Pages: [KB_kernel.md](KB_kernel.md), [KB_kernel_p2.md](KB_kernel_p2.md), [KB_kernel_p3.md](KB_kernel_p3.md), [KB_kernel_p4.md](KB_kernel_p4.md), [KB_kernel_p5.md](KB_kernel_p5.md), [KB_kernel_p6.md](KB_kernel_p6.md)

## kernel/abi.c
- Doc: Docstring: kernel/abi.c -- Boot-time ABI manifest gate.
- Layer: utility
- Language: c
- Symbols:
  - `abi_parse_num` (function, line 20) `static int abi_parse_num(const char **pp, const char *end, unsigned long *out)`
  - `abi_verify` (function, line 38) `int abi_verify(const char *text, long version, unsigned long checksum)`
  - `abi_check_manifest` (function, line 74) `int abi_check_manifest(void)`
- Depends on: `headers/abi.h`

## kernel/acpi.c
- Doc: Docstring: Pure ACPI table parser (contract in headers/acpi.h).
- Layer: utility
- Language: c
- Symbols:
  - `rd16` (function, line 69) `static uint16_t rd16(const uint8_t *p)`
  - `rd32` (function, line 73) `static uint32_t rd32(const uint8_t *p)`
  - `rd64` (function, line 78) `static uint64_t rd64(const uint8_t *p)`
  - `bytes_eq` (function, line 83) `static int bytes_eq(const uint8_t *a, const char *b, uint32_t n)`
  - `acpi_checksum` (function, line 90) `uint8_t acpi_checksum(const void *p, uint32_t len)`
  - `acpi_rsdp_valid` (function, line 98) `int acpi_rsdp_valid(const void *p, uint32_t avail)`
  - `acpi_rsdp_scan` (function, line 111) `long acpi_rsdp_scan(const void *buf, uint32_t len)`
  - `aml_slp_elem` (function, line 124) `static int aml_slp_elem(const uint8_t *aml, uint32_t len, uint32_t *pos,
                        ...`
  - `acpi_s5_from_aml` (function, line 150) `int acpi_s5_from_aml(const uint8_t *aml, uint32_t len,
                     uint8_t *typa, uint8_...`
  - `acpi_pm1_sleep_value` (function, line 183) `uint16_t acpi_pm1_sleep_value(uint16_t cur, uint8_t typ)`
  - `table_view` (function, line 193) `static const uint8_t *table_view(uint64_t phys, acpi_view_fn view, void *ctx,
                   ...`
  - `add_cpu` (function, line 212) `static void add_cpu(acpi_info_t *out, uint32_t apic_id, uint32_t uid,
                    uint32_...`
  - `parse_madt` (function, line 229) `static void parse_madt(const uint8_t *t, uint32_t len, acpi_info_t *out)`
  - `fadt_port` (function, line 278) `static uint32_t fadt_port(const uint8_t *t, uint32_t len, uint32_t off32,
                       ...`
  - `parse_fadt` (function, line 290) `static void parse_fadt(const uint8_t *t, uint32_t len, acpi_info_t *out)`
  - `note_table` (function, line 320) `static void note_table(acpi_info_t *out, const uint8_t *sig)`
  - `acpi_parse` (function, line 329) `int acpi_parse(uint64_t rsdp_phys, acpi_view_fn view, void *ctx,
               acpi_info_t *out)`
  - `ACPI_RSDP_SIG` (macro, line 11) `#define ACPI_RSDP_SIG`
  - `ACPI_RSDP_SIG_LEN` (macro, line 12) `#define ACPI_RSDP_SIG_LEN`
  - `ACPI_RSDP_REV_OFF` (macro, line 13) `#define ACPI_RSDP_REV_OFF`
  - `ACPI_RSDP_OEM_OFF` (macro, line 14) `#define ACPI_RSDP_OEM_OFF`
  - `ACPI_RSDP_RSDT_OFF` (macro, line 15) `#define ACPI_RSDP_RSDT_OFF`
  - `ACPI_RSDP_LEN_OFF` (macro, line 16) `#define ACPI_RSDP_LEN_OFF`
  - `ACPI_RSDP_XSDT_OFF` (macro, line 17) `#define ACPI_RSDP_XSDT_OFF`
  - `ACPI_RSDP_REV2` (macro, line 18) `#define ACPI_RSDP_REV2`
  - `ACPI_HDR_LEN_OFF` (macro, line 20) `#define ACPI_HDR_LEN_OFF`
  - `ACPI_RSDT_ENTRY_LEN` (macro, line 21) `#define ACPI_RSDT_ENTRY_LEN`
  - `ACPI_XSDT_ENTRY_LEN` (macro, line 22) `#define ACPI_XSDT_ENTRY_LEN`
  - `ACPI_MADT_LAPIC_OFF` (macro, line 24) `#define ACPI_MADT_LAPIC_OFF`
  - `ACPI_MADT_FLAGS_OFF` (macro, line 25) `#define ACPI_MADT_FLAGS_OFF`
  - `ACPI_MADT_ENTRIES_OFF` (macro, line 26) `#define ACPI_MADT_ENTRIES_OFF`
  - `ACPI_MADT_ENTRY_HDR` (macro, line 27) `#define ACPI_MADT_ENTRY_HDR`
  - `ACPI_MADT_LAPIC` (macro, line 28) `#define ACPI_MADT_LAPIC`
  - `ACPI_MADT_IOAPIC` (macro, line 29) `#define ACPI_MADT_IOAPIC`
  - `ACPI_MADT_ISO` (macro, line 30) `#define ACPI_MADT_ISO`
  - `ACPI_MADT_LAPIC_OVR` (macro, line 31) `#define ACPI_MADT_LAPIC_OVR`
  - `ACPI_MADT_X2APIC` (macro, line 32) `#define ACPI_MADT_X2APIC`
  - `ACPI_MADT_LAPIC_LEN` (macro, line 33) `#define ACPI_MADT_LAPIC_LEN`
  - `ACPI_MADT_IOAPIC_LEN` (macro, line 34) `#define ACPI_MADT_IOAPIC_LEN`
  - `ACPI_MADT_ISO_LEN` (macro, line 35) `#define ACPI_MADT_ISO_LEN`
  - `ACPI_MADT_LAPIC_OVR_LEN` (macro, line 36) `#define ACPI_MADT_LAPIC_OVR_LEN`
  - `ACPI_MADT_X2APIC_LEN` (macro, line 37) `#define ACPI_MADT_X2APIC_LEN`
  - `ACPI_FADT_DSDT_OFF` (macro, line 39) `#define ACPI_FADT_DSDT_OFF`
  - `ACPI_FADT_SMI_CMD_OFF` (macro, line 40) `#define ACPI_FADT_SMI_CMD_OFF`
  - `ACPI_FADT_ENABLE_OFF` (macro, line 41) `#define ACPI_FADT_ENABLE_OFF`
  - `ACPI_FADT_PM1A_EVT_OFF` (macro, line 42) `#define ACPI_FADT_PM1A_EVT_OFF`
  - `ACPI_FADT_PM1A_CNT_OFF` (macro, line 43) `#define ACPI_FADT_PM1A_CNT_OFF`
  - `ACPI_FADT_PM1B_CNT_OFF` (macro, line 44) `#define ACPI_FADT_PM1B_CNT_OFF`
  - `ACPI_FADT_PM1_EVT_LEN_OFF` (macro, line 45) `#define ACPI_FADT_PM1_EVT_LEN_OFF`
  - `ACPI_FADT_BOOT_ARCH_OFF` (macro, line 46) `#define ACPI_FADT_BOOT_ARCH_OFF`
  - `ACPI_FADT_FLAGS_OFF` (macro, line 47) `#define ACPI_FADT_FLAGS_OFF`
  - `ACPI_FADT_RESET_REG_OFF` (macro, line 48) `#define ACPI_FADT_RESET_REG_OFF`
  - `ACPI_FADT_RESET_VAL_OFF` (macro, line 49) `#define ACPI_FADT_RESET_VAL_OFF`
  - `ACPI_FADT_X_DSDT_OFF` (macro, line 50) `#define ACPI_FADT_X_DSDT_OFF`
  - `ACPI_FADT_X_PM1A_CNT_OFF` (macro, line 51) `#define ACPI_FADT_X_PM1A_CNT_OFF`
  - `ACPI_FADT_X_PM1B_CNT_OFF` (macro, line 52) `#define ACPI_FADT_X_PM1B_CNT_OFF`
  - `ACPI_GAS_LEN` (macro, line 53) `#define ACPI_GAS_LEN`
  - `ACPI_GAS_ADDR_OFF` (macro, line 54) `#define ACPI_GAS_ADDR_OFF`
  - `AML_NAME_OP` (macro, line 56) `#define AML_NAME_OP`
  - `AML_ROOT_PREFIX` (macro, line 57) `#define AML_ROOT_PREFIX`
  - `AML_PACKAGE_OP` (macro, line 58) `#define AML_PACKAGE_OP`
  - `AML_ZERO_OP` (macro, line 59) `#define AML_ZERO_OP`
  - `AML_ONE_OP` (macro, line 60) `#define AML_ONE_OP`
  - `AML_BYTE_PREFIX` (macro, line 61) `#define AML_BYTE_PREFIX`
  - `AML_WORD_PREFIX` (macro, line 62) `#define AML_WORD_PREFIX`
  - `AML_DWORD_PREFIX` (macro, line 63) `#define AML_DWORD_PREFIX`
  - `AML_PKGLEN_BYTES_SHIFT` (macro, line 64) `#define AML_PKGLEN_BYTES_SHIFT`
  - `AML_PKGLEN_BYTES_MASK` (macro, line 65) `#define AML_PKGLEN_BYTES_MASK`
  - `AML_S5_NAME` (macro, line 66) `#define AML_S5_NAME`
- Depends on: `headers/acpi.h`

## kernel/acpi_hw.c
- Doc: Docstring: ACPI platform glue (contract in headers/acpi_hw.h).
- Layer: utility
- Language: c
- Symbols:
  - `acpi_window_t` (struct, line 39)
  - `acpi_kernel_view` (function, line 51) `static const void *acpi_kernel_view(uint64_t phys, uint32_t len, void *ctx)`
  - `acpi_scan_low` (function, line 79) `static unsigned long acpi_scan_low(unsigned long start, unsigned long end)`
  - `acpi_locate_rsdp` (function, line 89) `static unsigned long acpi_locate_rsdp(void)`
  - `acpi_init` (function, line 116) `int acpi_init(void)`
  - `acpi_platform` (function, line 129) `const acpi_info_t *acpi_platform(void)`
  - `acpi_wait_ms` (function, line 134) `static void acpi_wait_ms(unsigned long ms)`
  - `acpi_enter_acpi_mode` (function, line 142) `static int acpi_enter_acpi_mode(const acpi_info_t *a)`
  - `acpi_pm1_sleep` (function, line 158) `static void acpi_pm1_sleep(unsigned port, unsigned typ)`
  - `acpi_poweroff` (function, line 164) `int acpi_poweroff(void)`
  - `acpi_reset` (function, line 178) `int acpi_reset(void)`
  - `platform_poweroff` (function, line 195) `void platform_poweroff(void)`
  - `platform_reboot` (function, line 203) `void platform_reboot(void)`
  - `__attribute__` (function, line 216) `struct __attribute__((packed))`
  - `acpi_report` (function, line 223) `void acpi_report(void)`
  - `map` (function, line 16) `* identity map (PDPT slot 0);`
  - `ACPI_IDENTITY_LIMIT` (macro, line 17) `#define ACPI_IDENTITY_LIMIT`
  - `ACPI_PAGE_MASK` (macro, line 18) `#define ACPI_PAGE_MASK`
  - `ACPI_WINDOW_BYTES` (macro, line 19) `#define ACPI_WINDOW_BYTES`
  - `ACPI_MAX_WINDOWS` (macro, line 20) `#define ACPI_MAX_WINDOWS`
  - `ACPI_ENABLE_WAIT_MS` (macro, line 21) `#define ACPI_ENABLE_WAIT_MS`
  - `ACPI_SLEEP_WAIT_MS` (macro, line 22) `#define ACPI_SLEEP_WAIT_MS`
  - `ACPI_RESET_WAIT_MS` (macro, line 23) `#define ACPI_RESET_WAIT_MS`
  - `ACPI_PORT_MAX` (macro, line 24) `#define ACPI_PORT_MAX`
  - `PCI_RESET_PORT` (macro, line 26) `#define PCI_RESET_PORT`
  - `PCI_RESET_SOFT` (macro, line 27) `#define PCI_RESET_SOFT`
  - `PCI_RESET_HARD` (macro, line 28) `#define PCI_RESET_HARD`
  - `KBC_STATUS_PORT` (macro, line 29) `#define KBC_STATUS_PORT`
  - `KBC_STATUS_IBF` (macro, line 30) `#define KBC_STATUS_IBF`
  - `KBC_CMD_PULSE_RESET` (macro, line 31) `#define KBC_CMD_PULSE_RESET`
  - `KBC_DRAIN_SPINS` (macro, line 32) `#define KBC_DRAIN_SPINS`
  - `QEMU_PM1A_CNT_PORT` (macro, line 33) `#define QEMU_PM1A_CNT_PORT`
  - `QEMU_SLP_EN_S5` (macro, line 34) `#define QEMU_SLP_EN_S5`
- Depends on: `headers/acpi.h`, `headers/acpi_hw.h`, `headers/arch/x86/boot/bootdefs.h`

## kernel/batch.c
- Doc: Docstring: kernel/batch.c -- Ordered batch executor.
- Layer: utility
- Language: c
- Symbols:
  - `batch_exec` (function, line 19) `long batch_exec(const batch_op_t *ops, long *results, int count,
                int *completed, ...`
- Depends on: `headers/batch.h`

## kernel/clip.c
- Doc: Docstring: kernel/clip.c -- Shared text clipboard.
- Layer: utility
- Language: c
- Symbols:
  - `clip_set` (function, line 25) `int clip_set(const char *data, unsigned long len)`
  - `clip_clear` (function, line 48) `void clip_clear(void)`
  - `clip_len_get` (function, line 55) `int clip_len_get(void)`
  - `CLIP_MAX` (macro, line 17) `#define CLIP_MAX`

## kernel/console.c
- Doc: Execution-context output: text console, capture, libc names.
- Layer: utility
- Language: c
- Symbols:
  - `vga_get_x` (function, line 19) `int vga_get_x(void)`
  - `vga_get_y` (function, line 20) `int vga_get_y(void)`
  - `vga_set_xy` (function, line 21) `void vga_set_xy(int x, int y)`
  - `vga_get_color` (function, line 22) `char vga_get_color(void)`
  - `vga_offset` (function, line 24) `static inline unsigned vga_offset(int x, int y)`
  - `vga_clear` (function, line 26) `void vga_clear(void)`
  - `vga_set_cursor` (function, line 37) `void vga_set_cursor(int x, int y)`
  - `vga_scroll` (function, line 42) `void vga_scroll(void)`
  - `vga_newline` (function, line 61) `void vga_newline(void)`
  - `vga_cursor_enable` (function, line 67) `void vga_cursor_enable(int on)`
  - `vga_raw_space` (function, line 71) `static void vga_raw_space(void)`
  - `redir_grow` (function, line 93) `static int redir_grow(void)`
  - `redirect_active` (function, line 103) `int redirect_active(void)`
  - `redirect_putc` (function, line 105) `static int redirect_putc(char c)`
  - `redirect_suspend` (function, line 112) `int redirect_suspend(void)`
  - `redirect_resume` (function, line 118) `void redirect_resume(int was)`
  - `redirect_begin` (function, line 122) `int redirect_begin(void)`
  - `redirect_commit` (function, line 130) `int redirect_commit(const char *path, int append_mode)`
  - `redirect_pending` (function, line 168) `unsigned long redirect_pending(void)`
  - `redirect_take_into` (function, line 179) `unsigned long redirect_take_into(char *dst, unsigned long cap,
        unsigned long *len_out)`
  - `redirect_discard` (function, line 199) `void redirect_discard(void)`
  - `console_turn_begin` (function, line 212) `void console_turn_begin(console_turn_t *turn)`
  - `console_turn_end` (function, line 222) `void console_turn_end(const console_turn_t *turn)`
  - `vga_line_feed` (function, line 235) `static void vga_line_feed(void)`
  - `console_flush` (function, line 244) `void console_flush(int now)`
  - `vga_putc` (function, line 253) `void vga_putc(char c)`
  - `vga_puts` (function, line 299) `void vga_puts(const char *s)`
  - `register_libc_symbols` (function, line 303) `void register_libc_symbols(void)`
  - `XXH_STATIC_LINKING_ONLY` (macro, line 4) `#define XXH_STATIC_LINKING_ONLY`
  - `REDIR_INITIAL_CAP` (macro, line 79) `#define REDIR_INITIAL_CAP`
  - `REDIR_MAX_BYTES` (macro, line 80) `#define REDIR_MAX_BYTES`
  - `CONSOLE_TURN_SPINS` (macro, line 210) `#define CONSOLE_TURN_SPINS`
  - `VGA_LINE_MAX` (macro, line 230) `#define VGA_LINE_MAX`
- Depends on: `headers/sched.h`, `headers/syscalls_desktop.h`, `headers/vga_fb.h`

## kernel/console_in.c
- Doc: Docstring: Console input device (kernel/console_in.c).
- Layer: utility
- Language: c
- Symbols:
  - `console_stdin_push` (function, line 35) `int console_stdin_push(const char *data, unsigned long len)`
  - `console_stdin_clear` (function, line 49) `void console_stdin_clear(void)`
  - `console_stdin_active` (function, line 59) `int console_stdin_active(void)`
  - `pb_empty` (function, line 63) `static int pb_empty(void)`
  - `pb_count` (function, line 64) `static int pb_count(void)`
  - `pb_push_back` (function, line 65) `static void pb_push_back(unsigned char c)`
  - `pb_push_front` (function, line 70) `static void pb_push_front(unsigned char c)`
  - `pb_pop` (function, line 75) `static int pb_pop(void)`
  - `pb_peek` (function, line 81) `static int pb_peek(void)`
  - `console_ungetc` (function, line 88) `void console_ungetc(unsigned char c)`
  - `console_poll_usb` (function, line 96) `static void console_poll_usb(void)`
  - `console_ps2_live` (function, line 109) `static int console_ps2_live(void)`
  - `console_input_pending` (function, line 119) `int console_input_pending(void)`
  - `raw_try_getc` (function, line 156) `static int raw_try_getc(void)`
  - `ESC` (function, line 174) `* The bound keeps a bare ESC (never completed into a sequence) from
 * hanging the reader. */
#de...`
  - `consume_page_after_esc` (function, line 195) `static int consume_page_after_esc(void)`
  - `console_history_page` (function, line 221) `void console_history_page(int dir)`
  - `console_getc` (function, line 234) `int console_getc(void)`
  - `console_tty_read` (function, line 265) `long console_tty_read(char *buf, unsigned cnt)`
  - `console_peek` (function, line 299) `int console_peek(void)`
  - `console_raw_try` (function, line 312) `int console_raw_try(void)`
  - `console_raw_get` (function, line 316) `int console_raw_get(void)`
  - `console_job_try` (function, line 323) `int console_job_try(void)`
  - `console_job_get` (function, line 333) `int console_job_get(void)`
  - `scrollback_render` (function, line 349) `static void scrollback_render(int voff, int total, const unsigned char *saved)`
  - `sb_next` (function, line 377) `static int sb_next(void)`
  - `scrollback_view` (function, line 387) `static void scrollback_view(int initial_dir)`
  - `PB_LEN` (macro, line 21) `#define PB_LEN`
  - `MAX_SEQ_POLL` (macro, line 176) `#define MAX_SEQ_POLL`
  - `SB_LEN` (macro, line 347) `#define SB_LEN`
  - `SB_PGUP` (macro, line 370) `#define SB_PGUP`
  - `SB_PGDN` (macro, line 371) `#define SB_PGDN`
  - `SB_EXIT` (macro, line 372) `#define SB_EXIT`
- Depends on: `headers/drivers/kbd.h`, `headers/drivers/usbhid.h`, `headers/drivers/xhci.h`, `headers/kernel/console_in.h`, `headers/pipe.h`, `headers/sched.h`, `headers/settings.h`, `headers/tty.h`, `headers/vga_fb.h`

## kernel/cred.c
- Doc: Docstring: cred.c -- Unix credential transitions shared by the syscall
- Layer: utility
- Language: c
- Symbols:
  - `cred_root` (function, line 11) `void cred_root(cred_t *c)`
  - `cred_is_root` (function, line 23) `int cred_is_root(const cred_t *c)`
  - `cred_setgroups` (function, line 27) `int cred_setgroups(cred_t *c, uint32_t n, const uint32_t *list)`
  - `cred_in_group` (function, line 39) `int cred_in_group(const cred_t *c, uint32_t gid)`
  - `cred_setuid` (function, line 47) `int cred_setuid(cred_t *c, uint32_t uid)`
  - `cred_setgid` (function, line 63) `int cred_setgid(cred_t *c, uint32_t gid)`
  - `cred_setreuid` (function, line 79) `int cred_setreuid(cred_t *c, uint32_t ruid, uint32_t euid)`
  - `cred_setregid` (function, line 92) `int cred_setregid(cred_t *c, uint32_t rgid, uint32_t egid)`
  - `cred_setresuid` (function, line 105) `int cred_setresuid(cred_t *c, uint32_t ruid, uint32_t euid, uint32_t suid)`
  - `cred_setresgid` (function, line 121) `int cred_setresgid(cred_t *c, uint32_t rgid, uint32_t egid, uint32_t sgid)`
  - `cred_setfsuid` (function, line 137) `uint32_t cred_setfsuid(cred_t *c, uint32_t uid)`
  - `cred_setfsgid` (function, line 144) `uint32_t cred_setfsgid(cred_t *c, uint32_t gid)`
  - `cred_apply` (function, line 151) `int cred_apply(cred_t *c, cred_op_t op, uint32_t a, uint32_t b, uint32_t d,
               uint32...`
  - `cred_exec` (function, line 175) `void cred_exec(cred_t *c, uint32_t file_uid, uint32_t file_gid,
               int setuid_bit, in...`
- Depends on: `headers/cred.h`

## kernel/cvm_host.c
- Doc: kout_sink: Output sink for kformat: a stream (FILE*) or a bounded buffer.
- Layer: utility
- Language: c
- Symbols:
  - `kout_sink` (struct, line 413)
  - `bx_range_ok` (function, line 30) `static int bx_range_ok(const CvmState *vm, uint64_t a, size_t s)`
  - `bx_str_ok` (function, line 53) `static int bx_str_ok(const CvmState *vm, uint64_t a, size_t maxlen)`
  - `n_bx_kbd` (function, line 61) `static int64_t n_bx_kbd(void *vm, int ac, uint64_t *av)`
  - `n_bx_kbd_raw` (function, line 66) `static int64_t n_bx_kbd_raw(void *vm, int ac, uint64_t *av)`
  - `n_bx_time` (function, line 71) `static int64_t n_bx_time(void *vm, int ac, uint64_t *av)`
  - `n_bx_vga_mode` (function, line 91) `static int64_t n_bx_vga_mode(void *vm, int ac, uint64_t *av)`
  - `n_bx_gfx_present` (function, line 96) `static int64_t n_bx_gfx_present(void *vm, int ac, uint64_t *av)`
  - `n_bx_gfx_zoom` (function, line 101) `static int64_t n_bx_gfx_zoom(void *vm, int ac, uint64_t *av)`
  - `n_bx_gfx_palette` (function, line 106) `static int64_t n_bx_gfx_palette(void *vm, int ac, uint64_t *av)`
  - `n_bx_gfx_blit` (function, line 112) `static int64_t n_bx_gfx_blit(void *vm, int ac, uint64_t *av)`
  - `n_bx_gfx_title` (function, line 120) `static int64_t n_bx_gfx_title(void *vm, int ac, uint64_t *av)`
  - `n_bx_pcspk_init` (function, line 131) `static int64_t n_bx_pcspk_init(void *vm, int ac, uint64_t *av)`
  - `n_bx_pcspk_tone` (function, line 137) `static int64_t n_bx_pcspk_tone(void *vm, int ac, uint64_t *av)`
  - `n_bx_pcspk_vol` (function, line 143) `static int64_t n_bx_pcspk_vol(void *vm, int ac, uint64_t *av)`
  - `n_strlen` (function, line 148) `static int64_t n_strlen(void *vm, int ac, uint64_t *av)`
  - `n_strcmp` (function, line 154) `static int64_t n_strcmp(void *vm, int ac, uint64_t *av)`
  - `n_strncmp` (function, line 160) `static int64_t n_strncmp(void *vm, int ac, uint64_t *av)`
  - `n_strcpy` (function, line 167) `static int64_t n_strcpy(void *vm, int ac, uint64_t *av)`
  - `n_strncpy` (function, line 173) `static int64_t n_strncpy(void *vm, int ac, uint64_t *av)`
  - `n_memcpy` (function, line 180) `static int64_t n_memcpy(void *vm, int ac, uint64_t *av)`
  - `n_memset` (function, line 187) `static int64_t n_memset(void *vm, int ac, uint64_t *av)`
  - `n_memmove` (function, line 193) `static int64_t n_memmove(void *vm, int ac, uint64_t *av)`
  - `n_memcmp` (function, line 200) `static int64_t n_memcmp(void *vm, int ac, uint64_t *av)`
  - `n_strchr` (function, line 207) `static int64_t n_strchr(void *vm, int ac, uint64_t *av)`
  - `n_strstr` (function, line 213) `static int64_t n_strstr(void *vm, int ac, uint64_t *av)`
  - `n_malloc` (function, line 220) `static int64_t n_malloc(void *vm, int ac, uint64_t *av)`
  - `n_free` (function, line 225) `static int64_t n_free(void *vm, int ac, uint64_t *av)`
  - `n_calloc` (function, line 230) `static int64_t n_calloc(void *vm, int ac, uint64_t *av)`
  - `n_realloc` (function, line 238) `static int64_t n_realloc(void *vm, int ac, uint64_t *av)`
  - `n_exit` (function, line 246) `static int64_t n_exit(void *vm, int ac, uint64_t *av)`
  - `n_fopen` (function, line 253) `static int64_t n_fopen(void *vm, int ac, uint64_t *av)`
  - `n_fclose` (function, line 260) `static int64_t n_fclose(void *vm, int ac, uint64_t *av)`
  - `n_fread` (function, line 266) `static int64_t n_fread(void *vm, int ac, uint64_t *av)`
  - `n_fwrite` (function, line 273) `static int64_t n_fwrite(void *vm, int ac, uint64_t *av)`
  - `n_fseek` (function, line 280) `static int64_t n_fseek(void *vm, int ac, uint64_t *av)`
  - `n_ftell` (function, line 286) `static int64_t n_ftell(void *vm, int ac, uint64_t *av)`
  - `n_rewind` (function, line 292) `static int64_t n_rewind(void *vm, int ac, uint64_t *av)`
  - `n_fputs` (function, line 299) `static int64_t n_fputs(void *vm, int ac, uint64_t *av)`
  - `n_fputc` (function, line 305) `static int64_t n_fputc(void *vm, int ac, uint64_t *av)`
  - `n_fgetc` (function, line 311) `static int64_t n_fgetc(void *vm, int ac, uint64_t *av)`
  - `n_ungetc` (function, line 317) `static int64_t n_ungetc(void *vm, int ac, uint64_t *av)`
  - `n_fflush` (function, line 323) `static int64_t n_fflush(void *vm, int ac, uint64_t *av)`
  - `n_putchar` (function, line 329) `static int64_t n_putchar(void *vm, int ac, uint64_t *av)`
  - `n_write` (function, line 336) `static int64_t n_write(void *vm, int ac, uint64_t *av)`
  - `n_read` (function, line 345) `static int64_t n_read(void *vm, int ac, uint64_t *av)`
  - `n_puts` (function, line 360) `static int64_t n_puts(void *vm, int ac, uint64_t *av)`
  - `n_atol` (function, line 368) `static int64_t n_atol(void *vm, int ac, uint64_t *av)`
  - `n_strtol` (function, line 381) `static int64_t n_strtol(void *vm, int ac, uint64_t *av)`
  - `n_stderr_addr` (function, line 394) `static int64_t n_stderr_addr(void *vm, int ac, uint64_t *av)`
  - `n_stdout_addr` (function, line 399) `static int64_t n_stdout_addr(void *vm, int ac, uint64_t *av)`
  - `n_stdin_addr` (function, line 404) `static int64_t n_stdin_addr(void *vm, int ac, uint64_t *av)`
  - `kout_char` (function, line 420) `static void kout_char(void *ctx, char c)`
  - `kout_uint` (function, line 432) `static void kout_uint(void *ctx, unsigned long long v, int base, int upper)`
  - `kformat` (function, line 445) `static void kformat(void *ctx, const char *fmt, uint64_t *argv, int argc)`
  - `n_fprintf` (function, line 522) `static int64_t n_fprintf(void *vm, int ac, uint64_t *av)`
  - `n_printf` (function, line 535) `static int64_t n_printf(void *vm, int ac, uint64_t *av)`
  - `n_sprintf` (function, line 550) `static int64_t n_sprintf(void *vm, int ac, uint64_t *av)`
  - `register_host_natives` (function, line 584) `static void register_host_natives(CvmState *vm)`
  - `cvm_main` (function, line 642) `int cvm_main(int argc, char **argv)`
  - `sys_minios_kbd` (function, line 19) `extern long sys_minios_kbd(long a1, long a2, long a3, long a4, long a5, long a6);`
  - `sys_minios_kbd_raw` (function, line 20) `extern long sys_minios_kbd_raw(long a1, long a2, long a3, long a4, long a5, long a6);`
  - `sys_minios_vga_mode` (function, line 21) `extern long sys_minios_vga_mode(long a1, long a2, long a3, long a4, long a5, long a6);`
  - `sys_minios_gfx_present` (function, line 22) `extern long sys_minios_gfx_present(long a1, long a2, long a3, long a4, long a5, long a6);`
  - `sys_minios_gfx_zoom` (function, line 23) `extern long sys_minios_gfx_zoom(long a1, long a2, long a3, long a4, long a5, long a6);`
  - `sys_minios_pcspk_vol` (function, line 24) `extern long sys_minios_pcspk_vol(long a1, long a2, long a3, long a4, long a5, long a6);`
  - `pcspk_init` (function, line 25) `extern void pcspk_init(void);`
  - `pcspk_tone` (function, line 26) `extern void pcspk_tone(unsigned freq);`
  - `vga_fb_set_gfx_palette` (function, line 27) `extern void vga_fb_set_gfx_palette(const unsigned char *pal);`
  - `gfx_win_title` (variable, line 28) `extern const char *gfx_win_title;`
- Depends on: `headers/arch/cpu_ops.h`, `progs/minios_abi.h`

## kernel/ed25519.c
- Doc: Docstring: kernel/ed25519.c -- Ed25519 signature verification.
- Layer: utility
- Language: c
- Symbols:
  - `ed_fe` (struct, line 28)
  - `ed_ge` (struct, line 32)
  - `ed_u64` (type_alias, line 23) `typedef unsigned long long ed_u64;`
  - `ed_rotr` (function, line 84) `static ed_u64 ed_rotr(ed_u64 x, unsigned n)`
  - `ed_sha_block` (function, line 89) `static void ed_sha_block(ed_sha *c, const unsigned char *p)`
  - `ed_sha512_init` (function, line 147) `void ed_sha512_init(ed_sha *c)`
  - `ed_sha512_update` (function, line 162) `void ed_sha512_update(ed_sha *c, const unsigned char *data, unsigned long len)`
  - `ed_sha512_final` (function, line 188) `void ed_sha512_final(ed_sha *c, unsigned char out[64])`
  - `ed_fe_copy` (function, line 214) `static void ed_fe_copy(ed_fe *r, const ed_fe *a)`
  - `ed_fe_zero` (function, line 222) `static void ed_fe_zero(ed_fe *r)`
  - `ed_fe_one` (function, line 230) `static void ed_fe_one(ed_fe *r)`
  - `ed_fe_cmov` (function, line 238) `static void ed_fe_cmov(ed_fe *r, const ed_fe *b, unsigned flag)`
  - `ed_fe_ge` (function, line 247) `static unsigned ed_fe_ge(const ed_fe *a, const ed_fe *b)`
  - `ed_fe_rawsub` (function, line 258) `static void ed_fe_rawsub(ed_fe *r, const ed_fe *a, const ed_fe *b)`
  - `ed_fe_add` (function, line 280) `static void ed_fe_add(ed_fe *r, const ed_fe *a, const ed_fe *b)`
  - `ed_fe_sub` (function, line 302) `static void ed_fe_sub(ed_fe *r, const ed_fe *a, const ed_fe *b)`
  - `ed_fe_fold` (function, line 344) `static void ed_fe_fold(ed_fe *r, ed_u64 w[8])`
  - `ed_fe_mul` (function, line 387) `static void ed_fe_mul(ed_fe *r, const ed_fe *a, const ed_fe *b)`
  - `ed_fe_sq` (function, line 416) `static void ed_fe_sq(ed_fe *r, const ed_fe *a)`
  - `ed_fe_pow` (function, line 421) `static void ed_fe_pow(ed_fe *r, const ed_fe *a, const unsigned char *bits, unsigned nbits)`
  - `ed_fe_inv` (function, line 438) `static void ed_fe_inv(ed_fe *r, const ed_fe *a)`
  - `ed_fe_frombytes` (function, line 449) `static void ed_fe_frombytes(ed_fe *r, const unsigned char b[32])`
  - `ed_fe_tobytes` (function, line 461) `static void ed_fe_tobytes(unsigned char b[32], const ed_fe *a)`
  - `ed_fe_eq` (function, line 470) `static unsigned ed_fe_eq(const ed_fe *a, const ed_fe *b)`
  - `ed_bytes_lt_q` (function, line 477) `static unsigned ed_bytes_lt_q(const unsigned char b[32])`
  - `ed_scalar_lt_l` (function, line 495) `static unsigned ed_scalar_lt_l(const unsigned char b[32])`
  - `ed_rem_sub` (function, line 517) `static void ed_rem_sub(ed_u64 r[5], const ed_u64 a[5], const ed_u64 b[5])`
  - `ed_rem_ge` (function, line 545) `static unsigned ed_rem_ge(const ed_u64 a[5], const ed_u64 b[5])`
  - `ed_mod_l` (function, line 557) `static void ed_mod_l(ed_fe *r, const unsigned char h[64])`
  - `ed_ge_copy` (function, line 596) `static void ed_ge_copy(ed_ge *r, const ed_ge *a)`
  - `ed_ge_cmov` (function, line 604) `static void ed_ge_cmov(ed_ge *r, const ed_ge *b, unsigned flag)`
  - `ed_ge_add` (function, line 612) `static void ed_ge_add(ed_ge *r, const ed_ge *p, const ed_ge *q, const ed_fe *d2)`
  - `ed_ge_double` (function, line 644) `static void ed_ge_double(ed_ge *r, const ed_ge *p)`
  - `ed_ge_scalarmult` (function, line 686) `static void ed_ge_scalarmult(ed_ge *r, const ed_ge *p, const unsigned char s[32],
               ...`
  - `ed_curve_d` (function, line 706) `static void ed_curve_d(ed_fe *d)`
  - `ed25519_verify` (function, line 810) `int ed25519_verify(const unsigned char sig[64], const unsigned char *msg,
                   unsi...`
- Depends on: `headers/sign.h`

## kernel/editor.c
- Doc: edit_list: List a (possibly empty) range [start, end], both 1-based inclusive.
- Layer: utility
- Language: c
- Symbols:
  - `EditLine` (struct, line 24)
  - `EditBuf` (struct, line 29)
  - `edit_alloc` (function, line 38) `static EditBuf *edit_alloc(const char *fname)`
  - `edit_free` (function, line 55) `static void edit_free(EditBuf *e)`
  - `edit_load` (function, line 61) `static int edit_load(EditBuf *e)`
  - `edit_save` (function, line 99) `static int edit_save(EditBuf *e)`
  - `edit_print` (function, line 113) `static void edit_print(EditBuf *e, int idx)`
  - `edit_list` (function, line 123) `static void edit_list(EditBuf *e, int start, int end)`
  - `edit_set_line` (function, line 135) `static int edit_set_line(EditBuf *e, int idx, const char *text)`
  - `edit_insert` (function, line 144) `static int edit_insert(EditBuf *e, int idx, const char *text)`
  - `edit_delete` (function, line 154) `static int edit_delete(EditBuf *e, int idx)`
  - `edit_line_cstr` (function, line 166) `static void edit_line_cstr(EditLine *l, char *out)`
  - `edit_search` (function, line 171) `static void edit_search(EditBuf *e, const char *needle)`
  - `edit_status` (function, line 188) `static void edit_status(EditBuf *e)`
  - `edit_usage` (function, line 196) `static void edit_usage(void)`
  - `edit_refuse_save` (function, line 207) `static int edit_refuse_save(EditBuf *e)`
  - `edit_arg_line` (function, line 213) `static int edit_arg_line(int argc, char **argv, EditBuf *e, int *out)`
  - `edit_loop` (function, line 224) `static void edit_loop(EditBuf *e)`
  - `shell_cmd_edit` (function, line 329) `void shell_cmd_edit(int argc, char **argv)`
  - `EDIT_MAX_LINES` (macro, line 20) `#define EDIT_MAX_LINES`
  - `EDIT_LINE_MAX` (macro, line 21) `#define EDIT_LINE_MAX`
  - `EDIT_FILE_MAX` (macro, line 22) `#define EDIT_FILE_MAX`
- Depends on: `headers/editor.h`, `headers/shell.h`

## kernel/exec.c
- Doc: Process execution: setjmp/longjmp, k_exec_user, k_run_rel, kexit.
- Layer: utility
- Language: c
- Symbols:
  - `vga_mode_set` (function, line 61) `void vga_mode_set(int on)`
  - `vga_mode_is_active` (function, line 62) `int  vga_mode_is_active(void)`
  - `vga_gfx_ran_set` (function, line 63) `void vga_gfx_ran_set(int on)`
  - `k_user_fault_return` (function, line 66) `void k_user_fault_return(void)`
  - `setup_user_stack` (function, line 83) `unsigned long *setup_user_stack(char *sbase, unsigned long ssize,
                               ...`
  - `k_run_rel` (function, line 233) `int k_run_rel(prog_entry_t entry, int argc, char **argv)`
  - `kexit` (function, line 284) `void kexit(int code)`
  - `syscall_kstack` (variable, line 116) `extern unsigned long syscall_kstack;`
  - `EXEC_KSTACK_SZ` (macro, line 124) `#define EXEC_KSTACK_SZ`
  - `ETREL_CHILD_STACK_SZ` (macro, line 133) `#define ETREL_CHILD_STACK_SZ`
- Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/arch/x86/msr.h`, `headers/drivers/kbd.h`, `headers/proc_sec.h`, `headers/sched.h`, `headers/vga_fb.h`

## kernel/exec_image.c
- Doc: Docstring: exec_image.c -- program windows shared between processes.
- Layer: utility
- Language: c
- Symbols:
  - `kept_t` (struct, line 27)
  - `program_ino` (function, line 42) `static int program_ino(const char *path)`
  - `kept_find` (function, line 48) `static int kept_find(int ino, unsigned version)`
  - `kept_put` (function, line 57) `static uint64_t kept_put(int slot)`
  - `slot_release` (function, line 64) `static void slot_release(int slot)`
  - `exec_image_open` (function, line 74) `int exec_image_open(const char *path, exec_image_t *img)`
  - `keep` (function, line 100) `static void keep(exec_image_t *img)`
  - `exec_image_map` (function, line 124) `int exec_image_map(exec_image_t *img)`
  - `exec_image_close` (function, line 141) `void exec_image_close(exec_image_t *img, int keep_window)`
  - `exec_image_release` (function, line 151) `void exec_image_release(int pid)`
  - `exec_image_bind` (function, line 157) `void exec_image_bind(int pid, const exec_image_t *img)`
  - `exec_image_inherit` (function, line 162) `void exec_image_inherit(int child, int parent)`
  - `EXEC_IMAGES` (macro, line 20) `#define EXEC_IMAGES`
  - `EXEC_IMAGE_NONE` (macro, line 21) `#define EXEC_IMAGE_NONE`
  - `ERR_NOENT` (macro, line 22) `#define ERR_NOENT`
  - `ERR_NOEXEC` (macro, line 23) `#define ERR_NOEXEC`
  - `ERR_NOMEM` (macro, line 24) `#define ERR_NOMEM`
  - `ELF_IDENT_BYTES` (macro, line 25) `#define ELF_IDENT_BYTES`
- Depends on: `headers/exec_image.h`, `headers/minifs.h`, `headers/perm.h`, `headers/sched.h`, `headers/spawn.h`

## kernel/futex.c
- Doc: Docstring: kernel/futex.c -- Kernel side of the futex contract.
- Layer: utility
- Language: c
- Symbols:
  - `futex_table_t` (struct, line 16)
  - `futex_hash` (function, line 23) `static unsigned long futex_hash(unsigned long uaddr)`
  - `futex_bucket` (function, line 31) `static futex_bucket_t *futex_bucket(unsigned long uaddr)`
  - `futex_init` (function, line 36) `void futex_init(void)`
  - `futex_unlink_locked` (function, line 50) `static void futex_unlink_locked(futex_bucket_t *b, int pid)`
  - `futex_forget` (function, line 76) `void futex_forget(int pid)`
  - `futex_linux_cmd` (function, line 128) `int futex_linux_cmd(long op)`
  - `futex_timeout_remaining_us` (function, line 139) `long futex_timeout_remaining_us(int cmd, long sec, long nsec, unsigned long now_us)`
  - `futex_wake` (function, line 158) `long futex_wake(unsigned long uaddr, int n)`
  - `t_cur_pid` (variable, line 13) `extern int t_cur_pid;`
- Depends on: `headers/futex.h`, `headers/sync.h`

## kernel/kfd_io.c
- Doc: Docstring: Linux read, write and poll on an open description, for every
- Layer: utility
- Language: c
- Symbols:
  - `kfile_user_read` (function, line 18) `long kfile_user_read(KFILE *f, char *buf, long cnt)`
  - `kfile_user_write` (function, line 52) `long kfile_user_write(KFILE *f, const char *buf, long cnt)`
  - `kfile_revents` (function, line 86) `int kfile_revents(KFILE *f)`
  - `LINUX_EVENTFD_WORD` (macro, line 12) `#define LINUX_EVENTFD_WORD`
- Depends on: `headers/ksignal.h`, `headers/net.h`, `headers/pty.h`, `headers/sched.h`

## kernel/klog.c
- Doc: Structured kernel logging with levels and subsystems.
- Layer: utility
- Language: c
- Symbols:
  - `klog_set_level` (function, line 29) `void klog_set_level(log_level_t level)`
  - `klog_set_subsys_level` (function, line 33) `void klog_set_subsys_level(log_subsystem_t subsys, log_level_t level)`
  - `klog_disable` (function, line 38) `void klog_disable(void)`
  - `klog_enable` (function, line 39) `void klog_enable(void)`
  - `klog` (function, line 41) `void klog(log_level_t level, log_subsystem_t subsys,
          const char *fmt, ...)`
  - `klog_hexdump` (function, line 119) `void klog_hexdump(log_level_t level, log_subsystem_t subsys,
                  const void *data, ...`


Next: [KB_kernel_p2.md](KB_kernel_p2.md)
