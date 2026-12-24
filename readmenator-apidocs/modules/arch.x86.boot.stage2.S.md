# `arch/x86/boot/stage2.S`

> Source: [arch/x86/boot/stage2.S:1](../../arch/x86/boot/stage2.S#L1) | language `S` | coverage 11.6% | [API index](../index.md)

stage2.S - MiniOS second-stage loader.

## Contents

- **Functions:** [`stage2_main`](#stage2_main), [`a20_ready`](#a20_ready), [`load_chunk`](#load_chunk), [`chunk_size_ready`](#chunk_size_ready), [`read_piece`](#read_piece), [`piece_size_ready`](#piece_size_ready), [`chunk_copy`](#chunk_copy), [`chunk_leave_pm`](#chunk_leave_pm), [`chunk_resume`](#chunk_resume), [`enter_long_mode`](#enter_long_mode), [`fill_pt0_low`](#fill_pt0_low), [`dma_uncache`](#dma_uncache), [`fill_pt0_kernel`](#fill_pt0_kernel), [`fill_pt1_kernel`](#fill_pt1_kernel), [`fill_pt1_bss`](#fill_pt1_bss), [`fill_page_directory`](#fill_page_directory), [`cpu_too_old`](#cpu_too_old), [`read_failed`](#read_failed), [`halt`](#halt), [`puts`](#puts), [`puts_next`](#puts_next), [`puts_done`](#puts_done), [`msg_read`](#msg_read), [`msg_cpu`](#msg_cpu), [`vbe_probe`](#vbe_probe), [`vbe_try_mode`](#vbe_try_mode), [`vbe_try_bpp_ok`](#vbe_try_bpp_ok), [`vbe_set_fail`](#vbe_set_fail), [`vbe_try_fail`](#vbe_try_fail), [`vbe_ok`](#vbe_ok), [`kaslr_pick`](#kaslr_pick), [`gdt32_start`](#gdt32_start), [`gdt32_end`](#gdt32_end), [`gdt32_ptr`](#gdt32_ptr), [`gdt64_image`](#gdt64_image), [`gdt64_ptr`](#gdt64_ptr), [`saved_gdtr`](#saved_gdtr), [`sectors_left`](#sectors_left), [`chunk_sectors`](#chunk_sectors), [`next_lba`](#next_lba), [`dest_addr`](#dest_addr), [`kaslr_dest`](#kaslr_dest)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_x86_boot_stage2_S__piece_size_ready(["piece_size_ready"])
    n_headers_arch_x86_boot_bootdefs_h__BOOT_DAP_OFF_COUNT["bootdefs.BOOT_DAP_OFF_COUNT"]
    n_headers_arch_x86_boot_bootdefs_h__BOOT_DAP_OFF_LBA_HI["bootdefs.BOOT_DAP_OFF_LBA_HI"]
    n_headers_arch_x86_boot_bootdefs_h__BOOT_DAP_OFF_LBA_LO["bootdefs.BOOT_DAP_OFF_LBA_LO"]
    n_headers_arch_x86_boot_bootdefs_h__BOOT_DAP_OFF_OFFSET["bootdefs.BOOT_DAP_OFF_OFFSET"]
    n_headers_arch_x86_boot_bootdefs_h__BOOT_DAP_OFF_SEGMENT["bootdefs.BOOT_DAP_OFF_SEGMENT"]
    n_arch_x86_boot_stage2_S__vbe_try_mode(["vbe_try_mode"])
    n_headers_arch_x86_boot_bootdefs_h__VBE_INFO_BPP_SRC_OFF["bootdefs.VBE_INFO_BPP_SRC_OFF"]
    n_arch_x86_boot_stage2_S__vbe_try_bpp_ok(["vbe_try_bpp_ok"])
    n_headers_arch_x86_boot_bootdefs_h__VBE_INFO_BYTES_SCAN_OFF["bootdefs.VBE_INFO_BYTES_SCAN_OFF"]
    n_headers_arch_x86_boot_bootdefs_h__VBE_INFO_PHYSBASE_OFF["bootdefs.VBE_INFO_PHYSBASE_OFF"]
    n_headers_arch_x86_boot_bootdefs_h__VBE_INFO_XRES_OFF["bootdefs.VBE_INFO_XRES_OFF"]
    n_headers_arch_x86_boot_bootdefs_h__VBE_INFO_YRES_OFF["bootdefs.VBE_INFO_YRES_OFF"]
    n_arch_x86_boot_stage2_S__piece_size_ready -.-> n_headers_arch_x86_boot_bootdefs_h__BOOT_DAP_OFF_COUNT
    n_arch_x86_boot_stage2_S__piece_size_ready -.-> n_headers_arch_x86_boot_bootdefs_h__BOOT_DAP_OFF_LBA_HI
    n_arch_x86_boot_stage2_S__piece_size_ready -.-> n_headers_arch_x86_boot_bootdefs_h__BOOT_DAP_OFF_LBA_LO
    n_arch_x86_boot_stage2_S__piece_size_ready -.-> n_headers_arch_x86_boot_bootdefs_h__BOOT_DAP_OFF_OFFSET
    n_arch_x86_boot_stage2_S__piece_size_ready -.-> n_headers_arch_x86_boot_bootdefs_h__BOOT_DAP_OFF_SEGMENT
    n_arch_x86_boot_stage2_S__vbe_try_mode -.-> n_headers_arch_x86_boot_bootdefs_h__VBE_INFO_BPP_SRC_OFF
    n_arch_x86_boot_stage2_S__vbe_try_bpp_ok -.-> n_headers_arch_x86_boot_bootdefs_h__VBE_INFO_BPP_SRC_OFF
    n_arch_x86_boot_stage2_S__vbe_try_bpp_ok -.-> n_headers_arch_x86_boot_bootdefs_h__VBE_INFO_BYTES_SCAN_OFF
    n_arch_x86_boot_stage2_S__vbe_try_bpp_ok -.-> n_headers_arch_x86_boot_bootdefs_h__VBE_INFO_PHYSBASE_OFF
    n_arch_x86_boot_stage2_S__vbe_try_bpp_ok -.-> n_headers_arch_x86_boot_bootdefs_h__VBE_INFO_XRES_OFF
    n_arch_x86_boot_stage2_S__vbe_try_bpp_ok -.-> n_headers_arch_x86_boot_bootdefs_h__VBE_INFO_YRES_OFF
```

## Functions

<a id="stage2_main"></a>

### `stage2_main`

`function` | [arch/x86/boot/stage2.S:39](../../arch/x86/boot/stage2.S#L39)

```asm
stage2_main:
```

---

<a id="a20_ready"></a>

### `a20_ready`

`function` | [arch/x86/boot/stage2.S:54](../../arch/x86/boot/stage2.S#L54)

```asm
a20_ready:
```

---

<a id="load_chunk"></a>

### `load_chunk`

`function` | [arch/x86/boot/stage2.S:90](../../arch/x86/boot/stage2.S#L90)

```asm
load_chunk:
```

---

<a id="chunk_size_ready"></a>

### `chunk_size_ready`

`function` | [arch/x86/boot/stage2.S:95](../../arch/x86/boot/stage2.S#L95)

```asm
chunk_size_ready:
```

---

<a id="read_piece"></a>

### `read_piece`

`function` | [arch/x86/boot/stage2.S:102](../../arch/x86/boot/stage2.S#L102)

```asm
read_piece:
```

---

<a id="piece_size_ready"></a>

### `piece_size_ready`

`function` | [arch/x86/boot/stage2.S:107](../../arch/x86/boot/stage2.S#L107)

```asm
piece_size_ready:
```

*Calls:* [`BOOT_DAP_OFF_COUNT`](headers.arch.x86.boot.bootdefs.h.md#boot_dap_off_count), [`BOOT_DAP_OFF_LBA_HI`](headers.arch.x86.boot.bootdefs.h.md#boot_dap_off_lba_hi), [`BOOT_DAP_OFF_LBA_LO`](headers.arch.x86.boot.bootdefs.h.md#boot_dap_off_lba_lo), [`BOOT_DAP_OFF_OFFSET`](headers.arch.x86.boot.bootdefs.h.md#boot_dap_off_offset), [`BOOT_DAP_OFF_SEGMENT`](headers.arch.x86.boot.bootdefs.h.md#boot_dap_off_segment)

---

<a id="chunk_copy"></a>

### `chunk_copy`

`function` | [arch/x86/boot/stage2.S:139](../../arch/x86/boot/stage2.S#L139)

```asm
chunk_copy:
```

---

<a id="chunk_leave_pm"></a>

### `chunk_leave_pm`

`function` | [arch/x86/boot/stage2.S:152](../../arch/x86/boot/stage2.S#L152)

```asm
chunk_leave_pm:
```

---

<a id="chunk_resume"></a>

### `chunk_resume`

`function` | [arch/x86/boot/stage2.S:162](../../arch/x86/boot/stage2.S#L162)

```asm
chunk_resume:
```

---

<a id="enter_long_mode"></a>

### `enter_long_mode`

`function` | [arch/x86/boot/stage2.S:183](../../arch/x86/boot/stage2.S#L183)

```asm
enter_long_mode:
```

---

<a id="fill_pt0_low"></a>

### `fill_pt0_low`

`function` | [arch/x86/boot/stage2.S:211](../../arch/x86/boot/stage2.S#L211)

```asm
fill_pt0_low:
```

---

<a id="dma_uncache"></a>

### `dma_uncache`

`function` | [arch/x86/boot/stage2.S:229](../../arch/x86/boot/stage2.S#L229)

```asm
dma_uncache:
```

---

<a id="fill_pt0_kernel"></a>

### `fill_pt0_kernel`

`function` | [arch/x86/boot/stage2.S:237](../../arch/x86/boot/stage2.S#L237)

```asm
fill_pt0_kernel:
```

---

<a id="fill_pt1_kernel"></a>

### `fill_pt1_kernel`

`function` | [arch/x86/boot/stage2.S:256](../../arch/x86/boot/stage2.S#L256)

```asm
fill_pt1_kernel:
```

---

<a id="fill_pt1_bss"></a>

### `fill_pt1_bss`

`function` | [arch/x86/boot/stage2.S:265](../../arch/x86/boot/stage2.S#L265)

```asm
fill_pt1_bss:
```

---

<a id="fill_page_directory"></a>

### `fill_page_directory`

`function` | [arch/x86/boot/stage2.S:281](../../arch/x86/boot/stage2.S#L281)

```asm
fill_page_directory:
```

endif

---

<a id="cpu_too_old"></a>

### `cpu_too_old`

`function` | [arch/x86/boot/stage2.S:310](../../arch/x86/boot/stage2.S#L310)

```asm
cpu_too_old:
```

---

<a id="read_failed"></a>

### `read_failed`

`function` | [arch/x86/boot/stage2.S:315](../../arch/x86/boot/stage2.S#L315)

```asm
read_failed:
```

---

<a id="halt"></a>

### `halt`

`function` | [arch/x86/boot/stage2.S:319](../../arch/x86/boot/stage2.S#L319)

```asm
halt:
```

---

<a id="puts"></a>

### `puts`

`function` | [arch/x86/boot/stage2.S:324](../../arch/x86/boot/stage2.S#L324)

```asm
puts:
```

---

<a id="puts_next"></a>

### `puts_next`

`function` | [arch/x86/boot/stage2.S:328](../../arch/x86/boot/stage2.S#L328)

```asm
puts_next:
```

---

<a id="puts_done"></a>

### `puts_done`

`function` | [arch/x86/boot/stage2.S:334](../../arch/x86/boot/stage2.S#L334)

```asm
puts_done:
```

---

<a id="msg_read"></a>

### `msg_read`

`function` | [arch/x86/boot/stage2.S:338](../../arch/x86/boot/stage2.S#L338)

```asm
msg_read:
```

---

<a id="msg_cpu"></a>

### `msg_cpu`

`function` | [arch/x86/boot/stage2.S:340](../../arch/x86/boot/stage2.S#L340)

```asm
msg_cpu:
```

---

<a id="vbe_probe"></a>

### `vbe_probe`

`function` | [arch/x86/boot/stage2.S:353](../../arch/x86/boot/stage2.S#L353)

```asm
vbe_probe:
```

Probe VESA BIOS Extensions for a high-resolution linear framebuffer and record it for the kernel in the fixed VBE_INFO_ADDR struct.

Tries 1024x768 (true color first, then 8-bit palette), then 800x600x32, 800x600x8, 640x480x32 and 640x480x8, then falls back to VGA Mode 13h. Runs in real mode (the kernel image is already fully loaded, so this scratch is safe) and must complete before the transition to long mode kills the BIOS video services. A true-color mode frees the desktop from the 256-entry VGA DAC palette; the 8-bit modes keep that path unchanged. The kernel maps the framebuffer slot by slot, so a multi-MB framebuffer spanning two 2 MB PD slots is fully mapped.

---

<a id="vbe_try_mode"></a>

### `vbe_try_mode`

`function` | [arch/x86/boot/stage2.S:392](../../arch/x86/boot/stage2.S#L392)

```asm
vbe_try_mode:
```

Try one VBE mode held in %bx.

On success the mode is set with the linear framebuffer bit and carry is cleared; on any failure carry is set so the caller can try the next candidate. Only 8/24/32-bit modes are accepted: a 15/16-bit mode would need an RGB565 packer the kernel does not carry, so it is skipped like an unsupported mode.

*Calls:* [`VBE_INFO_BPP_SRC_OFF`](headers.arch.x86.boot.bootdefs.h.md#vbe_info_bpp_src_off)

---

<a id="vbe_try_bpp_ok"></a>

### `vbe_try_bpp_ok`

`function` | [arch/x86/boot/stage2.S:423](../../arch/x86/boot/stage2.S#L423)

```asm
vbe_try_bpp_ok:
```

*Calls:* [`VBE_INFO_BPP_SRC_OFF`](headers.arch.x86.boot.bootdefs.h.md#vbe_info_bpp_src_off), [`VBE_INFO_BYTES_SCAN_OFF`](headers.arch.x86.boot.bootdefs.h.md#vbe_info_bytes_scan_off), [`VBE_INFO_PHYSBASE_OFF`](headers.arch.x86.boot.bootdefs.h.md#vbe_info_physbase_off), [`VBE_INFO_XRES_OFF`](headers.arch.x86.boot.bootdefs.h.md#vbe_info_xres_off), [`VBE_INFO_YRES_OFF`](headers.arch.x86.boot.bootdefs.h.md#vbe_info_yres_off)

---

<a id="vbe_set_fail"></a>

### `vbe_set_fail`

`function` | [arch/x86/boot/stage2.S:448](../../arch/x86/boot/stage2.S#L448)

```asm
vbe_set_fail:
```

---

<a id="vbe_try_fail"></a>

### `vbe_try_fail`

`function` | [arch/x86/boot/stage2.S:451](../../arch/x86/boot/stage2.S#L451)

```asm
vbe_try_fail:
```

---

<a id="vbe_ok"></a>

### `vbe_ok`

`function` | [arch/x86/boot/stage2.S:457](../../arch/x86/boot/stage2.S#L457)

```asm
vbe_ok:
```

---

<a id="kaslr_pick"></a>

### `kaslr_pick`

`function` | [arch/x86/boot/stage2.S:466](../../arch/x86/boot/stage2.S#L466)

```asm
kaslr_pick:
```

Pick the kernel's physical load base: a 2 MB-aligned address in the 64-position window above the kernel heap, seeded from the TSC and the RTC so consecutive boots land at different locations.

Returns the base in eax. The virtual base stays at the link-time 0x100000, which PT0/PT1 map to the returned physical base.

---

<a id="gdt32_start"></a>

### `gdt32_start`

`function` | [arch/x86/boot/stage2.S:503](../../arch/x86/boot/stage2.S#L503)

```asm
gdt32_start:
```

---

<a id="gdt32_end"></a>

### `gdt32_end`

`function` | [arch/x86/boot/stage2.S:509](../../arch/x86/boot/stage2.S#L509)

```asm
gdt32_end:
```

---

<a id="gdt32_ptr"></a>

### `gdt32_ptr`

`function` | [arch/x86/boot/stage2.S:510](../../arch/x86/boot/stage2.S#L510)

```asm
gdt32_ptr:
```

---

<a id="gdt64_image"></a>

### `gdt64_image`

`function` | [arch/x86/boot/stage2.S:515](../../arch/x86/boot/stage2.S#L515)

```asm
gdt64_image:
```

---

<a id="gdt64_ptr"></a>

### `gdt64_ptr`

`function` | [arch/x86/boot/stage2.S:521](../../arch/x86/boot/stage2.S#L521)

```asm
gdt64_ptr:
```

---

<a id="saved_gdtr"></a>

### `saved_gdtr`

`function` | [arch/x86/boot/stage2.S:525](../../arch/x86/boot/stage2.S#L525)

```asm
saved_gdtr:
```

---

<a id="sectors_left"></a>

### `sectors_left`

`function` | [arch/x86/boot/stage2.S:528](../../arch/x86/boot/stage2.S#L528)

```asm
sectors_left:
```

---

<a id="chunk_sectors"></a>

### `chunk_sectors`

`function` | [arch/x86/boot/stage2.S:530](../../arch/x86/boot/stage2.S#L530)

```asm
chunk_sectors:
```

---

<a id="next_lba"></a>

### `next_lba`

`function` | [arch/x86/boot/stage2.S:532](../../arch/x86/boot/stage2.S#L532)

```asm
next_lba:
```

---

<a id="dest_addr"></a>

### `dest_addr`

`function` | [arch/x86/boot/stage2.S:534](../../arch/x86/boot/stage2.S#L534)

```asm
dest_addr:
```

---

<a id="kaslr_dest"></a>

### `kaslr_dest`

`function` | [arch/x86/boot/stage2.S:536](../../arch/x86/boot/stage2.S#L536)

```asm
kaslr_dest:
```

---
