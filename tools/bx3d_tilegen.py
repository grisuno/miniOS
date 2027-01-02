#!/usr/bin/env python3
"""bx3d_tilegen.py -- tile-map level generator for MiniOS BX3D games.

DoomEdit's in-OS authoring path, adapted to the pre-rendered tile engine:
a one-char-per-tile grid (legend below) becomes a self-contained 7x7..9x9
level pack of 4-heading first-person views plus a BXM1 metadata trailer that
progs/src/bxexplore.cvm reads. Presets, procedural random maps and a
fail-closed validator mirror the Doom map generator contract.

Grid legend:
  #  stone wall      B  brick wall     M  metal wall
  .  floor           ~  water/hazard (blocked)
  P  player start    E  exit pad       C  coin
Commands:
  check  <grid.txt>             validate a grid file
  render <grid.txt> <out.bx3d>  build one level pack
  preset <name|index> <out>     build a bundled preset
  random [--seed N] <out>       grow a connected random level
  info   <pack.bx3d>            print the BXM1 metadata summary
  presets                       list preset names
"""
from __future__ import annotations

import argparse
import math
import struct
import sys
from dataclasses import dataclass
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
from bx3d_pack import (BX3DPackConfig, encode_views, sprite_from_image,
                       write_pack)


@dataclass
class TileGenConfig:
    cell: int = 100
    wall_h: int = 100
    eye: int = 50
    focal: int = 240
    horizon: int = 95
    width: int = 320
    height: int = 200
    max_grid: int = 9
    meta_magic: bytes = b"BXM1"
    views_per_lib: int = 28
    kmeans_rounds: int = 18
    seed: int = 11
    random_attempts: int = 200

    @property
    def pack_cfg(self) -> BX3DPackConfig:
        return BX3DPackConfig(views_per_lib=self.views_per_lib,
                              kmeans_rounds=self.kmeans_rounds,
                              seed=self.seed)


CFG = TileGenConfig()

PALETTE = np.array([
    (0, 0, 0), (40, 44, 52), (86, 92, 104), (140, 148, 160),
    (236, 240, 246), (92, 58, 34), (166, 120, 70), (255, 220, 70),
    (255, 150, 40), (220, 50, 50), (70, 220, 230), (120, 180, 240),
    (190, 225, 255), (40, 140, 150), (60, 190, 80), (24, 100, 48),
], np.uint8)

WALL_KINDS = {'#': 1, 'B': 2, 'M': 3}
HAZARD = '~'
FLOOR = '.'
PRESETS = {
    "Stone Halls": [
        "#######",
        "#P....#",
        "#.###.#",
        "#.#C#.#",
        "#.#.#.#",
        "#C..E.#",
        "#######",
    ],
    "Crossroads": [
        "#######",
        "#..#..#",
        "#..C..#",
        "#.###.#",
        "#..C..#",
        "#P#.#E#",
        "#######",
    ],
    "Vault Run": [
        "#######",
        "#P..B.#",
        "#.#.#.#",
        "#.#C#.#",
        "#.#...#",
        "#...#E#",
        "#######",
    ],
    "Metal Maze": [
        "######",
        "#P..M#",
        "#.#..#",
        "#..C.#",
        "#.#..#",
        "#E..M#",
        "######",
    ],
}


class Grid:
    def __init__(self, rows: list[str], cfg: TileGenConfig = CFG):
        if not rows:
            raise ValueError("empty grid")
        self.rows = [r.rstrip("\n\r") for r in rows if r.strip("\n\r")]
        self.cfg = cfg
        self.h = len(self.rows)
        self.w = max(len(r) for r in self.rows)
        self.cells = [[self.rows[z][x] if x < len(self.rows[z]) else ' '
                       for x in range(self.w)] for z in range(self.h)]

    def kind(self, x: int, z: int) -> int:
        if x < 0 or z < 0 or x >= self.w or z >= self.h:
            return 1
        c = self.cells[z][x]
        if c in WALL_KINDS:
            return WALL_KINDS[c]
        if c == ' ':
            return 1
        return 0

    def blocked(self, x: int, z: int) -> bool:
        if x < 0 or z < 0 or x >= self.w or z >= self.h:
            return True
        c = self.cells[z][x]
        return c in WALL_KINDS or c == HAZARD or c == ' '


def validate_grid(rows: list[str], cfg: TileGenConfig = CFG) -> list[str]:
    errors: list[str] = []
    if not rows:
        return ["grid is empty"]
    widths = {len(r) for r in rows}
    if len(widths) != 1:
        errors.append("grid is not rectangular")
    h = len(rows)
    w = max(len(r) for r in rows)
    if w > cfg.max_grid or h > cfg.max_grid:
        errors.append(f"grid {w}x{h} exceeds {cfg.max_grid}x{cfg.max_grid}")
    if w < 3 or h < 3:
        errors.append("grid smaller than 3x3")
    allowed = set(".#BM~PEC ")
    for z, r in enumerate(rows):
        if len(r) != w:
            errors.append(f"row {z} width {len(r)} != {w}")
        for x, ch in enumerate(r):
            if ch not in allowed:
                errors.append(f"unknown tile '{ch}' at {x},{z}")
    if errors:
        return errors
    starts = [(x, z) for z in range(h) for x in range(w) if rows[z][x] == 'P']
    exits = [(x, z) for z in range(h) for x in range(w) if rows[z][x] == 'E']
    if len(starts) != 1:
        errors.append(f"need exactly one P start, found {len(starts)}")
    if len(exits) != 1:
        errors.append(f"need exactly one E exit, found {len(exits)}")
    if errors:
        return errors
    sx, sz = starts[0]
    ex, ez = exits[0]
    if rows[sz][sx] == HAZARD or rows[ez][ex] == HAZARD:
        errors.append("start or exit on hazard")
    seen = {(sx, sz)}
    stack = [(sx, sz)]
    while stack:
        x, z = stack.pop()
        for dx, dz in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nx, nz = x + dx, z + dz
            if (nx, nz) in seen:
                continue
            if nx < 0 or nz < 0 or nx >= w or nz >= h:
                continue
            c = rows[nz][nx]
            if c in WALL_KINDS or c in (HAZARD, ' '):
                continue
            seen.add((nx, nz))
            stack.append((nx, nz))
    if (ex, ez) not in seen:
        errors.append("exit is unreachable from start")
    for z in range(h):
        for x in range(w):
            if rows[z][x] == 'C' and (x, z) not in seen:
                errors.append(f"coin at {x},{z} is unreachable")
    if errors:
        return errors
    perimeter_open = [(x, z) for z in range(h) for x in range(w)
                      if (x in (0, w - 1) or z in (0, h - 1))
                      and rows[z][x] not in WALL_KINDS]
    if perimeter_open:
        errors.append("perimeter must be closed walls")
    return errors


def load_grid_file(path: str) -> tuple[list[str], list[str]]:
    rows = Path(path).read_text().splitlines()
    rows = [r for r in rows if r.strip()]
    return rows, validate_grid(rows)


def build_metadata(grid: Grid) -> bytes:
    w, h = grid.w, grid.h
    start = -1
    coins = 0
    cells = bytearray(w * h)
    for z in range(h):
        for x in range(w):
            ch = grid.cells[z][x]
            flags = 0
            if ch in WALL_KINDS:
                flags = WALL_KINDS[ch]
            elif ch == HAZARD:
                flags = 4
            if ch == 'P':
                flags |= 16
                start = z * w + x
            if ch == 'E':
                flags |= 32
            if ch == 'C':
                flags |= 64
                coins += 1
            cells[z * w + x] = flags
    hdr = bytearray(32)
    hdr[0:4] = CFG.meta_magic
    struct.pack_into("<IIIIII", hdr, 4, w, h, start, 0, coins, CFG.cell)
    struct.pack_into("<I", hdr, 28, 0)
    return bytes(hdr) + bytes(cells)


def _raycast_arrays():
    pass


def render_cell_view(grid: Grid, gx: int, gz: int, heading: int) -> np.ndarray:
    cfg = CFG
    W, H = cfg.width, cfg.height
    focal = cfg.focal
    horizon = cfg.horizon
    camx = gx + 0.5
    camz = gz + 0.5
    fwd = [(0.0, -1.0), (1.0, 0.0), (0.0, 1.0), (-1.0, 0.0)][heading]
    fx, fz = fwd
    rx, rz = -fz, fx
    xs = np.arange(W, dtype=np.float32) + 0.5 - W / 2.0
    u = xs / focal
    dx = fx + rx * u
    dz = fz + rz * u
    mapx = np.full(W, gx, dtype=np.int32)
    mapz = np.full(W, gz, dtype=np.int32)
    ddx = np.where(np.abs(dx) < 1e-6, 1e6, np.abs(1.0 / np.where(np.abs(dx) < 1e-6, 1.0, dx)))
    ddz = np.where(np.abs(dz) < 1e-6, 1e6, np.abs(1.0 / np.where(np.abs(dz) < 1e-6, 1.0, dz)))
    stepx = np.where(dx < 0, -1, 1)
    stepz = np.where(dz < 0, -1, 1)
    tmaxx = np.where(dx < 0, (camx - mapx) * ddx, (mapx + 1.0 - camx) * ddx)
    tmaxz = np.where(dz < 0, (camz - mapz) * ddz, (mapz + 1.0 - camz) * ddz)
    hit = np.zeros(W, dtype=bool)
    side = np.zeros(W, dtype=np.int8)
    dist = np.full(W, 1e9, dtype=np.float32)
    for _ in range(64):
        alive = ~hit
        if not alive.any():
            break
        xstep = alive & (tmaxx < tmaxz)
        zstep = alive & ~xstep
        mapx = np.where(xstep, mapx + stepx, mapx)
        mapz = np.where(zstep, mapz + stepz, mapz)
        dist = np.where(xstep, tmaxx, np.where(zstep, tmaxz, dist))
        side = np.where(xstep, 0, np.where(zstep, 1, side))
        tmaxx = np.where(xstep, tmaxx + ddx, tmaxx)
        tmaxz = np.where(zstep, tmaxz + ddz, tmaxz)
        out = (mapx < 0) | (mapz < 0) | (mapx >= grid.w) | (mapz >= grid.h)
        wall = np.zeros(W, dtype=bool)
        wall[out] = True
        inb = ~out
        if inb.any():
            for i in np.nonzero(inb)[0]:
                wall[i] = grid.kind(int(mapx[i]), int(mapz[i])) != 0
        hit |= wall
    dist = np.maximum(dist, 0.05)
    img = np.zeros((H, W, 3), np.float32)
    # ceiling and floor
    ys = np.arange(H, dtype=np.float32) + 0.5
    dy = ys - horizon
    for row in range(H):
        if abs(dy[row]) < 0.35:
            continue
        rdist = (focal * 0.5) / abs(dy[row])
        if rdist > 14.0:
            continue
        wx = camx + dx * rdist
        wz = camz + dz * rdist
        cx = np.floor(wx).astype(np.int32)
        cz = np.floor(wz).astype(np.int32)
        valid = (cx >= 0) & (cz >= 0) & (cx < grid.w) & (cz < grid.h)
        col = np.zeros((W, 3), np.float32)
        ceil = dy[row] < 0
        if ceil:
            panel = ((np.floor(wx * 0.5) + np.floor(wz * 0.5)) % 2) == 0
            col[:] = PALETTE[1] if not ceil else PALETTE[2] * 0.45
            col[panel] = PALETTE[2] * 0.55
        else:
            checker = (np.floor(wx) + np.floor(wz) + np.floor(wx * 2) * 0 +
                       np.floor(wz * 2)) % 2
            cidx = np.where(checker == 0, 2, 3)
            col[:] = PALETTE[cidx]
            for i in np.nonzero(valid)[0]:
                ch = grid.cells[int(cz[i])][int(cx[i])]
                if ch == 'E':
                    col[i] = PALETTE[14]
                elif ch == HAZARD:
                    col[i] = PALETTE[13]
                elif ch == 'C':
                    col[i] = PALETTE[13]
        fog = min(0.85, max(0.0, (rdist - 2.5) / 9.0))
        col = col * (1 - fog) + np.array([10, 14, 24], np.float32) * fog
        img[row] = col
    top = horizon - (focal * 0.5) / dist
    bot = horizon + (focal * 0.5) / dist
    # wall columns
    for x in range(W):
        y0 = max(0, int(math.floor(top[x])))
        y1 = min(H, int(math.ceil(bot[x])) + 1)
        if y0 >= y1:
            continue
        if side[x] == 0:
            hitpos = camz + dz[x] * dist[x]
        else:
            hitpos = camx + dx[x] * dist[x]
        tx = hitpos - math.floor(hitpos)
        if side[x] == 0:
            tx = 1.0 - tx
        mx = int(mapx[x]); mz = int(mapz[x])
        style = grid.kind(mx, mz) if 0 <= mx < grid.w and 0 <= mz < grid.h else 1
        rows_y = np.arange(y0, y1, dtype=np.float32) + 0.5
        v = (rows_y - top[x]) / max(1.0, bot[x] - top[x])
        base = [None, (2, 3), (5, 6), (13, 2)][style]
        if style == 2:
            vv = v * 8.0
            rowid = np.floor(vv).astype(np.int32)
            uu = tx * 4.0 + (rowid % 2) * 0.5
            colid = np.floor(uu).astype(np.int32)
            mortar = ((uu - colid) < 0.12) | ((vv - rowid) < 0.14)
            cols = np.where(mortar[:, None],
                            PALETTE[1][None, :],
                            PALETTE[base[0] if side[x] == 0 else base[1]][None, :])
        elif style == 3:
            vv = v * 6.0
            rowid = np.floor(vv).astype(np.int32)
            uu = tx * 6.0
            colid = np.floor(uu).astype(np.int32)
            rivet = ((np.abs((uu - colid) - 0.5) < 0.16) &
                     (np.abs((vv - rowid) - 0.5) < 0.2))
            seam = ((uu - colid) < 0.08) | ((vv - rowid) < 0.08)
            cols = np.where(rivet[:, None], PALETTE[4][None, :],
                            np.where(seam[:, None], PALETTE[1][None, :],
                                     PALETTE[base[0] if side[x] == 0 else base[1]][None, :]))
        else:
            vv = v * 7.0
            rowid = np.floor(vv).astype(np.int32)
            uu = tx * 3.0 + (rowid % 2) * 0.5
            colid = np.floor(uu).astype(np.int32)
            seam = ((uu - colid) < 0.06) | ((vv - rowid) < 0.08)
            noise = (np.sin((uu + colid) * 12.9898 + rowid * 78.233) * 43758.5453) % 1.0
            face = PALETTE[base[0] if side[x] == 0 else base[1]].astype(np.float32) * (0.82 + 0.28 * noise[:, None])
            cols = np.where(seam[:, None], PALETTE[1][None, :], face)
        fog = min(0.85, max(0.0, (dist[x] - 2.5) / 9.0))
        cols = cols * (1 - fog) + np.array([10, 14, 24], np.float32) * fog
        img[y0:y1, x] = cols
    return np.clip(img, 0, 255).astype(np.uint8)


def render_views(grid: Grid) -> np.ndarray:
    views = []
    for gz in range(grid.h):
        for gx in range(grid.w):
            for h in range(4):
                views.append(render_cell_view(grid, gx, gz, h))
    return np.stack(views)


def make_sprites(pal: np.ndarray):
    def coin(size):
        im = Image.new("RGBA", (12 * 8, 12 * 8), (0, 0, 0, 0))
        d = ImageDraw.Draw(im)
        d.ellipse([8, 8, 88, 88], fill=(255, 220, 70, 255), outline=(255, 150, 40, 255), width=8)
        d.ellipse([32, 24, 64, 72], fill=(255, 150, 40, 255))
        d.rectangle([48, 32, 56, 64], fill=(255, 220, 70, 255))
        return im.resize((size, size), Image.BOX)

    def star(size):
        im = Image.new("RGBA", (32 * 8, 32 * 8), (0, 0, 0, 0))
        d = ImageDraw.Draw(im)
        pts = []
        for i in range(10):
            rr = 15 if i % 2 == 0 else 6.5
            a = -math.pi / 2 + i * math.pi / 5
            pts.append(((16 + rr * math.cos(a)) * 8, (16 + rr * math.sin(a)) * 8))
        d.polygon(pts, fill=(255, 220, 70, 255), outline=(255, 150, 40, 255), width=8)
        d.ellipse([88, 104, 112, 128], fill=(0, 0, 0, 255))
        d.ellipse([144, 104, 168, 128], fill=(0, 0, 0, 255))
        return im.resize((size, size), Image.BOX)

    imgs = [coin(8), coin(12), star(16), star(24)]
    return [sprite_from_image(im, pal) for im in imgs]


def build_pack(grid: Grid, out_path: str) -> None:
    cfg = CFG
    views = render_views(grid)
    pal = np.zeros((16, 3), np.uint8); pal[:] = PALETTE
    libs, codes, attrs = encode_views(views, pal, cfg.pack_cfg)
    sprites = make_sprites(pal)
    write_pack(out_path, pal, libs, codes, attrs, cfg.pack_cfg, sprites)
    data = Path(out_path).read_bytes()
    meta = build_metadata(grid)
    meta_off = len(data)
    out = bytearray(data)
    struct.pack_into("<I", out, 28, meta_off)
    out += meta
    Path(out_path).write_bytes(bytes(out))


def parse_pack(path: str) -> dict:
    data = Path(path).read_bytes()
    if data[:4] != b"BX3D":
        raise ValueError("not a BX3D pack")
    meta_off = struct.unpack_from("<I", data, 28)[0]
    if meta_off == 0 or meta_off + 32 > len(data) or data[meta_off:meta_off + 4] != CFG.meta_magic:
        raise ValueError("pack has no BXM1 metadata")
    w, h, start, heading, coins, cell = struct.unpack_from("<IIIIII", data, meta_off + 4)
    cells = list(data[meta_off + 32:meta_off + 32 + w * h])
    if len(cells) != w * h:
        raise ValueError("truncated BXM1 cell table")
    return dict(w=w, h=h, start=start, heading=heading, coins=coins,
                cell=cell, cells=cells)


def random_grid(seed: int, size: int = 7, cfg: TileGenConfig = CFG) -> Grid:
    rng = np.random.default_rng(seed)
    for _ in range(cfg.random_attempts):
        w = h = max(5, min(size, cfg.max_grid))
        rows = [['#'] * w for _ in range(h)]
        rooms = []
        for _r in range(rng.integers(2, 5)):
            rw = int(rng.integers(1, 3))
            rh = int(rng.integers(1, 3))
            x = int(rng.integers(1, w - 1 - rw))
            z = int(rng.integers(1, h - 1 - rh))
            rooms.append((x, z, rw, rh))
            for zz in range(z, z + rh):
                for xx in range(x, x + rw):
                    rows[zz][xx] = '.'
        for i in range(len(rooms) - 1):
            x0, z0, rw0, rh0 = rooms[i]
            x1, z1, rw1, rh1 = rooms[i + 1]
            ax, az = x0 + rw0 // 2, z0 + rh0 // 2
            bx, bz = x1 + rw1 // 2, z1 + rh1 // 2
            while ax != bx:
                rows[az][ax] = '.'
                ax += 1 if bx > ax else -1
            while az != bz:
                rows[az][ax] = '.'
                az += 1 if bz > az else -1
        floor = [(x, z) for z in range(1, h - 1) for x in range(1, w - 1)
                 if rows[z][x] == '.']
        if len(floor) < 5:
            continue
        rng.shuffle(floor)
        sx, sz = floor[0]
        rows[sz][sx] = 'P'
        far = max(floor[1:], key=lambda p: abs(p[0] - sx) + abs(p[1] - sz))
        rows[far[1]][far[0]] = 'E'
        others = [p for p in floor[1:] if p != far]
        rng.shuffle(others)
        for cx, cz in others[:min(4, len(others))]:
            rows[cz][cx] = 'C'
        if rng.random() < 0.6 and others:
            hx, hz = others[-1]
            rows[hz][hx] = '~'
        if rng.random() < 0.5:
            for _k in range(2):
                wx = int(rng.integers(1, w - 1))
                wz = int(rng.integers(1, h - 1))
                if rows[wz][wx] == '#':
                    rows[wz][wx] = str(rng.choice(['#', 'B', 'M']))
        text = [''.join(r) for r in rows]
        if not validate_grid(text, cfg):
            return Grid(text, cfg)
    raise ValueError("random generator failed to find a valid level")


def main() -> int:
    ap = argparse.ArgumentParser(description="BX3D tile-map level generator")
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("presets")
    p_chk = sub.add_parser("check"); p_chk.add_argument("grid")
    p_ren = sub.add_parser("render"); p_ren.add_argument("grid"); p_ren.add_argument("out")
    p_pre = sub.add_parser("preset"); p_pre.add_argument("name"); p_pre.add_argument("out")
    p_rnd = sub.add_parser("random"); p_rnd.add_argument("out")
    p_rnd.add_argument("--seed", type=int, default=1)
    p_rnd.add_argument("--size", type=int, default=7)
    p_info = sub.add_parser("info"); p_info.add_argument("pack")
    args = ap.parse_args()
    if args.cmd == "presets":
        for i, name in enumerate(PRESETS):
            print(f"{i}: {name}")
        return 0
    if args.cmd == "check":
        _, errs = load_grid_file(args.grid)
        if errs:
            for e in errs:
                print(f"check: {e}", file=sys.stderr)
            return 1
        print("check: ok")
        return 0
    if args.cmd == "render":
        rows, errs = load_grid_file(args.grid)
        if errs:
            for e in errs:
                print(f"render: {e}", file=sys.stderr)
            return 1
        build_pack(Grid(rows), args.out)
        print(f"render: {args.out}")
        return 0
    if args.cmd == "preset":
        names = list(PRESETS)
        if args.name.isdigit():
            name = names[int(args.name) % len(names)]
        else:
            name = args.name
            if name not in PRESETS:
                print(f"unknown preset: {name}", file=sys.stderr)
                return 1
        rows = PRESETS[name]
        errs = validate_grid(rows)
        if errs:
            for e in errs:
                print(f"preset: {e}", file=sys.stderr)
            return 1
        build_pack(Grid(rows), args.out)
        print(f"preset: {name} -> {args.out}")
        return 0
    if args.cmd == "random":
        grid = random_grid(args.seed, args.size)
        build_pack(grid, args.out)
        print(f"random: seed {args.seed} -> {args.out}")
        return 0
    if args.cmd == "info":
        info = parse_pack(args.pack)
        print(f"{args.pack}: {info['w']}x{info['h']} start={info['start']} "
              f"coins={info['coins']} cell={info['cell']}")
        return 0
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
