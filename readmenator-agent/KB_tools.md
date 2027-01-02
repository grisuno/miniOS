# Subsystem: tools (page 1 of 3)
Pages: [KB_tools.md](KB_tools.md), [KB_tools_p2.md](KB_tools_p2.md), [KB_tools_p3.md](KB_tools_p3.md)

## tools/abi_stamp.c
- Doc: Docstring: tools/abi_stamp.c -- Build-time ABI manifest generator.
- Layer: utility
- Language: c
- Symbols:
  - `main` (function, line 14) `int main(void)`
- Depends on: `arch/common/libc/stdio.h`, `progs/minios_abi.h`

## tools/arm64_deps.sh
- Doc: Libraries for the arm64 programs that need more than the cross C library: the full FreeDom, the...
- Layer: utility
- Language: sh
- Symbols:
  - `usage` (function, line 62)
  - `die` (function, line 66)
  - `unpack_package` (function, line 93)
  - `write_driver` (function, line 122)

## tools/boot_run.sh
- Doc: boot the MiniOS image in QEMU and drive the shell over the serial console with a list of...
- Layer: utility
- Language: sh
- Symbols:
  - `wait_for` (function, line 32)

## tools/boot_wl.py
- Doc: boot the miniOS Wayland-mini desktop in one step.
- Layer: utility
- Language: py
- Symbols:
  - `WlBootConfig` (class, line 40) `class WlBootConfig`
  - `WlBoot` (class, line 67) `class WlBoot`
  - `main` (function, line 226) `def main()`
  - `__init__` (method, line 68) `def __init__(self, cfg)`
  - `fail` (method, line 75) `def fail(self, msg)`
  - `close` (method, line 80) `def close(self)`
  - `boot` (method, line 91) `def boot(self)`
  - `snapshot` (method, line 107) `def snapshot(self, timeout)`
  - `wait_prompt` (method, line 124) `def wait_prompt(self)`
  - `send` (method, line 135) `def send(self, line)`
  - `send_wait` (method, line 142) `def send_wait(self, line, timeout)`
  - `setup` (method, line 154) `def setup(self)`
  - `qmp` (method, line 165) `def qmp(self, obj)`
  - `headless` (method, line 182) `def headless(self)`
  - `proxy` (method, line 195) `def proxy(self)`
- Depends on: `kernel/select.c`

## tools/bx3d_pack.py
- Doc: reusable BX3D scene-pack codec for MiniOS.
- Layer: utility
- Language: py
- Symbols:
  - `BX3DPackConfig` (class, line 30) `class BX3DPackConfig`
  - `_bayer_threshold` (function, line 61) `def _bayer_threshold(cfg)`
  - `_linear` (function, line 68) `def _linear(c)`
  - `fit_palette` (function, line 72) `def fit_palette(views, cfg)`
  - `cells_of` (function, line 101) `def cells_of(img, cfg)`
  - `dither_cells` (function, line 107) `def dither_cells(img, pal, cfg)`
  - `_look_matrix` (function, line 128) `def _look_matrix(cfg)`
  - `_assign` (function, line 138) `def _assign(f, book_f)`
  - `build_library` (function, line 154) `def build_library(patterns, weights, cfg, seed_off)`
  - `encode_views` (function, line 206) `def encode_views(views, pal, cfg)`
  - `pack_glyphs` (function, line 250) `def pack_glyphs(book, cfg)`
  - `sprite_from_image` (function, line 255) `def sprite_from_image(img, pal, alpha_cutoff)`
  - `sprite_from_indexed` (function, line 267) `def sprite_from_indexed(width, height, pixels)`
  - `write_pack` (function, line 273) `def write_pack(path, pal, libs, codes, attrs, cfg, sprites)`
  - `decode_view` (function, line 305) `def decode_view(view_idx, libs, codes, attrs, pal, cfg)`
  - `_Selftest` (class, line 323) `class _Selftest`
  - `main` (function, line 355) `def main()`
  - `cells_w` (method, line 47) `def cells_w(self)`
  - `cells_h` (method, line 51) `def cells_h(self)`
  - `__init__` (method, line 325) `def __init__(self, cfg)`
  - `run` (method, line 328) `def run(self)`
- Imported by: `tools/bx3d_render_bob.py`, `tools/bx3d_render_ride.py`, `tools/bx3d_render_trench.py`, `tools/bx3d_tilegen.py`, `tools/test_bx3d.py`

## tools/bx3d_render_bob.py
- Doc: render the Bob-omb Battlefield level pack.
- Layer: presentation
- Language: py
- Symbols:
  - `on_bridge` (function, line 83) `def on_bridge(x, z)`
  - `in_moat` (function, line 87) `def in_moat(x, z)`
  - `terrain_h` (function, line 92) `def terrain_h(x, z)`
  - `dist_path` (function, line 111) `def dist_path(x, z)`
  - `sky_colors` (function, line 122) `def sky_colors(az, el)`
  - `build_objects` (function, line 148) `def build_objects()`
  - `_ellipse_pts` (function, line 269) `def _ellipse_pts(cx, cy, rx, ry, n)`
  - `render_view` (function, line 274) `def render_view(job)`
  - `_load_ref_sheet` (function, line 761) `def _load_ref_sheet()`
  - `_ref_crop` (function, line 772) `def _ref_crop(box)`
  - `sprite_canvas` (function, line 823) `def sprite_canvas(w, h, scale)`
  - `sp_poly` (function, line 828) `def sp_poly(d, s, pts, col, outline, width)`
  - `sp_ellipse` (function, line 835) `def sp_ellipse(d, s, box, col, outline, width)`
  - `sp_rect` (function, line 840) `def sp_rect(d, s, box, col, outline)`
  - `finish` (function, line 844) `def finish(im, w, h)`
  - `mario_sprite` (function, line 848) `def mario_sprite(pose)`
  - `write_mario_icon` (function, line 859) `def write_mario_icon(path)`
  - `coin_sprite` (function, line 864) `def coin_sprite(size, frame)`
  - `chomp_sprite` (function, line 891) `def chomp_sprite(size, mouth)`
  - `king_sprite` (function, line 917) `def king_sprite(size)`
  - `star_sprite` (function, line 948) `def star_sprite(size)`
  - `build_sprites` (function, line 974) `def build_sprites(pal)`
  - `cell_index` (function, line 991) `def cell_index(gx, gz)`
  - `cell_xy` (function, line 995) `def cell_xy(gx, gz)`
  - `world_cell` (function, line 1000) `def world_cell(x, z)`
  - `build_visibility` (function, line 1006) `def build_visibility()`
  - `write_bobmap` (function, line 1034) `def write_bobmap(path)`
  - `_job` (function, line 1113) `def _job(job)`
  - `main` (function, line 1117) `def main()`
  - `project` (function, line 379) `def project(px, py, pz)`
  - `project_terrain` (function, line 387) `def project_terrain(px, pz, lift)`
  - `paint` (function, line 391) `def paint(poly, colr, f)`
  - `screen_poly` (function, line 408) `def screen_poly(f, cx_, cy_, rx, ry, n)`
  - `paint_rect` (function, line 411) `def paint_rect(f, x0, y0, x1, y1, colr)`
- Depends on: `tools/bx3d_pack.py`

## tools/bx3d_render_ride.py
- Doc: render the Fake3D Ride scene pack for MiniOS.
- Layer: presentation
- Language: py
- Symbols:
  - `smooth` (function, line 37) `def smooth(a, b, x)`
  - `track` (function, line 42) `def track(n)`
  - `value_noise` (function, line 51) `def value_noise(x, z, scale, seed)`
  - `build_world` (function, line 61) `def build_world()`
  - `bilinear` (function, line 89) `def bilinear(m, x, z)`
  - `scenery` (function, line 100) `def scenery(w)`
  - `sky` (function, line 123) `def sky(az, el)`
  - `render` (function, line 134) `def render(view, w, things)`
  - `_job` (function, line 279) `def _job(view)`
  - `car_sprite` (function, line 287) `def car_sprite(turn)`
  - `main` (function, line 355) `def main()`
  - `project` (function, line 205) `def project(px, py, pz)`
  - `paint` (function, line 218) `def paint(polygon, colour, f)`
  - `box` (function, line 301) `def box(x0, y0, x1, y1, c)`
  - `both` (function, line 304) `def both(x0, y0, x1, y1, c)`
- Depends on: `tools/bx3d_pack.py`

## tools/bx3d_render_trench.py
- Doc: build the Trench Run scene pack for MiniOS.
- Layer: presentation
- Language: py
- Symbols:
  - `load_views` (function, line 38) `def load_views(path, upstream)`
  - `trench_palette` (function, line 48) `def trench_palette()`
  - `convert_view` (function, line 60) `def convert_view(v)`
  - `SpriteArt` (class, line 73) `class SpriteArt`
  - `ship_sprite` (function, line 100) `def ship_sprite(roll)`
  - `pod_sprite` (function, line 123) `def pod_sprite(floor)`
  - `orb_sprite` (function, line 144) `def orb_sprite()`
  - `vent_sprite` (function, line 152) `def vent_sprite()`
  - `_scaled` (function, line 163) `def _scaled(im, w, h)`
  - `build_sprites` (function, line 167) `def build_sprites(pal)`
  - `main` (function, line 182) `def main()`
  - `__init__` (method, line 77) `def __init__(self, w, h)`
  - `poly` (method, line 82) `def poly(self, pts, fill, outline)`
  - `ellipse` (method, line 88) `def ellipse(self, x, y, r, fill, outline)`
  - `rect` (method, line 92) `def rect(self, x0, y0, x1, y1, fill, outline)`
  - `result` (method, line 96) `def result(self)`
- Depends on: `tools/bx3d_pack.py`

## tools/bx3d_tilegen.py
- Doc: tile-map level generator for MiniOS BX3D games.
- Layer: utility
- Language: py
- Symbols:
  - `TileGenConfig` (class, line 40) `class TileGenConfig`
  - `Grid` (class, line 114) `class Grid`
  - `validate_grid` (function, line 142) `def validate_grid(rows, cfg)`
  - `load_grid_file` (function, line 207) `def load_grid_file(path)`
  - `build_metadata` (function, line 213) `def build_metadata(grid)`
  - `_raycast_arrays` (function, line 242) `def _raycast_arrays()`
  - `render_cell_view` (function, line 246) `def render_cell_view(grid, gx, gz, heading)`
  - `render_views` (function, line 384) `def render_views(grid)`
  - `make_sprites` (function, line 393) `def make_sprites(pal)`
  - `build_pack` (function, line 419) `def build_pack(grid, out_path)`
  - `parse_pack` (function, line 435) `def parse_pack(path)`
  - `random_grid` (function, line 450) `def random_grid(seed, size, cfg)`
  - `main` (function, line 504) `def main()`
  - `pack_cfg` (method, line 56) `def pack_cfg(self)`
  - `__init__` (method, line 115) `def __init__(self, rows, cfg)`
  - `kind` (method, line 125) `def kind(self, x, z)`
  - `blocked` (method, line 135) `def blocked(self, x, z)`
  - `coin` (function, line 394) `def coin(size)`
  - `star` (function, line 402) `def star(size)`
- Depends on: `tools/bx3d_pack.py`
- Imported by: `tools/test_bx3d.py`

## tools/check_abi_numbers.py
- Doc: MiniOS syscall numbers vs Linux x86-64 truth.
- Layer: utility
- Language: py
- Symbols:
  - `normalize` (function, line 138) `def normalize(minios_name)`
  - `parse_abi` (function, line 142) `def parse_abi(path)`
  - `parse_ld_stubs` (function, line 153) `def parse_ld_stubs(path)`
  - `parse_dispatch` (function, line 160) `def parse_dispatch(path)`
  - `main` (function, line 173) `def main()`

## tools/check_addons.py
- Doc: validate the MiniOS addon marketplace index.
- Layer: utility
- Language: py
- Symbols:
  - `load_parser` (function, line 22) `def load_parser()`
  - `main` (function, line 31) `def main()`

## tools/check_arch_coupling.py
- Doc: gate on x86 coupling outside the architecture layer.
- Layer: utility
- Language: py
- Symbols:
  - `Config` (class, line 29) `class Config`
  - `scan` (function, line 47) `def scan(root)`
  - `load_baseline` (function, line 65) `def load_baseline()`
  - `main` (function, line 76) `def main(argv)`

## tools/check_cohesion.py
- Doc: Architectural cohesion gate for MiniOS CI.
- Layer: utility
- Language: py
- Symbols:
  - `load_cpg` (function, line 23) `def load_cpg(path)`
  - `compute_cohesion` (function, line 31) `def compute_cohesion(community_nodes, community_edges)`
  - `extract_communities` (function, line 42) `def extract_communities(cpg)`
  - `main` (function, line 58) `def main()`

## tools/check_complexity.py
- Doc: Kernel complexity gate for MiniOS CI.
- Layer: utility
- Language: py
- Symbols:
  - `count_symbols` (function, line 24) `def count_symbols(filepath)`
  - `load_approval` (function, line 46) `def load_approval(policy_path)`
  - `main` (function, line 61) `def main()`

## tools/check_fork_stubs.py
- Doc: Fail-closed stub gate for unimplemented process syscalls.  vfork has no implementation in this...
- Layer: testing
- Language: py
- Symbols:
  - `Config` (class, line 18) `class Config`
  - `handler_body` (function, line 27) `def handler_body(text, name)`
  - `check_stubs` (function, line 37) `def check_stubs(text, cfg)`
  - `main` (function, line 52) `def main()`

## tools/check_kb_sync.py
- Doc: Verify KNOWLEDGE_BASE.md is in sync with code.
- Layer: utility
- Language: py
- Symbols:
  - `regenerate_kb` (function, line 24) `def regenerate_kb()`
  - `main` (function, line 43) `def main()`

## tools/check_mutant_anchors.py
- Doc: Verify every mutate.sh mutant anchor matches its target file.
- Layer: utility
- Language: py
- Symbols:
  - `Config` (class, line 17) `class Config`
  - `bash_unquote` (function, line 26) `def bash_unquote(expr)`
  - `unescaped_quote` (function, line 41) `def unescaped_quote(expr)`
  - `parse_mutations` (function, line 58) `def parse_mutations(text)`
  - `anchor_matches` (function, line 84) `def anchor_matches(repo, target, expr)`
  - `main` (function, line 105) `def main()`

## tools/check_no_telemetry.py
- Doc: No-telemetry gate for the first-party runtime sources.
- Layer: utility
- Language: py
- Symbols:
  - `Config` (class, line 23) `class Config`
  - `scan_files` (function, line 47) `def scan_files(cfg)`
  - `check_file` (function, line 55) `def check_file(path, cfg)`
  - `main` (function, line 72) `def main()`

## tools/check_one_boot.py
- Doc: judge a transcript of `sh src/test_all.sh`.
- Layer: utility
- Language: py
- Symbols:
  - `Config` (class, line 22) `class Config`
  - `judge` (function, line 47) `def judge(text)`
  - `selftest` (function, line 73) `def selftest()`
  - `main` (function, line 84) `def main(argv)`

## tools/check_provenance.py
- Doc: Provenance gate for vendored dependencies.
- Layer: utility
- Language: py
- Symbols:
  - `Config` (class, line 22) `class Config`
  - `load_manifest` (function, line 35) `def load_manifest(cfg)`
  - `expand_scan` (function, line 41) `def expand_scan(patterns)`
  - `check_entry` (function, line 49) `def check_entry(path, entry, allowed, cfg)`
  - `check_manifest` (function, line 63) `def check_manifest(manifest, cfg)`
  - `main` (function, line 86) `def main()`

## tools/check_spin_discipline.py
- Doc: Check spinlock call-site discipline across kernel C sources.
- Layer: utility
- Language: py
- Symbols:
  - `Config` (class, line 23) `class Config`
  - `iter_functions` (function, line 38) `def iter_functions(path)`
  - `check_file` (function, line 64) `def check_file(path)`
  - `main` (function, line 99) `def main(argv)`

## tools/check_surprising.py
- Doc: Detect surprising architectural connections.
- Layer: utility
- Language: py
- Symbols:
  - `load_cpg` (function, line 25) `def load_cpg(path)`
  - `build_graph` (function, line 33) `def build_graph(cpg)`
  - `bfs_min_hops` (function, line 56) `def bfs_min_hops(nodes, edges, source, target_community, max_hops)`
  - `find_surprising_connections` (function, line 87) `def find_surprising_connections(nodes, edges, min_hops)`
  - `main` (function, line 118) `def main()`

## tools/check_syscall_sanitize.py
- Doc: Scoped audit gate for syscall user-pointer sanitization.
- Layer: utility
- Language: py
- Symbols:
  - `Config` (class, line 18) `class Config`
  - `split_functions` (function, line 70) `def split_functions(lines)`
  - `checked_names` (function, line 113) `def checked_names(body)`
  - `delegated_only` (function, line 123) `def delegated_only(body, alias)`
  - `split_top_args` (function, line 144) `def split_top_args(argtext)`
  - `audit_body` (function, line 163) `def audit_body(name, body)`
  - `audit_file` (function, line 218) `def audit_file(path)`
  - `main` (function, line 229) `def main()`

## tools/clip_bridge.py
- Doc: Host to MiniOS clipboard bridge plan builder.
- Layer: utility
- Language: py
- Symbols:
  - `ClipBridgeConfig` (class, line 30) `class ClipBridgeConfig`
  - `valid_dst` (function, line 41) `def valid_dst(name, cfg)`
  - `printable_line` (function, line 52) `def printable_line(line, cfg)`
  - `build_plan` (function, line 59) `def build_plan(text, dst, cfg)`
  - `main` (function, line 84) `def main(argv)`

## tools/doom_pwad.py
- Doc: grid map to vanilla Doom PWAD writer and checker.
- Layer: utility
- Language: py
- Symbols:
  - `DoomPwadConfig` (class, line 52) `class DoomPwadConfig`
  - `PwadError` (class, line 161) `class PwadError(Exception)`
  - `pad_tex` (function, line 165) `def pad_tex(raw)`
  - `parse_grid` (function, line 172) `def parse_grid(text)`
  - `grid_extents` (function, line 195) `def grid_extents(rows)`
  - `is_wall` (function, line 203) `def is_wall(rows, row, col)`
  - `flood_reachable` (function, line 210) `def flood_reachable(rows)`
  - `validate_grid` (function, line 240) `def validate_grid(rows)`
  - `cell_corners` (function, line 269) `def cell_corners(row, col)`
  - `cell_class` (function, line 279) `def cell_class(cell)`
  - `label_regions` (function, line 291) `def label_regions(rows)`
  - `region_sector` (function, line 326) `def region_sector(region, door_tag)`
  - `compile_geometry` (function, line 371) `def compile_geometry(rows, exit_pos, wall_side)`
  - `compile_things` (function, line 485) `def compile_things(rows)`
  - `seg_angle` (function, line 506) `def seg_angle(dx, dy)`
  - `build_lumps` (function, line 516) `def build_lumps(rows)`
  - `build_pwad` (function, line 597) `def build_pwad(rows)`
  - `read_pwad` (function, line 616) `def read_pwad(data)`
  - `check_pwad` (function, line 639) `def check_pwad(data)`
  - `cmd_build` (function, line 816) `def cmd_build(grid_path, out_path)`
  - `cmd_check` (function, line 826) `def cmd_check(path)`
  - `main` (function, line 834) `def main(argv)`
  - `vertex` (function, line 386) `def vertex(x, y)`
  - `payload` (function, line 650) `def payload(name)`
  - `check_multiple` (function, line 655) `def check_multiple(name, fmt)`
- Imported by: `tests/test_doom_pwad.py`

## tools/extract_shell.py
- Doc: tools/extract_shell.py -- Plan for Phase 6.1 shell extraction.
- Layer: utility
- Language: py

## tools/filter_menu.py
- Doc: Keep only the dock and start-menu entries an image can run.
- Layer: utility
- Language: py
- Symbols:
  - `Config` (class, line 18) `class Config`
  - `rewrite_command` (function, line 27) `def rewrite_command(command, present, alias)`
  - `filter_lines` (function, line 41) `def filter_lines(lines, present, alias)`
  - `main` (function, line 55) `def main(argv)`

## tools/gdb_repro.py
- Doc: — drive a graphics-program sequence under the GDB stub.
- Layer: utility
- Language: py
- Symbols:
  - `rs` (function, line 23) `def rs(m, t)`
  - `main` (function, line 27) `def main()`
  - `send` (function, line 65) `def send(line)`
  - `quit_doom` (function, line 70) `def quit_doom()`
- Depends on: `kernel/select.c`

## tools/gen_avatar.py
- Doc: Generate the desktop profile avatar as a C header.
- Layer: utility
- Language: py
- Symbols:
  - `AvatarConfig` (class, line 38) `class AvatarConfig`
  - `AvatarPainter` (class, line 61) `class AvatarPainter`
  - `load_portrait` (function, line 169) `def load_portrait(path, crop)`
  - `parse_crop` (function, line 180) `def parse_crop(text)`
  - `write_header` (function, line 191) `def write_header(image, path)`
  - `main` (function, line 225) `def main(argv)`
  - `__init__` (method, line 64) `def __init__(self, cfg)`
  - `_pt` (method, line 70) `def _pt(self, p)`
  - `_box` (method, line 73) `def _box(self, cx, cy, rx, ry)`
  - `_gradient` (method, line 77) `def _gradient(self, top, bottom, y0, y1, box_fn)`
  - `background` (method, line 83) `def background(self)`
  - `hair_back` (method, line 86) `def hair_back(self)`
  - `face` (method, line 96) `def face(self)`
  - `eye` (method, line 103) `def eye(self, cx, cy)`
  - `eyes` (method, line 123) `def eyes(self)`
  - `nose_mouth` (method, line 127) `def nose_mouth(self)`
  - `bangs` (method, line 134) `def bangs(self)`
  - `ribbon` (method, line 149) `def ribbon(self)`
  - `render` (method, line 157) `def render(self)`

## tools/gen_desktop_pngs.py
- Doc: build MiniOS desktop art from user-supplied PNGs.
- Layer: utility
- Language: py
- Symbols:
  - `scaled` (function, line 75) `def scaled(im, scale)`
  - `fit_wallpaper` (function, line 81) `def fit_wallpaper(im)`
  - `write_atomic` (function, line 93) `def write_atomic(img, path)`
  - `main` (function, line 99) `def main()`

## tools/gen_icons.py
- Doc: generate 32x32 RGBA PNG icon files for the MiniOS desktop.
- Layer: utility
- Language: py
- Symbols:
  - `make_png` (function, line 179) `def make_png(pixels, palette, width, height)`
  - `make_chunk` (function, line 209) `def make_chunk(chunk_type, data)`
  - `main` (function, line 214) `def main()`

## tools/gen_minifs.py
- Doc: Generate minifs.c for MiniOS.
- Layer: utility
- Language: py

## tools/gen_zip_fixtures.py
- Doc: generate the zip test fixtures shipped on the ramdisk.
- Layer: data_access
- Language: py
- Symbols:
  - `write_zip` (function, line 28) `def write_zip(path, entries)`
  - `main` (function, line 42) `def main()`

## tools/install.sh
- Layer: utility
- Language: sh

## tools/kernel_feature_survey.py
- Doc: verify which C features the MiniOS kernel needs.
- Layer: utility
- Language: py
- Symbols:
  - `SurveyConfig` (class, line 18) `class SurveyConfig`
  - `iter_sources` (function, line 34) `def iter_sources(root)`
  - `find_fnptr_hits` (function, line 43) `def find_fnptr_hits(path, text)`
  - `find_asm_constraints` (function, line 49) `def find_asm_constraints(path, text)`
  - `count_params` (function, line 59) `def count_params(params)`
  - `survey` (function, line 67) `def survey(root)`
  - `render_text` (function, line 103) `def render_text(findings)`
  - `main` (function, line 122) `def main(argv)`

## tools/lisp_scoped.sh
- Doc: Docstring: Scoped Lisp validation for the MiniOS interpreter contract.
- Layer: utility
- Language: sh
- Symbols:
  - `say` (function, line 8)
  - `die` (function, line 9)
  - `mutant` (function, line 20)
  - `lisp_mut` (function, line 41)
  - `mut_usage` (function, line 63)


Next: [KB_tools_p2.md](KB_tools_p2.md)
