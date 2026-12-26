#!/usr/bin/env python3
"""profile_guest.py -- where the kernel spends its time, by sampling a guest.

Purpose: find what to make faster before changing anything. Boots os.img under
QEMU, runs one desktop scenario and, while it lasts, reads the instruction
pointer through the QEMU monitor. The kernel needs no support and is not
slowed: the samples are taken from outside.

Usage:   tools/profile_guest.py idle|drag|type|scroll [--top N] [--seconds S]
         TMPDIR must have room for the QEMU sockets.
Inputs:  os.img and kernel.elf of the same build.
Outputs: one line per place, busiest first: share of samples, then "halted",
         "program" (ring 3) or the kernel function; last, the busy share.
Failure: exit 1 when the image, the symbols or the desktop are missing.

Scenarios: idle, a still desktop; drag, the terminal window follows the
pointer in circles; type, keys go to FreeDom's address bar; scroll, FreeDom's
start page moves under the wheel.
"""

import argparse
import bisect
import collections
import json
import math
import os
import re
import shutil
import socket
import subprocess
import sys
import tempfile
import threading
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from test_gui_freedom import Config as GuiConfig, Guest, walk  # noqa: E402


class Config:
    """Every tunable."""
    ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    KERNEL = os.path.join(ROOT, "kernel.elf")
    SECONDS = 12.0
    TOP = 18
    SAMPLE_GAP_S = 0.002
    BOOT_TIMEOUT_S = 90
    BROWSER_SETTLE_S = 3
    REGISTERS = re.compile(r"RIP=([0-9a-f]+).*?CPL=(\d).*?HLT=(\d)", re.S)
    DRAG_RADIUS = 6
    DRAG_STEPS = 40
    TITLE_POINT = (300, 24)
    INPUT_GAP_S = 0.012


class Symbols:
    """Function names of kernel.elf by address."""

    def __init__(self, path):
        rows = subprocess.run(["nm", "-n", path], capture_output=True, text=True, check=True).stdout
        pairs = [(int(a, 16), n) for a, t, n in (r.split() for r in rows.splitlines() if len(r.split()) == 3)
                 if t in "tT"]
        self.addresses = [a for a, _ in pairs]
        self.names = [n for _, n in pairs]

    def name(self, address):
        i = bisect.bisect_right(self.addresses, address) - 1
        return self.names[i] if i >= 0 else hex(address)


class Monitor:
    """A second QMP connection, so that sampling never waits for input."""

    def __init__(self, path):
        self.sock = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
        self.sock.connect(path)
        self.file = self.sock.makefile("rw")
        self.file.readline()
        self.call({"execute": "qmp_capabilities"})

    def call(self, command):
        self.file.write(json.dumps(command) + "\n")
        self.file.flush()
        while True:
            answer = json.loads(self.file.readline())
            if "return" in answer or "error" in answer:
                return answer.get("return", "")

    def registers(self):
        text = self.call({"execute": "human-monitor-command", "arguments": {"command-line": "info registers"}})
        found = Config.REGISTERS.search(text)
        return (int(found[1], 16), int(found[2]), int(found[3])) if found else None


def drag(guest, stop):
    """Hold the terminal's title bar and move in circles."""
    guest.button(True)
    step = 0
    while not stop.is_set():
        angle = 2 * math.pi * step / Config.DRAG_STEPS
        guest.rel(round(Config.DRAG_RADIUS * math.cos(angle)), round(Config.DRAG_RADIUS * math.sin(angle)))
        step += 1
        time.sleep(Config.INPUT_GAP_S)
    guest.button(False)


def typing(guest, stop):
    """Keys into the focused address bar, erased again as they come."""
    while not stop.is_set():
        guest.tap("x")
        guest.tap("backspace")


def scroll(guest, stop):
    """The wheel, a stretch down and a stretch up."""
    n = 0
    while not stop.is_set():
        guest.wheel(up=(n // Config.DRAG_STEPS) % 2 == 1)
        n += 1


def browser(guest):
    """Open FreeDom and point at its page."""
    mark = len(guest.snapshot())
    guest.send("freedom-gui &", settle=1.0)
    if not guest.wait_for("freedom: frame ok", GuiConfig.FRAME_TIMEOUT_S, mark):
        raise SystemExit("profile_guest: the browser drew nothing")
    time.sleep(Config.BROWSER_SETTLE_S)


def title_bar(guest):
    """Put the pointer, which starts at the centre, on the terminal's title."""
    from PIL import Image
    width, height = Image.open(guest.dump("desk")).size
    x, y = Config.TITLE_POINT
    walk(guest, (x - width // 2, y - height // 2))


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("scenario", choices=("idle", "drag", "type", "scroll"))
    ap.add_argument("--top", type=int, default=Config.TOP)
    ap.add_argument("--seconds", type=float, default=Config.SECONDS)
    args = ap.parse_args()
    if not os.path.exists(Config.KERNEL) or not os.path.exists(GuiConfig.IMAGE):
        raise SystemExit("profile_guest: build os.img and kernel.elf first")
    symbols = Symbols(Config.KERNEL)
    work = tempfile.mkdtemp(prefix="profile_")
    socket_path = os.path.join(work, "mon.sock")
    guest = Guest(work, ("-accel", "kvm", "-qmp", "unix:%s,server=on,wait=off" % socket_path))
    try:
        if not guest.wait_for("miniOS>", Config.BOOT_TIMEOUT_S):
            raise SystemExit("profile_guest: no prompt")
        time.sleep(1)
        if args.scenario in ("type", "scroll"):
            browser(guest)
        if args.scenario == "drag":
            title_bar(guest)
        act = {"drag": drag, "type": typing, "scroll": scroll}.get(args.scenario)
        stop = threading.Event()
        worker = threading.Thread(target=act, args=(guest, stop)) if act else None
        monitor = Monitor(socket_path)
        if worker:
            worker.start()
        counts = collections.Counter()
        end = time.time() + args.seconds
        while time.time() < end:
            sample = monitor.registers()
            if sample:
                rip, ring, halted = sample
                counts["halted" if halted else "program" if ring else symbols.name(rip)] += 1
            time.sleep(Config.SAMPLE_GAP_S)
        stop.set()
        if worker:
            worker.join()
    finally:
        guest.stop()
        shutil.rmtree(work, ignore_errors=True)
    total = sum(counts.values())
    for name, n in counts.most_common(args.top):
        print("%6.2f%%  %s" % (100.0 * n / total, name))
    print("busy %.1f%% of %d samples" % (100.0 * (total - counts["halted"]) / total, total))


if __name__ == "__main__":
    main()
