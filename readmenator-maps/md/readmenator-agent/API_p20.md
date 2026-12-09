# API (page 20 of 22)
Previous: [API_p19.md](API_p19.md)

## progs/src/sbtone.c
Depends on: `progs/minios_abi.h`
- `buffers` (function) `progs/src/sbtone.c:14` `*
 * Exit code is the number of submitted buffers (0 on failure to open).
 */

#include <stdio.h>...`
- `main` (function) `progs/src/sbtone.c:36` `int main(void)`

## progs/src/scfuzz.c
Depends on: `progs/src/mthreads.h`
- `guest` (function) `progs/src/scfuzz.c:7` `* the guest (the BDD timeout then talks). All fuzz maps stay inside
 * one private 4 MB arena (pa...`
- `sc_mprotect` (function) `progs/src/scfuzz.c:38` `static long sc_mprotect(long addr, long len, long prot)`
- `sc_munmap` (function) `progs/src/scfuzz.c:49` `static long sc_munmap(long addr, long len)`
- `sc_write` (function) `progs/src/scfuzz.c:53` `static long sc_write(long fd, const char *s, long n)`
- `sc_exit` (function) `progs/src/scfuzz.c:61` `static void sc_exit(long code)`
- `sc_rng` (function) `progs/src/scfuzz.c:67` `static unsigned long sc_rng(unsigned long *s)`
- `sc_fold` (function) `progs/src/scfuzz.c:76` `static unsigned long sc_fold(unsigned long h, unsigned long v)`
- `sc_hex8` (function) `progs/src/scfuzz.c:88` `static void sc_hex8(unsigned long v, char *out)`
- `sc_worker` (function) `progs/src/scfuzz.c:97` `static unsigned long sc_worker(int me, unsigned long seed)`
- `sc_thread1` (function) `progs/src/scfuzz.c:161` `static void *sc_thread1(void *arg)`

## progs/src/secprobe.c
Depends on: `progs/minios_abi.h`
- `sp_syscall6` (function) `progs/src/secprobe.c:10` `static long sp_syscall6(long n, long a, long b, long c, long d, long e, long f)`
- `sp_write` (function) `progs/src/secprobe.c:22` `static void sp_write(const char *s)`
- `sp_num` (function) `progs/src/secprobe.c:28` `static void sp_num(long v)`
- `sp_entry` (function) `progs/src/secprobe.c:51` `void sp_entry(long argc, long argv)`

## progs/src/sh.c
Depends on: `progs/minios_abi.h`
- `in` (function) `progs/src/sh.c:6` `* Unix shell to land in (docs/spec/users.md);`
- `sh_syscall6` (function) `progs/src/sh.c:27` `static long sh_syscall6(long n, long a1, long a2, long a3, long a4, long a5, long a6)`
- `sh_strlen` (function) `progs/src/sh.c:51` `static unsigned long sh_strlen(const char *s)`
- `sh_write` (function) `progs/src/sh.c:57` `static void sh_write(const char *s)`
- `sh_streq` (function) `progs/src/sh.c:61` `static int sh_streq(const char *a, const char *b)`
- `sh_line_mode` (function) `progs/src/sh.c:68` `static void sh_line_mode(void)` -- Canonical terminal mode: the kernel line discipline owns echo, * erase, kill and word erase (docs/spec/users.md).
- `sh_read_line` (function) `progs/src/sh.c:82` `static void sh_read_line(char *buf, unsigned cap)`
- `sh_tokenize` (function) `progs/src/sh.c:99` `static int sh_tokenize(char *line, char **argv, int cap)`
- `sh_entry` (function) `progs/src/sh.c:114` `void sh_entry(long argc, char **argv)`

## progs/src/shell.py
Depends on: `progs/lua/minios.c`
- `run_capture` (function) `progs/src/shell.py:20` `def run_capture(cmd, args)`
- `expand` (function) `progs/src/shell.py:30` `def expand(line, env)`
- `main` (function) `progs/src/shell.py:36` `def main()`

## progs/src/sign.c
- `printf` (function) `progs/src/sign.c:28` `int printf();`
- `strcmp` (function) `progs/src/sign.c:29` `int strcmp();`
- `fopen` (function) `progs/src/sign.c:30` `void *fopen();`
- `fclose` (function) `progs/src/sign.c:31` `int fclose();`
- `fread` (function) `progs/src/sign.c:32` `int fread();`
- `fwrite` (function) `progs/src/sign.c:33` `int fwrite();`
- `fseek` (function) `progs/src/sign.c:34` `int fseek();`
- `ftell` (function) `progs/src/sign.c:35` `int ftell();`
- `malloc` (function) `progs/src/sign.c:36` `void *malloc();`
- `free` (function) `progs/src/sign.c:37` `void free();`
- `sign_hexval` (function) `progs/src/sign.c:89` `static unsigned int sign_hexval(char c)` -- static unsigned int sign_k[160]; static unsigned int sign_h[16]; static unsigned int sign_w[160]; static char...
- `sign_unhex` (function) `progs/src/sign.c:100` `static void sign_unhex(char *out, char *in, int n)` -- static unsigned int sign_ga[32]; /** Docstring: Hex digit value, 0 outside hex. static unsigned int sign_hexval(char...
- `sign_byte` (function) `progs/src/sign.c:111` `static unsigned int sign_byte(char *p, int i)` -- } /** Docstring: Decode 2*n hex chars into n bytes. static void sign_unhex(char *out, char *in, int n) { int i = 0...
- `sign_copy` (function) `progs/src/sign.c:119` `static void sign_copy(char *dst, char *src, int n)` -- out[i] = (char)((hi << 4) | lo); i++; } } /** Docstring: Unsigned byte at index, the aes.c masking idiom. static...
- `sign_strlen` (function) `progs/src/sign.c:128` `static int sign_strlen(char *s)` -- v = v + 256; return (unsigned int)v; } /** Docstring: Copy n bytes. static void sign_copy(char *dst, char *src, int...
- `sign_le16` (function) `progs/src/sign.c:136` `static unsigned int sign_le16(char *p, int off)` -- dst[i] = src[i]; i++; } } /** Docstring: String length. static int sign_strlen(char *s) { int n = 0; while (s[n] !=...
- `sign_le32` (function) `progs/src/sign.c:141` `static unsigned int sign_le32(char *p, int off)` -- /** Docstring: String length. static int sign_strlen(char *s) { int n = 0; while (s[n] != 0) n = n + 1; return n; }...
- `sign_put32` (function) `progs/src/sign.c:147` `static void sign_put32(char *p, int off, unsigned int v)` -- } /** Docstring: Little-endian u16 at offset. static unsigned int sign_le16(char *p, int off) { return sign_byte(p...
- `sign_offok` (function) `progs/src/sign.c:180` `static int sign_offok(char *p, int off, int *lo)` -- if (hi < 10) out[2 * i] = (char)(48 + hi); else out[2 * i] = (char)(87 + hi); if (lo < 10) out[2 * i + 1] =...
- `below` (function) `progs/src/sign.c:195` `* every other op below (`|`, `<<`) is low-32 exact. */
static void sign_rotr(unsigned int *lo, un...`
- `sign_borrow2` (function) `progs/src/sign.c:230` `static unsigned int sign_borrow2(unsigned int x, unsigned int y, unsigned int s)` -- Docstring: Borrow out of x minus y into s, without comparisons. * Same miniGCC rationale as sign_carry2: sanitize...
- `sign_add3` (function) `progs/src/sign.c:237` `static unsigned int sign_add3(unsigned int *s, unsigned int a, unsigned int b, unsigned int c)` -- Docstring: Borrow out of x minus y into s, without comparisons. * Same miniGCC rationale as sign_carry2: sanitize...
- `sign_be32` (function) `progs/src/sign.c:247` `static unsigned int sign_be32(char *p, int off)` -- return (t >> 31) & 1; } /** Docstring: Add three words with carry, returning the new carry. static unsigned int...
- `sign_block` (function) `progs/src/sign.c:253` `static void sign_block(void)` -- unsigned int cy = sign_carry2(a, b, t); unsigned int u = t + c; cy = cy + sign_carry2(t, c, u); s = u; return cy; }...
- `sign_sha_init` (function) `progs/src/sign.c:387` `static void sign_sha_init(void)` -- i = 0; while (i < 16) { unsigned int n = sign_h[i] + st[i]; unsigned int cy = 0; cy = sign_carry2(sign_h[i], st[i]...
- `sign_sha_update` (function) `progs/src/sign.c:410` `static void sign_sha_update(char *data, int len)` -- sign_h[8] = 0xade682d1; sign_h[9] = 0x510e527f; sign_h[10] = 0x2b3e6c1f; sign_h[11] = 0x9b05688c; sign_h[12] =...
- `sign_sha_final` (function) `progs/src/sign.c:442` `static void sign_sha_final(char *out)` -- Docstring: Finish the digest into 64 bytes.
- `sign_feed32` (function) `progs/src/sign.c:490` `static void sign_feed32(unsigned int v)` -- while (s < 8) { int ww = 0; if (s < 4) ww = (int)((sign_h[2 * i + 1] >> (24 - 8 * s)) & 255); else ww =...
- `sign_key_init` (function) `progs/src/sign.c:500` `static void sign_key_init(void)` -- } } /** Docstring: Feed a u32 into the digest little-endian. static void sign_feed32(unsigned int v) { char b[4]...
- `fe_copy` (function) `progs/src/sign.c:549` `static void fe_copy(unsigned int *r, unsigned int *a)` -- sign_q4[5] = 4294967295; sign_q4[6] = 4294967295; sign_q4[7] = 2147483647; sign_l8[0] = 1559614445; sign_l8[1] =...
- `fe_zero` (function) `progs/src/sign.c:558` `static void fe_zero(unsigned int *r)` -- sign_l8[6] = 0; sign_l8[7] = 268435456; } /** Docstring: Copy eight limbs. static void fe_copy(unsigned int *r...
- `fe_one` (function) `progs/src/sign.c:567` `static void fe_one(unsigned int *r)` -- i = i + 1; } } /** Docstring: Zero eight limbs. static void fe_zero(unsigned int *r) { int i = 0; while (i < 8) {...
- `fe_cmov` (function) `progs/src/sign.c:573` `static void fe_cmov(unsigned int *r, unsigned int *b, unsigned int flag)` -- int i = 0; while (i < 8) { r[i] = 0; i = i + 1; } } /** Docstring: One as eight limbs. static void fe_one(unsigned...
- `fe_ge` (function) `progs/src/sign.c:586` `static unsigned int fe_ge(unsigned int *a, unsigned int *b)` -- Docstring: 1 when a holds at least b, else 0.
- `fe_rawsub` (function) `progs/src/sign.c:601` `static void fe_rawsub(unsigned int *r, unsigned int *a, unsigned int *b)` -- unsigned int borrow = 0; int i = 0; while (i < 8) { unsigned int t1 = a[i] - borrow; unsigned int c0 =...
- `fe_add` (function) `progs/src/sign.c:617` `static void fe_add(unsigned int *r, unsigned int *a, unsigned int *b)` -- int i = 0; while (i < 8) { unsigned int ai = a[i]; unsigned int t1 = ai - borrow; unsigned int c0 = sign_borrow2(ai...
- `fe_sub` (function) `progs/src/sign.c:636` `static void fe_sub(unsigned int *r, unsigned int *a, unsigned int *b)` -- unsigned int s1 = a[i] + b[i]; unsigned int c0 = sign_carry2(a[i], b[i], s1); unsigned int s2 = s1 + carry; unsigned...
- `bits` (function) `progs/src/sign.c:672` `* values here always fit 32 bits (limbs below 2^16, carries and
 * products below 2^32), so the s...`
- `fe_foldadd` (function) `progs/src/sign.c:690` `static void fe_foldadd(unsigned int *row, int at, unsigned int x)` -- unsigned int carry = 0; carry = (v << 32) >> 32; while (i < 32 && carry != 0) { unsigned int rv = 0; unsigned int s...
- `fe_mul` (function) `progs/src/sign.c:696` `static void fe_mul(unsigned int *r, unsigned int *a, unsigned int *b)` -- s = rv + carry; row[i] = s & 65535; carry = s >> 16; i = i + 1; } } /** Docstring: Fold 38 times a sub-2^16 limb...
- `fe_sq` (function) `progs/src/sign.c:766` `static void fe_sq(unsigned int *r, unsigned int *a)` -- fe_zero(back); back[0] = acc[16] * 38; fe_add(t, t, back); k = 0; while (k < 3) { if (fe_ge(t, sign_q4) == 1)...
- `fe_inv` (function) `progs/src/sign.c:771` `static void fe_inv(unsigned int *r, unsigned int *a)` -- if (fe_ge(t, sign_q4) == 1) fe_rawsub(t, t, sign_q4); k = k + 1; } fe_copy(r, t); } } /** Docstring: Square mod q....
- `fe_frombytes` (function) `progs/src/sign.c:790` `static void fe_frombytes(unsigned int *r, char *b)` -- while (i < 255) { unsigned int bit = 1; if (i == 252 || i == 250) bit = 0; fe_sq(tmp, acc); fe_copy(acc, tmp)...
- `fe_tobytes` (function) `progs/src/sign.c:800` `static void fe_tobytes(char *b, unsigned int *a)` -- fe_copy(r, acc); } /** Docstring: Load 32 bytes into eight limbs. static void fe_frombytes(unsigned int *r, char *b)...
- `fe_curved` (function) `progs/src/sign.c:812` `static void fe_curved(unsigned int *d, unsigned int *d2)` -- /** Docstring: Store eight limbs as 32 bytes. static void fe_tobytes(char *b, unsigned int *a) { int i = 0; while (i...
- `ge_copy` (function) `progs/src/sign.c:829` `static void ge_copy(unsigned int *r, unsigned int *a)` -- unsigned int inv[8]; unsigned int zero[8]; fe_zero(num); fe_zero(den); num[0] = 121665; den[0] = 121666; fe_inv(inv...
- `fe_off` (function) `progs/src/sign.c:845` `static unsigned int *fe_off(unsigned int *p, int n)` -- Docstring: Address of limb n from a limb base.  miniGCC scales `a[i]` by 8 (its `unsigned int` slot) but adds raw...
- `ge_cmov` (function) `progs/src/sign.c:850` `static void ge_cmov(unsigned int *r, unsigned int *b, unsigned int flag)` -- Docstring: Address of limb n from a limb base.  miniGCC scales `a[i]` by 8 (its `unsigned int` slot) but adds raw...
- `ge_add` (function) `progs/src/sign.c:860` `static void ge_add(unsigned int *r, unsigned int *p, unsigned int *q, unsigned int *d2)` -- return p + n * 8; } /** Docstring: Masked point select, no secret branches. static void ge_cmov(unsigned int *r...
- `ge_double` (function) `progs/src/sign.c:892` `static void ge_double(unsigned int *r, unsigned int *p)` -- fe_mul(c, t0, d2); fe_add(t0, fe_off(p, 16), fe_off(p, 16)); fe_mul(d, t0, fe_off(q, 16)); fe_sub(e, b, a)...
- `ge_scalarmult` (function) `progs/src/sign.c:926` `static void ge_scalarmult(unsigned int *r, unsigned int *p, char *s, unsigned int *d2)` -- fe_zero(na); fe_sub(na, na, a); fe_add(g, na, b); fe_sub(f, g, c); fe_zero(nb); fe_sub(nb, nb, b); fe_add(h, na...
- `sc_mod_l` (function) `progs/src/sign.c:951` `static void sc_mod_l(unsigned int *r, unsigned int *t16)` -- while (i >= 0) { unsigned int bit = 0; if (((sign_byte(s, i >> 3) >> (i & 7)) & 1) == 1) bit = 1; ge_double(dbl...
- `sc_mul_add` (function) `progs/src/sign.c:1013` `static void sc_mul_add(unsigned int *r, unsigned int *a, unsigned int *b, unsigned int *c)` -- rem[8] = rem[8] - borrow; } s = s + 1; } b = b + 1; } k = 0; while (k < 8) { r[k] = rem[k]; k = k + 1; } } /**...
- `sign_rev32` (function) `progs/src/sign.c:1070` `static void sign_rev32(char *b)` -- carry = c0 | c1; i = i + 1; } while (i < 16) { unsigned int s = t16[i] + carry; carry = sign_carry2(t16[i], carry...
- `sign_points_init` (function) `progs/src/sign.c:1081` `static void sign_points_init(void)` -- } /** Docstring: Reverse 32 bytes in place, big-endian hex to limbs. static void sign_rev32(char *b) { int i = 0...
- `sign_digest` (function) `progs/src/sign.c:1112` `static void sign_digest(char *sig, char *digest)` -- fe_copy(fe_off(sign_gb, 8), t); fe_one(fe_off(sign_gb, 16)); fe_mul(t, sign_gb, fe_off(sign_gb, 8))...
- `sign_read` (function) `progs/src/sign.c:1232` `static char *sign_read(char *name, int *len)` -- while (i < 16) { t16[i] = sign_byte(hrambytes, 4 * i) | (sign_byte(hrambytes, 4 * i + 1) << 8) |...
- `sign_write` (function) `progs/src/sign.c:1260` `static int sign_write(char *name, char *data, int len)` -- len = 1; buf = malloc(*len); if (buf == 0) { fclose(f); return 0; } got = fread(buf, 1, *len, f); fclose(f); if (got...
- `sign_note_span` (function) `progs/src/sign.c:1273` `static int sign_note_span(char *img, int off, int len, int *desc)` -- /** Docstring: Write a whole file, 0 on success. static int sign_write(char *name, char *data, int len) { void *f =...
- `sign_digest_of` (function) `progs/src/sign.c:1307` `static int sign_digest_of(char *img, int size, int entry, char *ph, int phnum, char *digest)` -- Docstring: Build the canonical digest over entry plus PT_LOADs.
- `sign_patch_notes` (function) `progs/src/sign.c:1356` `static int sign_patch_notes(char *img, int size, char *ph, int phnum, char *desc)` -- sign_feed32(0); start = poff; if (start < SIGN_EHDR_SIZE) start = SIGN_EHDR_SIZE; end = poff + pfilesz; if (start <...
- `sign_append` (function) `progs/src/sign.c:1393` `static int sign_append(char *name, char *img, int size, int shoff, int shnum, int shentsize,
    ...` -- rc = sign_note_span(img, poff, pfilesz, &slot); if (rc == 1 && img[slot] == SIGN_KEY_ID) { while (k <...
- `sign_file` (function) `progs/src/sign.c:1529` `static int sign_file(char *name)` -- int sn = shnum + 1; out[60] = (char)(sn & 255); out[61] = (char)((sn >> 8) & 255); } } if (sign_write(name, out...
- `sign_selftest` (function) `progs/src/sign.c:1637` `static int sign_selftest(void)` -- Docstring: In-OS differential selftest, pinned by BDD.
- `main` (function) `progs/src/sign.c:1657` `int main(int argc, char **argv)`

## progs/src/sigtest.c
- `sg_restorer` (function) `progs/src/sigtest.c:57` `static void sg_restorer(void)`
- `sg_handler` (function) `progs/src/sigtest.c:61` `static void sg_handler(int sig)`
- `sg_strlen` (function) `progs/src/sigtest.c:65` `static unsigned long sg_strlen(const char *s)`
- `sg_write` (function) `progs/src/sigtest.c:71` `static void sg_write(const char *s)`
- `sg_exit` (function) `progs/src/sigtest.c:75` `static void sg_exit(long code)`

## progs/src/spin.c
- `lx_syscall3` (function) `progs/src/spin.c:11` `static long lx_syscall3(long n, long a1, long a2, long a3)`
- `lx_strlen` (function) `progs/src/spin.c:20` `static unsigned long lx_strlen(const char *s)`
- `lx_write` (function) `progs/src/spin.c:26` `static void lx_write(const char *s)`
- `lx_write_int` (function) `progs/src/spin.c:30` `static void lx_write_int(long v)`
- `lx_atoi` (function) `progs/src/spin.c:42` `static long lx_atoi(const char *s)`
- `spin_u32` (function) `progs/src/spin.c:66` `static void spin_u32(unsigned char *d, unsigned long v)`
- `spin_hdr` (function) `progs/src/spin.c:73` `static void spin_hdr(unsigned char *d, unsigned long id, unsigned long op,
        unsigned long ...`
- `spin_box_ok` (function) `progs/src/spin.c:82` `static int spin_box_ok(const char *box)`
- `spin_hex8` (function) `progs/src/spin.c:95` `static void spin_hex8(unsigned int v, char *dst)`
- `spin_write_all` (function) `progs/src/spin.c:104` `static long spin_write_all(long fd, const unsigned char *buf, long len)`
- `spin_emit` (function) `progs/src/spin.c:114` `static int spin_emit(const char *box, unsigned int seq,
        const unsigned char *msg, long mlen)`
- `spin_raw_file` (function) `progs/src/spin.c:145` `static int spin_raw_file(const char *box)`
- `spin_pixels` (function) `progs/src/spin.c:169` `static void spin_pixels(long off)`
- `spin_wl` (function) `progs/src/spin.c:181` `static int spin_wl(const char *box, const char *narg)`
- `lmain` (function) `progs/src/spin.c:225` `int lmain(long argc, char **argv)`

## progs/src/thdemo.c
Depends on: `progs/minios_abi.h`, `progs/src/mthreads.h`
- `threads` (function) `progs/src/thdemo.c:3` `* * Ten threads (1 main + 5 producers + 4 consumers) share one address * space through thread_spawn (MiniOS syscall...`
- `producer` (function) `progs/src/thdemo.c:36` `static void *producer(void *p)`
- `consumer` (function) `progs/src/thdemo.c:57` `static void *consumer(void *p)`
- `main` (function) `progs/src/thdemo.c:82` `int main(void)`

## progs/src/w1.c
- `write` (function) `progs/src/w1.c:1` `int write(int fd, char *buf, int n);`
- `main` (function) `progs/src/w1.c:3` `int main(void)`

## progs/tls_u/tls_u_main.c
Depends on: `headers/tls.h`, `headers/tls_port.h`, `kernel/string.c`
- `syscall` (function) `progs/tls_u/tls_u_main.c:10` `* the MiniOS DNS syscall (200, sig 0: error-check only, sends nothing).
 * The kernel keeps servi...`
- `parse_port` (function) `progs/tls_u/tls_u_main.c:47` `static int parse_port(const char *s)` -- Strict port parser (clang-tidy cert-err34-c: atoi reports no errors, so "abc" and overflow both become 0 and fail...
- `main` (function) `progs/tls_u/tls_u_main.c:61` `int main(int argc, char **argv)`

## progs/tls_u/tls_u_port.c
Depends on: `kernel/string.c`, `kernel/time.c`
- `sockets` (function) `progs/tls_u/tls_u_port.c:5` `* sockets: on the host they are host sockets (used by the
 * openssl-s_server interop test), insi...`
- `tls_u_recv` (function) `progs/tls_u/tls_u_port.c:39` `int tls_u_recv(int fd, char *buf, int len)`
- `tls_u_recv_timeout` (function) `progs/tls_u/tls_u_port.c:44` `int tls_u_recv_timeout(int fd, char *buf, int len, unsigned long ms)`
- `tls_u_close` (function) `progs/tls_u/tls_u_port.c:55` `void tls_u_close(int fd)`
- `tls_free_fd` (function) `progs/tls_u/tls_u_port.c:66` `void tls_free_fd(int fd);` -- Session-aware close for multi-fetch processes (freedom follows redirects and linked stylesheets, reusing the lowest...
- `tls_close` (function) `progs/tls_u/tls_u_port.c:67` `void tls_close(int fd)` -- Session-aware close for multi-fetch processes (freedom follows redirects and linked stylesheets, reusing the lowest...
- `tls_now_days` (function) `progs/tls_u/tls_u_port.c:72` `long tls_now_days(void)`
- `tls_random` (function) `progs/tls_u/tls_u_port.c:78` `void tls_random(unsigned char *out, unsigned len)`
- `u_raw_syscall3` (function) `progs/tls_u/tls_u_port.c:99` `static long u_raw_syscall3(long n, long a1, long a2, long a3)`
- `parse_quad` (function) `progs/tls_u/tls_u_port.c:122` `static int parse_quad(const char *s, unsigned *ip_out)` -- Strict dotted-quad parser (clang-tidy cert-err34-c: sscanf %u has undefined overflow and accepts whitespace/sign, so...
- `tls_u_resolve` (function) `progs/tls_u/tls_u_port.c:147` `int tls_u_resolve(const char *host, unsigned *ip_out)`
- `answer` (function) `progs/tls_u/tls_u_port.c:163` `* answer (some resolvers go IPv6-only on the first query). */ memset(&hints, 0, sizeof(hints));`
- `net_dns_resolve` (function) `progs/tls_u/tls_u_port.c:183` `int net_dns_resolve(const char *host)` -- freedom's resolver name: kernel DNS value semantics (u32 host order, * -1 on failure).

## progs/topogpt3/topogpt3.c
Depends on: `kernel/string.c`
- `printf` (function) `progs/topogpt3/topogpt3.c:28` `extern int printf(const char *, ...);`
- `fprintf` (function) `progs/topogpt3/topogpt3.c:29` `extern int fprintf(FILE *, const char *, ...);`
- `sprintf` (function) `progs/topogpt3/topogpt3.c:30` `extern int sprintf(char *, const char *, ...);`
- `snprintf` (function) `progs/topogpt3/topogpt3.c:31` `extern int snprintf(char *, unsigned long, const char *, ...);`
- `puts` (function) `progs/topogpt3/topogpt3.c:32` `extern int puts(const char *);`
- `putchar` (function) `progs/topogpt3/topogpt3.c:33` `extern int putchar(int);`
- `fputc` (function) `progs/topogpt3/topogpt3.c:34` `extern int fputc(int, FILE *);`
- `fputs` (function) `progs/topogpt3/topogpt3.c:35` `extern int fputs(const char *, FILE *);`
- `fopen` (function) `progs/topogpt3/topogpt3.c:36` `extern FILE *fopen(const char *, const char *);`
- `fclose` (function) `progs/topogpt3/topogpt3.c:37` `extern int fclose(FILE *);`
- `fread` (function) `progs/topogpt3/topogpt3.c:38` `extern unsigned long fread(void *, unsigned long, unsigned long, FILE *);`
- `fwrite` (function) `progs/topogpt3/topogpt3.c:39` `extern unsigned long fwrite(const void *, unsigned long, unsigned long, FILE *);`
- `fseek` (function) `progs/topogpt3/topogpt3.c:40` `extern int fseek(FILE *, long, int);`
- `ftell` (function) `progs/topogpt3/topogpt3.c:41` `extern long ftell(FILE *);`
- `fflush` (function) `progs/topogpt3/topogpt3.c:42` `extern int fflush(FILE *);`
- `malloc` (function) `progs/topogpt3/topogpt3.c:47` `extern void *malloc(unsigned long);` -- define NULL ((void*)0) define SEEK_SET 0 define SEEK_CUR 1 define SEEK_END 2
- `free` (function) `progs/topogpt3/topogpt3.c:48` `extern void free(void *);`
- `memcpy` (function) `progs/topogpt3/topogpt3.c:49` `extern void *memcpy(void *, const void *, unsigned long);`
- `memset` (function) `progs/topogpt3/topogpt3.c:50` `extern void *memset(void *, int, unsigned long);`
- `strcmp` (function) `progs/topogpt3/topogpt3.c:51` `extern int strcmp(const char *, const char *);`
- `strncmp` (function) `progs/topogpt3/topogpt3.c:52` `extern int strncmp(const char *, const char *, unsigned long);`
- `strlen` (function) `progs/topogpt3/topogpt3.c:53` `extern unsigned long strlen(const char *);`
- `strstr` (function) `progs/topogpt3/topogpt3.c:54` `extern char *strstr(const char *, const char *);`
- `tg_exp` (function) `progs/topogpt3/topogpt3.c:114` `static float tg_exp(float x)`
- `tg_tanh` (function) `progs/topogpt3/topogpt3.c:128` `static float tg_tanh(float x)`
- `tg_sin` (function) `progs/topogpt3/topogpt3.c:135` `static float tg_sin(float x)`
- `tg_cos` (function) `progs/topogpt3/topogpt3.c:144` `static float tg_cos(float x)`
- `tg_fabs` (function) `progs/topogpt3/topogpt3.c:148` `static float tg_fabs(float x)`
- `tg_log` (function) `progs/topogpt3/topogpt3.c:152` `static float tg_log(float x)`
- `tg_fmax` (function) `progs/topogpt3/topogpt3.c:164` `static float tg_fmax(float a, float b)`
- `tg_fmin` (function) `progs/topogpt3/topogpt3.c:168` `static float tg_fmin(float a, float b)`
- `load_vocab` (function) `progs/topogpt3/topogpt3.c:255` `static void load_vocab(const char *path)`
- `build_torus_graph` (function) `progs/topogpt3/topogpt3.c:296` `static void build_torus_graph(void)`
- `precompute_rope` (function) `progs/topogpt3/topogpt3.c:327` `static void precompute_rope(void)`
- `matvec` (function) `progs/topogpt3/topogpt3.c:359` `static void matvec(const float *W, const float *x, float *y, int rows, int cols)`
- `matvec_bias` (function) `progs/topogpt3/topogpt3.c:370` `static void matvec_bias(const float *W, const float *b, const float *x, float *y,
               ...`
- `rmsnorm` (function) `progs/topogpt3/topogpt3.c:382` `static void rmsnorm(const float *x, const float *w, float *y, int d)`
- `softmax` (function) `progs/topogpt3/topogpt3.c:391` `static void softmax(float *x, int n)`
- `gelu` (function) `progs/topogpt3/topogpt3.c:400` `static void gelu(float *x, int n)`
- `silu` (function) `progs/topogpt3/topogpt3.c:410` `static void silu(float *x, int n)`
- `swiglu` (function) `progs/topogpt3/topogpt3.c:418` `static void swiglu(const float *gate_w, const float *up_w, const float *down_w,
                 ...`
- `quat_normalize` (function) `progs/topogpt3/topogpt3.c:435` `static void quat_normalize(float *q)`
- `quat_hamilton` (function) `progs/topogpt3/topogpt3.c:440` `static void quat_hamilton(const float *a, const float *b, float *c)`
- `quat_linear` (function) `progs/topogpt3/topogpt3.c:448` `static void quat_linear(const float *Ww, const float *Wx, const float *Wy, const float *Wz,
     ...` -- static void quat_normalize(float *q) { float n = tg_sqrt(q[0]*q[0] + q[1]*q[1] + q[2]*q[2] + q[3]*q[3]); if (n >...
- `ifft_radix2` (function) `progs/topogpt3/topogpt3.c:505` `static void ifft_radix2(float *real, float *imag, int n)`
- `rfft` (function) `progs/topogpt3/topogpt3.c:513` `static void rfft(const float *x, float *Xr, float *Xi, int n)` -- cur_r = nr; } } } } static void ifft_radix2(float *real, float *imag, int n) { int i; for (i = 0; i < n; i++)...
- `irfft` (function) `progs/topogpt3/topogpt3.c:522` `static void irfft(const float *Xr, const float *Xi, float *x, int n)` -- fft_radix2(real, imag, n); for (i = 0; i < n; i++) { real[i] /= (float)n; imag[i] = -imag[i] / (float)n; } } /* Real...
- `filter1d` (function) `progs/topogpt3/topogpt3.c:537` `static void filter1d(const float *x, const float *kr, const float *ki,
                      floa...`
- `ifft2d` (function) `progs/topogpt3/topogpt3.c:580` `static void ifft2d(float *data_r, float *data_i, int h, int w)`
- `rfft2d_real` (function) `progs/topogpt3/topogpt3.c:602` `static void rfft2d_real(const float *data, float *out_r, float *out_i,
                         i...` -- ifft_radix2(row_re, row_im, w); for (c = 0; c < w; c++) { re[r*w+c] = row_re[c]; im[r*w+c] = row_im[c]; } } /* IFFT...
- `irfft2d` (function) `progs/topogpt3/topogpt3.c:629` `static void irfft2d(const float *in_r, const float *in_i, float *out,
                     int h,...` -- for (r = 0; r < h; r++) { col_re[r] = re[r*w+c]; col_im[r] = im[r*w+c]; } fft_radix2(col_re, col_im, h); for (r = 0...
- `cmul` (function) `progs/topogpt3/topogpt3.c:664` `static void cmul(float ar, float ai, float cr, float di, float *rr, float *ri)`
- `spectral_contract` (function) `progs/topogpt3/topogpt3.c:670` `static void spectral_contract(const float *Wr, const float *Wi,
                               co...`
- `quat_spectral_layer_2d` (function) `progs/topogpt3/topogpt3.c:695` `static void quat_spectral_layer_2d(
    const float *x, float *y,
    const float *kr_w, const fl...`
- `spectral_ae_encode` (function) `progs/topogpt3/topogpt3.c:785` `static void spectral_ae_encode(const float *x, float *z, const LayerWeights *lw)`
- `spectral_ae_decode` (function) `progs/topogpt3/topogpt3.c:793` `static void spectral_ae_decode(const float *z, float *x, const LayerWeights *lw)`
- `process_torus_grid` (function) `progs/topogpt3/topogpt3.c:800` `static void process_torus_grid(const float *grid, float *out, const LayerWeights *lw)`
- `torus_soft_assign` (function) `progs/topogpt3/topogpt3.c:821` `static void torus_soft_assign(const float *phi1, const float *phi2,
                             ...`
- `message_passing` (function) `progs/topogpt3/topogpt3.c:843` `static void message_passing(const float *node_feat, float *out,
                             cons...`
- `torus_brain_forward` (function) `progs/topogpt3/topogpt3.c:888` `static void torus_brain_forward(const float *x, float *out, float *recon_loss,
                  ...`
- `attention_forward` (function) `progs/topogpt3/topogpt3.c:978` `static void attention_forward(const float *x, float *out, int layer_idx, int pos, int total_kv_co...`
- `moe_forward` (function) `progs/topogpt3/topogpt3.c:1078` `static void moe_forward(const float *x, float *out, const LayerWeights *lw)`
- `forward` (function) `progs/topogpt3/topogpt3.c:1128` `static void forward(const int *token_ids, int seq_len, float *logits_out)`
- `tokenize_string` (function) `progs/topogpt3/topogpt3.c:1195` `static int tokenize_string(const char *text, int *tokens, int max_tokens)`
- `apply_temperature` (function) `progs/topogpt3/topogpt3.c:1210` `static void apply_temperature(float *logits, int n, float temp)`
- `apply_repetition_penalty` (function) `progs/topogpt3/topogpt3.c:1216` `static void apply_repetition_penalty(float *logits, int n, const int *tokens,
                   ...`
- `apply_top_k` (function) `progs/topogpt3/topogpt3.c:1229` `static void apply_top_k(float *logits, int n, int k)`
- `sample` (function) `progs/topogpt3/topogpt3.c:1248` `static int sample(const float *logits, int n)`
- `load_weights` (function) `progs/topogpt3/topogpt3.c:1282` `static int load_weights(const char *path)`
- `load_weights_fp16` (function) `progs/topogpt3/topogpt3.c:1452` `static int load_weights_fp16(const char *path)`
- `load_weights_auto` (function) `progs/topogpt3/topogpt3.c:1583` `static int load_weights_auto(const char *path)` -- printf("  Layer %d loaded\n", i); } READ_TENSOR16(W.final_norm, D_MODEL); #undef SKIP_TENSOR16 #undef READ_TENSOR16...
- `time_now_ms` (function) `progs/topogpt3/topogpt3.c:1600` `static double time_now_ms(void)`
- `decode_token` (function) `progs/topogpt3/topogpt3.c:1614` `static void decode_token(int tid)`
- `load_token_file` (function) `progs/topogpt3/topogpt3.c:1629` `static int load_token_file(const char *path, int *out_ids, int max_ids)` -- if (tid < 256) { /* Map GPT-2 byte-level encoding back to original byte int n = tid; if (n < 94) n += 33; else if (n...
- `decode_token_tiktoken` (function) `progs/topogpt3/topogpt3.c:1652` `static void decode_token_tiktoken(int tid)` -- if (fread(&n, 4, 1, f) != 1) { fclose(f); return 0; } if (n > (unsigned)max_ids) n = max_ids; int count = (int)n...
- `generate_tokens` (function) `progs/topogpt3/topogpt3.c:1661` `static void generate_tokens(int *prompt_tokens, int n_prompt, int max_new_tokens,
               ...`
- `generate` (function) `progs/topogpt3/topogpt3.c:1725` `static void generate(const char *prompt, int max_new_tokens, float temperature,
                 ...`
- `interactive_mode` (function) `progs/topogpt3/topogpt3.c:1736` `static void interactive_mode(void)`
- `print_help` (function) `progs/topogpt3/topogpt3.c:1850` `static void print_help(void)`
- `main` (function) `progs/topogpt3/topogpt3.c:1885` `int main(int argc, char **argv)`

## progs/vedit/vedit.c
Depends on: `headers/leakcheck.h`, `kernel/string.c`, `progs/nuklear/nuklear_minios.h`, `progs/nuklear/nuklear_theme.h`
- `vedit_getc_raw` (function) `progs/vedit/vedit.c:38` `static long vedit_getc_raw(long blocking)` -- #include <stdio.h> #include <stdlib.h> #include <string.h> #include <stdint.h> #include <sys/stat.h> #include...
- `vedit_set_title` (function) `progs/vedit/vedit.c:47` `static long vedit_set_title(const char *t)` -- #define MINIOS_LEAKCHECK_IMPL #define MINIOS_LK_ENABLE #include "leakcheck.h" /** Platform syscalls vedit needs...
- `vedit_spawn` (function) `progs/vedit/vedit.c:56` `static long vedit_spawn(const char *path, const char *redir, int argc,
                        co...` -- : "rcx", "r11", "memory"); return ret; } /** Set the graphics window title. static long vedit_set_title(const char...
- `vedit_vga` (function) `progs/vedit/vedit.c:68` `static long vedit_vga(int on)` -- /** Run a program through SYS_SPAWN, preserving the IDE across the child. static long vedit_spawn(const char *path...
- `vedit_kbd_raw` (function) `progs/vedit/vedit.c:80` `static long vedit_kbd_raw(int on)` -- Force cooked keyboard mode: GETC_RAW (this editor's only key source) starves while raw mode diverts PS/2 bytes to...
- `vedit_time_ms` (function) `progs/vedit/vedit.c:89` `static unsigned long vedit_time_ms(void)` -- Force cooked keyboard mode: GETC_RAW (this editor's only key source) starves while raw mode diverts PS/2 bytes to...
- `vedit_clip_set` (function) `progs/vedit/vedit.c:97` `static long vedit_clip_set(const char *s, long len)` -- : "a"(MINIOS_SYS_KBD_RAW), "D"((long)on) : "rcx", "r11", "memory"); return ret; } /** Wall-clock milliseconds for...
- `vedit_clip_get` (function) `progs/vedit/vedit.c:105` `static long vedit_clip_get(char *out, long cap)`
- `vedit_c_bg` (function) `progs/vedit/vedit.c:183` `static struct nk_color vedit_c_bg(void)` -- /* ---- Decoded keys above any byte ---- #define VEDIT_KEY_UP 1000 #define VEDIT_KEY_DOWN 1001 #define...
- `vedit_c_gutter` (function) `progs/vedit/vedit.c:184` `static struct nk_color vedit_c_gutter(void)`
- `vedit_c_default` (function) `progs/vedit/vedit.c:185` `static struct nk_color vedit_c_default(void)`
- `vedit_c_keyword` (function) `progs/vedit/vedit.c:186` `static struct nk_color vedit_c_keyword(void)`
- `vedit_c_string` (function) `progs/vedit/vedit.c:187` `static struct nk_color vedit_c_string(void)`
- `vedit_c_comment` (function) `progs/vedit/vedit.c:188` `static struct nk_color vedit_c_comment(void)`
- `vedit_c_number` (function) `progs/vedit/vedit.c:189` `static struct nk_color vedit_c_number(void)`
- `vedit_c_preproc` (function) `progs/vedit/vedit.c:190` `static struct nk_color vedit_c_preproc(void)`
- `vedit_c_header` (function) `progs/vedit/vedit.c:191` `static struct nk_color vedit_c_header(void)`
- `vedit_c_headtxt` (function) `progs/vedit/vedit.c:192` `static struct nk_color vedit_c_headtxt(void)`
- `vedit_c_status` (function) `progs/vedit/vedit.c:193` `static struct nk_color vedit_c_status(void)`
- `vedit_c_cursor` (function) `progs/vedit/vedit.c:194` `static struct nk_color vedit_c_cursor(void)`
- `vedit_ink` (function) `progs/vedit/vedit.c:196` `static struct nk_color vedit_ink(int col)`
- `definitions` (function) `progs/vedit/vedit.c:268` `* definitions (C99, one file, no headers). */ static void vedit_str_case(char *s, int mode);`
- `vedit_set_msg` (function) `progs/vedit/vedit.c:361` `static void vedit_set_msg(const char *s)`
- `vedit_is_alpha` (function) `progs/vedit/vedit.c:368` `static int vedit_is_alpha(int c)`
- `vedit_is_digit` (function) `progs/vedit/vedit.c:372` `static int vedit_is_digit(int c)`
- `vedit_is_wordc` (function) `progs/vedit/vedit.c:376` `static int vedit_is_wordc(int c)`
- `vedit_is_kw` (function) `progs/vedit/vedit.c:380` `static int vedit_is_kw(const char *table, const char *word, int wlen)`
- `separators` (function) `progs/vedit/vedit.c:403` `* allow_quote exists because C digit separators (1'000'000) are not
 * valid in Python/Lua number...`
- `vedit_parse_number` (function) `progs/vedit/vedit.c:426` `static int vedit_parse_number(const char *t, int len, int i, int allow_quote)`
- `vedit_parse_keyword` (function) `progs/vedit/vedit.c:441` `static int vedit_parse_keyword(const char *t, int len, int i,
                               cons...`
- `vedit_lang_of` (function) `progs/vedit/vedit.c:458` `static int vedit_lang_of(const char *fname)` -- int wl = 0; int j = i; int k; while (j < len && vedit_is_wordc((unsigned char)t[j])) { if (wl < VEDIT_WORD_MAX - 1)...
- `vedit_lang_name` (function) `progs/vedit/vedit.c:479` `static const char *vedit_lang_name(int lang)`
- `vedit_scan_line` (function) `progs/vedit/vedit.c:489` `static int vedit_scan_line(const char *t, int len, int st)` -- } /** Name a highlight language for the status row. static const char *vedit_lang_name(int lang) { if (lang ==...
- `vedit_state_at` (function) `progs/vedit/vedit.c:760` `static int vedit_state_at(int row)` -- } else if (c == '"' || c == '\'') { i = vedit_parse_string(t, len, i); } else if (vedit_is_digit(c)) { i =...
- `vedit_row_ptr` (function) `progs/vedit/vedit.c:769` `static char *vedit_row_ptr(int idx)`
- `vedit_clamp` (function) `progs/vedit/vedit.c:773` `static void vedit_clamp(void)`
- `vedit_follow` (function) `progs/vedit/vedit.c:785` `static void vedit_follow(void)`
- `vedit_insert_char` (function) `progs/vedit/vedit.c:798` `static void vedit_insert_char(int c)`
- `vedit_delete_line_at` (function) `progs/vedit/vedit.c:836` `static void vedit_delete_line_at(int idx)`
- `vedit_backspace` (function) `progs/vedit/vedit.c:847` `static void vedit_backspace(void)`
- `vedit_delete_char` (function) `progs/vedit/vedit.c:883` `static void vedit_delete_char(void)`
- `vedit_split` (function) `progs/vedit/vedit.c:916` `static void vedit_split(void)`
- `vedit_tab` (function) `progs/vedit/vedit.c:969` `static void vedit_tab(void)`
- `vedit_str_case` (function) `progs/vedit/vedit.c:1005` `static void vedit_str_case(char *s, int mode)` -- Upper/lower/capitalize a NUL string in place; mode 1=upper, 2=lower, * 3=capitalize.
- `vedit_str_transpose` (function) `progs/vedit/vedit.c:1032` `static void vedit_str_transpose(char *s, int len, int pos)` -- new_word = 0; } else { if (new_word) { if (c >= 'a' && c <= 'z') s[i] = (char)(c - 32); new_word = 0; } else { if (c...
- `vedit_magic_class` (function) `progs/vedit/vedit.c:1044` `static int vedit_magic_class(int c, const char *cls)` -- Minimal magic matcher (uemacs search.c subset): '.' any, '*' repeat, '^'/'$' anchors, '[...]' classes with ranges...
- `vedit_magic_atom` (function) `progs/vedit/vedit.c:1066` `static int vedit_magic_atom(const char *pat, int c, int *atom_len)`
- `vedit_magic_here` (function) `progs/vedit/vedit.c:1089` `static int vedit_magic_here(const char *text, const char *pat, int *mlen)`
- `vedit_magic_match` (function) `progs/vedit/vedit.c:1150` `static int vedit_magic_match(const char *text, const char *pat, int *mlen)` -- if (vedit_magic_here(text + k, rest, &sub)) { mlen = total + k + sub; return 1; } if (k == 0) break; } return 0; } }...
- `vedit_buf_alloc` (function) `progs/vedit/vedit.c:1179` `static int vedit_buf_alloc(int idx)`
- `vedit_next_buffer` (function) `progs/vedit/vedit.c:1207` `static int vedit_next_buffer(void)`
- `vedit_hist_push` (function) `progs/vedit/vedit.c:1221` `static void vedit_hist_push(const char *fname)`
- `vedit_set_mark` (function) `progs/vedit/vedit.c:1240` `static void vedit_set_mark(void)`
- `vedit_region` (function) `progs/vedit/vedit.c:1248` `static int vedit_region(int *y0, int *x0, int *y1, int *x1)` -- for (k = 0; k < VEDIT_HIST_N - 1; k++) memcpy(vedit_hist[k], vedit_hist[k + 1], VEDIT_FNAME_MAX)...
- `vedit_copy_region` (function) `progs/vedit/vedit.c:1269` `static int vedit_copy_region(void)` -- int t = *y0; y0 = *y1; y1 = t; t = *x0; x0 = *x1; x1 = t; } if (*y0 == *y1 && *x0 == *x1) return 0; if (*y0 >=...
- `vedit_kill_region` (function) `progs/vedit/vedit.c:1299` `static int vedit_kill_region(void)` -- if (a > vedit_used[y]) a = vedit_used[y]; if (b > vedit_used[y]) b = vedit_used[y]; for (k = a; k < b && pos <...
- `vedit_kill_line` (function) `progs/vedit/vedit.c:1345` `static int vedit_kill_line(void)` -- } for (k = 0; k < tail; k++) first[x0 + k] = last[x1 + k]; vedit_used[y0] = x0 + tail; for (y = y1; y > y0; y--)...
- `vedit_yank` (function) `progs/vedit/vedit.c:1383` `static int vedit_yank(void)` -- vedit_kill[vedit_kill_head][0] = '\n'; vedit_kill[vedit_kill_head][1] = 0; vedit_kill_len[vedit_kill_head] = 1...
- `vedit_word_move` (function) `progs/vedit/vedit.c:1416` `static int vedit_word_move(int dir)` -- vedit_row_ptr(vedit_cy)[vedit_cx] = s[k]; vedit_cx++; vedit_dirty = 1; } else { vedit_insert_char((unsigned...
- `vedit_case_word` (function) `progs/vedit/vedit.c:1451` `static int vedit_case_word(int mode)` -- vedit_cx = vedit_used[vedit_cy]; return 0; } while (vedit_cx > 0 && !vedit_is_wordc((unsigned char)l[vedit_cx - 1]))...
- `vedit_transpose` (function) `progs/vedit/vedit.c:1490` `static int vedit_transpose(void)` -- if (mode == 1 && c >= 'a' && c <= 'z') l[k] = (char)(c - 32); else if (mode == 2 && c >= 'A' && c <= 'Z') l[k] =...
- `vedit_goto_fence` (function) `progs/vedit/vedit.c:1513` `static int vedit_goto_fence(void)` -- vedit_set_msg("nothing to transpose"); return -1; } if (vedit_cx <= 0) vedit_cx = 1; if (vedit_cx >=...
- `vedit_count_words` (function) `progs/vedit/vedit.c:1579` `static void vedit_count_words(void)` -- vedit_cy = y; vedit_cx = x; vedit_msg[0] = 0; return 0; } depth--; } } } vedit_set_msg("no match"); return -1; } /**...
- `vedit_match_at` (function) `progs/vedit/vedit.c:1622` `static int vedit_match_at(int row, int col, const char *needle, int magic,
                      ...` -- printf("vedit: %s\n", nb); } /* ---- uemacs F2: magic search, isearch, replace, fill ---- #define VEDIT_FILL_COL 72...
- `vedit_search_fwd` (function) `progs/vedit/vedit.c:1659` `static int vedit_search_fwd(int row, int col, const char *needle, int magic,
                    ...` -- if (avail > VEDIT_LINE_MAX) avail = VEDIT_LINE_MAX; for (k = 0; k < avail; k++) tmp[k] = l[col + k]; tmp[avail] = 0...
- `vedit_search_rev` (function) `progs/vedit/vedit.c:1691` `static int vedit_search_rev(int row, int col, const char *needle, int magic)`
- `vedit_isearch_step` (function) `progs/vedit/vedit.c:1714` `static void vedit_isearch_step(void)`
- `vedit_replace_at` (function) `progs/vedit/vedit.c:1741` `static int vedit_replace_at(int row, int col, const char *old_s,
                            cons...` -- vedit_set_msg("wrapped"); else vedit_msg[0] = 0; } else { if (vedit_search_rev(vedit_isearch_oy, vedit_isearch_ox...
- `vedit_replace_all` (function) `progs/vedit/vedit.c:1761` `static int vedit_replace_all(const char *old_s, const char *new_s,
                             i...` -- if (!vedit_match_at(row, col, old_s, magic, &mlen) || mlen <= 0) return -1; l = vedit_row_ptr(row); nlen =...
- `vedit_fill_paragraph` (function) `progs/vedit/vedit.c:1814` `static int vedit_fill_paragraph(void)` -- r++; c = 0; if (r >= vedit_count) break; } } { char nb[64]; snprintf(nb, sizeof(nb), "replaced %d", count)...
- `vedit_find` (function) `progs/vedit/vedit.c:1898` `static void vedit_find(const char *needle)`
- `vedit_save` (function) `progs/vedit/vedit.c:1988` `static int vedit_save(void)`
- `vedit_load` (function) `progs/vedit/vedit.c:2051` `static int vedit_load(void)`
- `vedit_open_in_buffer` (function) `progs/vedit/vedit.c:2122` `static int vedit_open_in_buffer(const char *fname, int ro)` -- { struct stat st; if (stat(vedit_fname, &st) == 0) { vedit_sizes[vedit_cur] = (long)st.st_size...
- `vedit_insert_buf` (function) `progs/vedit/vedit.c:2183` `static char *vedit_insert_buf(long size)` -- Insert scratch arena: one reusable block serves every insert-file and shell-capture load, reset per call and grown...
- `vedit_insert_file` (function) `progs/vedit/vedit.c:2196` `static int vedit_insert_file(const char *fname)` -- /** Docstring: borrow size bytes of insert scratch, growing it when short. static char *vedit_insert_buf(long size)...
- `vedit_has_ext` (function) `progs/vedit/vedit.c:2257` `static int vedit_has_ext(const char *fname, const char *ext)` -- vedit_split(); } else { vedit_insert_char((unsigned char)data[k]); } if (vedit_msg[0]) { vedit_set_msg("insert...
- `vedit_base_of` (function) `progs/vedit/vedit.c:2269` `static int vedit_base_of(const char *fname, char *dst, size_t cap)` -- /** Report whether a file name ends with the given extension. static int vedit_has_ext(const char *fname, const char...
- `vedit_join` (function) `progs/vedit/vedit.c:2290` `static int vedit_join(const char *dir, const char *base, const char *ext,
                      c...` -- if (fname[k] == '/') s = k + 1; } for (k = s; k < n; k++) { if (fname[k] == '.') e = k; } if (e <= s) e = n; len = e...
- `vedit_link_fmt` (function) `progs/vedit/vedit.c:2307` `static int vedit_link_fmt(const char *s)` -- size_t b = strlen(base); size_t e = strlen(ext); size_t k = 0; size_t i; if (d + b + e + 1 > cap) return -1; if (d +...
- `vedit_print_log` (function) `progs/vedit/vedit.c:2320` `static void vedit_print_log(const char *path)` -- /** Accept only the two linker formats, rejecting anything else. static int vedit_link_fmt(const char *s) { size_t k...
- `vedit_spawn_visible` (function) `progs/vedit/vedit.c:2337` `static long vedit_spawn_visible(const char *tool, const char *redir, int argc,
                  ...` -- size_t n; if (!f) { printf("vedit: no output captured (%s missing)\n", path); return; } while ((n = fread(buf, 1...
- `vedit_sign_elf` (function) `progs/vedit/vedit.c:2366` `static void vedit_sign_elf(const char *out)` -- if (rc < 0) { snprintf(nb, sizeof(nb), "%s failed (%ld)", label, rc); vedit_set_msg(nb); } else if (rc != 0) {...
- `vedit_cmd_exec` (function) `progs/vedit/vedit.c:2377` `static void vedit_cmd_exec(const char *out, int kind)` -- } /** Sign a freshly linked ELF so the kernel signature gate runs it. static void vedit_sign_elf(const char *out) {...
- `vedit_run_kind` (function) `progs/vedit/vedit.c:2390` `static int vedit_run_kind(const char *fname)` -- /** Run a freshly linked artifact so its output lands on the console. static void vedit_cmd_exec(const char *out...
- `vedit_cmd_run` (function) `progs/vedit/vedit.c:2400` `static void vedit_cmd_run(void)` -- vedit_spawn_visible(VEDIT_TOOL_CVM, 0, 1, args, label); } /** Decide the ^R tool for a file: 1=minigcc, 2=lua...
- `vedit_cmd_link` (function) `progs/vedit/vedit.c:2478` `static void vedit_cmd_link(const char *fmt)` -- vedit_set_msg("usage: save as .c, .s, .lua, .py or .lisp first"); return; } args[0] = tool; args[1] = vedit_fname...
- `vedit_selftest_build` (function) `progs/vedit/vedit.c:2532` `static int vedit_selftest_build(void)` -- Headless build contract check: no display, no syscalls, exit status only.
- `vedit_selftest_leak` (function) `progs/vedit/vedit.c:2725` `static int vedit_selftest_leak(void)` -- Headless leak contract: the insert scratch arena and one buffer lifecycle must net zero live blocks.
- `vedit_pane_save` (function) `progs/vedit/vedit.c:2785` `static void vedit_pane_save(int p)`
- `vedit_first_open` (function) `progs/vedit/vedit.c:2793` `static int vedit_first_open(void)`
- `vedit_pane_load` (function) `progs/vedit/vedit.c:2801` `static void vedit_pane_load(int p)`
- `vedit_count_open` (function) `progs/vedit/vedit.c:2813` `static int vedit_count_open(void)`
- `vedit_split_set` (function) `progs/vedit/vedit.c:2822` `static void vedit_split_set(int on)`
- `vedit_next_pane` (function) `progs/vedit/vedit.c:2841` `static void vedit_next_pane(void)`
- `vedit_cmd_lookup` (function) `progs/vedit/vedit.c:2873` `static int vedit_cmd_lookup(const char *name)`
- `vedit_parse_key` (function) `progs/vedit/vedit.c:2889` `static int vedit_parse_key(const char *s)` -- Parse a key description into a decoded key code: ^A..^Z ^@ ^[ ^\ ^] ^^ ^_, M-<c>, or Up Down Left Right Home End...
- `vedit_cmd_bind` (function) `progs/vedit/vedit.c:2941` `static int vedit_cmd_bind(int key, int cmd)`
- `vedit_cmd_bound` (function) `progs/vedit/vedit.c:2957` `static int vedit_cmd_bound(int key)`
- `vedit_list_buffers` (function) `progs/vedit/vedit.c:2965` `static void vedit_list_buffers(void)`
- `vedit_hist_show` (function) `progs/vedit/vedit.c:2984` `static void vedit_hist_show(void)`
- `vedit_help_text` (function) `progs/vedit/vedit.c:2992` `static void vedit_help_text(void)`
- `vedit_cmd_exec_id` (function) `progs/vedit/vedit.c:3008` `static void vedit_cmd_exec_id(int id, const char *arg, int *quit,
                              i...` -- printf("arrows/Home/End/PgUp/PgDn move, ^U arg, ^A/^E bol/eol\n"); printf("M-f/M-b word, M-c/M-l/M-u case word...
- `strcmp` (function) `progs/vedit/vedit.c:3196` `strcmp(name, "describe-bindings") == 0)`
- `vedit_run_rc` (function) `progs/vedit/vedit.c:3214` `static void vedit_run_rc(const char *path)` -- Run the startup script: `bind <key> <cmd>` plus bare commands with * an optional trailing argument.
- `vedit_sel_clear` (function) `progs/vedit/vedit.c:3292` `static void vedit_sel_clear(void)`
- `vedit_sel_norm` (function) `progs/vedit/vedit.c:3297` `static void vedit_sel_norm(void)`
- `vedit_sel_copy` (function) `progs/vedit/vedit.c:3310` `static int vedit_sel_copy(void)` -- static void vedit_sel_norm(void) { if (vedit_sy0 > vedit_sy1 || (vedit_sy0 == vedit_sy1 && vedit_sx0 > vedit_sx1)) {...
- `vedit_clip_paste` (function) `progs/vedit/vedit.c:3353` `static int vedit_clip_paste(void)` -- } if (vedit_clip_set(vedit_clipbuf, pos) != 0) { vedit_set_msg("clipboard refused"); return -1; } { char nb[64]...
- `vedit_region_to_clip` (function) `progs/vedit/vedit.c:3383` `static int vedit_region_to_clip(void)` -- vedit_split(); else vedit_insert_char((unsigned char)vedit_clipbuf[k]); if (vedit_msg[0]) { vedit_set_msg("paste...
- `vedit_sh_split` (function) `progs/vedit/vedit.c:3428` `static int vedit_sh_split(const char *line, char *buf, const char **argv)` -- } if (pos <= 0) { vedit_set_msg("nothing selected"); return -1; } if (vedit_clip_set(vedit_clipbuf, pos) != 0) {...
- `vedit_shell_command` (function) `progs/vedit/vedit.c:3448` `static void vedit_shell_command(const char *line)` -- if (!*line) break; if (argc >= VEDIT_SH_ARGS) return -1; argv[argc++] = buf + k; while (*line && *line != ' ' &&...
- `vedit_write_region` (function) `progs/vedit/vedit.c:3477` `static int vedit_write_region(const char *path, int *y0o, int *x0o, int *y1o,
                   ...` -- idx = vedit_open_in_buffer("*shell*", 0); if (idx < 0) return; vedit_count = 0; vedit_cx = 0; vedit_cy = 0...
- `vedit_filter_buffer` (function) `progs/vedit/vedit.c:3521` `static void vedit_filter_buffer(const char *prog)` -- if (y < y1) putc('\n', f); } if (fclose(f) != 0) { vedit_set_msg("cannot write temp file"); return -1; } if (y0o)...
- `vedit_grep` (function) `progs/vedit/vedit.c:3581` `static void vedit_grep(const char *pat)` -- vedit_cx = x1; vedit_mark_y = y0; vedit_mark_x = x0; vedit_mark_on = 1; if (vedit_kill_region() != 0) return; if...
- `vedit_next_error` (function) `progs/vedit/vedit.c:3644` `static void vedit_next_error(void)` -- } vedit_switch_buffer(idx); vedit_grep_src = src; vedit_cx = 0; vedit_cy = 0; vedit_top = 0; { char nb[64]...
- `vedit_read_key_poll` (function) `progs/vedit/vedit.c:3692` `static int vedit_read_key_poll(void)`
- `vedit_ansi_for` (function) `progs/vedit/vedit.c:3746` `static void vedit_ansi_for(int col)` -- vedit_esc_state = 3; vedit_esc_t0 = now; return -1; } return VEDIT_KEY_ESC; } vedit_esc_state = 0; if (c != '~')...
- `vedit_console_dump` (function) `progs/vedit/vedit.c:3754` `static void vedit_console_dump(void)`
- `vedit_prompt_open` (function) `progs/vedit/vedit.c:3784` `static void vedit_prompt_open(const char *label, int mode)` -- vedit_ansi_for(vedit_cell[c]); cur = vedit_cell[c]; } putchar(l[c]); } if (cur != VEDIT_COL_DEFAULT)...
- `vedit_prompt_find` (function) `progs/vedit/vedit.c:3795` `static void vedit_prompt_find(void)`
- `vedit_prompt_isearch` (function) `progs/vedit/vedit.c:3799` `static void vedit_prompt_isearch(int dir)`
- `vedit_qrep_next` (function) `progs/vedit/vedit.c:3809` `static void vedit_qrep_next(int r, int c)` -- static void vedit_prompt_find(void) { vedit_prompt_open("find: ", VEDIT_PROMPT_FIND); } static void...
- `vedit_qrep_answer` (function) `progs/vedit/vedit.c:3821` `static void vedit_qrep_answer(int key)`
- `vedit_prompt_saveas` (function) `progs/vedit/vedit.c:3860` `static void vedit_prompt_saveas(void)`
- `vedit_draw_row` (function) `progs/vedit/vedit.c:3870` `static void vedit_draw_row(struct nk_command_buffer *canvas,
                           struct nk...`
- `vedit_draw_ui` (function) `progs/vedit/vedit.c:3968` `static void vedit_draw_ui(struct nk_context *ctx, struct nk_user_font *font,
                    ...` -- if (a < 0) a = 0; if (b > len) b = len; for (c = a; c < b; c++) { int vc = c - vedit_hoff; if (vc < 0 || vc >=...
- `vedit_prompt_key` (function) `progs/vedit/vedit.c:4248` `static void vedit_prompt_key(int key)` -- vedit_cw), (float)(vedit_status_y + 2), (float)vedit_cw, (float)vedit_ch), 0, vedit_c_cursor()); }...
- `vedit_key` (function) `progs/vedit/vedit.c:4422` `static void vedit_key(int key, int *quit, int *save_and_quit)` -- vedit_isearch_step(); } return; } if (key >= 32 && key < 127 && vedit_prompt_pos < VEDIT_LINE_MAX - 1) {...
- `vedit_sync_title` (function) `progs/vedit/vedit.c:4662` `static void vedit_sync_title(void)`
- `vedit_gui_run` (function) `progs/vedit/vedit.c:4672` `static void vedit_gui_run(void)`
- `vedit_selftest` (function) `progs/vedit/vedit.c:4763` `static int vedit_selftest(void)`
- `main` (function) `progs/vedit/vedit.c:4839` `int main(int argc, char **argv)`

## progs/wl/wl_client.h
Depends on: `progs/wl/wl_mbox.h`
Imported by: `progs/nuklear/nuklear_minios.c`, `progs/wl/wlcomp.c`
- `wl_client_emit_file` (function) `progs/wl/wl_client.h:21` `static inline int wl_client_emit_file(const char *box, unsigned int seq,
        const unsigned c...` -- N tiled windows with real multitasking under the existing preemptive scheduler.
- `wl_client_raw_file` (function) `progs/wl/wl_client.h:48` `static inline int wl_client_raw_file(const char *box,
        const unsigned char *px, int w, int h)` -- Write the pixel blob the next attach sizes.
- `wl_client_attach` (function) `progs/wl/wl_client.h:75` `static inline int wl_client_attach(const char *box, unsigned int seq0,
        const unsigned cha...` -- Attach one surface: pixels first, then display, bind, create, pool, attach and commit, each sequenced from seq0.

## progs/wl/wl_mbox.h
Depends on: `progs/wl/wl_mini.h`
Imported by: `progs/nuklear/nuklear_minios.c`, `progs/wl/wl_client.h`, `progs/wl/wlcomp.c`, `tests/test_wl.c`
- `wl_mbox_init` (function) `progs/wl/wl_mbox.h:36` `static inline void wl_mbox_init(wl_mbox_box_t *boxes)`
- `wl_mbox_box_ok` (function) `progs/wl/wl_mbox.h:51` `static inline int wl_mbox_box_ok(const char *box)` -- Box names are lowercase alphanumerics so they can never escape the * directory through dot or slash tricks.
- `wl_mbox_hex` (function) `progs/wl/wl_mbox.h:74` `static inline int wl_mbox_hex(unsigned int v, char *dst)` -- if (ch >= '0' && ch <= '9') ok = 1; if (!ok) return WL_ERR_STR; n++; if (n >= WL_MBOX_BOX_MAX) return WL_ERR_STR; }...
- `wl_mbox_unhex` (function) `progs/wl/wl_mbox.h:87` `static inline int wl_mbox_unhex(char ch, unsigned int *v)`
- `wl_mbox_name` (function) `progs/wl/wl_mbox.h:103` `static inline int wl_mbox_name(char *dst, int cap, const char *box,
        unsigned int seq)` -- Build WL_MBOX_DIR/box-seq.msg.
- `wl_mbox_parse` (function) `progs/wl/wl_mbox.h:147` `static inline int wl_mbox_parse(const char *path, char *box, int boxcap,
        unsigned int *seq)` -- Parse a mailbox path back into box plus sequence.
- `wl_mbox_raw_name` (function) `progs/wl/wl_mbox.h:194` `static inline int wl_mbox_raw_name(char *dst, int cap, const char *box)` -- path += WL_MBOX_SEQ_HEX; i = 0; while (suf[i] != '\0') { if (path[i] != suf[i]) return WL_ERR_STR; i++; } if...
- `wl_mbox_ev_name` (function) `progs/wl/wl_mbox.h:225` `static inline int wl_mbox_ev_name(char *dst, int cap, const char *box)` -- return WL_ERR_BOUND; dst[di++] = box[i++]; } i = 0; while (suf[i] != '\0') { if (di >= cap - 1) return WL_ERR_BOUND...
- `wl_client_box` (function) `progs/wl/wl_mbox.h:257` `static inline int wl_client_box(const char *prog, long pid, char *dst,
        int cap)` -- Client box name: lowercase alnum program plus decimal pid, so two * instances of one app never share a mailbox.
- `wl_mbox_frame_encode` (function) `progs/wl/wl_mbox.h:310` `static inline int wl_mbox_frame_encode(unsigned char *dst, int cap,
        unsigned int seq, con...` -- Frame one wire message: magic plus sequence plus the raw message.
- `wl_mbox_frame_decode` (function) `progs/wl/wl_mbox.h:332` `static inline int wl_mbox_frame_decode(const unsigned char *src, int len,
        unsigned int *s...`
- `wl_mbox_assign` (function) `progs/wl/wl_mbox.h:358` `static inline int wl_mbox_assign(wl_mbox_box_t *boxes, const char *box)` -- Claim the slot a box owns, stable across polls, fail-closed when * the server is full or the name is wild.
- `wl_mbox_fresh` (function) `progs/wl/wl_mbox.h:394` `static inline int wl_mbox_fresh(const wl_mbox_box_t *boxes, int slot,
        unsigned int seq)` -- Freshness of an arriving sequence: a repeat of the last accepted one is a duplicate the server already consumed...
- `wl_mbox_route` (function) `progs/wl/wl_mbox.h:409` `static inline int wl_mbox_route(wl_comp_t *c, wl_mbox_box_t *boxes,
        const char *box, unsi...` -- Route one mailbox message to the compositor state.


Next: [API_p21.md](API_p21.md)
