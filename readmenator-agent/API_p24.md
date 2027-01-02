# API (page 24 of 27)
Previous: [API_p23.md](API_p23.md)

## progs/src/mvrn.c
- `mvrn_sc3` (function) `progs/src/mvrn.c:9` `static long mvrn_sc3(long n, long a1, long a2, long a3)` -- mvrn -- rename(82) syscall probe.
- `mvrn_write` (function) `progs/src/mvrn.c:16` `static void mvrn_write(const char *s, unsigned long len)`
- `mvrn_exit` (function) `progs/src/mvrn.c:20` `static void mvrn_exit(long code)`
- `mvrn_fail` (function) `progs/src/mvrn.c:24` `static void mvrn_fail(int step)`
- `lmain` (function) `progs/src/mvrn.c:32` `int lmain(void)`

## progs/src/nx.c
- `write_str` (function) `progs/src/nx.c:11` `static long write_str(const char *s, long n)`
- `exit_now` (function) `progs/src/nx.c:19` `static void exit_now(long code)`

## progs/src/opl3.c
Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`, `progs/minios_abi.h`
Imported by: `progs/piano/piano.c`
- `sys_time` (function) `progs/src/opl3.c:36` `static long sys_time(void)`
- `sys_open` (function) `progs/src/opl3.c:39` `static long sys_open(long on)`
- `sys_submit` (function) `progs/src/opl3.c:42` `static long sys_submit(const void *buf, long len)`
- `busy_ms` (function) `progs/src/opl3.c:46` `static void busy_ms(long ms)`
- `opl3_set_instrument` (function) `progs/src/opl3.c:52` `static void opl3_set_instrument(opl3_chip *chip)` -- } static long sys_open(long on) { long r; __asm__ volatile("syscall":"=a"(r):"a"(SYS_SB16_OPEN),"D"(on):"rcx","r11","...
- `opl3_note` (function) `progs/src/opl3.c:69` `static void opl3_note(opl3_chip *chip, unsigned block, unsigned fnum, int on)`
- `render` (function) `progs/src/opl3.c:77` `static void render(opl3_chip *chip, long ms, long *fail)` -- Render `ms` of the current note and stream it to the SB16.
- `main` (function) `progs/src/opl3.c:107` `int main(void)`

## progs/src/pcmap.c
- `sc_open` (function) `progs/src/pcmap.c:12` `static long sc_open(const char *p)` -- pcmap probe: file-backed MAP_PRIVATE mmap shares text.
- `sc_mmap` (function) `progs/src/pcmap.c:21` `static long sc_mmap(long len, long prot, long flags, long fd, long off)`
- `sc_write` (function) `progs/src/pcmap.c:34` `static long sc_write(long fd, const char *s, long n)`
- `sc_exit` (function) `progs/src/pcmap.c:42` `static void sc_exit(long code)`
- `sc_fnv` (function) `progs/src/pcmap.c:46` `static unsigned long sc_fnv(const char *p, long n)`
- `sc_hex8` (function) `progs/src/pcmap.c:56` `static void sc_hex8(unsigned long v, char *out)`
- `sc_munmap` (function) `progs/src/pcmap.c:65` `static long sc_munmap(long addr, long len)`

## progs/src/pgrptest.c
- `kill` (function) `progs/src/pgrptest.c:9` `* its own group with kill(-pgrp, 0), a dead group with -ESRCH and rejects
 * a negative pgid with...`
- `px_strlen` (function) `progs/src/pgrptest.c:39` `static unsigned long px_strlen(const char *s)`
- `px_write` (function) `progs/src/pgrptest.c:45` `static void px_write(const char *s)`
- `px_exit` (function) `progs/src/pgrptest.c:49` `static void px_exit(long code)`

## progs/src/pip.c
Depends on: `arch/common/libc/errno.h`, `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `progs/minios_abi.h`
- `main` (function) `progs/src/pip.c:45` `int main(int argc, char **argv)` -- uint32_t namesz; uint32_t descsz; uint32_t type; char     name[sizeof MINIOS_NOTE_NAME]; uint32_t desc; }...

## progs/src/pollready.c
- `p_write` (function) `progs/src/pollready.c:26` `static long p_write(long fd, const char *s, long n)`
- `p_strlen` (function) `progs/src/pollready.c:30` `static unsigned long p_strlen(const char *s)`
- `p_puts` (function) `progs/src/pollready.c:36` `static void p_puts(long fd, const char *s)`
- `p_atoi` (function) `progs/src/pollready.c:40` `static int p_atoi(const char *s)`
- `p_parse_ip` (function) `progs/src/pollready.c:46` `static int p_parse_ip(const char *s, unsigned char out[4])`
- `lmain` (function) `progs/src/pollready.c:63` `int lmain(long argc, char **argv)` -- int v = 0; int digits = 0; while (*s >= '0' && *s <= '9') { v = v * 10 + (*s - '0'); s++; digits++; } if (!digits ||...

## progs/src/ride.c
Depends on: `progs/src/bx3d.h`
- `main` (function) `progs/src/ride.c:22` `int main(int argc, char **argv)`

## progs/src/sbtone.c
Depends on: `arch/common/libc/stdio.h`, `progs/minios_abi.h`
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

## progs/src/sort.c
- `printf` (function) `progs/src/sort.c:8` `int printf();`
- `strcmp` (function) `progs/src/sort.c:9` `int strcmp();`
- `fopen` (function) `progs/src/sort.c:10` `void *fopen();`
- `fclose` (function) `progs/src/sort.c:11` `int fclose();`
- `fread` (function) `progs/src/sort.c:12` `int fread();`
- `read` (function) `progs/src/sort.c:13` `int read();`
- `putchar` (function) `progs/src/sort.c:14` `int putchar();`
- `malloc` (function) `progs/src/sort.c:15` `void *malloc();`
- `free` (function) `progs/src/sort.c:16` `void free();`
- `sort_num` (function) `progs/src/sort.c:23` `int sort_num(char *s)`
- `sort_cmp` (function) `progs/src/sort.c:36` `int sort_cmp(char *a, char *b, int numeric)`
- `sort_load` (function) `progs/src/sort.c:45` `int sort_load(char *name, int use_stdin, char *buf, int used)`
- `main` (function) `progs/src/sort.c:64` `int main(int argc, char **argv)`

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

## progs/src/tail.c
- `lines` (function) `progs/src/tail.c:2` `* Prints the last N lines (default 10) of each file. The file is read whole * into a heap buffer bounded by...`
- `free` (function) `progs/src/tail.c:9` `void free();`
- `printf` (function) `progs/src/tail.c:10` `int printf();`
- `strcmp` (function) `progs/src/tail.c:11` `int strcmp();`
- `putchar` (function) `progs/src/tail.c:12` `int putchar();`
- `fopen` (function) `progs/src/tail.c:13` `void *fopen();`
- `fclose` (function) `progs/src/tail.c:14` `int fclose();`
- `fread` (function) `progs/src/tail.c:15` `int fread();`
- `read` (function) `progs/src/tail.c:16` `int read();`
- `fseek` (function) `progs/src/tail.c:17` `int fseek();`
- `ftell` (function) `progs/src/tail.c:18` `int ftell();`
- `rewind` (function) `progs/src/tail.c:19` `void rewind();`
- `tail_parse` (function) `progs/src/tail.c:27` `int tail_parse(char *s)`
- `tail_file` (function) `progs/src/tail.c:40` `int tail_file(char *name, int limit, int use_stdin)`
- `main` (function) `progs/src/tail.c:111` `int main(int argc, char **argv)`

## progs/src/tee.c
- `printf` (function) `progs/src/tee.c:7` `int printf();`
- `fopen` (function) `progs/src/tee.c:8` `void *fopen();`
- `fclose` (function) `progs/src/tee.c:9` `int fclose();`
- `fwrite` (function) `progs/src/tee.c:10` `int fwrite();`
- `read` (function) `progs/src/tee.c:11` `int read();`
- `putchar` (function) `progs/src/tee.c:12` `int putchar();`
- `main` (function) `progs/src/tee.c:18` `int main(int argc, char **argv)`

## progs/src/thdemo.c
Depends on: `arch/common/libc/stdio.h`, `progs/minios_abi.h`, `progs/src/mthreads.h`
- `threads` (function) `progs/src/thdemo.c:3` `* * Ten threads (1 main + 5 producers + 4 consumers) share one address * space through thread_spawn (MiniOS syscall...`
- `producer` (function) `progs/src/thdemo.c:36` `static void *producer(void *p)`
- `consumer` (function) `progs/src/thdemo.c:57` `static void *consumer(void *p)`
- `main` (function) `progs/src/thdemo.c:82` `int main(void)`

## progs/src/trench.c
Depends on: `progs/src/bx3d.h`
- `tr_rand` (function) `progs/src/trench.c:87` `int tr_rand(void)`
- `tr_sfx` (function) `progs/src/trench.c:92` `void tr_sfx(int freq, int ms)`
- `tr_sfx_poll` (function) `progs/src/trench.c:102` `void tr_sfx_poll(void)`
- `tr_level` (function) `progs/src/trench.c:109` `void tr_level(void)`
- `tr_new_game` (function) `progs/src/trench.c:142` `void tr_new_game(void)`
- `tr_pair_index` (function) `progs/src/trench.c:170` `int tr_pair_index(int cur, int nxt)`
- `tr_current_view` (function) `progs/src/trench.c:184` `int tr_current_view(void)`
- `tr_spawn_pod` (function) `progs/src/trench.c:209` `void tr_spawn_pod(void)`
- `tr_spawn_orb` (function) `progs/src/trench.c:236` `void tr_spawn_orb(int pod)`
- `tr_damage` (function) `progs/src/trench.c:249` `void tr_damage(int amount)`
- `tr_pod_hit_check` (function) `progs/src/trench.c:261` `void tr_pod_hit_check(void)`
- `tr_advance_phase` (function) `progs/src/trench.c:299` `void tr_advance_phase(void)`
- `tr_fire_bolt` (function) `progs/src/trench.c:391` `void tr_fire_bolt(void)`
- `tr_draw_pods` (function) `progs/src/trench.c:408` `void tr_draw_pods(void)`
- `tr_draw_orbs` (function) `progs/src/trench.c:472` `void tr_draw_orbs(void)`
- `tr_draw_bolts` (function) `progs/src/trench.c:494` `void tr_draw_bolts(void)`
- `tr_draw_vent` (function) `progs/src/trench.c:514` `void tr_draw_vent(void)`
- `tr_hud` (function) `progs/src/trench.c:530` `void tr_hud(void)`
- `tr_held_fire` (function) `progs/src/trench.c:588` `int tr_held_fire(void)`
- `tr_controls` (function) `progs/src/trench.c:596` `void tr_controls(void)`
- `tr_selftest` (function) `progs/src/trench.c:627` `int tr_selftest(void)`
- `main` (function) `progs/src/trench.c:663` `int main(int argc, char **argv)`

## progs/src/uniq.c
- `printf` (function) `progs/src/uniq.c:6` `int printf();`
- `strcmp` (function) `progs/src/uniq.c:7` `int strcmp();`
- `fopen` (function) `progs/src/uniq.c:8` `void *fopen();`
- `fclose` (function) `progs/src/uniq.c:9` `int fclose();`
- `fread` (function) `progs/src/uniq.c:10` `int fread();`
- `read` (function) `progs/src/uniq.c:11` `int read();`
- `putchar` (function) `progs/src/uniq.c:12` `int putchar();`
- `uniq_emit` (function) `progs/src/uniq.c:19` `void uniq_emit(char *line, int run, int count_flag, int dup_flag)`
- `main` (function) `progs/src/uniq.c:25` `int main(int argc, char **argv)`

## progs/src/w1.c
- `write` (function) `progs/src/w1.c:1` `int write(int fd, char *buf, int n);`
- `main` (function) `progs/src/w1.c:3` `int main(void)`

## progs/src/wc.c
- `printf` (function) `progs/src/wc.c:6` `int printf();`
- `strcmp` (function) `progs/src/wc.c:7` `int strcmp();`
- `fopen` (function) `progs/src/wc.c:8` `void *fopen();`
- `fclose` (function) `progs/src/wc.c:9` `int fclose();`
- `fread` (function) `progs/src/wc.c:10` `int fread();`
- `read` (function) `progs/src/wc.c:11` `int read();`
- `wc_is_space` (function) `progs/src/wc.c:19` `int wc_is_space(int c)`
- `wc_flag` (function) `progs/src/wc.c:23` `int wc_flag(char *arg)`
- `wc_print` (function) `progs/src/wc.c:30` `void wc_print(int flags, int lines, int words, int bytes, char *name)`
- `main` (function) `progs/src/wc.c:37` `int main(int argc, char **argv)`

## progs/tls_u/tls_u_main.c
Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `arch/common/libc/sys/types.h`, `headers/tls.h`, `headers/tls_port.h`, `progs/bsdsec.h`
- `syscall` (function) `progs/tls_u/tls_u_main.c:10` `* the MiniOS DNS syscall (200, sig 0: error-check only, sends nothing).
 * The kernel keeps servi...`
- `parse_port` (function) `progs/tls_u/tls_u_main.c:48` `static int parse_port(const char *s)` -- Strict port parser (clang-tidy cert-err34-c: atoi reports no errors, so "abc" and overflow both become 0 and fail...
- `main` (function) `progs/tls_u/tls_u_main.c:62` `int main(int argc, char **argv)`

## progs/tls_u/tls_u_port.c
Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `arch/common/libc/sys/types.h`, `arch/common/libc/time.h`, `progs/minios_call.h`
- `sockets` (function) `progs/tls_u/tls_u_port.c:5` `* sockets: on the host they are host sockets (used by the
 * openssl-s_server interop test), insi...`
- `tls_u_recv` (function) `progs/tls_u/tls_u_port.c:41` `int tls_u_recv(int fd, char *buf, int len)`
- `tls_u_recv_timeout` (function) `progs/tls_u/tls_u_port.c:46` `int tls_u_recv_timeout(int fd, char *buf, int len, unsigned long ms)`
- `tls_u_close` (function) `progs/tls_u/tls_u_port.c:57` `void tls_u_close(int fd)`
- `tls_free_fd` (function) `progs/tls_u/tls_u_port.c:68` `void tls_free_fd(int fd);` -- Session-aware close for multi-fetch processes (freedom follows redirects and linked stylesheets, reusing the lowest...
- `tls_close` (function) `progs/tls_u/tls_u_port.c:69` `void tls_close(int fd)` -- Session-aware close for multi-fetch processes (freedom follows redirects and linked stylesheets, reusing the lowest...
- `tls_now_days` (function) `progs/tls_u/tls_u_port.c:74` `long tls_now_days(void)`
- `tls_random` (function) `progs/tls_u/tls_u_port.c:80` `void tls_random(unsigned char *out, unsigned len)`
- `parse_quad` (function) `progs/tls_u/tls_u_port.c:117` `static int parse_quad(const char *s, unsigned *ip_out)` -- Strict dotted-quad parser (clang-tidy cert-err34-c: sscanf %u has undefined overflow and accepts whitespace/sign, so...
- `tls_u_resolve` (function) `progs/tls_u/tls_u_port.c:142` `int tls_u_resolve(const char *host, unsigned *ip_out)`
- `answer` (function) `progs/tls_u/tls_u_port.c:158` `* answer (some resolvers go IPv6-only on the first query). */ memset(&hints, 0, sizeof(hints));`
- `net_dns_resolve` (function) `progs/tls_u/tls_u_port.c:178` `int net_dns_resolve(const char *host)` -- freedom's resolver name: kernel DNS value semantics (u32 host order, * -1 on failure).

## progs/topogpt3/topogpt3.c
Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`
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

## progs/utf8.h
Imported by: `kernel/ui_font.c`, `kernel/vga_fb.c`, `progs/nuklear/nuklear_minios.c`, `progs/src/freedom_wl.c`, `tests/test_utf8.c`
- `utf8_next` (function) `progs/utf8.h:43` `static inline int utf8_next(const unsigned char *s, int len, unsigned long *cp)` -- Docstring: Decode the next code point of s (len bytes available).
- `utf8_len` (function) `progs/utf8.h:105` `static inline int utf8_len(unsigned long cp)` -- Docstring: Bytes the code point occupies in canonical UTF-8: 1 for ASCII and Latin-1 fallbacks that a decoder would...


Next: [API_p25.md](API_p25.md)
