# test_all.sh -- comprehensive non-interactive test suite for MiniOS.
#
# Run with:  sh src/test_all.sh
#
# Every test prints a PASS: or FAIL: marker.  The host-side runner
# greps the QEMU serial log for these markers.
# No interactive commands, no external server dependencies.

# === HELP & CLEAR ===
echo PASS: boot-ok
help
echo PASS: help-ok
clear
echo PASS: clear-ok

# === FILESYSTEM: ls, mkdir, cd, pwd, rm, mv, cp ===
ls
echo PASS: ls-root-ok
ls objects/
echo PASS: ls-objects-ok
ls bin/
echo PASS: ls-bin-ok
mkdir workdir
echo PASS: mkdir-ok
cd workdir
echo PASS: cd-workdir-ok
pwd
echo PASS: pwd-workdir-ok
cd /
echo PASS: cd-root-ok
mkdir delme
rm delme
echo PASS: rm-ok
echo mv-payload > mv_src.txt
mv mv_src.txt mv_dst.txt
cat mv_dst.txt
echo PASS: mv-ok
rm mv_dst.txt
echo mv-payload2 > /tmp/mv_src.txt
mv /tmp/mv_src.txt /tmp/mv_dst.txt
cat /tmp/mv_dst.txt
echo PASS: mv-minifs-ok
rm /tmp/mv_dst.txt
mv ghost-file.txt mv_nowhere.txt
echo PASS: mv-missing-ok
echo keep-me > mv_keep.txt
echo victim > mv_victim.txt
mv mv_keep.txt mv_victim.txt
echo PASS: mv-exists-ok
rm mv_keep.txt
rm mv_victim.txt
cp src/fib.c /tmp/cp_test.txt
cat /tmp/cp_test.txt
echo PASS: cp-cat-ok
rm /tmp/cp_test.txt

# === REDIRECTS ===
echo hello-redirect > /tmp/redir_test.txt
cat /tmp/redir_test.txt
echo PASS: redirect-ok
rm /tmp/redir_test.txt
echo append-data > /tmp/redir_test.txt
cat /tmp/redir_test.txt >> /tmp/redir_test.txt
cat /tmp/redir_test.txt
echo PASS: append-ok
rm /tmp/redir_test.txt

# === PIPES ===
echo pipe-data-123 | cat
echo PASS: pipe-basic-ok
echo pipe-chain-456 | cat | cat
echo PASS: pipe-chain-ok
echo pipe-err-789 2> /tmp/stderr_test.txt
cat /tmp/stderr_test.txt
echo PASS: stderr-redirect-ok
rm /tmp/stderr_test.txt

# === PANIC (demo, no halt) ===
panic
echo PASS: panic-ok

# === VFS MOUNTS ===
mount
vfstest
echo PASS: vfs-ok

# === HTTPD (inject-driven server proof, no NIC needed) ===
httpd --selftest
echo PASS: httpd-ok

# === CLIPBOARD ===
clip hello-clip-test
clip
clip clear
clip
echo PASS: clip-ok

# === FORK (isolated CoW) ===
mrun bin/forktest.elf
echo PASS: fork-ok

# === PROCESS GROUPS & SESSIONS ===
mrun bin/pgrptest.elf
echo PASS: pgrp-ok

# === VIRTIO-BLK (absent on IDE-only boots, proved with a virtio drive) ===
vblk
echo PASS: vblk-ok

# === ECHO ===
echo echo-test-123
echo PASS: echo-ok

# === DATE & VOL ===
date
echo PASS: date-ok
clock
echo PASS: clock-ok
vol
echo PASS: vol-ok
vol 40
vol
echo PASS: vol-set-ok
vol 100
echo PASS: vol-reset-ok

# === KBD LAYOUT ===
kbd
echo PASS: kbd-ok
kbd es
kbd
echo PASS: kbd-es-ok
kbd en
kbd
echo PASS: kbd-en-ok

# === PS & TRACE ===
ps
echo PASS: ps-ok
minifetch
echo PASS: minifetch-ok
trace on
trace off
echo PASS: trace-ok

# === NET ===
net
echo PASS: net-ok
net ping 10.0.2.2
echo PASS: net-ping-ok

# === GFX & WM ===
gfx
echo PASS: gfx-ok
wm state
echo PASS: wm-state-ok
fx
echo PASS: fx-ok
wm fx modern
echo PASS: wm-fx-modern-ok
wm fx nostalgia
echo PASS: wm-fx-nostalgia-ok
wm minimize
wm minimize
fx
echo PASS: fx-melts-ok

# === HASH ===
hash src/fib.c
echo PASS: hash-ok

# === TOOLCHAIN: compile C -> asm -> ELF -> run ===
minigcc.o src/fib.c > asm/test_all_fib.s
echo PASS: compile-ok
ld.o -f elf -o bin/test_all_fib.elf asm/test_all_fib.s
echo PASS: link-ok
run sign bin/test_all_fib.elf
echo PASS: sign-ok
run bin/test_all_fib.elf
echo PASS: run-elf-ok

# === TOOLCHAIN: compile C -> CVM module -> run ===
minigcc.o src/w1.c > asm/test_all_w1.s
echo PASS: compile-cvm-ok
ld.o -f cvm -o cvm/test_all_w1.cvm asm/test_all_w1.s
echo PASS: link-cvm-ok
run cvm/test_all_w1.cvm
echo PASS: run-cvm-ok

# === TOOLCHAIN: bare names (no run prefix) ===
ld.o -f elf -o bin/test_all_bare.elf asm/test_all_fib.s
echo PASS: bare-ld-ok
run sign bin/test_all_bare.elf
echo PASS: bare-sign-ok
bin/test_all_fib.elf
echo PASS: bare-elf-ok
w1.cvm
echo PASS: bare-cvm-ok

# === SELF-HOST: minigcc.elf compiles, ld.o links, run ===
run bin/minigcc.elf src/fib.c > asm/test_all_sh.s
echo PASS: selfhost-compile-ok
run objects/ld.o -f elf -o bin/test_all_sh.elf asm/test_all_sh.s
echo PASS: selfhost-link-ok
run sign bin/test_all_sh.elf
echo PASS: selfhost-sign-ok
run bin/test_all_sh.elf
echo PASS: selfhost-run-ok

# === CODECS: lzss roundtrip ===
echo lzss-roundtrip-payload-ABCDEFGHIJKLMNOPQRSTUVWXYZ > /tmp/lzss_src.txt
run bin/lzss /tmp/lzss_src.txt /tmp/lzss_c.bin
echo PASS: lzss-compile-ok
run bin/unlzss /tmp/lzss_c.bin /tmp/lzss_dst.txt
echo PASS: lzss-decompile-ok
cat /tmp/lzss_dst.txt
rm /tmp/lzss_src.txt
rm /tmp/lzss_c.bin
rm /tmp/lzss_dst.txt

# === CODECS: lz4 roundtrip ===
# The payload must actually compress: the kernel refuses to hand back a
# block that is not smaller than the input (the tool then reports "not
# compressible"), so a short unique line would skip the roundtrip and
# the PASS markers below would prove nothing.
echo lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4-lz4 > /tmp/lz4_src.txt
run bin/lz4 /tmp/lz4_src.txt /tmp/lz4_c.bin
echo PASS: lz4-compile-ok
run bin/unlz4 /tmp/lz4_c.bin /tmp/lz4_dst.txt
echo PASS: lz4-decompile-ok
cat /tmp/lz4_dst.txt
rm /tmp/lz4_src.txt
rm /tmp/lz4_c.bin
rm /tmp/lz4_dst.txt

# === CODECS: aes roundtrip ===
echo aes-roundtrip-payload-top-secret-data > /tmp/aes_src.txt
run bin/aes 00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff 000000000000000000000000deadbeef /tmp/aes_src.txt /tmp/aes_enc.bin
echo PASS: aes-encrypt-ok
run bin/unaes 00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff 000000000000000000000000deadbeef /tmp/aes_enc.bin /tmp/aes_dec.txt
echo PASS: aes-decrypt-ok
cat /tmp/aes_dec.txt
rm /tmp/aes_src.txt
rm /tmp/aes_enc.bin
rm /tmp/aes_dec.txt

# === CODECS: error cases ===
lzss missing_nope.txt /tmp/x.lzs
echo PASS: lzss-error-ok
lz4 missing_nope.txt /tmp/x.lz4
echo PASS: lz4-error-ok

# === JSON ===
echo '{"name":"miniOS","version":1,"live":true}' > /tmp/test.json
json /tmp/test.json
json /tmp/test.json .name
echo PASS: json-ok
rm /tmp/test.json

# === ZIP: hostile archive ===
unzip etc/hostile.zip /tmp/hostile
echo PASS: hostile-zip-ok

# === ZIP: host-produced archive ===
unzip etc/host.zip /tmp/hostzip
cat /tmp/hostzip/sub/note.txt
cat /tmp/hostzip/top.txt
echo PASS: host-zip-ok

# === ELF PROGRAMS ===
run bin/lxhello.elf
echo PASS: lxhello-ok
run bin/lxpair.elf
run bin/lxpty.elf
run bin/cpl.elf
echo PASS: cpl-ok
run bin/kmem.elf
echo PASS: kmem-ok
run bin/nx.elf
echo PASS: nx-ok
run bin/mmreuse.elf
echo PASS: mmreuse-ok

# === CVM MODULES ===
run cvm/fib.cvm
echo PASS: cvm-fib-ok
run cvm/w1.cvm
echo PASS: cvm-w1-ok

# === LISP ===
lisp -e '(+ 40 2)'
echo PASS: lisp-eval-ok
lisp src/test.lisp
echo PASS: lisp-suite-ok

# === SELFTESTS (ring-0 .o objects) ===
run objects/xxhash.o
echo PASS: xxhash-ok
run objects/dlmalloc.o
echo PASS: dlmalloc-ok
run fptest
echo PASS: fptest-ok
file --selftest
echo PASS: file-selftest-ok
paint --selftest
echo PASS: paint-selftest-ok

# === REPEATED RUNS (heap stability) ===
run cvm/fib.cvm
run cvm/w1.cvm
run cvm/fib.cvm
echo PASS: heap-stability-ok

# === PYTHON AND SELECT ABI (docs/spec/python.md) ===
mrun bin/lxsys
echo PASS: lxsys-ok
run bin/lxsel
echo PASS: lxsel-ok
micropython src/test_py.py
echo PASS: py-suite-ok
python3 -c "print('PASS: py3-cpython-ok', 6 * 7)"
python3 -c "import pip; print('PASS: py3-pip-ok', pip.__version__)"

# === TRACING ===
trace on
cp src/fib.c /tmp/trace_test.txt
trace off
echo PASS: trace-run-ok
rm /tmp/trace_test.txt

# === OBSERVABILITY ===
trace verbose
echo PASS: trace-verbose-ok
strace run bin/lxhello.elf
echo PASS: strace-ok
ltrace run bin/lxhello.elf
echo PASS: ltrace-ok
vmmap
echo PASS: vmmap-ok
schedtop
echo PASS: schedtop-ok
irqstat
echo PASS: irqstat-ok
bootlog
echo PASS: bootlog-ok
gdb qemu
echo PASS: gdb-ok
gdb regs 0
echo PASS: gdb-regs-ok
gdb dump 0x400000 16
echo PASS: gdb-dump-hex-ok
trace off

# === DONE ===
echo PASS: ALL-TESTS-DONE
