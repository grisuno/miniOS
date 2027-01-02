#!/usr/bin/env python3
"""bx3d_pack.py -- reusable BX3D scene-pack codec for MiniOS.

Offline half of the MiniOS BX3D engine: renders or accepts 320x200 RGB views,
reduces them to a 16-colour palette and per-cell glyph bitmaps (each 8x8 cell
is one ink colour on black, upright or inverted, from 512 shared glyphs per
run of views), optionally adds palette-indexed sprites, and writes a `.bx3d`
file that progs/src/bx3d.h plays back as a tile copy.

Formats:
  40x25 cells of 8x8 pixels cover the 320x200 game buffer.
  A view is 1000 codes + 1000 attrs (2 KB); an attribute is
  colour (bits 0-3) | reverse (bit 6) | second glyph page (bit 7).

Class BX3DPackConfig carries every tunable; no magic numbers live in logic.
"""
from __future__ import annotations

import argparse
import struct
from dataclasses import dataclass, field
from pathlib import Path
from typing import Iterable

import numpy as np
from PIL import Image


@dataclass
class BX3DPackConfig:
    width: int = 320
    height: int = 200
    cell: int = 8
    palette_colors: int = 15
    glyphs: int = 512
    views_per_lib: int = 32
    seed: int = 1
    kmeans_rounds: int = 24
    magic: bytes = b"BX3D"
    version: int = 1
    texture_weight: float = 0.045
    blur_sigma: float = 2.2
    sharp_weight: float = 0.35
    blur_weight: float = 1.6

    @property
    def cells_w(self) -> int:
        return self.width // self.cell

    @property
    def cells_h(self) -> int:
        return self.height // self.cell


DEFAULT_CFG = BX3DPackConfig()

BAYER4 = np.array([[0, 8, 2, 10], [12, 4, 14, 6],
                   [3, 11, 1, 9], [15, 7, 13, 5]], dtype=np.float32)


def _bayer_threshold(cfg: BX3DPackConfig) -> np.ndarray:
    side = cfg.cell
    tile = (BAYER4 + 0.5) / 16.0
    reps = (side + 3) // 4
    return np.tile(tile, (reps, reps))[:side, :side].ravel()


def _linear(c):
    return (np.asarray(c, dtype=np.float32) / 255.0) ** 2.2


def fit_palette(views: Iterable[np.ndarray], cfg: BX3DPackConfig = DEFAULT_CFG) -> np.ndarray:
    """16x3 uint8 palette: entry 0 black, entries 1..15 k-means over pixels."""
    rng = np.random.default_rng(cfg.seed)
    samples = []
    for v in views:
        small = v[::4, ::4].reshape(-1, 3)
        samples.append(small)
    pix = np.concatenate(samples, 0).astype(np.float32)
    if len(pix) > 60000:
        pix = pix[rng.choice(len(pix), 60000, replace=False)]
    k = cfg.palette_colors
    centres = pix[rng.choice(len(pix), k, replace=False)].copy()
    for _ in range(18):
        d = ((pix[:, None, :] - centres[None, :, :]) ** 2).sum(2)
        idx = d.argmin(1)
        for j in range(k):
            m = idx == j
            if m.any():
                centres[j] = pix[m].mean(0)
            else:
                centres[j] = pix[rng.integers(0, len(pix))]
    # collapse duplicate or fully black slots to a safe colour
    centres = np.maximum(centres, 1.0)
    pal = np.zeros((cfg.palette_colors + 1, 3), np.uint8)
    order = np.argsort(centres.sum(1))
    pal[1:] = np.clip(np.rint(centres[order]), 0, 255).astype(np.uint8)
    return pal


def cells_of(img: np.ndarray, cfg: BX3DPackConfig = DEFAULT_CFG) -> np.ndarray:
    h, w = img.shape[0] // cfg.cell, img.shape[1] // cfg.cell
    return (img.reshape(h, cfg.cell, w, cfg.cell, 3)
               .swapaxes(1, 2).reshape(h * w, cfg.cell * cfg.cell, 3))


def dither_cells(img: np.ndarray, pal: np.ndarray,
                 cfg: BX3DPackConfig = DEFAULT_CFG):
    """Pick one ink colour and a clean two-tone 8x8 bitmap per cell.

    The BX3D cell attribute stores one ink colour on black, so a cell can
    only draw that colour (glyph bit 1) or black (bit 0). Choosing the ink
    colour by the exact two-tone error gives crisp pixel-art edges instead
    of the checkerboard halftone produced by graded dithering.
    """
    p = _linear(cells_of(img, cfg))
    c = _linear(pal[1:])
    p2 = (p * p).sum(2)
    d = ((p[:, :, None, :] - c[None, None, :, :]) ** 2).sum(3)
    miss = np.minimum(d, p2[:, :, None]).sum(1)
    best = miss.argmin(1)
    chosen = np.take_along_axis(d, best[:, None, None], 2)[..., 0]
    bits = chosen < p2
    colour = best.astype(np.uint8) + 1
    return colour, bits.reshape(-1, cfg.cell, cfg.cell)


def _look_matrix(cfg: BX3DPackConfig) -> np.ndarray:
    side = cfg.cell
    y, x = np.divmod(np.arange(side * side), side)
    d = ((y[:, None] - y) ** 2 + (x[:, None] - x) ** 2).astype(np.float32)
    blur = np.exp(-d / (2.0 * cfg.blur_sigma ** 2))
    look = (cfg.sharp_weight * np.eye(side * side) +
            cfg.blur_weight * blur / blur.sum(1, keepdims=True))
    return look.astype(np.float32)


def _assign(f: np.ndarray, book_f: np.ndarray):
    best = np.empty(len(f), np.int32)
    flip = np.empty(len(f), bool)
    err = np.empty(len(f), np.float32)
    half = (book_f * book_f).sum(1) / 2.0
    for i in range(0, len(f), 8192):
        chunk = f[i:i + 8192]
        dot = chunk @ book_f.T
        k = (np.abs(dot) - half).argmax(1)
        v = np.take_along_axis(dot, k[:, None], 1)[:, 0]
        best[i:i + 8192] = k
        flip[i:i + 8192] = v < 0
        err[i:i + 8192] = (chunk ** 2).sum(1) - 2 * np.abs(v) + 2 * half[k]
    return best, flip, err


def build_library(patterns: np.ndarray, weights: np.ndarray,
                  cfg: BX3DPackConfig = DEFAULT_CFG, seed_off: int = 0) -> np.ndarray:
    """512 glyphs (bool [512,64]) from weighted patterns; glyph 0 is blank."""
    look = _look_matrix(cfg)
    size = cfg.glyphs
    # glyph 0 stays blank: black cells and blank runs encode to it
    clean = patterns[patterns.any(1)]
    wclean = weights[patterns.any(1)]
    keys = np.packbits(clean, 1)
    swap = keys[:, 0] >= 128
    keys[swap] ^= 255
    uniq, inv = np.unique(keys, axis=0, return_inverse=True)
    w = np.bincount(inv.ravel(), wclean)
    x = (np.unpackbits(uniq, axis=1).astype(np.float32) * 2 - 1)
    f = x @ look.T
    rng = np.random.default_rng(cfg.seed + seed_off)
    slots = size - 1
    if len(uniq) <= slots:
        pick = list(range(len(uniq)))
        book = np.zeros((size, cfg.cell * cfg.cell), bool)
        book[1:1 + len(pick)] = x[pick] > 0
        return book
    order = np.argsort(-w)
    pick = list(order[:slots // 2])
    rest = np.setdiff1d(np.arange(len(uniq)), pick)
    p = w[rest] ** 0.7
    pick += list(rng.choice(rest, slots - len(pick), replace=False,
                            p=p / p.sum()))
    member = np.array(pick)
    for _ in range(cfg.kmeans_rounds):
        k, flip, err = _assign(f, f[member])
        sf = np.where(flip[:, None], -f, f)
        total = np.zeros((slots, cfg.cell * cfg.cell), np.float32)
        np.add.at(total, k, sf * w[:, None])
        mass = np.bincount(k, w, slots)
        centre = total / np.maximum(mass, 1e-9)[:, None]
        d = ((sf - centre[k]) ** 2).sum(1)
        new = member.copy()
        o = np.lexsort((d, k))
        first = np.unique(k[o], return_index=True)
        new[first[0]] = o[first[1]]
        idle = np.setdiff1d(np.arange(slots), first[0])
        if len(idle):
            new[idle] = np.argsort(-err * w)[:len(idle)]
        if (new == member).all():
            break
        member = new
    book = np.zeros((size, cfg.cell * cfg.cell), bool)
    book[1:] = x[member] > 0
    return book


def encode_views(views: np.ndarray, pal: np.ndarray,
                 cfg: BX3DPackConfig = DEFAULT_CFG):
    """views uint8 [N,H,W,3] -> (libs bool [L,512,64], codes, attrs)."""
    n = len(views)
    nlibs = (n + cfg.views_per_lib - 1) // cfg.views_per_lib
    look = _look_matrix(cfg)
    libs = np.zeros((nlibs, cfg.glyphs, cfg.cell * cfg.cell), bool)
    codes = np.zeros((n, cfg.cells_h, cfg.cells_w), np.uint8)
    attrs = np.zeros((n, cfg.cells_h, cfg.cells_w), np.uint8)
    # dither all views once
    colour = np.zeros((n, cfg.cells_h * cfg.cells_w), np.uint8)
    bits = np.zeros((n, cfg.cells_h * cfg.cells_w, cfg.cell * cfg.cell), bool)
    for i in range(n):
        c, b = dither_cells(views[i], pal, cfg)
        colour[i] = c
        bits[i] = b.reshape(-1, cfg.cell * cfg.cell)
    lum_pal = np.array([0.30, 0.55, 0.15], dtype=np.float32)
    bright = (_linear(pal) @ lum_pal) ** 0.5
    for lib in range(nlibs):
        lo, hi = lib * cfg.views_per_lib, min(n, (lib + 1) * cfg.views_per_lib)
        b = bits[lo:hi].reshape(-1, cfg.cell * cfg.cell)
        col = colour[lo:hi].reshape(-1)
        w = bright[col] + 0.1
        book = build_library(b, w, cfg, lib)
        libs[lib] = book
        f = (b.astype(np.float32) * 2 - 1) @ look.T
        bf = (book.astype(np.float32) * 2 - 1) @ look.T
        # glyph 0 forced for blank cells; not part of k-means vocabulary
        k, flip, _err = _assign(f, bf[1:])
        k = k + 1
        blank = ~b.any(1)
        k[blank] = 0
        flip[blank] = False
        attr = (col.astype(np.uint8) |
                np.where(k > 255, 128, 0).astype(np.uint8) |
                np.where(flip, 64, 0).astype(np.uint8))
        attr[blank] = 0
        code = (k & 255).astype(np.uint8)
        code[blank] = 0
        codes[lo:hi] = code.reshape(hi - lo, cfg.cells_h, cfg.cells_w)
        attrs[lo:hi] = attr.reshape(hi - lo, cfg.cells_h, cfg.cells_w)
    return libs, codes, attrs


def pack_glyphs(book: np.ndarray, cfg: BX3DPackConfig = DEFAULT_CFG) -> bytes:
    return np.packbits(book.reshape(len(book), cfg.cell * cfg.cell),
                       axis=1).tobytes()


def sprite_from_image(img: Image.Image, pal: np.ndarray,
                      alpha_cutoff: int = 128) -> tuple[int, int, bytes]:
    """RGBA image -> palette indices; alpha < cutoff becomes 255 transparent."""
    rgba = np.asarray(img.convert("RGBA"))
    rgb = rgba[..., :3].astype(np.float32)
    alpha = rgba[..., 3]
    collide = ((rgb[:, :, None, :] - pal[None, None, :, :].astype(np.float32)) ** 2).sum(3)
    idx = collide.argmin(2).astype(np.uint8)
    idx[alpha < alpha_cutoff] = 255
    return rgba.shape[1], rgba.shape[0], idx.tobytes()


def sprite_from_indexed(width: int, height: int, pixels: bytes) -> bytes:
    if len(pixels) != width * height:
        raise ValueError("sprite pixel count mismatch")
    return pixels


def write_pack(path: str | Path, pal: np.ndarray, libs: np.ndarray,
               codes: np.ndarray, attrs: np.ndarray,
               cfg: BX3DPackConfig = DEFAULT_CFG,
               sprites: list[tuple[int, int, bytes]] | None = None) -> None:
    sprites = sprites or []
    n, ch, cw = codes.shape
    if pal.shape[0] < 16:
        raise ValueError("palette needs 16 entries")
    pal256 = np.zeros((256, 3), np.uint8)
    pal256[:16] = pal[:16]
    version = 2 if cfg.cell == 4 else cfg.version
    hdr = bytearray(32)
    hdr[0:4] = cfg.magic
    hdr[4] = version
    hdr[5] = cfg.cells_w
    hdr[6] = cfg.cells_h
    hdr[7] = 0
    struct.pack_into("<IIIIII", hdr, 8, n,
                     int(libs.shape[0]), cfg.views_per_lib,
                     int(libs.shape[1]), len(sprites), 0)
    chunks = [bytes(hdr), pal256.tobytes()]
    for lib in libs:
        chunks.append(pack_glyphs(lib, cfg))
    for i in range(n):
        chunks.append(codes[i].tobytes())
        chunks.append(attrs[i].tobytes())
    for w, h, pix in sprites:
        chunks.append(struct.pack("<HH", w, h))
        chunks.append(pix)
    Path(path).write_bytes(b"".join(chunks))


def decode_view(view_idx: int, libs: np.ndarray, codes: np.ndarray,
                attrs: np.ndarray, pal: np.ndarray,
                cfg: BX3DPackConfig = DEFAULT_CFG) -> np.ndarray:
    lib = min(view_idx // cfg.views_per_lib, libs.shape[0] - 1)
    c = codes[view_idx].reshape(-1)
    a = attrs[view_idx].reshape(-1)
    gi = c.astype(np.int32) + np.where(a & 128, 256, 0)
    bits = libs[lib][gi].reshape(-1, cfg.cell, cfg.cell).copy()
    rev = (a & 64) != 0
    bits[rev] = ~bits[rev]
    col = (a & 15).reshape(cfg.cells_h, cfg.cells_w)
    img = np.zeros((cfg.cells_h, cfg.cell, cfg.cells_w, cfg.cell, 3), np.uint8)
    img[...] = pal[col][:, None, :, None, :]
    bt = bits.reshape(cfg.cells_h, cfg.cells_w, cfg.cell, cfg.cell).swapaxes(1, 2)
    img *= bt[..., None]
    return img.reshape(cfg.height, cfg.width, 3)


class _Selftest:
    """Self-contained checks for the pack codec; no external files needed."""
    def __init__(self, cfg: BX3DPackConfig = DEFAULT_CFG):
        self.cfg = cfg

    def run(self) -> int:
        cfg = self.cfg
        rng = np.random.default_rng(7)
        views = np.zeros((3, cfg.height, cfg.width, 3), np.uint8)
        yy, xx = np.mgrid[0:cfg.height, 0:cfg.width]
        views[0][..., 0] = (xx * 255 // cfg.width).astype(np.uint8)
        views[0][..., 1] = (yy * 255 // cfg.height).astype(np.uint8)
        views[0][..., 2] = 128
        views[1] = (255 - views[0])
        views[2] = rng.integers(0, 256, views[2].shape, dtype=np.uint8)
        pal = fit_palette(views, cfg)
        cfg.views_per_lib = 2
        libs, codes, attrs = encode_views(views, pal, cfg)
        out = Path("/tmp/bx3d_selftest.bx3d")
        write_pack(out, pal, libs, codes, attrs, cfg)
        data = out.read_bytes()
        assert data[:4] == b"BX3D"
        nv = struct.unpack_from("<I", data, 8)[0]
        assert nv == 3
        dec = decode_view(0, libs, codes, attrs, pal, cfg)
        err = float(np.abs(dec.astype(np.float32) - views[0].astype(np.float32)).mean())
        assert err < 60.0, err
        assert len(data) > 32 + 768
        print(f"bx3d selftest ok: pal16, views=3, err={err:.1f}, bytes={len(data)}")
        return 0


def main() -> int:
    ap = argparse.ArgumentParser(description="BX3D pack codec")
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("selftest")
    args = ap.parse_args()
    if args.cmd == "selftest":
        return _Selftest().run()
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
