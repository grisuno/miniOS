#!/usr/bin/env python3
"""test_idle.py -- a MiniOS with nothing to do leaves the processor alone.

Purpose: keep every waiting loop halting (idle_rest, docs/spec/smp-sched.md).
One loop that polls instead costs a whole host processor and warms a laptop.

Usage:   python3 tools/test_idle.py
Inputs:  os.img; needs KVM, because an emulated processor has costs of its own.
Outputs: PASS/FAIL lines: host CPU used by the guest at the prompt, during
         sleep, with FreeDom open and with four processors; the time the shell
         takes to answer a line.
Failure: exit 1 on any FAIL; without /dev/kvm prints SKIP and exits 0.
"""

import os
import shutil
import sys
import tempfile
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from test_gui_freedom import FAIL, Config as GuiConfig, Guest, note  # noqa: E402


class Config:
    """Every tunable."""
    KVM = "/dev/kvm"
    BOOT_TIMEOUT_S = 90
    SETTLE_S = 6.0
    MEASURE_S = 6.0
    BUSY_MAX = 0.15
    ANSWER_MAX_S = 0.5
    ANSWER_POLL_S = 0.005
    PROC_CPU_FIELDS = (13, 14)


def cpu_seconds(pid):
    """User plus system time a host process has used."""
    with open("/proc/%d/stat" % pid) as f:
        fields = f.read().rsplit(") ", 1)[1].split()
    first = 2
    return sum(int(fields[i - first]) for i in Config.PROC_CPU_FIELDS) / os.sysconf("SC_CLK_TCK")


def check_idle(guest, what):
    """Share of one host processor the guest uses while nothing happens."""
    time.sleep(Config.SETTLE_S)
    before = cpu_seconds(guest.proc.pid)
    time.sleep(Config.MEASURE_S)
    share = (cpu_seconds(guest.proc.pid) - before) / Config.MEASURE_S
    note(share < Config.BUSY_MAX, "%s: %.0f%% of a processor" % (what, 100 * share))


def check_answer(guest):
    """A line typed at a halted prompt is answered at once."""
    mark = len(guest.snapshot())
    start = time.time()
    guest._serial().sendall(b"echo a''wake\n")
    while guest.snapshot()[mark:].count("miniOS>") < 1 and time.time() - start < Config.BOOT_TIMEOUT_S:
        time.sleep(Config.ANSWER_POLL_S)
    took = time.time() - start
    note(took < Config.ANSWER_MAX_S, "a halted prompt answers in %.0f ms" % (1000 * took))


def session(extra, body):
    """Boot, run body(guest) at the prompt, power off."""
    work = tempfile.mkdtemp(prefix="idle_")
    guest = Guest(work, ("-accel", "kvm", *extra))
    try:
        if not guest.wait_for("miniOS>", Config.BOOT_TIMEOUT_S):
            note(False, "guest booted to prompt")
            return
        body(guest)
    finally:
        guest.stop()
        shutil.rmtree(work, ignore_errors=True)


def one_processor(guest):
    """The prompt, a browser that shows a still page, and a sleep."""
    check_idle(guest, "prompt")
    check_answer(guest)
    mark = len(guest.snapshot())
    guest.send("freedom-gui &", settle=1.0)
    note(guest.wait_for("freedom: frame ok", GuiConfig.FRAME_TIMEOUT_S, mark), "FreeDom opened")
    check_idle(guest, "FreeDom on a still page")
    guest.send("sleep 60", settle=0.5)
    check_idle(guest, "sleep")
    guest._serial().sendall(b"\x03")


def main():
    if not os.access(Config.KVM, os.R_OK | os.W_OK):
        print("SKIP: no access to %s" % Config.KVM)
        return 0
    session((), one_processor)
    session(("-smp", "4"), lambda g: check_idle(g, "prompt, four processors"))
    print("IDLE FAILURES: %d" % len(FAIL) if FAIL else "IDLE ALL PASS")
    return 1 if FAIL else 0


if __name__ == "__main__":
    sys.exit(main())
