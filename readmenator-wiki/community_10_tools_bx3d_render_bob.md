# tools: bx3d_render_bob

*Community 10 | 6 files | cohesion 1.00*

## Definition

This community groups 6 file(s) rooted at `tools` with dominant language py (cohesion 1.00). Central symbols: `BX3DPackConfig`, `CodecTests`, `Grid`, `SpriteArt`, `TileGenConfig`, `TileGenTests`, `_Selftest`, `__init__`. Core file: `tools/bx3d_render_bob.py` (34 symbols). Documented purpose: reusable BX3D scene-pack codec for MiniOS.  Offline half of the MiniOS BX3D engine: renders or accepts 320x200 RGB views, reduces them to a 16-colour palette an.

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tools/bx3d_pack.py` | py | utility | 21 | yes |
| `tools/bx3d_render_bob.py` | py | presentation | 34 | yes |
| `tools/bx3d_render_ride.py` | py | presentation | 15 | yes |
| `tools/bx3d_render_trench.py` | py | presentation | 16 | yes |
| `tools/bx3d_tilegen.py` | py | utility | 19 | yes |
| `tools/test_bx3d.py` | py | testing | 13 | yes |

## Key Symbols

- `BX3DPackConfig` (class, `tools/bx3d_pack.py:30`) `class BX3DPackConfig`
- `cells_w` (method, `tools/bx3d_pack.py:47`) `def cells_w(self)`
- `cells_h` (method, `tools/bx3d_pack.py:51`) `def cells_h(self)`
- `_bayer_threshold` (function, `tools/bx3d_pack.py:61`) `def _bayer_threshold(cfg)`
- `_linear` (function, `tools/bx3d_pack.py:68`) `def _linear(c)`
- `fit_palette` (function, `tools/bx3d_pack.py:72`) `def fit_palette(views, cfg)` - 16x3 uint8 palette: entry 0 black, entries 1..15 k-means over pixels.
- `cells_of` (function, `tools/bx3d_pack.py:101`) `def cells_of(img, cfg)`
- `dither_cells` (function, `tools/bx3d_pack.py:107`) `def dither_cells(img, pal, cfg)` - Pick one ink colour and a clean two-tone 8x8 bitmap per cell.
- `_look_matrix` (function, `tools/bx3d_pack.py:128`) `def _look_matrix(cfg)`
- `_assign` (function, `tools/bx3d_pack.py:138`) `def _assign(f, book_f)`
- `build_library` (function, `tools/bx3d_pack.py:154`) `def build_library(patterns, weights, cfg, seed_off)` - 512 glyphs (bool [512,64]) from weighted patterns; glyph 0 is blank.
- `encode_views` (function, `tools/bx3d_pack.py:206`) `def encode_views(views, pal, cfg)` - views uint8 [N,H,W,3] -> (libs bool [L,512,64], codes, attrs).
- `pack_glyphs` (function, `tools/bx3d_pack.py:250`) `def pack_glyphs(book, cfg)`
- `sprite_from_image` (function, `tools/bx3d_pack.py:255`) `def sprite_from_image(img, pal, alpha_cutoff)` - RGBA image -> palette indices; alpha < cutoff becomes 255 transparent.
- `sprite_from_indexed` (function, `tools/bx3d_pack.py:267`) `def sprite_from_indexed(width, height, pixels)`
- `write_pack` (function, `tools/bx3d_pack.py:273`) `def write_pack(path, pal, libs, codes, attrs, cfg, sprites)`
- `decode_view` (function, `tools/bx3d_pack.py:305`) `def decode_view(view_idx, libs, codes, attrs, pal, cfg)`
- `_Selftest` (class, `tools/bx3d_pack.py:323`) `class _Selftest` - Self-contained checks for the pack codec; no external files needed.
- `__init__` (method, `tools/bx3d_pack.py:325`) `def __init__(self, cfg)`
- `run` (method, `tools/bx3d_pack.py:328`) `def run(self)`
- `main` (function, `tools/bx3d_pack.py:355`) `def main()`
- `on_bridge` (function, `tools/bx3d_render_bob.py:83`) `def on_bridge(x, z)`
- `in_moat` (function, `tools/bx3d_render_bob.py:87`) `def in_moat(x, z)`
- `terrain_h` (function, `tools/bx3d_render_bob.py:92`) `def terrain_h(x, z)`
- `dist_path` (function, `tools/bx3d_render_bob.py:111`) `def dist_path(x, z)`
- `sky_colors` (function, `tools/bx3d_render_bob.py:122`) `def sky_colors(az, el)`
- `build_objects` (function, `tools/bx3d_render_bob.py:148`) `def build_objects()`
- `_ellipse_pts` (function, `tools/bx3d_render_bob.py:269`) `def _ellipse_pts(cx, cy, rx, ry, n)`
- `render_view` (function, `tools/bx3d_render_bob.py:274`) `def render_view(job)`
- `project` (function, `tools/bx3d_render_bob.py:379`) `def project(px, py, pz)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 6
- Cross-boundary resolved imports (EXTRACTED): 0

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- What would break if the most connected file in tools: bx3d_render_bob changed?
- Should tools: bx3d_render_bob be split, given cohesion 1.00?

## Sources

- `tools/bx3d_pack.py`
- `tools/bx3d_render_bob.py`
- `tools/bx3d_render_ride.py`
- `tools/bx3d_render_trench.py`
- `tools/bx3d_tilegen.py`
- `tools/test_bx3d.py`
