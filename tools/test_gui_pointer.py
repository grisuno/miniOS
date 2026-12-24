#!/usr/bin/env python3
"""test_gui_pointer.py -- mouse buttons and wheel, and the options over them.

Boots MiniOS headless and injects real button and wheel events: the left
button opens the start menu, the wheel turned up shows older terminal text
and turned down does not, and `left_handed` and `natural_scroll`
(docs/spec/desktop.md, "Settings") exchange exactly those.

Usage: python3 tools/test_gui_pointer.py
Needs os.img, QEMU and Pillow. Exits 0 printing POINTER OK, 1 otherwise.
"""
import os
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from test_gui_wm import Guest

from PIL import Image, ImageChops


class Config:
    """Every tunable of the test in one place."""
    BOOT_TIMEOUT_S = 120
    SETTLE_S = 1.0
    PRESS_S = 0.2
    NOTCH_S = 0.1
    NOTCHES = 3
    NOTCHES_TO_END = 12
    TO_CORNER = 12
    CORNER_STEP = 100
    START_BUTTON = (20, -8)
    MENU_AREA = (0, 480, 400, 735)
    SCROLLBAR_AREA = (620, 32, 634, 480)
    LONG_OUTPUT = "ls"


class Pointer:
    """Button and wheel events for one guest, and what they changed."""

    def __init__(self, guest):
        self.guest = guest

    def button(self, name, down):
        """Press or release one button; the wheel is two of them."""
        self.guest.qmp_cmd({"execute": "input-send-event", "arguments": {"events": [
            {"type": "btn", "data": {"down": down, "button": name}}]}})

    def click(self, name):
        """Press, hold for a desktop tick, release."""
        self.button(name, True)
        time.sleep(Config.PRESS_S)
        self.button(name, False)
        time.sleep(Config.SETTLE_S)

    def turn(self, name, notches):
        """Turn the wheel one notch at a time."""
        for _ in range(notches):
            self.button(name, True)
            self.button(name, False)
            time.sleep(Config.NOTCH_S)
        time.sleep(Config.SETTLE_S)

    def changes(self, area, action):
        """Whether an action changes an area of the screen."""
        frames = []
        for name in ("pointer_before", "pointer_after"):
            if frames:
                action()
            frames.append(Image.open(self.guest.dump(name)).convert("RGB").crop(area))
        return ImageChops.difference(*frames).getbbox() is not None


def check(pointer):
    """Yield (what, passed) for every rule."""
    guest = pointer.guest
    for hand, opens, ignored in (("off", "left", "right"), ("on", "right", "left")):
        guest.send("set left_handed " + hand, settle=Config.SETTLE_S)
        for _ in range(Config.TO_CORNER):
            guest.rel(-Config.CORNER_STEP, Config.CORNER_STEP)
        guest.rel(*Config.START_BUTTON)
        yield ("left_handed %s: %s button does not open the menu" % (hand, ignored),
               not pointer.changes(Config.MENU_AREA, lambda: pointer.click(ignored)))
        yield ("left_handed %s: %s button opens the menu" % (hand, opens),
               pointer.changes(Config.MENU_AREA, lambda: pointer.click(opens)))
        pointer.click(opens)
    guest.send("set left_handed off", settle=Config.SETTLE_S)
    guest.send(Config.LONG_OUTPUT, settle=Config.SETTLE_S)
    for natural, older, newer in (("off", "wheel-up", "wheel-down"), ("on", "wheel-down", "wheel-up")):
        guest.send("set natural_scroll " + natural, settle=Config.SETTLE_S)
        yield ("natural_scroll %s: %s stays at the end" % (natural, newer),
               not pointer.changes(Config.SCROLLBAR_AREA, lambda: pointer.turn(newer, Config.NOTCHES)))
        yield ("natural_scroll %s: %s shows older text" % (natural, older),
               pointer.changes(Config.SCROLLBAR_AREA, lambda: pointer.turn(older, Config.NOTCHES)))
        pointer.turn(newer, Config.NOTCHES_TO_END)


def main():
    """Boot, run every check, return the exit status."""
    guest = Guest()
    failed = 0
    try:
        if not guest.wait_prompt(Config.BOOT_TIMEOUT_S):
            print("POINTER FAIL (no boot prompt)")
            return 1
        for what, passed in check(Pointer(guest)):
            print(("PASS " if passed else "FAIL ") + what)
            failed += not passed
    finally:
        guest.stop()
    print("POINTER FAIL" if failed else "POINTER OK")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
