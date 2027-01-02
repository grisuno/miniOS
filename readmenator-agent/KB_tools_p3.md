# Subsystem: tools (page 3 of 3)
Previous: [KB_tools_p2.md](KB_tools_p2.md)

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
  - `__init__` (method, line 106) `def __init__(self, work, extra)`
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
- Imported by: `tools/profile_guest.py`, `tools/test_gui_freedom_page.py`, `tools/test_idle.py`

## tools/test_gui_freedom_page.py
- Doc: proof that freedom-gui renders pages in its sandbox.
- Layer: testing
- Language: py
- Symbols:
  - `Config` (class, line 41) `class Config`
  - `page` (function, line 66) `def page(letter)`
  - `ink` (function, line 76) `def ink(path, box)`
  - `wait_ink` (function, line 83) `def wait_ink(g, name, box, wanted)`
  - `type_url` (function, line 98) `def type_url(g, url)`
  - `boot` (function, line 110) `def boot(work)`
  - `main` (function, line 125) `def main()`
  - `popen` (function, line 116) `def popen(cmd)`
  - `box` (function, line 152) `def box()`
- Depends on: `tools/test_gui_freedom.py`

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

## tools/test_idle.py
- Doc: a MiniOS with nothing to do leaves the processor alone.
- Layer: testing
- Language: py
- Symbols:
  - `Config` (class, line 25) `class Config`
  - `cpu_seconds` (function, line 37) `def cpu_seconds(pid)`
  - `check_idle` (function, line 45) `def check_idle(guest, what)`
  - `check_answer` (function, line 54) `def check_answer(guest)`
  - `session` (function, line 65) `def session(extra, body)`
  - `one_processor` (function, line 79) `def one_processor(guest)`
  - `main` (function, line 92) `def main()`
- Depends on: `tools/test_gui_freedom.py`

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

## tools/test_net_cards.py
- Doc: every network card MiniOS drives, on a real transfer.
- Layer: testing
- Language: py
- Symbols:
  - `Config` (class, line 27) `class Config`
  - `payload` (function, line 46) `def payload()`
  - `serve` (function, line 51) `def serve(data)`
  - `script` (function, line 70) `def script(port)`
  - `Guest` (class, line 82) `class Guest`
  - `check_card` (function, line 145) `def check_card(card, port, data)`
  - `check_unplugged` (function, line 164) `def check_unplugged()`
  - `main` (function, line 174) `def main()`
  - `Handler` (class, line 53) `class Handler(BaseHTTPRequestHandler)`
  - `__init__` (method, line 85) `def __init__(self, card, plugged)`
  - `start` (method, line 99) `def start(self, path, plugged)`
  - `text` (method, line 115) `def text(self)`
  - `wait` (method, line 120) `def wait(self, prompts, seconds)`
  - `run` (method, line 129) `def run(self, line, seconds)`
  - `stop` (method, line 137) `def stop(self)`
  - `do_GET` (method, line 56) `def do_GET(self)`
  - `log_message` (method, line 62) `def log_message(self, format)`

## tools/test_net_fixture.py
- Doc: host-side UDP and TCP echo fixture for lxnet.
- Layer: testing
- Language: py
- Symbols:
  - `Config` (class, line 26) `class Config`
  - `serve_udp` (function, line 34) `def serve_udp(port)`
  - `echo_stream` (function, line 43) `def echo_stream(conn)`
  - `serve_tcp` (function, line 53) `def serve_tcp(port)`
  - `main` (function, line 64) `def main()`

## tools/test_port.py
- Doc: boots a device-tree kernel on QEMU virt and checks the port.
- Layer: testing
- Language: py
- Symbols:
  - `Port` (class, line 28) `class Port(NamedTuple)`
  - `Config` (class, line 39) `class Config`
  - `kernel_path` (function, line 77) `def kernel_path(port)`
  - `Guest` (class, line 82) `class Guest`
  - `Suite` (class, line 136) `class Suite`
  - `main` (function, line 287) `def main()`
  - `command` (method, line 34) `def command(self)`
  - `__init__` (method, line 85) `def __init__(self, port, extra)`
  - `_read` (method, line 98) `def _read(self)`
  - `text` (method, line 102) `def text(self, since)`
  - `wait_prompt` (method, line 106) `def wait_prompt(self, since, timeout)`
  - `raw` (method, line 118) `def raw(self, data)`
  - `run` (method, line 123) `def run(self, line)`
  - `stop` (method, line 129) `def stop(self)`
  - `__init__` (method, line 139) `def __init__(self, port)`
  - `check` (method, line 143) `def check(self, ok, what, detail)`
  - `heap_kb` (method, line 152) `def heap_kb(guest)`
  - `several` (method, line 157) `def several(self, guest)`
  - `browser` (method, line 183) `def browser(self, guest)`
  - `processes` (method, line 195) `def processes(self, guest)`
  - `machine` (method, line 227) `def machine(self, name, extra)`

## tools/test_readme_shot.py
- Doc: verify the desktop and refresh the README image.
- Layer: testing
- Language: py
- Symbols:
  - `Config` (class, line 43) `class Config`
  - `crop_box` (function, line 66) `def crop_box(size, fractions)`
  - `pixels` (function, line 73) `def pixels(img)`
  - `count_pixels` (function, line 79) `def count_pixels(img, box, predicate)`
  - `check_frame` (function, line 84) `def check_frame(img)`
  - `write_atomic` (function, line 115) `def write_atomic(img, path)`
  - `stage_scene` (function, line 131) `def stage_scene(guest)`
  - `main` (function, line 140) `def main(argv)`
- Depends on: `tools/test_gui_wm.py`

## tools/test_sb16.sh
- Doc: — targeted BDD harness for the SB16 audio path.
- Layer: testing
- Language: sh
- Symbols:
  - `fail_msg` (function, line 45)

## tools/tls_test.py
- Doc: Host-side TLS test driver for the MiniOS kernel TLS client.
- Layer: testing
- Language: py
- Symbols:
  - `run` (function, line 32) `def run(cmd)`
  - `check` (function, line 36) `def check(cmd)`
  - `gen_certs` (function, line 43) `def gen_certs()`
  - `der_bytes` (function, line 160) `def der_bytes(pem_path)`
  - `rsa_params` (function, line 168) `def rsa_params(key_path)`
  - `ec_pub` (function, line 178) `def ec_pub(key_path)`
  - `c_bytes` (function, line 189) `def c_bytes(data, name)`
  - `gen_header` (function, line 197) `def gen_header(p)`
  - `Server` (class, line 247) `class Server(Thread)`
  - `serve` (function, line 286) `def serve(cert, key)`
  - `serve_openssl` (function, line 294) `def serve_openssl(cert, key, chain)`
  - `expect` (function, line 312) `def expect(bin_path, args, want_zero, marker)`
  - `main` (function, line 325) `def main()`
  - `server_cert` (function, line 67) `def server_cert(name, algo, curve, ca_name, ca_algo, curve_ca, extra, subj)`
  - `__init__` (method, line 248) `def __init__(self, cert, key, tls13_ok)`
  - `run` (method, line 254) `def run(self)`

## tools/update_sources.py
- Doc: Update the sibling source checkouts MiniOS builds against.
- Layer: utility
- Language: py
- Symbols:
  - `Repo` (class, line 96) `class Repo`
  - `GitResult` (class, line 203) `class GitResult`
  - `Outcome` (class, line 216) `class Outcome`
  - `GitError` (class, line 232) `class GitError(RuntimeError)`
  - `run_git` (function, line 236) `def run_git(git, cwd)`
  - `git_out` (function, line 253) `def git_out(git, cwd)`
  - `head_sha` (function, line 261) `def head_sha(git, path)`
  - `short_sha` (function, line 266) `def short_sha(sha)`
  - `current_branch` (function, line 271) `def current_branch(git, path)`
  - `is_dirty` (function, line 276) `def is_dirty(git, path)`
  - `is_shallow` (function, line 281) `def is_shallow(git, path)`
  - `resolve_path` (function, line 286) `def resolve_path(directory)`
  - `fetch_upstream` (function, line 294) `def fetch_upstream(git, path, branch, shallow_depth)`
  - `deepen_upstream` (function, line 306) `def deepen_upstream(git, path, branch, commits)`
  - `upstream_target` (function, line 316) `def upstream_target(git, path, branch)`
  - `ahead_behind` (function, line 325) `def ahead_behind(git, path, branch)`
  - `fast_forward` (function, line 339) `def fast_forward(git, path, target)`
  - `reconcile` (function, line 344) `def reconcile(git, path, target, strategy)`
  - `abort_reconcile` (function, line 351) `def abort_reconcile(git, path, strategy)`
  - `conflicted_files` (function, line 359) `def conflicted_files(git, path)`
  - `update_submodules` (function, line 365) `def update_submodules(git, path, submodules)`
  - `handle_tracked` (function, line 375) `def handle_tracked(git, repo, path, dry_run, fetch_enabled, strategy)`
  - `handle_pinned` (function, line 446) `def handle_pinned(git, repo, path, dry_run, fetch_enabled)`
  - `handle_repo` (function, line 493) `def handle_repo(git, repo, directory, dry_run, fetch_enabled, strategy)`
  - `write_snapshot` (function, line 513) `def write_snapshot(path, outcomes)`
  - `rollback` (function, line 535) `def rollback(git, snapshot_path, directories)`
  - `print_status` (function, line 572) `def print_status(git, selected, directories)`
  - `print_outcome` (function, line 594) `def print_outcome(outcome)`
  - `select_repos` (function, line 599) `def select_repos(names)`
  - `parse_overrides` (function, line 614) `def parse_overrides(pairs)`
  - `main` (function, line 634) `def main(argv)`
  - `ok` (method, line 211) `def ok(self)`
  - `changed` (method, line 228) `def changed(self)`

## tools/wl_scoped.sh
- Doc: Docstring: Scoped Wayland-mini validation for the tiled ring-3 compositor.
- Layer: utility
- Language: sh
- Symbols:
  - `say` (function, line 8)
  - `die` (function, line 9)
  - `mut` (function, line 77)
  - `mutm` (function, line 84)

## tools/wm_layout_sync.py
- Doc: Docstring: Synchronize the WM layout manifest from source truth.
- Layer: presentation
- Language: py
- Symbols:
  - `WmLayoutSyncConfig` (class, line 17) `class WmLayoutSyncConfig`
  - `WmLayoutSyncResult` (class, line 36) `class WmLayoutSyncResult`
  - `WmLayoutSync` (class, line 46) `class WmLayoutSync`
  - `parse_args` (function, line 151) `def parse_args(argv)`
  - `main` (function, line 159) `def main(argv)`
  - `__init__` (method, line 20) `def __init__(self, root)`
  - `__init__` (method, line 39) `def __init__(self, modes, symbols, checks)`
  - `__init__` (method, line 49) `def __init__(self, config)`
  - `discover` (method, line 53) `def discover(self)`
  - `render` (method, line 66) `def render(self, result)`
  - `synchronize` (method, line 101) `def synchronize(self, write)`
  - `_read_text` (method, line 110) `def _read_text(self, path)`
  - `_extract_modes` (method, line 116) `def _extract_modes(self, header_text)`
  - `_extract_symbols` (method, line 125) `def _extract_symbols(self, header_text)`
  - `_count_layout_checks` (method, line 133) `def _count_layout_checks(self, tests_text)`
  - `_require_modes` (method, line 138) `def _require_modes(self, modes)`
  - `_require_symbols` (method, line 144) `def _require_symbols(self, symbols)`

## tools/wm_scoped.sh
- Doc: Docstring: Scoped WM validation for Alt-Tab and tile across all windows.
- Layer: utility
- Language: sh
- Symbols:
  - `say` (function, line 8)
  - `die` (function, line 9)

