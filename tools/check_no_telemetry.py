"""No-telemetry gate for the first-party runtime sources.

MiniOS never reports to anyone: nothing the kernel or a shipped program does
by default may name a remote service. This gate scans the first-party runtime
sources and fails on any URL literal whose host is not on the placeholder
allowlist, and on any telemetry vocabulary. Build-time helpers (tools/*.sh
fetching a pinned upstream the user asked to build) and vendored third-party
trees are out of scope: they run on the developer host, never in the OS.

Usage: python3 tools/check_no_telemetry.py
Inputs: the glob list in Config.scan_globs, relative to the repository root.
Outputs: one FAIL line per finding, or a single ok line.
Failure modes: a URL literal with a host outside Config.allowed_hosts, or a
word from Config.forbidden_words, in a scanned file. Fix the source or, when
the host is a test placeholder, add it to Config.allowed_hosts with a reason.
"""

import glob
import re
import sys


class Config:
    """Centralized tunables for the telemetry gate."""

    scan_globs = (
        "*.c", "*.h", "net/*.c", "net/*.h", "kernel/*.c", "kernel/*.h",
        "drivers/*.c", "drivers/*.h", "fs/*.c", "fs/*.h", "arch/*.c",
        "arch/*.h", "headers/*.h", "progs/src/*.c", "progs/src/*.h",
        "progs/src/*.py", "progs/src/*.lua", "progs/*.c", "progs/*.h",
        "progs/freedomui/*.c", "progs/freedomui/*.h",
    )
    allowed_hosts = {
        "host": "documentation placeholder in a URL parser test",
        "example.com": "RFC 2606 reserved name used by the python selftest",
        "10.0.2.2": "QEMU user-network gateway, the host under test",
    }
    forbidden_words = (
        "telemetry", "analytics", "phone-home", "phone_home", "crash_report",
        "usage_stats", "beacon",
    )
    url_pattern = re.compile(r"https?://([A-Za-z0-9._-]+)")
    encoding = "utf-8"
    ok_message = "check_no_telemetry: ok"


def scan_files(cfg):
    """Return the sorted unique list of files matched by the scan globs."""
    found = set()
    for pattern in cfg.scan_globs:
        found.update(glob.glob(pattern))
    return sorted(found)


def check_file(path, cfg):
    """Return the list of FAIL messages for one file."""
    problems = []
    with open(path, "r", encoding=cfg.encoding, errors="ignore") as handle:
        for number, line in enumerate(handle, 1):
            for host in cfg.url_pattern.findall(line):
                if host not in cfg.allowed_hosts:
                    problems.append(
                        "FAIL %s:%d external host %s" % (path, number, host))
            lowered = line.lower()
            for word in cfg.forbidden_words:
                if word in lowered:
                    problems.append(
                        "FAIL %s:%d telemetry word %r" % (path, number, word))
    return problems


def main():
    """Run the gate and return the process exit status."""
    cfg = Config()
    problems = []
    for path in scan_files(cfg):
        problems.extend(check_file(path, cfg))
    if problems:
        print("\n".join(problems))
        return 1
    print(cfg.ok_message)
    return 0


if __name__ == "__main__":
    sys.exit(main())
