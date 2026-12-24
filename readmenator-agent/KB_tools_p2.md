# Subsystem: tools (page 2 of 3)
Previous: [KB_tools.md](KB_tools.md)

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
  - `record` (function, line 646)
  - `find_index` (function, line 652)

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

## tools/test_arm64.py
- Doc: boots arm64.img on QEMU virt and checks the port.
- Layer: testing
- Language: py
- Symbols:
  - `Config` (class, line 27) `class Config`
  - `Guest` (class, line 59) `class Guest`
  - `Suite` (class, line 113) `class Suite`
  - `main` (function, line 259) `def main()`
  - `__init__` (method, line 62) `def __init__(self, extra)`
  - `_read` (method, line 75) `def _read(self)`
  - `text` (method, line 79) `def text(self, since)`
  - `wait_prompt` (method, line 83) `def wait_prompt(self, since, timeout)`
  - `raw` (method, line 95) `def raw(self, data)`
  - `run` (method, line 100) `def run(self, line)`
  - `stop` (method, line 106) `def stop(self)`
  - `__init__` (method, line 116) `def __init__(self)`
  - `check` (method, line 119) `def check(self, ok, what, detail)`
  - `heap_kb` (method, line 128) `def heap_kb(guest)`
  - `several` (method, line 133) `def several(self, guest)`
  - `browser` (method, line 159) `def browser(self, guest)`
  - `processes` (method, line 171) `def processes(self, guest)`
  - `machine` (method, line 199) `def machine(self, name, extra)`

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
  - `usb_stick_ready` (function, line 781)
  - `hybrid_boot` (function, line 1305)
  - `http_server_start` (function, line 1891)
  - `http_server_stop` (function, line 1898)
  - `http_fixture_start` (function, line 1903)
  - `http_fixture_stop` (function, line 1910)
  - `net_fixture_start` (function, line 1915)
  - `net_fixture_stop` (function, line 1922)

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

## tools/test_gui_fashion.py
- Doc: GUI proof for the cursor/flicker/quit fixes.
- Layer: testing
- Language: py
- Symbols:
  - `note` (function, line 39) `def note(ok, msg)`
  - `Guest` (class, line 45) `class Guest`
  - `meandiff` (function, line 190) `def meandiff(a_path, b_path)`
  - `count_arrows` (function, line 206) `def count_arrows(shot_path)`
  - `main` (function, line 239) `def main()`
  - `__init__` (method, line 46) `def __init__(self)`
  - `_ser` (method, line 70) `def _ser(self)`
  - `_reader` (method, line 82) `def _reader(self)`
  - `snapshot` (method, line 98) `def snapshot(self)`
  - `wait_prompt` (method, line 102) `def wait_prompt(self, timeout)`
  - `wait_for` (method, line 110) `def wait_for(self, marker, timeout)`
  - `send` (method, line 118) `def send(self, line, settle)`
  - `qmp_cmd` (method, line 128) `def qmp_cmd(self, obj)`
  - `_qmp` (method, line 141) `def _qmp(self, obj)`
  - `key` (method, line 149) `def key(self, qcode, down, up)`
  - `rel` (method, line 161) `def rel(self, dx, dy)`
  - `dump` (method, line 168) `def dump(self, name)`
  - `stop` (method, line 175) `def stop(self)`

## tools/test_gui_freedom.py
- Doc: GUI proof that freedom-gui takes real input.
- Layer: testing
- Language: py
- Symbols:
  - `Config` (class, line 46) `class Config`
  - `note` (function, line 96) `def note(ok, msg)`
  - `Guest` (class, line 103) `class Guest`
  - `region_diff` (function, line 254) `def region_diff(a_path, b_path, box)`
  - `content_origin` (function, line 262) `def content_origin(listing)`
  - `changed_pixels` (function, line 271) `def changed_pixels(a_path, b_path, box)`
  - `around` (function, line 281) `def around(point)`
  - `walk` (function, line 287) `def walk(g, delta)`
  - `foreground_phase` (function, line 298) `def foreground_phase(g)`
  - `surface_size` (function, line 330) `def surface_size(text)`
  - `resolve` (function, line 336) `def resolve(width, x, edge)`
  - `screen_box` (function, line 341) `def screen_box(origin, width, box)`
  - `move_to` (function, line 348) `def move_to(g, frame_size, target)`
  - `fb_move` (function, line 354) `def fb_move(g, pos, target)`
  - `main` (function, line 361) `def main()`
  - `__init__` (method, line 106) `def __init__(self, work)`
  - `_connect` (method, line 130) `def _connect(self, path)`
  - `_serial` (method, line 139) `def _serial(self)`
  - `_reader` (method, line 144) `def _reader(self)`
  - `snapshot` (method, line 155) `def snapshot(self)`
  - `wait_for` (method, line 159) `def wait_for(self, text, timeout, since)`
  - `send` (method, line 168) `def send(self, line, settle)`
  - `qmp_cmd` (method, line 179) `def qmp_cmd(self, obj)`
  - `_qmp` (method, line 186) `def _qmp(self, obj)`
  - `keys` (method, line 194) `def keys(self, events)`
  - `tap` (method, line 202) `def tap(self, qcode)`
  - `chord` (method, line 205) `def chord(self, mod, qcode)`
  - `rel` (method, line 208) `def rel(self, dx, dy)`
  - `button` (method, line 213) `def button(self, down)`
  - `wheel` (method, line 219) `def wheel(self, up)`
  - `dump` (method, line 229) `def dump(self, name)`
  - `stop` (method, line 235) `def stop(self)`

## tools/test_gui_gfxview.py
- Doc: pixel + serial proof of the graphics view contract.
- Layer: testing
- Language: py
- Symbols:
  - `Config` (class, line 39) `class Config`
  - `note` (function, line 56) `def note(ok, msg)`
  - `last_line` (function, line 63) `def last_line(g, prefix)`
  - `gfx_row` (function, line 73) `def gfx_row(g)`
  - `dark_share` (function, line 85) `def dark_share(img, box)`
  - `wait_frames` (function, line 95) `def wait_frames(g, want)`
  - `main` (function, line 110) `def main()`
- Depends on: `tools/test_gui_wm.py`

## tools/test_gui_icon_cwd.py
- Doc: GUI proof that dock launches ignore shell cwd.
- Layer: testing
- Language: py
- Symbols:
  - `note` (function, line 36) `def note(ok, msg)`
  - `Guest` (class, line 42) `class Guest`
  - `find_icon` (function, line 180) `def find_icon(shot_path, icon_path)`
  - `walk` (function, line 213) `def walk(g, tx, ty, fw, fh)`
  - `main` (function, line 228) `def main()`
  - `__init__` (method, line 43) `def __init__(self)`
  - `_ser` (method, line 67) `def _ser(self)`
  - `_reader` (method, line 79) `def _reader(self)`
  - `snapshot` (method, line 95) `def snapshot(self)`
  - `wait_prompt` (method, line 99) `def wait_prompt(self, timeout)`
  - `send` (method, line 107) `def send(self, line, settle)`
  - `qmp_cmd` (method, line 117) `def qmp_cmd(self, obj)`
  - `_qmp` (method, line 130) `def _qmp(self, obj)`
  - `rel` (method, line 138) `def rel(self, dx, dy)`
  - `click` (method, line 145) `def click(self)`
  - `dump` (method, line 155) `def dump(self, name)`
  - `stop` (method, line 162) `def stop(self)`

## tools/test_gui_menu.py
- Doc: serial proof that the minicraft pause menu works.
- Layer: testing
- Language: py
- Symbols:
  - `main` (function, line 20) `def main()`
- Depends on: `tools/test_gui_wm.py`

## tools/test_gui_pointer.py
- Doc: mouse buttons and wheel, and the options over them.
- Layer: testing
- Language: py
- Symbols:
  - `Config` (class, line 22) `class Config`
  - `Pointer` (class, line 38) `class Pointer`
  - `check` (function, line 74) `def check(pointer)`
  - `main` (function, line 98) `def main()`
  - `__init__` (method, line 41) `def __init__(self, guest)`
  - `button` (method, line 44) `def button(self, name, down)`
  - `click` (method, line 49) `def click(self, name)`
  - `turn` (method, line 56) `def turn(self, name, notches)`
  - `changes` (method, line 64) `def changes(self, area, action)`
- Depends on: `tools/test_gui_wm.py`

## tools/test_gui_term.py
- Doc: the desktop stays live under a busy program.
- Layer: testing
- Language: py
- Symbols:
  - `Config` (class, line 24) `class Config`
  - `full_lines` (function, line 40) `def full_lines(frame)`
  - `main` (function, line 54) `def main()`
- Depends on: `tools/test_gui_wm.py`

## tools/test_gui_wm.py
- Doc: GUI proof that graphics windows survive the WM.
- Layer: testing
- Language: py
- Symbols:
  - `note` (function, line 40) `def note(ok, msg)`
  - `Guest` (class, line 46) `class Guest`
  - `meandiff` (function, line 204) `def meandiff(a_path, b_path)`
  - `main` (function, line 214) `def main()`
  - `__init__` (method, line 47) `def __init__(self)`
  - `_ser` (method, line 75) `def _ser(self)`
  - `_reader` (method, line 87) `def _reader(self)`
  - `snapshot` (method, line 103) `def snapshot(self)`
  - `wait_prompt` (method, line 107) `def wait_prompt(self, timeout)`
  - `send` (method, line 115) `def send(self, line, settle)`
  - `qmp_cmd` (method, line 130) `def qmp_cmd(self, obj)`
  - `_qmp` (method, line 143) `def _qmp(self, obj)`
  - `key` (method, line 151) `def key(self, qcode, down, up)`
  - `rel` (method, line 163) `def rel(self, dx, dy)`
  - `btn` (method, line 170) `def btn(self, down)`
  - `dump` (method, line 176) `def dump(self, name)`
  - `stop` (method, line 183) `def stop(self)`
- Imported by: `tools/test_gui_gfxview.py`, `tools/test_gui_menu.py`, `tools/test_gui_pointer.py`, `tools/test_gui_term.py`, `tools/test_gui_zoom.py`, `tools/test_readme_shot.py`

## tools/test_gui_zoom.py
- Doc: pixel proof that GFX_ZOOM doubles the game window.
- Layer: testing
- Language: py
- Symbols:
  - `main` (function, line 22) `def main()`
- Depends on: `tools/test_gui_wm.py`

## tools/test_http_server.py
- Layer: testing
- Language: py
- Symbols:
  - `Handler` (class, line 21) `class Handler(BaseHTTPRequestHandler)`
  - `do_GET` (method, line 24) `def do_GET(self)`
  - `log_message` (method, line 114) `def log_message(self, fmt)`

## tools/test_lisp.py
- Doc: Host test suite for the MiniOS Lisp interpreter.
- Layer: testing
- Language: py
- Symbols:
  - `LispConfig` (class, line 28) `class LispConfig`
  - `LispTest` (class, line 37) `class LispTest`
  - `build_binary` (function, line 308) `def build_binary(source, output)`
  - `main` (function, line 321) `def main()`
  - `__init__` (method, line 40) `def __init__(self, binary, suite)`
  - `check` (method, line 47) `def check(self, name, actual, expected)`
  - `run_expr` (method, line 58) `def run_expr(self, code)`
  - `check_eval` (method, line 65) `def check_eval(self, name, code, stdout)`
  - `check_error` (method, line 70) `def check_error(self, name, code, fragment)`
  - `run_all` (method, line 76) `def run_all(self)`
  - `check_file_roundtrip` (method, line 121) `def check_file_roundtrip(self)`
  - `check_exit_code` (method, line 135) `def check_exit_code(self)`
  - `check_cli` (method, line 142) `def check_cli(self)`
  - `check_suite_language_only` (method, line 159) `def check_suite_language_only(self)`
  - `check_minigcc_subset` (method, line 177) `def check_minigcc_subset(self)`
  - `report` (method, line 300) `def report(self)`


Next: [KB_tools_p3.md](KB_tools_p3.md)
