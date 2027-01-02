#!/usr/bin/env python3
"""bx3d_render_bob.py -- render the Bob-omb Battlefield level pack.

A Mario 64 homage on the BX3D pre-rendered tile engine: 11x11 camera cells x
4 headings (484 views) of a detailed battlefield with a stone castle gate,
spring bridge over the moat, pond, flowered meadow, a terraced spiral trail
to the King Bob-omb summit, a fenced Chain Chomp pen, a Bob-omb Buddy
cannon and a floating cloud island. Dynamic actors (Mario, eight Red Coins,
Chain Chomp, King Bob-omb and three Power Stars) are palette-indexed sprites
overlaid by progs/src/bob.c with the same camera projection. Hero sprites
and the icon are cut from tools/assets/mario64_sprites_mfgg.png (Mario 64
Sprite Pack conversion by Thund3r Dragon, MFGG; see PROVENANCE.json). Writes
progs/bx3d_bob.bx3d, progs/src/bobmap.h and progs/icons/mario.png.
"""
from __future__ import annotations

import math
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
from bx3d_pack import (BX3DPackConfig, encode_views, sprite_from_image,
                       sprite_from_indexed, write_pack)

NGRID = 11
CELL = 8.0
VIEWS = NGRID * NGRID * 4
W, H = 320, 200
FOCAL = 220.0
HORIZON_Y = 95.0
EYE = 2.8
CFG = BX3DPackConfig(cell=4, views_per_lib=6, kmeans_rounds=8, seed=5)
CFG_COLORS = 16

PALETTE = np.array([
    (0, 0, 0), (16, 66, 28), (34, 126, 40), (64, 180, 56),
    (132, 216, 94), (74, 44, 22), (142, 94, 50), (255, 224, 64),
    (255, 150, 38), (222, 50, 44), (48, 108, 204), (104, 180, 242),
    (246, 246, 246), (170, 176, 188), (88, 92, 108), (246, 206, 166),
], np.uint8)

SUMMIT = (0.0, -24.0)
PEN = (24.0, 16.0)
POND = (-24.0, 16.0)
BRIDGE_Z0, BRIDGE_Z1, BRIDGE_HALF = 29.0, 35.5, 4.0
MOAT_Z0, MOAT_Z1, MOAT_HALF = 28.5, 36.0, 20.0
CASTLE_Z = 56.0
TRAIL = [
    ((0.0, 44.0), (0.0, 26.0)),
    ((0.0, 26.0), (8.0, 20.0)),
    ((8.0, 20.0), (16.0, 12.0)),
    ((16.0, 12.0), (17.0, 0.0)),
    ((17.0, 0.0), (12.0, -12.0)),
    ((12.0, -12.0), (4.0, -20.0)),
    ((4.0, -20.0), (0.0, -24.0)),
    ((0.0, -24.0), (-8.0, -25.0)),
    ((-8.0, -25.0), (-15.0, -18.0)),
    ((-15.0, -18.0), (-18.0, -8.0)),
    ((-18.0, -8.0), (-12.0, 3.0)),
    ((-12.0, 3.0), (-3.0, 7.0)),
    ((-3.0, 7.0), (5.0, 1.0)),
    ((5.0, 1.0), (9.0, -7.0)),
    ((9.0, -7.0), (5.0, -15.0)),
    ((5.0, -15.0), (0.0, -19.0)),
    ((0.0, -19.0), (0.0, -24.0)),
    ((0.0, 26.0), (10.0, 26.0)),
    ((10.0, 26.0), (17.0, 19.0)),
    ((0.0, 26.0), (-11.0, 27.0)),
    ((-11.0, 27.0), (-21.0, 22.0)),
]
SUN_AZ = -0.55
SUN_ELEV = 0.42
SUN_DIR = np.array([math.cos(SUN_AZ) * math.cos(SUN_ELEV),
                    math.sin(SUN_ELEV),
                    math.sin(SUN_AZ) * math.cos(SUN_ELEV)])
SUN_DIR /= np.linalg.norm(SUN_DIR)


def on_bridge(x, z):
    return (np.abs(x) < BRIDGE_HALF) & (z > BRIDGE_Z0 - 0.4) & (z < BRIDGE_Z1 + 0.4)


def in_moat(x, z):
    return ((np.abs(x) < MOAT_HALF) & (z > MOAT_Z0) & (z < MOAT_Z1) &
            ~on_bridge(x, z))


def terrain_h(x, z):
    x = np.asarray(x, dtype=np.float64)
    z = np.asarray(z, dtype=np.float64)
    dx, dz = x - SUMMIT[0], z - SUMMIT[1]
    d = np.hypot(dx, dz)
    hill = 15.2 / (1.0 + (d / 7.2) ** 2) + 2.3 * np.exp(-(d / 4.4) ** 2)
    hill = hill + 0.55 * np.sin(d * 0.95) * np.exp(-(d / 14.0) ** 2)
    roll = (0.55 * np.sin(x * 0.11 + 1.3) +
            0.50 * np.cos(z * 0.12 - 0.4) +
            0.22 * np.sin(x * 0.29 + z * 0.21))
    base = 0.50 + roll
    pd = np.hypot(x - POND[0], z - POND[1])
    bowl = np.clip(1.0 - pd / 8.5, 0, 1)
    h = base + hill - 2.6 * bowl
    h = np.where(in_moat(x, z), -0.75, h)
    h = np.where(on_bridge(x, z), 1.0, h)
    return h


def dist_path(x, z):
    best = None
    for (ax, az), (bx, bz) in TRAIL:
        vx, vz = bx - ax, bz - az
        l2 = vx * vx + vz * vz
        t = np.clip(((x - ax) * vx + (z - az) * vz) / l2, 0, 1)
        d = np.hypot(x - (ax + t * vx), z - (az + t * vz))
        best = d if best is None else np.minimum(best, d)
    return best


def sky_colors(az, el):
    t = np.clip(el * 1.35 + 0.22, 0, 1)
    c = PALETTE[11][None, :] * (1 - t[:, None]) + PALETTE[10][None, :] * t[:, None]
    cloud = np.zeros(el.shape, bool)
    for caz, cel, spread in ((-1.35, 0.30, 0.13), (-0.45, 0.25, 0.09),
                             (0.55, 0.33, 0.12), (1.60, 0.27, 0.10),
                             (2.55, 0.36, 0.08)):
        da = ((az - caz + math.pi) % (2.0 * math.pi)) - math.pi
        puff = np.hypot(da * 1.15, (el - cel) * 1.5)
        wobble = 0.80 + 0.20 * np.sin(az * 17.0 + el * 23.0)
        cloud |= puff < spread * wobble
    c[cloud] = PALETTE[12]
    ridge = 0.028 + 0.014 * np.sin(az * 5.0 + 0.4) + 0.010 * np.sin(az * 11.0)
    far_hill = (el >= 0) & (el < ridge)
    c[far_hill] = PALETTE[1]
    ridge2 = ridge * 0.55
    far_hill2 = (el >= 0) & (el < ridge2)
    c[far_hill2] = PALETTE[2] * 0.55 + PALETTE[14] * 0.45
    da = ((az - SUN_AZ + math.pi) % (2 * math.pi)) - math.pi
    dse = np.hypot(da, el - SUN_ELEV)
    c[dse < 0.17] = PALETTE[8]
    c[dse < 0.12] = PALETTE[7]
    c[dse < 0.085] = PALETTE[12]
    return c


def build_objects():
    objs = []
    edge = 42.0
    step = 5.2
    for side in range(4):
        for k in range(-8, 9):
            if side == 0:
                x, z = k * step, -edge
            elif side == 1:
                x, z = edge, k * step
            elif side == 2:
                x, z = k * step, edge
            else:
                x, z = -edge, k * step
            if side == 2 and abs(x) < 20:
                continue
            objs.append(('post', x, z, 3.3, (156, 108, 58), (78, 48, 28)))
    for side in range(4):
        for k in range(-8, 8):
            if side == 0:
                a, b = (k * step, -edge), ((k + 1) * step, -edge)
            elif side == 1:
                a, b = (edge, k * step), (edge, (k + 1) * step)
            elif side == 2:
                a, b = (k * step, edge), ((k + 1) * step, edge)
            else:
                a, b = (-edge, k * step), (-edge, (k + 1) * step)
            if side == 2 and (abs(a[0]) < 20 or abs(b[0]) < 20):
                continue
            for lo, hi in ((1.15, 1.5), (2.35, 2.7)):
                objs.append(('rail3', a, b, lo, hi, (156, 108, 58), (78, 48, 28)))
    for side in (-1, 1):
        bx = side * (BRIDGE_HALF + 0.25)
        for k in range(6):
            z = BRIDGE_Z0 + 0.35 + k * 1.05
            objs.append(('post', bx, z, 1.9, (184, 136, 78), (78, 48, 28)))
        for k in range(5):
            za = BRIDGE_Z0 + 0.35 + k * 1.05
            zb = za + 1.05
            for lo, hi in ((1.45, 1.78), (2.05, 2.32)):
                objs.append(('rail3', (bx, za), (bx, zb), lo, hi,
                             (184, 136, 78), (78, 48, 28)))
    stone = (188, 190, 200)
    dark = (72, 74, 88)
    roof = (190, 54, 46)
    for x0, x1 in ((-23.0, -5.2), (5.2, 23.0)):
        objs.append(('blocks', x0, x1, CASTLE_Z, 0.4, 9.0, stone, dark, 2.8, 1.35))
        for x in np.arange(x0, x1 - 0.6, 2.2):
            objs.append(('slab', x, x + 1.25, CASTLE_Z - 0.12, 9.0, 10.25,
                         (210, 212, 220), dark))
    objs.append(('blocks', -5.2, 5.2, CASTLE_Z + 0.2, 6.0, 12.6, stone, dark, 2.4, 1.35))
    objs.append(('slab', -5.2, 5.2, CASTLE_Z - 0.2, 12.6, 13.5, (204, 206, 214), dark))
    for x in (-4.2, 4.2):
        for y in (7.4, 10.0):
            objs.append(('window', x, CASTLE_Z - 0.35, y, 1.1, 1.5, (26, 34, 58), dark))
    objs.append(('gate', 0.0, CASTLE_Z - 0.35, 0.4, 6.0, 4.1, (30, 24, 22)))
    objs.append(('gate_door', 0.0, CASTLE_Z - 0.55, 0.4, 5.0, 3.3, (110, 68, 34)))
    for tx in (-17.0, 17.0):
        objs.append(('tower', tx, CASTLE_Z + 0.8, 4.2, 16.5, 0.4, 4.8,
                     stone, dark, roof, 1))
    objs.append(('tower', 0.0, CASTLE_Z + 7.0, 5.2, 25.0, 0.4, 6.2,
                 stone, dark, roof, 2))
    for tx in (-27.0, 27.0):
        objs.append(('tower', tx, CASTLE_Z + 4.0, 3.2, 13.0, 0.4, 3.8,
                     (172, 174, 186), dark, roof, 0))
    x0, x1, z0, z1 = PEN[0] - 6, PEN[0] + 6, PEN[1] - 6, PEN[1] + 6
    for k in range(7):
        px = x0 + k * 2
        for pz in (z0, z1):
            if pz == z0 and abs(px - PEN[0]) < 3.1:
                continue
            objs.append(('post', px, pz, 3.8, (170, 122, 66), (78, 48, 28)))
    for k in range(7):
        pz = z0 + k * 2
        objs.append(('post', x0, pz, 3.8, (170, 122, 66), (78, 48, 28)))
        objs.append(('post', x1, pz, 3.8, (170, 122, 66), (78, 48, 28)))
    for k in range(6):
        a, b = (x0 + k * 2, z0), (x0 + (k + 1) * 2, z0)
        if not (abs(a[0] - PEN[0]) < 3.1 or abs(b[0] - PEN[0]) < 3.1):
            objs.append(('rail3', a, b, 1.2, 1.55, (170, 122, 66), (78, 48, 28)))
            objs.append(('rail3', a, b, 2.5, 2.85, (170, 122, 66), (78, 48, 28)))
        for za, zb in (((x0 + k * 2, z1), (x0 + (k + 1) * 2, z1)),
                       ((x0, z0 + k * 2), (x0, z0 + (k + 1) * 2)),
                       ((x1, z0 + k * 2), (x1, z0 + (k + 1) * 2))):
            objs.append(('rail3', za, zb, 1.2, 1.55, (170, 122, 66), (78, 48, 28)))
            objs.append(('rail3', za, zb, 2.5, 2.85, (170, 122, 66), (78, 48, 28)))
    for k in range(8):
        a = k * math.pi / 4.0
        objs.append(('rock', SUMMIT[0] + 4.8 * math.cos(a),
                     SUMMIT[1] + 4.8 * math.sin(a), 1.5, (170, 174, 186), dark))
    for px, pz, ph in ((-17.0, CASTLE_Z + 0.8, 22.0),
                       (17.0, CASTLE_Z + 0.8, 22.0),
                       (0.0, CASTLE_Z + 7.0, 33.0),
                       (0.0, -24.0, 8.2)):
        objs.append(('flagpole', px, pz, ph,
                     (232, 234, 240), dark, (218, 52, 44)))
    trees = [
        (-34, -32, 8.8), (-30, -8, 7.6), (-35, 12, 8.4), (-29, 33, 7.8),
        (-18, 35, 8.2), (18, 35, 8.0), (29, 31, 8.6), (35, 10, 7.8),
        (35, -12, 8.4), (29, -31, 8.8), (17, -35, 7.7), (-4, -37, 8.2),
        (-17, -34, 7.8), (-27, -21, 8.5), (26, -23, 7.9), (28, -3, 8.1),
        (-22, 2, 7.5), (8, 31, 7.6), (-9, 27, 8.0), (22, 5, 7.7),
        (-31, 25, 8.1), (13, 26, 7.4), (34, 29, 8.3), (-36, -18, 8.0),
    ]
    for tx, tz, th in trees:
        objs.append(('tree', tx, tz, th, 0))
        objs.append(('bush', tx + 1.6, tz - 1.2, 2.0))
    for bx, bz in ((-16, 12), (12, 18), (-9, -12), (14, -24), (-24, 30),
                   (4, 14), (25, 22), (-33, 2), (30, -20), (2, -34)):
        objs.append(('bush', bx, bz, 1.8))
    for rx, rz, rh in ((-18, -6, 2.6), (15, 2, 2.2), (-24, 8, 2.4),
                       (8, -14, 2.7), (26, -14, 2.5), (-10, 12, 2.0),
                       (12, -29, 2.6), (-20, -28, 2.2), (33, 18, 2.3)):
        objs.append(('rock', rx, rz, rh, (180, 184, 196), dark))
    objs.append(('sign', 4.5, 26.5, 3.4, (224, 188, 116), (78, 48, 28)))
    objs.append(('cannon', -27.0, 2.0, 0.0, (52, 56, 68), (132, 88, 46)))
    objs.append(('buddy', -23.5, 5.5, 4.2, (232, 120, 150), (52, 56, 68)))
    objs.append(('island', 18.0, -36.0, 20.0, 14.0, 0))
    return objs


def _ellipse_pts(cx, cy, rx, ry, n=14):
    return [(cx + rx * math.cos(2 * math.pi * k / n),
             cy + ry * math.sin(2 * math.pi * k / n)) for k in range(n)]


def render_view(job):
    gx, gz, heading = job
    cx = (gx - (NGRID - 1) / 2.0) * CELL
    cz = (gz - (NGRID - 1) / 2.0) * CELL
    cy = float(terrain_h(np.array([cx]), np.array([cz]))[0]) + EYE
    yaw = -math.pi / 2 + heading * (math.pi / 2)
    fx, fz = math.cos(yaw), math.sin(yaw)
    sx = (np.arange(W) + 0.5 - W / 2.0) / FOCAL
    sy = (HORIZON_Y - (np.arange(H) + 0.5)) / FOCAL
    rgt = np.array([-fz, 0.0, fx])
    fwd = np.array([fx, 0.0, fz])
    up = np.array([0.0, 1.0, 0.0])
    dx = fwd[0] + rgt[0] * sx[None, :] + up[0] * sy[:, None]
    dy = fwd[1] + rgt[1] * sx[None, :] + up[1] * sy[:, None]
    dz = fwd[2] + rgt[2] * sx[None, :] + up[2] * sy[:, None]
    norm = np.sqrt(dx * dx + dy * dy + dz * dz)
    dx /= norm; dy /= norm; dz /= norm
    depth = np.full((H, W), np.inf)
    t = 0.40
    tx = np.zeros((H, W), np.float32)
    tz = np.zeros((H, W), np.float32)
    for _ in range(108):
        px = cx + dx * t
        pz = cz + dz * t
        py = cy + dy * t
        h = terrain_h(px, pz)
        hit = (py <= h) & np.isinf(depth)
        if hit.any():
            depth[hit] = t
            tx[hit] = px[hit]
            tz[hit] = pz[hit]
        t = t * 1.045 + 0.24
    img = np.zeros((H, W, 3), np.uint8)
    az = np.arctan2(dz, dx)
    el = dy
    img[:] = sky_colors(az.ravel(), el.ravel()).reshape(H, W, 3)
    ground = np.isfinite(depth)
    gxw = tx[ground]; gzw = tz[ground]
    gy_values = terrain_h(gxw, gzw)
    eps = 0.50
    hx = (terrain_h(gxw + eps, gzw) - terrain_h(gxw - eps, gzw)) / (2 * eps)
    hz = (terrain_h(gxw, gzw + eps) - terrain_h(gxw, gzw - eps)) / (2 * eps)
    light = np.array([-0.45, 0.82, 0.36], dtype=np.float64)
    light /= np.linalg.norm(light)
    nrm = np.stack([-hx, np.ones_like(hx), -hz], 1)
    nrm /= np.linalg.norm(nrm, axis=1)[:, None]
    shade = np.clip((nrm @ light) * 0.82 + 0.30, 0, 1.25)
    shadow = np.zeros(len(gxw), dtype=bool)
    for sdist in (1.2, 2.6, 4.5, 7.2, 11.0, 16.0):
        sh_h = terrain_h(gxw + SUN_DIR[0] * sdist, gzw + SUN_DIR[2] * sdist)
        shadow |= sh_h > gy_values + 0.28 + sdist * 0.12
    shade[shadow] *= 0.58
    dp = dist_path(gxw, gzw)
    pond_d = np.hypot(gxw - POND[0], gzw - POND[1])
    summit_d = np.hypot(gxw - SUMMIT[0], gzw - SUMMIT[1])
    slope = np.hypot(hx, hz)
    dist_ground = depth[ground]
    patch = np.sin(gxw * 0.16 + 0.4) * np.cos(gzw * 0.15 - 0.2)
    col = np.empty((len(gxw), 3), np.float32)
    col[:] = PALETTE[2]
    col[patch > 0.22] = PALETTE[3]
    col[patch < -0.32] = PALETTE[1]
    col[patch > 0.72] = PALETTE[4]
    micro = (0.84 + 0.11 * np.sin(gxw * 1.35 + gzw * 0.72) +
             0.07 * np.cos(gxw * 0.93 - gzw * 1.12))
    flowers = ((np.sin(gxw * 0.87 + 0.7) * np.cos(gzw * 0.77 - 0.3) > 0.84) &
               (dp > 3.0) & (slope < 0.55))
    col[flowers] = PALETTE[4]
    trail = dp < 2.55
    col[trail] = PALETTE[6]
    col[dp < 1.35] = PALETTE[5]
    cobble = trail & (np.sin(gxw * 2.1 + gzw * 0.6) *
                      np.sin(gzw * 2.2 - gxw * 0.4) > 0.42)
    col[cobble] = PALETTE[15] * 0.62 + PALETTE[13] * 0.38
    rock = (summit_d < 5.4) | (slope > 1.12)
    col[rock] = PALETTE[13]
    strata = rock & (np.sin(gy_values * 2.1 + summit_d * 0.55) > 0.34)
    col[strata] = PALETTE[14]
    cracks = rock & (np.sin(gxw * 1.4 + gzw * 1.1 + gy_values * 0.7) > 0.62)
    col[cracks] = PALETTE[14] * 0.7
    moss = rock & (slope < 0.8) & (np.sin(gxw * 0.8) * np.cos(gzw * 0.7) > 0.35)
    col[moss] = PALETTE[2]
    plateau = summit_d < 3.5
    col[plateau] = PALETTE[12]
    tiles = plateau & ((np.sin(gxw * 2.6) * np.sin(gzw * 2.6)) > 0.72)
    col[tiles] = PALETTE[13]
    water = (pond_d < 6.5) | in_moat(gxw, gzw)
    col[water] = PALETTE[10]
    ripple = water & (np.sin(gxw * 1.9 + gzw * 1.4) > 0.42)
    col[ripple] = PALETTE[11]
    foam = water & (np.sin(gxw * 2.7 - gzw * 1.1) > 0.84)
    col[foam] = PALETTE[12]
    bridge = on_bridge(gxw, gzw)
    col[bridge] = PALETTE[6]
    planks = bridge & (np.sin(gzw * 3.1) > 0.28)
    col[planks] = PALETTE[5]
    edge = bridge & (np.abs(gxw) > BRIDGE_HALF - 0.55)
    col[edge] = PALETTE[13]
    col = col * (micro * shade)[:, None]
    haze = np.clip((dist_ground - 38) / 115, 0, 0.46)[:, None]
    fogc = np.array(PALETTE[11], np.float32)
    col = col * (1 - haze) + fogc * haze
    img[ground] = np.clip(col, 0, 255).astype(np.uint8)
    img = img.astype(np.float32)

    def project(px, py, pz):
        rx, rz = px - cx, pz - cz
        f = rx * fx + rz * fz
        r = -rx * fz + rz * fx
        if f < 0.8:
            return None
        return f, W / 2.0 + FOCAL * r / f, HORIZON_Y - FOCAL * (py - cy) / f

    def project_terrain(px, pz, lift):
        gy = float(terrain_h(np.array([px]), np.array([pz]))[0])
        return project(px, gy + lift, pz)

    def paint(poly, colr, f):
        if any(q is None for q in poly) or len(poly) < 3:
            return
        xs = [q[1] for q in poly]; ys = [q[2] for q in poly]
        x0, x1 = max(0, int(min(xs)) - 1), min(W, int(max(xs)) + 2)
        y0, y1 = max(0, int(min(ys)) - 1), min(H, int(max(ys)) + 2)
        if x0 >= x1 or y0 >= y1:
            return
        m = Image.new("1", (x1 - x0, y1 - y0))
        ImageDraw.Draw(m).polygon([(a - x0, b - y0) for _, a, b in poly], fill=1)
        mask = np.asarray(m) & (f < depth[y0:y1, x0:x1] + 0.75)
        if not mask.any():
            return
        hz = np.clip((f - 46) / 110, 0, 0.46)
        cc = np.array(colr, np.float32) * (1 - hz) + fogc * hz
        img[y0:y1, x0:x1][mask] = cc

    def screen_poly(f, cx_, cy_, rx, ry, n=12):
        return [(f, x, y) for x, y in _ellipse_pts(cx_, cy_, rx, ry, n)]

    def paint_rect(f, x0, y0, x1, y1, colr):
        paint([(f, x0, y0), (f, x1, y0), (f, x1, y1), (f, x0, y1)], colr, f)

    objs = build_objects()
    todo = []
    for o in objs:
        kind = o[0]
        if kind in ('rail', 'rail3'):
            a, b = o[1], o[2]
            f = ((a[0] + b[0]) / 2 - cx) * fx + ((a[1] + b[1]) / 2 - cz) * fz
        elif kind == 'blocks':
            f = ((o[1] + o[2]) / 2 - cx) * fx + (o[3] - cz) * fz
        elif kind in ('gate', 'gate_door'):
            f = (o[1] - cx) * fx + (o[2] - cz) * fz
        elif kind == 'island':
            f = (o[1] - cx) * fx + (o[2] - cz) * fz
        else:
            f = (o[1] - cx) * fx + (o[2] - cz) * fz
        if f > 0.8:
            todo.append((f, o))
    for f, o in sorted(todo, key=lambda q: -q[0]):
        kind = o[0]
        if kind == 'post':
            _, ox, oz, hgt, c1, c2 = o
            p0 = project_terrain(ox, oz, -0.2)
            p1 = project_terrain(ox, oz, hgt)
            if not p0 or not p1:
                continue
            f2, x0, y0 = p0; _, _, y1 = p1
            half = FOCAL * 0.18 / f2
            paint_rect(f2, x0 - half, y0, x0 + half, y1, c1)
            paint_rect(f2, x0, y0, x0 + half, y1, c2)
            paint_rect(f2, x0 - half * 1.2, y1 - half * 0.3,
                       x0 + half * 1.2, y1, c2)
        elif kind == 'rail3':
            _, a, b, lo, hi, c1, c2 = o
            q = [project_terrain(a[0], a[1], lo), project_terrain(b[0], b[1], lo),
                 project_terrain(b[0], b[1], hi), project_terrain(a[0], a[1], hi)]
            if all(q):
                fmin = min(p[0] for p in q)
                paint(q, c1, fmin)
                q2 = [project_terrain(a[0], a[1], lo + (hi - lo) * 0.65),
                      project_terrain(b[0], b[1], lo + (hi - lo) * 0.65),
                      project_terrain(b[0], b[1], hi), project_terrain(a[0], a[1], hi)]
                if all(q2):
                    paint(q2, c2, fmin)
        elif kind == 'blocks':
            _, x0w, x1w, zw, y0w, y1w, base, mortar, bw, bh = o
            q = [project(x0w, y0w, zw), project(x1w, y0w, zw),
                 project(x1w, y1w, zw), project(x0w, y1w, zw)]
            if all(q):
                fbase = min(p[0] for p in q)
                paint(q, mortar, fbase)
                row = 0
                y = y0w
                while y < y1w - 0.05:
                    y2 = min(y1w, y + bh)
                    off = 0.0 if row % 2 == 0 else bw * 0.5
                    x = x0w - off
                    while x < x1w:
                        xa = max(x0w, x); xb = min(x1w, x + bw)
                        if xb - xa > 0.15:
                            bq = [project(xa + 0.06, y + 0.06, zw-0.02),
                                  project(xb - 0.06, y + 0.06, zw-0.02),
                                  project(xb - 0.06, y2 - 0.06, zw-0.02),
                                  project(xa + 0.06, y2 - 0.06, zw-0.02)]
                            if all(bq):
                                tone = 0.92 + 0.12 * (((row * 7 + int(xa * 3)) % 5) / 4.0)
                                cc = np.clip(np.array(base) * tone, 0, 255)
                                paint(bq, cc, min(p[0] for p in bq))
                                hq = [project(xa + 0.06, y2 - 0.18, zw-0.03),
                                      project(xb - 0.06, y2 - 0.18, zw-0.03),
                                      project(xb - 0.06, y2 - 0.06, zw-0.03),
                                      project(xa + 0.06, y2 - 0.06, zw-0.03)]
                                if all(hq):
                                    paint(hq, np.clip(cc * 1.14 + 8, 0, 255),
                                          min(p[0] for p in hq))
                        x += bw
                    y += bh
                    row += 1
        elif kind == 'slab':
            _, x0w, x1w, zw, y0w, y1w, c1, c2 = o
            q = [project(x0w, y0w, zw), project(x1w, y0w, zw),
                 project(x1w, y1w, zw), project(x0w, y1w, zw)]
            if all(q):
                paint(q, c1, min(p[0] for p in q))
                q2 = [project(x0w, y1w - 0.32, zw - 0.2),
                      project(x1w, y1w - 0.32, zw - 0.2),
                      project(x1w, y1w, zw - 0.2),
                      project(x0w, y1w, zw - 0.2)]
                if all(q2):
                    paint(q2, c2, min(p[0] for p in q2))
        elif kind == 'window':
            _, ox, oz, oy, ww, wh, c1, c2 = o
            q = [project(ox - ww / 2, oy, oz), project(ox + ww / 2, oy, oz),
                 project(ox + ww / 2, oy + wh, oz), project(ox - ww / 2, oy + wh, oz)]
            if all(q):
                paint(q, c1, min(p[0] for p in q))
                qs = [project(ox - ww / 2 - 0.12, oy - 0.16, oz - 0.02),
                      project(ox + ww / 2 + 0.12, oy - 0.16, oz - 0.02),
                      project(ox + ww / 2 + 0.12, oy, oz - 0.02),
                      project(ox - ww / 2 - 0.12, oy, oz - 0.02)]
                if all(qs):
                    paint(qs, c2, min(p[0] for p in qs))
        elif kind == 'gate':
            _, ox, oz, y0w, y1w, hw, c1 = o
            q = [project(ox - hw, y0w, oz), project(ox + hw, y0w, oz),
                 project(ox + hw, y1w, oz), project(ox - hw, y1w, oz)]
            if all(q):
                paint(q, c1, min(p[0] for p in q))
        elif kind == 'gate_door':
            _, ox, oz, y0w, y1w, hw, c1 = o
            q = [project(ox - hw, y0w, oz), project(ox + hw, y0w, oz),
                 project(ox + hw, y1w, oz), project(ox - hw, y1w, oz)]
            if all(q):
                paint(q, c1, min(p[0] for p in q))
                for k in range(1, 4):
                    xx = ox - hw + k * (2 * hw / 4.0)
                    p = project(xx, y0w, oz - 0.02)
                    p2 = project(xx, y1w, oz - 0.02)
                    if p and p2:
                        paint([(p[0], p[1] - 1, p[2]), (p[0], p[1] + 1, p[2]),
                               (p2[0], p2[1] + 1, p2[2]), (p2[0], p2[1] - 1, p2[2])],
                              (62, 34, 18), min(p[0], p2[0]))
                for yy in (y0w + 1.3, y1w - 1.4):
                    p = project(ox - hw, yy, oz - 0.03)
                    p2 = project(ox + hw, yy, oz - 0.03)
                    if p and p2:
                        paint([(p[0], p[1], p[2] - 2), (p2[0], p2[1], p2[2] - 2),
                               (p2[0], p2[1], p2[2] + 2), (p[0], p[1], p[2] + 2)],
                              (58, 58, 68), min(p[0], p2[0]))
        elif kind == 'tower':
            _, ox, oz, rad, hgt, basey, roofh, c1, c2, cr, flag = o
            p0 = project_terrain(ox, oz, basey)
            p1 = project_terrain(ox, oz, basey + hgt)
            if not p0 or not p1:
                continue
            f2, x0, y0 = p0; _, _, y1 = p1
            hw = FOCAL * rad / f2
            for s in range(6):
                t0 = -1.0 + s * (2.0 / 6.0)
                t1 = t0 + (2.0 / 6.0)
                shadev = 0.72 + 0.30 * math.cos((t0 + t1) * 0.5 * math.pi)
                cc = np.clip(np.array(c1) * shadev, 0, 255)
                paint_rect(f2, x0 + hw * t0, y1, x0 + hw * t1, y0, cc)
            for row in range(int(hgt / 1.8)):
                yy = y1 + (y0 - y1) * (row / max(1.0, hgt / 1.8))
                paint_rect(f2, x0 - hw, yy, x0 + hw, yy + max(1.0, (y0 - y1) * 0.035), c2)
            for k in range(5):
                xx = x0 - hw + (k + 0.5) * (2 * hw / 5.0)
                if (flag == 2 and k in (0, 2, 4)) or flag == 0:
                    continue
                paint_rect(f2, xx - hw * 0.11, y1 - (y0 - y1) * 0.12,
                           xx + hw * 0.11, y1, c1)
            if flag >= 1:
                for k in range(2):
                    wy = y1 + (y0 - y1) * (0.28 + 0.26 * k)
                    paint_rect(f2, x0 - hw * 0.12, wy, x0 + hw * 0.12, wy + (y0 - y1) * 0.14,
                               (26, 36, 62))
                    paint_rect(f2, x0 - hw * 0.18, wy - 2, x0 + hw * 0.18, wy, c2)
            roof_base = y1
            apex = (x0, y1 - FOCAL * roofh / f2)
            for s in range(4):
                t0 = -1.0 + s * 0.5
                t1 = t0 + 0.5
                shadev = 0.78 + 0.26 * math.cos((t0 + t1) * 0.5 * math.pi)
                cc = np.clip(np.array(cr) * shadev, 0, 255)
                paint([(f2, x0 + hw * 1.12 * t0, roof_base),
                       (f2, x0 + hw * 1.12 * t1, roof_base),
                       (f2, apex[0], apex[1])], cc, f2)
            paint_rect(f2, x0 - hw * 1.15, roof_base - 1,
                       x0 + hw * 1.15, roof_base + 1.5, c2)
        elif kind == 'flagpole':
            _, ox, oz, hgt, c1, c2, cr = o
            p0 = project_terrain(ox, oz, 0.0)
            p1 = project_terrain(ox, oz, hgt)
            if not p0 or not p1:
                continue
            f2, x0, y0 = p0; _, _, y1 = p1
            half = max(1.0, FOCAL * 0.10 / f2)
            paint_rect(f2, x0 - half, y1, x0 + half, y0, c1)
            fw = FOCAL * 3.6 / f2
            fh = FOCAL * 1.4 / f2
            paint([(f2, x0 + half, y1), (f2, x0 + half + fw, y1 + fh * .3),
                   (f2, x0 + half + fw * .9, y1 + fh * .8),
                   (f2, x0 + half, y1 + fh)], cr, f2)
            paint([(f2, x0 + half, y1 + fh * .45),
                   (f2, x0 + half + fw * .75, y1 + fh * .55),
                   (f2, x0 + half + fw * .6, y1 + fh * .68),
                   (f2, x0 + half, y1 + fh * .68)], (246, 246, 246), f2)
        elif kind == 'tree':
            _, ox, oz, hgt, variant = o
            p0 = project_terrain(ox, oz, 0.0)
            p1 = project_terrain(ox, oz, hgt)
            if not p0 or not p1:
                continue
            f2, x0, y0 = p0; _, _, y1 = p1
            half = FOCAL * 2.3 / f2
            th = max(2.0, (y0 - y1) * 0.20)
            paint([(f2, x0 - half * .14, y0), (f2, x0 + half * .14, y0),
                   (f2, x0 + half * .10, y1 + (y0 - y1) * .55),
                   (f2, x0 - half * .10, y1 + (y0 - y1) * .55)], (108, 68, 36), f2)
            paint([(f2, x0, y0), (f2, x0 + half * .14, y0),
                   (f2, x0 + half * .10, y1 + (y0 - y1) * .55),
                   (f2, x0, y1 + (y0 - y1) * .55)], (70, 42, 22), f2)
            cyc = y1 + (y0 - y1) * .27
            paint(screen_poly(f2, x0, cyc + (y0 - y1) * .10, half, (y0 - y1) * .25), (18, 74, 28), f2)
            paint(screen_poly(f2, x0 - half * .35, cyc - (y0 - y1) * .02,
                              half * .70, (y0 - y1) * .22), (34, 126, 40), f2)
            paint(screen_poly(f2, x0 + half * .35, cyc - (y0 - y1) * .01,
                              half * .70, (y0 - y1) * .21), (44, 146, 44), f2)
            paint(screen_poly(f2, x0 - half * .18, cyc - (y0 - y1) * .12,
                              half * .55, (y0 - y1) * .15), (84, 190, 64), f2)
            paint(screen_poly(f2, x0 + half * .22, cyc - (y0 - y1) * .08,
                              half * .42, (y0 - y1) * .11), (64, 172, 54), f2)
        elif kind == 'bush':
            _, ox, oz, size = o
            p = project_terrain(ox, oz, size * 0.55)
            if not p:
                continue
            f2, x0, y0 = p
            hw = FOCAL * size / f2
            paint(screen_poly(f2, x0, y0 + hw * .15, hw, hw * .62), (18, 74, 28), f2)
            paint(screen_poly(f2, x0 - hw * .35, y0, hw * .75, hw * .5), (34, 126, 40), f2)
            paint(screen_poly(f2, x0 + hw * .38, y0 + hw * .03, hw * .68, hw * .46), (44, 146, 44), f2)
            paint(screen_poly(f2, x0 - hw * .12, y0 - hw * .15, hw * .42, hw * .28), (112, 202, 80), f2)
        elif kind == 'rock':
            _, ox, oz, hgt, c1, c2 = o
            p0 = project_terrain(ox, oz, 0.0)
            p1 = project_terrain(ox, oz, hgt)
            if not p0 or not p1:
                continue
            f2, x0, y0 = p0; _, _, y1 = p1
            hw = FOCAL * 1.35 / f2
            paint([(f2, x0 - hw, y0), (f2, x0 - hw * .78, y1),
                   (f2, x0 + hw * .68, y1 + (y0 - y1) * .10),
                   (f2, x0 + hw, y0)], c1, f2)
            paint([(f2, x0 - hw * .78, y1),
                   (f2, x0 + hw * .68, y1 + (y0 - y1) * .10),
                   (f2, x0 + hw * .1, y0)], c2, f2)
            paint([(f2, x0 - hw * .2, y1 + (y0 - y1) * .25),
                   (f2, x0 + hw * .35, y1 + (y0 - y1) * .2),
                   (f2, x0 + hw * .68, y1 + (y0 - y1) * .1)], (210, 214, 224), f2)
        elif kind == 'sign':
            _, ox, oz, hgt, c1, c2 = o
            p0 = project_terrain(ox, oz, 0.0)
            p1 = project_terrain(ox, oz, hgt)
            if not p0 or not p1:
                continue
            f2, x0, y0 = p0; _, _, y1 = p1
            if f2 < 6.0:
                continue
            half = max(1.0, FOCAL * 0.13 / f2)
            paint_rect(f2, x0 - half, y0, x0 + half, y1, c2)
            bw = FOCAL * 1.15 / f2; bh = FOCAL * 0.72 / f2
            paint_rect(f2, x0 - bw, y1 - bh, x0 + bw, y1, c1)
            paint_rect(f2, x0 - bw * .78, y1 - bh * .68, x0 + bw * .58, y1 - bh * .46, c2)
            paint_rect(f2, x0 - bw * .78, y1 - bh * .34, x0 + bw * .28, y1 - bh * .16, c2)
        elif kind == 'cannon':
            _, ox, oz, ybase, c1, c2 = o
            p0 = project_terrain(ox, oz, ybase)
            p1 = project_terrain(ox, oz, ybase + 5.6)
            if not p0 or not p1:
                continue
            f2, x0, y0 = p0; _, _, y1 = p1
            hw = FOCAL * 1.2 / f2
            paint_rect(f2, x0 - hw * 1.15, y0, x0 + hw * 1.15, y0 - hw * .45, c2)
            paint_rect(f2, x0 - hw * .85, y0 - hw * .45, x0 + hw * .85, y0 - hw * 1.4, c1)
            paint_rect(f2, x0 - hw * .4, y0 - hw * 1.4, x0 + hw * .72, y0 - hw * 2.5, c1)
            paint_rect(f2, x0 + hw * .55, y0 - hw * 2.5, x0 + hw * .94, y0 - hw * 2.78, (20, 22, 28))
            paint(screen_poly(f2, x0 - hw * .95, y0 - hw * .22, hw * .55, hw * .55),
                  (86, 54, 30), f2)
            paint(screen_poly(f2, x0 - hw * .95, y0 - hw * .22, hw * .27, hw * .27),
                  (170, 120, 64), f2)
            paint(screen_poly(f2, x0 + hw * .85, y0 - hw * .22, hw * .55, hw * .55),
                  (86, 54, 30), f2)
            paint(screen_poly(f2, x0 + hw * .85, y0 - hw * .22, hw * .27, hw * .27),
                  (170, 120, 64), f2)
        elif kind == 'buddy':
            _, ox, oz, hgt, c1, c2 = o
            p0 = project_terrain(ox, oz, 0.0)
            p1 = project_terrain(ox, oz, hgt)
            if not p0 or not p1:
                continue
            f2, x0, y0 = p0; _, _, y1 = p1
            rr = FOCAL * 1.15 / f2
            cyb = (y0 + y1) / 2.0
            paint(screen_poly(f2, x0, cyb, rr, rr), c1, f2)
            paint(screen_poly(f2, x0 - rr * .28, cyb - rr * .25, rr * .42, rr * .30),
                  (246, 170, 194), f2)
            paint_rect(f2, x0 - rr * .55, y0, x0 - rr * .2, y0 + (y1 - y0) * .28, c2)
            paint_rect(f2, x0 + rr * .2, y0, x0 + rr * .55, y0 + (y1 - y0) * .28, c2)
            for ex in (-0.34, 0.34):
                ecx = x0 + rr * ex
                paint(screen_poly(f2, ecx, cyb + rr * .05, rr * .2, rr * .24), (246, 246, 246), f2)
                paint(screen_poly(f2, ecx, cyb + rr * .08, rr * .10, rr * .14), (0, 0, 0), f2)
            paint_rect(f2, x0 - rr * .18, cyb + rr * .42, x0 + rr * .18, cyb + rr * .55, c2)
            paint_rect(f2, x0 + rr * .55, cyb - rr * .15, x0 + rr * .95, cyb - rr * .02, (246, 224, 64))
        elif kind == 'island':
            _, ox, oz, oy, span, _ = o
            c = project(ox, oy, oz)
            if not c:
                continue
            f2, x0, y0 = c
            ww = FOCAL * span / f2
            hh = FOCAL * 2.6 / f2
            for k in range(6):
                ex = x0 - ww * .62 + k * ww * .248
                paint(screen_poly(f2, ex, y0 + hh * .32, ww * .24, hh * .22), (232, 236, 248), f2)
            paint([(f2, x0 - ww * .70, y0 + hh * .38), (f2, x0 + ww * .70, y0 + hh * .38),
                   (f2, x0 + ww * .48, y0 - hh * .20), (f2, x0 - ww * .48, y0 - hh * .20)],
                  (54, 168, 52), f2)
            paint([(f2, x0 - ww * .46, y0 - hh * .20), (f2, x0 + ww * .46, y0 - hh * .20),
                   (f2, x0 + ww * .30, y0 - hh * .42), (f2, x0 - ww * .30, y0 - hh * .42)],
                  (86, 190, 64), f2)
            paint([(f2, x0 - ww * .14, y0 - hh * .42), (f2, x0 + ww * .30, y0 - hh * .42),
                   (f2, x0 + ww * .30, y0 - hh * 1.12), (f2, x0 - ww * .14, y0 - hh * 1.12)],
                  (190, 190, 200), f2)
            paint([(f2, x0 - ww * .20, y0 - hh * 1.12), (f2, x0 + ww * .36, y0 - hh * 1.12),
                   (f2, x0 + ww * .08, y0 - hh * 1.55)], (190, 54, 46), f2)
            for k in range(3):
                wxp = x0 + ww * (.42 + k * .09)
                paint([(f2, wxp, y0 - hh * .10), (f2, wxp + ww * .05, y0 - hh * .10),
                       (f2, wxp + ww * .05, y0 + hh * (1.55 + k * .18)),
                       (f2, wxp, y0 + hh * (1.55 + k * .18))],
                      (188, 228, 252) if k != 1 else (140, 206, 246), f2)
            paint_rect(f2, x0 - ww * .22, y0 - hh * 1.55, x0 - ww * .20, y0 - hh * 2.0,
                       (246, 246, 246))
            paint([(f2, x0 - ww * .20, y0 - hh * 2.0), (f2, x0 + ww * .10, y0 - hh * 1.88),
                   (f2, x0 - ww * .20, y0 - hh * 1.72)], (218, 52, 44), f2)
    flat = np.clip(img, 0, 255).astype(np.int32)
    pd = ((flat[:, :, None, :] - PALETTE[None, None, :, :].astype(np.int32)) ** 2).sum(3)
    return PALETTE[pd.argmin(2)].astype(np.uint8)


# ---- Reference sprite sheet ---------------------------------------------
REF_SHEET = Path(__file__).resolve().parent / "assets" / "mario64_sprites_mfgg.png"
REF_BG_TOLERANCE = 55.0
MARIO_REF_BOXES = (
    (388, 339, 434, 416),
    (435, 339, 483, 413),
    (484, 339, 524, 405),
    (588, 339, 680, 416),
)
MARIO_ICON_BOX = (584, 156, 730, 302)
MARIO_SPRITE_W = 44
MARIO_SPRITE_H = 64
_REF_CACHE = None


def _load_ref_sheet():
    global _REF_CACHE
    if _REF_CACHE is None:
        if not REF_SHEET.exists():
            raise SystemExit("missing reference sprite sheet: %s" % REF_SHEET)
        im = Image.open(REF_SHEET).convert("RGB")
        arr = np.asarray(im).astype(np.float64)
        _REF_CACHE = (im, arr, arr[0, 0].copy())
    return _REF_CACHE


def _ref_crop(box):
    im, arr, bg = _load_ref_sheet()
    x0, y0, x1, y1 = box
    crop = np.asarray(im.crop(box)).astype(np.uint8)
    dist = np.sqrt(((arr[y0:y1, x0:x1, :] - bg) ** 2).sum(2))
    is_bg = dist < REF_BG_TOLERANCE
    h, w = is_bg.shape
    seen = np.zeros((h, w), bool)
    stack = []
    for x in range(w):
        if is_bg[0, x]:
            seen[0, x] = True
            stack.append((0, x))
        if is_bg[h - 1, x] and not seen[h - 1, x]:
            seen[h - 1, x] = True
            stack.append((h - 1, x))
    for y in range(h):
        if is_bg[y, 0] and not seen[y, 0]:
            seen[y, 0] = True
            stack.append((y, 0))
        if is_bg[y, w - 1] and not seen[y, w - 1]:
            seen[y, w - 1] = True
            stack.append((y, w - 1))
    while stack:
        y, x = stack.pop()
        for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            ny, nx = y + dy, x + dx
            if 0 <= ny < h and 0 <= nx < w and is_bg[ny, nx] and not seen[ny, nx]:
                seen[ny, nx] = True
                stack.append((ny, nx))
    rgba = np.dstack((crop, np.where(seen, 0, 255).astype(np.uint8)))
    ys, xs = np.nonzero(rgba[:, :, 3])
    return Image.fromarray(rgba).crop(
        (int(xs.min()), int(ys.min()), int(xs.max()) + 1, int(ys.max()) + 1))


# ---- Sprite art ---------------------------------------------------------
# Palette indices used by the sprites: 0 outline, 1 dark green, 2 green,
# 3 bright green, 4 light green, 5 dark brown, 6 brown, 7 yellow, 8 orange,
# 9 red, 10 blue, 11 light blue, 12 white, 13 light gray, 14 dark gray, 15 skin.
P = {
    'k': (0, 0, 0, 255), 'g1': (16, 66, 28, 255), 'g2': (34, 126, 40, 255),
    'g3': (64, 180, 56, 255), 'g4': (132, 216, 94, 255), 'b1': (74, 44, 22, 255),
    'b2': (142, 94, 50, 255), 'y': (255, 224, 64, 255), 'o': (255, 150, 38, 255),
    'r': (222, 50, 44, 255), 'bl': (48, 108, 204, 255), 'lb': (104, 180, 242, 255),
    'w': (246, 246, 246, 255), 'gr': (170, 176, 188, 255), 'dg': (88, 92, 108, 255),
    'sk': (246, 206, 166, 255), 'skd': (214, 154, 112, 255),
    'rd': (150, 34, 34, 255), 'bd': (30, 66, 134, 255),
}


def sprite_canvas(w, h, scale=4):
    im = Image.new("RGBA", (w * scale, h * scale), (0, 0, 0, 0))
    return im, ImageDraw.Draw(im), scale


def sp_poly(d, s, pts, col, outline='k', width=1):
    d.polygon([(x * s, y * s) for x, y in pts], fill=col)
    if outline:
        loop = [(x * s, y * s) for x, y in pts] + [(pts[0][0] * s, pts[0][1] * s)]
        d.line(loop, fill=P[outline], width=max(1, s * width // 2))


def sp_ellipse(d, s, box, col, outline='k', width=1):
    d.ellipse([v * s for v in box], fill=col, outline=P[outline] if outline else None,
              width=max(1, s * width // 2))


def sp_rect(d, s, box, col, outline=None):
    d.rectangle([v * s for v in box], fill=col, outline=P[outline] if outline else None)


def finish(im, w, h):
    return im.resize((w, h), Image.BOX)


def mario_sprite(pose=0):
    src = _ref_crop(MARIO_REF_BOXES[pose % len(MARIO_REF_BOXES)])
    scale = min(MARIO_SPRITE_W / src.width, MARIO_SPRITE_H / src.height)
    w = max(1, int(round(src.width * scale)))
    h = max(1, int(round(src.height * scale)))
    small = src.resize((w, h), Image.LANCZOS)
    canvas = Image.new("RGBA", (MARIO_SPRITE_W, MARIO_SPRITE_H), (0, 0, 0, 0))
    canvas.alpha_composite(small, ((MARIO_SPRITE_W - w) // 2, MARIO_SPRITE_H - h))
    return canvas


def write_mario_icon(path: Path):
    face = _ref_crop(MARIO_ICON_BOX)
    face.resize((32, 32), Image.LANCZOS).save(path)


def coin_sprite(size, frame):
    w = h = size
    im, d, s = sprite_canvas(w, h, 8)
    scale = size / 16.0
    cx = w / 2.0
    widths = [7.5, 5.0, 1.8, 5.0]
    hw = widths[frame % 4] * scale
    hh = 7.5 * scale
    sp_ellipse(d, s, [cx - hw, h / 2 - hh, cx + hw, h / 2 + hh], P['o'])
    if hw > 3 * scale:
        sp_ellipse(d, s, [cx - hw * .82, h / 2 - hh * .84, cx + hw * .82, h / 2 + hh * .84],
                   P['y'])
        sp_ellipse(d, s, [cx - hw * .58, h / 2 - hh * .62, cx + hw * .58, h / 2 + hh * .62],
                   P['r'])
        if hw > 5 * scale:
            sp_ellipse(d, s, [cx - hw * .22, h / 2 - hh * .42, cx + hw * .22, h / 2 + hh * .02],
                       P['y'])
            sp_ellipse(d, s, [cx - hw * .12, h / 2 + hh * .18, cx + hw * .12, h / 2 + hh * .5],
                       P['o'])
        sp_ellipse(d, s, [cx - hw * .66, h / 2 - hh * .70, cx - hw * .32, h / 2 - hh * .38],
                   P['w'])
    else:
        sp_rect(d, s, [cx - hw, h / 2 - hh, cx + hw, h / 2 + hh], P['y'])
        sp_rect(d, s, [cx - hw * .4, h / 2 - hh * .7, cx + hw * .1, h / 2 + hh * .7], P['w'])
    return finish(im, w, h)


def chomp_sprite(size, mouth):
    w = h = size
    im, d, s = sprite_canvas(w, h, 8)
    r = w * 0.42
    cx = w * 0.5
    cy = h * 0.48
    sp_ellipse(d, s, [cx - r, cy - r, cx + r, cy + r], P['k'])
    sp_ellipse(d, s, [cx - r * .80, cy - r * .80, cx + r * .80, cy + r * .80], P['dg'])
    sp_ellipse(d, s, [cx - r * .64, cy - r * .66, cx + r * .64, cy + r * .66], P['k'])
    sp_ellipse(d, s, [cx - r * .46, cy - r * .42, cx - r * .18, cy - r * .13], P['w'])
    sp_ellipse(d, s, [cx + r * .18, cy - r * .42, cx + r * .46, cy - r * .13], P['w'])
    sp_ellipse(d, s, [cx - r * .36, cy - r * .32, cx - r * .25, cy - r * .20], P['bl'])
    sp_ellipse(d, s, [cx + r * .25, cy - r * .32, cx + r * .36, cy - r * .20], P['bl'])
    my = cy + r * (0.10 if mouth == 0 else 0.42)
    sp_ellipse(d, s, [cx - r * .55, my, cx + r * .55, my + r * .44], (24, 24, 30, 255))
    for k in range(5):
        tx = cx - r * .45 + k * r * .22
        sp_poly(d, s, [(tx, my + r * .05), (tx + r * .09, my + r * .24),
                       (tx + r * .18, my + r * .05)], P['w'])
        sp_poly(d, s, [(tx, my + r * .40), (tx + r * .09, my + r * .22),
                       (tx + r * .18, my + r * .40)], P['w'])
    sp_ellipse(d, s, [cx - r * .95, cy + r * .35, cx - r * .62, cy + r * .68], P['r'])
    sp_ellipse(d, s, [cx + r * .62, cy + r * .35, cx + r * .95, cy + r * .68], P['r'])
    return finish(im, w, h)


def king_sprite(size):
    w = h = size
    im, d, s = sprite_canvas(w, h, 8)
    r = w * 0.42
    cx = w * 0.5
    cy = h * 0.55
    sp_ellipse(d, s, [cx - r, cy - r * .7, cx + r, cy + r * .9], P['k'])
    sp_ellipse(d, s, [cx - r * .82, cy - r * .55, cx + r * .82, cy + r * .72], P['dg'])
    sp_poly(d, s, [(cx - r * .66, cy - r * .60), (cx - r * .52, cy - r * 1.28),
                   (cx - r * .20, cy - r * .86), (cx, cy - r * 1.48),
                   (cx + r * .20, cy - r * .86), (cx + r * .52, cy - r * 1.28),
                   (cx + r * .66, cy - r * .60)], P['y'])
    sp_rect(d, s, [cx - r * .68, cy - r * .72, cx + r * .68, cy - r * .50], P['y'])
    sp_poly(d, s, [(cx - r * .38, cy - r * .98), (cx - r * .30, cy - r * .70),
                   (cx + r * .30, cy - r * .70), (cx + r * .38, cy - r * .98),
                   (cx, cy - r * .78)], P['r'])
    sp_ellipse(d, s, [cx - r * .48, cy - r * .40, cx - r * .20, cy - r * .10], P['w'])
    sp_ellipse(d, s, [cx + r * .20, cy - r * .40, cx + r * .48, cy - r * .10], P['w'])
    sp_ellipse(d, s, [cx - r * .38, cy - r * .32, cx - r * .29, cy - r * .18], P['k'])
    sp_ellipse(d, s, [cx + r * .29, cy - r * .32, cx + r * .38, cy - r * .18], P['k'])
    sp_ellipse(d, s, [cx - r * .44, cy + r * .02, cx - r * .14, cy + r * .28], P['w'])
    sp_ellipse(d, s, [cx + r * .14, cy + r * .02, cx + r * .44, cy + r * .28], P['w'])
    sp_rect(d, s, [cx - r * .12, cy + r * .05, cx + r * .12, cy + r * .24], P['w'])
    sp_ellipse(d, s, [cx - r * .10, cy + r * .10, cx + r * .10, cy + r * .24],
               (24, 24, 30, 255))
    sp_ellipse(d, s, [cx - r * .72, cy + r * .58, cx - r * .34, cy + r * .98], P['gr'])
    sp_ellipse(d, s, [cx + r * .34, cy + r * .58, cx + r * .72, cy + r * .98], P['gr'])
    sp_rect(d, s, [cx - r * .20, cy + r * .55, cx + r * .20, cy + r * .75], P['r'])
    return finish(im, w, h)


def star_sprite(size):
    w = h = size
    im, d, s = sprite_canvas(w, h, 8)
    cx = w / 2.0
    cy = h / 2.0
    pts = []
    for i in range(10):
        rr = (w * 0.45) if i % 2 == 0 else (w * 0.20)
        a = -math.pi / 2 + i * math.pi / 5
        pts.append((cx + rr * math.cos(a), cy + rr * math.sin(a)))
    sp_poly(d, s, pts, P['y'], outline='o', width=2)
    inner = []
    for i in range(10):
        rr = (w * 0.34) if i % 2 == 0 else (w * 0.14)
        a = -math.pi / 2 + i * math.pi / 5
        inner.append((cx + rr * math.cos(a), cy + rr * math.sin(a)))
    sp_poly(d, s, inner, P['y'], outline=None)
    sp_ellipse(d, s, [cx - w * .22, cy - w * .10, cx - w * .10, cy + w * .04], P['k'])
    sp_ellipse(d, s, [cx + w * .10, cy - w * .10, cx + w * .22, cy + w * .04], P['k'])
    sp_ellipse(d, s, [cx - w * .19, cy - w * .08, cx - w * .15, cy - w * .03], P['w'])
    sp_ellipse(d, s, [cx + w * .13, cy - w * .08, cx + w * .17, cy - w * .03], P['w'])
    sp_ellipse(d, s, [cx - w * .13, cy + w * .10, cx + w * .13, cy + w * .22], P['o'])
    sp_ellipse(d, s, [cx - w * .09, cy + w * .12, cx + w * .09, cy + w * .19], P['k'])
    return finish(im, w, h)


def build_sprites(pal):
    imgs = []
    for pose in range(4):
        imgs.append(mario_sprite(pose))
    for frame in range(4):
        for size in (10, 16):
            imgs.append(coin_sprite(size, frame))
    for size in (18, 26, 38):
        for mouth in range(2):
            imgs.append(chomp_sprite(size, mouth))
    for size in (24, 34, 48):
        imgs.append(king_sprite(size))
    for size in (20, 28, 40):
        imgs.append(star_sprite(size))
    return [sprite_from_image(im, pal) for im in imgs]


def cell_index(gx, gz):
    return gx + gz * NGRID


def cell_xy(gx, gz):
    return ((gx - (NGRID - 1) / 2.0) * CELL,
            (gz - (NGRID - 1) / 2.0) * CELL)


def world_cell(x, z):
    gx = int(round(x / CELL + (NGRID - 1) / 2.0))
    gz = int(round(z / CELL + (NGRID - 1) / 2.0))
    return max(0, min(NGRID - 1, gx)), max(0, min(NGRID - 1, gz))


def build_visibility():
    out = []
    ts = np.linspace(0.06, 0.94, 18)
    for cam in range(NGRID * NGRID):
        cgx, cgz = cam % NGRID, cam // NGRID
        cx, cz = cell_xy(cgx, cgz)
        eye = float(terrain_h(np.array([cx]), np.array([cz]))[0]) + EYE
        for block in range(16):
            value = 0
            for bit in range(8):
                target = block * 8 + bit
                if target >= NGRID * NGRID:
                    continue
                if target == cam:
                    value |= 1 << bit
                    continue
                tgx, tgz = target % NGRID, target // NGRID
                tx, tz = cell_xy(tgx, tgz)
                ty = float(terrain_h(np.array([tx]), np.array([tz]))[0]) + 1.5
                xs = cx + (tx - cx) * ts
                zs = cz + (tz - cz) * ts
                line = eye + (ty - eye) * ts
                if np.all(terrain_h(xs, zs) <= line + 0.12):
                    value |= 1 << bit
            out.append(value)
    return out


def write_bobmap(path: Path):
    heights = []
    blocked = [0] * (NGRID * NGRID)
    for gz in range(NGRID):
        for gx in range(NGRID):
            x, z = cell_xy(gx, gz)
            heights.append(int(round(float(terrain_h(np.array([x]),
                                                     np.array([z]))[0]) * 10)))
    start = cell_index(5, 10)
    kgx, kgz = world_cell(SUMMIT[0], SUMMIT[1])
    king = cell_index(kgx, kgz)
    cgx, cgz = world_cell(PEN[0], PEN[1])
    chomp = cell_index(cgx, cgz)
    work1 = cell_index(cgx, cgz - 1)
    work2 = cell_index(cgx - 1, cgz)
    sgx, sgz = world_cell(0.0, 8.0)
    coin_star = cell_index(sgx, sgz)
    coins = [cell_index(gx, gz) for gx, gz in (
        (5, 8), (7, 5), (3, 4), (5, 3),
        (9, 6), (6, 7), (2, 5), (9, 8),
    )]
    for gz in range(NGRID):
        for gx in range(NGRID):
            x, z = cell_xy(gx, gz)
            blocked_cell = False
            if in_moat(np.array([x]), np.array([z]))[0]:
                blocked_cell = True
            if math.hypot(x - POND[0], z - POND[1]) < 5.5:
                blocked_cell = True
            if blocked_cell:
                blocked[cell_index(gx, gz)] = 1
    blocked[chomp] = 1
    seen = [0] * (NGRID * NGRID)
    stack = [start]
    seen[start] = 1
    while stack:
        cur = stack.pop()
        cx, cz = cur % NGRID, cur // NGRID
        for dx, dz in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nx, nz = cx + dx, cz + dz
            if nx < 0 or nz < 0 or nx >= NGRID or nz >= NGRID:
                continue
            ni = cell_index(nx, nz)
            if seen[ni] or blocked[ni]:
                continue
            seen[ni] = 1
            stack.append(ni)
    required = coins + [king, work1, work2, coin_star]
    for cell in required:
        if not seen[cell]:
            raise SystemExit("bobmap: unreachable required cell %d" % cell)
    vis = build_visibility()
    vis_lines = []
    for off in range(0, len(vis), 16):
        vis_lines.append(", ".join(str(v) for v in vis[off:off + 16]))
    lines = ["/* Generated by tools/bx3d_render_bob.py. */",
             "#define BOB_N %d" % NGRID,
             "#define BOB_CELLS %d" % (NGRID * NGRID),
             "#define BOB_VIEWS %d" % VIEWS,
             "#define BOB_CELL %d" % int(CELL * 10),
             "#define BOB_START_CELL %d" % start,
             "#define BOB_START_HEADING 0",
             "#define BOB_KING_CELL %d" % king,
             "#define BOB_CHOMP_CELL %d" % chomp,
             "#define BOB_CHOMP_WORK1 %d" % work1,
             "#define BOB_CHOMP_WORK2 %d" % work2,
             "#define BOB_COIN_STAR_CELL %d" % coin_star,
             "#define BOB_COINS 8",
             "int bob_height[%d] = {%s};" % (NGRID * NGRID,
                                              ", ".join(map(str, heights))),
             "int bob_blocked[%d] = {%s};" % (NGRID * NGRID,
                                              ", ".join(map(str, blocked))),
             "int bob_coins[8] = {%s};" % ", ".join(map(str, coins)),
             "#define BOB_VIS_STRIDE 16",
             "unsigned char bob_vis[%d] = {" % (NGRID * NGRID * 16),
             ",\n".join(vis_lines) + "};"]
    path.write_text("\n".join(lines) + "\n")


def _job(job):
    return render_view(job)


def main():
    out = Path(sys.argv[1] if len(sys.argv) > 1 else "progs/bx3d_bob.bx3d")
    limit = int(sys.argv[2]) if len(sys.argv) > 2 else VIEWS
    jobs = [(gx, gz, h) for gz in range(NGRID) for gx in range(NGRID) for h in range(4)]
    if limit < len(jobs):
        jobs = jobs[:limit]
    with ProcessPoolExecutor() as pool:
        views = np.stack(list(pool.map(_job, jobs, chunksize=2)))
    pal = np.zeros((16, 3), np.uint8); pal[:] = PALETTE
    libs, codes, attrs = encode_views(views, pal, CFG)
    sprites = build_sprites(pal)
    write_pack(out, pal, libs, codes, attrs, CFG, sprites)
    if limit >= VIEWS:
        write_bobmap(Path("progs/src/bobmap.h"))
        write_mario_icon(Path("progs/icons/mario.png"))
    print(f"bob: {len(views)} views, {libs.shape[0]} libs, "
          f"{len(sprites)} sprites -> {out} ({out.stat().st_size} bytes)")


if __name__ == "__main__":
    main()
