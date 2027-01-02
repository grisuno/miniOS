# Symbols (page 17 of 36)
Previous: [SYMBOLS_p16.md](SYMBOLS_p16.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `wm_gfx_mode_active` | function | `kernel/vga_fb.c:2771` | `int wm_gfx_mode_active(void)` |
| `wm_init_once` | function | `kernel/vga_fb.c:1239` | `static void wm_init_once(void)` |
| `wm_snapshot_state` | function | `kernel/vga_fb.c:1280` | `static void wm_snapshot_state(wm_focus_state_t *st)` |
| `fx_wait_until` | function | `kernel/vga_fx.c:40` | `static void fx_wait_until(unsigned long deadline)` |
| `once` | function | `kernel/vga_fx.c:95` | `* once (prev[] tracks the revealed frontier per column), then the final  * restore guarantees the...` |
| `vga_fx_enabled` | function | `kernel/vga_fx.c:32` | `int vga_fx_enabled(void)` |
| `vga_fx_free` | function | `kernel/vga_fx.c:82` | `void vga_fx_free(unsigned int *buf)` |
| `vga_fx_melt_from_black` | function | `kernel/vga_fx.c:164` | `void vga_fx_melt_from_black(int x, int y, int w, int h, const unsigned int *newb)` |
| `vga_fx_melt_rect` | function | `kernel/vga_fx.c:155` | `void vga_fx_melt_rect(int x, int y, int w, int h,     const unsigned int *oldb, const unsigned in...` |
| `vga_fx_restore_rect` | function | `kernel/vga_fx.c:68` | `void vga_fx_restore_rect(int x, int y, int w, int h, const unsigned int *buf)` |
| `vga_fx_set_enabled` | function | `kernel/vga_fx.c:27` | `void vga_fx_set_enabled(int on)` |
| `vga_fx_snap_rect` | function | `kernel/vga_fx.c:46` | `unsigned int *vga_fx_snap_rect(int x, int y, int w, int h)` |
| `Client` | class | `mcp/mcp_dbg_driver.py:15` | `class Client` |
| `__init__` | method | `mcp/mcp_dbg_driver.py:16` | `def __init__(self)` |
| `close` | method | `mcp/mcp_dbg_driver.py:54` | `def close(self)` |
| `main` | function | `mcp/mcp_dbg_driver.py:64` | `def main()` |
| `request` | method | `mcp/mcp_dbg_driver.py:28` | `def request(self, method, params)` |
| `tool` | method | `mcp/mcp_dbg_driver.py:46` | `def tool(self, name, params)` |
| `Client` | class | `mcp/mcp_dogfood.py:19` | `class Client` |
| `__init__` | method | `mcp/mcp_dogfood.py:20` | `def __init__(self, addons_dir)` |
| `close` | method | `mcp/mcp_dogfood.py:68` | `def close(self)` |
| `main` | function | `mcp/mcp_dogfood.py:78` | `def main()` |
| `request` | method | `mcp/mcp_dogfood.py:40` | `def request(self, method, params)` |
| `tool` | method | `mcp/mcp_dogfood.py:58` | `def tool(self, name, params)` |
| `AddonError` | class | `mcp/minios_addons.py:56` | `class AddonError(Exception)` |
| `AddonState` | class | `mcp/minios_addons.py:377` | `class AddonState` |
| `__init__` | method | `mcp/minios_addons.py:380` | `def __init__(self, path)` |
| `_clean` | function | `mcp/minios_addons.py:62` | `def _clean(s)` |
| `_unquote` | function | `mcp/minios_addons.py:66` | `def _unquote(v)` |
| `exit_code_of` | function | `mcp/minios_addons.py:372` | `def exit_code_of(text)` |
| `fail` | function | `mcp/minios_addons.py:85` | `def fail(lineno, why)` |
| `install_addon` | function | `mcp/minios_addons.py:401` | `def install_addon(session, addon, cfg)` |
| `load` | method | `mcp/minios_addons.py:383` | `def load(self)` |
| `load_addons_dir` | function | `mcp/minios_addons.py:323` | `def load_addons_dir(addons_dir)` |
| `parse_addon_yaml` | function | `mcp/minios_addons.py:73` | `def parse_addon_yaml(text)` |
| `save` | method | `mcp/minios_addons.py:393` | `def save(self, addons)` |
| `split_for_editor` | function | `mcp/minios_addons.py:347` | `def split_for_editor(text)` |
| `validate_addon` | function | `mcp/minios_addons.py:205` | `def validate_addon(addon, source)` |
| `validate_addon_path` | function | `mcp/minios_addons.py:295` | `def validate_addon_path(path)` |
| `validate_shell_line` | function | `mcp/minios_addons.py:309` | `def validate_shell_line(line)` |
| `LogBuffer` | class | `mcp/minios_mcp.py:146` | `class LogBuffer` |
| `MCPServer` | class | `mcp/minios_mcp.py:731` | `class MCPServer` |
| `MiniOSSession` | class | `mcp/minios_mcp.py:216` | `class MiniOSSession` |
| `RPCError` | class | `mcp/minios_mcp.py:137` | `class RPCError(Exception)` |
| `ToolError` | class | `mcp/minios_mcp.py:131` | `class ToolError(Exception)` |
| `__init__` | method | `mcp/minios_mcp.py:140` | `def __init__(self, code, message)` |
| `__init__` | method | `mcp/minios_mcp.py:149` | `def __init__(self, cap)` |
| `__init__` | method | `mcp/minios_mcp.py:219` | `def __init__(self, cfg)` |
| `__init__` | method | `mcp/minios_mcp.py:734` | `def __init__(self, cfg)` |
| `_addon_install` | method | `mcp/minios_mcp.py:863` | `def _addon_install(self, args)` |
| `_addons_list` | method | `mcp/minios_mcp.py:842` | `def _addons_list(self)` |
| `_call` | method | `mcp/minios_mcp.py:779` | `def _call(self, params)` |
| `_cleanup_parts` | method | `mcp/minios_mcp.py:493` | `def _cleanup_parts(self, parts)` |
| `_close_pty` | method | `mcp/minios_mcp.py:329` | `def _close_pty(self)` |
| `_dispatch` | method | `mcp/minios_mcp.py:796` | `def _dispatch(self, name, args)` |
| `_drop_pidfile` | method | `mcp/minios_mcp.py:278` | `def _drop_pidfile(self)` |
| `_find_locked` | method | `mcp/minios_mcp.py:206` | `def _find_locked(self, marker, start)` |
| `_handle` | method | `mcp/minios_mcp.py:746` | `def _handle(self, line)` |
| `_initialize` | method | `mcp/minios_mcp.py:772` | `def _initialize(self, params)` |
| `_read_loop` | method | `mcp/minios_mcp.py:319` | `def _read_loop(self)` |
| `_reap_stale` | method | `mcp/minios_mcp.py:242` | `def _reap_stale(self)` |
| `_reply` | method | `mcp/minios_mcp.py:884` | `def _reply(self, msg)` |
| `_write_editor_line` | method | `mcp/minios_mcp.py:348` | `def _write_editor_line(self, line)` |
| `_write_line` | method | `mcp/minios_mcp.py:339` | `def _write_line(self, line)` |
| `append` | method | `mcp/minios_mcp.py:155` | `def append(self, data)` |
| `boot` | method | `mcp/minios_mcp.py:284` | `def boot(self, timeout_ms)` |
| `booted` | method | `mcp/minios_mcp.py:230` | `def booted(self)` |
| `bytes_from` | method | `mcp/minios_mcp.py:163` | `def bytes_from(self, pos)` |
| `cat` | method | `mcp/minios_mcp.py:447` | `def cat(self, path)` |
| `cat_body` | method | `mcp/minios_mcp.py:464` | `def cat_body(self, path, missing_ok)` |
| `clamp_timeout` | function | `mcp/minios_mcp.py:89` | `def clamp_timeout(ms)` |
| `close` | method | `mcp/minios_mcp.py:576` | `def close(self)` |
| `env_config` | function | `mcp/minios_mcp.py:71` | `def env_config()` |
| `expect` | method | `mcp/minios_mcp.py:367` | `def expect(self, marker, timeout_ms)` |
| `find` | method | `mcp/minios_mcp.py:175` | `def find(self, marker, start)` |
| `main` | function | `mcp/minios_mcp.py:888` | `def main()` |
| `poweroff` | method | `mcp/minios_mcp.py:537` | `def poweroff(self, timeout_ms)` |
| `run` | method | `mcp/minios_mcp.py:738` | `def run(self)` |
| `run_python` | method | `mcp/minios_mcp.py:453` | `def run_python(self, script, args, timeout_ms)` |
| `run_test` | method | `mcp/minios_mcp.py:391` | `def run_test(self, commands, expect, refute, timeout_ms)` |
| `send` | method | `mcp/minios_mcp.py:356` | `def send(self, line, timeout_ms)` |
| `snapshot` | method | `mcp/minios_mcp.py:381` | `def snapshot(self, max_bytes)` |
| `status` | method | `mcp/minios_mcp.py:233` | `def status(self)` |
| `subprocess_launch` | function | `mcp/minios_mcp.py:580` | `def subprocess_launch(cfg, slave_fd)` |
| `terminate` | method | `mcp/minios_mcp.py:557` | `def terminate(self)` |
| `text_from` | method | `mcp/minios_mcp.py:168` | `def text_from(self, pos, end)` |
| `validate_content` | function | `mcp/minios_mcp.py:118` | `def validate_content(text)` |
| `validate_path` | function | `mcp/minios_mcp.py:102` | `def validate_path(name)` |
| `wait_for` | method | `mcp/minios_mcp.py:179` | `def wait_for(self, marker, start, timeout_ms)` |
| `wait_for_any` | method | `mcp/minios_mcp.py:192` | `def wait_for_any(self, markers, start, timeout_ms)` |
| `write` | method | `mcp/minios_mcp.py:500` | `def write(self, path, content)` |
| `run_one` | function | `mcp/mutate_mcp.sh:116` | `` |
| `FakeOS` | class | `mcp/test_minios_mcp.py:642` | `class FakeOS` |
| `MCPServer` | class | `mcp/test_minios_mcp.py:58` | `class MCPServer` |
| `TestAddonBDD` | class | `mcp/test_minios_mcp.py:844` | `class TestAddonBDD(_ConsoleBDDBase)` |
| `TestAddonHelpers` | class | `mcp/test_minios_mcp.py:602` | `class TestAddonHelpers(TestCase)` |
| `TestAddonInstall` | class | `mcp/test_minios_mcp.py:708` | `class TestAddonInstall(TestCase)` |
| `TestAddonYaml` | class | `mcp/test_minios_mcp.py:480` | `class TestAddonYaml(TestCase)` |
| `TestLogBuffer` | class | `mcp/test_minios_mcp.py:254` | `class TestLogBuffer(TestCase)` |
| `TestMiniOSBDD` | class | `mcp/test_minios_mcp.py:342` | `class TestMiniOSBDD(_ConsoleBDDBase)` |
| `TestProtocol` | class | `mcp/test_minios_mcp.py:141` | `class TestProtocol(TestCase)` |
| `TestValidation` | class | `mcp/test_minios_mcp.py:205` | `class TestValidation(TestCase)` |
| `_ConsoleBDDBase` | class | `mcp/test_minios_mcp.py:306` | `class _ConsoleBDDBase(TestCase)` |
| `__init__` | method | `mcp/test_minios_mcp.py:61` | `def __init__(self, env_extra)` |
| `__init__` | method | `mcp/test_minios_mcp.py:645` | `def __init__(self, exit_codes)` |
| `_cleanup_parts` | method | `mcp/test_minios_mcp.py:702` | `def _cleanup_parts(self, parts)` |
| `_read_response` | method | `mcp/test_minios_mcp.py:96` | `def _read_response(self)` |
| `_roundtrip` | method | `mcp/test_minios_mcp.py:102` | `def _roundtrip(self, msg)` |
| `_toolerror` | class | `mcp/test_minios_mcp.py:697` | `class _toolerror(Exception)` |
| `boot` | method | `mcp/test_minios_mcp.py:655` | `def boot(self, timeout_ms)` |
| `booted` | method | `mcp/test_minios_mcp.py:652` | `def booted(self)` |
| `broken_cat` | function | `mcp/test_minios_mcp.py:786` | `def broken_cat(path, missing_ok)` |
| `cat_body` | method | `mcp/test_minios_mcp.py:690` | `def cat_body(self, path, missing_ok)` |
| `close` | method | `mcp/test_minios_mcp.py:120` | `def close(self)` |
| `guard_server` | method | `mcp/test_minios_mcp.py:315` | `def guard_server(cls)` |
| `guarded` | function | `mcp/test_minios_mcp.py:318` | `def guarded(name, params)` |
| `have_qemu` | function | `mcp/test_minios_mcp.py:52` | `def have_qemu()` |
| `initialize` | method | `mcp/test_minios_mcp.py:80` | `def initialize(self)` |
| `load_module` | function | `mcp/test_minios_mcp.py:29` | `def load_module()` |
| `make_addon` | method | `mcp/test_minios_mcp.py:747` | `def make_addon(self)` |
| `raw` | method | `mcp/test_minios_mcp.py:91` | `def raw(self, line)` |
| `request` | method | `mcp/test_minios_mcp.py:84` | `def request(self, method, params)` |
| `send` | method | `mcp/test_minios_mcp.py:666` | `def send(self, line, timeout_ms)` |
| `setUp` | method | `mcp/test_minios_mcp.py:336` | `def setUp(self)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:143` | `def setUpClass(cls)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:207` | `def setUpClass(cls)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:256` | `def setUpClass(cls)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:344` | `def setUpClass(cls)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:482` | `def setUpClass(cls)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:604` | `def setUpClass(cls)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:710` | `def setUpClass(cls)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:848` | `def setUpClass(cls)` |
| `tearDownClass` | method | `mcp/test_minios_mcp.py:149` | `def tearDownClass(cls)` |
| `tearDownClass` | method | `mcp/test_minios_mcp.py:351` | `def tearDownClass(cls)` |
| `tearDownClass` | method | `mcp/test_minios_mcp.py:742` | `def tearDownClass(cls)` |
| `tearDownClass` | method | `mcp/test_minios_mcp.py:886` | `def tearDownClass(cls)` |
| `test_addons_list` | method | `mcp/test_minios_mcp.py:894` | `def test_addons_list(self)` |
| `test_bad_indent_rejected` | method | `mcp/test_minios_mcp.py:510` | `def test_bad_indent_rejected(self)` |
| `test_bad_kind_rejected` | method | `mcp/test_minios_mcp.py:564` | `def test_bad_kind_rejected(self)` |
| `test_bounds` | method | `mcp/test_minios_mcp.py:261` | `def test_bounds(self)` |
| `test_cat_body_drops_console_framing` | method | `mcp/test_minios_mcp.py:292` | `def test_cat_body_drops_console_framing(self)` |
| `test_content_accepts_ascii` | method | `mcp/test_minios_mcp.py:223` | `def test_content_accepts_ascii(self)` |
| `test_content_rejects_non_printable` | method | `mcp/test_minios_mcp.py:226` | `def test_content_rejects_non_printable(self)` |
| `test_cursor_prevents_stale_match` | method | `mcp/test_minios_mcp.py:275` | `def test_cursor_prevents_stale_match(self)` |
| `test_editor_prompt_forms_cover_kernel_markers` | method | `mcp/test_minios_mcp.py:298` | `def test_editor_prompt_forms_cover_kernel_markers(self)` |
| `test_exit_code_of` | method | `mcp/test_minios_mcp.py:629` | `def test_exit_code_of(self)` |
| `test_find_and_total` | method | `mcp/test_minios_mcp.py:268` | `def test_find_and_total(self)` |
| `test_host_kind_accepts_empty_files` | method | `mcp/test_minios_mcp.py:541` | `def test_host_kind_accepts_empty_files(self)` |
| `test_host_kind_requires_artifact` | method | `mcp/test_minios_mcp.py:572` | `def test_host_kind_requires_artifact(self)` |
| `test_initialize` | method | `mcp/test_minios_mcp.py:152` | `def test_initialize(self)` |
| `test_install_build_failure_aborts` | method | `mcp/test_minios_mcp.py:835` | `def test_install_build_failure_aborts(self)` |
| `test_install_fixture` | method | `mcp/test_minios_mcp.py:900` | `def test_install_fixture(self)` |
| `test_install_mismatch_aborts_and_cleans` | method | `mcp/test_minios_mcp.py:782` | `def test_install_mismatch_aborts_and_cleans(self)` |
| `test_install_multi_chunk_reassembly` | method | `mcp/test_minios_mcp.py:796` | `def test_install_multi_chunk_reassembly(self)` |
| `test_install_refuses_host_before_touching_session` | method | `mcp/test_minios_mcp.py:586` | `def test_install_refuses_host_before_touching_session(self)` |
| `test_install_success` | method | `mcp/test_minios_mcp.py:769` | `def test_install_success(self)` |
| `test_install_unknown_addon_fails` | method | `mcp/test_minios_mcp.py:909` | `def test_install_unknown_addon_fails(self)` |
| `test_install_verify_failure_aborts` | method | `mcp/test_minios_mcp.py:828` | `def test_install_verify_failure_aborts(self)` |
| `test_malformed_json` | method | `mcp/test_minios_mcp.py:174` | `def test_malformed_json(self)` |
| `test_parse_valid` | method | `mcp/test_minios_mcp.py:492` | `def test_parse_valid(self)` |
| `test_path_accepts_plain_names` | method | `mcp/test_minios_mcp.py:212` | `def test_path_accepts_plain_names(self)` |
| `test_path_rejects_long` | method | `mcp/test_minios_mcp.py:220` | `def test_path_rejects_long(self)` |
| `test_path_rejects_unsafe` | method | `mcp/test_minios_mcp.py:216` | `def test_path_rejects_unsafe(self)` |
| `test_ping` | method | `mcp/test_minios_mcp.py:166` | `def test_ping(self)` |
| `test_reference_kind_carries_nothing` | method | `mcp/test_minios_mcp.py:556` | `def test_reference_kind_carries_nothing(self)` |
| `test_send_empty_line_rejected` | method | `mcp/test_minios_mcp.py:189` | `def test_send_empty_line_rejected(self)` |
| `test_send_not_booted` | method | `mcp/test_minios_mcp.py:183` | `def test_send_not_booted(self)` |
| `test_split_for_editor_chunks` | method | `mcp/test_minios_mcp.py:614` | `def test_split_for_editor_chunks(self)` |
| `test_split_rejects_long_line` | method | `mcp/test_minios_mcp.py:621` | `def test_split_rejects_long_line(self)` |
| `test_split_rejects_non_ascii` | method | `mcp/test_minios_mcp.py:625` | `def test_split_rejects_non_ascii(self)` |
| `test_state_roundtrip` | method | `mcp/test_minios_mcp.py:634` | `def test_state_roundtrip(self)` |
| `test_t01_boot` | method | `mcp/test_minios_mcp.py:355` | `def test_t01_boot(self)` |
| `test_t02_expect` | method | `mcp/test_minios_mcp.py:365` | `def test_t02_expect(self)` |
| `test_t03_write_and_cat` | method | `mcp/test_minios_mcp.py:372` | `def test_t03_write_and_cat(self)` |
| `test_t04_toolchain_elf` | method | `mcp/test_minios_mcp.py:382` | `def test_t04_toolchain_elf(self)` |
| `test_t05_toolchain_cvm` | method | `mcp/test_minios_mcp.py:394` | `def test_t05_toolchain_cvm(self)` |
| `test_t06_selfhosted_compiler` | method | `mcp/test_minios_mcp.py:404` | `def test_t06_selfhosted_compiler(self)` |
| `test_t07_bin_command_path` | method | `mcp/test_minios_mcp.py:411` | `def test_t07_bin_command_path(self)` |
| `test_t08_python_script` | method | `mcp/test_minios_mcp.py:419` | `def test_t08_python_script(self)` |
| `test_t09_py_eval` | method | `mcp/test_minios_mcp.py:426` | `def test_t09_py_eval(self)` |
| `test_t10_minios_test` | method | `mcp/test_minios_mcp.py:431` | `def test_t10_minios_test(self)` |
| `test_t11_poweroff_and_reboot` | method | `mcp/test_minios_mcp.py:452` | `def test_t11_poweroff_and_reboot(self)` |
| `test_test_not_booted` | method | `mcp/test_minios_mcp.py:195` | `def test_test_not_booted(self)` |
| `test_timeout_clamped` | method | `mcp/test_minios_mcp.py:230` | `def test_timeout_clamped(self)` |
| `test_tools_list` | method | `mcp/test_minios_mcp.py:158` | `def test_tools_list(self)` |
| `test_unknown_key_rejected` | method | `mcp/test_minios_mcp.py:506` | `def test_unknown_key_rejected(self)` |
| `test_unknown_method` | method | `mcp/test_minios_mcp.py:170` | `def test_unknown_method(self)` |
| `test_unknown_tool` | method | `mcp/test_minios_mcp.py:178` | `def test_unknown_tool(self)` |
| `test_validate_accepts_valid` | method | `mcp/test_minios_mcp.py:502` | `def test_validate_accepts_valid(self)` |
| `test_validate_rejects_bad_dst` | method | `mcp/test_minios_mcp.py:514` | `def test_validate_rejects_bad_dst(self)` |
| `test_validate_rejects_control_chars` | method | `mcp/test_minios_mcp.py:531` | `def test_validate_rejects_control_chars(self)` |
| `test_validate_rejects_empty_files` | method | `mcp/test_minios_mcp.py:536` | `def test_validate_rejects_empty_files(self)` |
| `test_validate_rejects_long_build_line` | method | `mcp/test_minios_mcp.py:523` | `def test_validate_rejects_long_build_line(self)` |
| `test_validate_rejects_missing_name` | method | `mcp/test_minios_mcp.py:519` | `def test_validate_rejects_missing_name(self)` |
| `test_wait_for_any_earliest` | method | `mcp/test_minios_mcp.py:284` | `def test_wait_for_any_earliest(self)` |
| `test_write_rejects_line_too_long` | method | `mcp/test_minios_mcp.py:234` | `def test_write_rejects_line_too_long(self)` |
| `test_write_rejects_too_many_lines` | method | `mcp/test_minios_mcp.py:243` | `def test_write_rejects_too_many_lines(self)` |
| `tool` | method | `mcp/test_minios_mcp.py:110` | `def tool(self, name, params)` |
| `write` | method | `mcp/test_minios_mcp.py:659` | `def write(self, path, content)` |
| `LNX_AF_INET` | macro | `net/net.c:1117` | `#define LNX_AF_INET` |
| `LNX_AF_UNIX` | macro | `net/net.c:1116` | `#define LNX_AF_UNIX` |
| `LNX_EAFNOSUPPORT` | macro | `net/net.c:1172` | `#define LNX_EAFNOSUPPORT` |
| `LNX_EAGAIN` | macro | `net/net.c:1163` | `#define LNX_EAGAIN` |
| `LNX_EALREADY` | macro | `net/net.c:1177` | `#define LNX_EALREADY` |
| `LNX_EBADF` | macro | `net/net.c:1161` | `#define LNX_EBADF` |
| `LNX_ECONNREFUSED` | macro | `net/net.c:1176` | `#define LNX_ECONNREFUSED` |
| `LNX_EDESTADDRREQ` | macro | `net/net.c:1167` | `#define LNX_EDESTADDRREQ` |
| `LNX_EFAULT` | macro | `net/net.c:1164` | `#define LNX_EFAULT` |
| `LNX_EINPROGRESS` | macro | `net/net.c:1178` | `#define LNX_EINPROGRESS` |
| `LNX_EINVAL` | macro | `net/net.c:1165` | `#define LNX_EINVAL` |
| `LNX_EISCONN` | macro | `net/net.c:1173` | `#define LNX_EISCONN` |
| `LNX_EMFILE` | macro | `net/net.c:1162` | `#define LNX_EMFILE` |
| `LNX_EMSGSIZE` | macro | `net/net.c:1168` | `#define LNX_EMSGSIZE` |
| `LNX_ENOPROTOOPT` | macro | `net/net.c:1169` | `#define LNX_ENOPROTOOPT` |
| `LNX_ENOTCONN` | macro | `net/net.c:1174` | `#define LNX_ENOTCONN` |
| `LNX_ENOTTY` | macro | `net/net.c:1905` | `#define LNX_ENOTTY` |
| `LNX_EOPNOTSUPP` | macro | `net/net.c:1171` | `#define LNX_EOPNOTSUPP` |
| `LNX_EPIPE` | macro | `net/net.c:1166` | `#define LNX_EPIPE` |
| `LNX_EPROTONOSUPPORT` | macro | `net/net.c:1170` | `#define LNX_EPROTONOSUPPORT` |
| `LNX_ETIMEDOUT` | macro | `net/net.c:1175` | `#define LNX_ETIMEDOUT` |
| `LNX_FD_CLOEXEC` | macro | `net/net.c:1151` | `#define LNX_FD_CLOEXEC` |
| `LNX_FIOCLEX` | macro | `net/net.c:1904` | `#define LNX_FIOCLEX` |
| `LNX_FIONBIO` | macro | `net/net.c:1902` | `#define LNX_FIONBIO` |
| `LNX_FIONCLEX` | macro | `net/net.c:1903` | `#define LNX_FIONCLEX` |
| `LNX_FIONREAD` | macro | `net/net.c:1901` | `#define LNX_FIONREAD` |
| `LNX_F_GETFD` | macro | `net/net.c:1152` | `#define LNX_F_GETFD` |
| `LNX_F_GETFL` | macro | `net/net.c:1154` | `#define LNX_F_GETFL` |
| `LNX_F_SETFD` | macro | `net/net.c:1153` | `#define LNX_F_SETFD` |
| `LNX_F_SETFL` | macro | `net/net.c:1155` | `#define LNX_F_SETFL` |
| `LNX_IPPROTO_IP` | macro | `net/net.c:1139` | `#define LNX_IPPROTO_IP` |
| `LNX_IPPROTO_TCP` | macro | `net/net.c:1123` | `#define LNX_IPPROTO_TCP` |
| `LNX_IPPROTO_UDP` | macro | `net/net.c:1124` | `#define LNX_IPPROTO_UDP` |
| `LNX_IP_MTU_DISCOVER` | macro | `net/net.c:1142` | `#define LNX_IP_MTU_DISCOVER` |
| `LNX_IP_RECVERR` | macro | `net/net.c:1143` | `#define LNX_IP_RECVERR` |
| `LNX_IP_TOS` | macro | `net/net.c:1140` | `#define LNX_IP_TOS` |
| `LNX_IP_TTL` | macro | `net/net.c:1141` | `#define LNX_IP_TTL` |
| `LNX_MSG_DONTWAIT` | macro | `net/net.c:1127` | `#define LNX_MSG_DONTWAIT` |
| `LNX_MSG_NOSIGNAL` | macro | `net/net.c:1128` | `#define LNX_MSG_NOSIGNAL` |
| `LNX_MSG_PEEK` | macro | `net/net.c:1125` | `#define LNX_MSG_PEEK` |
| `LNX_MSG_TRUNC` | macro | `net/net.c:1126` | `#define LNX_MSG_TRUNC` |
| `LNX_O_NONBLOCK` | macro | `net/net.c:1150` | `#define LNX_O_NONBLOCK` |
| `LNX_O_RDWR` | macro | `net/net.c:1149` | `#define LNX_O_RDWR` |
| `LNX_POLLERR` | macro | `net/net.c:1158` | `#define LNX_POLLERR` |
| `LNX_POLLHUP` | macro | `net/net.c:1159` | `#define LNX_POLLHUP` |
| `LNX_POLLIN` | macro | `net/net.c:1156` | `#define LNX_POLLIN` |
| `LNX_POLLNVAL` | macro | `net/net.c:1160` | `#define LNX_POLLNVAL` |
| `LNX_POLLOUT` | macro | `net/net.c:1157` | `#define LNX_POLLOUT` |
| `LNX_SOCK_CLOEXEC` | macro | `net/net.c:1122` | `#define LNX_SOCK_CLOEXEC` |
| `LNX_SOCK_DGRAM` | macro | `net/net.c:1119` | `#define LNX_SOCK_DGRAM` |
| `LNX_SOCK_NONBLOCK` | macro | `net/net.c:1121` | `#define LNX_SOCK_NONBLOCK` |
| `LNX_SOCK_STREAM` | macro | `net/net.c:1118` | `#define LNX_SOCK_STREAM` |
| `LNX_SOCK_TYPE_MASK` | macro | `net/net.c:1120` | `#define LNX_SOCK_TYPE_MASK` |
| `LNX_SOL_SOCKET` | macro | `net/net.c:1129` | `#define LNX_SOL_SOCKET` |
| `LNX_SO_ERROR` | macro | `net/net.c:1132` | `#define LNX_SO_ERROR` |
| `LNX_SO_KEEPALIVE` | macro | `net/net.c:1135` | `#define LNX_SO_KEEPALIVE` |
| `LNX_SO_LINGER` | macro | `net/net.c:1136` | `#define LNX_SO_LINGER` |
| `LNX_SO_RCVBUF` | macro | `net/net.c:1134` | `#define LNX_SO_RCVBUF` |
| `LNX_SO_RCVTIMEO` | macro | `net/net.c:1137` | `#define LNX_SO_RCVTIMEO` |
| `LNX_SO_REUSEADDR` | macro | `net/net.c:1130` | `#define LNX_SO_REUSEADDR` |
| `LNX_SO_SNDBUF` | macro | `net/net.c:1133` | `#define LNX_SO_SNDBUF` |
| `LNX_SO_SNDTIMEO` | macro | `net/net.c:1138` | `#define LNX_SO_SNDTIMEO` |
| `LNX_SO_TYPE` | macro | `net/net.c:1131` | `#define LNX_SO_TYPE` |
| `LNX_TCP_KEEPCNT` | macro | `net/net.c:1148` | `#define LNX_TCP_KEEPCNT` |
| `LNX_TCP_KEEPIDLE` | macro | `net/net.c:1146` | `#define LNX_TCP_KEEPIDLE` |
| `LNX_TCP_KEEPINTVL` | macro | `net/net.c:1147` | `#define LNX_TCP_KEEPINTVL` |
| `LNX_TCP_NODELAY` | macro | `net/net.c:1145` | `#define LNX_TCP_NODELAY` |
| `NET_IP_DEFAULT_TTL` | macro | `net/net.c:1144` | `#define NET_IP_DEFAULT_TTL` |
| `NET_RECV_FLAGS_OK` | macro | `net/net.c:1181` | `#define NET_RECV_FLAGS_OK` |
| `NET_SEND_FLAGS_OK` | macro | `net/net.c:1179` | `#define NET_SEND_FLAGS_OK` |
| `NET_TCP_CLOSED` | macro | `net/net.c:434` | `#define NET_TCP_CLOSED` |
| `NET_TCP_DEAD` | macro | `net/net.c:438` | `#define NET_TCP_DEAD` |
| `NET_TCP_ESTABLISHED` | macro | `net/net.c:436` | `#define NET_TCP_ESTABLISHED` |
| `NET_TCP_FIN_SENT` | macro | `net/net.c:437` | `#define NET_TCP_FIN_SENT` |
| `NET_TCP_LISTEN` | macro | `net/net.c:439` | `#define NET_TCP_LISTEN` |
| `NET_TCP_SYN_RCVD` | macro | `net/net.c:440` | `#define NET_TCP_SYN_RCVD` |
| `NET_TCP_SYN_SENT` | macro | `net/net.c:435` | `#define NET_TCP_SYN_SENT` |
| `NET_UNIX_FLAGS_OK` | macro | `net/net.c:1180` | `#define NET_UNIX_FLAGS_OK` |
| `net_accept_nb` | function | `net/net.c:1030` | `int net_accept_nb(int fd)` |
| `net_arp_entry` | struct | `net/net.c:118` | `` |
| `net_arp_lookup` | function | `net/net.c:141` | `static int net_arp_lookup(const unsigned char *ip, unsigned char *mac_out)` |
| `net_arp_request` | function | `net/net.c:152` | `static void net_arp_request(const unsigned char *ip)` |
| `net_arp_resolve` | function | `net/net.c:176` | `static int net_arp_resolve(const unsigned char *ip, unsigned char *mac_out)` |
| `net_arp_store` | function | `net/net.c:126` | `static void net_arp_store(const unsigned char *ip, const unsigned char *mac)` |
| `net_checksum` | function | `net/net.c:101` | `unsigned short net_checksum(const void *data, unsigned len)` |
| `net_close` | function | `net/net.c:1004` | `void net_close(int fd)` |
| `net_cmd_dns` | function | `net/net.c:2357` | `void net_cmd_dns(const char *host)` |
| `net_cmd_ping` | function | `net/net.c:2346` | `void net_cmd_ping(const char *ip_text)` |
| `net_cmd_status` | function | `net/net.c:2314` | `void net_cmd_status(void)` |
| `net_connect` | function | `net/net.c:980` | `int net_connect(const char *host, unsigned short port)` |
| `net_counters` | function | `net/net.c:71` | `void net_counters(unsigned int *tx_frames, unsigned int *rx_frames)` |
| `net_dns_parse` | function | `net/net.c:262` | `static void net_dns_parse(const unsigned char *data, unsigned len)` |
| `net_dns_resolve` | function | `net/net.c:300` | `static int net_dns_resolve(const char *host, unsigned char ip_out[4])` |
| `net_dns_state` | struct | `net/net.c:253` | `` |
| `net_driver` | struct | `net/net.c:34` | `` |
| `net_drv_poll` | function | `net/net.c:63` | `static void net_drv_poll(void)` |
| `net_drv_present` | function | `net/net.c:67` | `static int net_drv_present(void)` |
| `net_drv_send` | function | `net/net.c:59` | `static int net_drv_send(const unsigned char *frame, unsigned len)` |
| `net_fd_cookie` | function | `net/net.c:2206` | `unsigned long long net_fd_cookie(long fd)` |
| `net_fd_revents` | function | `net/net.c:2220` | `int net_fd_revents(long fd)` |
| `net_fd_udp` | function | `net/net.c:1188` | `static int net_fd_udp(long fd)` |
| `net_fd_unix` | function | `net/net.c:517` | `static int net_fd_unix(long fd);` |
| `net_gather_msg` | function | `net/net.c:1594` | `static long net_gather_msg(long msg, unsigned char *kbuf, long cap)` |
| `net_get16` | function | `net/net.c:92` | `static unsigned short net_get16(const unsigned char *p)` |
| `net_get32` | function | `net/net.c:96` | `static unsigned int net_get32(const unsigned char *p)` |
| `net_get_addrs` | function | `net/net.c:2340` | `void net_get_addrs(unsigned char mac_out[NET_ETH_ALEN], unsigned char ip_out[4])` |
| `net_icmp_rx` | function | `net/net.c:382` | `static void net_icmp_rx(const unsigned char *ip, unsigned len)` |
| `net_init` | function | `net/net.c:2378` | `void net_init(void)` |
| `net_ip_send` | function | `net/net.c:203` | `static int net_ip_send(const unsigned char *dip, unsigned char proto,                        cons...` |
| `net_link_forget` | function | `net/net.c:173` | `void net_link_forget(void)` |
| `net_link_mac` | function | `net/net.c:169` | `const unsigned char *net_link_mac(void)` |
| `net_link_poll` | function | `net/net.c:171` | `void net_link_poll(void)` |
| `net_link_send` | function | `net/net.c:170` | `int net_link_send(const unsigned char *frame, unsigned len)` |
| `net_link_up` | function | `net/net.c:172` | `int net_link_up(void)` |
| `net_listen` | function | `net/net.c:1015` | `int net_listen(unsigned short port)` |
| `net_load_sockaddr` | function | `net/net.c:1278` | `static long net_load_sockaddr(long addr, long len, unsigned char ip[4], unsigned short *port)` |
| `net_next_cookie` | function | `net/net.c:527` | `static unsigned long long net_next_cookie(void)` |
| `net_open` | function | `net/net.c:974` | `int net_open(void)` |
| `net_parse_ip` | function | `net/net.c:2289` | `static int net_parse_ip(const char *text, unsigned char ip[4])` |
| `net_ping` | function | `net/net.c:411` | `static int net_ping(const unsigned char ip[4])` |
| `net_put16` | function | `net/net.c:80` | `static void net_put16(unsigned char *p, unsigned short v)` |
| `net_put32` | function | `net/net.c:85` | `static void net_put32(unsigned char *p, unsigned int v)` |
| `net_put_sockaddr` | function | `net/net.c:1251` | `static void net_put_sockaddr(unsigned char *sa, const unsigned char ip[4], unsigned short port)` |
| `net_recv` | function | `net/net.c:994` | `int net_recv(int fd, char *buf, int len)` |
| `net_recv_timeout` | function | `net/net.c:999` | `int net_recv_timeout(int fd, char *buf, int len, unsigned long timeout_ms)` |
| `net_register_symbols` | function | `net/net.c:2370` | `void net_register_symbols(void)` |
| `net_rx_handle_frame` | function | `net/net.c:903` | `void net_rx_handle_frame(const unsigned char *frame, unsigned len)` |
| `net_send` | function | `net/net.c:989` | `int net_send(int fd, const char *buf, int len)` |
| `net_send_bytes` | function | `net/net.c:1460` | `static long net_send_bytes(long fd, const unsigned char *buf, long len,                          ...` |
| `net_sock_alloc` | function | `net/net.c:531` | `static struct net_tcp_sock *net_sock_alloc(void)` |
| `net_sock_index` | function | `net/net.c:547` | `static int net_sock_index(const struct net_tcp_sock *s)` |
| `net_sock_state` | function | `net/net.c:1064` | `int net_sock_state(int fd)` |
| `net_socket_recv_core` | function | `net/net.c:1507` | `static long net_socket_recv_core(long fd, long buf, long len, long flags,                        ...` |
| `net_socket_revents` | function | `net/net.c:1946` | `static unsigned short net_socket_revents(long fd)` |
| `net_store_sockaddr` | function | `net/net.c:1261` | `static long net_store_sockaddr(long addr, long lenp, const unsigned char ip[4],                  ...` |
| `net_sys_accept` | function | `net/net.c:1423` | `long net_sys_accept(long fd, long sockaddr, long addrlen)` |
| `net_sys_accept4` | function | `net/net.c:1441` | `long net_sys_accept4(long fd, long sockaddr, long addrlen, long flags)` |
| `net_sys_bind` | function | `net/net.c:1390` | `long net_sys_bind(long fd, long sockaddr, long addrlen)` |
| `net_sys_close` | function | `net/net.c:1755` | `long net_sys_close(long fd)` |
| `net_sys_connect` | function | `net/net.c:1342` | `long net_sys_connect(long fd, long sockaddr, long addrlen)` |
| `net_sys_dns` | function | `net/net.c:2278` | `long net_sys_dns(long host)` |
| `net_sys_fcntl` | function | `net/net.c:1880` | `long net_sys_fcntl(long fd, long cmd, long arg)` |
| `net_sys_getpeername` | function | `net/net.c:1862` | `long net_sys_getpeername(long fd, long addr, long lenp)` |
| `net_sys_getsockname` | function | `net/net.c:1853` | `long net_sys_getsockname(long fd, long addr, long lenp)` |
| `net_sys_getsockopt` | function | `net/net.c:1806` | `long net_sys_getsockopt(long fd, long level, long name, long val, long lenp)` |
| `net_sys_ioctl` | function | `net/net.c:1912` | `long net_sys_ioctl(long fd, long req, long arg)` |
| `net_sys_is_socket` | function | `net/net.c:1194` | `int net_sys_is_socket(long fd)` |
| `net_sys_is_unix` | function | `net/net.c:1979` | `int net_sys_is_unix(long fd)` |
| `net_sys_listen` | function | `net/net.c:1412` | `long net_sys_listen(long fd, long backlog)` |
| `net_sys_poll` | function | `net/net.c:2233` | `long net_sys_poll(long fds, long nfds, long timeout_ms)` |
| `net_sys_recvfrom` | function | `net/net.c:1570` | `long net_sys_recvfrom(long fd, long buf, long len, long flags, long from, long fromlen)` |
| `net_sys_sendmmsg` | function | `net/net.c:1729` | `long net_sys_sendmmsg(long fd, long vec, long vlen, long flags)` |
| `net_sys_sendmsg` | function | `net/net.c:1614` | `long net_sys_sendmsg(long fd, long msg, long flags)` |
| `net_sys_sendto` | function | `net/net.c:1488` | `long net_sys_sendto(long fd, long buf, long len, long flags, long to, long tolen)` |
| `net_sys_setsockopt` | function | `net/net.c:1771` | `long net_sys_setsockopt(long fd, long level, long name, long val, long len)` |
| `net_sys_shutdown` | function | `net/net.c:1745` | `long net_sys_shutdown(long fd, long how)` |
| `net_sys_socket` | function | `net/net.c:1315` | `long net_sys_socket(long a1, long a2, long a3)` |
| `net_sys_unix_fcntl` | function | `net/net.c:2170` | `long net_sys_unix_fcntl(long fd, long cmd, long arg)` |
| `net_sys_unix_ioctl` | function | `net/net.c:2184` | `long net_sys_unix_ioctl(long fd, long req, long arg)` |
| `net_sys_unix_recv` | function | `net/net.c:2088` | `long net_sys_unix_recv(long fd, long buf, long len, long flags)` |
| `net_sys_unix_revents` | function | `net/net.c:2136` | `int net_sys_unix_revents(long fd)` |
| `net_sys_unix_send` | function | `net/net.c:2097` | `long net_sys_unix_send(long fd, long buf, long len, long flags)` |
| `net_sys_unix_socketpair` | function | `net/net.c:1994` | `long net_sys_unix_socketpair(long family, long type, long protocol, long sv)` |
| `net_tcp_checksum` | function | `net/net.c:556` | `static unsigned short net_tcp_checksum(const unsigned char *src, const unsigned char *dst,       ...` |
| `net_tcp_close` | function | `net/net.c:883` | `static void net_tcp_close(struct net_tcp_sock *s)` |
| `net_tcp_connect_into` | function | `net/net.c:794` | `static int net_tcp_connect_into(struct net_tcp_sock *s, const unsigned char ip[4],               ...` |
| `net_tcp_consumed` | function | `net/net.c:630` | `static void net_tcp_consumed(struct net_tcp_sock *s, unsigned n)` |
| `net_tcp_passive_open` | function | `net/net.c:770` | `static int net_tcp_passive_open(struct net_tcp_sock *ls,         const unsigned char peer[4], uns...` |
| `net_tcp_recv` | function | `net/net.c:847` | `static int net_tcp_recv(struct net_tcp_sock *s, char *buf, int len)` |
| `net_tcp_rx` | function | `net/net.c:637` | `static void net_tcp_rx(const unsigned char *ip, unsigned len)` |
| `net_tcp_send` | function | `net/net.c:821` | `static int net_tcp_send(struct net_tcp_sock *s, const char *buf, int len)` |
| `net_tcp_sock` | struct | `net/net.c:442` | `` |
| `net_tcp_window` | function | `net/net.c:589` | `static unsigned net_tcp_window(const struct net_tcp_sock *s)` |
| `net_tcp_xmit` | function | `net/net.c:593` | `static int net_tcp_xmit(struct net_tcp_sock *s, unsigned flags,                         const uns...` |
| `net_udp_alloc` | function | `net/net.c:1198` | `static struct net_udp_sock *net_udp_alloc(void)` |
| `net_udp_checksum_ok` | function | `net/net.c:572` | `static int net_udp_checksum_ok(const unsigned char *src, const unsigned char *dst,               ...` |
| `net_udp_deliver` | function | `net/net.c:1229` | `static int net_udp_deliver(const unsigned char sip[4], unsigned short sport,                     ...` |
| `net_udp_dgram` | struct | `net/net.c:473` | `` |
| `net_udp_ephemeral` | function | `net/net.c:1213` | `static unsigned short net_udp_ephemeral(void)` |
| `net_udp_send` | function | `net/net.c:240` | `static int net_udp_send(const unsigned char *dip, unsigned short sport,                         u...` |
| `net_udp_sock` | struct | `net/net.c:481` | `` |
| `net_unix_close` | function | `net/net.c:2152` | `static long net_unix_close(long fd)` |
| `net_unix_end` | function | `net/net.c:1990` | `static int net_unix_end(long fd)` |
| `net_unix_of` | function | `net/net.c:1984` | `static struct net_unix_pair *net_unix_of(long fd)` |
| `net_unix_pair` | struct | `net/net.c:499` | `` |
| `net_unix_recv_core` | function | `net/net.c:2052` | `static long net_unix_recv_core(long fd, long buf, long len, long flags,                          ...` |
| `net_unix_take` | function | `net/net.c:2042` | `static unsigned net_unix_take(pipe_ring_t *r, unsigned char *dst,                               u...` |
| `polling` | function | `net/net.c:1047` | `* without polling (the peer's ACK arrives through the driver poll). */ int net_accept(int fd, uns...` |
| `rtl_describe` | function | `net/net.c:46` | `static void rtl_describe(void)` |
| `rtl_start` | function | `net/net.c:45` | `static int rtl_start(void)` |
| `vnet_describe` | function | `net/net.c:47` | `static void vnet_describe(void)` |
| `ANSWER_MS` | macro | `net/net_config.c:15` | `#define ANSWER_MS` |
| `CABLE_MS` | macro | `net/net_config.c:20` | `#define CABLE_MS` |
| `ETH_LEN` | macro | `net/net_config.c:23` | `#define ETH_LEN` |
| `FRAME_LEN` | macro | `net/net_config.c:27` | `#define FRAME_LEN` |
| `IP_LEN` | macro | `net/net_config.c:24` | `#define IP_LEN` |
| `IP_TTL` | macro | `net/net_config.c:26` | `#define IP_TTL` |
| `RENEW_MAX_S` | macro | `net/net_config.c:21` | `#define RENEW_MAX_S` |
| `RESOLV_MAX` | macro | `net/net_config.c:31` | `#define RESOLV_MAX` |
| `RESOLV_PATH` | macro | `net/net_config.c:29` | `#define RESOLV_PATH` |
| `RESOLV_TMP` | macro | `net/net_config.c:30` | `#define RESOLV_TMP` |
| `RETRY_MS` | macro | `net/net_config.c:18` | `#define RETRY_MS` |
| `TRIES_BOOT` | macro | `net/net_config.c:16` | `#define TRIES_BOOT` |
| `TRIES_LATER` | macro | `net/net_config.c:17` | `#define TRIES_LATER` |
| `UDP_LEN` | macro | `net/net_config.c:25` | `#define UDP_LEN` |
| `acquire` | function | `net/net_config.c:147` | `static int acquire(int tries)` |
| `adopt` | function | `net/net_config.c:136` | `static void adopt(void)` |
| `exchange` | function | `net/net_config.c:121` | `static int exchange(int type, int reply_type, const unsigned char *want, const unsigned char *ser...` |
| `is_zero` | function | `net/net_config.c:45` | `static int is_zero(const unsigned char ip[4])` |
| `net_config_dns` | function | `net/net_config.c:49` | `const unsigned char *net_config_dns(void)` |
| `net_config_prefer_dns` | function | `net/net_config.c:68` | `void net_config_prefer_dns(const unsigned char ip[4])` |
| `net_config_renew` | function | `net/net_config.c:191` | `int net_config_renew(void)` |
| `net_config_rx` | function | `net/net_config.c:77` | `void net_config_rx(const unsigned char *data, unsigned len)` |
| `net_config_update` | function | `net/net_config.c:179` | `void net_config_update(int boot)` |
| `net_config_waiting` | function | `net/net_config.c:73` | `int net_config_waiting(void)` |
| `publish_dns` | function | `net/net_config.c:55` | `static void publish_dns(void)` |
| `report` | function | `net/net_config.c:168` | `static void report(void)` |
| `send_request` | function | `net/net_config.c:87` | `static int send_request(int type, const unsigned char *want, const unsigned char *server)` |
| `RTL_MIN_FRAME` | macro | `net/rtl8139.c:99` | `#define RTL_MIN_FRAME` |
| `RTL_REG_9346CR` | macro | `net/rtl8139.c:52` | `#define RTL_REG_9346CR` |
| `RTL_REG_CAPR` | macro | `net/rtl8139.c:50` | `#define RTL_REG_CAPR` |
| `RTL_REG_CBR` | macro | `net/rtl8139.c:51` | `#define RTL_REG_CBR` |
| `RTL_REG_CONFIG1` | macro | `net/rtl8139.c:53` | `#define RTL_REG_CONFIG1` |
| `RTL_REG_CR` | macro | `net/rtl8139.c:46` | `#define RTL_REG_CR` |
| `RTL_REG_RBSTART` | macro | `net/rtl8139.c:49` | `#define RTL_REG_RBSTART` |
| `RTL_REG_TSAD0` | macro | `net/rtl8139.c:48` | `#define RTL_REG_TSAD0` |
| `RTL_REG_TSD0` | macro | `net/rtl8139.c:47` | `#define RTL_REG_TSD0` |
| `RTL_TX_YIELD_EVERY` | macro | `net/rtl8139.c:166` | `#define RTL_TX_YIELD_EVERY` |
| `deleted` | function | `net/rtl8139.c:79` | `* been deleted (a second base/per-ms pair beside ktime's is a second  * clock, and drivers must n...` |
| `inl_port` | function | `net/rtl8139.c:33` | `static unsigned int inl_port(unsigned short port)` |
| `outl_port` | function | `net/rtl8139.c:29` | `static void outl_port(unsigned short port, unsigned int val)` |
| `rtl_counters` | function | `net/rtl8139.c:214` | `void rtl_counters(unsigned int *tx_frames, unsigned int *rx_frames)` |
| `rtl_find` | function | `net/rtl8139.c:58` | `static unsigned short rtl_find(void)` |
| `rtl_get_mac` | function | `net/rtl8139.c:205` | `void rtl_get_mac(unsigned char out[NET_ETH_ALEN])` |
| `rtl_init` | function | `net/rtl8139.c:120` | `void rtl_init(void)` |
| `rtl_iobase` | function | `net/rtl8139.c:210` | `unsigned short rtl_iobase(void)` |
| `rtl_poll` | function | `net/rtl8139.c:238` | `void rtl_poll(void)` |
| `rtl_present` | function | `net/rtl8139.c:107` | `int rtl_present(void)` |
| `rtl_reg16` | function | `net/rtl8139.c:41` | `static unsigned short rtl_reg16(unsigned short off)` |
| `rtl_reg16_w` | function | `net/rtl8139.c:42` | `static void rtl_reg16_w(unsigned short off, unsigned short v)` |
| `rtl_reg32` | function | `net/rtl8139.c:43` | `static unsigned int rtl_reg32(unsigned short off)` |
| `rtl_reg32_w` | function | `net/rtl8139.c:44` | `static void rtl_reg32_w(unsigned short off, unsigned int v)` |
| `rtl_reg8` | function | `net/rtl8139.c:39` | `static unsigned char rtl_reg8(unsigned short off)` |
| `rtl_reg8_w` | function | `net/rtl8139.c:40` | `static void rtl_reg8_w(unsigned short off, unsigned char v)` |
| `rtl_reset` | function | `net/rtl8139.c:111` | `static void rtl_reset(void)` |
| `rtl_send` | function | `net/rtl8139.c:177` | `int rtl_send(const unsigned char *frame, unsigned len)` |
| `rtl_tx_wait` | function | `net/rtl8139.c:168` | `static int rtl_tx_wait(unsigned slot, unsigned long deadline)` |
| `PORT_IO_DEFINED` | macro | `net/tls.c:809` | `#define PORT_IO_DEFINED` |
| `build_client_hello` | function | `net/tls.c:190` | `static int build_client_hello(struct tls_session *s, unsigned char *out)` |
| `client_finish_flight` | function | `net/tls.c:244` | `static int client_finish_flight(struct tls_session *s)` |
| `cmos_read` | function | `net/tls.c:821` | `static inline unsigned char cmos_read(unsigned char reg)` |
| `exchange` | function | `net/tls.c:173` | `* key exchange (ClientHello, ClientKeyExchange) go out in plaintext  * records, as TLS 1.2 requir...` |
| `inb` | function | `net/tls.c:813` | `static inline unsigned char inb(unsigned short port)` |
| `number` | function | `net/tls.c:64` | `* The nonce_explicit is the sequence number (RFC 5288 allows it and * OpenSSL uses it);` |
| `outb` | function | `net/tls.c:810` | `static inline void outb(unsigned short port, unsigned char v)` |
| `parse_certificate` | function | `net/tls.c:370` | `static int parse_certificate(struct tls_session *s,                              const unsigned c...` |
| `parse_server_hello` | function | `net/tls.c:340` | `static int parse_server_hello(struct tls_session *s,                               const unsigned...` |
| `parse_server_key_exchange` | function | `net/tls.c:401` | `static int parse_server_key_exchange(struct tls_session *s,                                      ...` |
| `tls_aad` | function | `net/tls.c:52` | `static void tls_aad(unsigned char aad[13], int type, unsigned long long seq,                     ...` |
| `tls_fail` | function | `net/tls.c:25` | `static void tls_fail(struct tls_session *s, const char *stage, const char *reason)` |
| `tls_fd_of` | function | `net/tls.c:33` | `static int tls_fd_of(const struct tls_session *s)` |
| `tls_free_fd` | function | `net/tls.c:40` | `void tls_free_fd(int fd)` |
| `tls_handshake` | function | `net/tls.c:466` | `int tls_handshake(int fd, const char *host)` |
| `tls_now_days` | function | `net/tls.c:826` | `long tls_now_days(void)` |
| `tls_random` | function | `net/tls.c:795` | `void tls_random(unsigned char *out, unsigned len)` |
| `tls_rdtsc` | function | `net/tls.c:789` | `static inline unsigned long long tls_rdtsc(void)` |
| `tls_read_record` | function | `net/tls.c:114` | `static int tls_read_record(struct tls_session *s, int fd, int deadline_ms)` |
| `tls_recv` | function | `net/tls.c:696` | `int tls_recv(int fd, char *buf, int len)` |
| `tls_send` | function | `net/tls.c:687` | `int tls_send(int fd, const char *buf, int len)` |
| `tls_send_raw_record` | function | `net/tls.c:95` | `static int tls_send_raw_record(struct tls_session *s, int type,                                co...` |
| `tls_send_record` | function | `net/tls.c:66` | `static int tls_send_record(struct tls_session *s, int type,                            const unsi...` |
| `tls_sys_handshake` | function | `net/tls.c:772` | `long tls_sys_handshake(long fd, long host)` |
| `tls_sys_recv` | function | `net/tls.c:782` | `long tls_sys_recv(long fd, long buf, long len)` |
| `tls_sys_send` | function | `net/tls.c:777` | `long tls_sys_send(long fd, long buf, long len)` |
| `TLS_BN_WORDS` | macro | `net/tls_crypto.c:535` | `#define TLS_BN_WORDS` |
| `aes128_encrypt_block` | function | `net/tls_crypto.c:263` | `void aes128_encrypt_block(const unsigned char key[16],                           const unsigned c...` |
| `aes128_gcm_open` | function | `net/tls_crypto.c:487` | `int aes128_gcm_open(const unsigned char key[16],                     const unsigned char salt[4],...` |
| `aes128_gcm_open_core` | function | `net/tls_crypto.c:516` | `int aes128_gcm_open_core(const unsigned char key[16],                          const unsigned cha...` |
| `aes128_gcm_seal` | function | `net/tls_crypto.c:475` | `int aes128_gcm_seal(const unsigned char key[16],                     const unsigned char salt[4],...` |
| `aes128_gcm_seal_core` | function | `net/tls_crypto.c:505` | `int aes128_gcm_seal_core(const unsigned char key[16],                          const unsigned cha...` |
| `aes_key_expand` | function | `net/tls_crypto.c:235` | `static void aes_key_expand(const unsigned char key[16], unsigned rk[44])` |
| `aes_mixcol` | function | `net/tls_crypto.c:253` | `static void aes_mixcol(unsigned a0, unsigned a1, unsigned a2, unsigned a3,                       ...` |
| `aes_xtime` | function | `net/tls_crypto.c:230` | `static unsigned aes_xtime(unsigned x)` |
| `bn_add` | function | `net/tls_crypto.c:559` | `static unsigned bn_add(const unsigned *a, const unsigned *b, unsigned *r, int nw)` |
| `bn_cmp` | function | `net/tls_crypto.c:549` | `static int bn_cmp(const unsigned *a, const unsigned *b, int nw)` |
| `bn_dbl_mod` | function | `net/tls_crypto.c:584` | `static void bn_dbl_mod(const unsigned *a, const unsigned *n, const unsigned *v,                  ...` |
| `bn_from_be` | function | `net/tls_crypto.c:663` | `static void bn_from_be(const unsigned char *bytes, unsigned len,                        unsigned ...` |
| `bn_is_zero` | function | `net/tls_crypto.c:542` | `static int bn_is_zero(const unsigned *a, int nw)` |
| `bn_mont_mul` | function | `net/tls_crypto.c:596` | `static void bn_mont_mul(const unsigned *a, const unsigned *b, const unsigned *n,                 ...` |
| `bn_mont_n0inv` | function | `net/tls_crypto.c:635` | `static unsigned bn_mont_n0inv(unsigned n0)` |
| `bn_mont_r2` | function | `net/tls_crypto.c:643` | `static void bn_mont_r2(const unsigned *n, const unsigned *v, int nw,                        unsig...` |
| `bn_sub` | function | `net/tls_crypto.c:571` | `static unsigned bn_sub(const unsigned *a, const unsigned *b, unsigned *r, int nw)` |
| `bn_to_be` | function | `net/tls_crypto.c:671` | `static void bn_to_be(const unsigned *a, unsigned char *out, unsigned len)` |
| `bn_zero` | function | `net/tls_crypto.c:537` | `static void bn_zero(unsigned *a, int nw)` |

Next: [SYMBOLS_p18.md](SYMBOLS_p18.md)
