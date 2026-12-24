#!/usr/bin/env python3
"""check_arch_coupling.py - gate on x86 coupling outside the architecture layer.

Purpose: MiniOS is x86-64 today; a RISC-V or other port needs the arch-specific
code to live behind arch/ and headers/arch/. This tool counts, per source file
outside those layers, the lines that reach straight into x86: inline assembly,
port I/O and x86 register or instruction names. The counts are compared with a
committed baseline, so coupling can fall but never grow unnoticed.

Usage:
    python3 tools/check_arch_coupling.py            gate: fail when a file grew
    python3 tools/check_arch_coupling.py --update   rewrite the baseline
    python3 tools/check_arch_coupling.py --report   print the per-file table

Inputs: the kernel sources under the repository root (progs/, third_party/,
tools/ and arch layers are out of scope), and tools/arch_coupling_baseline.json.
Outputs: exit 0 when no file exceeds its baseline, 1 otherwise, 2 on bad input.
Failure modes: a missing or malformed baseline is reported with exit 2; a new
file with any coupling counts against a baseline of zero.
"""

import argparse
import json
import re
import sys
from pathlib import Path


class Config:
    """Every tunable of the gate in one place."""

    ROOT = Path(__file__).resolve().parent.parent
    BASELINE = Path(__file__).resolve().parent / "arch_coupling_baseline.json"
    SUFFIXES = (".c", ".h", ".S")
    EXCLUDED_PREFIXES = ("progs/", "third_party/", "tools/", "arch/", "headers/arch/", "docs/", "mcp/", "build/")
    PATTERNS = (
        re.compile(r"__asm__|asm\s+volatile|\basm\s*\("),
        re.compile(r"\b(?:hal_)?(?:inb|outb|inw|outw|inl|outl)\s*\("),
        re.compile(r"\b(?:rdmsr|wrmsr|cpuid|rdtsc|invlpg|swapgs)\b"),
        re.compile(r"\b(?:cr0|cr2|cr3|cr4)\b"),
    )
    EXIT_OK = 0
    EXIT_GROWN = 1
    EXIT_BAD_INPUT = 2


def scan(root):
    """Return {relative path: coupled line count} for every in-scope file."""
    counts = {}
    for path in sorted(root.rglob("*")):
        if path.suffix not in Config.SUFFIXES or not path.is_file():
            continue
        rel = path.relative_to(root).as_posix()
        if rel.startswith(Config.EXCLUDED_PREFIXES):
            continue
        hits = 0
        for line in path.read_text(errors="replace").splitlines():
            if any(p.search(line) for p in Config.PATTERNS):
                hits += 1
        if hits:
            counts[rel] = hits
    return counts


def load_baseline():
    """Read the committed baseline, or raise ValueError when unusable."""
    try:
        data = json.loads(Config.BASELINE.read_text())
    except (OSError, json.JSONDecodeError) as exc:
        raise ValueError("baseline unreadable: %s" % exc)
    if not isinstance(data, dict) or not all(isinstance(v, int) for v in data.values()):
        raise ValueError("baseline must map file names to integers")
    return data


def main(argv):
    """Entry point; returns the process exit status."""
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--update", action="store_true", help="rewrite the baseline")
    parser.add_argument("--report", action="store_true", help="print the per-file table")
    args = parser.parse_args(argv)
    counts = scan(Config.ROOT)
    if args.update:
        Config.BASELINE.write_text(json.dumps(counts, indent=2, sort_keys=True) + "\n")
        print("arch coupling baseline written: %d files, %d lines" % (len(counts), sum(counts.values())))
        return Config.EXIT_OK
    if args.report:
        for name, n in sorted(counts.items(), key=lambda kv: -kv[1]):
            print("%5d  %s" % (n, name))
        print("total %d lines in %d files" % (sum(counts.values()), len(counts)))
        return Config.EXIT_OK
    try:
        baseline = load_baseline()
    except ValueError as exc:
        print("check_arch_coupling: %s" % exc, file=sys.stderr)
        return Config.EXIT_BAD_INPUT
    grown = [(n, baseline.get(n, 0), c) for n, c in counts.items() if c > baseline.get(n, 0)]
    for name, old, new in grown:
        print("check_arch_coupling: %s grew %d -> %d" % (name, old, new))
    if grown:
        return Config.EXIT_GROWN
    print("check_arch_coupling: ok (%d lines in %d files)" % (sum(counts.values()), len(counts)))
    return Config.EXIT_OK


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
