#!/usr/bin/env python3
"""test_gui_bx3d.py -- drive the BX3D CVM games through QMP as a player.

Purpose: boot the real image, start each BX3D game fullscreen, prove that it
is actually animating while idle, that movement keys change the frame, and
that Q quits back to the shell. Then open the Start menu, type "Ride" and
launch the game from the menu. This pins both the native frame pacing
(`bx_wait`) and the foreground-CVM PS/2 ownership fix; a game frozen on its
first frame or ignoring keys fails the screenshot and exit checks.

Usage: python3 tools/test_gui_bx3d.py [--tcg]
Inputs: os.img at the repository root; QEMU and Python 3 on PATH.
Outputs: PASS/FAIL lines; exit status 0 when every check passes.
Failures: timeout, dead guest, unchanging frames, a game that does not quit,
or a Start-menu launch that never starts or exits.
"""
from __future__ import annotations

import json
import os
import socket
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HERE)


class Config:
    """Tunable timings and guest geometry."""

    image = os.path.join(REPO, "os.img")
    qemu = os.environ.get("QEMU", "qemu-system-x86_64")
    memory = "1G"
    nic = "user,model=rtl8139"
    boot_timeout = 180.0
    start_seconds = 2.4
    frame_seconds = 1.1
    idle_shots = 6
    idle_gap = 0.3
    move_seconds = 1.0
    quit_timeout = 20.0
    poll = 0.05
    socket_timeout = 0.1
    key_gap = 0.08
    menu_seconds = 0.8
    games = (
        ("ride.cvm", "ride: frames", "up", "q"),
        ("trench.cvm", "trench: frames", "up", "esc"),
        ("bob.cvm", "bob: frames", "up", "q"),
    )
    menu_launches = (
        ("Ride", "ride: frames"),
        ("Trench", "trench: frames"),
        ("Mario", "bob: frames"),
    )
    prompt = "miniOS> "


class Guest:
    """Own the QEMU guest, its serial port and its QMP channel."""

    def __init__(self, tcg: bool) -> None:
        self.work = tempfile.mkdtemp(prefix="bx3d_gui_")
        self.qmp_path = os.path.join(self.work, "qmp.sock")
        self.ser_path = os.path.join(self.work, "ser.sock")
        hold_path = os.path.join(self.work, "stdin")
        with open(hold_path, "wb"):
            pass
        self.hold = open(hold_path, "rb")
        accel = [] if tcg or not os.access("/dev/kvm", os.R_OK | os.W_OK) else [
            "-accel", "kvm"]
        self.cmd = [Config.qemu] + accel + [
            "-drive", "file=%s,format=raw,if=ide" % Config.image,
            "-m", Config.memory, "-nic", Config.nic, "-vga", "std",
            "-display", "none",
            "-serial", "unix:%s,server=on,wait=off" % self.ser_path,
            "-qmp", "unix:%s,server=on,wait=off" % self.qmp_path,
            "-no-reboot"]
        self.proc = subprocess.Popen(
            self.cmd, stdin=self.hold, stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL)
        self.ser = self._connect(self.ser_path)
        self.ser.settimeout(Config.socket_timeout)
        self.qmp = self._connect(self.qmp_path)
        self.qmp.settimeout(1.0)
        self.qbuf = b""
        self.cmd_id = 0
        self._qmp_recv_idle()
        self._qmp({"execute": "qmp_capabilities"})
        self.serial = b""
        self.shot_id = 0

    def _connect(self, path: str) -> socket.socket:
        end = time.time() + Config.boot_timeout
        while time.time() < end:
            if os.path.exists(path):
                sock = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
                sock.connect(path)
                return sock
            time.sleep(Config.poll)
        raise RuntimeError("socket not created: %s" % path)

    def _qmp_recv_idle(self) -> None:
        try:
            self.qbuf += self.qmp.recv(65536)
        except socket.timeout:
            pass

    def _qmp(self, obj: dict) -> dict:
        self.cmd_id += 1
        tag = self.cmd_id
        payload = dict(obj, id=tag)
        self.qmp.sendall(json.dumps(payload).encode() + b"\n")
        end = time.time() + 5.0
        while time.time() < end:
            self._qmp_recv_idle()
            while b"\n" in self.qbuf:
                line, self.qbuf = self.qbuf.split(b"\n", 1)
                try:
                    msg = json.loads(line)
                except ValueError:
                    continue
                if msg.get("id") == tag:
                    return msg
        raise RuntimeError("QMP command timed out: %s" % obj)

    def drain(self, timeout: float) -> None:
        end = time.time() + timeout
        while time.time() < end:
            try:
                chunk = self.ser.recv(65536)
            except socket.timeout:
                continue
            if not chunk:
                break
            self.serial += chunk

    def wait(self, marker: str, timeout: float) -> bool:
        end = time.time() + timeout
        while time.time() < end:
            self.drain(min(Config.poll, max(0.0, end - time.time())))
            if marker.encode() in self.serial:
                return True
            if self.proc.poll() is not None:
                break
        self.drain(Config.poll)
        return marker.encode() in self.serial

    def send(self, line: str) -> None:
        self.drain(Config.poll)
        self.serial = b""
        self.ser.sendall(line.encode() + b"\n")

    def key(self, qcode: str, down: bool = True) -> None:
        self._qmp({"execute": "input-send-event", "arguments": {"events": [
            {"type": "key", "data": {"down": down,
                                     "key": {"type": "qcode", "data": qcode}}}]}})
        if down:
            time.sleep(Config.key_gap)

    def tap(self, qcode: str) -> None:
        self.key(qcode, True)
        self.key(qcode, False)

    def type_text(self, text: str) -> None:
        for ch in text:
            self.tap(ch)

    def shot(self) -> bytes:
        self.shot_id += 1
        path = os.path.join(self.work, "shot%d.ppm" % self.shot_id)
        reply = self._qmp({"execute": "screendump",
                           "arguments": {"filename": path}})
        if "error" in reply:
            raise RuntimeError("screendump failed: %s" % reply)
        with open(path, "rb") as handle:
            return handle.read()

    def close(self) -> None:
        try:
            self.send("poweroff")
        except OSError:
            pass
        try:
            self.proc.wait(timeout=8)
        except subprocess.TimeoutExpired:
            self.proc.kill()
            self.proc.wait(timeout=3)
        for sock in (self.ser, self.qmp):
            try:
                sock.close()
            except OSError:
                pass
        try:
            self.hold.close()
        except OSError:
            pass


class Checks:
    """Collect PASS/FAIL lines and the failure list."""

    def __init__(self) -> None:
        self.failures = []

    def note(self, ok: bool, message: str) -> None:
        print(("PASS " if ok else "FAIL ") + message, flush=True)
        if not ok:
            self.failures.append(message)


def play_game(guest: Guest, checks: Checks, name: str, marker: str,
              move_key: str, quit_key: str) -> None:
    """Start a game, require animation and arrow input, then quit it."""
    guest.send("run %s" % name)
    time.sleep(Config.start_seconds)
    shots = [guest.shot()]
    for _ in range(Config.idle_shots - 1):
        time.sleep(Config.idle_gap)
        shots.append(guest.shot())
    idle = shots[-1]
    checks.note(len(set(shots)) > 1, "%s animates while idle" % name)
    guest.key(move_key, True)
    time.sleep(Config.move_seconds)
    moved = guest.shot()
    checks.note(moved != idle, "%s reacts to PS/2 %s" % (name, move_key))
    guest.tap(quit_key)
    guest.key(move_key, False)
    ok = guest.wait(marker, Config.quit_timeout)
    if ok:
        ok = guest.wait(Config.prompt, Config.quit_timeout)
    tail = guest.serial.decode("utf-8", "replace").strip().splitlines()
    checks.note(ok, "%s quits on %s and returns to the shell%s" %
                (name, quit_key.upper(),
                 "" if ok else " (tail: %s)" % tail[-3:]))


def main() -> int:
    tcg = "--tcg" in sys.argv[1:]
    if not os.path.exists(Config.image):
        print("test_gui_bx3d: os.img not found; run make first", file=sys.stderr)
        return 2
    checks = Checks()
    guest = Guest(tcg)
    try:
        ok = guest.wait(Config.prompt, Config.boot_timeout)
        checks.note(ok, "guest boots to the shell prompt")
        if not ok:
            return 1
        for name, marker, move_key, quit_key in Config.games:
            play_game(guest, checks, name, marker, move_key, quit_key)
        for query, marker in Config.menu_launches:
            guest.send("wm menu toggle")
            time.sleep(Config.menu_seconds)
            guest.type_text(query)
            guest.tap("ret")
            time.sleep(Config.start_seconds)
            launch_shots = [guest.shot()]
            for _ in range(Config.idle_shots - 1):
                time.sleep(Config.idle_gap)
                launch_shots.append(guest.shot())
            checks.note(len(set(launch_shots)) > 1,
                        "Start menu launches %s" % query)
            guest.tap("esc")
            ok = guest.wait(marker, Config.quit_timeout)
            checks.note(ok, "Start-menu %s quits on ESC" % query)
    finally:
        guest.close()
    if checks.failures:
        print("failed: %d (%s)" % (len(checks.failures), "; ".join(checks.failures)))
        return 1
    print("test_gui_bx3d: ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
