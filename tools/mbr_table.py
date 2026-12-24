#!/usr/bin/env python3
"""mbr_table.py - write the four primary entries of a disk image's MBR.

Purpose: os.img boots through its own boot code on a BIOS and through an EFI
system partition on UEFI; both the firmware and other systems need a
partition table to see what is where. The boot code in the same sector is
never touched, and an image whose boot code reaches the table is refused.

Usage: mbr_table.py IMAGE TYPE:START:SECTORS[:boot] ...
       TYPE is hexadecimal; START and SECTORS are decimal sector numbers.
Output: the image, edited in place, and one line per partition.
Failure modes: exit 2 and an untouched image when an entry is malformed,
overlaps another, leaves the disk, or the sector is not a boot sector.
"""

import struct
import sys


class Config:
    """Layout of an MBR sector and the limits of one entry."""

    SECTOR = 512
    TABLE = 0x1BE
    ENTRY = struct.Struct("<B3sB3sII")
    COUNT = 4
    SIGNATURE = b"\x55\xaa"
    CHS_BEYOND = b"\xfe\xff\xff"
    ACTIVE = 0x80
    MAX_LBA = 0xFFFFFFFF


def parse(text):
    """Turn TYPE:START:SECTORS[:boot] into (type, start, sectors, active)."""
    part = text.split(":")
    if len(part) not in (3, 4) or (len(part) == 4 and part[3] != "boot"):
        raise ValueError("bad entry %r" % text)
    kind, start, count = int(part[0], 16), int(part[1]), int(part[2])
    if not 0 < kind < 256 or start < 1 or count < 1 or start + count > Config.MAX_LBA:
        raise ValueError("entry out of range %r" % text)
    return kind, start, count, len(part) == 4


def check_layout(entries, total):
    """Refuse overlapping entries and entries past the end of the disk."""
    end = 0
    for _, start, count, _ in sorted(entries, key=lambda e: e[1]):
        if start < end:
            raise ValueError("partitions overlap at sector %d" % start)
        end = start + count
    if end > total:
        raise ValueError("partition ends at %d, disk at %d" % (end, total))


def write_table(path, entries):
    """Rewrite the partition table of the image at path."""
    with open(path, "r+b") as disk:
        sector = bytearray(disk.read(Config.SECTOR))
        disk.seek(0, 2)
        check_layout(entries, disk.tell() // Config.SECTOR)
        end = Config.TABLE + Config.COUNT * Config.ENTRY.size
        if len(sector) != Config.SECTOR or bytes(sector[end:]) != Config.SIGNATURE:
            raise ValueError("no boot sector signature")
        if any(sector[Config.TABLE:end]):
            raise ValueError("boot code or a table already occupies the entries")
        for i, (kind, start, count, active) in enumerate(entries):
            Config.ENTRY.pack_into(sector, Config.TABLE + i * Config.ENTRY.size,
                                   Config.ACTIVE if active else 0, Config.CHS_BEYOND,
                                   kind, Config.CHS_BEYOND, start, count)
        disk.seek(0)
        disk.write(sector)


def main(argv):
    """Entry point."""
    if len(argv) < 3 or len(argv) > 2 + Config.COUNT:
        sys.stderr.write(__doc__)
        return 2
    try:
        entries = [parse(a) for a in argv[2:]]
        write_table(argv[1], entries)
    except (ValueError, OSError) as err:
        sys.stderr.write("mbr_table: %s\n" % err)
        return 2
    for kind, start, count, active in entries:
        print("mbr:     type %02x at LBA %d (%d sectors)%s" % (kind, start, count, " active" if active else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
