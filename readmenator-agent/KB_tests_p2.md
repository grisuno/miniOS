# Subsystem: tests (page 2 of 3)
Previous: [KB_tests.md](KB_tests.md)

## tests/test_minios_png.c
- Doc: Docstring: host test for the shared ring-3 PNG helpers (make test-png).
- Layer: testing
- Language: c
- Symbols:
  - `t_332` (function, line 24) `static void t_332(void)`
  - `t_nearest` (function, line 33) `static void t_nearest(void)`
  - `t_geom` (function, line 58) `static void t_geom(void)`
  - `t_scale` (function, line 70) `static void t_scale(void)`
  - `t_scale_big` (function, line 99) `static void t_scale_big(void)`
  - `t_blit` (function, line 139) `static void t_blit(void)`
  - `t_load` (function, line 157) `static void t_load(void)`
  - `t_policy` (function, line 176) `static void t_policy(void)`
  - `main` (function, line 191) `int main(void)`
  - `CHECK` (macro, line 16) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `progs/minios_png.h`

## tests/test_mip.py
- Doc: host test for the frozen MicroPython installer (make test-mip).
- Layer: testing
- Language: py
- Symbols:
  - `load_mip` (function, line 36) `def load_mip()`
  - `MipPureTests` (class, line 44) `class MipPureTests(TestCase)`
  - `_Handler` (class, line 212) `class _Handler(BaseHTTPRequestHandler)`
  - `MipLiveTests` (class, line 242) `class MipLiveTests(TestCase)`
  - `setUpClass` (method, line 48) `def setUpClass(cls)`
  - `test_split_url_default_port` (method, line 51) `def test_split_url_default_port(self)`
  - `test_split_url_explicit_port_and_query` (method, line 57) `def test_split_url_explicit_port_and_query(self)`
  - `test_split_url_path_defaults_to_root` (method, line 63) `def test_split_url_path_defaults_to_root(self)`
  - `test_split_url_refuses_https` (method, line 66) `def test_split_url_refuses_https(self)`
  - `test_split_https_url_default_port` (method, line 70) `def test_split_https_url_default_port(self)`
  - `test_split_https_url_explicit_port` (method, line 76) `def test_split_https_url_explicit_port(self)`
  - `test_split_https_url_refuses_plain_http` (method, line 82) `def test_split_https_url_refuses_plain_http(self)`
  - `test_parse_url_reports_scheme` (method, line 86) `def test_parse_url_reports_scheme(self)`
  - `test_split_url_refuses_other_schemes` (method, line 96) `def test_split_url_refuses_other_schemes(self)`
  - `test_split_url_refuses_bad_authority` (method, line 101) `def test_split_url_refuses_bad_authority(self)`
  - `test_split_url_refuses_control_chars` (method, line 107) `def test_split_url_refuses_control_chars(self)`
  - `test_module_name_accepts_plain_module` (method, line 112) `def test_module_name_accepts_plain_module(self)`
  - `test_module_name_strips_query` (method, line 116) `def test_module_name_strips_query(self)`
  - `test_module_name_refuses_unsafe_names` (method, line 119) `def test_module_name_refuses_unsafe_names(self)`
  - `test_parse_response_crlf` (method, line 135) `def test_parse_response_crlf(self)`
  - `test_parse_response_bare_lf` (method, line 144) `def test_parse_response_bare_lf(self)`
  - `test_parse_response_rejects_garbage` (method, line 151) `def test_parse_response_rejects_garbage(self)`
  - `test_parse_response_rejects_content_length_mismatch` (method, line 157) `def test_parse_response_rejects_content_length_mismatch(self)`
  - `test_parse_response_refuses_chunked` (method, line 167) `def test_parse_response_refuses_chunked(self)`
  - `test_https_get_needs_minios_on_host` (method, line 173) `def test_https_get_needs_minios_on_host(self)`
  - `test_absolute_url_resolves_path_location` (method, line 177) `def test_absolute_url_resolves_path_location(self)`
  - `test_absolute_url_keeps_absolute_location` (method, line 187) `def test_absolute_url_keeps_absolute_location(self)`
  - `test_absolute_url_keeps_base_scheme` (method, line 197) `def test_absolute_url_keeps_base_scheme(self)`
  - `test_absolute_url_refuses_relative_location` (method, line 207) `def test_absolute_url_refuses_relative_location(self)`
  - `log_message` (method, line 217) `def log_message(self, fmt)`
  - `do_GET` (method, line 220) `def do_GET(self)`
  - `setUpClass` (method, line 246) `def setUpClass(cls)`
  - `tearDownClass` (method, line 261) `def tearDownClass(cls)`
  - `setUp` (method, line 266) `def setUp(self)`
  - `run_in_elf` (method, line 270) `def run_in_elf(self, code)`
  - `combined` (method, line 277) `def combined(self, proc)`
  - `test_install_plain_and_load` (method, line 280) `def test_install_plain_and_load(self)`
  - `test_install_follows_redirect` (method, line 290) `def test_install_follows_redirect(self)`
  - `test_install_404_fails` (method, line 300) `def test_install_404_fails(self)`
  - `test_install_https_needs_minios` (method, line 308) `def test_install_https_needs_minios(self)`
  - `test_install_refuses_chunked` (method, line 319) `def test_install_refuses_chunked(self)`
  - `test_install_refuses_traversal_name` (method, line 327) `def test_install_refuses_traversal_name(self)`
  - `test_install_twice_succeeds` (method, line 334) `def test_install_twice_succeeds(self)`
  - `test_cli_install` (method, line 344) `def test_cli_install(self)`

## tests/test_modifiers.c
- Doc: Docstring: Designated initializers, so adding a member cannot silently
- Layer: testing
- Language: c
- Symbols:
  - `main` (function, line 24) `int main(void)`
  - `CHECK` (macro, line 17) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `headers/drivers/modifiers.h`

## tests/test_notify.c
- Layer: testing
- Language: c
- Symbols:
  - `probe_handler` (function, line 16) `static void probe_handler(const wm_notify_event_t *e)`
  - `main` (function, line 22) `int main(void)`
  - `CHECK` (macro, line 9) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `headers/wm_notify.h`

## tests/test_paint.c
- Doc: Docstring: host test for the paint canvas/PNG contract (make test-paint).
- Layer: testing
- Language: c
- Symbols:
  - `t_clamp` (function, line 30) `static int t_clamp(int v, int lo, int hi)`
  - `t_plot` (function, line 36) `static int t_plot(unsigned char *buf, int w, int h, int x, int y,
                  unsigned char c)`
  - `t_line` (function, line 44) `static int t_line(unsigned char *buf, int w, int h, int x0, int y0, int x1,
                  int...`
  - `t_flood` (function, line 70) `static int t_flood(unsigned char *buf, int w, int h, int x, int y,
                   unsigned ch...`
  - `t_crc_init` (function, line 116) `static void t_crc_init(void)`
  - `t_crc` (function, line 129) `static unsigned long t_crc(const unsigned char *p, unsigned long n)`
  - `t_path_ok` (function, line 138) `static int t_path_ok(const char *p)`
  - `t_nearest` (function, line 155) `static int t_nearest(const unsigned char *pal, unsigned r, unsigned g,
                     unsig...`
  - `test_plot` (function, line 171) `static void test_plot(void)`
  - `test_line` (function, line 188) `static void test_line(void)`
  - `test_flood` (function, line 207) `static void test_flood(void)`
  - `test_png_codec` (function, line 228) `static void test_png_codec(void)`
  - `test_png_layout` (function, line 259) `static void test_png_layout(void)`
  - `test_path` (function, line 273) `static void test_path(void)`
  - `test_nearest` (function, line 287) `static void test_nearest(void)`
  - `main` (function, line 300) `int main(void)`
  - `CHECK` (macro, line 16) `#define CHECK(cond, msg)`
  - `T_W` (macro, line 23) `#define T_W`
  - `T_H` (macro, line 24) `#define T_H`
  - `T_N` (macro, line 25) `#define T_N`
  - `T_PATH_MAX` (macro, line 26) `#define T_PATH_MAX`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`

## tests/test_panic.c
- Doc: Docstring: Host test for headers/panic.h (make test-panic).
- Layer: testing
- Language: c
- Symbols:
  - `always_valid` (function, line 23) `static int always_valid(unsigned long addr)`
  - `never_valid` (function, line 28) `static int never_valid(unsigned long addr)`
  - `deny_valid` (function, line 35) `static int deny_valid(unsigned long addr)`
  - `main` (function, line 39) `int main(void)`
  - `CHECK` (macro, line 16) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `headers/panic.h`

## tests/test_pcache.c
- Doc: Docstring: host test for the page cache store (make test-pcache).
- Layer: testing
- Language: c
- Symbols:
  - `kmalloc` (function, line 19) `void *kmalloc(unsigned long size)`
  - `kfree` (function, line 23) `void kfree(void *ptr)`
  - `kprintf` (function, line 27) `int kprintf(const char *fmt, ...)`
  - `main` (function, line 43) `int main(void)`
  - `CHECK` (macro, line 36) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `fs/pcache.c`, `headers/pcache.h`

## tests/test_pci.c
- Doc: Docstring: Host test for headers/drivers/pci.h (make test-pci).
- Layer: testing
- Language: c
- Symbols:
  - `fake_outl` (function, line 39) `static void fake_outl(unsigned short port, unsigned val)`
  - `fake_inl` (function, line 60) `static unsigned fake_inl(unsigned short port)`
  - `set_dev` (function, line 73) `static void set_dev(unsigned bus, unsigned dev, unsigned func,
                    unsigned id, u...`
  - `main` (function, line 79) `int main(void)`
  - `CHECK` (macro, line 26) `#define CHECK(cond, msg)`
  - `FAKE_BUSES` (macro, line 33) `#define FAKE_BUSES`
  - `FAKE_REGS` (macro, line 34) `#define FAKE_REGS`
- Depends on: `arch/common/libc/stdio.h`, `headers/drivers/pci.h`

## tests/test_pcm.c
- Doc: Host-side unit test for the PCM ring buffer (headers/pcm_ring.h).
- Layer: testing
- Language: c
- Symbols:
  - `t_roundtrip` (function, line 28) `static void t_roundtrip(void)`
  - `t_wrap` (function, line 44) `static void t_wrap(void)`
  - `t_overrun` (function, line 61) `static void t_overrun(void)`
  - `t_underrun` (function, line 75) `static void t_underrun(void)`
  - `t_zero_cap` (function, line 91) `static void t_zero_cap(void)`
  - `lcg_next` (function, line 104) `static unsigned lcg_next(void)`
  - `t_model` (function, line 109) `static void t_model(void)`
  - `main` (function, line 144) `int main(void)`
  - `CHECK` (macro, line 21) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `headers/pcm_ring.h`

## tests/test_percpu_rq.c
- Doc: Docstring: Host test for kernel/percpu_rq.c (make test-percpu-rq).
- Layer: testing
- Language: c
- Symbols:
  - `main` (function, line 24) `int main(void)`
  - `CHECK` (macro, line 17) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `headers/percpu_rq.h`

## tests/test_perm.c
- Doc: Docstring: Host test for kernel/perm.c (make test-perm).
- Layer: testing
- Language: c
- Symbols:
  - `test_owner` (function, line 27) `static void test_owner(void)`
  - `test_group` (function, line 36) `static void test_group(void)`
  - `test_other` (function, line 43) `static void test_other(void)`
  - `test_owner_precedence` (function, line 51) `static void test_owner_precedence(void)`
  - `test_root` (function, line 57) `static void test_root(void)`
  - `test_groups` (function, line 66) `static void test_groups(void)`
  - `main` (function, line 80) `int main(void)`
  - `CHECK` (macro, line 16) `#define CHECK(cond, msg)`
  - `OWNER` (macro, line 23) `#define OWNER`
  - `GROUP` (macro, line 24) `#define GROUP`
  - `OTHER` (macro, line 25) `#define OTHER`
- Depends on: `arch/common/libc/stdio.h`, `headers/perm.h`

## tests/test_pipe.c
- Doc: Docstring: Host test for headers/pipe.h (make test-pipe).
- Layer: testing
- Language: c
- Symbols:
  - `main` (function, line 23) `int main(void)`
  - `CHECK` (macro, line 16) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `headers/pipe.h`

## tests/test_ps2_keymap.c
- Doc: test_ps2_keymap - host suite for the PS/2 set 1 to keysym translator.
- Layer: testing
- Language: c
- Symbols:
  - `check` (function, line 19) `static void check(int cond, const char *name)`
  - `feed_seq` (function, line 29) `static int feed_seq(ps2_state *s, const unsigned char *seq, int n, ps2_key *out)`
  - `press` (function, line 36) `static int press(ps2_state *s, unsigned char code, ps2_key *out)`
  - `release` (function, line 41) `static int release(ps2_state *s, unsigned char code, ps2_key *out)`
  - `test_letters_and_shift` (function, line 45) `static void test_letters_and_shift(void)`
  - `test_caps_lock` (function, line 69) `static void test_caps_lock(void)`
  - `test_punctuation` (function, line 90) `static void test_punctuation(void)`
  - `test_control_key_text` (function, line 111) `static void test_control_key_text(void)`
  - `test_chords_have_no_text` (function, line 128) `static void test_chords_have_no_text(void)`
  - `test_extended_keys` (function, line 150) `static void test_extended_keys(void)`
  - `test_function_keys` (function, line 202) `static void test_function_keys(void)`
  - `test_keypad_num_lock` (function, line 218) `static void test_keypad_num_lock(void)`
  - `test_prefix_sequences` (function, line 263) `static void test_prefix_sequences(void)`
  - `test_fail_closed` (function, line 280) `static void test_fail_closed(void)`
  - `main` (function, line 293) `int main(void)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`, `progs/freedomui/ps2_keymap.h`

## tests/test_randmix.c
- Doc: host test for the getrandom mixer in randmix.h
- Layer: testing
- Language: c
- Symbols:
  - `popcount64` (function, line 18) `static int popcount64(unsigned long x)`
  - `main` (function, line 24) `int main(void)`
  - `CHECK` (macro, line 16) `#define CHECK(c, m)`
- Depends on: `arch/common/libc/stdio.h`, `headers/randmix.h`

## tests/test_rcu.c
- Doc: Docstring: Host test for kernel/rcu.c (make test-rcu).
- Layer: testing
- Language: c
- Symbols:
  - `rcu_host_cpu` (function, line 19) `cpu_t *rcu_host_cpu(void)`
  - `test_cb` (function, line 23) `static void test_cb(void *arg)`
  - `main` (function, line 37) `int main(void)`
  - `CHECK` (macro, line 30) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `headers/rcu.h`

## tests/test_rtc.c
- Doc: host test for the pure date math in drivers/rtc.c
- Layer: testing
- Language: c
- Symbols:
  - `main` (function, line 18) `int main(void)`
  - `CHECK` (macro, line 16) `#define CHECK(c, m)`
- Depends on: `arch/common/libc/stdio.h`, `headers/rtc.h`

## tests/test_sanitize.c
- Doc: Docstring: Host test for sanitize.h (make test-sanitize).
- Layer: testing
- Language: c
- Symbols:
  - `user_range_ok` (function, line 20) `int user_range_ok(unsigned long p, unsigned long len)`
  - `user_str_ok` (function, line 26) `int user_str_ok(unsigned long p, unsigned long maxlen)`
  - `kmemcpy` (function, line 32) `void *kmemcpy(void *dst, const void *src, unsigned long n)`
  - `range_probe` (function, line 48) `static long range_probe(unsigned long p, long len)`
  - `str_probe` (function, line 54) `static long str_probe(unsigned long p)`
  - `copy_probe` (function, line 61) `static long copy_probe(unsigned long uptr, long count, unsigned long elemsz)`
  - `main` (function, line 67) `int main(void)`
  - `EFAULT` (macro, line 13) `#define EFAULT`
  - `CHECK` (macro, line 41) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`, `headers/sanitize.h`

## tests/test_seccomp_bpf.c
- Doc: Docstring: Host test for kernel/seccomp_bpf.c (make test-seccomp-bpf).
- Layer: testing
- Language: c
- Symbols:
  - `data_for` (function, line 34) `static sbpf_data data_for(int nr, unsigned long long a2)`
  - `test_freedom_shape` (function, line 43) `static void test_freedom_shape(void)`
  - `test_check_refusals` (function, line 88) `static void test_check_refusals(void)`
  - `test_scratch_flow` (function, line 130) `static void test_scratch_flow(void)`
  - `test_alu_and_jumps` (function, line 150) `static void test_alu_and_jumps(void)`
  - `test_action_rank` (function, line 199) `static void test_action_rank(void)`
  - `main` (function, line 210) `int main(void)`
  - `CHECK` (macro, line 17) `#define CHECK(cond, msg)`
  - `STMT` (macro, line 21) `#define STMT(c, k)`
  - `JUMP` (macro, line 22) `#define JUMP(c, k, t, f)`
  - `NR_READ` (macro, line 24) `#define NR_READ`
  - `NR_WRITE` (macro, line 25) `#define NR_WRITE`
  - `NR_OPEN` (macro, line 26) `#define NR_OPEN`
  - `NR_MMAP` (macro, line 27) `#define NR_MMAP`
  - `NR_MPROTECT` (macro, line 28) `#define NR_MPROTECT`
  - `PROT_EXEC` (macro, line 29) `#define PROT_EXEC`
  - `ARGS2_OFF` (macro, line 30) `#define ARGS2_OFF`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`, `headers/seccomp_bpf.h`

## tests/test_select_map.c
- Doc: Docstring: Host test for headers/select_map.h (make test-select-map).
- Layer: testing
- Language: c
- Symbols:
  - `test_bit_ops` (function, line 25) `static void test_bit_ops(void)`
  - `test_count_and_build` (function, line 50) `static void test_count_and_build(void)`
  - `test_union_events` (function, line 72) `static void test_union_events(void)`
  - `test_result_classes` (function, line 90) `static void test_result_classes(void)`
  - `test_result_only_requested` (function, line 123) `static void test_result_only_requested(void)`
  - `test_result_hup_read_only` (function, line 142) `static void test_result_hup_read_only(void)`
  - `test_badfd` (function, line 160) `static void test_badfd(void)`
  - `main` (function, line 169) `int main(void)`
  - `CHECK` (macro, line 18) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`, `headers/select_map.h`

## tests/test_settings.c
- Doc: Docstring: test_settings.c -- host proof of the settings rules.
- Layer: testing
- Language: c
- Symbols:
  - `main` (function, line 9) `int main(void)`
  - `CHECK` (macro, line 7) `#define CHECK(c, m)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`, `headers/settings_model.h`

## tests/test_sign.c
- Doc: Docstring: Host test for kernel/ed25519.c plus headers/sign.h.
- Layer: testing
- Language: c
- Symbols:
  - `hexval` (function, line 27) `static unsigned hexval(char c)`
  - `unhex` (function, line 33) `static void unhex(unsigned char *out, const char *in, unsigned n)`
  - `main` (function, line 51) `int main(void)`
  - `CHECK` (macro, line 20) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`, `headers/sign.h`

## tests/test_signal.c
- Doc: Docstring: Host test for the signal ABI and pure helpers
- Layer: testing
- Language: c
- Symbols:
  - `main` (function, line 48) `int main(void)`
  - `CHECK` (macro, line 17) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `headers/ksignal.h`

## tests/test_startmenu.c
- Doc: Docstring: test_startmenu.c -- host proof of the start menu's decisions and of the interface...
- Layer: testing
- Language: c
- Symbols:
  - `test_parse` (function, line 12) `static void test_parse(void)`
  - `test_filter` (function, line 32) `static void test_filter(void)`
  - `test_geometry` (function, line 46) `static void test_geometry(void)`
  - `test_term_font` (function, line 72) `static void test_term_font(const char *path)`
  - `test_font` (function, line 88) `static void test_font(const char *path)`
  - `main` (function, line 112) `int main(int argc, char **argv)`
  - `CHECK` (macro, line 9) `#define CHECK(c, m)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`, `headers/startmenu_model.h`, `headers/ui_font.h`

## tests/test_sync.c
- Doc: Host-side unit test for the blocking sync primitives (kernel/sync.c).
- Layer: testing
- Language: c
- Symbols:
  - `proc_get` (function, line 24) `proc_t *proc_get(int pid)`
  - `schedule` (function, line 30) `void schedule(void)`
  - `fresh_proc` (function, line 44) `static void fresh_proc(int pid)`
  - `fresh_all` (function, line 52) `static void fresh_all(void)`
  - `main` (function, line 63) `int main(void)`
  - `CHECK` (macro, line 37) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `headers/sync.h`

## tests/test_theme.c
- Doc: Docstring: host test for the shared Nuklear theme contract.
- Layer: testing
- Language: c
- Symbols:
  - `tslot` (struct, line 23)
  - `t_name_ok` (function, line 34) `static int t_name_ok(const char *name)`
  - `t_parse_line` (function, line 46) `static int t_parse_line(const char *line, int *idx, long v[3])`
  - `cube_exact` (function, line 74) `static int cube_exact(long v)`
  - `check_theme_file` (function, line 78) `static void check_theme_file(const char *path)`
  - `main` (function, line 107) `int main(void)`
  - `CHECK` (macro, line 16) `#define CHECK(cond, msg)`
  - `X` (macro, line 29) `#define X(k, i)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`, `progs/nuklear/nuklear_theme.h`

## tests/test_tick.c
- Doc: Docstring: Host test for kernel/tick.c (make test-tick).
- Layer: testing
- Language: c
- Symbols:
  - `rec_a` (function, line 24) `static void rec_a(void *ctx)`
  - `rec_b` (function, line 31) `static void rec_b(void *ctx)`
  - `rec_d` (function, line 38) `static void rec_d(void *ctx)`
  - `dummy` (function, line 47) `static void dummy(void *ctx)`
  - `main` (function, line 52) `int main(void)`
  - `CHECK` (macro, line 17) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `headers/tick.h`

## tests/test_tty.c
- Layer: testing
- Language: c
- Symbols:
  - `collect` (function, line 17) `static void collect(int c)`
  - `collect_sig` (function, line 25) `static void collect_sig(int pgid, int sig)`
  - `check` (function, line 32) `static void check(int cond, const char *what)`
  - `check_ready` (function, line 41) `static void check_ready(tty_t *t, const char *want, const char *what)`
  - `feed_str` (function, line 49) `static void feed_str(tty_t *t, const char *s)`
  - `main` (function, line 53) `int main(void)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`, `headers/tty.h`

## tests/test_usbblk.c
- Doc: Docstring: Host test for the USB mass-storage driver (make test-usbblk).
- Layer: testing
- Language: c
- Symbols:
  - `device_register` (function, line 20) `int device_register(device_t *dev)`
  - `device_find` (function, line 26) `device_t *device_find(const char *name)`
  - `main` (function, line 43) `int main(void)`
  - `CHECK` (macro, line 36) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `drivers/usbblk.c`, `drivers/xhci.c`, `headers/driver.h`, `headers/drivers/usbblk.h`

## tests/test_usbhid.c
- Doc: Docstring: Host test for the USB HID driver (make test-usbhid).
- Layer: testing
- Language: c
- Symbols:
  - `kbd_feed_scancode` (function, line 22) `int kbd_feed_scancode(unsigned char sc)`
  - `kbd_q_push` (function, line 30) `void kbd_q_push(unsigned char c)`
  - `check_usage` (function, line 48) `static void check_usage(unsigned usage, unsigned char want_sc, int want_e0,
                     ...`
  - `main` (function, line 59) `int main(void)`
  - `CHECK` (macro, line 41) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`, `drivers/usbhid.c`, `drivers/xhci.c`, `headers/drivers/usbhid.h`

## tests/test_utf8.c
- Doc: Docstring: Host test for headers/utf8.h (make test-utf8).
- Layer: testing
- Language: c
- Symbols:
  - `dec` (function, line 24) `static int dec(const unsigned char *s, int len, unsigned long *cp)`
  - `main` (function, line 29) `int main(void)`
  - `CHECK` (macro, line 17) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `progs/utf8.h`

## tests/test_vedit_build.c
- Doc: Docstring: Host test for the vedit IDE build contract (make test-vedit).
- Layer: testing
- Language: c
- Symbols:
  - `t_has_ext` (function, line 40) `static int t_has_ext(const char *fname, const char *ext)`
  - `t_base_of` (function, line 51) `static int t_base_of(const char *fname, char *dst, size_t cap)`
  - `t_join` (function, line 71) `static int t_join(const char *dir, const char *base, const char *ext,
                  char *dst...`
  - `t_link_fmt` (function, line 87) `static int t_link_fmt(const char *s)`
  - `t_lang_of` (function, line 101) `static int t_lang_of(const char *fname)`
  - `t_run_kind` (function, line 121) `static int t_run_kind(const char *fname)`
  - `t_str_case` (function, line 131) `static void t_str_case(char *s, int mode)`
  - `t_transpose` (function, line 157) `static void t_transpose(char *s, int len, int pos)`
  - `t_mclass` (function, line 166) `static int t_mclass(int c, const char *cls)`
  - `t_matom` (function, line 188) `static int t_matom(const char *pat, int c, int *atom_len)`
  - `t_mhere` (function, line 211) `static int t_mhere(const char *text, const char *pat, int *mlen)`
  - `t_magic` (function, line 268) `static int t_magic(const char *text, const char *pat, int *mlen)`
  - `t_cmd` (function, line 299) `static int t_cmd(const char *name)`
  - `t_parse_key` (function, line 312) `static int t_parse_key(const char *s)`
  - `main` (function, line 345) `int main(void)`
  - `CHECK` (macro, line 33) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`

## tests/test_vma.c
- Doc: Host-side unit test for the VMA red-black tree (vma.c).
- Layer: testing
- Language: c
- Symbols:
  - `black_height` (function, line 27) `static int black_height(const vma_node_t *n)`
  - `tree_valid` (function, line 38) `static int tree_valid(const vma_node_t *root)`
  - `count_nodes` (function, line 75) `static int count_nodes(const vma_node_t *root)`
  - `test_insert_find_delete` (function, line 89) `static void test_insert_find_delete(void)`
  - `test_pool_exhaustion` (function, line 136) `static void test_pool_exhaustion(void)`
  - `test_full_drain` (function, line 153) `static void test_full_drain(void)`
  - `test_file_tags_and_containing` (function, line 167) `static void test_file_tags_and_containing(void)`
  - `test_node_recycling` (function, line 201) `static void test_node_recycling(void)`
  - `main` (function, line 231) `int main(void)`
  - `CHECK` (macro, line 20) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `headers/vma.h`


Next: [KB_tests_p3.md](KB_tests_p3.md)
