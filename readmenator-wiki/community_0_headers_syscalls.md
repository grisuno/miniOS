# headers: syscalls

*Community 0 | 168 files | cohesion 0.84*

## Definition

This community groups 168 file(s) rooted at `headers` with dominant language c (cohesion 0.84). Central symbols: `A20_CONTROL_PORT`, `A20_ENABLE_BIT`, `A20_RESET_CLEAR_MASK`, `ABS_RANGE`, `ACPI_ENABLE_WAIT_MS`, `ACPI_HW_H`, `ACPI_IDENTITY_LIMIT`, `ACPI_MAX_WINDOWS`. Core file: `kernel/syscalls.c` (252 symbols). Documented purpose: Docstring: Devices a device-tree Arm machine does not have..

## Files

### `headers` (48 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/acpi_hw.h` | h | utility | 8 | yes |

### `kernel` (29 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `kernel/acpi_hw.c` | c | utility | 33 | yes |

### `drivers` (18 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `drivers/ahci.c` | c | infrastructure | 130 | yes |

### `arch/arm64` (14 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/arm64/absent.c` | c | utility | 61 | yes |

### `headers/drivers` (13 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/drivers/ahci.h` | h | infrastructure | 11 | yes |

### `tests` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_cred.c` | c | testing | 13 | yes |

### `fs` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fs/ext4.c` | c | utility | 39 | yes |

### `headers/arch/x86` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/arch/x86/cpu_setup.h` | h | infrastructure | 3 | yes |

### `kernel/mm` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `kernel/mm/cow.c` | c | utility | 28 | yes |

### `.` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `kernel.c` | c | utility | 17 | yes |

### `net` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `net/net.c` | c | utility | 184 | yes |

### `arch/x86` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/x86/ap_entry.S` | S | utility | 9 | yes |

### `arch/x86/boot` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/x86/boot/stage1.S` | S | utility | 11 | yes |

### `headers/arch` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/arch/hal_io.h` | h | utility | 1 | yes |

### `headers/arch/arm64` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/arch/arm64/hal_io.h` | h | utility | 6 | yes |

### `headers/arch/x86/boot` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/arch/x86/boot/bootdefs.h` | h | utility | 180 | yes |

### `headers/net` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/net/net_config.h` | h | infrastructure | 16 | yes |

### `mcp` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `mcp/minios_addons.py` | py | utility | 16 | yes |

### `boot` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `boot/uefi_stub.c` | c | testing | 63 | yes |

### `headers/kernel` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/kernel/console_in.h` | h | utility | 12 | yes |

*... and 148 more files in this community.*


## Key Symbols

- `ide_init` (function, `arch/arm64/absent.c:22`) `void ide_init(void)`
- `ide_total_sectors` (function, `arch/arm64/absent.c:23`) `unsigned int ide_total_sectors(void)`
- `ide_read_sectors` (function, `arch/arm64/absent.c:24`) `int ide_read_sectors(unsigned int lba, unsigned int count, void *buf)`
- `ide_write_sectors` (function, `arch/arm64/absent.c:28`) `int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf)`
- `ahci_init` (function, `arch/arm64/absent.c:33`) `int ahci_init(void)`
- `ahci_present` (function, `arch/arm64/absent.c:34`) `int ahci_present(void)`
- `ahci_port` (function, `arch/arm64/absent.c:35`) `int ahci_port(void)`
- `ahci_version` (function, `arch/arm64/absent.c:36`) `unsigned ahci_version(void)`
- `ahci_ports_implemented` (function, `arch/arm64/absent.c:37`) `unsigned ahci_ports_implemented(void)`
- `ahci_note` (function, `arch/arm64/absent.c:38`) `const char *ahci_note(void)`
- `ahci_sectors` (function, `arch/arm64/absent.c:39`) `unsigned long ahci_sectors(void)`
- `ahci_register_device` (function, `arch/arm64/absent.c:40`) `void ahci_register_device(void)`
- `ahci_read_sectors` (function, `arch/arm64/absent.c:41`) `int ahci_read_sectors(unsigned lba, unsigned count, void *buf)`
- `ahci_write_sectors` (function, `arch/arm64/absent.c:45`) `int ahci_write_sectors(unsigned lba, unsigned count, const void *buf)`
- `nvme_init` (function, `arch/arm64/absent.c:50`) `int nvme_init(void)`
- `nvme_present` (function, `arch/arm64/absent.c:51`) `int nvme_present(void)`
- `nvme_version` (function, `arch/arm64/absent.c:52`) `unsigned nvme_version(void)`
- `nvme_note` (function, `arch/arm64/absent.c:53`) `const char *nvme_note(void)`
- `nvme_sectors` (function, `arch/arm64/absent.c:54`) `unsigned long nvme_sectors(void)`
- `nvme_register_device` (function, `arch/arm64/absent.c:55`) `void nvme_register_device(void)`
- `nvme_read_sectors` (function, `arch/arm64/absent.c:56`) `int nvme_read_sectors(unsigned lba, unsigned count, void *buf)`
- `nvme_write_sectors` (function, `arch/arm64/absent.c:60`) `int nvme_write_sectors(unsigned lba, unsigned count, const void *buf)`
- `ubk_init` (function, `arch/arm64/absent.c:65`) `int ubk_init(void)`
- `ubk_present` (function, `arch/arm64/absent.c:66`) `int ubk_present(void)`
- `ubk_sectors` (function, `arch/arm64/absent.c:67`) `unsigned long ubk_sectors(void)`
- `ubk_counters` (function, `arch/arm64/absent.c:68`) `void ubk_counters(ubk_counters_t *out)`
- `usbhid_poll` (function, `arch/arm64/absent.c:70`) `int usbhid_poll(void)`
- `usbhid_mouse_present` (function, `arch/arm64/absent.c:71`) `int usbhid_mouse_present(void)`
- `usbhid_keyboard_present` (function, `arch/arm64/absent.c:72`) `int usbhid_keyboard_present(void)`
- `usbhid_counters` (function, `arch/arm64/absent.c:73`) `void usbhid_counters(usbhid_counters_t *out)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 471
- Cross-boundary resolved imports (EXTRACTED): 93

## Connections

- [EXTRACTED] depends_on community 0 <-> 3 (strength 0.9): Extracted import edge crosses communities: arch/arm64/absent.c imports headers/drivers/bochs_vbe.h.
- [EXTRACTED] depends_on community 0 <-> 5 (strength 0.9): Extracted import edge crosses communities: arch/arm64/linux_sys.c imports headers/select_map.h.
- [EXTRACTED] depends_on community 0 <-> 1 (strength 0.9): Extracted import edge crosses communities: drivers/pcm2.c imports headers/pcm_ring.h.
- [EXTRACTED] depends_on community 6 <-> 0 (strength 0.9): Extracted import edge crosses communities: headers/arch/x86/platform.h imports headers/arch/x86/boot/bootdefs.h.
- [EXTRACTED] depends_on community 0 <-> 9 (strength 0.9): Extracted import edge crosses communities: headers/spinlock.h imports headers/arch/cpu_ops.h.
- [EXTRACTED] depends_on community 0 <-> 11 (strength 0.9): Extracted import edge crosses communities: kernel/sched.c imports headers/tick.h.
- [EXTRACTED] depends_on community 0 <-> 10 (strength 0.9): Extracted import edge crosses communities: kernel/syscalls.c imports headers/batch.h.
- [INFERRED] shares_context community 0 <-> 8 (strength 0.5): Inferred shared context (layer utility) with no import path between community 0 (headers: syscalls) and community 8 (progs/doomgeneric: i_cdmus).
- [INFERRED] shares_context community 0 <-> 13 (strength 0.5): Inferred shared context (layer utility) with no import path between community 0 (headers: syscalls) and community 13 (orphans).

## Risks

- [taint high] `mcp/mcp_dbg_driver.py` -> `headers/net.h` via `subprocess` (2 hops)
- [taint high] `mcp/mcp_dbg_driver.py` -> `headers/syscalls_desktop.h` via `subprocess` (2 hops)
- [taint high] `mcp/mcp_dbg_driver.py` -> `headers/sanitize.h` via `subprocess` (2 hops)
- [taint high] `mcp/mcp_dogfood.py` -> `headers/net.h` via `subprocess` (2 hops)
- [taint high] `mcp/mcp_dogfood.py` -> `headers/syscalls_desktop.h` via `subprocess` (2 hops)
- [taint high] `mcp/mcp_dogfood.py` -> `headers/sanitize.h` via `subprocess` (2 hops)
- [taint high] `mcp/minios_addons.py` -> `mcp/minios_addons.py` via `subprocess` (0 hops)
- [taint high] `mcp/minios_mcp.py` -> `mcp/minios_mcp.py` via `subprocess` (0 hops)
- [taint high] `mcp/minios_mcp.py` -> `mcp/minios_addons.py` via `subprocess` (1 hops)
- [taint high] `mcp/minios_mcp.py` -> `kernel/signal.c` via `subprocess` (1 hops)
- [taint high] `mcp/minios_mcp.py` -> `headers/sched.h` via `subprocess` (2 hops)
- [taint high] `mcp/minios_mcp.py` -> `headers/sanitize.h` via `subprocess` (2 hops)
- [taint high] `mcp/minios_mcp.py` -> `headers/ksignal.h` via `subprocess` (2 hops)
- [taint high] `mcp/minios_mcp.py` -> `headers/vma.h` via `subprocess` (3 hops)
- [dataflow UNCHECKED_ALLOC] `boot/uefi_stub.c:642` `efi_main` `rc`: Result of allocator stored in `rc` is never checked against NULL.

## Open Questions

- Why do 11 file(s) lack file-level docs (e.g. `arch/x86/syscall_entry.S`)? What purpose do they serve?
- Is the dangerous import `subprocess` in `mcp/minios_addons.py` still required, or can it be isolated?
- What would break if the most connected file in headers: syscalls changed?
- Should headers: syscalls be split, given cohesion 0.84?

## Sources

- `arch/arm64/absent.c`
- `arch/arm64/arm64.h`
- `arch/arm64/clone.c`
- `arch/arm64/devices.c`
- `arch/arm64/linux_sys.c`
- `arch/arm64/main.c`
- `arch/arm64/net_mmio.c`
- `arch/arm64/platform.c`
- `arch/arm64/process.c`
- `arch/arm64/start.S`
- `arch/arm64/task.c`
- `arch/arm64/task.h`
- `arch/arm64/user.c`
- `arch/arm64/user.h`
- `arch/x86/ap_entry.S`
- `arch/x86/boot/stage1.S`
- `arch/x86/boot/stage2.S`
- `arch/x86/syscall_entry.S`
- `boot/uefi_stub.c`
- `drivers/ahci.c`
- *... and 148 more*
