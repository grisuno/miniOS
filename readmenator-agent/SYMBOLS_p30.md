# Symbols (page 30 of 36)
Previous: [SYMBOLS_p29.md](SYMBOLS_p29.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `ex_project` | function | `progs/src/bxexplore.c:76` | `void ex_project(int ex, int ez, int ey, int *sx, int *sy, int *sf)` |
| `ex_step` | function | `progs/src/bxexplore.c:162` | `void ex_step(int dir)` |
| `ex_world_x` | function | `progs/src/bxexplore.c:66` | `int ex_world_x(int cell)` |
| `ex_world_z` | function | `progs/src/bxexplore.c:71` | `int ex_world_z(int cell)` |
| `main` | function | `progs/src/bxexplore.c:213` | `int main(int argc, char **argv)` |
| `CP_BUF_SIZE` | macro | `progs/src/cp.c:7` | `#define CP_BUF_SIZE` |
| `CP_EXIT_FAIL` | macro | `progs/src/cp.c:8` | `#define CP_EXIT_FAIL` |
| `fclose` | function | `progs/src/cp.c:3` | `int fclose();` |
| `fopen` | function | `progs/src/cp.c:2` | `void *fopen();` |
| `fread` | function | `progs/src/cp.c:4` | `int fread();` |
| `fwrite` | function | `progs/src/cp.c:5` | `int fwrite();` |
| `main` | function | `progs/src/cp.c:10` | `int main(int argc, char **argv)` |
| `printf` | function | `progs/src/cp.c:1` | `int printf();` |
| `_start` | function | `progs/src/cpl.c:16` | `void _start(void)` |
| `exit_now` | function | `progs/src/cpl.c:12` | `static void exit_now(long code)` |
| `read_cpl` | function | `progs/src/cpl.c:6` | `static long read_cpl(void)` |
| `main` | function | `progs/src/cvmfmt.c:19` | `int main(void)` |
| `ex_exit` | function | `progs/src/execho.c:24` | `static void ex_exit(long code)` |
| `ex_fail` | function | `progs/src/execho.c:29` | `static void ex_fail(int step)` |
| `ex_write` | function | `progs/src/execho.c:20` | `static void ex_write(const char *s, unsigned long len)` |
| `lmain` | function | `progs/src/execho.c:37` | `int lmain(void)` |
| `path` | function | `progs/src/execho.c:7` | `* execs a ghost path (must fail -2, exits 42). The parent checks  * both wait4 results with Linux...` |
| `program` | function | `progs/src/execho.c:5` | `* * Proves the UNIX process composition the kernel lacked: a child * produced by fork replaces its image with execve...` |
| `et_exit` | function | `progs/src/execthr.c:19` | `static void et_exit(long code)` |
| `et_sc` | function | `progs/src/execthr.c:11` | `static long et_sc(long n, long a1, long a2, long a3)` |
| `et_thread` | function | `progs/src/execthr.c:27` | `static void et_thread(void)` |
| `lmain` | function | `progs/src/execthr.c:33` | `int lmain(void)` |
| `fib` | function | `progs/src/fib.c:1` | `int fib(int n)` |
| `main` | function | `progs/src/fib.c:6` | `int main(void)` |
| `SYS_close` | macro | `progs/src/forktest.c:32` | `#define SYS_close` |
| `SYS_exit` | macro | `progs/src/forktest.c:36` | `#define SYS_exit` |
| `SYS_fork` | macro | `progs/src/forktest.c:35` | `#define SYS_fork` |
| `SYS_pipe` | macro | `progs/src/forktest.c:33` | `#define SYS_pipe` |
| `SYS_read` | macro | `progs/src/forktest.c:30` | `#define SYS_read` |
| `SYS_wait4` | macro | `progs/src/forktest.c:37` | `#define SYS_wait4` |
| `SYS_write` | macro | `progs/src/forktest.c:31` | `#define SYS_write` |
| `SYS_yield` | macro | `progs/src/forktest.c:34` | `#define SYS_yield` |
| `_start` | function | `progs/src/forktest.c:56` | `void _start(void)` |
| `fx_exit` | function | `progs/src/forktest.c:51` | `static void fx_exit(long code)` |
| `fx_strlen` | function | `progs/src/forktest.c:41` | `static unsigned long fx_strlen(const char *s)` |
| `fx_syscall6` | function | `progs/src/forktest.c:17` | `static long fx_syscall6(long n, long a1, long a2, long a3, long a4, long a5, long a6)` |
| `fx_write` | function | `progs/src/forktest.c:47` | `static void fx_write(const char *s)` |
| `this` | function | `progs/src/forktest.c:115` | `* this (and the child's closes must survive below). */ fx_syscall6(SYS_close, pfd[1], 0, 0, 0, 0, 0);` |
| `FP_ITERS` | macro | `progs/src/fptest.c:38` | `#define FP_ITERS` |
| `fp_slot_t` | struct | `progs/src/fptest.c:56` | `` |
| `gettid` | function | `progs/src/fptest.c:21` | `* * The same run smokes gettid (Phase 0.4: the two workers must observe * distinct tids, never the constant 1) and...` |
| `main` | function | `progs/src/fptest.c:148` | `int main(void)` |
| `raw_getrandom` | function | `progs/src/fptest.c:52` | `static long raw_getrandom(void *buf, unsigned long n)` |
| `raw_gettid` | function | `progs/src/fptest.c:48` | `static long raw_gettid(void)` |
| `read_mxcsr` | function | `progs/src/fptest.c:42` | `static unsigned int read_mxcsr(void)` |
| `stack_align_canary` | function | `progs/src/fptest.c:78` | `static void stack_align_canary(void)` |
| `worker` | function | `progs/src/fptest.c:84` | `static void *worker(void *p)` |
| `FREEDOM_ATTR_MAX` | macro | `progs/src/freedom.c:85` | `#define FREEDOM_ATTR_MAX` |
| `FREEDOM_BUF` | macro | `progs/src/freedom.c:80` | `#define FREEDOM_BUF` |
| `FREEDOM_CHUNK_MAX` | macro | `progs/src/freedom.c:81` | `#define FREEDOM_CHUNK_MAX` |
| `FREEDOM_CSS_BUF` | macro | `progs/src/freedom.c:83` | `#define FREEDOM_CSS_BUF` |
| `FREEDOM_CSS_MAX` | macro | `progs/src/freedom.c:82` | `#define FREEDOM_CSS_MAX` |
| `FREEDOM_DOM_BUF` | macro | `progs/src/freedom.c:84` | `#define FREEDOM_DOM_BUF` |
| `FREEDOM_HDR_MAX` | macro | `progs/src/freedom.c:79` | `#define FREEDOM_HDR_MAX` |
| `FREEDOM_HOPS_MAX` | macro | `progs/src/freedom.c:78` | `#define FREEDOM_HOPS_MAX` |
| `FREEDOM_LINE_MAX` | macro | `progs/src/freedom.c:86` | `#define FREEDOM_LINE_MAX` |
| `append` | function | `progs/src/freedom.c:170` | `static int append(char *dst, int pos, char *src, int cap)` |
| `atoi` | function | `progs/src/freedom.c:155` | `static int atoi(char *s)` |
| `body_byte` | function | `progs/src/freedom.c:635` | `static void body_byte(int c)` |
| `ci_eq` | function | `progs/src/freedom.c:197` | `static int ci_eq(char *a, char *b)` |
| `ci_index` | function | `progs/src/freedom.c:207` | `static int ci_index(char *s, char *needle)` |
| `ci_lower` | function | `progs/src/freedom.c:180` | `static int ci_lower(int c)` |
| `ci_starts` | function | `progs/src/freedom.c:186` | `static int ci_starts(char *s, char *pre)` |
| `classify_tag` | function | `progs/src/freedom.c:550` | `static void classify_tag(void)` |
| `close` | function | `progs/src/freedom.c:60` | `int close(int fd);` |
| `connect` | function | `progs/src/freedom.c:57` | `int connect(int fd, void *addr, int addrlen);` |
| `css_append` | function | `progs/src/freedom.c:487` | `static void css_append(char *s, int n)` |
| `css_line` | function | `progs/src/freedom.c:493` | `static void css_line(char *s)` |
| `curlfree` | function | `progs/src/freedom.c:4` | `* spirit of curlfree (http.c + htmlfilter.c): a bounded header phase, * Content-Length or EOF body reading...` |
| `dom_append` | function | `progs/src/freedom.c:498` | `static void dom_append(char *s, int n)` |
| `dom_nl` | function | `progs/src/freedom.c:508` | `static void dom_nl(void)` |
| `dom_space` | function | `progs/src/freedom.c:504` | `static void dom_space(void)` |
| `fetch` | function | `progs/src/freedom.c:864` | `static int fetch(char *host, char *path, int port)` |
| `fetch_css` | function | `progs/src/freedom.c:1035` | `static void fetch_css(char *host, char *path)` |
| `has_scheme` | function | `progs/src/freedom.c:230` | `static int has_scheme(char *s)` |
| `head_line` | function | `progs/src/freedom.c:800` | `static void head_line(char *line)` |
| `is_void_tag` | function | `progs/src/freedom.c:538` | `static int is_void_tag(void)` |
| `looks_like_url` | function | `progs/src/freedom.c:216` | `static int looks_like_url(char *s)` |
| `main` | function | `progs/src/freedom.c:1133` | `int main(int argc, char **argv)` |
| `make_search` | function | `progs/src/freedom.c:246` | `static void make_search(char *out, char *query, int cap)` |
| `memcpy` | function | `progs/src/freedom.c:73` | `int memcpy(char *dst, char *src, int n);` |
| `memset` | function | `progs/src/freedom.c:74` | `int memset(char *dst, int c, int n);` |
| `net_dns_resolve` | function | `progs/src/freedom.c:45` | `int net_dns_resolve(const char *host);` |
| `parse_head` | function | `progs/src/freedom.c:825` | `static void parse_head(void)` |
| `print_css_dump` | function | `progs/src/freedom.c:1117` | `static void print_css_dump(void)` |
| `print_dom_dump` | function | `progs/src/freedom.c:1126` | `static void print_dom_dump(void)` |
| `printf` | function | `progs/src/freedom.c:67` | `int printf(char *fmt, ...);` |
| `put_text` | function | `progs/src/freedom.c:431` | `static void put_text(int c)` |
| `put_utf` | function | `progs/src/freedom.c:381` | `static void put_utf(int c)` |
| `put_ws` | function | `progs/src/freedom.c:370` | `static void put_ws(void)` |
| `putchar` | function | `progs/src/freedom.c:75` | `int putchar(int c);` |
| `puts` | function | `progs/src/freedom.c:68` | `int puts(char *s);` |
| `record_attr` | function | `progs/src/freedom.c:513` | `static void record_attr(void)` |
| `recv_body` | function | `progs/src/freedom.c:847` | `static int recv_body(int fd, char *buf, int len)` |
| `recvfrom` | function | `progs/src/freedom.c:59` | `int recvfrom(int fd, char *buf, int len, int flags, void *from, int *fromlen);` |
| `resolve_redirect` | function | `progs/src/freedom.c:317` | `static int resolve_redirect(void)` |
| `send_all` | function | `progs/src/freedom.c:853` | `static int send_all(int fd, char *buf, int len)` |
| `sendto` | function | `progs/src/freedom.c:58` | `int sendto(int fd, char *buf, int len, int flags, void *to, int tolen);` |
| `socket` | function | `progs/src/freedom.c:56` | `int socket(int domain, int type, int proto);` |
| `split_url` | function | `progs/src/freedom.c:270` | `static int split_url(char *url)` |
| `strchr` | function | `progs/src/freedom.c:70` | `char *strchr(char *s, int c);` |
| `strcmp` | function | `progs/src/freedom.c:71` | `int strcmp(char *a, char *b);` |
| `strlen` | function | `progs/src/freedom.c:69` | `int strlen(char *s);` |
| `strncmp` | function | `progs/src/freedom.c:72` | `int strncmp(char *a, char *b, int n);` |
| `tls_close` | function | `progs/src/freedom.c:62` | `static int tls_close(int fd)` |
| `tls_handshake` | function | `progs/src/freedom.c:46` | `int tls_handshake(int fd, char *host);` |
| `tls_recv` | function | `progs/src/freedom.c:48` | `int tls_recv(int fd, char *buf, int len);` |
| `tls_send` | function | `progs/src/freedom.c:47` | `int tls_send(int fd, char *buf, int len);` |
| `FreedomWlConfig` | struct | `progs/src/freedom_wl.c:78` | `` |
| `WL_BODY_CAP` | macro | `progs/src/freedom_wl.c:56` | `#define WL_BODY_CAP` |
| `WL_COLS` | macro | `progs/src/freedom_wl.c:51` | `#define WL_COLS` |
| `WL_ENT_MAX` | macro | `progs/src/freedom_wl.c:67` | `#define WL_ENT_MAX` |
| `WL_FONT_H` | macro | `progs/src/freedom_wl.c:65` | `#define WL_FONT_H` |
| `WL_FONT_W` | macro | `progs/src/freedom_wl.c:64` | `#define WL_FONT_W` |
| `WL_HDR_MAX` | macro | `progs/src/freedom_wl.c:57` | `#define WL_HDR_MAX` |
| `WL_HOPS_MAX` | macro | `progs/src/freedom_wl.c:63` | `#define WL_HOPS_MAX` |
| `WL_HOST_MAX` | macro | `progs/src/freedom_wl.c:60` | `#define WL_HOST_MAX` |
| `WL_LINES_MAX` | macro | `progs/src/freedom_wl.c:54` | `#define WL_LINES_MAX` |
| `WL_LINE_LEN` | macro | `progs/src/freedom_wl.c:55` | `#define WL_LINE_LEN` |
| `WL_NET_BUF` | macro | `progs/src/freedom_wl.c:58` | `#define WL_NET_BUF` |
| `WL_PATH_MAX` | macro | `progs/src/freedom_wl.c:61` | `#define WL_PATH_MAX` |
| `WL_REQ_MAX` | macro | `progs/src/freedom_wl.c:59` | `#define WL_REQ_MAX` |
| `WL_ROWS` | macro | `progs/src/freedom_wl.c:52` | `#define WL_ROWS` |
| `WL_TAG_MAX` | macro | `progs/src/freedom_wl.c:66` | `#define WL_TAG_MAX` |
| `WL_TEXT_ROWS` | macro | `progs/src/freedom_wl.c:53` | `#define WL_TEXT_ROWS` |
| `WL_URL_MAX` | macro | `progs/src/freedom_wl.c:62` | `#define WL_URL_MAX` |
| `freedom_wl_build_palette` | function | `progs/src/freedom_wl.c:1134` | `static long freedom_wl_build_palette(unsigned char *pal, long cap)` |
| `freedom_wl_clip_rect` | function | `progs/src/freedom_wl.c:198` | `static long freedom_wl_clip_rect(FreedomWlConfig *c, long *x, long *y, long *w, long *h)` |
| `freedom_wl_default` | function | `progs/src/freedom_wl.c:160` | `static FreedomWlConfig freedom_wl_default(void)` |
| `freedom_wl_frame_bytes` | function | `progs/src/freedom_wl.c:229` | `static long freedom_wl_frame_bytes(FreedomWlConfig *c, long w, long h)` |
| `freedom_wl_host_probe` | function | `progs/src/freedom_wl.c:1797` | `int freedom_wl_host_probe(FreedomWlConfig *c)` |
| `freedom_wl_keysym` | function | `progs/src/freedom_wl.c:248` | `static long freedom_wl_keysym(FreedomWlConfig *c, long sc)` |
| `freedom_wl_sanitize_utf8` | function | `progs/src/freedom_wl.c:288` | `static long freedom_wl_sanitize_utf8(char *s, long cap)` |
| `freedom_wl_selftest` | function | `progs/src/freedom_wl.c:1714` | `static long freedom_wl_selftest(void)` |
| `freedom_wl_surface_attach` | function | `progs/src/freedom_wl.c:131` | `static long freedom_wl_surface_attach(FreedomWlConfig *c)` |
| `freedom_wl_surface_id` | function | `progs/src/freedom_wl.c:116` | `static long freedom_wl_surface_id(void)` |
| `freedom_wl_sys_kbd` | function | `progs/src/freedom_wl.c:1185` | `static long freedom_wl_sys_kbd(void)` |
| `freedom_wl_sys_kbd_raw` | function | `progs/src/freedom_wl.c:1199` | `static long freedom_wl_sys_kbd_raw(long on)` |
| `freedom_wl_sys_mouse` | function | `progs/src/freedom_wl.c:1178` | `static long freedom_wl_sys_mouse(long *m)` |
| `freedom_wl_sys_palette` | function | `progs/src/freedom_wl.c:1171` | `static long freedom_wl_sys_palette(unsigned char *pal)` |
| `freedom_wl_sys_present` | function | `progs/src/freedom_wl.c:1157` | `static long freedom_wl_sys_present(long buf, long origin)` |
| `freedom_wl_sys_title` | function | `progs/src/freedom_wl.c:1164` | `static long freedom_wl_sys_title(char *t)` |
| `freedom_wl_sys_vga_mode` | function | `progs/src/freedom_wl.c:1192` | `static long freedom_wl_sys_vga_mode(long on)` |
| `freedom_wl_sys_yield` | function | `progs/src/freedom_wl.c:1206` | `static long freedom_wl_sys_yield(void)` |
| `freedom_wl_title_ok` | function | `progs/src/freedom_wl.c:361` | `static long freedom_wl_title_ok(FreedomWlConfig *c, char *t, long n)` |
| `main` | function | `progs/src/freedom_wl.c:1832` | `int main(int argc, char **argv)` |
| `net_dns_resolve` | function | `progs/src/freedom_wl.c:43` | `int net_dns_resolve(const char *host);` |
| `nk_glyph_cp` | function | `progs/src/freedom_wl.c:44` | `const unsigned char *nk_glyph_cp(unsigned long cp);` |
| `present_buf` | type_alias | `progs/src/freedom_wl.c:78` | `typedef struct FreedomWlConfig { long present_buf;` |
| `tls_close` | function | `progs/src/freedom_wl.c:48` | `void tls_close(int fd);` |
| `tls_handshake` | function | `progs/src/freedom_wl.c:45` | `int tls_handshake(int fd, char *host);` |
| `tls_recv` | function | `progs/src/freedom_wl.c:47` | `int tls_recv(int fd, char *buf, int len);` |
| `tls_send` | function | `progs/src/freedom_wl.c:46` | `int tls_send(int fd, char *buf, int len);` |
| `wl_append` | function | `progs/src/freedom_wl.c:406` | `static long wl_append(char *dst, long pos, char *src, long cap)` |
| `wl_browse` | function | `progs/src/freedom_wl.c:1633` | `static long wl_browse(FreedomWlConfig *c)` |
| `wl_ci_contains` | function | `progs/src/freedom_wl.c:455` | `static long wl_ci_contains(char *s, char *needle)` |
| `wl_ci_lower` | function | `progs/src/freedom_wl.c:429` | `static long wl_ci_lower(long ch)` |
| `wl_ci_starts` | function | `progs/src/freedom_wl.c:437` | `static long wl_ci_starts(char *s, char *pre)` |
| `wl_copy` | function | `progs/src/freedom_wl.c:372` | `static long wl_copy(char *dst, char *src, long cap)` |
| `wl_fetch_raw` | function | `progs/src/freedom_wl.c:1305` | `static long wl_fetch_raw(FreedomWlConfig *c, char *host, char *path, long port, long secure)` |
| `wl_filter_wrap` | function | `progs/src/freedom_wl.c:742` | `static long wl_filter_wrap(FreedomWlConfig *c, char *body, long n, char *lines, long maxlines, lo...` |
| `wl_has_scheme` | function | `progs/src/freedom_wl.c:469` | `static long wl_has_scheme(char *s)` |
| `wl_looks_like_url` | function | `progs/src/freedom_wl.c:495` | `static long wl_looks_like_url(char *s)` |
| `wl_make_search` | function | `progs/src/freedom_wl.c:514` | `static long wl_make_search(char *out, char *query, long cap)` |
| `wl_parse_headers` | function | `progs/src/freedom_wl.c:1213` | `static long wl_parse_headers(FreedomWlConfig *c, char *hdr, long *status, long *clen, long *hascl...` |
| `wl_render` | function | `progs/src/freedom_wl.c:1540` | `static long wl_render(FreedomWlConfig *c, long off)` |
| `wl_resolve_redirect` | function | `progs/src/freedom_wl.c:611` | `static long wl_resolve_redirect(FreedomWlConfig *c, char *loc, long secure, char *host, char *pat...` |
| `wl_scroll_clamp` | function | `progs/src/freedom_wl.c:691` | `static long wl_scroll_clamp(FreedomWlConfig *c, long off, long nlines)` |
| `wl_split_url` | function | `progs/src/freedom_wl.c:546` | `static long wl_split_url(FreedomWlConfig *c, char *url, char *host, char *path, long *port, long ...` |
| `wl_status_text` | function | `progs/src/freedom_wl.c:1046` | `static long wl_status_text(FreedomWlConfig *c, char *host, long nbytes, long off, long nlines, ch...` |
| `wl_strlen` | function | `progs/src/freedom_wl.c:390` | `static long wl_strlen(char *s, long cap)` |
| `errno` | variable | `progs/src/ftest.c:10` | `extern int errno;` |
| `exit` | function | `progs/src/ftest.c:7` | `extern void exit(int code);` |
| `fopen` | function | `progs/src/ftest.c:11` | `extern void *fopen(const char *path, const char *mode);` |
| `fprintf` | function | `progs/src/ftest.c:4` | `extern int fprintf(void *stream, const char *fmt, ...);` |
| `main` | function | `progs/src/ftest.c:13` | `int main(int argc, char **argv)` |
| `printf` | function | `progs/src/ftest.c:6` | `extern int printf(const char *fmt, ...);` |
| `snprintf` | function | `progs/src/ftest.c:5` | `extern int snprintf(char *buf, unsigned long size, const char *fmt, ...);` |
| `stderr` | variable | `progs/src/ftest.c:9` | `extern void *stderr;` |
| `stdout` | variable | `progs/src/ftest.c:8` | `extern void *stdout;` |
| `GT_SYS_execve` | macro | `progs/src/getty.c:44` | `#define GT_SYS_execve` |
| `GT_SYS_exit` | macro | `progs/src/getty.c:46` | `#define GT_SYS_exit` |
| `GT_SYS_ioctl` | macro | `progs/src/getty.c:41` | `#define GT_SYS_ioctl` |
| `GT_SYS_nanosleep` | macro | `progs/src/getty.c:45` | `#define GT_SYS_nanosleep` |
| `GT_SYS_read` | macro | `progs/src/getty.c:42` | `#define GT_SYS_read` |
| `GT_SYS_write` | macro | `progs/src/getty.c:43` | `#define GT_SYS_write` |
| `gt_entry` | function | `progs/src/getty.c:91` | `void gt_entry(long argc, char **argv)` |
| `gt_line_mode` | function | `progs/src/getty.c:60` | `static void gt_line_mode(void)` |
| `gt_note` | struct | `progs/src/getty.c:15` | `` |
| `gt_read_line` | function | `progs/src/getty.c:74` | `static void gt_read_line(char *buf, unsigned cap)` |
| `gt_strlen` | function | `progs/src/getty.c:48` | `static unsigned long gt_strlen(const char *s)` |
| `gt_syscall6` | function | `progs/src/getty.c:28` | `static long gt_syscall6(long n, long a1, long a2, long a3, long a4, long a5, long a6)` |
| `gt_write` | function | `progs/src/getty.c:54` | `static void gt_write(const char *s)` |
| `root` | function | `progs/src/getty.c:4` | `* * The serial console starts as root (docs/spec/users.md);` |
| `GREP_CASE_GAP` | macro | `progs/src/grep.c:27` | `#define GREP_CASE_GAP` |
| `GREP_CHUNK` | macro | `progs/src/grep.c:19` | `#define GREP_CHUNK` |
| `GREP_ERROR` | macro | `progs/src/grep.c:26` | `#define GREP_ERROR` |
| `GREP_LINE_MAX` | macro | `progs/src/grep.c:18` | `#define GREP_LINE_MAX` |
| `GREP_MATCH` | macro | `progs/src/grep.c:24` | `#define GREP_MATCH` |
| `GREP_NOMATCH` | macro | `progs/src/grep.c:25` | `#define GREP_NOMATCH` |
| `GREP_OPT_C` | macro | `progs/src/grep.c:21` | `#define GREP_OPT_C` |
| `GREP_OPT_I` | macro | `progs/src/grep.c:23` | `#define GREP_OPT_I` |
| `GREP_OPT_N` | macro | `progs/src/grep.c:20` | `#define GREP_OPT_N` |
| `GREP_OPT_V` | macro | `progs/src/grep.c:22` | `#define GREP_OPT_V` |
| `fclose` | function | `progs/src/grep.c:14` | `int fclose();` |
| `fopen` | function | `progs/src/grep.c:13` | `void *fopen();` |
| `fread` | function | `progs/src/grep.c:15` | `int fread();` |
| `grep_contains` | function | `progs/src/grep.c:34` | `int grep_contains(char *line, char *pat, int fold)` |
| `grep_line` | function | `progs/src/grep.c:55` | `int grep_line(char *line, char *pat, int flags, char *name, int number, int multi)` |
| `grep_lower` | function | `progs/src/grep.c:29` | `int grep_lower(int c)` |
| `main` | function | `progs/src/grep.c:66` | `int main(int argc, char **argv)` |
| `read` | function | `progs/src/grep.c:16` | `int read();` |
| `strcmp` | function | `progs/src/grep.c:11` | `int strcmp();` |
| `strlen` | function | `progs/src/grep.c:12` | `int strlen();` |
| `substring` | function | `progs/src/grep.c:2` | `* Prints each line containing the pattern as a plain substring (no regular * expressions). -n prefixes line numbers...` |
| `HEAD_BUF_SIZE` | macro | `progs/src/head.c:15` | `#define HEAD_BUF_SIZE` |
| `HEAD_DEFAULT_LINES` | macro | `progs/src/head.c:16` | `#define HEAD_DEFAULT_LINES` |
| `HEAD_FAIL` | macro | `progs/src/head.c:17` | `#define HEAD_FAIL` |
| `HEAD_MAX_LINES` | macro | `progs/src/head.c:18` | `#define HEAD_MAX_LINES` |
| `fclose` | function | `progs/src/head.c:10` | `int fclose();` |
| `fopen` | function | `progs/src/head.c:9` | `void *fopen();` |
| `fread` | function | `progs/src/head.c:11` | `int fread();` |
| `head_file` | function | `progs/src/head.c:33` | `int head_file(char *name, int limit, int use_stdin)` |
| `head_parse` | function | `progs/src/head.c:20` | `int head_parse(char *s)` |
| `main` | function | `progs/src/head.c:60` | `int main(int argc, char **argv)` |
| `printf` | function | `progs/src/head.c:7` | `int printf();` |
| `putchar` | function | `progs/src/head.c:13` | `int putchar();` |
| `read` | function | `progs/src/head.c:12` | `int read();` |
| `strcmp` | function | `progs/src/head.c:8` | `int strcmp();` |
| `main` | function | `progs/src/hello.c:4` | `int main(int argc, char **argv)` |
| `printf` | function | `progs/src/hello.c:2` | `extern int printf(const char *fmt, ...);` |
| `atoi` | function | `progs/src/http.c:18` | `int atoi(char *s)` |
| `close` | function | `progs/src/http.c:10` | `int close(int fd);` |
| `connect` | function | `progs/src/http.c:6` | `int connect(int fd, void *addr, int addrlen);` |
| `kernel` | function | `progs/src/http.c:3` | `* Hostnames are resolved by the kernel (net_dns_resolve syscall). */ int socket(int domain, int type, int proto);` |
| `main` | function | `progs/src/http.c:29` | `int main(int argc, char **argv)` |
| `net_dns_resolve` | function | `progs/src/http.c:11` | `int net_dns_resolve(const char *host);` |
| `printf` | function | `progs/src/http.c:13` | `int printf(char *fmt, ...);` |
| `putchar` | function | `progs/src/http.c:15` | `int putchar(int c);` |
| `puts` | function | `progs/src/http.c:12` | `int puts(char *s);` |
| `recvfrom` | function | `progs/src/http.c:8` | `int recvfrom(int fd, char *buf, int len, int flags, void *from, int *fromlen);` |
| `sendto` | function | `progs/src/http.c:7` | `int sendto(int fd, char *buf, int len, int flags, void *to, int tolen);` |
| `shutdown` | function | `progs/src/http.c:9` | `int shutdown(int fd, int how);` |
| `strlen` | function | `progs/src/http.c:14` | `int strlen(char *s);` |
| `ID_SYS_chmod` | macro | `progs/src/idtest.c:30` | `#define ID_SYS_chmod` |
| `ID_SYS_chown` | macro | `progs/src/idtest.c:31` | `#define ID_SYS_chown` |
| `ID_SYS_execve` | macro | `progs/src/idtest.c:27` | `#define ID_SYS_execve` |
| `ID_SYS_exit` | macro | `progs/src/idtest.c:28` | `#define ID_SYS_exit` |
| `ID_SYS_fork` | macro | `progs/src/idtest.c:26` | `#define ID_SYS_fork` |
| `ID_SYS_getegid` | macro | `progs/src/idtest.c:36` | `#define ID_SYS_getegid` |
| `ID_SYS_geteuid` | macro | `progs/src/idtest.c:35` | `#define ID_SYS_geteuid` |
| `ID_SYS_getgid` | macro | `progs/src/idtest.c:33` | `#define ID_SYS_getgid` |
| `ID_SYS_getpid` | macro | `progs/src/idtest.c:25` | `#define ID_SYS_getpid` |
| `ID_SYS_getuid` | macro | `progs/src/idtest.c:32` | `#define ID_SYS_getuid` |
| `ID_SYS_setresuid` | macro | `progs/src/idtest.c:37` | `#define ID_SYS_setresuid` |
| `ID_SYS_setuid` | macro | `progs/src/idtest.c:34` | `#define ID_SYS_setuid` |
| `ID_SYS_wait4` | macro | `progs/src/idtest.c:29` | `#define ID_SYS_wait4` |
| `ID_SYS_write` | macro | `progs/src/idtest.c:24` | `#define ID_SYS_write` |
| `ID_TEST_ID` | macro | `progs/src/idtest.c:39` | `#define ID_TEST_ID` |
| `__attribute__` | function | `progs/src/idtest.c:141` | `__attribute__((naked)) void _start(void)` |
| `id_base` | function | `progs/src/idtest.c:111` | `static const char *id_base(const char *p)` |
| `id_entry` | function | `progs/src/idtest.c:134` | `void id_entry(long argc, char **argv)` |
| `id_fail` | function | `progs/src/idtest.c:76` | `static void id_fail(const char *msg, long rc)` |
| `id_kv` | function | `progs/src/idtest.c:65` | `static void id_kv(const char *k, long v)` |
| `id_prep` | function | `progs/src/idtest.c:120` | `static void id_prep(const char *self)` |
| `id_putnum` | function | `progs/src/idtest.c:51` | `static void id_putnum(unsigned long v)` |
| `id_show` | function | `progs/src/idtest.c:84` | `static void id_show(void)` |
| `id_strlen` | function | `progs/src/idtest.c:41` | `static unsigned long id_strlen(const char *s)` |
| `id_syscall6` | function | `progs/src/idtest.c:11` | `static long id_syscall6(long n, long a1, long a2, long a3, long a4, long a5, long a6)` |
| `id_write` | function | `progs/src/idtest.c:47` | `static void id_write(const char *s)` |
| `JS_ARR` | macro | `progs/src/json.c:35` | `#define JS_ARR` |
| `JS_BOOL` | macro | `progs/src/json.c:31` | `#define JS_BOOL` |
| `JS_EXIT_FAIL` | macro | `progs/src/json.c:39` | `#define JS_EXIT_FAIL` |
| `JS_EXIT_OK` | macro | `progs/src/json.c:38` | `#define JS_EXIT_OK` |
| `JS_MAX_NODES` | macro | `progs/src/json.c:27` | `#define JS_MAX_NODES` |
| `JS_NULL` | macro | `progs/src/json.c:30` | `#define JS_NULL` |
| `JS_NUM` | macro | `progs/src/json.c:32` | `#define JS_NUM` |
| `JS_OBJ` | macro | `progs/src/json.c:34` | `#define JS_OBJ` |
| `JS_POOL` | macro | `progs/src/json.c:28` | `#define JS_POOL` |
| `JS_SEEK_END` | macro | `progs/src/json.c:37` | `#define JS_SEEK_END` |
| `JS_STR` | macro | `progs/src/json.c:33` | `#define JS_STR` |
| `fclose` | function | `progs/src/json.c:21` | `int fclose();` |
| `fopen` | function | `progs/src/json.c:20` | `void *fopen();` |
| `fread` | function | `progs/src/json.c:22` | `int fread();` |
| `free` | function | `progs/src/json.c:14` | `void free();` |
| `fseek` | function | `progs/src/json.c:23` | `int fseek();` |
| `ftell` | function | `progs/src/json.c:24` | `int ftell();` |
| `js_array_at` | function | `progs/src/json.c:357` | `static int js_array_at(int arr, int idx)` |
| `js_find_member` | function | `progs/src/json.c:347` | `static int js_find_member(int obj, const char *key)` |
| `js_indent` | function | `progs/src/json.c:281` | `static void js_indent(int n)` |
| `js_key_match` | function | `progs/src/json.c:143` | `static int js_key_match(int child, const char *key)` |
| `js_new` | function | `progs/src/json.c:76` | `static int js_new(void)` |
| `js_parse_array` | function | `progs/src/json.c:182` | `static int js_parse_array(void)` |
| `js_parse_number` | function | `progs/src/json.c:133` | `static int js_parse_number(void)` |
| `js_parse_object` | function | `progs/src/json.c:147` | `static int js_parse_object(void)` |
| `js_parse_string` | function | `progs/src/json.c:97` | `static int js_parse_string(void)` |
| `js_parse_value` | function | `progs/src/json.c:211` | `static int js_parse_value(void)` |
| `js_peek` | function | `progs/src/json.c:89` | `static int js_peek(void)` |
| `js_print_str` | function | `progs/src/json.c:286` | `static void js_print_str(const char *s)` |
| `js_print_value` | function | `progs/src/json.c:303` | `static void js_print_value(int node, int depth)` |
| `js_query` | function | `progs/src/json.c:369` | `static int js_query(int root, const char *path)` |
| `js_read_all` | function | `progs/src/json.c:58` | `static char *js_read_all(const char *name, int *len)` |
| `js_skip_ws` | function | `progs/src/json.c:81` | `static void js_skip_ws(void)` |
| `js_str` | function | `progs/src/json.c:5` | `* members keep their key in js_str (the member value node) and their value * in the node itself, and object members...` |
| `main` | function | `progs/src/json.c:401` | `int main(int argc, char **argv)` |
| `printf` | function | `progs/src/json.c:15` | `int printf();` |
| `putchar` | function | `progs/src/json.c:16` | `int putchar();` |
| `puts` | function | `progs/src/json.c:17` | `int puts();` |
| `rewind` | function | `progs/src/json.c:25` | `void rewind();` |
| `strcmp` | function | `progs/src/json.c:19` | `int strcmp();` |
| `strlen` | function | `progs/src/json.c:18` | `int strlen();` |
| `_start` | function | `progs/src/kmem.c:18` | `void _start(void)` |
| `exit_now` | function | `progs/src/kmem.c:14` | `static void exit_now(long code)` |
| `syscall3` | function | `progs/src/kmem.c:7` | `static long syscall3(long n, long a1, long a2, long a3)` |
| `main` | function | `progs/src/ldhello.c:1` | `int main(void)` |
| `LG_ECHO` | macro | `progs/src/login.c:238` | `#define LG_ECHO` |
| `LG_ECHOCTL` | macro | `progs/src/login.c:241` | `#define LG_ECHOCTL` |
| `LG_ECHOE` | macro | `progs/src/login.c:239` | `#define LG_ECHOE` |
| `LG_ECHOK` | macro | `progs/src/login.c:240` | `#define LG_ECHOK` |
| `LG_ICANON` | macro | `progs/src/login.c:237` | `#define LG_ICANON` |
| `LG_ISIG` | macro | `progs/src/login.c:236` | `#define LG_ISIG` |
| `LG_NGROUPS` | macro | `progs/src/login.c:57` | `#define LG_NGROUPS` |
| `LG_SYS_close` | macro | `progs/src/login.c:48` | `#define LG_SYS_close` |
| `LG_SYS_execve` | macro | `progs/src/login.c:49` | `#define LG_SYS_execve` |
| `LG_SYS_exit` | macro | `progs/src/login.c:51` | `#define LG_SYS_exit` |
| `LG_SYS_geteuid` | macro | `progs/src/login.c:52` | `#define LG_SYS_geteuid` |
| `LG_SYS_ioctl` | macro | `progs/src/login.c:44` | `#define LG_SYS_ioctl` |
| `LG_SYS_login` | macro | `progs/src/login.c:43` | `#define LG_SYS_login` |
| `LG_SYS_nanosleep` | macro | `progs/src/login.c:50` | `#define LG_SYS_nanosleep` |
| `LG_SYS_open` | macro | `progs/src/login.c:47` | `#define LG_SYS_open` |
| `LG_SYS_read` | macro | `progs/src/login.c:45` | `#define LG_SYS_read` |
| `LG_SYS_setgid` | macro | `progs/src/login.c:54` | `#define LG_SYS_setgid` |
| `LG_SYS_setgroups` | macro | `progs/src/login.c:55` | `#define LG_SYS_setgroups` |
| `LG_SYS_setuid` | macro | `progs/src/login.c:53` | `#define LG_SYS_setuid` |
| `LG_SYS_write` | macro | `progs/src/login.c:46` | `#define LG_SYS_write` |
| `lg_collect_groups` | function | `progs/src/login.c:372` | `static int lg_collect_groups(const char *user, unsigned primary,                              uns...` |
| `lg_entry` | function | `progs/src/login.c:437` | `void lg_entry(long argc, char **argv)` |
| `lg_field` | function | `progs/src/login.c:292` | `static const char *lg_field(const char *line, int idx, char *out, unsigned cap)` |
| `lg_find_user` | function | `progs/src/login.c:320` | `static int lg_find_user(const char *user, unsigned *uid, unsigned *gid,                         c...` |
| `lg_get_tio` | function | `progs/src/login.c:255` | `static int lg_get_tio(unsigned char *tio)` |
| `lg_hex2` | function | `progs/src/login.c:204` | `static int lg_hex2(const char *s, unsigned char *out, unsigned cap, unsigned *len)` |
| `lg_hexval` | function | `progs/src/login.c:198` | `static int lg_hexval(int c)` |
| `lg_hmac` | function | `progs/src/login.c:143` | `static void lg_hmac(const unsigned char *key, unsigned klen,                     const unsigned c...` |
| `lg_lflag` | function | `progs/src/login.c:243` | `static unsigned lg_lflag(const unsigned char *tio)` |
| `lg_member` | function | `progs/src/login.c:357` | `static int lg_member(const char *list, const char *user)` |
| `lg_note` | struct | `progs/src/login.c:17` | `` |
| `lg_parse_uint` | function | `progs/src/login.c:308` | `static int lg_parse_uint(const char *s, unsigned *out)` |
| `lg_pbkdf2` | function | `progs/src/login.c:167` | `static void lg_pbkdf2(const char *pass, unsigned plen,                       const unsigned char ...` |
| `lg_read_file` | function | `progs/src/login.c:216` | `static int lg_read_file(const char *path, char *buf, unsigned cap)` |
| `lg_read_line` | function | `progs/src/login.c:263` | `static int lg_read_line(char *buf, unsigned cap, int secret)` |
| `lg_ror` | function | `progs/src/login.c:80` | `static unsigned lg_ror(unsigned x, unsigned n)` |
| `lg_set_lflag` | function | `progs/src/login.c:248` | `static void lg_set_lflag(unsigned char *tio, unsigned v)` |
| `lg_set_tio` | function | `progs/src/login.c:259` | `static void lg_set_tio(unsigned char *tio)` |
| `lg_sha` | struct | `progs/src/login.c:59` | `` |
| `lg_sha_block` | function | `progs/src/login.c:82` | `static void lg_sha_block(struct lg_sha *c, const unsigned char *p)` |
| `lg_sha_final` | function | `progs/src/login.c:125` | `static void lg_sha_final(struct lg_sha *c, unsigned char out[32])` |
| `lg_sha_init` | function | `progs/src/login.c:106` | `static void lg_sha_init(struct lg_sha *c)` |
| `lg_sha_update` | function | `progs/src/login.c:113` | `static void lg_sha_update(struct lg_sha *c, const void *data, unsigned long len)` |
| `lg_shadow_hash` | function | `progs/src/login.c:340` | `static int lg_shadow_hash(const char *user, char *hash, unsigned cap)` |
| `lg_streq` | function | `progs/src/login.c:193` | `static int lg_streq(const char *a, const char *b)` |
| `lg_strlen` | function | `progs/src/login.c:183` | `static unsigned long lg_strlen(const char *s)` |
| `lg_syscall6` | function | `progs/src/login.c:30` | `static long lg_syscall6(long n, long a1, long a2, long a3, long a4, long a5, long a6)` |
| `lg_verify` | function | `progs/src/login.c:395` | `static int lg_verify(const char *user, const char *pass)` |
| `lg_write` | function | `progs/src/login.c:189` | `static void lg_write(const char *s)` |
| `LXABI_A6_MAGIC` | macro | `progs/src/lxabi.c:55` | `#define LXABI_A6_MAGIC` |
| `LXABI_CHILD_BAD` | macro | `progs/src/lxabi.c:56` | `#define LXABI_CHILD_BAD` |
| `LXABI_CHILD_DELAY_MS` | macro | `progs/src/lxabi.c:41` | `#define LXABI_CHILD_DELAY_MS` |
| `LXABI_CLOCK_SKEW_S` | macro | `progs/src/lxabi.c:51` | `#define LXABI_CLOCK_SKEW_S` |
| `LXABI_CLONE_NR` | macro | `progs/src/lxabi.c:53` | `#define LXABI_CLONE_NR` |
| `LXABI_CLOSE_RANGE_NR` | macro | `progs/src/lxabi.c:59` | `#define LXABI_CLOSE_RANGE_NR` |
| `LXABI_COW_WORD` | macro | `progs/src/lxabi.c:65` | `#define LXABI_COW_WORD` |
| `LXABI_DETACHED` | macro | `progs/src/lxabi.c:44` | `#define LXABI_DETACHED` |
| `LXABI_EPOCH_2023` | macro | `progs/src/lxabi.c:50` | `#define LXABI_EPOCH_2023` |
| `LXABI_GROUP_EXIT_CODE` | macro | `progs/src/lxabi.c:46` | `#define LXABI_GROUP_EXIT_CODE` |
| `LXABI_MANY_FDS` | macro | `progs/src/lxabi.c:64` | `#define LXABI_MANY_FDS` |
| `LXABI_MAX_SANE_CPUS` | macro | `progs/src/lxabi.c:48` | `#define LXABI_MAX_SANE_CPUS` |
| `LXABI_MKDIR_FILE` | macro | `progs/src/lxabi.c:58` | `#define LXABI_MKDIR_FILE` |
| `LXABI_MKDIR_PATH` | macro | `progs/src/lxabi.c:57` | `#define LXABI_MKDIR_PATH` |
| `LXABI_PAGE` | macro | `progs/src/lxabi.c:60` | `#define LXABI_PAGE` |
| `LXABI_PROC_BUF` | macro | `progs/src/lxabi.c:63` | `#define LXABI_PROC_BUF` |
| `LXABI_REG_PROBE_WORDS` | macro | `progs/src/lxabi.c:52` | `#define LXABI_REG_PROBE_WORDS` |
| `LXABI_SIGCHLD` | macro | `progs/src/lxabi.c:54` | `#define LXABI_SIGCHLD` |
| `LXABI_SLEEP_MS` | macro | `progs/src/lxabi.c:47` | `#define LXABI_SLEEP_MS` |
| `LXABI_THREADS` | macro | `progs/src/lxabi.c:42` | `#define LXABI_THREADS` |
| `LXABI_THREAD_FILL` | macro | `progs/src/lxabi.c:62` | `#define LXABI_THREAD_FILL` |
| `LXABI_THREAD_HEAP` | macro | `progs/src/lxabi.c:61` | `#define LXABI_THREAD_HEAP` |
| `LXABI_THREAD_ITERS` | macro | `progs/src/lxabi.c:43` | `#define LXABI_THREAD_ITERS` |
| `LXABI_TIMEDWAIT_MS` | macro | `progs/src/lxabi.c:49` | `#define LXABI_TIMEDWAIT_MS` |
| `LXABI_WAIT_SPINS` | macro | `progs/src/lxabi.c:45` | `#define LXABI_WAIT_SPINS` |
| `_GNU_SOURCE` | macro | `progs/src/lxabi.c:17` | `#define _GNU_SOURCE` |
| `abort_from_worker_body` | function | `progs/src/lxabi.c:559` | `static void abort_from_worker_body(void)` |
| `busy_wait_ms` | function | `progs/src/lxabi.c:85` | `static void busy_wait_ms(long ms)` |
| `check_close_range` | function | `progs/src/lxabi.c:447` | `static void check_close_range(void)` |
| `check_condvar` | function | `progs/src/lxabi.c:289` | `static void check_condvar(void)` |
| `check_detached_reaped` | function | `progs/src/lxabi.c:255` | `static void check_detached_reaped(void)` |
| `check_eventfd` | function | `progs/src/lxabi.c:422` | `static void check_eventfd(void)` |
| `check_fork_cow_kernel_write` | function | `progs/src/lxabi.c:164` | `static void check_fork_cow_kernel_write(void)` |
| `check_fork_registers` | function | `progs/src/lxabi.c:142` | `static void check_fork_registers(void)` |
| `check_getdents64` | function | `progs/src/lxabi.c:726` | `static void check_getdents64(void)` |
| `check_limits` | function | `progs/src/lxabi.c:482` | `static void check_limits(void)` |
| `check_many_fds` | function | `progs/src/lxabi.c:889` | `static void check_many_fds(void)` |
| `check_mkdir` | function | `progs/src/lxabi.c:468` | `static void check_mkdir(void)` |
| `check_pipe2_flags` | function | `progs/src/lxabi.c:311` | `static void check_pipe2_flags(void)` |
| `check_pipe_blocking` | function | `progs/src/lxabi.c:338` | `static void check_pipe_blocking(void)` |
| `check_pipe_epipe` | function | `progs/src/lxabi.c:360` | `static void check_pipe_epipe(void)` |
| `check_poll` | function | `progs/src/lxabi.c:398` | `static void check_poll(void)` |
| `check_procfs` | function | `progs/src/lxabi.c:863` | `static void check_procfs(const char *argv0)` |
| `check_rename_dir` | function | `progs/src/lxabi.c:653` | `static void check_rename_dir(void)` |
| `check_sleep` | function | `progs/src/lxabi.c:504` | `static void check_sleep(void)` |
| `check_thread_children` | function | `progs/src/lxabi.c:833` | `static void check_thread_children(void)` |
| `check_threads` | function | `progs/src/lxabi.c:219` | `static void check_threads(void)` |
| `check_time` | function | `progs/src/lxabi.c:459` | `static void check_time(void)` |
| `check_uid_gid` | function | `progs/src/lxabi.c:646` | `static void check_uid_gid(void)` |
| `check_writev_pipe` | function | `progs/src/lxabi.c:386` | `static void check_writev_pipe(void)` |
| `child_status` | function | `progs/src/lxabi.c:539` | `static int child_status(void (*body)(void))` |
| `copy_dentry_name` | function | `progs/src/lxabi.c:719` | `static void copy_dentry_name(char *dst, size_t cap, const char *src)` |
| `detached_worker` | function | `progs/src/lxabi.c:249` | `static void *detached_worker(void *arg)` |
| `exit_group_from_worker_body` | function | `progs/src/lxabi.c:571` | `static void exit_group_from_worker_body(void)` |
| `foreign_waiter` | function | `progs/src/lxabi.c:799` | `static void *foreign_waiter(void *arg)` |
| `fork_probe` | function | `progs/src/lxabi.c:99` | `static void fork_probe(uint64_t *out)` |
| `forking_thread` | function | `progs/src/lxabi.c:810` | `static void *forking_thread(void *arg)` |
| `lxabi_exit_group_worker` | function | `progs/src/lxabi.c:565` | `static void *lxabi_exit_group_worker(void *arg)` |
| `lxabi_sleeper` | function | `progs/src/lxabi.c:531` | `static void *lxabi_sleeper(void *arg)` |
| `main` | function | `progs/src/lxabi.c:904` | `int main(int argc, char **argv)` |
| `mono_us` | function | `progs/src/lxabi.c:495` | `static long mono_us(void)` |
| `now_ms` | function | `progs/src/lxabi.c:79` | `static long now_ms(void)` |
| `process` | function | `progs/src/lxabi.c:585` | `* process (never a kernel panic), and kill(pid, 0) or a harmless signal  * leaves the target aliv...` |
| `read_proc` | function | `progs/src/lxabi.c:852` | `static long read_proc(const char *path, char *buf, size_t cap)` |
| `regs_match` | function | `progs/src/lxabi.c:136` | `static int regs_match(const uint64_t *r)` |
| `report` | function | `progs/src/lxabi.c:69` | `static void report(const char *name, int ok, const char *detail)` |
| `signaller` | function | `progs/src/lxabi.c:279` | `static void *signaller(void *arg)` |
| `thread_result` | struct | `progs/src/lxabi.c:199` | `` |
| `tls_seen` | type_alias | `progs/src/lxabi.c:198` | `typedef struct thread_result { long tls_seen;` |
| `wild_jump_body` | function | `progs/src/lxabi.c:577` | `static void wild_jump_body(void)` |
| `worker` | function | `progs/src/lxabi.c:205` | `static void *worker(void *arg)` |
| `SYS_exit` | macro | `progs/src/lxhello.c:21` | `#define SYS_exit` |
| `SYS_write` | macro | `progs/src/lxhello.c:20` | `#define SYS_write` |
| `lmain` | function | `progs/src/lxhello.c:46` | `int lmain(long argc, char **argv)` |
| `lx_strlen` | function | `progs/src/lxhello.c:23` | `static unsigned long lx_strlen(const char *s)` |
| `lx_syscall3` | function | `progs/src/lxhello.c:11` | `static long lx_syscall3(long n, long a1, long a2, long a3)` |
| `lx_write` | function | `progs/src/lxhello.c:29` | `static void lx_write(const char *s)` |
| `lx_write_int` | function | `progs/src/lxhello.c:33` | `static void lx_write_int(long v)` |
| `LXNET_BUF` | macro | `progs/src/lxnet.c:41` | `#define LXNET_BUF` |
| `LXNET_IP_UNKNOWN` | macro | `progs/src/lxnet.c:45` | `#define LXNET_IP_UNKNOWN` |
| `LXNET_LOOPBACK` | macro | `progs/src/lxnet.c:44` | `#define LXNET_LOOPBACK` |
| `LXNET_TCP_MSG` | macro | `progs/src/lxnet.c:43` | `#define LXNET_TCP_MSG` |
| `LXNET_UDP_MSG` | macro | `progs/src/lxnet.c:42` | `#define LXNET_UDP_MSG` |
| `LXNET_WAIT_MS` | macro | `progs/src/lxnet.c:40` | `#define LXNET_WAIT_MS` |
| `_GNU_SOURCE` | macro | `progs/src/lxnet.c:24` | `#define _GNU_SOURCE` |
| `check_misc` | function | `progs/src/lxnet.c:217` | `static void check_misc(void)` |
| `check_refused` | function | `progs/src/lxnet.c:150` | `static void check_refused(const struct sockaddr_in *peer)` |
| `check_tcp` | function | `progs/src/lxnet.c:174` | `static void check_tcp(const struct sockaddr_in *peer)` |
| `check_udp` | function | `progs/src/lxnet.c:73` | `static void check_udp(const struct sockaddr_in *peer)` |
| `dial` | function | `progs/src/lxnet.c:236` | `static int dial(const char *host, const char *port)` |
| `main` | function | `progs/src/lxnet.c:280` | `int main(int argc, char **argv)` |
| `read_all` | function | `progs/src/lxnet.c:62` | `static int read_all(int fd, char *buf, size_t len)` |
| `report` | function | `progs/src/lxnet.c:49` | `static void report(const char *name, int ok, const char *detail)` |
| `wait_for` | function | `progs/src/lxnet.c:55` | `static int wait_for(int fd, short events)` |
| `CHECK` | macro | `progs/src/lxpair.c:26` | `#define CHECK(cond, what)` |
| `_GNU_SOURCE` | macro | `progs/src/lxpair.c:15` | `#define _GNU_SOURCE` |
| `main` | function | `progs/src/lxpair.c:35` | `int main(void)` |
| `LXPROC_BAD` | macro | `progs/src/lxproc.c:31` | `#define LXPROC_BAD` |
| `LXPROC_CHILD_CODE` | macro | `progs/src/lxproc.c:29` | `#define LXPROC_CHILD_CODE` |
| `LXPROC_EXE_MAX` | macro | `progs/src/lxproc.c:27` | `#define LXPROC_EXE_MAX` |
| `LXPROC_OK` | macro | `progs/src/lxproc.c:30` | `#define LXPROC_OK` |
| `_GNU_SOURCE` | macro | `progs/src/lxproc.c:17` | `#define _GNU_SOURCE` |
| `lxproc_note` | struct | `progs/src/lxproc.c:35` | `` |
| `main` | function | `progs/src/lxproc.c:91` | `int main(void)` |
| `report_exe` | function | `progs/src/lxproc.c:50` | `static int report_exe(void)` |
| `report_fork` | function | `progs/src/lxproc.c:64` | `static int report_fork(void)` |
| `CHECK` | macro | `progs/src/lxpty.c:23` | `#define CHECK(cond, what)` |
| `_GNU_SOURCE` | macro | `progs/src/lxpty.c:10` | `#define _GNU_SOURCE` |
| `main` | function | `progs/src/lxpty.c:32` | `int main(void)` |
| `LXSECC_BAD_CODE` | macro | `progs/src/lxsecc.c:31` | `#define LXSECC_BAD_CODE` |
| `LXSECC_ERRNO_A` | macro | `progs/src/lxsecc.c:35` | `#define LXSECC_ERRNO_A` |
| `LXSECC_ERRNO_B` | macro | `progs/src/lxsecc.c:36` | `#define LXSECC_ERRNO_B` |
| `LXSECC_EXEC_CODE` | macro | `progs/src/lxsecc.c:29` | `#define LXSECC_EXEC_CODE` |
| `LXSECC_EXEC_FLAG` | macro | `progs/src/lxsecc.c:28` | `#define LXSECC_EXEC_FLAG` |
| `LXSECC_EXE_MAX` | macro | `progs/src/lxsecc.c:32` | `#define LXSECC_EXE_MAX` |
| `LXSECC_NAME` | macro | `progs/src/lxsecc.c:33` | `#define LXSECC_NAME` |
| `LXSECC_NAME_MAX` | macro | `progs/src/lxsecc.c:34` | `#define LXSECC_NAME_MAX` |
| `LXSECC_OK_CODE` | macro | `progs/src/lxsecc.c:30` | `#define LXSECC_OK_CODE` |
| `LXSECC_PAGE` | macro | `progs/src/lxsecc.c:37` | `#define LXSECC_PAGE` |
| `LXSECC_STATUS_BYTE` | macro | `progs/src/lxsecc.c:40` | `#define LXSECC_STATUS_BYTE` |
| `LXSECC_STATUS_MASK` | macro | `progs/src/lxsecc.c:38` | `#define LXSECC_STATUS_MASK` |
| `LXSECC_STATUS_SHIFT` | macro | `progs/src/lxsecc.c:39` | `#define LXSECC_STATUS_SHIFT` |
| `_GNU_SOURCE` | macro | `progs/src/lxsecc.c:13` | `#define _GNU_SOURCE` |
| `check_prctl_flags` | function | `progs/src/lxsecc.c:177` | `static void check_prctl_flags(void)` |

Next: [SYMBOLS_p31.md](SYMBOLS_p31.md)
