/** Docstring: RISC-V kernel image for a RAM bank at 0x80000000, whose first
 * 2 MB hold the firmware (QEMU virt with OpenSBI). Code gets its own 2 MB
 * blocks so it can be mapped read-only. */
ENTRY(_start)
SECTIONS
{
    . = 0x80200000;
    port_image_start = .;
    .text : { KEEP(*(.text.boot)) *(.text .text.*) *(.init.text) }
    .rodata : { *(.rodata .rodata.* .srodata .srodata.*) }
    . = ALIGN(0x200000);
    port_text_end = .;
    .data : { *(.data .data.* .sdata .sdata.*) }
    . = ALIGN(16);
    port_file_end = .;
    .bss (NOLOAD) : ALIGN(16) {
        __bss_start = .;
        *(.sbss .sbss.* .bss .bss.*) *(COMMON)
        . = ALIGN(16);
        __bss_end = .;
    }
    .stack (NOLOAD) : ALIGN(4096) { . += 0x20000; port_stack_top = .; }
    . = ALIGN(0x200000);
    port_heap_start = .;
    port_image_size = port_heap_start - port_image_start;
    /DISCARD/ : { *(.note*) *(.comment) *(.eh_frame*) *(.riscv.attributes) }
}
