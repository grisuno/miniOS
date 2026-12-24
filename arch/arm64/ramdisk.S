/** Docstring: The data files every boot needs (font, start menu, aliases),
 * packed by tools/mkramdisk.py and unpacked by fs/ramdisk.c. */
    .section .rodata.ramdisk, "a"
    .balign 16
    .global arm64_ramdisk
    .global arm64_ramdisk_end
arm64_ramdisk:
    .incbin "arm64-ramdisk.bin"
arm64_ramdisk_end:
