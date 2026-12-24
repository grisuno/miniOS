# Symbols (page 28 of 33)
Previous: [SYMBOLS_p27.md](SYMBOLS_p27.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `ci_index` | function | `progs/src/freedom.c:203` | `static int ci_index(char *s, char *needle)` |
| `ci_lower` | function | `progs/src/freedom.c:176` | `static int ci_lower(int c)` |
| `ci_starts` | function | `progs/src/freedom.c:182` | `static int ci_starts(char *s, char *pre)` |
| `classify_tag` | function | `progs/src/freedom.c:546` | `static void classify_tag(void)` |
| `close` | function | `progs/src/freedom.c:56` | `int close(int fd);` |
| `connect` | function | `progs/src/freedom.c:53` | `int connect(int fd, void *addr, int addrlen);` |
| `css_append` | function | `progs/src/freedom.c:483` | `static void css_append(char *s, int n)` |
| `css_line` | function | `progs/src/freedom.c:489` | `static void css_line(char *s)` |
| `curlfree` | function | `progs/src/freedom.c:4` | `* spirit of curlfree (http.c + htmlfilter.c): a bounded header phase, * Content-Length or EOF body reading...` |
| `dom_append` | function | `progs/src/freedom.c:494` | `static void dom_append(char *s, int n)` |
| `dom_nl` | function | `progs/src/freedom.c:504` | `static void dom_nl(void)` |
| `dom_space` | function | `progs/src/freedom.c:500` | `static void dom_space(void)` |
| `fetch` | function | `progs/src/freedom.c:860` | `static int fetch(char *host, char *path, int port)` |
| `fetch_css` | function | `progs/src/freedom.c:1031` | `static void fetch_css(char *host, char *path)` |
| `has_scheme` | function | `progs/src/freedom.c:226` | `static int has_scheme(char *s)` |
| `head_line` | function | `progs/src/freedom.c:796` | `static void head_line(char *line)` |
| `is_void_tag` | function | `progs/src/freedom.c:534` | `static int is_void_tag(void)` |
| `looks_like_url` | function | `progs/src/freedom.c:212` | `static int looks_like_url(char *s)` |
| `main` | function | `progs/src/freedom.c:1129` | `int main(int argc, char **argv)` |
| `make_search` | function | `progs/src/freedom.c:242` | `static void make_search(char *out, char *query, int cap)` |
| `memcpy` | function | `progs/src/freedom.c:69` | `int memcpy(char *dst, char *src, int n);` |
| `memset` | function | `progs/src/freedom.c:70` | `int memset(char *dst, int c, int n);` |
| `net_dns_resolve` | function | `progs/src/freedom.c:41` | `int net_dns_resolve(const char *host);` |
| `parse_head` | function | `progs/src/freedom.c:821` | `static void parse_head(void)` |
| `print_css_dump` | function | `progs/src/freedom.c:1113` | `static void print_css_dump(void)` |
| `print_dom_dump` | function | `progs/src/freedom.c:1122` | `static void print_dom_dump(void)` |
| `printf` | function | `progs/src/freedom.c:63` | `int printf(char *fmt, ...);` |
| `put_text` | function | `progs/src/freedom.c:427` | `static void put_text(int c)` |
| `put_utf` | function | `progs/src/freedom.c:377` | `static void put_utf(int c)` |
| `put_ws` | function | `progs/src/freedom.c:366` | `static void put_ws(void)` |
| `putchar` | function | `progs/src/freedom.c:71` | `int putchar(int c);` |
| `puts` | function | `progs/src/freedom.c:64` | `int puts(char *s);` |
| `record_attr` | function | `progs/src/freedom.c:509` | `static void record_attr(void)` |
| `recv_body` | function | `progs/src/freedom.c:843` | `static int recv_body(int fd, char *buf, int len)` |
| `recvfrom` | function | `progs/src/freedom.c:55` | `int recvfrom(int fd, char *buf, int len, int flags, void *from, int *fromlen);` |
| `resolve_redirect` | function | `progs/src/freedom.c:313` | `static int resolve_redirect(void)` |
| `send_all` | function | `progs/src/freedom.c:849` | `static int send_all(int fd, char *buf, int len)` |
| `sendto` | function | `progs/src/freedom.c:54` | `int sendto(int fd, char *buf, int len, int flags, void *to, int tolen);` |
| `socket` | function | `progs/src/freedom.c:52` | `int socket(int domain, int type, int proto);` |
| `split_url` | function | `progs/src/freedom.c:266` | `static int split_url(char *url)` |
| `strchr` | function | `progs/src/freedom.c:66` | `char *strchr(char *s, int c);` |
| `strcmp` | function | `progs/src/freedom.c:67` | `int strcmp(char *a, char *b);` |
| `strlen` | function | `progs/src/freedom.c:65` | `int strlen(char *s);` |
| `strncmp` | function | `progs/src/freedom.c:68` | `int strncmp(char *a, char *b, int n);` |
| `tls_close` | function | `progs/src/freedom.c:58` | `static int tls_close(int fd)` |
| `tls_handshake` | function | `progs/src/freedom.c:42` | `int tls_handshake(int fd, char *host);` |
| `tls_recv` | function | `progs/src/freedom.c:44` | `int tls_recv(int fd, char *buf, int len);` |
| `tls_send` | function | `progs/src/freedom.c:43` | `int tls_send(int fd, char *buf, int len);` |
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
| `LXABI_COW_WORD` | macro | `progs/src/lxabi.c:61` | `#define LXABI_COW_WORD` |
| `LXABI_DETACHED` | macro | `progs/src/lxabi.c:44` | `#define LXABI_DETACHED` |
| `LXABI_EPOCH_2023` | macro | `progs/src/lxabi.c:50` | `#define LXABI_EPOCH_2023` |
| `LXABI_GROUP_EXIT_CODE` | macro | `progs/src/lxabi.c:46` | `#define LXABI_GROUP_EXIT_CODE` |
| `LXABI_MAX_SANE_CPUS` | macro | `progs/src/lxabi.c:48` | `#define LXABI_MAX_SANE_CPUS` |
| `LXABI_MKDIR_FILE` | macro | `progs/src/lxabi.c:58` | `#define LXABI_MKDIR_FILE` |
| `LXABI_MKDIR_PATH` | macro | `progs/src/lxabi.c:57` | `#define LXABI_MKDIR_PATH` |
| `LXABI_PAGE` | macro | `progs/src/lxabi.c:60` | `#define LXABI_PAGE` |
| `LXABI_REG_PROBE_WORDS` | macro | `progs/src/lxabi.c:52` | `#define LXABI_REG_PROBE_WORDS` |
| `LXABI_SIGCHLD` | macro | `progs/src/lxabi.c:54` | `#define LXABI_SIGCHLD` |
| `LXABI_SLEEP_MS` | macro | `progs/src/lxabi.c:47` | `#define LXABI_SLEEP_MS` |
| `LXABI_THREADS` | macro | `progs/src/lxabi.c:42` | `#define LXABI_THREADS` |
| `LXABI_THREAD_ITERS` | macro | `progs/src/lxabi.c:43` | `#define LXABI_THREAD_ITERS` |
| `LXABI_TIMEDWAIT_MS` | macro | `progs/src/lxabi.c:49` | `#define LXABI_TIMEDWAIT_MS` |
| `LXABI_WAIT_SPINS` | macro | `progs/src/lxabi.c:45` | `#define LXABI_WAIT_SPINS` |
| `_GNU_SOURCE` | macro | `progs/src/lxabi.c:17` | `#define _GNU_SOURCE` |
| `abort_from_worker_body` | function | `progs/src/lxabi.c:555` | `static void abort_from_worker_body(void)` |
| `busy_wait_ms` | function | `progs/src/lxabi.c:81` | `static void busy_wait_ms(long ms)` |
| `check_close_range` | function | `progs/src/lxabi.c:443` | `static void check_close_range(void)` |
| `check_condvar` | function | `progs/src/lxabi.c:285` | `static void check_condvar(void)` |
| `check_detached_reaped` | function | `progs/src/lxabi.c:251` | `static void check_detached_reaped(void)` |
| `check_eventfd` | function | `progs/src/lxabi.c:418` | `static void check_eventfd(void)` |
| `check_fork_cow_kernel_write` | function | `progs/src/lxabi.c:160` | `static void check_fork_cow_kernel_write(void)` |
| `check_fork_registers` | function | `progs/src/lxabi.c:138` | `static void check_fork_registers(void)` |
| `check_getdents64` | function | `progs/src/lxabi.c:722` | `static void check_getdents64(void)` |
| `check_limits` | function | `progs/src/lxabi.c:478` | `static void check_limits(void)` |
| `check_mkdir` | function | `progs/src/lxabi.c:464` | `static void check_mkdir(void)` |
| `check_pipe2_flags` | function | `progs/src/lxabi.c:307` | `static void check_pipe2_flags(void)` |
| `check_pipe_blocking` | function | `progs/src/lxabi.c:334` | `static void check_pipe_blocking(void)` |
| `check_pipe_epipe` | function | `progs/src/lxabi.c:356` | `static void check_pipe_epipe(void)` |
| `check_poll` | function | `progs/src/lxabi.c:394` | `static void check_poll(void)` |
| `check_rename_dir` | function | `progs/src/lxabi.c:649` | `static void check_rename_dir(void)` |
| `check_sleep` | function | `progs/src/lxabi.c:500` | `static void check_sleep(void)` |
| `check_threads` | function | `progs/src/lxabi.c:215` | `static void check_threads(void)` |
| `check_time` | function | `progs/src/lxabi.c:455` | `static void check_time(void)` |
| `check_uid_gid` | function | `progs/src/lxabi.c:642` | `static void check_uid_gid(void)` |
| `check_writev_pipe` | function | `progs/src/lxabi.c:382` | `static void check_writev_pipe(void)` |
| `child_status` | function | `progs/src/lxabi.c:535` | `static int child_status(void (*body)(void))` |
| `copy_dentry_name` | function | `progs/src/lxabi.c:715` | `static void copy_dentry_name(char *dst, size_t cap, const char *src)` |
| `detached_worker` | function | `progs/src/lxabi.c:245` | `static void *detached_worker(void *arg)` |
| `exit_group_from_worker_body` | function | `progs/src/lxabi.c:567` | `static void exit_group_from_worker_body(void)` |
| `fork_probe` | function | `progs/src/lxabi.c:95` | `static void fork_probe(uint64_t *out)` |
| `lxabi_exit_group_worker` | function | `progs/src/lxabi.c:561` | `static void *lxabi_exit_group_worker(void *arg)` |
| `lxabi_sleeper` | function | `progs/src/lxabi.c:527` | `static void *lxabi_sleeper(void *arg)` |
| `main` | function | `progs/src/lxabi.c:789` | `int main(void)` |
| `mono_us` | function | `progs/src/lxabi.c:491` | `static long mono_us(void)` |
| `now_ms` | function | `progs/src/lxabi.c:75` | `static long now_ms(void)` |
| `process` | function | `progs/src/lxabi.c:581` | `* process (never a kernel panic), and kill(pid, 0) or a harmless signal  * leaves the target aliv...` |
| `regs_match` | function | `progs/src/lxabi.c:132` | `static int regs_match(const uint64_t *r)` |
| `report` | function | `progs/src/lxabi.c:65` | `static void report(const char *name, int ok, const char *detail)` |
| `signaller` | function | `progs/src/lxabi.c:275` | `static void *signaller(void *arg)` |
| `thread_result` | struct | `progs/src/lxabi.c:195` | `` |
| `tls_seen` | type_alias | `progs/src/lxabi.c:194` | `typedef struct thread_result { long tls_seen;` |
| `wild_jump_body` | function | `progs/src/lxabi.c:573` | `static void wild_jump_body(void)` |
| `worker` | function | `progs/src/lxabi.c:201` | `static void *worker(void *arg)` |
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
| `check_proc_self_exe` | function | `progs/src/lxsecc.c:197` | `static void check_proc_self_exe(const char *argv0)` |
| `child_bad_program` | function | `progs/src/lxsecc.c:165` | `static void child_bad_program(void)` |
| `child_errno_action` | function | `progs/src/lxsecc.c:100` | `static void child_errno_action(void)` |
| `child_inherit` | function | `progs/src/lxsecc.c:133` | `static void child_inherit(void)` |
| `child_kill_action` | function | `progs/src/lxsecc.c:107` | `static void child_kill_action(void)` |
| `child_no_nnp` | function | `progs/src/lxsecc.c:157` | `static void child_no_nnp(void)` |
| `child_stacked` | function | `progs/src/lxsecc.c:142` | `static void child_stacked(void)` |
| `child_strict` | function | `progs/src/lxsecc.c:150` | `static void child_strict(void)` |
| `child_wx` | function | `progs/src/lxsecc.c:116` | `static void child_wx(void)` |
| `exit_code_of` | function | `progs/src/lxsecc.c:53` | `static int exit_code_of(int st)` |
| `grandchild_inherits` | function | `progs/src/lxsecc.c:127` | `static void grandchild_inherits(void)` |
| `install_filter` | function | `progs/src/lxsecc.c:72` | `static int install_filter(unsigned getpid_action)` |
| `main` | function | `progs/src/lxsecc.c:215` | `int main(int argc, char **argv)` |
| `report` | function | `progs/src/lxsecc.c:44` | `static void report(const char *name, int ok, const char *detail)` |
| `run_child` | function | `progs/src/lxsecc.c:58` | `static int run_child(void (*body)(void))` |
| `LXSEL_BAD_FD` | macro | `progs/src/lxsel.c:29` | `#define LXSEL_BAD_FD` |
| `LXSEL_NFDS_OUT_OF_RANGE` | macro | `progs/src/lxsel.c:28` | `#define LXSEL_NFDS_OUT_OF_RANGE` |
| `LXSEL_PSELECT_TIMEOUT_NS` | macro | `progs/src/lxsel.c:32` | `#define LXSEL_PSELECT_TIMEOUT_NS` |
| `LXSEL_TIMEOUT_MS_MIN` | macro | `progs/src/lxsel.c:31` | `#define LXSEL_TIMEOUT_MS_MIN` |
| `LXSEL_TIMEOUT_US` | macro | `progs/src/lxsel.c:30` | `#define LXSEL_TIMEOUT_US` |
| `_GNU_SOURCE` | macro | `progs/src/lxsel.c:17` | `#define _GNU_SOURCE` |
| `elapsed_ms` | function | `progs/src/lxsel.c:55` | `static long elapsed_ms(struct timespec *a, struct timespec *b)` |
| `main` | function | `progs/src/lxsel.c:60` | `int main(void)` |
| `raw_pselect6` | function | `progs/src/lxsel.c:50` | `static long raw_pselect6(long nfds, fd_set *r, fd_set *w, fd_set *e,                          str...` |
| `raw_select` | function | `progs/src/lxsel.c:45` | `static long raw_select(long nfds, fd_set *r, fd_set *w, fd_set *e,                        struct ...` |
| `report` | function | `progs/src/lxsel.c:36` | `static void report(const char *name, int ok)` |
| `LXTLS_CA_BUNDLE` | macro | `progs/src/lxtls.c:34` | `#define LXTLS_CA_BUNDLE` |
| `LXTLS_CONNECT_S` | macro | `progs/src/lxtls.c:32` | `#define LXTLS_CONNECT_S` |
| `LXTLS_MAX_REDIRECTS` | macro | `progs/src/lxtls.c:33` | `#define LXTLS_MAX_REDIRECTS` |
| `LXTLS_RAND_BYTES` | macro | `progs/src/lxtls.c:35` | `#define LXTLS_RAND_BYTES` |
| `LXTLS_TIMEOUT_S` | macro | `progs/src/lxtls.c:31` | `#define LXTLS_TIMEOUT_S` |
| `lxtls_debug` | function | `progs/src/lxtls.c:46` | `static int lxtls_debug(CURL *h, curl_infotype type, char *data, size_t size, void *user)` |
| `lxtls_rand` | function | `progs/src/lxtls.c:73` | `static int lxtls_rand(void)` |
| `lxtls_sink` | function | `progs/src/lxtls.c:39` | `static size_t lxtls_sink(char *data, size_t size, size_t nmemb, void *user)` |
| `lxtls_step` | function | `progs/src/lxtls.c:65` | `static int lxtls_step(const char *name, int ok)` |
| `main` | function | `progs/src/lxtls.c:87` | `int main(int argc, char **argv)` |
| `LZ4_BOUND_DEN` | macro | `progs/src/lz4.c:31` | `#define LZ4_BOUND_DEN` |
| `LZ4_BOUND_SLACK` | macro | `progs/src/lz4.c:32` | `#define LZ4_BOUND_SLACK` |
| `LZ4_EXIT_FAIL` | macro | `progs/src/lz4.c:37` | `#define LZ4_EXIT_FAIL` |
| `LZ4_HDR_SIZE` | macro | `progs/src/lz4.c:30` | `#define LZ4_HDR_SIZE` |
| `LZ4_MAX_BLOCK` | macro | `progs/src/lz4.c:33` | `#define LZ4_MAX_BLOCK` |
| `LZ4_SEEK_END` | macro | `progs/src/lz4.c:35` | `#define LZ4_SEEK_END` |
| `fclose` | function | `progs/src/lz4.c:20` | `int fclose();` |
| `fopen` | function | `progs/src/lz4.c:19` | `void *fopen();` |
| `fread` | function | `progs/src/lz4.c:21` | `int fread();` |
| `free` | function | `progs/src/lz4.c:15` | `void free();` |
| `fseek` | function | `progs/src/lz4.c:23` | `int fseek();` |
| `ftell` | function | `progs/src/lz4.c:24` | `int ftell();` |
| `fwrite` | function | `progs/src/lz4.c:22` | `int fwrite();` |
| `kernel` | function | `progs/src/lz4.c:6` | `* * The codec lives in the kernel (lz4_kernel.c, the same one MiniFS uses), so * these tools are thin front-ends...` |
| `lz4_compress` | function | `progs/src/lz4.c:27` | `int lz4_compress(char *src, int srclen, char *dst, int dstcap);` |
| `lz4_compress_file` | function | `progs/src/lz4.c:80` | `static int lz4_compress_file(const char *src, const char *dst)` |
| `lz4_decompress` | function | `progs/src/lz4.c:28` | `int lz4_decompress(char *src, int srclen, char *dst, int dstcap);` |
| `lz4_decompress_file` | function | `progs/src/lz4.c:117` | `static int lz4_decompress_file(const char *src, const char *dst)` |
| `lz4_has` | function | `progs/src/lz4.c:39` | `static int lz4_has(const char *s, const char *needle)` |
| `lz4_read_all` | function | `progs/src/lz4.c:53` | `static char *lz4_read_all(const char *name, int *len)` |
| `lz4_write_all` | function | `progs/src/lz4.c:70` | `static int lz4_write_all(const char *name, char *data, int len)` |
| `main` | function | `progs/src/lz4.c:164` | `int main(int argc, char **argv)` |
| `printf` | function | `progs/src/lz4.c:16` | `int printf();` |
| `rewind` | function | `progs/src/lz4.c:25` | `void rewind();` |
| `strcmp` | function | `progs/src/lz4.c:17` | `int strcmp();` |
| `strlen` | function | `progs/src/lz4.c:18` | `int strlen();` |
| `LZSS_EI` | macro | `progs/src/lzss.c:26` | `#define LZSS_EI` |
| `LZSS_EJ` | macro | `progs/src/lzss.c:27` | `#define LZSS_EJ` |
| `LZSS_ENC_SLACK` | macro | `progs/src/lzss.c:39` | `#define LZSS_ENC_SLACK` |
| `LZSS_ERR_NONE` | macro | `progs/src/lzss.c:45` | `#define LZSS_ERR_NONE` |
| `LZSS_ERR_OVERFLOW` | macro | `progs/src/lzss.c:46` | `#define LZSS_ERR_OVERFLOW` |
| `LZSS_EXIT_FAIL` | macro | `progs/src/lzss.c:48` | `#define LZSS_EXIT_FAIL` |
| `LZSS_EXPAND_DEN` | macro | `progs/src/lzss.c:41` | `#define LZSS_EXPAND_DEN` |
| `LZSS_EXPAND_NUM` | macro | `progs/src/lzss.c:40` | `#define LZSS_EXPAND_NUM` |
| `LZSS_F` | macro | `progs/src/lzss.c:30` | `#define LZSS_F` |
| `LZSS_HDR_SIZE` | macro | `progs/src/lzss.c:37` | `#define LZSS_HDR_SIZE` |
| `LZSS_MAGIC0` | macro | `progs/src/lzss.c:33` | `#define LZSS_MAGIC0` |
| `LZSS_MAGIC1` | macro | `progs/src/lzss.c:34` | `#define LZSS_MAGIC1` |
| `LZSS_MAGIC2` | macro | `progs/src/lzss.c:35` | `#define LZSS_MAGIC2` |

Next: [SYMBOLS_p29.md](SYMBOLS_p29.md)
