/** Docstring: The data files every boot needs (font, start menu, aliases),
 * packed by tools/mkramdisk.py and unpacked by fs/ramdisk.c. */
    .section .rodata.ramdisk, "a"
    .balign 16
    .global port_ramdisk
    .global port_ramdisk_end
port_ramdisk:
    .incbin "port-ramdisk.bin"
port_ramdisk_end:
