# API (page 26 of 27)
Previous: [API_p25.md](API_p25.md)

## tools/bx3d_tilegen.py
Depends on: `tools/bx3d_pack.py`
Imported by: `tools/test_bx3d.py`
- `TileGenConfig.pack_cfg` (method) `tools/bx3d_tilegen.py:56` `def pack_cfg(self)`
- `Grid.__init__` (method) `tools/bx3d_tilegen.py:115` `def __init__(self, rows, cfg)`
- `Grid.kind` (method) `tools/bx3d_tilegen.py:125` `def kind(self, x, z)`
- `Grid.blocked` (method) `tools/bx3d_tilegen.py:135` `def blocked(self, x, z)`
- `validate_grid` (function) `tools/bx3d_tilegen.py:142` `def validate_grid(rows, cfg)`
- `load_grid_file` (function) `tools/bx3d_tilegen.py:207` `def load_grid_file(path)`
- `build_metadata` (function) `tools/bx3d_tilegen.py:213` `def build_metadata(grid)`
- `render_cell_view` (function) `tools/bx3d_tilegen.py:246` `def render_cell_view(grid, gx, gz, heading)`
- `render_views` (function) `tools/bx3d_tilegen.py:384` `def render_views(grid)`
- `make_sprites` (function) `tools/bx3d_tilegen.py:393` `def make_sprites(pal)`
- `coin` (function) `tools/bx3d_tilegen.py:394` `def coin(size)`
- `star` (function) `tools/bx3d_tilegen.py:402` `def star(size)`
- `build_pack` (function) `tools/bx3d_tilegen.py:419` `def build_pack(grid, out_path)`
- `parse_pack` (function) `tools/bx3d_tilegen.py:435` `def parse_pack(path)`
- `random_grid` (function) `tools/bx3d_tilegen.py:450` `def random_grid(seed, size, cfg)`
- `main` (function) `tools/bx3d_tilegen.py:504` `def main()`

## tools/check_abi_numbers.py
- `normalize` (function) `tools/check_abi_numbers.py:138` `def normalize(minios_name)`
- `parse_abi` (function) `tools/check_abi_numbers.py:142` `def parse_abi(path)`
- `parse_ld_stubs` (function) `tools/check_abi_numbers.py:153` `def parse_ld_stubs(path)` -- Read the sibling ld's built-in libc stubs: symbol -> syscall number.
- `parse_dispatch` (function) `tools/check_abi_numbers.py:160` `def parse_dispatch(path)`
- `main` (function) `tools/check_abi_numbers.py:173` `def main()`

## tools/check_addons.py
- `load_parser` (function) `tools/check_addons.py:22` `def load_parser()`
- `main` (function) `tools/check_addons.py:31` `def main()`

## tools/check_arch_coupling.py
- `scan` (function) `tools/check_arch_coupling.py:47` `def scan(root)` -- Return {relative path: coupled line count} for every in-scope file.
- `load_baseline` (function) `tools/check_arch_coupling.py:65` `def load_baseline()` -- Read the committed baseline, or raise ValueError when unusable.
- `main` (function) `tools/check_arch_coupling.py:76` `def main(argv)` -- Entry point; returns the process exit status.

## tools/check_cohesion.py
- `load_cpg` (function) `tools/check_cohesion.py:23` `def load_cpg(path)` -- Load and parse the CPG JSON-LD file.
- `compute_cohesion` (function) `tools/check_cohesion.py:31` `def compute_cohesion(community_nodes, community_edges)` -- Compute cohesion as internal_edges / max_possible_edges.
- `extract_communities` (function) `tools/check_cohesion.py:42` `def extract_communities(cpg)` -- Extract communities and their internal edges from CPG.
- `main` (function) `tools/check_cohesion.py:58` `def main()`

## tools/check_complexity.py
- `count_symbols` (function) `tools/check_complexity.py:24` `def count_symbols(filepath)` -- Count top-level function and global variable definitions.
- `load_approval` (function) `tools/check_complexity.py:46` `def load_approval(policy_path)` -- Load explicit complexity approval from ARCH_POLICY.yaml.
- `main` (function) `tools/check_complexity.py:61` `def main()`

## tools/check_kb_sync.py
- `regenerate_kb` (function) `tools/check_kb_sync.py:24` `def regenerate_kb()` -- Attempt to regenerate KNOWLEDGE_BASE.md using readmenator.
- `main` (function) `tools/check_kb_sync.py:43` `def main()`

## tools/check_mutant_anchors.py
- `bash_unquote` (function) `tools/check_mutant_anchors.py:26` `def bash_unquote(expr)` -- Collapse the escapes bash applies inside the MUTATIONS string.
- `unescaped_quote` (function) `tools/check_mutant_anchors.py:41` `def unescaped_quote(expr)` -- True when expr holds a double quote bash would not keep.
- `parse_mutations` (function) `tools/check_mutant_anchors.py:58` `def parse_mutations(text)` -- Extract (name, expression, target) triples from the MUTATIONS block.
- `anchor_matches` (function) `tools/check_mutant_anchors.py:84` `def anchor_matches(repo, target, expr)` -- Apply the sed expression to a scratch copy; True when it changes it.
- `main` (function) `tools/check_mutant_anchors.py:105` `def main()` -- Entry point: report anchors that change nothing and exit nonzero.

## tools/check_no_telemetry.py
- `scan_files` (function) `tools/check_no_telemetry.py:47` `def scan_files(cfg)` -- Return the sorted unique list of files matched by the scan globs.
- `check_file` (function) `tools/check_no_telemetry.py:55` `def check_file(path, cfg)` -- Return the list of FAIL messages for one file.
- `main` (function) `tools/check_no_telemetry.py:72` `def main()` -- Run the gate and return the process exit status.

## tools/check_one_boot.py
- `judge` (function) `tools/check_one_boot.py:47` `def judge(text)` -- Return (markers, problems) for one transcript.
- `selftest` (function) `tools/check_one_boot.py:73` `def selftest()` -- Check the judge against small transcripts.
- `main` (function) `tools/check_one_boot.py:84` `def main(argv)` -- Entry point.

## tools/check_provenance.py
- `load_manifest` (function) `tools/check_provenance.py:35` `def load_manifest(cfg)` -- Read and return the manifest object, raising on unreadable JSON.
- `expand_scan` (function) `tools/check_provenance.py:41` `def expand_scan(patterns)` -- Expand scan patterns to a sorted, deduplicated list of paths.
- `check_entry` (function) `tools/check_provenance.py:49` `def check_entry(path, entry, allowed, cfg)` -- Return failure strings for one manifest entry.
- `check_manifest` (function) `tools/check_provenance.py:63` `def check_manifest(manifest, cfg)` -- Return failure strings for the whole manifest.
- `main` (function) `tools/check_provenance.py:86` `def main()` -- Entry point used by lint and CI.

## tools/check_spin_discipline.py
- `iter_functions` (function) `tools/check_spin_discipline.py:38` `def iter_functions(path)` -- Yield (name, first_line, body_lines) with a brace-depth split.
- `check_file` (function) `tools/check_spin_discipline.py:64` `def check_file(path)` -- Return a list of violation strings for one translation unit.
- `main` (function) `tools/check_spin_discipline.py:99` `def main(argv)` -- Walk the configured roots and fail closed on any violation.

## tools/check_surprising.py
- `load_cpg` (function) `tools/check_surprising.py:25` `def load_cpg(path)` -- Load and parse the CPG JSON-LD file.
- `build_graph` (function) `tools/check_surprising.py:33` `def build_graph(cpg)` -- Build adjacency list from CPG nodes and edges.
- `bfs_min_hops` (function) `tools/check_surprising.py:56` `def bfs_min_hops(nodes, edges, source, target_community, max_hops)` -- BFS from source to any node in target_community, returning hop count.
- `find_surprising_connections` (function) `tools/check_surprising.py:87` `def find_surprising_connections(nodes, edges, min_hops)` -- Find connections of min_hops or more between distinct communities.
- `main` (function) `tools/check_surprising.py:118` `def main()`

## tools/check_syscall_sanitize.py
- `split_functions` (function) `tools/check_syscall_sanitize.py:70` `def split_functions(lines)` -- Yield (name, start, body_lines) triples using brace depth.
- `checked_names` (function) `tools/check_syscall_sanitize.py:113` `def checked_names(body)` -- Return identifiers named inside sanitizer checks in a body.
- `delegated_only` (function) `tools/check_syscall_sanitize.py:123` `def delegated_only(body, alias)` -- Decide whether an alias flows only into sanitizing callees.
- `split_top_args` (function) `tools/check_syscall_sanitize.py:144` `def split_top_args(argtext)` -- Split a call argument list on top-level commas only.
- `audit_body` (function) `tools/check_syscall_sanitize.py:163` `def audit_body(name, body)` -- Return violation strings for one function body.
- `audit_file` (function) `tools/check_syscall_sanitize.py:218` `def audit_file(path)` -- Audit every handler in one file, return violation strings.
- `main` (function) `tools/check_syscall_sanitize.py:229` `def main()` -- Entry point used by lint and CI.

## tools/clip_bridge.py
- `valid_dst` (function) `tools/clip_bridge.py:41` `def valid_dst(name, cfg)` -- True when name is a safe guest path.
- `printable_line` (function) `tools/clip_bridge.py:52` `def printable_line(line, cfg)` -- True when every char survives the kernel readline.
- `build_plan` (function) `tools/clip_bridge.py:59` `def build_plan(text, dst, cfg)` -- Return (ok, lines, diagnostic) for carrying text to dst.
- `main` (function) `tools/clip_bridge.py:84` `def main(argv)` -- Entry point: clip_bridge.py <src-file> <dst-name>.

## tools/doom_pwad.py
Imported by: `tests/test_doom_pwad.py`
- `pad_tex` (function) `tools/doom_pwad.py:165` `def pad_tex(raw)` -- Return a texture or flat name padded to its 8-byte field.
- `parse_grid` (function) `tools/doom_pwad.py:172` `def parse_grid(text)` -- Parse grid text into rows, refusing empty or ragged input.
- `grid_extents` (function) `tools/doom_pwad.py:195` `def grid_extents(rows)` -- Return coordinate bounds of the lattice in map units.
- `is_wall` (function) `tools/doom_pwad.py:203` `def is_wall(rows, row, col)` -- Treat out-of-bounds cells as solid wall so maps stay closed.
- `flood_reachable` (function) `tools/doom_pwad.py:210` `def flood_reachable(rows)` -- Return the walkable set reachable from the player start tile.
- `validate_grid` (function) `tools/doom_pwad.py:240` `def validate_grid(rows)` -- Enforce single player, single exit, and full reachability.
- `cell_corners` (function) `tools/doom_pwad.py:269` `def cell_corners(row, col)` -- Return cell corners as (x0, x1, y_top, y_bottom) in map units.
- `cell_class` (function) `tools/doom_pwad.py:279` `def cell_class(cell)` -- Classify a walkable cell: doors stand alone, styles never merge.
- `label_regions` (function) `tools/doom_pwad.py:291` `def label_regions(rows)` -- Flood same-class walkable cells into region ids; walls stay -1.
- `region_sector` (function) `tools/doom_pwad.py:326` `def region_sector(region, door_tag)` -- Map a labelled region to its sector record fields and wall skin.
- `compile_geometry` (function) `tools/doom_pwad.py:371` `def compile_geometry(rows, exit_pos, wall_side)` -- Compile edges into vertexes, two-sided rooms and tagged doors.
- `vertex` (function) `tools/doom_pwad.py:386` `def vertex(x, y)` -- Deduplicate lattice points shared by adjacent edges.
- `compile_things` (function) `tools/doom_pwad.py:485` `def compile_things(rows)` -- Compile thing stamps into mapthing records in scan order.
- `seg_angle` (function) `tools/doom_pwad.py:506` `def seg_angle(dx, dy)` -- Return the stored short angle for a seg direction vector.
- `build_lumps` (function) `tools/doom_pwad.py:516` `def build_lumps(rows)` -- Compile a validated grid into the eleven E1M1 lump payloads.
- `build_pwad` (function) `tools/doom_pwad.py:597` `def build_pwad(rows)` -- Assemble lump payloads into a complete PWAD byte string.
- `read_pwad` (function) `tools/doom_pwad.py:616` `def read_pwad(data)` -- Split PWAD bytes into header fields and an ordered lump table.
- `check_pwad` (function) `tools/doom_pwad.py:639` `def check_pwad(data)` -- Validate lump order, record sizes and cross-lump references.
- `payload` (function) `tools/doom_pwad.py:650` `def payload(name)` -- Slice one lump payload out of the file image.
- `check_multiple` (function) `tools/doom_pwad.py:655` `def check_multiple(name, fmt)` -- Require the lump length to hold whole records only.
- `cmd_build` (function) `tools/doom_pwad.py:816` `def cmd_build(grid_path, out_path)` -- Build a PWAD from a grid file, refusing to write on any error.
- `cmd_check` (function) `tools/doom_pwad.py:826` `def cmd_check(path)` -- Validate a PWAD file and report its lump census on success.
- `main` (function) `tools/doom_pwad.py:834` `def main(argv)` -- Dispatch the build, check and info verbs with host-safe errors.

## tools/filter_menu.py
- `rewrite_command` (function) `tools/filter_menu.py:27` `def rewrite_command(command, present, alias)` -- Return the command to keep, or None when its program is absent.
- `filter_lines` (function) `tools/filter_menu.py:41` `def filter_lines(lines, present, alias)` -- Return the lines whose program exists.
- `main` (function) `tools/filter_menu.py:55` `def main(argv)` -- Entry point; returns the exit status.

## tools/gdb_repro.py
Depends on: `kernel/select.c`
- `rs` (function) `tools/gdb_repro.py:23` `def rs(m, t)`
- `main` (function) `tools/gdb_repro.py:27` `def main()`
- `send` (function) `tools/gdb_repro.py:65` `def send(line)`
- `quit_doom` (function) `tools/gdb_repro.py:70` `def quit_doom()`

## tools/gen_avatar.py
- `AvatarPainter.__init__` (method) `tools/gen_avatar.py:64` `def __init__(self, cfg)`
- `AvatarPainter.background` (method) `tools/gen_avatar.py:83` `def background(self)`
- `AvatarPainter.hair_back` (method) `tools/gen_avatar.py:86` `def hair_back(self)`
- `AvatarPainter.face` (method) `tools/gen_avatar.py:96` `def face(self)`
- `AvatarPainter.eye` (method) `tools/gen_avatar.py:103` `def eye(self, cx, cy)`
- `AvatarPainter.eyes` (method) `tools/gen_avatar.py:123` `def eyes(self)`
- `AvatarPainter.nose_mouth` (method) `tools/gen_avatar.py:127` `def nose_mouth(self)`
- `AvatarPainter.bangs` (method) `tools/gen_avatar.py:134` `def bangs(self)`
- `AvatarPainter.ribbon` (method) `tools/gen_avatar.py:149` `def ribbon(self)`
- `AvatarPainter.render` (method) `tools/gen_avatar.py:157` `def render(self)`
- `load_portrait` (function) `tools/gen_avatar.py:169` `def load_portrait(path, crop)` -- Crop the square face region of a picture and downsample it.
- `parse_crop` (function) `tools/gen_avatar.py:180` `def parse_crop(text)` -- Parse 'X,Y,SIZE' into three integers or abort with a clear message.
- `write_header` (function) `tools/gen_avatar.py:191` `def write_header(image, path)` -- Write the avatar as a C header, atomically.
- `main` (function) `tools/gen_avatar.py:225` `def main(argv)` -- Entry point: render, write the header, optionally a preview PNG.

## tools/gen_desktop_pngs.py
- `scaled` (function) `tools/gen_desktop_pngs.py:75` `def scaled(im, scale)` -- Resize an image by a factor with Lanczos, never below one pixel.
- `fit_wallpaper` (function) `tools/gen_desktop_pngs.py:81` `def fit_wallpaper(im)` -- Whole source, centred, over a blurred and dimmed cover-scaled copy.
- `write_atomic` (function) `tools/gen_desktop_pngs.py:93` `def write_atomic(img, path)`
- `main` (function) `tools/gen_desktop_pngs.py:99` `def main()`

## tools/gen_icons.py
- `make_png` (function) `tools/gen_icons.py:179` `def make_png(pixels, palette, width, height)` -- Create a minimal indexed-colour PNG from pixel indices and a palette.
- `make_chunk` (function) `tools/gen_icons.py:209` `def make_chunk(chunk_type, data)`
- `main` (function) `tools/gen_icons.py:214` `def main()`

## tools/gen_zip_fixtures.py
- `write_zip` (function) `tools/gen_zip_fixtures.py:28` `def write_zip(path, entries)` -- entries: list of (name, data_or_None).  data None marks a directory.
- `main` (function) `tools/gen_zip_fixtures.py:42` `def main()`

## tools/kernel_feature_survey.py
- `iter_sources` (function) `tools/kernel_feature_survey.py:34` `def iter_sources(root)` -- Yield C source paths under root, skipping vendored and cache dirs.
- `find_fnptr_hits` (function) `tools/kernel_feature_survey.py:43` `def find_fnptr_hits(path, text)` -- Return line numbers declaring function pointers.
- `find_asm_constraints` (function) `tools/kernel_feature_survey.py:49` `def find_asm_constraints(path, text)` -- Return sorted constraint letters used in extended asm.
- `count_params` (function) `tools/kernel_feature_survey.py:59` `def count_params(params)` -- Count parameters, treating void and empty as zero.
- `survey` (function) `tools/kernel_feature_survey.py:67` `def survey(root)` -- Collect findings per category across all sources.
- `render_text` (function) `tools/kernel_feature_survey.py:103` `def render_text(findings)` -- Render findings as plain text.
- `main` (function) `tools/kernel_feature_survey.py:122` `def main(argv)` -- Entry point for the survey tool.

## tools/lisp_scoped.sh
- `say` (function) `tools/lisp_scoped.sh:8`
- `die` (function) `tools/lisp_scoped.sh:9`
- `mutant` (function) `tools/lisp_scoped.sh:20`
- `lisp_mut` (function) `tools/lisp_scoped.sh:41`
- `mut_usage` (function) `tools/lisp_scoped.sh:63`

## tools/make_usb.sh
- `usage` (function) `tools/make_usb.sh:40`
- `wizard` (function) `tools/make_usb.sh:56`

## tools/mbr_table.py
- `parse` (function) `tools/mbr_table.py:33` `def parse(text)` -- Turn TYPE:START:SECTORS[:boot] into (type, start, sectors, active).
- `check_layout` (function) `tools/mbr_table.py:44` `def check_layout(entries, total)` -- Refuse overlapping entries and entries past the end of the disk.
- `write_table` (function) `tools/mbr_table.py:55` `def write_table(path, entries)` -- Rewrite the partition table of the image at path.
- `main` (function) `tools/mbr_table.py:74` `def main(argv)` -- Entry point.

## tools/minifs_dump.py
- `u16` (function) `tools/minifs_dump.py:13` `def u16(d, o)`
- `u32` (function) `tools/minifs_dump.py:14` `def u32(d, o)`
- `mode_str` (function) `tools/minifs_dump.py:16` `def mode_str(m)`
- `FS.__init__` (method) `tools/minifs_dump.py:26` `def __init__(self, fn)`
- `FS.blk` (method) `tools/minifs_dump.py:29` `def blk(self, n)`
- `FS.inode` (method) `tools/minifs_dump.py:38` `def inode(self, i)`
- `FS.read` (method) `tools/minifs_dump.py:48` `def read(self, ino)`
- `FS.resolve` (method) `tools/minifs_dump.py:68` `def resolve(self, path)`
- `FS.ls` (method) `tools/minifs_dump.py:87` `def ls(self, ino, prefix)`
- `main` (function) `tools/minifs_dump.py:106` `def main()`

## tools/minifs_fsck.py
- `u16` (function) `tools/minifs_fsck.py:13` `def u16(d, o)`
- `u32` (function) `tools/minifs_fsck.py:14` `def u32(d, o)`
- `crc32` (function) `tools/minifs_fsck.py:15` `def crc32(data)`
- `FSCK.__init__` (method) `tools/minifs_fsck.py:24` `def __init__(self, fn)`
- `FSCK.blk` (method) `tools/minifs_fsck.py:49` `def blk(self, n)`
- `FSCK.inode` (method) `tools/minifs_fsck.py:58` `def inode(self, i)`
- `FSCK.inode_crc_ok` (method) `tools/minifs_fsck.py:65` `def inode_crc_ok(self, i)`
- `FSCK.read` (method) `tools/minifs_fsck.py:71` `def read(self, ino)`
- `FSCK.err` (method) `tools/minifs_fsck.py:86` `def err(self, msg)`
- `FSCK.mark_block` (method) `tools/minifs_fsck.py:88` `def mark_block(self, n)`
- `FSCK.scan_inode` (method) `tools/minifs_fsck.py:93` `def scan_inode(self, i)`
- `FSCK.scan_dir` (method) `tools/minifs_fsck.py:105` `def scan_dir(self, ino)`
- `FSCK.bitmap_free` (method) `tools/minifs_fsck.py:137` `def bitmap_free(self, start, count)` -- Clear bits among the first count bits of the bitmap at block start.
- `FSCK.check_counters` (method) `tools/minifs_fsck.py:146` `def check_counters(self)` -- The superblock free counters must match the bitmaps, or every free-space report (and the kernel's own decrement)...
- `FSCK.run` (method) `tools/minifs_fsck.py:161` `def run(self)`
- `main` (function) `tools/minifs_fsck.py:173` `def main()`

## tools/minifs_saves.py
- `u16` (function) `tools/minifs_saves.py:53` `def u16(d, o)`
- `u32` (function) `tools/minifs_saves.py:57` `def u32(d, o)`
- `Image.__init__` (method) `tools/minifs_saves.py:64` `def __init__(self, fn, base)`
- `Image.close` (method) `tools/minifs_saves.py:72` `def close(self)`
- `Image.blk` (method) `tools/minifs_saves.py:75` `def blk(self, n)`
- `FS.__init__` (method) `tools/minifs_saves.py:86` `def __init__(self, img)`
- `FS.inode` (method) `tools/minifs_saves.py:95` `def inode(self, i)`
- `FS.is_dir` (method) `tools/minifs_saves.py:110` `def is_dir(self, st)`
- `FS.read_file` (method) `tools/minifs_saves.py:113` `def read_file(self, ino)`
- `FS.listdir` (method) `tools/minifs_saves.py:146` `def listdir(self, ino)`
- `FS.read_file_dir` (method) `tools/minifs_saves.py:165` `def read_file_dir(self, ino)`
- `FS.read_file_raw` (method) `tools/minifs_saves.py:173` `def read_file_raw(self, st)`
- `FS.resolve` (method) `tools/minifs_saves.py:197` `def resolve(self, path)`
- `valid_name` (function) `tools/minifs_saves.py:216` `def valid_name(nm)`
- `strict_name` (function) `tools/minifs_saves.py:224` `def strict_name(nm)`
- `find_partition_base` (function) `tools/minifs_saves.py:233` `def find_partition_base(fn)` -- Locate the MiniFS partition inside a host image file.
- `cmd_backup` (function) `tools/minifs_saves.py:271` `def cmd_backup(img_path, stage)`
- `walk` (function) `tools/minifs_saves.py:293` `def walk(dir_ino, rel)`
- `main` (function) `tools/minifs_saves.py:343` `def main(argv)`

## tools/minios_cli.py
Depends on: `kernel/select.c`
- `Client.__init__` (method) `tools/minios_cli.py:39` `def __init__(self)`
- `Client.request` (method) `tools/minios_cli.py:56` `def request(self, method, params)`
- `Client.tool` (method) `tools/minios_cli.py:77` `def tool(self, name, params)`
- `Client.close` (method) `tools/minios_cli.py:87` `def close(self)`
- `main` (function) `tools/minios_cli.py:100` `def main()`

## tools/minios_gui.py
Depends on: `kernel/select.c`
- `read_serial` (function) `tools/minios_gui.py:50` `def read_serial(master, timeout)`
- `QMP.__init__` (method) `tools/minios_gui.py:67` `def __init__(self, path)`
- `QMP.cmd` (method) `tools/minios_gui.py:79` `def cmd(self, obj)`
- `QMP.mouse` (method) `tools/minios_gui.py:98` `def mouse(self, dx, dy, click)`
- `QMP.key` (method) `tools/minios_gui.py:108` `def key(self, qcode, up)`
- `QMP.screendump` (method) `tools/minios_gui.py:114` `def screendump(self, path)`
- `main` (function) `tools/minios_gui.py:118` `def main()`

## tools/minios_hyper.py
- `RspCodec.encode` (method) `tools/minios_hyper.py:77` `def encode(payload)` -- Wrap raw payload bytes into a $...#cs frame.
- `RspCodec.decode` (method) `tools/minios_hyper.py:85` `def decode(frame)` -- Extract payload from a $...#cs frame, empty bytes on malformed.
- `QmpChannel.__init__` (method) `tools/minios_hyper.py:99` `def __init__(self, path)`
- `QmpChannel.raw` (method) `tools/minios_hyper.py:117` `def raw(self, obj)` -- Send one QMP object and return the raw reply bytes.
- `QmpChannel.screendump` (method) `tools/minios_hyper.py:121` `def screendump(self, path)` -- Ask QEMU to write the VGA frame to path.
- `QmpChannel.rel` (method) `tools/minios_hyper.py:126` `def rel(self, dx, dy)` -- Inject relative mouse motion.
- `QmpChannel.key` (method) `tools/minios_hyper.py:132` `def key(self, qcode)` -- Tap one qemu keycode down and up.
- `QmpChannel.status` (method) `tools/minios_hyper.py:141` `def status(self)` -- Query the VM run state.
- `QmpChannel.close` (method) `tools/minios_hyper.py:145` `def close(self)`
- `GdbChannel.__init__` (method) `tools/minios_hyper.py:155` `def __init__(self, port)`
- `GdbChannel.regs` (method) `tools/minios_hyper.py:181` `def regs(self)` -- Return raw g-packet bytes, empty on failure.
- `GdbChannel.read_mem` (method) `tools/minios_hyper.py:185` `def read_mem(self, addr, length)` -- Read length bytes at addr, None on failure or malformed reply.
- `GdbChannel.halt` (method) `tools/minios_hyper.py:195` `def halt(self)`
- `GdbChannel.cont` (method) `tools/minios_hyper.py:201` `def cont(self)`
- `GdbChannel.close` (method) `tools/minios_hyper.py:204` `def close(self)`
- `Guest.__init__` (method) `tools/minios_hyper.py:214` `def __init__(self, with_gdb)`
- `Guest.snapshot` (method) `tools/minios_hyper.py:276` `def snapshot(self)`
- `Guest.wait_for` (method) `tools/minios_hyper.py:280` `def wait_for(self, marker, timeout)`
- `Guest.send` (method) `tools/minios_hyper.py:288` `def send(self, line, settle)`
- `Guest.qmp_chan` (method) `tools/minios_hyper.py:298` `def qmp_chan(self)`
- `Guest.gdb_chan` (method) `tools/minios_hyper.py:303` `def gdb_chan(self)`
- `Guest.dump` (method) `tools/minios_hyper.py:308` `def dump(self, name)`
- `Guest.stop` (method) `tools/minios_hyper.py:314` `def stop(self)`
- `FrameDiff.mean_diff` (method) `tools/minios_hyper.py:343` `def mean_diff(a_path, b_path)` -- Mean absolute grey difference above the taskbar strip.
- `FrameDiff.cursor_positions` (method) `tools/minios_hyper.py:356` `def cursor_positions(shot_path)` -- Clustered arrow-template hit positions, static-safe.
- `FrameDiff.count_cursors` (method) `tools/minios_hyper.py:394` `def count_cursors(shot_path)` -- Clustered arrow-sprite count for one frame.
- `FrameDiff.moved_cursors` (method) `tools/minios_hyper.py:399` `def moved_cursors(before_path, after_path)` -- Hits in after with no neighbour in before, the live pointer.
- `HyperChecks.__init__` (method) `tools/minios_hyper.py:412` `def __init__(self, guest)`
- `HyperChecks.vga_idle` (method) `tools/minios_hyper.py:415` `def vga_idle(self)` -- Two idle frames must match, no unsolicited redraw or flicker.
- `HyperChecks.vga_cursor` (method) `tools/minios_hyper.py:427` `def vga_cursor(self)` -- One live pointer must move, static template hits are ignored.
- `HyperChecks.gfx_frames` (method) `tools/minios_hyper.py:439` `def gfx_frames(self)` -- The composited-frame counter must climb across a real present.
- `HyperChecks.pixel_oob` (method) `tools/minios_hyper.py:452` `def pixel_oob(self)` -- Out-of-range pixel probes must diagnose, never wrap or crash.
- `HyperChecks.sys_trace` (method) `tools/minios_hyper.py:465` `def sys_trace(self)` -- Verbose trace must show a named syscall for a real program.
- `run_selftest` (function) `tools/minios_hyper.py:491` `def run_selftest()` -- Host-only vectors for the packet codec and pixel math, no QEMU.
- `check` (function) `tools/minios_hyper.py:495` `def check(ok, msg)`
- `run_boot` (function) `tools/minios_hyper.py:523` `def run_boot(checks, extra_shell, interactive)` -- Boot the guest and run the requested scripted checks.
- `repl` (function) `tools/minios_hyper.py:561` `def repl(guest)` -- Tiny interactive loop joining shell, QMP and gdb reads.
- `main` (function) `tools/minios_hyper.py:591` `def main(argv)` -- Parse argv and dispatch to selftest, boot checks or repl.

## tools/mk_ui_font.py
- `rasterize` (function) `tools/mk_ui_font.py:34` `def rasterize(face_path, size, fixed)` -- Return (height, baseline, [(advance, rows)]) for Config.RANGES. fixed is a (width, height) every glyph gets, or None...
- `encode` (function) `tools/mk_ui_font.py:56` `def encode(height, baseline, glyphs)` -- Serialize the font: header, glyph table, coverage rows.
- `parse_cell` (function) `tools/mk_ui_font.py:69` `def parse_cell(text)` -- Read a WxH argument.
- `main` (function) `tools/mk_ui_font.py:77` `def main()`

## tools/mkcpyzip.py
- `build_zip` (function) `tools/mkcpyzip.py:22` `def build_zip(lib_dir, out_zip, skip)` -- Write out_zip with the Lib tree minus skip dirs; return file count.
- `main` (function) `tools/mkcpyzip.py:41` `def main()`

## tools/mkfs.minifs.py
- `roundup4` (function) `tools/mkfs.minifs.py:28` `def roundup4(v)`
- `div_round_up` (function) `tools/mkfs.minifs.py:31` `def div_round_up(n, d)`
- `crc16` (function) `tools/mkfs.minifs.py:34` `def crc16(data)`
- `crc32` (function) `tools/mkfs.minifs.py:42` `def crc32(data)`
- `count_free` (function) `tools/mkfs.minifs.py:50` `def count_free(bitmap, count)` -- Clear bits among the first count bits of bitmap: the superblock free counters must equal what the kernel allocator...
- `MiniFS.__init__` (method) `tools/mkfs.minifs.py:57` `def __init__(self, total_blocks)`
- `MiniFS.mark_inodes_used` (method) `tools/mkfs.minifs.py:80` `def mark_inodes_used(self, start, count)`
- `MiniFS.mark_blocks_used` (method) `tools/mkfs.minifs.py:84` `def mark_blocks_used(self, start, count)`
- `MiniFS.alloc_inode` (method) `tools/mkfs.minifs.py:88` `def alloc_inode(self)`
- `MiniFS.alloc_block` (method) `tools/mkfs.minifs.py:94` `def alloc_block(self)`
- `MiniFS.create_root` (method) `tools/mkfs.minifs.py:100` `def create_root(self)`
- `MiniFS.seal_inode` (method) `tools/mkfs.minifs.py:108` `def seal_inode(self, ino)` -- Store the inode checksum over its first 124 bytes; every mutation reseals, or the kernel rejects the inode on read.
- `MiniFS.create_inode` (method) `tools/mkfs.minifs.py:113` `def create_inode(self, mode, links)`
- `MiniFS.inode_set_size` (method) `tools/mkfs.minifs.py:120` `def inode_set_size(self, ino, size)`
- `MiniFS.inode_set_block` (method) `tools/mkfs.minifs.py:124` `def inode_set_block(self, ino, logblk, phys)`
- `MiniFS.add_dir_entry` (method) `tools/mkfs.minifs.py:154` `def add_dir_entry(self, dir_ino, name, child_ino, ftype)`
- `MiniFS.claim_name` (method) `tools/mkfs.minifs.py:192` `def claim_name(self, parent_ino, name, is_dir)` -- Record name in parent_ino.
- `MiniFS.write_file` (method) `tools/mkfs.minifs.py:205` `def write_file(self, parent_ino, name, data, mode)`
- `MiniFS.write_dir` (method) `tools/mkfs.minifs.py:224` `def write_dir(self, parent_ino, name)`
- `MiniFS.serialize` (method) `tools/mkfs.minifs.py:236` `def serialize(self)`
- `file_mode` (function) `tools/mkfs.minifs.py:280` `def file_mode(data)` -- Image mode for a packed file: ELF programs are executable.
- `write_sparse` (function) `tools/mkfs.minifs.py:292` `def write_sparse(output, image)` -- Write image to output, leaving all-zero chunks as holes in the file.
- `main` (function) `tools/mkfs.minifs.py:310` `def main()`
- `pack_tree` (function) `tools/mkfs.minifs.py:340` `def pack_tree(parent_ino, path, rel)`

## tools/mkpak1.py
- `main` (function) `tools/mkpak1.py:29` `def main()`

## tools/mkramdisk.py
- `read_fname_bytes` (function) `tools/mkramdisk.py:41` `def read_fname_bytes(kernel_h_path)` -- Parse RAMDISK_FNAME_LEN from headers/kernel.h; fail closed.
- `pack_name` (function) `tools/mkramdisk.py:64` `def pack_name(path, common)`
- `main` (function) `tools/mkramdisk.py:74` `def main()`

## tools/mkvocab.py
- `bytes_to_unicode` (function) `tools/mkvocab.py:18` `def bytes_to_unicode()` -- Reversible byte to unicode map used by the GPT-2 encoder.
- `main` (function) `tools/mkvocab.py:35` `def main(encoder_path, vocab_path)` -- Convert encoder.json to the VOCB binary vocabulary.

## tools/mutate.sh
- `usage` (function) `tools/mutate.sh:51`
- `restore_sources` (function) `tools/mutate.sh:145`
- `cleanup` (function) `tools/mutate.sh:152`
- `record` (function) `tools/mutate.sh:663`
- `find_index` (function) `tools/mutate.sh:669` -- Locate a mutant by name.

## tools/probe_compute_vga.py
- `main` (function) `tools/probe_compute_vga.py:22` `def main()`
- `send` (function) `tools/probe_compute_vga.py:55` `def send(line)`
- `poll` (function) `tools/probe_compute_vga.py:61` `def poll(timeout)`
- `qmp` (function) `tools/probe_compute_vga.py:88` `def qmp(obj)`
- `rel` (function) `tools/probe_compute_vga.py:97` `def rel(dx, dy)`
- `dump` (function) `tools/probe_compute_vga.py:104` `def dump(name)`

## tools/probe_minicraft.py
- `main` (function) `tools/probe_minicraft.py:34` `def main()`
- `send` (function) `tools/probe_minicraft.py:68` `def send(line)`
- `poll` (function) `tools/probe_minicraft.py:74` `def poll(timeout)`
- `grab` (function) `tools/probe_minicraft.py:85` `def grab(pat, timeout)`
- `qkey` (function) `tools/probe_minicraft.py:143` `def qkey(qcode, down)`
- `pos` (function) `tools/probe_minicraft.py:154` `def pos(tag)`

## tools/profile_guest.py
Depends on: `tools/test_gui_freedom.py`
- `Symbols.__init__` (method) `tools/profile_guest.py:59` `def __init__(self, path)`
- `Symbols.name` (method) `tools/profile_guest.py:66` `def name(self, address)`
- `Monitor.__init__` (method) `tools/profile_guest.py:74` `def __init__(self, path)`
- `Monitor.call` (method) `tools/profile_guest.py:81` `def call(self, command)`
- `Monitor.registers` (method) `tools/profile_guest.py:89` `def registers(self)`
- `drag` (function) `tools/profile_guest.py:95` `def drag(guest, stop)` -- Hold the terminal's title bar and move in circles.
- `typing` (function) `tools/profile_guest.py:107` `def typing(guest, stop)` -- Keys into the focused address bar, erased again as they come.
- `scroll` (function) `tools/profile_guest.py:114` `def scroll(guest, stop)` -- The wheel, a stretch down and a stretch up.
- `browser` (function) `tools/profile_guest.py:122` `def browser(guest)` -- Open FreeDom and point at its page.
- `title_bar` (function) `tools/profile_guest.py:131` `def title_bar(guest)` -- Put the pointer, which starts at the centre, on the terminal's title.
- `main` (function) `tools/profile_guest.py:139` `def main()`

## tools/qga_client.py
- `send_command` (function) `tools/qga_client.py:33` `def send_command(sock, cmd, args)`
- `read_reply` (function) `tools/qga_client.py:41` `def read_reply(sock, timeout)` -- Read one newline-terminated JSON object from the agent.
- `connect` (function) `tools/qga_client.py:57` `def connect(path)`
- `main` (function) `tools/qga_client.py:74` `def main(argv)`

## tools/repro_gui.py
Depends on: `kernel/select.c`
- `read_serial` (function) `tools/repro_gui.py:30` `def read_serial(master, timeout)`
- `QMP.__init__` (method) `tools/repro_gui.py:47` `def __init__(self, path)`
- `QMP.cmd` (method) `tools/repro_gui.py:59` `def cmd(self, obj)`
- `QMP.mouse` (method) `tools/repro_gui.py:78` `def mouse(self, dx, dy, left)`
- `QMP.key` (method) `tools/repro_gui.py:87` `def key(self, qcode, down)`
- `main` (function) `tools/repro_gui.py:92` `def main()`
- `send` (function) `tools/repro_gui.py:113` `def send(line)`
- `mouse_state` (function) `tools/repro_gui.py:118` `def mouse_state()`

## tools/sign_elf.py
- `sha512` (function) `tools/sign_elf.py:61` `def sha512(data)` -- One-shot SHA-512.
- `encodepoint_raw` (function) `tools/sign_elf.py:66` `def encodepoint_raw(x, y)` -- Encode affine (x, y) to 32 bytes.
- `edwards_add` (function) `tools/sign_elf.py:71` `def edwards_add(p, q)` -- Add two extended points, all math mod field_p.
- `scalarmult` (function) `tools/sign_elf.py:88` `def scalarmult(p, e)` -- Multiply extended point p by scalar e.
- `base_point` (function) `tools/sign_elf.py:99` `def base_point()` -- Recompute the base point from y = 4/5.
- `publickey` (function) `tools/sign_elf.py:112` `def publickey(seed)` -- Derive the 32-byte public key from a 32-byte seed.
- `sign_digest` (function) `tools/sign_elf.py:121` `def sign_digest(digest, seed)` -- Sign a 64-byte canonical digest, returning 64 signature bytes.
- `pad_to` (function) `tools/sign_elf.py:135` `def pad_to(blob, alignment)` -- Pad blob with zero bytes up to alignment.
- `parse_ehdr` (function) `tools/sign_elf.py:143` `def parse_ehdr(data)` -- Unpack the ELF header, raising ValueError when truncated.
- `parse_phdrs` (function) `tools/sign_elf.py:158` `def parse_phdrs(data, ehdr)` -- Unpack the program headers, raising ValueError when out of range.
- `canonical_digest` (function) `tools/sign_elf.py:172` `def canonical_digest(data, ehdr, phdrs)` -- Build the kernel-agreed digest: entry plus PT_LOAD segments.
- `find_note_slots` (function) `tools/sign_elf.py:199` `def find_note_slots(data, ehdr, phdrs)` -- Locate patchable signature slots, returning file offsets of descs.
- `find_section_slot` (function) `tools/sign_elf.py:222` `def find_section_slot(data, ehdr)` -- Locate the .note.minios.sign section descriptor, else -1.
- `append_section` (function) `tools/sign_elf.py:257` `def append_section(data, ehdr, desc)` -- Append a .note.minios.sign section, returning the new image.
- `pub_for_key` (function) `tools/sign_elf.py:305` `def pub_for_key(key_id)` -- Resolve the trusted public key for checking without secrets.
- `key_material` (function) `tools/sign_elf.py:321` `def key_material(key_id)` -- Resolve the signing seed and public key for a key id.
- `process` (function) `tools/sign_elf.py:341` `def process(path, key_id, check_only)` -- Sign or verify one file, returning (action, detail).
- `verify_external` (function) `tools/sign_elf.py:395` `def verify_external(sig, digest, pub)` -- Verify with PyNaCl when present, else the local fallback.
- `fallback_verify` (function) `tools/sign_elf.py:408` `def fallback_verify(sig, digest, pub)` -- Pure-python Ed25519 verify for hosts without PyNaCl.
- `decode_point` (function) `tools/sign_elf.py:429` `def decode_point(raw)` -- Decode a point encoding to extended coordinates.
- `points_equal` (function) `tools/sign_elf.py:447` `def points_equal(p, q)` -- Compare extended points by cross-multiplied coordinates.
- `main` (function) `tools/sign_elf.py:454` `def main(argv)` -- Drive signing or checking over files and directory walks.

## tools/syscall_gap.py
Depends on: `kernel/signal.c`
- `load_nr_table` (function) `tools/syscall_gap.py:104` `def load_nr_table()`
- `bucket_of` (function) `tools/syscall_gap.py:170` `def bucket_of(name)`
- `sha256` (function) `tools/syscall_gap.py:175` `def sha256(p)`
- `now` (function) `tools/syscall_gap.py:182` `def now()`
- `norm_name` (function) `tools/syscall_gap.py:192` `def norm_name(raw, nr2name)`
- `parse_trace` (function) `tools/syscall_gap.py:198` `def parse_trace(path, nr2name)`
- `load_commands` (function) `tools/syscall_gap.py:227` `def load_commands(path, target)`
- `run_traced` (function) `tools/syscall_gap.py:244` `def run_traced(cmd, args, outdir, nr2name)`
- `cmd_trace` (function) `tools/syscall_gap.py:286` `def cmd_trace(args)`
- `git_info` (function) `tools/syscall_gap.py:335` `def git_info(src)`
- `g` (function) `tools/syscall_gap.py:336` `def g()`
- `collect_source_files` (function) `tools/syscall_gap.py:342` `def collect_source_files(src)`
- `cmd_extract` (function) `tools/syscall_gap.py:353` `def cmd_extract(args)`
- `cmd_diff` (function) `tools/syscall_gap.py:450` `def cmd_diff(args)`
- `cmd_verify` (function) `tools/syscall_gap.py:542` `def cmd_verify(args)`
- `main` (function) `tools/syscall_gap.py:572` `def main()`
- `common` (function) `tools/syscall_gap.py:575` `def common(p, need_minios)`

## tools/update_sources.py
- `GitResult.ok` (method) `tools/update_sources.py:211` `def ok(self)`
- `Outcome.changed` (method) `tools/update_sources.py:228` `def changed(self)`
- `run_git` (function) `tools/update_sources.py:236` `def run_git(git, cwd)` -- Run git in a directory and capture its output.
- `git_out` (function) `tools/update_sources.py:253` `def git_out(git, cwd)` -- Run git and return stdout, or the empty string on failure.
- `head_sha` (function) `tools/update_sources.py:261` `def head_sha(git, path)` -- Return the checked-out revision, or the empty string.
- `short_sha` (function) `tools/update_sources.py:266` `def short_sha(sha)` -- Shorten a revision for display.
- `current_branch` (function) `tools/update_sources.py:271` `def current_branch(git, path)` -- Return the checked-out branch name, empty when detached.
- `is_dirty` (function) `tools/update_sources.py:276` `def is_dirty(git, path)` -- Report whether the worktree carries uncommitted changes.
- `is_shallow` (function) `tools/update_sources.py:281` `def is_shallow(git, path)` -- Report whether the checkout is a shallow clone.
- `resolve_path` (function) `tools/update_sources.py:286` `def resolve_path(directory)` -- Resolve a checkout directory against the repository root.
- `fetch_upstream` (function) `tools/update_sources.py:294` `def fetch_upstream(git, path, branch, shallow_depth)` -- Fetch the upstream branch, optionally with a bounded depth.
- `deepen_upstream` (function) `tools/update_sources.py:306` `def deepen_upstream(git, path, branch, commits)` -- Deepen a shallow checkout so a fast-forward becomes provable.
- `upstream_target` (function) `tools/update_sources.py:316` `def upstream_target(git, path, branch)` -- Return the revision the upstream branch points at.
- `ahead_behind` (function) `tools/update_sources.py:325` `def ahead_behind(git, path, branch)` -- Return the (ahead, behind) commit counts against the upstream branch.
- `fast_forward` (function) `tools/update_sources.py:339` `def fast_forward(git, path, target)` -- Merge an upstream revision, refusing anything but a fast-forward.
- `reconcile` (function) `tools/update_sources.py:344` `def reconcile(git, path, target, strategy)` -- Integrate an upstream revision into a branch that carries local commits.
- `abort_reconcile` (function) `tools/update_sources.py:351` `def abort_reconcile(git, path, strategy)` -- Undo a failed reconciliation so the checkout stays clean.
- `conflicted_files` (function) `tools/update_sources.py:359` `def conflicted_files(git, path)` -- List the files a failed reconciliation left unmerged.
- `update_submodules` (function) `tools/update_sources.py:365` `def update_submodules(git, path, submodules)` -- Initialize and refresh the submodules of a checkout.
- `handle_tracked` (function) `tools/update_sources.py:375` `def handle_tracked(git, repo, path, dry_run, fetch_enabled, strategy)` -- Bring a tracked checkout to the upstream tip, keeping local commits.
- `handle_pinned` (function) `tools/update_sources.py:446` `def handle_pinned(git, repo, path, dry_run, fetch_enabled)` -- Hold a checkout at the release tag it is pinned to.
- `handle_repo` (function) `tools/update_sources.py:493` `def handle_repo(git, repo, directory, dry_run, fetch_enabled, strategy)` -- Dispatch one checkout to the handler its mode asks for.
- `write_snapshot` (function) `tools/update_sources.py:513` `def write_snapshot(path, outcomes)` -- Record the pre-update revision of every checkout that moved.
- `rollback` (function) `tools/update_sources.py:535` `def rollback(git, snapshot_path, directories)` -- Restore the revisions recorded by the last update.
- `print_status` (function) `tools/update_sources.py:572` `def print_status(git, selected, directories)` -- Print the revision of every managed checkout.
- `print_outcome` (function) `tools/update_sources.py:594` `def print_outcome(outcome)` -- Print one checkout result.
- `select_repos` (function) `tools/update_sources.py:599` `def select_repos(names)` -- Resolve the requested repository names, failing on unknown ones.
- `parse_overrides` (function) `tools/update_sources.py:614` `def parse_overrides(pairs)` -- Split the --repo overrides into directory and URL maps.
- `main` (function) `tools/update_sources.py:634` `def main(argv)` -- Run the updater and report what happened.

## tools/wl_scoped.sh
- `say` (function) `tools/wl_scoped.sh:8`
- `die` (function) `tools/wl_scoped.sh:9`
- `mut` (function) `tools/wl_scoped.sh:77`
- `mutm` (function) `tools/wl_scoped.sh:84`


Next: [API_p27.md](API_p27.md)
