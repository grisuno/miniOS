#!/usr/bin/env python3
"""test_gui_freedom_page.py -- proof that freedom-gui renders pages in its sandbox.

FreeDom shows a page only after its confined tab worker answers: a re-exec of
/proc/self/exe that installs a seccomp-bpf filter (docs/spec/kernel.md). When
any part of that chain is missing the browser fails closed with "Failed to
spawn sandboxed tab." and paints no content. This boots the image headless
and proves the chain from outside, by pixels only a working worker can make:

  1. the pages are files written in the guest (the browser turns every http
     address into https). One is a wall of capital Ms, the other lines of dots
  2. the share of dark pixels tells them apart from each other and from an
     empty page: only a worker that parsed the page gives its text
  3. the second address is typed into the bar after the first (a fresh
     worker). Its name has a capital letter, so a lost shift opens nothing

Page styles and scripts are off in FreeDom until the person allows them, so
the proof uses neither: it is what a first visit looks like.

Usage:
  python3 tools/test_gui_freedom_page.py [URL ...]

With URLs the local pages are not used: each one is opened and dumped to a PNG for
a person to judge, and only "a page was painted" is checked.

Inputs: MINIOS_IMAGE (default os.img, opened with a throwaway overlay),
MEM (default 1G), MINIOS_ACCEL (kvm when /dev/kvm is usable, else tcg),
AFTER (shell commands to run at the end, separated by `;`), CONSOLE_TAIL.
Outputs: PASS/FAIL lines, the work dir with every dump and console.txt,
exit 0 or 1.
Failure modes: no prompt, no first frame, no content origin, wrong share of ink.
"""
import os
import sys
import tempfile
import time

import test_gui_freedom as gui


class Config:
    """Every tunable of the proof in one place."""
    IMAGE = os.environ.get("MINIOS_IMAGE", gui.Config.IMAGE)
    ACCEL = os.environ.get(
        "MINIOS_ACCEL", "kvm" if os.access("/dev/kvm", os.W_OK) else "tcg")
    PAGE_FILES = ("tmp/one.html", "tmp/Two.html")
    PAGE_URLS = ("file:///tmp/one.html", "file:///tmp/Two.html")
    # Share of dark pixels in the page area for the two pages.
    INK_WALL = (0.08, 0.9)
    INK_DOTS = (0.001, 0.05)
    INK_MAX_LEVEL = 128
    LINES = 20
    WRITE_SETTLE_S = 0.2
    COLUMNS = 90
    # Page area of the content, below the tab strip and the toolbar and clear
    # of the status line and the scroll bar.
    PAGE_BOX = (20, 90, -240, 360)
    RENDER_TIMEOUT_S = 60
    POLL_S = 1.0
    LIVE_SETTLE_S = 25
    CONSOLE_TAIL = int(os.environ.get("CONSOLE_TAIL", "4000"))
    # Shell commands run after the pages, for a diagnosis (sclog 2;mem).
    AFTER = [c for c in os.environ.get("AFTER", "ps").split(";") if c]


def page(letter):
    """The lines of one page, without single quotes: the guest's shell writes
    each with echo."""
    return (["<!doctype html><title>fixture</title><p>"]
            + [letter * Config.COLUMNS + "<br>"] * Config.LINES)


PAGES = (page("M"), page("."))


def ink(path, box):
    """Share of one region's pixels that are dark."""
    from PIL import Image
    data = Image.open(path).convert("L").crop(box).tobytes()
    return sum(1 for v in data if v < Config.INK_MAX_LEVEL) / max(1, len(data))


def wait_ink(g, name, box, wanted):
    """Dump until the region's share of ink is in the wanted range."""
    end = time.time() + Config.RENDER_TIMEOUT_S
    while True:
        share = ink(g.dump(name), box())
        if wanted[0] <= share <= wanted[1] or time.time() > end:
            return share
        time.sleep(Config.POLL_S)


KEYNAMES = {":": ("shift", "semicolon"), "/": (None, "slash"),
            ".": (None, "dot"), "-": (None, "minus"),
            "?": ("shift", "slash"), "_": ("shift", "minus"), "=": (None, "equal")}


def type_url(g, url):
    """Focus the URL bar, type the URL and press Return."""
    g.chord("ctrl", "l")
    for ch in url:
        mod, key = KEYNAMES.get(ch, ("shift" if ch.isupper() else None, ch.lower()))
        if mod:
            g.chord(mod, key)
        else:
            g.tap(key)
    g.tap("ret")


def boot(work):
    """A guest on a throwaway overlay of the image."""
    image = "%s,snapshot=on" % Config.IMAGE
    gui.Config.IMAGE = image
    real = gui.subprocess.Popen

    def popen(cmd, **kw):
        return real(cmd + ["-accel", Config.ACCEL], **kw)
    gui.subprocess.Popen = popen
    try:
        return gui.Guest(work)
    finally:
        gui.subprocess.Popen = real


def main():
    urls = sys.argv[1:]
    work = tempfile.mkdtemp(prefix="gui_fdpage_")
    print("info work dir %s" % work, flush=True)
    g = boot(work)
    try:
        gui.note(g.wait_for("miniOS> ", gui.Config.BOOT_TIMEOUT_S), "guest booted to prompt")
        for name, lines in zip(Config.PAGE_FILES, PAGES):
            for i, text in enumerate(lines):
                g.send("echo '%s' %s %s" % (text, ">>" if i else ">", name),
                       settle=Config.WRITE_SETTLE_S)
        mark = len(g.snapshot())
        g.send("run freedom-gui &", settle=1.0)
        gui.note(g.wait_for("freedom: frame ok", gui.Config.FRAME_TIMEOUT_S, mark),
                 "freedom-gui presented its first frame")
        width = (gui.surface_size(g.snapshot()[mark:]) or (0, 0))[0]
        time.sleep(gui.Config.INPUT_SETTLE_S)
        origin = None
        end = time.time() + gui.Config.FRAME_TIMEOUT_S
        while origin is None and time.time() < end:
            g.send("wm list", settle=2.0)
            origin = gui.content_origin(g.snapshot()[mark:])
        gui.note(origin is not None, "wm list reports the content origin %s" % (origin,))
        if origin is None or not width:
            return 1
        g.dump("start")

        def box():
            return gui.screen_box(origin, width, Config.PAGE_BOX)
        if urls:
            for i, url in enumerate(urls):
                type_url(g, url)
                time.sleep(Config.LIVE_SETTLE_S)
                print("info %s -> %s" % (url, g.dump("live%d" % i)), flush=True)
        else:
            for url, name, wanted in zip(Config.PAGE_URLS, ("wall", "dots"),
                                         (Config.INK_WALL, Config.INK_DOTS)):
                type_url(g, url)
                share = wait_ink(g, name, box, wanted)
                gui.note(wanted[0] <= share <= wanted[1],
                         "%s rendered in its sandboxed worker (%.1f%% ink)" % (url, share * 100))
        for line in Config.AFTER:
            g.send(line, settle=2.0)
        with open(os.path.join(work, "console.txt"), "w") as f:
            f.write(g.snapshot())
        print(g.snapshot()[mark:][-Config.CONSOLE_TAIL:])
    finally:
        g.stop()
    print("result: %s" % ("FAIL (%d)" % len(gui.FAIL) if gui.FAIL else "PASS"))
    return 1 if gui.FAIL else 0


if __name__ == "__main__":
    sys.exit(main())
