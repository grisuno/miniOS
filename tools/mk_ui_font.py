#!/usr/bin/env python3
"""mk_ui_font.py -- bake a TrueType face into the desktop's UI font file.

Purpose: the kernel draws interface text (taskbar, start menu) from a small
antialiased font it reads at desktop start (kernel/ui_font.c). This tool
rasterizes the face once, on the host, so the kernel carries no TrueType
code.

Usage:   python3 tools/mk_ui_font.py FACE.ttf OUT.fnt [--size PX] [--cell WxH]
         --cell gives every glyph the same cell, for terminal text
         (headers/ui_font.h, TERM_FONT_PATH), the line centred in it.
Inputs:  a TrueType face; FreeType through Pillow.
Output:  the MUF1 file documented in headers/ui_font.h.
Failure: exits 1 with a message when Pillow or the face is missing or a
         glyph does not fit the format; nothing is written.
"""
import argparse
import os
import struct
import sys


class Config:
    """Every tunable of the format; mirrored by headers/ui_font.h."""

    MAGIC = b"MUF1"
    DEFAULT_SIZE = 13
    RANGES = ((0x20, 0x7F), (0xA0, 0x100))
    MAX_CELL = 32
    HEADER = "<4sBBHHH"
    GLYPH = "<BBI"


def rasterize(face_path, size, fixed=None):
    """Return (height, baseline, [(advance, rows)]) for Config.RANGES. fixed
    is a (width, height) every glyph gets, or None for the face's own."""
    from PIL import Image, ImageDraw, ImageFont
    font = ImageFont.truetype(face_path, size)
    ascent, descent = font.getmetrics()
    height = fixed[1] if fixed else ascent + descent
    top = (height - ascent - descent) // 2
    if height > Config.MAX_CELL:
        raise ValueError("line height %d exceeds %d" % (height, Config.MAX_CELL))
    glyphs = []
    for first, end in Config.RANGES:
        for code in range(first, end):
            advance = fixed[0] if fixed else max(1, round(font.getlength(chr(code))))
            if advance > Config.MAX_CELL:
                raise ValueError("glyph U+%04X is %d wide" % (code, advance))
            cell = Image.new("L", (advance, height), 0)
            ImageDraw.Draw(cell).text((0, top), chr(code), fill=255, font=font)
            glyphs.append((advance, cell.tobytes()))
    return height, ascent + top, glyphs


def encode(height, baseline, glyphs):
    """Serialize the font: header, glyph table, coverage rows."""
    counts = [end - first for first, end in Config.RANGES]
    head = struct.pack(Config.HEADER, Config.MAGIC, height, baseline,
                       counts[0], counts[1], 0)
    table, data = b"", b""
    base = len(head) + len(glyphs) * struct.calcsize(Config.GLYPH)
    for advance, rows in glyphs:
        table += struct.pack(Config.GLYPH, advance, 0, base + len(data))
        data += rows
    return head + table + data


def parse_cell(text):
    """Read a WxH argument."""
    width, height = (int(part) for part in text.split("x"))
    if not (0 < width <= Config.MAX_CELL and 0 < height <= Config.MAX_CELL):
        raise argparse.ArgumentTypeError("a cell is at most %d pixels" % Config.MAX_CELL)
    return width, height


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("face")
    ap.add_argument("out")
    ap.add_argument("--size", type=int, default=Config.DEFAULT_SIZE)
    ap.add_argument("--cell", type=parse_cell, default=None)
    args = ap.parse_args()
    try:
        blob = encode(*rasterize(args.face, args.size, args.cell))
    except (ImportError, OSError, ValueError) as err:
        print("mk_ui_font: %s" % err, file=sys.stderr)
        return 1
    tmp = args.out + ".tmp"
    with open(tmp, "wb") as fh:
        fh.write(blob)
    os.replace(tmp, args.out)
    print("mk_ui_font: %s, %d bytes" % (args.out, len(blob)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
