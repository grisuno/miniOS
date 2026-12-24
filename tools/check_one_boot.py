#!/usr/bin/env python3
"""check_one_boot.py - judge a transcript of `sh src/test_all.sh`.

Purpose: the in-system suite prints a PASS marker after each command whether
or not the command worked, because the shell has no conditionals. This tool
reads the console transcript and checks the exit codes instead.

Usage: tools/boot_run.sh "sh src/test_all.sh" --timeout 200
       python3 tools/check_one_boot.py boot_run.log
       python3 tools/check_one_boot.py --selftest

Input:   the transcript of one run.
Output:  one line per problem, then a summary line.
Failure: exit 1 when the suite did not finish, a command returned an exit
         code other than the expected one, a program printed FAIL, or the
         shell did not find a command. Exit 2 when the file cannot be read.
"""
import re
import sys


class Config:
    """Markers and the exit codes that are correct for them."""

    DONE = "PASS: ALL-TESTS-DONE"
    MARKER = re.compile(r"^PASS: (\S+)")
    EXIT = re.compile(r"exit code: (-?\d+)")
    TROUBLE = re.compile(r"\bFAIL\b|command not found:|run: not found:")
    FIB_RESULT = 55
    MEMORY_FAULT = 139
    EXPECTED = {
        "run-elf-ok": FIB_RESULT,
        "bare-elf-ok": FIB_RESULT,
        "heap-stability-ok": FIB_RESULT,
        "nx-ok": MEMORY_FAULT,
        "selfhost-run-ok": FIB_RESULT,
        "lzss-error-ok": 1,
        "lz4-error-ok": 1,
        "lxhello-ok": 1,
        "cpl-ok": 3,
        "cvm-fib-ok": FIB_RESULT,
        "strace-ok": 1,
        "ltrace-ok": 1,
    }


def judge(text):
    """Return (markers, problems) for one transcript."""
    problems = []
    codes = []
    markers = 0
    for line in text.replace("\r", "").splitlines():
        if Config.TROUBLE.search(line):
            problems.append("reported by a program: " + line.strip()[:120])
        found = Config.EXIT.search(line)
        if found:
            codes.append(int(found.group(1)))
        marker = Config.MARKER.match(line)
        if not marker:
            continue
        markers += 1
        name = marker.group(1)
        if codes:
            want = Config.EXPECTED.get(name, 0)
            if codes[-1] != want:
                problems.append("%s: exit code %d, expected %d" % (name, codes[-1], want))
        codes = []
    if Config.DONE not in text:
        problems.append("the suite did not finish")
    return markers, problems


def selftest():
    """Check the judge against small transcripts."""
    good = "exit code: 0\nPASS: a-ok\nexit code: 3\nPASS: cpl-ok\n" + Config.DONE + "\n"
    assert judge(good) == (3, [])
    assert len(judge("exit code: 1\nPASS: a-ok\n" + Config.DONE)[1]) == 1
    assert len(judge("fptest: FAIL (x)\nPASS: a-ok\n" + Config.DONE)[1]) == 1
    assert len(judge("PASS: a-ok\n")[1]) == 1
    print("check_one_boot: selftest ok")
    return 0


def main(argv):
    """Entry point."""
    if len(argv) != 2:
        print(__doc__)
        return 2
    if argv[1] == "--selftest":
        return selftest()
    try:
        with open(argv[1], "rb") as handle:
            text = handle.read().decode("utf-8", "replace")
    except OSError as error:
        print("check_one_boot: %s" % error)
        return 2
    markers, problems = judge(text)
    for problem in problems:
        print("check_one_boot: " + problem)
    print("check_one_boot: %d markers, %d problems" % (markers, len(problems)))
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
