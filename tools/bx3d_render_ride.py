#!/usr/bin/env python3
"""bx3d_render_ride.py -- render the Fake3D Ride scene pack for MiniOS.

Port of the pre-rendered ride from LukaszDziwosz/fake3d128: 196 camera
positions around a closed forest track, a heightfield with procedural hills,
marker posts, trees and three gates, then BX3D tile encoding to 320x200.
Writes progs/bx3d_ride.bx3d with the three car poses as sprites.
"""
from __future__ import annotations

import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
from bx3d_pack import (BX3DPackConfig, encode_views, fit_palette,
                       sprite_from_image, write_pack)

VIEWS = 196
W, H, SS = 320, 200, 1
WORLD = 150.0
GRID = 1024
ROAD = 4.6
KERB = 5.5
EYE = 2.7
FOCAL = 0.62 * W
PIXEL_ASPECT = 0.766
HORIZON = 0.40
CFG = BX3DPackConfig(views_per_lib=28, kmeans_rounds=18)

rng = np.random.default_rng(128)


def smooth(a, b, x):
    t = np.clip((x - a) / (b - a), 0, 1)
    return t * t * (3 - 2 * t)


def track(n):
    a = np.linspace(0, 2 * np.pi, 20001)
    r = 74 + 13 * np.sin(2 * a + 0.6) + 9 * np.sin(3 * a) + 4 * np.sin(5 * a + 1)
    p = np.stack([r * np.cos(a), r * np.sin(a)], 1)
    s = np.concatenate([[0], np.cumsum(np.hypot(*np.diff(p, axis=0).T))])
    at = np.linspace(0, s[-1], n, endpoint=False)
    return np.stack([np.interp(at, s, p[:, 0]), np.interp(at, s, p[:, 1])], 1), s[-1]


def value_noise(x, z, scale, seed):
    g = np.random.default_rng(seed).random((64, 64))
    u, v = x / scale + 32, z / scale + 32
    i, j = np.floor(u).astype(int), np.floor(v).astype(int)
    fu, fv = smooth(0, 1, u - i), smooth(0, 1, v - j)
    g00, g10 = g[i % 64, j % 64], g[(i + 1) % 64, j % 64]
    g01, g11 = g[i % 64, (j + 1) % 64], g[(i + 1) % 64, (j + 1) % 64]
    return (g00 * (1 - fu) + g10 * fu) * (1 - fv) + (g01 * (1 - fu) + g11 * fu) * fv


def build_world():
    pts, length = track(1500)
    tan = np.roll(pts, -1, 0) - np.roll(pts, 1, 0)
    tan /= np.hypot(*tan.T)[:, None]
    ax = np.linspace(-WORLD, WORLD, GRID)
    dist = np.empty((GRID, GRID), np.float32)
    along = np.empty((GRID, GRID), np.float32)
    for i, x in enumerate(ax):
        d2 = (x - pts[:, 0, None]) ** 2 + (ax[None] - pts[:, 1, None]) ** 2
        k = d2.argmin(0)
        side = (x - pts[k, 0]) * tan[k, 1] - (ax - pts[k, 1]) * tan[k, 0]
        dist[i] = np.sqrt(d2[k, np.arange(GRID)]) * np.sign(side)
        along[i] = k * length / len(pts)
    x, z = np.meshgrid(ax, ax, indexing='ij')
    base = 9 * value_noise(x, z, 48, 1)
    hills = 26 * value_noise(x, z, 30, 2) ** 1.6 + 5 * value_noise(x, z, 11, 3)
    height = base + smooth(8, 42, np.abs(dist)) * hills
    gx, gz = np.gradient(height, ax[1] - ax[0])
    light = np.array([-0.55, 0.72, 0.42])
    light /= np.linalg.norm(light)
    shade = (-gx * light[0] + light[1] - gz * light[2]) / np.sqrt(gx ** 2 + gz ** 2 + 1)
    shade = np.clip(0.30 + 0.85 * np.clip(shade, 0, 1), 0, 1.15)
    patch = value_noise(x, z, 7, 4)
    return dict(dist=dist, along=along, height=height.astype(np.float32),
                shade=shade.astype(np.float32), patch=patch.astype(np.float32),
                length=length)


def bilinear(m, x, z):
    u = np.clip((x + WORLD) * (GRID - 1) / (2 * WORLD), 0, GRID - 1.001)
    v = np.clip((z + WORLD) * (GRID - 1) / (2 * WORLD), 0, GRID - 1.001)
    i, j = u.astype(np.int32), v.astype(np.int32)
    fu, fv = u - i, v - j
    k = i * GRID + j
    f = m.ravel()
    return ((f[k] * (1 - fu) + f[k + GRID] * fu) * (1 - fv) +
            (f[k + 1] * (1 - fu) + f[k + GRID + 1] * fu) * fv)


def scenery(w):
    pts, length = track(1500)
    tan = np.roll(pts, -1, 0) - np.roll(pts, 1, 0)
    tan /= np.hypot(*tan.T)[:, None]
    out = []
    for k in range(0, 1500, 42):
        for side in (-1, 1):
            n = np.array([tan[k, 1], -tan[k, 0]]) * side
            out.append(('post', *(pts[k] + n * 7.2), 1.7, 0))
    for _ in range(4000):
        x, z = rng.uniform(-WORLD + 8, WORLD - 8, 2)
        d = abs(bilinear(w['dist'], np.array([x]), np.array([z]))[0])
        if 10 < d < 46 and rng.random() < 0.16 * (1 if d < 26 else 0.45):
            out.append(('tree', x, z, rng.uniform(4.5, 8.5), 0))
    for k, colour in ((36, 0), (530, 1), (1010, 2)):
        out.append(('gate', *pts[k], 6.4, (tan[k, 0], tan[k, 1], colour)))
    return out


GATES = [((255, 85, 85), (120, 4, 4)), ((255, 255, 85), (110, 110, 20)),
         ((255, 85, 255), (110, 8, 110))]


def sky(az, el):
    level = 0.98 - 0.50 * smooth(0.06, 0.50, el)
    puff = (np.sin(az * 3 + 1) + 0.6 * np.sin(az * 7 + 2) + 0.35 * np.sin(az * 17)) * 0.035
    edge = np.clip(puff, 0, 1) - np.abs(el - 0.25 - 0.03 * np.sin(az * 5))
    level = np.where(edge > 0, 1.0, level)
    ridge = 0.085 + 0.045 * np.sin(az * 4) + 0.03 * np.sin(az * 9 + 1) + 0.016 * np.sin(az * 23)
    slope = np.cos(az * 4) * 0.18 + np.cos(az * 9 + 1) * 0.27 + np.cos(az * 23) * 0.37
    level = np.where(el < ridge, np.where(slope > 0, 0.42, 0.26), level)
    return np.array([85, 255, 255.]) * level[..., None] ** (1 / 2.2)


def render(view, w, things):
    pts, length = track(VIEWS)
    ahead, _ = track(VIEWS * 8)
    p = pts[view]
    look = ahead[(view * 8 + 40) % len(ahead)] - ahead[(view * 8 - 8) % len(ahead)]
    yaw = np.arctan2(look[1], look[0])
    ground = lambda x, z: bilinear(w['height'], np.atleast_1d(x), np.atleast_1d(z))
    eye = ground(*p)[0] + EYE
    front = ahead[(view * 8 + 40) % len(ahead)]
    pitch = np.clip((ground(*front)[0] - ground(*p)[0]) / 9.0, -0.12, 0.12) * 0.7

    hh = H * SS
    sx = (np.arange(W) + 0.5 - W / 2) / FOCAL
    sy = (HORIZON * H - (np.arange(hh) + 0.5) / SS) * PIXEL_ASPECT / FOCAL + pitch
    fx, fz = np.cos(yaw), np.sin(yaw)
    dx = (fx - sx * fz)[None].repeat(hh, 0)
    dz = (fz + sx * fx)[None].repeat(hh, 0)
    dy = sy[:, None].repeat(W, 1)
    depth = np.full(dx.shape, np.inf)
    live = np.arange(dx.size)
    ddx, ddy, ddz = dx.ravel(), dy.ravel(), dz.ravel()
    flat = depth.ravel()
    t0, g0 = 0.5, None
    for t in 0.9 * 1.052 ** np.arange(108):
        x, z = p[0] + ddx[live] * t, p[1] + ddz[live] * t
        gap = eye + ddy[live] * t - bilinear(w['height'], x, z)
        out = (np.abs(x) > WORLD) | (np.abs(z) > WORLD)
        hit = (gap < 0) & ~out
        if g0 is None:
            g0 = np.full(live.size, EYE)
        flat[live[hit]] = t0 + (t - t0) * g0[hit] / (g0[hit] - gap[hit])
        keep = ~hit & ~out
        live, g0, t0 = live[keep], gap[keep], t
        if not live.size:
            break
    depth = flat.reshape(dx.shape)

    img = sky(np.arctan2(dz, dx), dy / np.hypot(dx, dz))
    g = np.isfinite(depth)
    t = depth[g]
    x, z = p[0] + dx[g] * t, p[1] + dz[g] * t
    d = bilinear(w['dist'], x, z)
    a = np.abs(d)
    iu = np.clip(np.rint((x + WORLD) * (GRID - 1) / (2 * WORLD)).astype(int), 0, GRID - 1)
    iv = np.clip(np.rint((z + WORLD) * (GRID - 1) / (2 * WORLD)).astype(int), 0, GRID - 1)
    s = w['along'][iu, iv]
    unit = length / round(length / 4)
    band = (np.floor(s / (2 * unit)) % 2)[:, None]
    fade = np.clip((t - 35) / 45, 0, 1)[:, None]
    band = band * (1 - fade) + 0.5 * fade
    c = band * np.array([10, 190, 10.]) + (1 - band) * np.array([4, 138, 6.])
    lush = smooth(9, 16, a)[:, None]
    wild = np.where(bilinear(w['patch'], x, z)[:, None] > 0.52,
                    np.array([40, 190, 36.]), np.array([12, 120, 24.]))
    c = c * (1 - lush) + wild * lush
    c *= bilinear(w['shade'], x, z)[:, None]
    kerb = (a > ROAD) & (a < KERB)
    c[kerb] = np.where((np.floor(s / (unit / 2)) % 2 == 0)[:, None],
                       np.array([176, 6, 6.]), np.array([245, 245, 245.]))[kerb]
    road = a <= ROAD
    tar = band * 44 + 84
    c[road] = (tar * np.ones(3))[road]
    line = ((a < 0.17 + t * 0.002) & (np.floor(s / unit) % 2 == 0) |
            (np.abs(a - ROAD + 0.35) < 0.12 + t * 0.001))
    c[line & road] = (250, 250, 250)
    start = road & (s > 8.2) & (s < 10.6)
    chk = (np.floor(d / 0.8) + np.floor(s / 0.8)) % 2 == 0
    c[start] = np.where(chk[:, None], 250., 10.)[start]
    haze = (np.clip((t - 60) / 190, 0, 0.55))[:, None]
    img[g] = c * (1 - haze) + np.array([150, 200, 235.]) * haze

    def project(px, py, pz):
        rx, rz = px - p[0], pz - p[1]
        f = rx * fx + rz * fz
        r = -rx * fz + rz * fx
        return (f, W / 2 + FOCAL * r / f,
                (HORIZON * H + (pitch - (py - eye) / f) * FOCAL / PIXEL_ASPECT) * SS)

    todo = []
    for kind, ox, oz, size, extra in things:
        f = (ox - p[0]) * fx + (oz - p[1]) * fz
        if 1.6 < f < 170:
            todo.append((f, kind, ox, oz, size, extra))

    def paint(polygon, colour, f):
        xs, ys = [q[0] for q in polygon], [q[1] for q in polygon]
        x0, x1 = max(0, int(min(xs)) - 1), min(W, int(max(xs)) + 2)
        y0, y1 = max(0, int(min(ys)) - 1), min(hh, int(max(ys)) + 2)
        if x0 >= x1 or y0 >= y1:
            return
        m = Image.new('1', (x1 - x0, y1 - y0))
        ImageDraw.Draw(m).polygon([(a - x0, b - y0) for a, b in polygon], fill=1)
        m = np.asarray(m) & (f < depth[y0:y1, x0:x1] + 0.6)
        h = np.clip((f - 60) / 190, 0, 0.55)
        img[y0:y1, x0:x1][m] = np.array(colour) * (1 - h) + np.array([150, 200, 235.]) * h

    for f, kind, ox, oz, size, extra in sorted(todo, key=lambda o: -o[0]):
        gy = ground(ox, oz)[0]
        if kind == 'gate':
            tx, tz, style = extra
            beam, trim = GATES[style]
            nx, nz = tz, -tx
            ends = []
            for side in (-1, 1):
                ex, ez = ox + nx * 6.6 * side, oz + nz * 6.6 * side
                if (ex - p[0]) * fx + (ez - p[1]) * fz < 1.0:
                    break
                ends.append((ex, ez))
            if len(ends) < 2:
                continue
            for ex, ez in ends:
                f2, x0, y0 = project(ex, gy - 1, ez)
                _, _, y1 = project(ex, gy + size, ez)
                half = FOCAL * 0.32 / f2
                paint([(x0 - half, y0), (x0 + half, y0), (x0 + half, y1), (x0 - half, y1)], (240, 240, 240), f2)
                paint([(x0, y0), (x0 + half, y0), (x0 + half, y1), (x0, y1)], (150, 150, 150), f2)
            for lo, hi, colour in ((size - 1.7, size, beam), (size - 1.15, size - 0.55, trim)):
                q = [project(ends[0][0], gy + lo, ends[0][1]), project(ends[1][0], gy + lo, ends[1][1]),
                     project(ends[1][0], gy + hi, ends[1][1]), project(ends[0][0], gy + hi, ends[0][1])]
                paint([(a, b) for _, a, b in q], colour, f)
            continue
        _, cx, y0 = project(ox, gy - 0.3, oz)
        _, _, y1 = project(ox, gy + size, oz)
        px = FOCAL / f
        if not -200 < cx < W + 200:
            continue
        if kind == 'post':
            mid = y0 + (y1 - y0) * 0.62
            paint([(cx - .16 * px, y0), (cx + .16 * px, y0), (cx + .16 * px, mid), (cx - .16 * px, mid)], (245, 245, 245), f)
            paint([(cx - .16 * px, mid), (cx + .16 * px, mid), (cx + .16 * px, y1), (cx - .16 * px, y1)], (178, 6, 6), f)
        else:
            half = size * 0.27 * px
            trunk = y0 + (y1 - y0) * 0.16
            paint([(cx - .2 * px, y0), (cx + .2 * px, y0), (cx + .2 * px, trunk), (cx - .2 * px, trunk)], (150, 84, 20), f)
            for lo, hi, k in ((0.14, 0.62, 1.0), (0.40, 1.0, 0.74)):
                a, b = y0 + (y1 - y0) * lo, y0 + (y1 - y0) * hi
                paint([(cx - half * k, a), (cx + half * k, a), (cx, b)], (36, 160, 40), f)
                paint([(cx + half * k * .1, a), (cx + half * k, a), (cx, b)], (6, 84, 26), f)
    img = img.reshape(H, SS, W, 3).mean(1)
    return np.clip(img, 0, 255).astype(np.uint8)


_state = None


def _job(view):
    global _state
    if _state is None:
        w = build_world()
        _state = (w, scenery(w))
    return render(view, *_state)


def car_sprite(turn: int) -> Image.Image:
    """RGBA 144x48 car (drawn on an 8px cell grid), dark-on-white C128 plate."""
    RW, RH = 18, 6
    im = Image.new('RGBA', (RW * 8, RH * 8), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    BLACK = (0, 0, 0, 255)
    SHADE = (85, 85, 85, 255)
    NAVY = (0, 0, 170, 255)
    BLUE = (85, 85, 255, 255)
    GLASS = (0, 170, 170, 255)
    LAMP = (255, 85, 85, 255)
    CHROME = (170, 170, 170, 255)
    WHITE = (255, 255, 255, 255)

    def box(x0, y0, x1, y1, c):
        d.rectangle([x0, y0, x1, y1], fill=c)

    def both(x0, y0, x1, y1, c):
        box(x0, y0, x1, y1, c)
        box(143 - x1, y0, 143 - x0, y1, c)

    n = turn * 8
    d.polygon([(43 + n, 0), (100 + n, 0), (103 + n, 2), (103 + n, 7), (40 + n, 7), (40 + n, 2)], fill=BLUE)
    box(44 + n, 5, 99 + n, 7, BLACK)
    for y in range(8):
        box(39 - y + n, 8 + y, 39 + n, 8 + y, BLUE)
        box(104 + n, 8 + y, 104 + y + n, 8 + y, BLUE)
    box(40 + n, 8, 103 + n, 15, GLASS)
    for x in (53, 81):
        d.rounded_rectangle([x + n, 10, x + 9 + n, 17], 2, fill=BLACK)
    d.polygon([(11, 16), (132, 16), (135, 18), (135, 23), (8, 23), (8, 18)], fill=BLUE)
    box(16, 20, 127, 20, BLACK)
    box(0, 24, 143, 31, BLUE)
    both(0, 24, 1, 24, (0, 0, 0, 0))
    both(0, 25, 0, 25, (0, 0, 0, 0))
    both(8, 24, 39, 31, BLACK)
    both(9, 25, 22, 30, LAMP)
    both(25, 25, 38, 30, LAMP)
    plate = {'C': (0xff, 0xc3, 0x99, 0x9f, 0x9f, 0x99, 0xc3, 0xff),
             '1': (0xff, 0xe7, 0xc7, 0xe7, 0xe7, 0xe7, 0xc3, 0xff),
             '2': (0xff, 0xc3, 0x99, 0xf3, 0xe7, 0xcf, 0x81, 0xff),
             '8': (0xff, 0xc3, 0x99, 0xc3, 0x99, 0x99, 0xc3, 0xff)}
    for i, c in enumerate('C128'):
        for y, row in enumerate(plate[c]):
            for x in range(8):
                im.putpixel((56 + i * 8 + x, 24 + y), WHITE if row >> (7 - x) & 1 else BLACK)
    both(0, 32, 6, 39, BLUE)
    both(7, 32, 7, 39, BLACK)
    box(24, 32, 119, 37, NAVY)
    box(24, 38, 119, 39, BLACK)
    both(40, 32, 47, 39, BLACK)
    both(41, 34, 46, 38, CHROME)
    both(43, 35, 44, 37, BLACK)
    for y in range(40, 48):
        for x in range(24, 120):
            if (x + y) % 2 == 0:
                im.putpixel((x, y), SHADE if y > 41 else BLACK)
            else:
                im.putpixel((x, y), BLACK)
    wheel = Image.new('RGBA', (16, 16), (90, 90, 90, 255))
    wd = ImageDraw.Draw(wheel)
    for y in range(2, 14, 4):
        wd.rectangle([0, y, 15, y + 1], fill=(10, 10, 10, 255))
    im.paste(wheel, (8, 32))
    im.paste(wheel, (120, 32))
    return im.resize((96, 32), Image.BOX)


def main():
    out = Path(sys.argv[1] if len(sys.argv) > 1 else 'progs/bx3d_ride.bx3d')
    limit = int(sys.argv[2]) if len(sys.argv) > 2 else VIEWS
    with ProcessPoolExecutor() as pool:
        views = np.stack(list(pool.map(_job, range(limit), chunksize=7)))
    pal = fit_palette(views, CFG)
    libs, codes, attrs = encode_views(views, pal, CFG)
    sprites = [sprite_from_image(car_sprite(t), pal) for t in (0, -1, 1)]
    write_pack(out, pal, libs, codes, attrs, CFG, sprites)
    print(f"ride: {len(views)} views, {libs.shape[0]} libs, "
          f"{len(sprites)} sprites -> {out} ({out.stat().st_size} bytes)")


if __name__ == '__main__':
    main()
