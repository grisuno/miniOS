#!/usr/bin/env python3
"""test_gui_term.py -- the desktop stays live under a busy program.

Boots MiniOS headless and runs a Lua program that prints a few wide lines in
one burst and then loops without another system call. Terminal output is
painted a little after it is written (docs/spec/performance.md, "Scrolling
console output"), so the frame must still show every line; and the taskbar
clock must move, which needs the tick to reach the desktop (smp-sched.md,
"One clock").

Usage: python3 tools/test_gui_term.py
Needs os.img, QEMU and Pillow. Exits 0 printing TERM OK, 1 otherwise.
"""
import os
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from test_gui_wm import Guest

from PIL import Image, ImageChops


class Config:
    """Every tunable of the test in one place."""
    LINES = 6
    COLUMNS = 70
    COMMAND = "lua -e \"for i = 1, %d do print(('@'):rep(%d)) end while true do end\"" % (LINES, COLUMNS)
    BOOT_TIMEOUT_S = 120
    SETTLE_S = 3.0
    CLOCK_WAIT_S = 3.0
    # Bright pixels an "@" adds to the rows through its middle, at least.
    BRIGHT_PER_CHAR = 2
    GREEN_MIN = 200
    OTHER_MAX = 80
    TASKBAR_PX = 24
    CLOCK_PX = 100


def full_lines(frame):
    """Terminal lines full of "@", each one unbroken band of bright pixel rows."""
    width, height = frame.size
    pixels = frame.load()
    lines, inside = 0, False
    for y in range(height):
        ink = sum(1 for x in range(width) if pixels[x, y][1] >= Config.GREEN_MIN
                  and pixels[x, y][0] <= Config.OTHER_MAX and pixels[x, y][2] <= Config.OTHER_MAX)
        full = ink >= Config.BRIGHT_PER_CHAR * Config.COLUMNS
        lines += full and not inside
        inside = full
    return lines


def main():
    """Run the program, look at two frames, return the exit status."""
    guest = Guest()
    try:
        if not guest.wait_prompt(Config.BOOT_TIMEOUT_S):
            print("TERM FAIL (no boot prompt)")
            return 1
        guest.send(Config.COMMAND, settle=Config.SETTLE_S)
        first = Image.open(guest.dump("term_first")).convert("RGB")
        time.sleep(Config.CLOCK_WAIT_S)
        second = Image.open(guest.dump("term_second")).convert("RGB")
    finally:
        guest.stop()
    shown = full_lines(second)
    width, height = second.size
    clock = (width - Config.CLOCK_PX, height - Config.TASKBAR_PX, width, height)
    moves = ImageChops.difference(first.crop(clock), second.crop(clock)).getbbox() is not None
    print("lines shown %d of %d, clock %s" % (shown, Config.LINES, "moves" if moves else "stopped"))
    if shown == Config.LINES and moves:
        print("TERM OK")
        return 0
    print("TERM FAIL")
    return 1


if __name__ == "__main__":
    sys.exit(main())
