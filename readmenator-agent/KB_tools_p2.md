# Subsystem: tools (page 2 of 3)
Previous: [KB_tools.md](KB_tools.md)

## tools/make_usb.sh
- Doc: Build the MiniOS bootable USB image and optionally write it to a device.
- Layer: utility
- Language: sh
- Symbols:
  - `usage` (function, line 40)
  - `wizard` (function, line 56)

## tools/mbr_table.py
- Doc: write the four primary entries of a disk image's MBR.
- Layer: utility
- Language: py
- Symbols:
  - `Config` (class, line 20) `class Config`
  - `parse` (function, line 33) `def parse(text)`
  - `check_layout` (function, line 44) `def check_layout(entries, total)`
  - `write_table` (function, line 55) `def write_table(path, entries)`
  - `main` (function, line 74) `def main(argv)`

## tools/minifs_dump.py
- Doc: Dump/inspect a MiniFS filesystem image.
- Layer: utility
- Language: py
- Symbols:
  - `u16` (function, line 13) `def u16(d, o)`
  - `u32` (function, line 14) `def u32(d, o)`
  - `mode_str` (function, line 16) `def mode_str(m)`
  - `FS` (class, line 25) `class FS`
  - `main` (function, line 106) `def main()`
  - `__init__` (method, line 26) `def __init__(self, fn)`
  - `blk` (method, line 29) `def blk(self, n)`
  - `_sb` (method, line 30) `def _sb(self)`
  - `inode` (method, line 38) `def inode(self, i)`
  - `read` (method, line 48) `def read(self, ino)`
  - `resolve` (method, line 68) `def resolve(self, path)`
  - `ls` (method, line 87) `def ls(self, ino, prefix)`

## tools/minifs_fsck.py
- Doc: Check MiniFS filesystem consistency.
- Layer: utility
- Language: py
- Symbols:
  - `u16` (function, line 13) `def u16(d, o)`
  - `u32` (function, line 14) `def u32(d, o)`
  - `crc32` (function, line 15) `def crc32(data)`
  - `FSCK` (class, line 23) `class FSCK`
  - `main` (function, line 173) `def main()`
  - `__init__` (method, line 24) `def __init__(self, fn)`
  - `_find_base` (method, line 31) `def _find_base(self)`
  - `blk` (method, line 49) `def blk(self, n)`
  - `_sb` (method, line 52) `def _sb(self)`
  - `inode` (method, line 58) `def inode(self, i)`
  - `inode_crc_ok` (method, line 65) `def inode_crc_ok(self, i)`
  - `read` (method, line 71) `def read(self, ino)`
  - `err` (method, line 86) `def err(self, msg)`
  - `mark_block` (method, line 88) `def mark_block(self, n)`
  - `scan_inode` (method, line 93) `def scan_inode(self, i)`
  - `scan_dir` (method, line 105) `def scan_dir(self, ino)`
  - `bitmap_free` (method, line 137) `def bitmap_free(self, start, count)`
  - `check_counters` (method, line 146) `def check_counters(self)`
  - `run` (method, line 161) `def run(self)`

## tools/minifs_saves.py
- Doc: preserve the guest's saves/ dir across image rebuilds.
- Layer: utility
- Language: py
- Symbols:
  - `u16` (function, line 53) `def u16(d, o)`
  - `u32` (function, line 57) `def u32(d, o)`
  - `Image` (class, line 61) `class Image`
  - `FS` (class, line 85) `class FS`
  - `valid_name` (function, line 216) `def valid_name(nm)`
  - `strict_name` (function, line 224) `def strict_name(nm)`
  - `find_partition_base` (function, line 233) `def find_partition_base(fn)`
  - `cmd_backup` (function, line 271) `def cmd_backup(img_path, stage)`
  - `main` (function, line 343) `def main(argv)`
  - `__init__` (method, line 64) `def __init__(self, fn, base)`
  - `close` (method, line 72) `def close(self)`
  - `blk` (method, line 75) `def blk(self, n)`
  - `__init__` (method, line 86) `def __init__(self, img)`
  - `inode` (method, line 95) `def inode(self, i)`
  - `is_dir` (method, line 110) `def is_dir(self, st)`
  - `read_file` (method, line 113) `def read_file(self, ino)`
  - `listdir` (method, line 146) `def listdir(self, ino)`
  - `read_file_dir` (method, line 165) `def read_file_dir(self, ino)`
  - `read_file_raw` (method, line 173) `def read_file_raw(self, st)`
  - `resolve` (method, line 197) `def resolve(self, path)`
  - `walk` (function, line 293) `def walk(dir_ino, rel)`

## tools/minios_cli.py
- Doc: — drive MiniOS through the MCP bridge, not by hand.
- Layer: utility
- Language: py
- Symbols:
  - `Client` (class, line 38) `class Client`
  - `main` (function, line 100) `def main()`
  - `__init__` (method, line 39) `def __init__(self)`
  - `request` (method, line 56) `def request(self, method, params)`
  - `tool` (method, line 77) `def tool(self, name, params)`
  - `close` (method, line 87) `def close(self)`
- Depends on: `kernel/select.c`

## tools/minios_gui.py
- Doc: — inject VGA-mode input and capture the framebuffer.
- Layer: utility
- Language: py
- Symbols:
  - `read_serial` (function, line 50) `def read_serial(master, timeout)`
  - `QMP` (class, line 66) `class QMP`
  - `main` (function, line 118) `def main()`
  - `__init__` (method, line 67) `def __init__(self, path)`
  - `cmd` (method, line 79) `def cmd(self, obj)`
  - `_recv` (method, line 83) `def _recv(self)`
  - `mouse` (method, line 98) `def mouse(self, dx, dy, click)`
  - `key` (method, line 108) `def key(self, qcode, up)`
  - `screendump` (method, line 114) `def screendump(self, path)`
- Depends on: `kernel/select.c`

## tools/minios_hyper.py
- Doc: host-side ring-minus-one debugger for MiniOS.
- Layer: utility
- Language: py
- Symbols:
  - `HyperConfig` (class, line 50) `class HyperConfig`
  - `RspCodec` (class, line 73) `class RspCodec`
  - `QmpChannel` (class, line 96) `class QmpChannel`
  - `GdbChannel` (class, line 152) `class GdbChannel`
  - `Guest` (class, line 211) `class Guest`
  - `FrameDiff` (class, line 339) `class FrameDiff`
  - `HyperChecks` (class, line 409) `class HyperChecks`
  - `run_selftest` (function, line 491) `def run_selftest()`
  - `run_boot` (function, line 523) `def run_boot(checks, extra_shell, interactive)`
  - `repl` (function, line 561) `def repl(guest)`
  - `main` (function, line 591) `def main(argv)`
  - `encode` (method, line 77) `def encode(payload)`
  - `decode` (method, line 85) `def decode(frame)`
  - `__init__` (method, line 99) `def __init__(self, path)`
  - `_roundtrip` (method, line 109) `def _roundtrip(self, obj)`
  - `raw` (method, line 117) `def raw(self, obj)`
  - `screendump` (method, line 121) `def screendump(self, path)`
  - `rel` (method, line 126) `def rel(self, dx, dy)`
  - `key` (method, line 132) `def key(self, qcode)`
  - `status` (method, line 141) `def status(self)`
  - `close` (method, line 145) `def close(self)`
  - `__init__` (method, line 155) `def __init__(self, port)`
  - `_drain` (method, line 162) `def _drain(self)`
  - `_cmd` (method, line 168) `def _cmd(self, payload)`
  - `regs` (method, line 181) `def regs(self)`
  - `read_mem` (method, line 185) `def read_mem(self, addr, length)`
  - `halt` (method, line 195) `def halt(self)`
  - `cont` (method, line 201) `def cont(self)`
  - `close` (method, line 204) `def close(self)`
  - `__init__` (method, line 214) `def __init__(self, with_gdb)`
  - `_ser` (method, line 248) `def _ser(self)`
  - `_reader` (method, line 260) `def _reader(self)`
  - `snapshot` (method, line 276) `def snapshot(self)`
  - `wait_for` (method, line 280) `def wait_for(self, marker, timeout)`
  - `send` (method, line 288) `def send(self, line, settle)`
  - `qmp_chan` (method, line 298) `def qmp_chan(self)`
  - `gdb_chan` (method, line 303) `def gdb_chan(self)`
  - `dump` (method, line 308) `def dump(self, name)`
  - `stop` (method, line 314) `def stop(self)`
  - `mean_diff` (method, line 343) `def mean_diff(a_path, b_path)`
  - `cursor_positions` (method, line 356) `def cursor_positions(shot_path)`
  - `count_cursors` (method, line 394) `def count_cursors(shot_path)`
  - `moved_cursors` (method, line 399) `def moved_cursors(before_path, after_path)`
  - `__init__` (method, line 412) `def __init__(self, guest)`
  - `vga_idle` (method, line 415) `def vga_idle(self)`
  - `vga_cursor` (method, line 427) `def vga_cursor(self)`
  - `gfx_frames` (method, line 439) `def gfx_frames(self)`
  - `pixel_oob` (method, line 452) `def pixel_oob(self)`
  - `sys_trace` (method, line 465) `def sys_trace(self)`
  - `_last_frames` (method, line 476) `def _last_frames(self)`
  - `check` (function, line 495) `def check(ok, msg)`

## tools/mk_ui_font.py
- Doc: bake a TrueType face into the desktop's UI font file.
- Layer: presentation
- Language: py
- Symbols:
  - `Config` (class, line 23) `class Config`
  - `rasterize` (function, line 34) `def rasterize(face_path, size, fixed)`
  - `encode` (function, line 56) `def encode(height, baseline, glyphs)`
  - `parse_cell` (function, line 69) `def parse_cell(text)`
  - `main` (function, line 77) `def main()`

## tools/mkcpyzip.py
- Doc: pack a CPython Lib tree into a zipimport stdlib.
- Layer: utility
- Language: py
- Symbols:
  - `build_zip` (function, line 22) `def build_zip(lib_dir, out_zip, skip)`
  - `main` (function, line 41) `def main()`

## tools/mkfs.minifs.py
- Doc: Create a MiniFS filesystem image for MiniOS.
- Layer: utility
- Language: py
- Symbols:
  - `roundup4` (function, line 28) `def roundup4(v)`
  - `div_round_up` (function, line 31) `def div_round_up(n, d)`
  - `crc16` (function, line 34) `def crc16(data)`
  - `crc32` (function, line 42) `def crc32(data)`
  - `count_free` (function, line 50) `def count_free(bitmap, count)`
  - `MiniFS` (class, line 56) `class MiniFS`
  - `file_mode` (function, line 280) `def file_mode(data)`
  - `write_sparse` (function, line 292) `def write_sparse(output, image)`
  - `main` (function, line 310) `def main()`
  - `__init__` (method, line 57) `def __init__(self, total_blocks)`
  - `mark_inodes_used` (method, line 80) `def mark_inodes_used(self, start, count)`
  - `mark_blocks_used` (method, line 84) `def mark_blocks_used(self, start, count)`
  - `alloc_inode` (method, line 88) `def alloc_inode(self)`
  - `alloc_block` (method, line 94) `def alloc_block(self)`
  - `create_root` (method, line 100) `def create_root(self)`
  - `seal_inode` (method, line 108) `def seal_inode(self, ino)`
  - `create_inode` (method, line 113) `def create_inode(self, mode, links)`
  - `inode_set_size` (method, line 120) `def inode_set_size(self, ino, size)`
  - `inode_set_block` (method, line 124) `def inode_set_block(self, ino, logblk, phys)`
  - `add_dir_entry` (method, line 154) `def add_dir_entry(self, dir_ino, name, child_ino, ftype)`
  - `claim_name` (method, line 192) `def claim_name(self, parent_ino, name, is_dir)`
  - `write_file` (method, line 205) `def write_file(self, parent_ino, name, data, mode)`
  - `write_dir` (method, line 224) `def write_dir(self, parent_ino, name)`
  - `serialize` (method, line 236) `def serialize(self)`
  - `pack_tree` (function, line 340) `def pack_tree(parent_ino, path, rel)`

## tools/mkpak1.py
- Doc: Build baseq2/pak1.pak carrying the player model.
- Layer: utility
- Language: py
- Symbols:
  - `main` (function, line 29) `def main()`

## tools/mkramdisk.py
- Doc: Build a MiniOS ramdisk image from files in a directory tree.
- Layer: utility
- Language: py
- Symbols:
  - `read_fname_bytes` (function, line 41) `def read_fname_bytes(kernel_h_path)`
  - `pack_name` (function, line 64) `def pack_name(path, common)`
  - `main` (function, line 74) `def main()`

## tools/mkroots.sh
- Doc: regenerate tls_roots.h from the DER files in tls_roots_src/.
- Layer: utility
- Language: sh

## tools/mkvocab.py
- Doc: Build progs/topogpt3/vocab.bin from the GPT-2 encoder.json.
- Layer: utility
- Language: py
- Symbols:
  - `bytes_to_unicode` (function, line 18) `def bytes_to_unicode()`
  - `main` (function, line 35) `def main(encoder_path, vocab_path)`

## tools/mutate.sh
- Doc: Mutation testing for MiniOS.
- Layer: utility
- Language: sh
- Symbols:
  - `usage` (function, line 51)
  - `restore_sources` (function, line 145)
  - `cleanup` (function, line 152)
  - `record` (function, line 663)
  - `find_index` (function, line 669)

## tools/probe_compute_vga.py
- Doc: Docstring: VGA liveness probe during CPU-bound ring-3 compute.
- Layer: utility
- Language: py
- Symbols:
  - `main` (function, line 22) `def main()`
  - `send` (function, line 55) `def send(line)`
  - `poll` (function, line 61) `def poll(timeout)`
  - `qmp` (function, line 88) `def qmp(obj)`
  - `rel` (function, line 97) `def rel(dx, dy)`
  - `dump` (function, line 104) `def dump(name)`

## tools/probe_minicraft.py
- Doc: numeric minicraft probe without any PNG.
- Layer: utility
- Language: py
- Symbols:
  - `main` (function, line 34) `def main()`
  - `send` (function, line 68) `def send(line)`
  - `poll` (function, line 74) `def poll(timeout)`
  - `grab` (function, line 85) `def grab(pat, timeout)`
  - `qkey` (function, line 143) `def qkey(qcode, down)`
  - `pos` (function, line 154) `def pos(tag)`

## tools/profile_guest.py
- Doc: where the kernel spends its time, by sampling a guest.
- Layer: utility
- Language: py
- Symbols:
  - `Config` (class, line 40) `class Config`
  - `Symbols` (class, line 56) `class Symbols`
  - `Monitor` (class, line 71) `class Monitor`
  - `drag` (function, line 95) `def drag(guest, stop)`
  - `typing` (function, line 107) `def typing(guest, stop)`
  - `scroll` (function, line 114) `def scroll(guest, stop)`
  - `browser` (function, line 122) `def browser(guest)`
  - `title_bar` (function, line 131) `def title_bar(guest)`
  - `main` (function, line 139) `def main()`
  - `__init__` (method, line 59) `def __init__(self, path)`
  - `name` (method, line 66) `def name(self, address)`
  - `__init__` (method, line 74) `def __init__(self, path)`
  - `call` (method, line 81) `def call(self, command)`
  - `registers` (method, line 89) `def registers(self)`
- Depends on: `tools/test_gui_freedom.py`

## tools/qga_client.py
- Doc: Minimal QEMU guest agent client for MiniOS.
- Layer: infrastructure
- Language: py
- Symbols:
  - `send_command` (function, line 33) `def send_command(sock, cmd, args)`
  - `read_reply` (function, line 41) `def read_reply(sock, timeout)`
  - `connect` (function, line 57) `def connect(path)`
  - `main` (function, line 74) `def main(argv)`

## tools/qga_test.sh
- Doc: Quick standalone smoke test for the QEMU guest agent: boots os.img once with the agent socket...
- Layer: testing
- Language: sh
- Symbols:
  - `cleanup` (function, line 25)
  - `check` (function, line 31)
  - `expect_in` (function, line 43)

## tools/repro_gui.py
- Doc: — reproduce the VGA/mouse state bug after ring-3 programs.
- Layer: utility
- Language: py
- Symbols:
  - `read_serial` (function, line 30) `def read_serial(master, timeout)`
  - `QMP` (class, line 46) `class QMP`
  - `main` (function, line 92) `def main()`
  - `__init__` (method, line 47) `def __init__(self, path)`
  - `cmd` (method, line 59) `def cmd(self, obj)`
  - `_recv` (method, line 63) `def _recv(self)`
  - `mouse` (method, line 78) `def mouse(self, dx, dy, left)`
  - `key` (method, line 87) `def key(self, qcode, down)`
  - `send` (function, line 113) `def send(line)`
  - `mouse_state` (function, line 118) `def mouse_state()`
- Depends on: `kernel/select.c`

## tools/sign_elf.py
- Doc: Sign MiniOS user binaries with Ed25519 (development key). .
- Layer: utility
- Language: py
- Symbols:
  - `Config` (class, line 31) `class Config`
  - `sha512` (function, line 61) `def sha512(data)`
  - `encodepoint_raw` (function, line 66) `def encodepoint_raw(x, y)`
  - `edwards_add` (function, line 71) `def edwards_add(p, q)`
  - `scalarmult` (function, line 88) `def scalarmult(p, e)`
  - `base_point` (function, line 99) `def base_point()`
  - `publickey` (function, line 112) `def publickey(seed)`
  - `sign_digest` (function, line 121) `def sign_digest(digest, seed)`
  - `pad_to` (function, line 135) `def pad_to(blob, alignment)`
  - `parse_ehdr` (function, line 143) `def parse_ehdr(data)`
  - `parse_phdrs` (function, line 158) `def parse_phdrs(data, ehdr)`
  - `canonical_digest` (function, line 172) `def canonical_digest(data, ehdr, phdrs)`
  - `find_note_slots` (function, line 199) `def find_note_slots(data, ehdr, phdrs)`
  - `find_section_slot` (function, line 222) `def find_section_slot(data, ehdr)`
  - `append_section` (function, line 257) `def append_section(data, ehdr, desc)`
  - `pub_for_key` (function, line 305) `def pub_for_key(key_id)`
  - `key_material` (function, line 321) `def key_material(key_id)`
  - `process` (function, line 341) `def process(path, key_id, check_only)`
  - `verify_external` (function, line 395) `def verify_external(sig, digest, pub)`
  - `fallback_verify` (function, line 408) `def fallback_verify(sig, digest, pub)`
  - `decode_point` (function, line 429) `def decode_point(raw)`
  - `points_equal` (function, line 447) `def points_equal(p, q)`
  - `main` (function, line 454) `def main(argv)`

## tools/syscall_gap.py
- Doc: — LazyOwn <-> miniOS ABI gap meter (fase 0 del pendrive).
- Layer: utility
- Language: py
- Symbols:
  - `Config` (class, line 21) `class Config`
  - `load_nr_table` (function, line 104) `def load_nr_table()`
  - `bucket_of` (function, line 170) `def bucket_of(name)`
  - `sha256` (function, line 175) `def sha256(p)`
  - `now` (function, line 182) `def now()`
  - `norm_name` (function, line 192) `def norm_name(raw, nr2name)`
  - `parse_trace` (function, line 198) `def parse_trace(path, nr2name)`
  - `load_commands` (function, line 227) `def load_commands(path, target)`
  - `run_traced` (function, line 244) `def run_traced(cmd, args, outdir, nr2name)`
  - `cmd_trace` (function, line 286) `def cmd_trace(args)`
  - `git_info` (function, line 335) `def git_info(src)`
  - `collect_source_files` (function, line 342) `def collect_source_files(src)`
  - `cmd_extract` (function, line 353) `def cmd_extract(args)`
  - `cmd_diff` (function, line 450) `def cmd_diff(args)`
  - `cmd_verify` (function, line 542) `def cmd_verify(args)`
  - `main` (function, line 572) `def main()`
  - `g` (function, line 336) `def g()`
  - `common` (function, line 575) `def common(p, need_minios)`
- Depends on: `kernel/signal.c`

## tools/test_bdd.sh
- Doc: BDD suite for MiniOS: boots the disk image in QEMU and drives the shell over the serial console...
- Layer: testing
- Language: sh
- Symbols:
  - `should_run` (function, line 35)
  - `wait_for` (function, line 44)
  - `cleanup_stale_qemu` (function, line 53)
  - `scenario` (function, line 66)
  - `scenario_smp` (function, line 89)
  - `expect` (function, line 113)
  - `expect_min` (function, line 136)
  - `expect_count` (function, line 161)
  - `expect_exited` (function, line 187)
  - `refute` (function, line 205)
  - `scenario_uefi` (function, line 230)
  - `usb_stick_ready` (function, line 848)
  - `hybrid_boot` (function, line 1372)
  - `http_server_start` (function, line 1960)
  - `http_server_stop` (function, line 1967)
  - `http_fixture_start` (function, line 1972)
  - `http_fixture_stop` (function, line 1979)
  - `net_fixture_start` (function, line 1984)
  - `net_fixture_stop` (function, line 1991)

## tools/test_bx3d.py
- Doc: host tests for the BX3D codec and tile-map generator.
- Layer: testing
- Language: py
- Symbols:
  - `CodecTests` (class, line 23) `class CodecTests(TestCase)`
  - `TileGenTests` (class, line 66) `class TileGenTests(TestCase)`
  - `test_selftest` (method, line 24) `def test_selftest(self)`
  - `test_flat_colour_palette_is_finite` (method, line 27) `def test_flat_colour_palette_is_finite(self)`
  - `test_v2_4x4_cell_roundtrip` (method, line 37) `def test_v2_4x4_cell_roundtrip(self)`
  - `test_gradient_roundtrip` (method, line 51) `def test_gradient_roundtrip(self)`
  - `test_all_presets_validate` (method, line 67) `def test_all_presets_validate(self)`
  - `test_validator_rejects_bad_maps` (method, line 71) `def test_validator_rejects_bad_maps(self)`
  - `test_random_levels_validate_deterministically` (method, line 77) `def test_random_levels_validate_deterministically(self)`
  - `test_render_and_pack_metadata` (method, line 83) `def test_render_and_pack_metadata(self)`
  - `test_shipped_level_pack_metadata` (method, line 100) `def test_shipped_level_pack_metadata(self)`
  - `test_bobmap_visibility_table` (method, line 111) `def test_bobmap_visibility_table(self)`
  - `test_shipped_engine_packs_header` (method, line 121) `def test_shipped_engine_packs_header(self)`
- Depends on: `tools/bx3d_pack.py`, `tools/bx3d_tilegen.py`

## tools/test_call_align.py
- Doc: verify stack alignment at call sites, both parities.
- Layer: testing
- Language: py
- Symbols:
  - `AlignConfig` (class, line 24) `class AlignConfig`
  - `find_minigcc` (function, line 59) `def find_minigcc(explicit)`
  - `run` (function, line 74) `def run(argv)`
  - `main` (function, line 79) `def main(argv)`

## tools/test_codecs.sh
- Doc: exercise the lzss/lz4/aes command-pair tools inside the OS.
- Layer: testing
- Language: sh

## tools/test_gui_bx3d.py
- Doc: drive the BX3D CVM games through QMP as a player.
- Layer: testing
- Language: py
- Symbols:
  - `Config` (class, line 31) `class Config`
  - `Guest` (class, line 62) `class Guest`
  - `Checks` (class, line 203) `class Checks`
  - `play_game` (function, line 215) `def play_game(guest, checks, name, marker, move_key, quit_key)`
  - `main` (function, line 241) `def main()`
  - `__init__` (method, line 65) `def __init__(self, tcg)`
  - `_connect` (method, line 96) `def _connect(self, path)`
  - `_qmp_recv_idle` (method, line 106) `def _qmp_recv_idle(self)`
  - `_qmp` (method, line 112) `def _qmp(self, obj)`
  - `drain` (method, line 130) `def drain(self, timeout)`
  - `wait` (method, line 141) `def wait(self, marker, timeout)`
  - `send` (method, line 152) `def send(self, line)`
  - `key` (method, line 157) `def key(self, qcode, down)`
  - `tap` (method, line 164) `def tap(self, qcode)`
  - `type_text` (method, line 168) `def type_text(self, text)`
  - `shot` (method, line 172) `def shot(self)`
  - `close` (method, line 182) `def close(self)`
  - `__init__` (method, line 206) `def __init__(self)`
  - `note` (method, line 209) `def note(self, ok, message)`


Next: [KB_tools_p3.md](KB_tools_p3.md)
