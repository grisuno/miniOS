# Subsystem: src (page 3 of 4)
Previous: [KB_src_p2.md](KB_src_p2.md)

## progs/src/mthreads.h
- Doc: Minimal pthread-like threads for MiniOS ELFs (roadmap
- Layer: utility
- Language: h
- Symbols:
  - `mmutex_t` (struct, line 38)
  - `mthread_slot_t` (struct, line 42)
  - `mthread_t` (type_alias, line 35) `typedef int mthread_t;`
  - `m_syscall6` (function, line 50) `static inline long m_syscall6(long n, long a, long b, long c)`
  - `myield` (function, line 59) `static inline void myield(void)`
  - `mfutex_wait` (function, line 63) `static inline long mfutex_wait(volatile int *addr, int val)`
  - `mfutex_wake` (function, line 67) `static inline long mfutex_wake(volatile int *addr, int n)`
  - `mmutex_init` (function, line 71) `static inline void mmutex_init(mmutex_t *m)`
  - `mmutex_lock` (function, line 75) `static inline void mmutex_lock(mmutex_t *m)`
  - `mmutex_unlock` (function, line 90) `static inline void mmutex_unlock(mmutex_t *m)`
  - `mthread_entry` (function, line 98) `static void mthread_entry(void *p)`
  - `mthread_create` (function, line 117) `static int mthread_create(mthread_t *t, void *(*fn)(void *), void *arg)`
  - `mthread_join` (function, line 144) `static int mthread_join(mthread_t t, void **retval)`
  - `MTHREADS_H` (macro, line 24) `#define MTHREADS_H`
  - `MTHREAD_STACK_SZ` (macro, line 28) `#define MTHREAD_STACK_SZ`
  - `MTHREAD_MAX` (macro, line 29) `#define MTHREAD_MAX`
  - `MMUTEX_FREE` (macro, line 31) `#define MMUTEX_FREE`
  - `MMUTEX_HELD` (macro, line 32) `#define MMUTEX_HELD`
  - `MMUTEX_CONTENDED` (macro, line 33) `#define MMUTEX_CONTENDED`
  - `MMUTEX_SPINS` (macro, line 34) `#define MMUTEX_SPINS`
- Depends on: `progs/minios_abi.h`
- Imported by: `progs/src/fptest.c`, `progs/src/scfuzz.c`, `progs/src/thdemo.c`

## progs/src/mtop.c
- Doc: ASCII real-time system monitor for MiniOS.
- Layer: utility
- Language: c
- Symbols:
  - `sc3` (function, line 63) `static long sc3(long n, long a1, long a2, long a3)`
  - `mtop_time` (function, line 72) `static long mtop_time(void)`
  - `mtop_rtc` (function, line 76) `static long mtop_rtc(int *h, int *m, int *s)`
  - `mtop_key` (function, line 80) `static long mtop_key(void)`
  - `mtop_minfo` (function, line 84) `static long mtop_minfo(long sel, long *o1, long *o2)`
  - `emit` (function, line 90) `static void emit(char *s)`
  - `mtop_quit_key` (function, line 94) `static int mtop_quit_key(long k)`
  - `mtop_clear_ansi` (function, line 103) `static void mtop_clear_ansi(void)`
  - `mtop_clear` (function, line 113) `static void mtop_clear(void)`
  - `mtop_atoi` (function, line 117) `static int mtop_atoi(char *s)`
  - `mtop_putu` (function, line 136) `static void mtop_putu(long v)`
  - `mtop_put2` (function, line 158) `static void mtop_put2(int v)`
  - `mtop_put_kb` (function, line 163) `static void mtop_put_kb(long kb)`
  - `mtop_bar` (function, line 179) `static void mtop_bar(long v, long max, int w)`
  - `mtop_hist_max` (function, line 194) `static long mtop_hist_max(long *h, int n)`
  - `mtop_hist_push` (function, line 204) `static void mtop_hist_push(long *h, long v)`
  - `mtop_spark` (function, line 214) `static void mtop_spark(long *h, int n)`
  - `mtop_mem` (function, line 242) `static long mtop_mem(long *used, long *freeb, long *total)`
  - `mtop_cpu` (function, line 253) `static long mtop_cpu(long *count, long *busy)`
  - `mtop_disk_open` (function, line 289) `static void mtop_disk_open(void)`
  - `mtop_disk_read` (function, line 313) `static long mtop_disk_read(long *bytes)`
  - `mtop_net_probe` (function, line 337) `static long mtop_net_probe(long *dns_ms, long *sock_ok)`
  - `mtop_frame` (function, line 355) `static void mtop_frame(int n)`
  - `main` (function, line 531) `int main(int argc, char **argv)`
  - `syscall` (function, line 12) `* * All system figures come from the MINFO syscall (251): heap used / * free, ramdisk used / cap, MiniFS free /...`
  - `putchar` (function, line 35) `int putchar();`
  - `strlen` (function, line 36) `int strlen();`
  - `strcmp` (function, line 37) `int strcmp();`
  - `fopen` (function, line 38) `void *fopen();`
  - `fclose` (function, line 39) `int fclose();`
  - `fread` (function, line 40) `int fread();`
  - `rewind` (function, line 41) `void rewind();`
  - `socket` (function, line 42) `int socket();`
  - `close` (function, line 43) `int close();`
  - `net_dns_resolve` (function, line 44) `int net_dns_resolve();`
  - `MTOP_HIST` (macro, line 46) `#define MTOP_HIST`
  - `MTOP_DISK_BUF` (macro, line 47) `#define MTOP_DISK_BUF`
  - `MTOP_DISK_MAX` (macro, line 48) `#define MTOP_DISK_MAX`
  - `MTOP_MINFO` (macro, line 49) `#define MTOP_MINFO`

## progs/src/mvrn.c
- Doc: mvrn -- rename(82) syscall probe.
- Layer: utility
- Language: c
- Symbols:
  - `mvrn_sc3` (function, line 9) `static long mvrn_sc3(long n, long a1, long a2, long a3)`
  - `mvrn_write` (function, line 16) `static void mvrn_write(const char *s, unsigned long len)`
  - `mvrn_exit` (function, line 20) `static void mvrn_exit(long code)`
  - `mvrn_fail` (function, line 24) `static void mvrn_fail(int step)`
  - `lmain` (function, line 32) `int lmain(void)`

## progs/src/nx.c
- Doc: NX probe.
- Layer: utility
- Language: c
- Symbols:
  - `write_str` (function, line 11) `static long write_str(const char *s, long n)`
  - `exit_now` (function, line 19) `static void exit_now(long code)`
  - `_start` (function, line 23) `void _start(void)`

## progs/src/opl3.c
- Doc: opl3_set_instrument: } static long sys_open(long on) { long r; __asm__...
- Layer: utility
- Language: c
- Symbols:
  - `note_t` (struct, line 102)
  - `sys_time` (function, line 36) `static long sys_time(void)`
  - `sys_open` (function, line 39) `static long sys_open(long on)`
  - `sys_submit` (function, line 42) `static long sys_submit(const void *buf, long len)`
  - `busy_ms` (function, line 46) `static void busy_ms(long ms)`
  - `opl3_set_instrument` (function, line 52) `static void opl3_set_instrument(opl3_chip *chip)`
  - `opl3_note` (function, line 69) `static void opl3_note(opl3_chip *chip, unsigned block, unsigned fnum, int on)`
  - `render` (function, line 77) `static void render(opl3_chip *chip, long ms, long *fail)`
  - `main` (function, line 107) `int main(void)`
  - `SYS_TIME` (macro, line 21) `#define SYS_TIME`
  - `SYS_SB16_OPEN` (macro, line 22) `#define SYS_SB16_OPEN`
  - `SYS_SB16_SUBMIT` (macro, line 23) `#define SYS_SB16_SUBMIT`
  - `SYS_WRITE` (macro, line 24) `#define SYS_WRITE`
  - `SAMPLE_RATE` (macro, line 28) `#define SAMPLE_RATE`
  - `STEREO_FRAMES` (macro, line 29) `#define STEREO_FRAMES`
  - `MONO_BYTES` (macro, line 30) `#define MONO_BYTES`
  - `BUF_MS` (macro, line 32) `#define BUF_MS`
  - `F_NUM_FACTOR` (macro, line 34) `#define F_NUM_FACTOR`
- Depends on: `arch/arm64/libc/stdio.h`, `arch/arm64/libc/string.h`, `progs/minios_abi.h`
- Imported by: `progs/piano/piano.c`

## progs/src/pcmap.c
- Doc: pcmap probe: file-backed MAP_PRIVATE mmap shares text.
- Layer: utility
- Language: c
- Symbols:
  - `sc_open` (function, line 12) `static long sc_open(const char *p)`
  - `sc_mmap` (function, line 21) `static long sc_mmap(long len, long prot, long flags, long fd, long off)`
  - `sc_write` (function, line 34) `static long sc_write(long fd, const char *s, long n)`
  - `sc_exit` (function, line 42) `static void sc_exit(long code)`
  - `sc_fnv` (function, line 46) `static unsigned long sc_fnv(const char *p, long n)`
  - `sc_hex8` (function, line 56) `static void sc_hex8(unsigned long v, char *out)`
  - `sc_munmap` (function, line 65) `static long sc_munmap(long addr, long len)`
  - `_start` (function, line 75) `void _start(void)`

## progs/src/pgrptest.c
- Layer: utility
- Language: c
- Symbols:
  - `kill` (function, line 9) `* its own group with kill(-pgrp, 0), a dead group with -ESRCH and rejects
 * a negative pgid with...`
  - `px_strlen` (function, line 39) `static unsigned long px_strlen(const char *s)`
  - `px_write` (function, line 45) `static void px_write(const char *s)`
  - `px_exit` (function, line 49) `static void px_exit(long code)`
  - `_start` (function, line 54) `void _start(void)`
  - `SYS_write` (macro, line 27) `#define SYS_write`
  - `SYS_getpid` (macro, line 28) `#define SYS_getpid`
  - `SYS_fork` (macro, line 29) `#define SYS_fork`
  - `SYS_exit` (macro, line 30) `#define SYS_exit`
  - `SYS_wait4` (macro, line 31) `#define SYS_wait4`
  - `SYS_kill` (macro, line 32) `#define SYS_kill`
  - `SYS_setpgid` (macro, line 33) `#define SYS_setpgid`
  - `SYS_getpgrp` (macro, line 34) `#define SYS_getpgrp`
  - `SYS_setsid` (macro, line 35) `#define SYS_setsid`
  - `SYS_getpgid` (macro, line 36) `#define SYS_getpgid`
  - `SYS_getsid` (macro, line 37) `#define SYS_getsid`

## progs/src/pip.c
- Doc: pip -- launcher for `python3 -m pip`, and pip3 as a copy of this image.
- Layer: utility
- Language: c
- Symbols:
  - `pip_note` (struct, line 30)
  - `main` (function, line 45) `int main(int argc, char **argv)`
  - `PIP_PYTHON_PATH` (macro, line 19) `#define PIP_PYTHON_PATH`
  - `PIP_MODULE_FLAG` (macro, line 21) `#define PIP_MODULE_FLAG`
  - `PIP_MODULE_NAME` (macro, line 22) `#define PIP_MODULE_NAME`
  - `PIP_PREFIX_WORDS` (macro, line 24) `#define PIP_PREFIX_WORDS`
  - `PIP_EXEC_FAILED` (macro, line 26) `#define PIP_EXEC_FAILED`
- Depends on: `arch/arm64/libc/errno.h`, `arch/arm64/libc/stdio.h`, `arch/arm64/libc/stdlib.h`, `arch/arm64/libc/string.h`, `progs/minios_abi.h`

## progs/src/pollready.c
- Doc: lmain: int v = 0; int digits = 0; while (*s >= '0' && *s <= '9') { v = v * 10 + (*s - '0'); s++...
- Layer: utility
- Language: c
- Symbols:
  - `p_write` (function, line 26) `static long p_write(long fd, const char *s, long n)`
  - `p_strlen` (function, line 30) `static unsigned long p_strlen(const char *s)`
  - `p_puts` (function, line 36) `static void p_puts(long fd, const char *s)`
  - `p_atoi` (function, line 40) `static int p_atoi(const char *s)`
  - `p_parse_ip` (function, line 46) `static int p_parse_ip(const char *s, unsigned char out[4])`
  - `lmain` (function, line 63) `int lmain(long argc, char **argv)`

## progs/src/sbtone.c
- Doc: — headless SB16 diagnostic (ring-3, no GUI).
- Layer: utility
- Language: c
- Symbols:
  - `buffers` (function, line 14) `*
 * Exit code is the number of submitted buffers (0 on failure to open).
 */

#include <stdio.h>...`
  - `main` (function, line 36) `int main(void)`
  - `SYS_SB16_OPEN` (macro, line 21) `#define SYS_SB16_OPEN`
  - `SYS_SB16_SUBMIT` (macro, line 22) `#define SYS_SB16_SUBMIT`
  - `SYS_TIME` (macro, line 23) `#define SYS_TIME`
  - `RATE` (macro, line 25) `#define RATE`
  - `BUF` (macro, line 26) `#define BUF`
  - `WINDOW_MS` (macro, line 27) `#define WINDOW_MS`
- Depends on: `arch/arm64/libc/stdio.h`, `progs/minios_abi.h`

## progs/src/scfuzz.c
- Doc: scfuzz: deterministic syscall fuzzer (syzkaller spirit, BDD scale).
- Layer: utility
- Language: c
- Symbols:
  - `guest` (function, line 7) `* the guest (the BDD timeout then talks). All fuzz maps stay inside
 * one private 4 MB arena (pa...`
  - `sc_mprotect` (function, line 38) `static long sc_mprotect(long addr, long len, long prot)`
  - `sc_munmap` (function, line 49) `static long sc_munmap(long addr, long len)`
  - `sc_write` (function, line 53) `static long sc_write(long fd, const char *s, long n)`
  - `sc_exit` (function, line 61) `static void sc_exit(long code)`
  - `sc_rng` (function, line 67) `static unsigned long sc_rng(unsigned long *s)`
  - `sc_fold` (function, line 76) `static unsigned long sc_fold(unsigned long h, unsigned long v)`
  - `sc_hex8` (function, line 88) `static void sc_hex8(unsigned long v, char *out)`
  - `sc_worker` (function, line 97) `static unsigned long sc_worker(int me, unsigned long seed)`
  - `sc_thread1` (function, line 161) `static void *sc_thread1(void *arg)`
  - `_start` (function, line 167) `void _start(void)`
  - `SC_OPS` (macro, line 15) `#define SC_OPS`
  - `SC_ARENA` (macro, line 16) `#define SC_ARENA`
  - `SC_PAGE` (macro, line 17) `#define SC_PAGE`
  - `SC_PAGES` (macro, line 18) `#define SC_PAGES`
  - `SC_T0_BASE` (macro, line 19) `#define SC_T0_BASE`
  - `SC_T0_N` (macro, line 20) `#define SC_T0_N`
  - `SC_T1_BASE` (macro, line 21) `#define SC_T1_BASE`
  - `SC_T1_N` (macro, line 22) `#define SC_T1_N`
- Depends on: `progs/src/mthreads.h`

## progs/src/secprobe.c
- Layer: utility
- Language: c
- Symbols:
  - `sp_note` (struct, line 38)
  - `sp_syscall6` (function, line 10) `static long sp_syscall6(long n, long a, long b, long c, long d, long e, long f)`
  - `sp_write` (function, line 22) `static void sp_write(const char *s)`
  - `sp_num` (function, line 28) `static void sp_num(long v)`
  - `sp_entry` (function, line 51) `void sp_entry(long argc, long argv)`
  - `SP_SYS_read` (macro, line 3) `#define SP_SYS_read`
  - `SP_SYS_write` (macro, line 4) `#define SP_SYS_write`
  - `SP_SYS_open` (macro, line 5) `#define SP_SYS_open`
  - `SP_SYS_close` (macro, line 6) `#define SP_SYS_close`
  - `SP_SYS_fstat` (macro, line 7) `#define SP_SYS_fstat`
  - `SP_SYS_exit` (macro, line 8) `#define SP_SYS_exit`
- Depends on: `progs/minios_abi.h`

## progs/src/sh.c
- Doc: sh_line_mode: Canonical terminal mode: the kernel line discipline owns echo, * erase, kill and...
- Layer: utility
- Language: c
- Symbols:
  - `sh_note` (struct, line 14)
  - `sh_syscall6` (function, line 27) `static long sh_syscall6(long n, long a1, long a2, long a3, long a4, long a5, long a6)`
  - `sh_strlen` (function, line 51) `static unsigned long sh_strlen(const char *s)`
  - `sh_write` (function, line 57) `static void sh_write(const char *s)`
  - `sh_streq` (function, line 61) `static int sh_streq(const char *a, const char *b)`
  - `sh_line_mode` (function, line 68) `static void sh_line_mode(void)`
  - `sh_read_line` (function, line 82) `static void sh_read_line(char *buf, unsigned cap)`
  - `sh_tokenize` (function, line 99) `static int sh_tokenize(char *line, char **argv, int cap)`
  - `sh_entry` (function, line 114) `void sh_entry(long argc, char **argv)`
  - `in` (function, line 6) `* Unix shell to land in (docs/spec/users.md);`
  - `SH_SYS_ioctl` (macro, line 40) `#define SH_SYS_ioctl`
  - `SH_SYS_read` (macro, line 41) `#define SH_SYS_read`
  - `SH_SYS_write` (macro, line 42) `#define SH_SYS_write`
  - `SH_SYS_fork` (macro, line 43) `#define SH_SYS_fork`
  - `SH_SYS_execve` (macro, line 44) `#define SH_SYS_execve`
  - `SH_SYS_nanosleep` (macro, line 45) `#define SH_SYS_nanosleep`
  - `SH_SYS_exit` (macro, line 46) `#define SH_SYS_exit`
  - `SH_SYS_wait4` (macro, line 47) `#define SH_SYS_wait4`
  - `SH_MAX_ARGS` (macro, line 49) `#define SH_MAX_ARGS`
- Depends on: `progs/minios_abi.h`

## progs/src/shell.py
- Doc: pybash: a Python shell layer on top of MiniOS's C shell.
- Layer: utility
- Language: py
- Symbols:
  - `run_capture` (function, line 20) `def run_capture(cmd, args)`
  - `expand` (function, line 30) `def expand(line, env)`
  - `main` (function, line 36) `def main()`
- Depends on: `progs/lua/minios.c`

## progs/src/sign.c
- Doc: in-OS Ed25519 code signer for MiniOS secure boot.
- Layer: utility
- Language: c
- Symbols:
  - `sign_hexval` (function, line 89) `static unsigned int sign_hexval(char c)`
  - `sign_unhex` (function, line 100) `static void sign_unhex(char *out, char *in, int n)`
  - `sign_byte` (function, line 111) `static unsigned int sign_byte(char *p, int i)`
  - `sign_copy` (function, line 119) `static void sign_copy(char *dst, char *src, int n)`
  - `sign_strlen` (function, line 128) `static int sign_strlen(char *s)`
  - `sign_le16` (function, line 136) `static unsigned int sign_le16(char *p, int off)`
  - `sign_le32` (function, line 141) `static unsigned int sign_le32(char *p, int off)`
  - `sign_put32` (function, line 147) `static void sign_put32(char *p, int off, unsigned int v)`
  - `sign_offok` (function, line 180) `static int sign_offok(char *p, int off, int *lo)`
  - `below` (function, line 195) `* every other op below (`|`, `<<`) is low-32 exact. */
static void sign_rotr(unsigned int *lo, un...`
  - `sign_borrow2` (function, line 230) `static unsigned int sign_borrow2(unsigned int x, unsigned int y, unsigned int s)`
  - `sign_add3` (function, line 237) `static unsigned int sign_add3(unsigned int *s, unsigned int a, unsigned int b, unsigned int c)`
  - `sign_be32` (function, line 247) `static unsigned int sign_be32(char *p, int off)`
  - `sign_block` (function, line 253) `static void sign_block(void)`
  - `sign_sha_init` (function, line 387) `static void sign_sha_init(void)`
  - `sign_sha_update` (function, line 410) `static void sign_sha_update(char *data, int len)`
  - `sign_sha_final` (function, line 442) `static void sign_sha_final(char *out)`
  - `sign_feed32` (function, line 490) `static void sign_feed32(unsigned int v)`
  - `sign_key_init` (function, line 500) `static void sign_key_init(void)`
  - `fe_copy` (function, line 549) `static void fe_copy(unsigned int *r, unsigned int *a)`
  - `fe_zero` (function, line 558) `static void fe_zero(unsigned int *r)`
  - `fe_one` (function, line 567) `static void fe_one(unsigned int *r)`
  - `fe_cmov` (function, line 573) `static void fe_cmov(unsigned int *r, unsigned int *b, unsigned int flag)`
  - `fe_ge` (function, line 586) `static unsigned int fe_ge(unsigned int *a, unsigned int *b)`
  - `fe_rawsub` (function, line 601) `static void fe_rawsub(unsigned int *r, unsigned int *a, unsigned int *b)`
  - `fe_add` (function, line 617) `static void fe_add(unsigned int *r, unsigned int *a, unsigned int *b)`
  - `fe_sub` (function, line 636) `static void fe_sub(unsigned int *r, unsigned int *a, unsigned int *b)`
  - `bits` (function, line 672) `* values here always fit 32 bits (limbs below 2^16, carries and
 * products below 2^32), so the s...`
  - `fe_foldadd` (function, line 690) `static void fe_foldadd(unsigned int *row, int at, unsigned int x)`
  - `fe_mul` (function, line 696) `static void fe_mul(unsigned int *r, unsigned int *a, unsigned int *b)`
  - `fe_sq` (function, line 766) `static void fe_sq(unsigned int *r, unsigned int *a)`
  - `fe_inv` (function, line 771) `static void fe_inv(unsigned int *r, unsigned int *a)`
  - `fe_frombytes` (function, line 790) `static void fe_frombytes(unsigned int *r, char *b)`
  - `fe_tobytes` (function, line 800) `static void fe_tobytes(char *b, unsigned int *a)`
  - `fe_curved` (function, line 812) `static void fe_curved(unsigned int *d, unsigned int *d2)`
  - `ge_copy` (function, line 829) `static void ge_copy(unsigned int *r, unsigned int *a)`
  - `fe_off` (function, line 845) `static unsigned int *fe_off(unsigned int *p, int n)`
  - `ge_cmov` (function, line 850) `static void ge_cmov(unsigned int *r, unsigned int *b, unsigned int flag)`
  - `ge_add` (function, line 860) `static void ge_add(unsigned int *r, unsigned int *p, unsigned int *q, unsigned int *d2)`
  - `ge_double` (function, line 892) `static void ge_double(unsigned int *r, unsigned int *p)`
  - `ge_scalarmult` (function, line 926) `static void ge_scalarmult(unsigned int *r, unsigned int *p, char *s, unsigned int *d2)`
  - `sc_mod_l` (function, line 951) `static void sc_mod_l(unsigned int *r, unsigned int *t16)`
  - `sc_mul_add` (function, line 1013) `static void sc_mul_add(unsigned int *r, unsigned int *a, unsigned int *b, unsigned int *c)`
  - `sign_rev32` (function, line 1070) `static void sign_rev32(char *b)`
  - `sign_points_init` (function, line 1081) `static void sign_points_init(void)`
  - `sign_digest` (function, line 1112) `static void sign_digest(char *sig, char *digest)`
  - `sign_read` (function, line 1232) `static char *sign_read(char *name, int *len)`
  - `sign_write` (function, line 1260) `static int sign_write(char *name, char *data, int len)`
  - `sign_note_span` (function, line 1273) `static int sign_note_span(char *img, int off, int len, int *desc)`
  - `sign_digest_of` (function, line 1307) `static int sign_digest_of(char *img, int size, int entry, char *ph, int phnum, char *digest)`
  - `sign_patch_notes` (function, line 1356) `static int sign_patch_notes(char *img, int size, char *ph, int phnum, char *desc)`
  - `sign_append` (function, line 1393) `static int sign_append(char *name, char *img, int size, int shoff, int shnum, int shentsize,
    ...`
  - `sign_file` (function, line 1529) `static int sign_file(char *name)`
  - `sign_selftest` (function, line 1637) `static int sign_selftest(void)`
  - `main` (function, line 1657) `int main(int argc, char **argv)`
  - `printf` (function, line 28) `int printf();`
  - `strcmp` (function, line 29) `int strcmp();`
  - `fopen` (function, line 30) `void *fopen();`
  - `fclose` (function, line 31) `int fclose();`
  - `fread` (function, line 32) `int fread();`
  - `fwrite` (function, line 33) `int fwrite();`
  - `fseek` (function, line 34) `int fseek();`
  - `ftell` (function, line 35) `int ftell();`
  - `malloc` (function, line 36) `void *malloc();`
  - `free` (function, line 37) `void free();`
  - `SIGN_KEY_ID` (macro, line 39) `#define SIGN_KEY_ID`
  - `SIGN_EXIT_FAIL` (macro, line 40) `#define SIGN_EXIT_FAIL`
  - `SIGN_ET_EXEC` (macro, line 42) `#define SIGN_ET_EXEC`
  - `SIGN_ET_DYN` (macro, line 43) `#define SIGN_ET_DYN`
  - `SIGN_EM_X86_64` (macro, line 44) `#define SIGN_EM_X86_64`
  - `SIGN_PT_LOAD` (macro, line 45) `#define SIGN_PT_LOAD`
  - `SIGN_PT_NOTE` (macro, line 46) `#define SIGN_PT_NOTE`
  - `SIGN_SHT_NOTE` (macro, line 47) `#define SIGN_SHT_NOTE`
  - `SIGN_EHDR_SIZE` (macro, line 48) `#define SIGN_EHDR_SIZE`
  - `SIGN_PHDR_SIZE` (macro, line 49) `#define SIGN_PHDR_SIZE`
  - `SIGN_SHDR_SIZE` (macro, line 50) `#define SIGN_SHDR_SIZE`
  - `SIGN_NOTE_HDR` (macro, line 51) `#define SIGN_NOTE_HDR`
  - `SIGN_DESC_BYTES` (macro, line 52) `#define SIGN_DESC_BYTES`
  - `SIGN_SIG_BYTES` (macro, line 53) `#define SIGN_SIG_BYTES`
  - `SIGN_NOTE_TOTAL` (macro, line 54) `#define SIGN_NOTE_TOTAL`
  - `SIGN_NOTE_TYPE` (macro, line 55) `#define SIGN_NOTE_TYPE`
  - `SIGN_MAX_FILE` (macro, line 56) `#define SIGN_MAX_FILE`
  - `SIGN_SEEK_END` (macro, line 57) `#define SIGN_SEEK_END`

## progs/src/sigtest.c
- Layer: utility
- Language: c
- Symbols:
  - `sg_ksa` (struct, line 48)
  - `sg_restorer` (function, line 57) `static void sg_restorer(void)`
  - `sg_handler` (function, line 61) `static void sg_handler(int sig)`
  - `sg_strlen` (function, line 65) `static unsigned long sg_strlen(const char *s)`
  - `sg_write` (function, line 71) `static void sg_write(const char *s)`
  - `sg_exit` (function, line 75) `static void sg_exit(long code)`
  - `_start` (function, line 80) `void _start(void)`
  - `SG_SYS_read` (macro, line 27) `#define SG_SYS_read`
  - `SG_SYS_write` (macro, line 28) `#define SG_SYS_write`
  - `SG_SYS_rt_sigaction` (macro, line 29) `#define SG_SYS_rt_sigaction`
  - `SG_SYS_rt_sigprocmask` (macro, line 30) `#define SG_SYS_rt_sigprocmask`
  - `SG_SYS_yield` (macro, line 31) `#define SG_SYS_yield`
  - `SG_SYS_getpid` (macro, line 32) `#define SG_SYS_getpid`
  - `SG_SYS_fork` (macro, line 33) `#define SG_SYS_fork`
  - `SG_SYS_exit` (macro, line 34) `#define SG_SYS_exit`
  - `SG_SYS_wait4` (macro, line 35) `#define SG_SYS_wait4`
  - `SG_SYS_kill` (macro, line 36) `#define SG_SYS_kill`
  - `SG_SIGUSR1` (macro, line 37) `#define SG_SIGUSR1`
  - `SG_SIGTERM` (macro, line 38) `#define SG_SIGTERM`
  - `SG_SIGCONT` (macro, line 39) `#define SG_SIGCONT`
  - `SG_SIGSTOP` (macro, line 40) `#define SG_SIGSTOP`
  - `SG_SIGKILL` (macro, line 41) `#define SG_SIGKILL`
  - `SG_WUNTRACED` (macro, line 42) `#define SG_WUNTRACED`
  - `SG_WCONTINUED` (macro, line 43) `#define SG_WCONTINUED`
  - `SG_SIG_BLOCK` (macro, line 44) `#define SG_SIG_BLOCK`
  - `SG_SIG_UNBLOCK` (macro, line 45) `#define SG_SIG_UNBLOCK`
  - `SG_SA_RESTORER` (macro, line 46) `#define SG_SA_RESTORER`

## progs/src/sort.c
- Doc: command path sort: sort [-r] [-u] [-n] [file...]
- Layer: utility
- Language: c
- Symbols:
  - `sort_num` (function, line 23) `int sort_num(char *s)`
  - `sort_cmp` (function, line 36) `int sort_cmp(char *a, char *b, int numeric)`
  - `sort_load` (function, line 45) `int sort_load(char *name, int use_stdin, char *buf, int used)`
  - `main` (function, line 64) `int main(int argc, char **argv)`
  - `printf` (function, line 8) `int printf();`
  - `strcmp` (function, line 9) `int strcmp();`
  - `fopen` (function, line 10) `void *fopen();`
  - `fclose` (function, line 11) `int fclose();`
  - `fread` (function, line 12) `int fread();`
  - `read` (function, line 13) `int read();`
  - `putchar` (function, line 14) `int putchar();`
  - `malloc` (function, line 15) `void *malloc();`
  - `free` (function, line 16) `void free();`
  - `SORT_MAX_BYTES` (macro, line 18) `#define SORT_MAX_BYTES`
  - `SORT_MAX_LINES` (macro, line 19) `#define SORT_MAX_LINES`
  - `SORT_CHUNK` (macro, line 20) `#define SORT_CHUNK`
  - `SORT_FAIL` (macro, line 21) `#define SORT_FAIL`

## progs/src/spin.c
- Layer: utility
- Language: c
- Symbols:
  - `lx_syscall3` (function, line 11) `static long lx_syscall3(long n, long a1, long a2, long a3)`
  - `lx_strlen` (function, line 20) `static unsigned long lx_strlen(const char *s)`
  - `lx_write` (function, line 26) `static void lx_write(const char *s)`
  - `lx_write_int` (function, line 30) `static void lx_write_int(long v)`
  - `lx_atoi` (function, line 42) `static long lx_atoi(const char *s)`
  - `spin_u32` (function, line 66) `static void spin_u32(unsigned char *d, unsigned long v)`
  - `spin_hdr` (function, line 73) `static void spin_hdr(unsigned char *d, unsigned long id, unsigned long op,
        unsigned long ...`
  - `spin_box_ok` (function, line 82) `static int spin_box_ok(const char *box)`
  - `spin_hex8` (function, line 95) `static void spin_hex8(unsigned int v, char *dst)`
  - `spin_write_all` (function, line 104) `static long spin_write_all(long fd, const unsigned char *buf, long len)`
  - `spin_emit` (function, line 114) `static int spin_emit(const char *box, unsigned int seq,
        const unsigned char *msg, long mlen)`
  - `spin_raw_file` (function, line 145) `static int spin_raw_file(const char *box)`
  - `spin_pixels` (function, line 169) `static void spin_pixels(long off)`
  - `spin_wl` (function, line 181) `static int spin_wl(const char *box, const char *narg)`
  - `lmain` (function, line 225) `int lmain(long argc, char **argv)`
  - `SPIN_WLW` (macro, line 56) `#define SPIN_WLW`
  - `SPIN_WLH` (macro, line 57) `#define SPIN_WLH`
  - `SPIN_WLA` (macro, line 58) `#define SPIN_WLA`
  - `SPIN_WLB` (macro, line 59) `#define SPIN_WLB`

## progs/src/tail.c
- Doc: command path tail: tail [-n N] file...
- Layer: utility
- Language: c
- Symbols:
  - `tail_parse` (function, line 27) `int tail_parse(char *s)`
  - `tail_file` (function, line 40) `int tail_file(char *name, int limit, int use_stdin)`
  - `main` (function, line 111) `int main(int argc, char **argv)`
  - `lines` (function, line 2) `* Prints the last N lines (default 10) of each file. The file is read whole * into a heap buffer bounded by...`
  - `free` (function, line 9) `void free();`
  - `printf` (function, line 10) `int printf();`
  - `strcmp` (function, line 11) `int strcmp();`
  - `putchar` (function, line 12) `int putchar();`
  - `fopen` (function, line 13) `void *fopen();`
  - `fclose` (function, line 14) `int fclose();`
  - `fread` (function, line 15) `int fread();`
  - `read` (function, line 16) `int read();`
  - `fseek` (function, line 17) `int fseek();`
  - `ftell` (function, line 18) `int ftell();`
  - `rewind` (function, line 19) `void rewind();`
  - `TAIL_DEFAULT_LINES` (macro, line 21) `#define TAIL_DEFAULT_LINES`
  - `TAIL_FAIL` (macro, line 22) `#define TAIL_FAIL`
  - `TAIL_MAX_LINES` (macro, line 23) `#define TAIL_MAX_LINES`
  - `TAIL_MAX_BYTES` (macro, line 24) `#define TAIL_MAX_BYTES`
  - `TAIL_SEEK_END` (macro, line 25) `#define TAIL_SEEK_END`

## progs/src/tee.c
- Doc: command path tee: tee [-a] file...
- Layer: utility
- Language: c
- Symbols:
  - `main` (function, line 18) `int main(int argc, char **argv)`
  - `printf` (function, line 7) `int printf();`
  - `fopen` (function, line 8) `void *fopen();`
  - `fclose` (function, line 9) `int fclose();`
  - `fwrite` (function, line 10) `int fwrite();`
  - `read` (function, line 11) `int read();`
  - `putchar` (function, line 12) `int putchar();`
  - `TEE_CHUNK` (macro, line 14) `#define TEE_CHUNK`
  - `TEE_MAX_FILES` (macro, line 15) `#define TEE_MAX_FILES`
  - `TEE_FAIL` (macro, line 16) `#define TEE_FAIL`


Next: [KB_src_p4.md](KB_src_p4.md)
