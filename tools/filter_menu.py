"""Keep only the dock and start-menu entries an image can run.

Purpose: progs/etc/shortcuts and progs/etc/startmenu list every program of the
x86-64 image. A port that ships fewer programs would offer icons that open
nothing.

Usage: filter_menu.py FILE... -- [PROGRAM | OLD=NEW]...
Input: menu files whose last |-separated field is a shell command, and the
names of the programs present. OLD=NEW runs NEW where the entry names OLD.
Output: the files are rewritten in place. Comments, builtin commands and the
order of the entries are kept.
Failure: exit status 2 and a message for wrong arguments or a missing file.
"""

import sys


class Config:
    """Tunable values."""

    builtins = ("wm", "mtop")
    launchers = ("run",)
    separator = "|"
    comment = "#"


def rewrite_command(command, present, alias):
    """Return the command to keep, or None when its program is absent."""
    words = command.split()
    index = 1 if len(words) > 1 and words[0] in Config.launchers else 0
    if not words:
        return None
    if words[index] in alias:
        words[index] = alias[words[index]]
        return " ".join(words)
    if words[index] in present or words[index] in Config.builtins:
        return command
    return None


def filter_lines(lines, present, alias):
    """Return the lines whose program exists."""
    kept = []
    for line in lines:
        fields = line.rstrip("\n").split(Config.separator)
        if line.startswith(Config.comment) or len(fields) < 2:
            kept.append(line)
            continue
        command = rewrite_command(fields[-1], present, alias)
        if command is not None:
            kept.append(Config.separator.join(fields[:-1] + [command]) + "\n")
    return kept


def main(argv):
    """Entry point; returns the exit status."""
    if "--" not in argv or argv.index("--") == 0:
        print("usage: filter_menu.py FILE... -- [PROGRAM | OLD=NEW]...", file=sys.stderr)
        return 2
    split = argv.index("--")
    alias = dict(a.split("=", 1) for a in argv[split + 1:] if "=" in a)
    present = {a for a in argv[split + 1:] if "=" not in a}
    for path in argv[:split]:
        try:
            with open(path, encoding="utf-8") as source:
                lines = source.readlines()
            with open(path, "w", encoding="utf-8") as target:
                target.writelines(filter_lines(lines, present, alias))
        except OSError as error:
            print(f"filter_menu: {error}", file=sys.stderr)
            return 2
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
