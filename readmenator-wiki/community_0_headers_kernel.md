# headers: kernel

*Community 0 | 179 files | cohesion 0.84*

## Definition

This community groups 179 file(s) rooted at `headers` with dominant language h (cohesion 0.84). Central symbols: `A20_CONTROL_PORT`, `A20_ENABLE_BIT`, `A20_RESET_CLEAR_MASK`, `ABS_RANGE`, `ACPI_BOOT_ARCH_8042`, `ACPI_ENABLE_WAIT_MS`, `ACPI_FADT_BOOT_ARCH_OFF`, `ACPI_FADT_DSDT_OFF`. Core file: `headers/kernel.h` (450 symbols). Documented purpose: Docstring: AArch64 platform: PL011 serial line, GIC, the generic timer and PSCI. Every base address comes from the device tree..

## Files

### `headers` (54 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/acpi.h` | h | utility | 34 | yes |

### `kernel` (32 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `kernel/acpi.c` | c | utility | 69 | yes |

### `drivers` (18 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `drivers/ahci.c` | c | infrastructure | 130 | yes |

### `arch/common` (14 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/common/absent.c` | c | utility | 66 | yes |

### `headers/drivers` (14 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/drivers/ahci.h` | h | infrastructure | 11 | yes |

### `tests` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_cred.c` | c | testing | 13 | yes |

### `.` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `kernel.c` | c | utility | 17 | yes |

### `fs` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fs/kfile.c` | c | utility | 42 | yes |

### `headers/arch/x86` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/arch/x86/cpu_setup.h` | h | infrastructure | 3 | yes |

### `kernel/mm` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `kernel/mm/cow.c` | c | utility | 28 | yes |

### `arch/x86` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/x86/ap_entry.S` | S | utility | 9 | yes |

### `headers/arch` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/arch/hal_io.h` | h | utility | 1 | yes |

### `headers/arch/arm64` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/arch/arm64/hal_io.h` | h | utility | 4 | yes |

### `net` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `net/net.c` | c | utility | 191 | yes |

### `arch/arm64` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/arm64/platform.c` | c | utility | 48 | yes |

### `arch/x86/boot` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/x86/boot/stage1.S` | S | utility | 11 | yes |

### `headers/arch/x86/boot` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/arch/x86/boot/bootdefs.h` | h | utility | 180 | yes |

### `headers/net` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/net/net_config.h` | h | infrastructure | 16 | yes |

### `arch/riscv64` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/riscv64/platform.c` | c | utility | 36 | yes |

### `boot` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `boot/uefi_stub.c` | c | testing | 63 | yes |

*... and 159 more files in this community.*


## Key Symbols

- `UART_DR` (macro, `arch/arm64/platform.c:11`) `#define UART_DR`
- `UART_FR` (macro, `arch/arm64/platform.c:12`) `#define UART_FR`
- `UART_FR_RXFE` (macro, `arch/arm64/platform.c:13`) `#define UART_FR_RXFE`
- `UART_FR_TXFF` (macro, `arch/arm64/platform.c:14`) `#define UART_FR_TXFF`
- `UART_POLLS` (macro, `arch/arm64/platform.c:16`) `#define UART_POLLS`
- `GICD_CTLR` (macro, `arch/arm64/platform.c:18`) `#define GICD_CTLR`
- `GICD_ISENABLER` (macro, `arch/arm64/platform.c:19`) `#define GICD_ISENABLER`
- `GICD_IPRIORITYR` (macro, `arch/arm64/platform.c:20`) `#define GICD_IPRIORITYR`
- `GICC_CTLR` (macro, `arch/arm64/platform.c:21`) `#define GICC_CTLR`
- `GICC_PMR` (macro, `arch/arm64/platform.c:22`) `#define GICC_PMR`
- `GICC_IAR` (macro, `arch/arm64/platform.c:23`) `#define GICC_IAR`
- `GICC_EOIR` (macro, `arch/arm64/platform.c:24`) `#define GICC_EOIR`
- `GICD_V3_ENABLE_G1NS` (macro, `arch/arm64/platform.c:25`) `#define GICD_V3_ENABLE_G1NS`
- `GICR_WAKER` (macro, `arch/arm64/platform.c:26`) `#define GICR_WAKER`
- `GICR_WAKER_SLEEP` (macro, `arch/arm64/platform.c:27`) `#define GICR_WAKER_SLEEP`
- `GICR_WAKER_ASLEEP` (macro, `arch/arm64/platform.c:28`) `#define GICR_WAKER_ASLEEP`
- `GICR_SGI` (macro, `arch/arm64/platform.c:30`) `#define GICR_SGI`
- `GICR_IGROUPR0` (macro, `arch/arm64/platform.c:31`) `#define GICR_IGROUPR0`
- `GICR_ISENABLER0` (macro, `arch/arm64/platform.c:32`) `#define GICR_ISENABLER0`
- `GICR_IPRIORITYR` (macro, `arch/arm64/platform.c:33`) `#define GICR_IPRIORITYR`
- `GIC_WAKE_TMO_MS` (macro, `arch/arm64/platform.c:34`) `#define GIC_WAKE_TMO_MS`
- `GIC_SPURIOUS` (macro, `arch/arm64/platform.c:35`) `#define GIC_SPURIOUS`
- `GIC_PRIORITY` (macro, `arch/arm64/platform.c:36`) `#define GIC_PRIORITY`
- `TIMER_INTID` (macro, `arch/arm64/platform.c:39`) `#define TIMER_INTID`
- `EC_DATA_ABORT_EL1` (macro, `arch/arm64/platform.c:41`) `#define EC_DATA_ABORT_EL1`
- `EC_SVC` (macro, `arch/arm64/platform.c:42`) `#define EC_SVC`
- `EC_INSN_ABORT` (macro, `arch/arm64/platform.c:43`) `#define EC_INSN_ABORT`
- `EC_DATA_ABORT` (macro, `arch/arm64/platform.c:44`) `#define EC_DATA_ABORT`
- `ESR_WNR` (macro, `arch/arm64/platform.c:45`) `#define ESR_WNR`
- `PSCI_SYSTEM_OFF` (macro, `arch/arm64/platform.c:47`) `#define PSCI_SYSTEM_OFF`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 506
- Cross-boundary resolved imports (EXTRACTED): 97

## Connections

- [EXTRACTED] depends_on community 0 <-> 5 (strength 0.9): Extracted import edge crosses communities: arch/common/linux_sys.c imports headers/select_map.h.
- [EXTRACTED] depends_on community 3 <-> 0 (strength 0.9): Extracted import edge crosses communities: drivers/kbd.c imports headers/sched.h.
- [EXTRACTED] depends_on community 0 <-> 1 (strength 0.9): Extracted import edge crosses communities: drivers/pcm2.c imports headers/pcm_ring.h.
- [EXTRACTED] depends_on community 6 <-> 0 (strength 0.9): Extracted import edge crosses communities: fs/ext4.c imports headers/minifs.h.
- [EXTRACTED] depends_on community 0 <-> 13 (strength 0.9): Extracted import edge crosses communities: headers/arch/machine.h imports headers/arch/riscv64/machine.h.
- [EXTRACTED] depends_on community 8 <-> 0 (strength 0.9): Extracted import edge crosses communities: headers/arch/x86/platform.h imports headers/arch/x86/boot/bootdefs.h.
- [EXTRACTED] depends_on community 0 <-> 11 (strength 0.9): Extracted import edge crosses communities: headers/spinlock.h imports headers/arch/cpu_ops.h.
- [EXTRACTED] depends_on community 0 <-> 15 (strength 0.9): Extracted import edge crosses communities: kernel/sched.c imports headers/tick.h.
- [EXTRACTED] depends_on community 0 <-> 14 (strength 0.9): Extracted import edge crosses communities: kernel/syscalls.c imports headers/batch.h.
- [INFERRED] shares_context community 0 <-> 2 (strength 0.5): Inferred shared context (language h and layer utility) with no import path between community 0 (headers: kernel) and community 2 (progs/doomgeneric: d_englsh).

## Risks

- [taint critical] `kernel/exec_image.c` -> `kernel/exec_image.c` via `exec` (0 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/exec_image.h` via `exec` (1 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/sched.h` via `exec` (1 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/minifs.h` via `exec` (1 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/spawn.h` via `exec` (1 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/perm.h` via `exec` (1 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/kernel.h` via `exec` (2 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/cred.h` via `exec` (2 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/spinlock.h` via `exec` (2 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/vma.h` via `exec` (2 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/ldso.h` via `exec` (3 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/arch/platform.h` via `exec` (3 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/pipe.h` via `exec` (3 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/arch/port_io.h` via `exec` (3 hops)
- [taint critical] `kernel/exec_image.c` -> `progs/minios_abi.h` via `exec` (3 hops)

## Open Questions

- Why do 13 file(s) lack file-level docs (e.g. `arch/x86/syscall_entry.S`)? What purpose do they serve?
- Is the dangerous import `exec` in `kernel/exec_image.c` still required, or can it be isolated?
- What would break if the most connected file in headers: kernel changed?
- Should headers: kernel be split, given cohesion 0.84?

## Sources

- `arch/arm64/platform.c`
- `arch/arm64/start.S`
- `arch/common/absent.c`
- `arch/common/clock.c`
- `arch/common/clone.c`
- `arch/common/devices.c`
- `arch/common/linux_sys.c`
- `arch/common/main.c`
- `arch/common/memory.c`
- `arch/common/net_mmio.c`
- `arch/common/port.h`
- `arch/common/process.c`
- `arch/common/task.c`
- `arch/common/task.h`
- `arch/common/user.c`
- `arch/common/user.h`
- `arch/riscv64/platform.c`
- `arch/x86/ap_entry.S`
- `arch/x86/bochs_vbe.c`
- `arch/x86/boot/stage1.S`
- *... and 159 more*
