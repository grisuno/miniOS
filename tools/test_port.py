#!/usr/bin/env python3
"""test_port.py -- boots a device-tree kernel on QEMU virt and checks the port.

Purpose: BDD for docs/spec/portability.md, "Device-tree ports". Every machine
variant must reach the shell with display, disk, network and clock, run the
self test (progs/port/porttest.c) as a program, survive programs that
misbehave, honour Ctrl+C, return all program memory and power off.

Usage:   python3 tools/test_port.py arm64|riscv64 [--only SUBSTRING]
Inputs:  <port>.img and os.img in the repository root (`make <port>`, `make`).
         QEMU_ARM64, QEMU_RISCV64: emulator command, split like a shell line,
         default qemu-system-aarch64 and qemu-system-riscv64.
Output:  one PASS or FAIL line per property; exit 1 when any failed, 0 when
         all passed or when the emulator is absent (reported as SKIP).
"""
import argparse
import os
import re
import shlex
import shutil
import subprocess
import sys
import threading
import time
import typing


class Port(typing.NamedTuple):
    """How to start one port: emulator variable, its default, machines."""
    variable: str
    emulator: str
    machines: tuple

    def command(self):
        """The emulator command as a list."""
        return shlex.split(os.environ.get(self.variable, self.emulator))


class Config:
    """Every tunable of the suite in one place."""
    ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
    DISK = os.path.join(ROOT, "os.img")
    PROMPT = "miniOS> "
    BOOT_TIMEOUT_S = 60
    COMMAND_TIMEOUT_S = 30
    EXIT_TIMEOUT_S = 10
    SPIN_SETTLE_S = 1.0
    POLL_S = 0.02
    CTRL_C = b"\x03"
    LEAK_MAX_KB = 64
    DESKTOP_PROGRAMS = ("settings", "vedit", "file", "paint", "minicraft", "freedomui")
    LANGUAGES = (("lisp -e '(+ 40 2)'", "42"), ("lua -e 'print(6 * 7)'", "42"),
                 ("micropython src/test_py.py", "PASS"),
                 ("doomgeneric.elf mini_autoframes 60", "played 60 frames"))
    BROWSER_COMMAND = "freedom-gui --dump-dom docs/index.html > tmp/page.txt"
    BROWSER_CHECK = ("lua -e 'print(io.open(\"tmp/page.txt\"):read(\"a\")"
                     ":find(\"Isolated Session: Local Storage\", 1, true) ~= nil)'")
    BROWSER_ANSWER = "true"
    NOT_SHIPPED = "command not found"
    PORTS = {
        "arm64": Port("QEMU_ARM64", "qemu-system-aarch64", (
            ("gicv2 el1", ["-cpu", "cortex-a72", "-m", "1G"]),
            ("gicv2 el2 256 MB", ["-M", "virtualization=on", "-cpu", "cortex-a72", "-m", "256M"]),
            ("gicv3 el1 4 GB", ["-M", "gic-version=3", "-cpu", "neoverse-n1", "-m", "4G"]),
            ("gicv3 el2 modern virtio", ["-M", "gic-version=3,virtualization=on", "-cpu", "cortex-a72",
                                         "-m", "1G", "-global", "virtio-mmio.force-legacy=false"]),
        )),
        "riscv64": Port("QEMU_RISCV64", "qemu-system-riscv64", (
            ("sv39 1 GB", ["-m", "1G"]),
            ("256 MB", ["-m", "256M"]),
            ("4 GB modern virtio", ["-m", "4G", "-global", "virtio-mmio.force-legacy=false"]),
            ("4 harts, no sstc or vector", ["-smp", "4", "-cpu", "rv64,sstc=off,v=off", "-m", "1G"]),
        )),
    }


def kernel_path(port):
    """Image `make <port>` leaves in the repository root."""
    return os.path.join(Config.ROOT, port + ".img")


class Guest:
    """One emulated machine with its shell on a pipe."""

    def __init__(self, port, extra):
        cmd = Config.PORTS[port].command() + ["-M", "virt"] + extra + [
            "-display", "none", "-serial", "stdio", "-no-reboot", "-kernel", kernel_path(port),
            "-device", "ramfb", "-device", "virtio-keyboard-device", "-device", "virtio-tablet-device",
            "-drive", "file=%s,format=raw,snapshot=on,if=none,id=disk" % Config.DISK,
            "-device", "virtio-blk-device,drive=disk",
            "-netdev", "user,id=net", "-device", "virtio-net-device,netdev=net",
            "-device", "virtio-rng-device"]
        self.proc = subprocess.Popen(cmd, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                                     stderr=subprocess.STDOUT)
        self.data = bytearray()
        threading.Thread(target=self._read, daemon=True).start()

    def _read(self):
        for chunk in iter(lambda: self.proc.stdout.read1(4096), b""):
            self.data.extend(chunk)

    def text(self, since=0):
        """Console output from a byte offset, without carriage returns."""
        return bytes(self.data[since:]).decode("utf-8", "replace").replace("\r", "")

    def wait_prompt(self, since, timeout):
        """Text up to the next prompt, or None when it does not come."""
        end = time.monotonic() + timeout
        while time.monotonic() < end:
            text = self.text(since)
            if Config.PROMPT in text:
                return text[:text.index(Config.PROMPT)]
            if self.proc.poll() is not None:
                break
            time.sleep(Config.POLL_S)
        return None

    def raw(self, data):
        """Type bytes on the serial line."""
        self.proc.stdin.write(data)
        self.proc.stdin.flush()

    def run(self, line):
        """Output of one shell command, empty when the prompt never returns."""
        mark = len(self.data)
        self.raw(line.encode() + b"\r")
        return self.wait_prompt(mark, Config.COMMAND_TIMEOUT_S) or ""

    def stop(self):
        """End the emulator this object started."""
        if self.proc.poll() is None:
            self.proc.kill()
        self.proc.wait()


class Suite:
    """Runs the checks and counts failures."""

    def __init__(self, port):
        self.port = port
        self.failures = 0

    def check(self, ok, what, detail=""):
        """Report one property."""
        print("    %s  %s" % ("PASS" if ok else "FAIL", what), flush=True)
        if not ok:
            self.failures += 1
            if detail:
                print("          got: %s" % detail.strip()[-600:], flush=True)

    @staticmethod
    def heap_kb(guest):
        """Kernel heap in use, from the `mem` command."""
        found = re.search(r"heap used=(\d+)K", guest.run("mem"))
        return int(found.group(1)) if found else -1

    def several(self, guest):
        """Programs that take turns, end each other and start each other."""
        mark = len(guest.data)
        guest.run("run porttest keep 3 &")
        guest.run("run porttest spin &")
        out = guest.run("porttest keep 5")
        self.check("keep: ok" in out, "a program is not disturbed by two others", out)
        guest.run("sleep 3")
        done = guest.text(mark)
        self.check(done.count("keep: ok") == 2 and "FAILED" not in done, "nor is one in the background", done)
        jobs = guest.run("jobs")
        spin = re.search(r"job pid (\d+) \S+ porttest", jobs)
        self.check(spin is not None, "jobs lists a busy program while the shell answers", jobs)
        if spin:
            guest.run("kill " + spin.group(1))
            guest.run("sleep 1")
            self.check("jobs: none" in guest.run("jobs"), "kill ends it")
        out = guest.run("porttest child")
        self.check("child: ok" in out, "a program starts another and gets its output", out)
        out = guest.run("mrun porttest porttest")
        self.check(out.count("exit code: 0") == 2, "two self tests at once", out)
        guest.run("run porttest read-kernel &")
        guest.run("sleep 1")
        self.check("code: 139" in guest.text(mark),
                   "a bad access in the background ends only that program")

    def browser(self, guest):
        """The full browser reads a page in a confined process of its own. It
        runs first: loading it reaches memory no smaller program does, which
        the self test's hardware checks then find intact."""
        out = guest.run(Config.BROWSER_COMMAND)
        if Config.NOT_SHIPPED in out:
            print("SKIP freedom-gui: not built (tools/arm64_deps.sh)")
            return
        page = guest.run(Config.BROWSER_CHECK)
        guest.run("rm tmp/page.txt")
        self.check(Config.BROWSER_ANSWER in page.split() and "exit code: 0" in out, "the full browser reads a page", out)

    def processes(self, guest):
        """fork, exec and threads through the C library, and their ends."""
        out = guest.run("portproc")
        if Config.NOT_SHIPPED in out:
            print("SKIP portproc: not built (no cross C library)")
            return
        self.check("portproc: all passed" in out and "exit code: 0" in out, "fork, exec and threads", out)
        out = guest.run("bsdsec violate")
        self.check("pledge: pid 0" in out and "survived" not in out, "pledge ends a foreground program", out)
        out = guest.run("bsdsec")
        self.check("bsdsec: all ok" in out and "FAIL" not in out, "pledge and unveil", out)
        before = self.heap_kb(guest)
        out = guest.run("mrun portproc portproc")
        self.check(out.count("portproc: all passed") == 2 and out.count("exit code: 0") == 2,
                   "two process tests at once", out)
        mark = len(guest.data)
        guest.raw(b"portproc threads 5\r")
        time.sleep(Config.SPIN_SETTLE_S)
        guest.raw(Config.CTRL_C)
        out = guest.wait_prompt(mark, Config.COMMAND_TIMEOUT_S) or ""
        self.check("waiting" in out and "exit code: 130" in out, "Ctrl+C ends sleeping threads", out)
        guest.run("run portproc threads 5 &")
        guest.run("sleep 1")
        job = re.search(r"job pid (\d+) \S+ portproc", guest.run("jobs"))
        if job:
            guest.run("kill " + job.group(1))
            guest.run("sleep 1")
        self.check(job is not None and "jobs: none" in guest.run("jobs"), "kill ends every thread")
        after = self.heap_kb(guest)
        self.check(0 < after <= before + Config.LEAK_MAX_KB,
                   "their memory is returned (%d KB before, %d KB after)" % (before, after))

    def machine(self, name, extra):
        """Every property on one machine variant."""
        print("--- %s %s" % (self.port, name), flush=True)
        guest = Guest(self.port, extra)
        try:
            boot = guest.wait_prompt(0, Config.BOOT_TIMEOUT_S)
            self.check(boot is not None, "boots to the shell", guest.text())
            if boot is None:
                return
            for marker in ("fb: 1280x800", "minifs: mounted", "net: backend=virtio",
                           "input: 2 virtio devices", "timer: 100 Hz"):
                self.check(marker in boot, marker, boot)
            self.browser(guest)
            before = self.heap_kb(guest)
            out = guest.run("porttest")
            self.check("porttest: all passed" in out and "FAIL" not in out, "self test", out)
            for mode, code in (("write-text", 139), ("read-kernel", 139), ("illegal", 132)):
                out = guest.run("porttest %s" % mode)
                self.check("exit code: %d" % code in out, "%s ends only the program" % mode, out)
            mark = len(guest.data)
            guest.raw(b"porttest spin\r")
            time.sleep(Config.SPIN_SETTLE_S)
            guest.raw(Config.CTRL_C)
            out = guest.wait_prompt(mark, Config.COMMAND_TIMEOUT_S) or ""
            self.check("exit code: 130" in out, "Ctrl+C ends a busy loop", out)
            self.several(guest)
            self.processes(guest)
            after = self.heap_kb(guest)
            self.check(before > 0 and 0 < after <= before + Config.LEAK_MAX_KB,
                       "program memory is returned (%d KB before, %d KB after)" % (before, after))
            for program in Config.DESKTOP_PROGRAMS:
                out = guest.run("%s --selftest" % program)
                if Config.NOT_SHIPPED in out:
                    print("SKIP %s: not built (no cross C library)" % program)
                    continue
                self.check("exit code: 0" in out, "%s passes its self test" % program, out)
            for line, answer in Config.LANGUAGES:
                out = guest.run(line)
                if Config.NOT_SHIPPED in out:
                    print("SKIP %s: not built (no cross C library)" % line.split()[0])
                    continue
                self.check(answer in out and "exit code: 0" in out and "FAIL" not in out, line, out)
            mark = len(guest.data)
            guest.raw(b"porttest echo\r")
            time.sleep(Config.SPIN_SETTLE_S)
            guest.raw(b"hollo\x7f\x7f\x7f\x7fello\r")
            out = guest.wait_prompt(mark, Config.COMMAND_TIMEOUT_S) or ""
            self.check("line: hello" in out, "a program reads an edited line", out)
            out = guest.run("net ping 10.0.2.2")
            self.check("reply from 10.0.2.2" in out, "ping", out)
            guest.raw(b"poweroff\r")
            try:
                code = guest.proc.wait(Config.EXIT_TIMEOUT_S)
            except subprocess.TimeoutExpired:
                code = None
            self.check(code == 0, "powers off", guest.text()[-300:])
        finally:
            guest.stop()


def main():
    """Parse arguments, run the machines, return the exit status."""
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("port", choices=sorted(Config.PORTS))
    parser.add_argument("--only", default="", help="run machines whose name contains this")
    args = parser.parse_args()
    port = Config.PORTS[args.port]
    if shutil.which(port.command()[0]) is None:
        print("SKIP: %s not found (set %s)" % (port.command()[0], port.variable))
        return 0
    for path in (kernel_path(args.port), Config.DISK):
        if not os.path.exists(path):
            print("test_port: %s missing, build it first" % path, file=sys.stderr)
            return 1
    suite = Suite(args.port)
    for name, extra in port.machines:
        if args.only in name:
            suite.machine(name, extra)
    print("%s: %s" % (args.port, "%d FAILED" % suite.failures if suite.failures else "all passed"))
    return 1 if suite.failures else 0


if __name__ == "__main__":
    sys.exit(main())
