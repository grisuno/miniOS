#!/usr/bin/env python3
"""bx3d_render_trench.py -- build the Trench Run scene pack for MiniOS.

Port of chvjak/TrenchRun-Zx-Spectrum into the MiniOS BX3D engine. The
upstream pipeline (canyon.py) pre-renders 276 views: 7 section pairs x 16
phases (112), 6 barriers x 22 distances (132) and 32 way-in pictures. That
renderer is used when a checkout is supplied (--upstream), or an existing
views.npy is read (--views). Every view is cropped to the 32x18 cell game
window, scaled to 320x180 and padded to 320x200 with the HUD strip, then
tile-encoded with the shared BX3D pack codec. Sprites (ship, pods, plasma,
vent) are drawn here and palette-quantized.

Upstream checkout (reference sources, not vendored):
  git clone https://github.com/chvjak/TrenchRun-Zx-Spectrum
  python3 tools/bx3d_render_trench.py --upstream /tmp/trenchrun
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
from bx3d_pack import (BX3DPackConfig, encode_views, fit_palette,
                       sprite_from_image, write_pack)

CFG = BX3DPackConfig(views_per_lib=32, kmeans_rounds=18, seed=2)
GAME_WINDOW_X = 16
GAME_WINDOW_Y = 16
GAME_WINDOW_W = 256
GAME_WINDOW_H = 144
SCENE_H = 180


def load_views(path: str | None, upstream: str | None) -> np.ndarray:
    if path:
        return np.load(path)
    if not upstream:
        raise SystemExit("need --views or --upstream")
    sys.path.insert(0, str(Path(upstream) / "tools"))
    import canyon
    return canyon.views()


def trench_palette() -> np.ndarray:
    """Fixed 16-colour palette: six grey levels for the canyon, ten accents."""
    cols = [(0, 0, 0), (50, 50, 50), (95, 95, 95), (140, 140, 140),
            (190, 190, 190), (255, 255, 255), (255, 230, 60),
            (255, 150, 30), (240, 50, 40), (120, 20, 20),
            (70, 240, 240), (30, 160, 200), (40, 210, 70),
            (60, 80, 160), (190, 60, 200), (255, 200, 170)]
    pal = np.zeros((16, 3), np.uint8)
    pal[:] = cols
    return pal


def convert_view(v: np.ndarray) -> np.ndarray:
    lum = np.clip(v[0] * 255.0, 0, 255).astype(np.uint8)
    rgb = np.stack([lum, lum, lum], -1)
    img = Image.fromarray(rgb)
    win = img.crop((GAME_WINDOW_X, GAME_WINDOW_Y,
                    GAME_WINDOW_X + GAME_WINDOW_W,
                    GAME_WINDOW_Y + GAME_WINDOW_H))
    win = win.resize((320, SCENE_H), Image.LANCZOS)
    out = Image.new("RGB", (320, 200), (0, 0, 0))
    out.paste(win, (0, 0))
    return np.asarray(out)


class SpriteArt:
    """Tiny polygon/ellipse art helper, same silhouette grammar as upstream."""
    S = 8

    def __init__(self, w: int, h: int):
        self.w, self.h = w, h
        self.im = Image.new("RGBA", (w * self.S, h * self.S), (0, 0, 0, 0))
        self.d = ImageDraw.Draw(self.im)

    def poly(self, pts, fill, outline=(0, 0, 0, 255)):
        q = [(x * self.S, y * self.S) for x, y in pts]
        self.d.polygon(q, fill=fill)
        if outline:
            self.d.line(q + q[:2], fill=outline, width=self.S)

    def ellipse(self, x, y, r, fill, outline=None):
        q = [(x - r) * self.S, (y - r) * self.S, (x + r) * self.S, (y + r) * self.S]
        self.d.ellipse(q, fill=fill, outline=outline, width=self.S)

    def rect(self, x0, y0, x1, y1, fill, outline=None):
        q = [x0 * self.S, y0 * self.S, x1 * self.S, y1 * self.S]
        self.d.rectangle(q, fill=fill, outline=outline, width=self.S)

    def result(self) -> Image.Image:
        return self.im.resize((self.w, self.h), Image.BOX)


def ship_sprite(roll: int) -> Image.Image:
    """Cross-wing interceptor seen from behind; roll in -1, 0, +1."""
    a = SpriteArt(56, 26)
    body = (220, 235, 245, 255)
    dark = (90, 110, 140, 255)
    red = (230, 60, 60, 255)
    glow = (255, 180, 40, 255)
    t = roll
    cx, cy = 28, 13
    a.poly([(cx - 24, cy + 4 - t * 2), (cx - 8, cy - 6), (cx + 8, cy - 6),
            (cx + 24, cy + 4 + t * 2), (cx + 14, cy + 12), (cx - 14, cy + 12)], body)
    a.poly([(cx - 6, cy - 8), (cx + 6, cy - 8), (cx + 8, cy + 6), (cx - 8, cy + 6)], body)
    a.poly([(cx - 14, cy - 3), (cx - 4, cy - 9), (cx - 2, cy - 2)], red)
    a.poly([(cx + 14, cy - 3), (cx + 4, cy - 9), (cx + 2, cy - 2)], red)
    a.poly([(cx - 6, cy - 5), (cx + 6, cy - 5), (cx + 4, cy + 1), (cx - 4, cy + 1)], dark)
    a.rect(cx - 9 - t, cy + 9, cx - 5 - t, cy + 13, glow)
    a.rect(cx - 2 - t, cy + 10, cx + 2 - t, cy + 14, glow)
    a.rect(cx + 5 - t, cy + 9, cx + 9 - t, cy + 13, glow)
    a.ellipse(cx - 12, cy + 2, 2, dark)
    a.ellipse(cx + 12, cy + 2, 2, dark)
    return a.result()


def pod_sprite(floor: int) -> Image.Image:
    a = SpriteArt(40, 34)
    metal = (195, 205, 215, 255)
    dark = (80, 95, 110, 255)
    gun = (150, 60, 50, 255)
    if floor:
        a.rect(8, 26, 32, 33, dark)
        a.ellipse(20, 22, 10, metal, dark)
        a.rect(14, 6, 19, 24, gun)
        a.rect(21, 6, 26, 24, gun)
        a.ellipse(17, 19, 3, dark)
        a.ellipse(23, 19, 3, dark)
    else:
        a.poly([(0, 4), (9, 7), (12, 12), (12, 22), (9, 27), (0, 31)], metal, dark)
        a.ellipse(22, 17, 11, metal, dark)
        a.poly([(22, 10), (39, 8), (39, 12), (23, 15)], gun, dark)
        a.poly([(22, 17), (39, 16), (39, 20), (23, 20)], gun, dark)
        a.ellipse(20, 16, 4, dark)
    return a.result()


def orb_sprite() -> Image.Image:
    a = SpriteArt(16, 16)
    a.poly([(1, 8), (5, 6), (12, 2), (15, 1), (14, 5), (10, 11), (8, 15), (7, 10)],
           (255, 120, 40, 255), (170, 30, 20, 255))
    a.ellipse(8, 8, 2, (255, 245, 180, 255))
    return a.result()


def vent_sprite() -> Image.Image:
    a = SpriteArt(32, 20)
    metal = (170, 180, 195, 255)
    dark = (55, 65, 80, 255)
    a.poly([(1, 13), (6, 3), (26, 3), (31, 13), (29, 19), (3, 19)], metal, dark)
    a.poly([(3, 13), (7, 5), (25, 5), (29, 13), (25, 16), (7, 16)], dark)
    a.ellipse(16, 10, 7, (190, 60, 40, 255))
    a.ellipse(16, 10, 3, (255, 210, 80, 255))
    return a.result()


def _scaled(im: Image.Image, w: int, h: int) -> Image.Image:
    return im.resize((w, h), Image.BOX)


def build_sprites(pal: np.ndarray):
    """Ids: 0..2 ship rolls, 3..5 wall pod tiers, 6..8 floor pod tiers,
    9..11 plasma tiers, 12..14 vent tiers."""
    wall = pod_sprite(0)
    floor = pod_sprite(1)
    orb = orb_sprite()
    vent = vent_sprite()
    imgs = [ship_sprite(-1), ship_sprite(0), ship_sprite(1),
            _scaled(wall, 20, 17), _scaled(wall, 30, 26), wall,
            _scaled(floor, 20, 17), _scaled(floor, 30, 26), floor,
            _scaled(orb, 8, 8), _scaled(orb, 12, 12), orb,
            _scaled(vent, 16, 10), _scaled(vent, 24, 15), vent]
    return [sprite_from_image(im, pal) for im in imgs]


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--views", default=None)
    ap.add_argument("--upstream", default=None)
    ap.add_argument("--out", default="progs/bx3d_trench.bx3d")
    ap.add_argument("--limit", type=int, default=0)
    args = ap.parse_args()
    raw = load_views(args.views, args.upstream)
    if args.limit:
        raw = raw[:args.limit]
    views = np.stack([convert_view(raw[i]) for i in range(len(raw))])
    pal = trench_palette()
    libs, codes, attrs = encode_views(views, pal, CFG)
    sprites = build_sprites(pal)
    write_pack(args.out, pal, libs, codes, attrs, CFG, sprites)
    print(f"trench: {len(views)} views, {libs.shape[0]} libs, "
          f"{len(sprites)} sprites -> {args.out} "
          f"({Path(args.out).stat().st_size} bytes)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
