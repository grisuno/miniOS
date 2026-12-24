# Subsystem: tools (page 3 of 3)
Previous: [KB_tools_p2.md](KB_tools_p2.md)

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

