#!/usr/bin/env python3
"""test_bx3d.py -- host tests for the BX3D codec and tile-map generator.

Covers: round-trip encode/decode error bounds, palette safety, preset and
random grid validation, fail-closed validator edges, metadata trailers on
shipped packs and a small rendered level pack.
"""
from __future__ import annotations

import struct
import sys
import tempfile
import unittest
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import bx3d_pack as pack
import bx3d_tilegen as tg


class CodecTests(unittest.TestCase):
    def test_selftest(self):
        self.assertEqual(pack._Selftest().run(), 0)

    def test_flat_colour_palette_is_finite(self):
        cfg = pack.BX3DPackConfig(views_per_lib=1)
        img = np.zeros((200, 320, 3), np.uint8)
        img[:100, :160] = (255, 0, 0)
        img[100:, 160:] = (0, 255, 0)
        pal = pack.fit_palette([img], cfg)
        c, b = pack.dither_cells(img, pal, cfg)
        self.assertGreater(int(b.sum()), 0)
        self.assertFalse(np.isnan(c.astype(float)).any())

    def test_v2_4x4_cell_roundtrip(self):
        cfg = pack.BX3DPackConfig(cell=4, views_per_lib=1)
        img = np.zeros((200, 320, 3), np.uint8)
        img[:100, :160] = (255, 0, 0)
        img[100:, :160] = (0, 255, 0)
        img[:, 160:] = (0, 0, 255)
        pal = pack.fit_palette([img], cfg)
        libs, codes, attrs = pack.encode_views(np.stack([img]), pal, cfg)
        self.assertEqual(codes.shape, (1, 50, 80))
        dec = pack.decode_view(0, libs, codes, attrs, pal, cfg)
        self.assertEqual(dec.shape, img.shape)
        err = float(np.abs(dec.astype(float) - img.astype(float)).mean())
        self.assertLess(err, 90.0)

    def test_gradient_roundtrip(self):
        cfg = pack.BX3DPackConfig(views_per_lib=2)
        yy, xx = np.mgrid[0:200, 0:320]
        img = np.zeros((200, 320, 3), np.uint8)
        img[..., 0] = (xx * 7) % 256
        img[..., 1] = (yy * 9) % 256
        img[..., 2] = 90
        views = np.stack([img, 255 - img])
        pal = pack.fit_palette(views, cfg)
        libs, codes, attrs = pack.encode_views(views, pal, cfg)
        dec = pack.decode_view(0, libs, codes, attrs, pal, cfg)
        err = float(np.abs(dec.astype(float) - img.astype(float)).mean())
        self.assertLess(err, 70.0)


class TileGenTests(unittest.TestCase):
    def test_all_presets_validate(self):
        for name, rows in tg.PRESETS.items():
            self.assertEqual(tg.validate_grid(rows), [], name)

    def test_validator_rejects_bad_maps(self):
        self.assertTrue(tg.validate_grid(["####", "#P.#", "####"]))
        self.assertTrue(tg.validate_grid(["#####", "#P.E#", "#####", "#x#"]))
        self.assertTrue(tg.validate_grid(["#####", "#P#E#", "#####"]))
        self.assertTrue(tg.validate_grid(["######", "#P..E#", "######"]) == [])

    def test_random_levels_validate_deterministically(self):
        for seed in (1, 7, 42):
            g = tg.random_grid(seed)
            self.assertEqual(tg.validate_grid(g.rows), [])
            self.assertEqual(g.rows, tg.random_grid(seed).rows)

    def test_render_and_pack_metadata(self):
        rows = ["#####", "#P.E#", "#####"]
        g = tg.Grid(rows)
        img = tg.render_cell_view(g, 1, 1, 1)
        self.assertEqual(img.shape, (200, 320, 3))
        self.assertEqual(tg.render_cell_view(g, 1, 1, 1).tolist(),
                         img.tolist())
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp) / "lvl.bx3d"
            tg.build_pack(g, str(out))
            info = tg.parse_pack(str(out))
            self.assertEqual((info["w"], info["h"], info["coins"]), (5, 3, 0))
            self.assertEqual(info["start"], 6)
            self.assertEqual(info["cells"][1], 1)
            self.assertEqual(info["cells"][6], 16)
            self.assertEqual(info["cells"][8], 32)

    def test_shipped_level_pack_metadata(self):
        root = Path(__file__).resolve().parent.parent
        path = root / "progs" / "bx3d_level.bx3d"
        if not path.exists():
            self.skipTest("sample level pack not built")
        info = tg.parse_pack(str(path))
        self.assertEqual((info["w"], info["h"]), (7, 7))
        self.assertEqual(info["coins"], 2)
        self.assertEqual(info["start"], 8)
        self.assertEqual(info["heading"], 0)

    def test_bobmap_visibility_table(self):
        root = Path(__file__).resolve().parent.parent
        path = root / "progs" / "src" / "bobmap.h"
        if not path.exists():
            self.skipTest("generated bobmap.h not built")
        text = path.read_text()
        self.assertIn("#define BOB_N 11", text)
        self.assertIn("#define BOB_VIS_STRIDE 16", text)
        self.assertIn("unsigned char bob_vis[1936]", text)

    def test_shipped_engine_packs_header(self):
        root = Path(__file__).resolve().parent.parent
        expected = {
            "bx3d_ride.bx3d": (196, 3, 1, 40, 25),
            "bx3d_trench.bx3d": (276, 15, 1, 40, 25),
            "bx3d_bob.bx3d": (484, 24, 2, 80, 50),
        }
        for name, (views, sprites, ver, cw, ch) in expected.items():
            path = root / "progs" / name
            if not path.exists():
                self.skipTest(name + " not built")
            data = path.read_bytes()
            self.assertEqual(data[:4], b"BX3D")
            self.assertEqual((data[4], data[5], data[6]), (ver, cw, ch), name)
            nv, nl, vpl, ng, ns = struct.unpack_from("<IIIII", data, 8)
            self.assertEqual((nv, ng, ns), (views, 512, sprites), name)


if __name__ == "__main__":
    unittest.main(verbosity=1)
