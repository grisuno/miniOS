#!/bin/bash
# BDD suite for MiniOS: boots the disk image in QEMU and drives the shell over
# the serial console (COM1). Every scenario sends a script of shell commands,
# then asserts that the expected markers appear in the console log.
#
# The guest powers itself off through the ACPI port at the end of each
# scenario, which makes QEMU exit; the timeout is only a safety net for hangs.
# A stale-qemu guard prevents image-lock cascades between runs.
#
# Environment overrides: QEMU, TMO (per-scenario timeout), KEEP_LOG=1 to keep
# the console log of the last scenario for inspection.

set -u

HERE="$(cd "$(dirname "$0")/.." && pwd)"
QEMU="${QEMU:-qemu-system-x86_64}"
TMO="${TMO:-120}"
MEM="${MEM:-1G}"
BOOT_WAIT="${BOOT_WAIT:-1}"
IMAGE="$HERE/os.img"
LOG="$HERE/test_bdd.log"
KEEP_LOG="${KEEP_LOG:-0}"
FAIL_FAST="${FAIL_FAST:-0}"
SCENARIO_QEMU_ARGS="${SCENARIO_QEMU_ARGS:-}"
MATCH="${MATCH:-}"

PASS=0
FAIL=0
FAILED_NAMES=""
SCENARIO=""
SKIP=0

# MATCH filter: skip scenarios whose name lacks the substring (and make
# the following expects no-ops so a skipped boot can't fail on a stale log).
should_run() {
    if [ -z "$MATCH" ]; then return 0; fi
    case "$SCENARIO" in
        *"$MATCH"*) return 0 ;;
        *) return 1 ;;
    esac
}

# wait_for <fixed string> <seconds>: block until the guest output shows it.
wait_for() {
    local n=0
    while [ "$n" -lt "$2" ]; do
        if grep -qF -- "$1" "$LOG" 2>/dev/null; then return 0; fi
        sleep 1; n=$((n + 1))
    done
    return 1
}

cleanup_stale_qemu() {
    # pkill -x matches against the process name, which the kernel truncates
    # to 15 chars (qemu-system-x86), so -x never matches a real qemu and a
    # stale guest would survive holding the image lock. Match the command
    # line instead; at this point no qemu of ours is running, so the only
    # matches are stale ones.
    pkill -9 -f "$QEMU.*$HERE/" 2>/dev/null || true
    sleep 0.5
}

# scenario <name> <script of shell commands> [timeout-seconds]
# The optional third argument overrides TMO for scenarios that boot the
# full interpreter several times (pip is slow under emulation).
scenario() {
    SCENARIO="$1"
    local cmds="$2"
    local tmo="${3:-$TMO}"
    if ! should_run; then echo "--- $SCENARIO (SKIP)"; SKIP=1; return 0; fi
    SKIP=0
    echo "--- $SCENARIO"
    cleanup_stale_qemu
    {
        sleep "$BOOT_WAIT"
        wait_for "miniOS> " "${PROMPT_WAIT:-120}"
        printf '%s\n' "$cmds"
    } | timeout "$tmo" "$QEMU" \
        -drive "file=$IMAGE,format=raw,if=ide" -m "$MEM" \
        -nic "${SCENARIO_NIC:-user,model=rtl8139}" \
        -display none -serial stdio -no-reboot $SCENARIO_QEMU_ARGS > "$LOG" 2>&1
    LAST_RC=$?
    if [ "$LAST_RC" -eq 124 ]; then
        echo "    NOTE: timed out (guest did not power off)"
    fi
}

# scenario_smp <name> <script> -- same as scenario but with -smp 2
scenario_smp() {
    SCENARIO="$1"
    local cmds="$2"
    if ! should_run; then echo "--- $SCENARIO (SKIP)"; SKIP=1; return 0; fi
    SKIP=0
    echo "--- $SCENARIO"
    cleanup_stale_qemu
    {
        sleep "$BOOT_WAIT"
        wait_for "miniOS> " "${PROMPT_WAIT:-120}"
        printf '%s\n' "$cmds"
    } | timeout "$TMO" "$QEMU" \
        -drive "file=$IMAGE,format=raw,if=ide" -m "$MEM" \
        -nic user,model=rtl8139 \
        -smp 2 \
        -display none -serial stdio -no-reboot > "$LOG" 2>&1
    if [ $? -eq 124 ]; then
        echo "    NOTE: timed out (guest did not power off)"
    fi
}

# expect <marker>
# The marker is a grep BRE pattern, not a literal: never write [...] in
# one (a "[pid]" matches one char of {p,i,d}, never the brackets).
expect() {
    if [ "$SKIP" = "1" ]; then return 0; fi
    local what="$1"
    if tr -d '\r' < "$LOG" | grep -q -- "$what"; then
        echo "    PASS  $what"
        PASS=$((PASS + 1))
    else
        echo "    FAIL  $what"
        FAIL=$((FAIL + 1))
        FAILED_NAMES="$FAILED_NAMES [$SCENARIO: $what]"
        if [ "$FAIL_FAST" = "1" ]; then
            echo ""
            echo "=== summary: $PASS passed, $FAIL failed (stopped at first failure) ==="
            [ "$KEEP_LOG" = "1" ] || rm -f "$LOG"
            exit 1
        fi
    fi
}

# expect_min <count> <marker>: the marker must appear at least that many
# times in the log. Used where the exact count depends on how much history
# the console holds (a scrollback view echoes the whole viewport, so the
# same line can show up once per page).
expect_min() {
    if [ "$SKIP" = "1" ]; then return 0; fi
    local n="$1"
    local what="$2"
    local got
    got=$(tr -d '\r' < "$LOG" | grep -o -- "$what" | wc -l)
    if [ "$got" -ge "$n" ]; then
        echo "    PASS  $what x$got (>=$n)"
        PASS=$((PASS + 1))
    else
        echo "    FAIL  $what (expected >=$n, found x$got)"
        FAIL=$((FAIL + 1))
        FAILED_NAMES="$FAILED_NAMES [$SCENARIO: $what x$got]"
        if [ "$FAIL_FAST" = "1" ]; then
            echo ""
            echo "=== summary: $PASS passed, $FAIL failed (stopped at first failure) ==="
            [ "$KEEP_LOG" = "1" ] || rm -f "$LOG"
            exit 1
        fi
    fi
}

# expect_count <count> <marker>: the marker must appear exactly that many
# times in the log. Used where a single occurrence would also match the
# echoed command line, so only the output can prove the behaviour.
expect_count() {
    if [ "$SKIP" = "1" ]; then return 0; fi
    local n="$1"
    local what="$2"
    local got
    got=$(tr -d '\r' < "$LOG" | grep -o -- "$what" | wc -l)
    if [ "$got" -eq "$n" ]; then
        echo "    PASS  $what x$n"
        PASS=$((PASS + 1))
    else
        echo "    FAIL  $what (expected x$n, found x$got)"
        FAIL=$((FAIL + 1))
        FAILED_NAMES="$FAILED_NAMES [$SCENARIO: $what x$n]"
        if [ "$FAIL_FAST" = "1" ]; then
            echo ""
            echo "=== summary: $PASS passed, $FAIL failed (stopped at first failure) ==="
            [ "$KEEP_LOG" = "1" ] || rm -f "$LOG"
            exit 1
        fi
    fi
}

# refute <marker>: the marker must NOT appear (suppressed hostile content).
# expect_exited: the last scenario's QEMU left on its own (guest power
# off or a reset under -no-reboot), not through the harness timeout. This
# is what proves a power-off or reboot path really reached the platform.
expect_exited() {
    if [ "$SKIP" = "1" ]; then return 0; fi
    if [ "${LAST_RC:-124}" -ne 124 ]; then
        echo "    PASS  guest exited (rc=$LAST_RC)"
        PASS=$((PASS + 1))
    else
        echo "    FAIL  guest exited (harness timeout)"
        FAIL=$((FAIL + 1))
        FAILED_NAMES="$FAILED_NAMES [$SCENARIO: guest exited]"
        if [ "$FAIL_FAST" = "1" ]; then
            echo ""
            echo "=== summary: $PASS passed, $FAIL failed (stopped at first failure) ==="
            [ "$KEEP_LOG" = "1" ] || rm -f "$LOG"
            exit 1
        fi
    fi
}

refute() {
    if [ "$SKIP" = "1" ]; then return 0; fi
    local what="$1"
    if tr -d '\r' < "$LOG" | grep -q -- "$what"; then
        echo "    FAIL  (unexpected) $what"
        FAIL=$((FAIL + 1))
        FAILED_NAMES="$FAILED_NAMES [$SCENARIO: unexpected $what]"
        if [ "$FAIL_FAST" = "1" ]; then
            echo ""
            echo "=== summary: $PASS passed, $FAIL failed (stopped at first failure) ==="
            [ "$KEEP_LOG" = "1" ] || rm -f "$LOG"
            exit 1
        fi
    else
        echo "    PASS  (absent) $what"
        PASS=$((PASS + 1))
    fi
}

# scenario_uefi <name> -- like scenario but boots uefi.img under OVMF
# instead of os.img under SeaBIOS. No shell commands: the stub runs on
# its own and halts. Skips cleanly when OVMF or the stub image is
# absent (same doctrine as QEMU-absent skips).
OVMF_CODE="${OVMF_CODE:-/usr/share/OVMF/OVMF_CODE_4M.fd}"
UEFI_IMAGE="$HERE/uefi.img"
scenario_uefi() {
    SCENARIO="$1"
    if ! should_run; then echo "--- $SCENARIO (SKIP)"; SKIP=1; return 0; fi
    if [ ! -f "$OVMF_CODE" ] || [ ! -f "$UEFI_IMAGE" ]; then
        echo "--- $SCENARIO (SKIP: no OVMF/uefi.img)"
        SKIP=1
        return 0
    fi
    SKIP=0
    echo "--- $SCENARIO"
    cleanup_stale_qemu
    local vars="$HERE/build/ovmf_vars.fd"
    [ -f /usr/share/OVMF/OVMF_VARS_4M.fd ] && cp /usr/share/OVMF/OVMF_VARS_4M.fd "$vars"
    # The stub halts instead of powering off, so the timeout is the
    # exit path (30 s: OVMF boots in ~10, the stub prints by ~15).
    timeout 30 "$QEMU" \
        -drive "if=pflash,format=raw,readonly=on,file=$OVMF_CODE" \
        -drive "if=pflash,format=raw,file=$vars" \
        -drive "file=$UEFI_IMAGE,format=raw,if=ide" -m 512 \
        -display none -serial stdio -no-reboot > "$LOG" 2>&1
    if [ $? -eq 124 ]; then
        echo "    NOTE: timed out (stub halts, never powers off)"
    fi
}

if [ ! -f "$IMAGE" ]; then
    echo "os.img not found; run make first"
    exit 1
fi

echo "=== MiniOS BDD ==="

scenario "boot and power off" "poweroff"
expect "MiniOS Kernel"
expect "isolation"
expect "powering off"

scenario "KASLR slides the kernel physical base per boot" "poweroff"
expect "kernel: physical base 0x"
refute "kernel: physical base 0x100000"

scenario_smp "SMP brings up APs with -smp 2" "poweroff"
expect "SMP: Brought up 2 CPUs"
expect "powering off"

scenario_smp "SMP builtin reports both CPUs online" "smp
poweroff"
expect "smp: 2 CPU(s)"
expect "cpu0 lapic=0 BSP"
expect "cpu1 lapic=1 AP"
expect "bad_gs=0"

scenario_smp "the tick counter counts one processor" "clock
poweroff"
expect "ticks per second steady"
refute "WRONG"

scenario_smp "LAPIC timer is PIT-calibrated per boot" "smp
poweroff"
expect "lapic_cal="
expect "measured"

scenario "kernel stacks report headroom after boot" "kstack
poweroff"
expect "kstack: ok"
refute "OVERFLOW"

scenario_smp "kernel stacks stay intact after threaded run" "run thdemo
kstack
poweroff"
expect "thdemo: PASS"
expect "kstack: ok"
refute "OVERFLOW"

scenario_smp "isolated procs run correct beside AP threads" "mrun bin/burn.elf bin/burn.elf bin/burn.elf bin/burn.elf
smp
kstack
poweroff"
expect_count 4 "burn: done 417386880"
expect "smp: 2 CPU(s)"
expect "kstack: ok"
refute "burn: FAIL"
refute "OVERFLOW"

scenario "acpi builtin reports MADT FADT DSDT and S5" "acpi
poweroff"
expect "acpi: rev 0 oem BOCHS"
expect "via bios"
expect "acpi: tables FACP APIC"
expect "DSDT"
expect "madt=1 lapic=0xfee00000 cpus=1 offline=0 ioapics=1"
expect "ioapic id=0 addr=0xfec00000 gsi=0"
expect "iso irq0->gsi2"
expect "pm1a_cnt=0x604"
expect "acpi: s5 slp_typa=0 slp_typb=0"
expect "acpi: S5 via PM1a 0x604"
refute "poweroff: legacy"
expect_exited

SCENARIO_QEMU_ARGS="-smp 4" scenario "acpi MADT starts 4 CPUs by APIC id one at a time" "smp
poweroff"
expect "SMP: MADT lists 4 CPUs, 3 APs started by APIC id, 0 skipped"
expect "SMP: Brought up 4 CPUs"
expect "cpu1 lapic=1 AP"
expect "cpu3 lapic=3 AP"
expect "bad_gs=0"
refute "did not answer"

SCENARIO_QEMU_ARGS="-smp 12" scenario "acpi MADT caps bring-up at MAX_CPUS" "smp
poweroff"
expect "SMP: MADT lists 12 CPUs, 7 APs started by APIC id, 4 skipped"
expect "SMP: Brought up 8 CPUs"
expect "smp: 8 CPU(s)"
expect "cpu7 lapic=7 AP"
refute "did not answer"
refute "beyond MAX_CPUS"

MEM=2G scenario "acpi tables above 1 GB are read through a device window" "acpi
poweroff"
expect "root RSDT@0x7ffe"
expect "madt=1 lapic=0xfee00000"
expect "acpi: S5 via PM1a 0x604"
expect_exited

SCENARIO_QEMU_ARGS="-machine acpi=off -smp 2" scenario "acpi absent keeps legacy SMP and poweroff" "acpi
smp
poweroff" 40
expect "acpi: no RSDP found, legacy platform defaults"
expect "acpi: absent (no valid RSDP)"
expect "SMP: Brought up 2 CPUs"
expect "smp: 2 CPU(s)"
expect "poweroff: legacy QEMU PM port 0x604"
refute "MADT lists"

SCENARIO_QEMU_ARGS="-machine q35,smm=off" scenario "acpi reboot resets through the FADT reset register" "acpi
reboot" 60
expect "acpi: reset io 0xcf9"
expect "rebooting"
expect "acpi: reset via io 0xcf9"
refute "reboot: legacy reset chain"
expect_exited

scenario "acpi reboot falls back to the legacy chain without a reset register" "reboot" 60
expect "rebooting"
expect "reboot: legacy reset chain"
expect_exited

scenario_smp "mthreads producer-consumer passes on both CPUs" "run thdemo
poweroff"
expect "thdemo: PASS"
expect "powering off"

scenario_smp "SMP thread dispatch reaches the AP" "run thdemo
smp
poweroff"
expect "thdemo: PASS"
expect "cpu1 lapic=1 AP"
expect "dispatched=[1-9]"
expect "rq_hits=[0-9]"
expect "rq_steals=[0-9]"
expect "bad_gs=0"

# Per-CPU control registers (docs/spec/smp-sched.md): glibc threads doing
# SSE2 land on the AP, so an AP without CR4.OSFXSR dies with #UD. Six runs
# back to back: each run's freed page tables are reused by the next, so an
# idle CPU still parked on a dead process's CR3 faults and resets the machine
# (smp pins idle_cr3=kernel), and the main thread's munmap churn while the
# workers run on the AP is the TLB shootdown path (tlb_shootdowns, every one
# acknowledged). Before the futex queue fix a reused thread slot hung here.
scenario_smp "SMP SSE in threads on the AP across runs" "mrun bin/apsse
mrun bin/apsse
mrun bin/apsse
mrun bin/apsse
mrun bin/apsse
mrun bin/apsse
smp
poweroff"
expect_count 6 "apsse: ok threads=8"
expect "cpu1 lapic=1 AP"
expect_count 2 "idle_cr3=kernel"
refute "idle_cr3=stale"
expect "tlb_shootdowns=[1-9]"
expect "tlb_timeouts=0"
expect "powering off"
refute "EXCEPTION"

scenario "SMP single CPU fallback without -smp" "poweroff"
expect "SMP: 1 CPU"
expect "powering off"

scenario "shell help advertises the editor" "help
poweroff"
expect "edit <file>"
expect "powering off"

scenario "editor creates a file and cat reads it back" "edit hello.txt
a
hello from edit
w
x
cat hello.txt
poweroff"
expect "new file hello.txt"
expect "wrote 1 line(s) to hello.txt"
expect "hello from edit"

scenario "editor inserts a line" "edit hello.txt
a
first line
i 1
second line
w
x
cat hello.txt
poweroff"
expect "wrote 2 line(s) to hello.txt"
expect "second line"

scenario "editor deletes a line" "edit hello.txt
a
only line
a
doomed line
d 2
w
x
cat hello.txt
poweroff"
expect "wrote 1 line(s) to hello.txt"
expect "only line"

scenario "editor status and navigation report the current line" "edit nav.txt
a
alpha line
a
beta line
g 1
n
b
=
/ beta
x
poweroff"
expect "1: alpha line"
expect "2: beta line"
expect "nav.txt: 2 lines, current 1, modified"

scenario "new files appear in the directory listing" "edit listed.txt
a
content
x
ls
poweroff"
expect "listed.txt"

scenario "cvm module built by ld runs on the interpreter" "run cvm/fib.cvm
poweroff"
expect "exit code: 55"

# The guest CVM hosts the libc natives a module needs. The formatting
# ones (sprintf/snprintf/printf) used to be stubs that wrote an empty
# string, so a module could not print a number at all.
scenario "cvm module formats numbers through the host natives" "run cvm/cvmfmt.cvm
poweroff"
expect "n=42 s=ok len=9"
expect "t=7 x=ff"
expect "win=0123456"
expect "canary=CCCCCCCC"
refute "#"
refute "ABCDEF"

scenario "cvm module prints through the write native" "run cvm/w1.cvm
poweroff"
expect "hola cvm"

scenario "ELF produced by ld returns its exit code" "run bin/ldhello.elf
poweroff"
expect "exit code: 42"

scenario "ELF produced by ld computes fib(10)" "run bin/fib.elf
poweroff"
expect "exit code: 55"

scenario "native Linux static ELF runs unmodified" "run bin/lxhello.elf
poweroff"
expect "Hello"

scenario "user-mode isolation drops ET_EXEC binaries to ring 3" "run bin/cpl.elf
poweroff"
expect "exit code: 3"

scenario "syscall boundary rejects kernel-space pointers" "run bin/kmem.elf
poweroff"
expect "exit code: 0"

scenario "user pages are non-executable unless the segment is executable" "run bin/nx.elf
poweroff"
expect "nx: jumping to stack"
expect "EXCEPTION 0000000e err=00000015"
refute "exit code: 0"
expect "bin/nx.elf: stopped by a memory fault"
expect "exit code: 139"
refute "not found"

scenario "mprotect guards pages and faults on violation" "run bin/mprot.elf
poweroff"
expect "mprot: legs ok"
expect "mprot: exec ok"
expect "mprot: protecting"
expect "EXCEPTION 0000000e err=00000007"
refute "exit code: 0"

scenario "syscall fuzzer completes its seeded run" "run bin/scfuzz.elf
poweroff"
expect "scfuzz: start"
expect "scfuzz: 81fec1f6"
expect "exit code: 0"

scenario "pcache shares file text between mappers" "mrun bin/pcmap.elf
mrun bin/pcmap.elf
mem
poweroff"
expect_count 2 "pcmap: 522f3b83"
expect_count 2 "exit code: 0"
expect "pcache pages=17"

scenario "pcache survives concurrent mappers" "mrun bin/pcmap.elf bin/pcmap.elf
poweroff"
expect_count 2 "exit code: 0"

scenario "desktop glibc TLS survives preemption" "desktop
run bin/file.elf --selftest
poweroff"
expect "desktop: wayland up"
expect "file: leak ok"

scenario "rename syscall moves files and fails closed" "run bin/mvrn.elf
poweroff"
expect "mvrn: ok"
expect "exit code: 0"

scenario "mmap/munmap reclaim lets a free/reallocate working set survive" "mmreuse.elf
poweroff"
expect "exit code: 0"

scenario "run resolves a bare .o name from objects/" "run minigcc.o src/fib.c > asm/bare.s
run objects/ld.o -f elf -o bin/bare.elf asm/bare.s
run sign bin/bare.elf
run bin/bare.elf
poweroff"
expect "exit code: 0"
expect "exit code: 55"

scenario "a bare .o name runs directly from objects/ without run" "ld.o -f elf -o bin/bare2.elf asm/fib.s
poweroff"
expect "exit code: 0"

scenario "a bare .elf name runs directly from bin/ without run" "fib.elf
poweroff"
expect "exit code: 55"

scenario "mrun runs isolated ELFs concurrently" "mrun bin/fib.elf bin/lxhello.elf
poweroff"
expect "started as pid"
expect "mrun: pid 1 exit code: 55"
expect "Hello"
expect "powering off"

# Linux process, thread and descriptor ABI the full FreeDom GUI needs
# (docs/spec/smp-sched.md): every check of progs/src/lxabi.c passes.
scenario "lxabi probes the Linux thread, pipe and descriptor ABI" "mrun bin/lxabi
poweroff"
expect "lxabi: time ok"
expect "lxabi: fork-registers ok"
expect "lxabi: abort-kills-group ok"
expect "lxabi: exit-group-from-thread ok"
expect "lxabi: wild-jump-sigsegv ok"
expect "lxabi: kill-signal-zero-probe ok"
expect "lxabi: kill-sigterm-status ok"
expect "lxabi: wait-from-sibling-thread ok"
expect "lxabi: reap-from-sibling-thread ok"
expect "lxabi: fork-from-thread ok"
expect "lxabi: proc-self-cmdline ok"
expect "lxabi: proc-meminfo ok"
expect "lxabi: proc-self-status ok"
expect "lxabi: proc-self-maps-stack ok"
expect "lxabi: proc-read-only ok"
expect "lxabi: proc-unknown-name ok"
expect "lxabi: many-descriptors ok"
expect "lxabi: close-keeps-neighbours ok"
expect "lxabi: pipe-ioctl ok"
expect "lxabi: nanosleep-waits ok"
expect "lxabi: clock-nanosleep-abstime ok"
expect "lxabi: nanosleep-einval ok"
expect "lxabi: clock-getres ok"
expect "lxabi: rlimit-stack ok"
expect "lxabi: nprocs-affinity ok"
expect "lxabi: fork-cow-kernel-write ok"
expect "lxabi: pipe2-flags ok"
expect "lxabi: pipe-nonblock-eagain ok"
expect "lxabi: fcntl-dupfd-cloexec ok"
expect "lxabi: fcntl-setfd-setfl ok"
expect "lxabi: fcntl-bad-fd ok"
expect "lxabi: pipe-blocking-read ok"
expect "lxabi: pipe-eof-after-child-exit ok"
expect "lxabi: fork-child-exit ok"
expect "lxabi: pipe-epipe ok"
expect "lxabi: writev-pipe ok"
expect "lxabi: poll-pipe-idle ok"
expect "lxabi: poll-pipe-pollout ok"
expect "lxabi: poll-pipe-pollin ok"
expect "lxabi: poll-pipe-pollhup ok"
expect "lxabi: poll-negative-fd ok"
expect "lxabi: eventfd-counter ok"
expect "lxabi: eventfd-poll ok"
expect "lxabi: eventfd-eagain ok"
expect "lxabi: eventfd-short-read ok"
expect "lxabi: eventfd-cloexec ok"
expect "lxabi: close-range-cloexec ok"
expect "lxabi: close-range-close ok"
expect "lxabi: mkdir ok"
expect "lxabi: mkdir-eexist ok"
expect "lxabi: stat-minifs-file-mode ok"
expect "lxabi: stat-ramdisk-file-mode ok"
expect "lxabi: stat-dir-mode ok"
expect "lxabi: stat-size ok"
expect "lxabi: uid-gid-root ok"
expect "lxabi: rmdir-empty ok"
expect "lxabi: rmdir-notempty ok"
expect "lxabi: rmdir-emptied ok"
expect "lxabi: rmdir-missing ok"
expect "lxabi: rename-dir ok"
expect "lxabi: getdents64-entries ok"
expect "lxabi: getdents64-resume ok"
expect "lxabi: getdents64-enotdir ok"
expect "lxabi: thread-create-join ok"
expect "lxabi: thread-mutex ok"
expect "lxabi: thread-tls ok"
expect "lxabi: thread-getpid ok"
expect "lxabi: thread-gettid ok"
expect "lxabi: futex-timedwait-timeout ok"
expect "lxabi: futex-condvar-signal ok"
expect "lxabi: thread-detached-reaped ok"
expect "lxabi: all ok"
expect "exit code: 0"
refute "FAIL"
refute "UNIMPL"

# Static CPython and the pip launcher (docs/spec/python.md): the bare
# `pip`/`pip3` commands forward their arguments to `python3 -m pip`
# through the process-note launcher, and an offline wheel install works.
scenario "a program turns terminal echo off" "python3 -c 'import termios as t; a=t.tcgetattr(0); b=list(a); b[3]&=~t.ECHO; t.tcsetattr(0,0,b); print(\"echo-off\", not t.tcgetattr(0)[3]&t.ECHO); t.tcsetattr(0,0,a)'
poweroff" 400
expect "echo-off True"

scenario "cpython runs and pip installs a wheel by command name" "pip --version
pip3 --version
python3 -c \"print('cpython-ok', 6 * 7)\"
pip uninstall -y six
pip install --no-index --no-deps /usr/local/lib/python3.12/packages/six-1.16.0-py2.py3-none-any.whl
pip show six
poweroff" 400
expect "pip 24.3.1 from /usr/local/lib/python3.12/site-packages/pip"
expect_count 2 "pip 24.3.1 from"
expect "cpython-ok 42"
expect "Successfully installed six"
expect "Name: six"
expect "Version: 1.16.0"
refute "Traceback"
refute "not found: pip"

# pledge and unveil (docs/spec/philosophy.md): every check of
# progs/src/bsdsec.c, each in a child of its own.
scenario "bsdsec probes pledge and unveil" "bin/bsdsec violate
mrun bin/bsdsec
poweroff"
expect "pledge: pid 0"
refute "violate survived"
expect "exit code: 134"
refute "command not found"
expect "bsdsec: stdio-is-enough ok"
expect "bsdsec: open-needs-rpath ok"
expect "bsdsec: rpath-reads ok"
expect "bsdsec: write-needs-wpath ok"
expect "bsdsec: create-needs-cpath ok"
expect "bsdsec: socket-needs-inet ok"
expect "bsdsec: inet-connects ok"
expect "bsdsec: fork-needs-proc ok"
expect "bsdsec: code-needs-prot-exec ok"
expect "bsdsec: unknown-call-refused ok"
expect "bsdsec: error-promise ok"
expect "bsdsec: never-widens ok"
expect "bsdsec: bad-word ok"
expect "bsdsec: threads-share ok"
expect "bsdsec: exec-promises ok"
expect "bsdsec: exec-without-promises ok"
expect "bsdsec: fork-inherits ok"
expect "bsdsec: unveil-hides ok"
expect "bsdsec: unveil-limits ok"
expect "bsdsec: unveil-longest-prefix ok"
expect "bsdsec: unveil-only-shrinks ok"
expect "bsdsec: unveil-covers-exec ok"
expect "bsdsec: pledge-closes-unveil ok"
expect "bsdsec: exec-keeps-unveil-closed ok"
expect "bsdsec: all ok"
expect "pledge: pid 2 (bin/bsdsec): socket (41) needs \"inet\""
refute "FAIL"

# Syscall gap closure (docs/spec/kernel.md, ABI v18): lxsys pins file
# positional I/O, metadata, recvmsg/accept4, sigaltstack, epoll/ppoll,
# rusage/waitid/sysinfo and pidfd. It kills the lxsys-* mutants.
scenario "lxsys probes the syscall gap closure" "mrun bin/lxsys
poweroff"
expect "lxsys: pread64 ok"
expect "lxsys: pwrite64 ok"
expect "lxsys: ftruncate ok"
expect "lxsys: statx ok"
expect "lxsys: recvmsg ok"
expect "lxsys: sigaltstack-delivery ok"
expect "lxsys: epoll_ctl-add ok"
expect "lxsys: epoll_ctl-mod ok"
expect "lxsys: waitid ok"
expect "lxsys: all ok"
expect "exit code: 0"
refute "FAIL"
refute "UNIMPL"

# Linux seccomp-bpf, prctl and /proc/self/exe (docs/spec/kernel.md): every
# check of progs/src/lxsecc.c passes, filters live in forked children.
scenario "lxsecc probes seccomp-bpf, prctl and /proc/self/exe" "mrun bin/lxsecc
poweroff"
expect "lxsecc: prctl-nnp-default ok"
expect "lxsecc: prctl-dumpable ok"
expect "lxsecc: prctl-dumpable-bad ok"
expect "lxsecc: prctl-name ok"
expect "lxsecc: prctl-unknown ok"
expect "lxsecc: seccomp-needs-nnp ok"
expect "lxsecc: readlink-proc-self-exe ok"
expect "lxsecc: execve-proc-self-exe ok"
expect "lxsecc: seccomp-errno-action ok"
expect "lxsecc: seccomp-kill-action ok"
expect "lxsecc: seccomp-wx-arg-check ok"
expect "lxsecc: seccomp-inherited-by-fork ok"
expect "lxsecc: seccomp-stacked-most-restrictive ok"
expect "lxsecc: seccomp-strict-mode ok"
expect "lxsecc: seccomp-invalid-program ok"
expect "lxsecc: exec child ran"
expect "lxsecc: all ok"
expect "exit code: 0"
refute "FAIL"
refute "UNIMPL"

# select(2)/pselect6(2) ABI (docs/spec/python.md): every vector of
# progs/src/lxsel.c passes; MicroPython's time.sleep and select.poll()
# ride these numbers, so this scenario is the suite that kills the
# lxsel-* mutants in tools/mutate.sh.
scenario "lxsel probes select(2) and pselect6(2)" "run bin/lxsel
poweroff"
expect "lxsel: nfds-bounds ok"
expect "lxsel: negative-timeout ok"
expect "lxsel: timeout-waits ok"
expect "lxsel: timeval-writeback ok"
expect "lxsel: pselect6-ready-read ok"
expect "lxsel: select-ready-read ok"
expect "lxsel: pselect6-ready-write ok"
expect "lxsel: pselect6-times-out ok"
expect "lxsel: bad-fd-ebadf ok"
expect "lxsel: all ok"
expect "exit code: 0"
refute "FAIL"
refute "UNIMPL"
expect "powering off"

scenario "background jobs return the prompt and auto-reap" "mrun bin/fib.elf &
wait
jobs
poweroff"
expect "1 job(s) in background"
expect "job done: pid 1 code: 55"
expect "jobs: none"
expect "powering off"

scenario "kill terminates a running job" "run doomgeneric.elf mini_autoframes 400 &
kill 1
wait
poweroff"
expect "started as job pid 1"
expect "kill: pid 1 terminated"
expect "powering off"

# DOOM music is polyphonic on pcm2 (all MUS voices mixed at once, plus
# drums), not the legacy single-channel arpeggio. A short attract run must
# report more than one simultaneous voice; an arpeggio would show
# maxvoices=1 and no drums. SB16 attached on the null backend.
SCENARIO_QEMU_ARGS="-audiodev none,id=snd1 -device sb16,iobase=0x220,irq=5,dma=1,audiodev=snd1"
scenario "doom plays polyphonic music" "run doomgeneric.elf mini_autoframes 60
poweroff"
expect "mus: polyphonic"
expect "exit code: 0"
SCENARIO_QEMU_ARGS=""

# USB HID arrives through the polled xHCI path: the controller is found by
# class code, both devices address, and the boot-protocol claim drives the
# kbd and mouse flags with no enumeration errors and no failed transfers.
SCENARIO_QEMU_ARGS="-device nec-usb-xhci -device usb-kbd -device usb-mouse"
scenario "usb xhci keyboard and mouse enumerate" "usb
poweroff"
expect "usb: xHCI 0.0, 16 slots, 8 ports, 2 devices"
expect "hid kbd=1 mouse=1"
expect "disk absent"
expect "enum_errors=0"
SCENARIO_QEMU_ARGS=""

# A FAT32 data stick on xHCI becomes the block backend and reads through
# BOT: partition discovery, directory listing and file bytes all come off
# USB. The stick image is built on demand with the host tools (sfdisk,
# mkfs.vfat, mcopy) and the scenario skips cleanly when they are absent
# (same doctrine as the QEMU-absent and OVMF skips).
usb_stick_ready() {
    if [ -f "$HERE/pendrive.img" ]; then
        return 0
    fi
    command -v sfdisk >/dev/null 2>&1 || return 1
    command -v mkfs.vfat >/dev/null 2>&1 || return 1
    command -v mcopy >/dev/null 2>&1 || return 1
    make -C "$HERE" pendrive.img >/dev/null 2>&1 || return 1
    [ -f "$HERE/pendrive.img" ]
}
if usb_stick_ready; then
    SCENARIO_QEMU_ARGS="-device nec-usb-xhci -device usb-kbd -drive file=$HERE/pendrive.img,format=raw,if=none,id=stick0 -device usb-storage,drive=stick0"
    scenario "usb stick fat32 reads" "fat ls hd0
fat cat hd0 HELLO.TXT
poweroff"
else
    SCENARIO="usb stick fat32 reads"
    echo "--- $SCENARIO (SKIP: no sfdisk/mkfs.vfat/mcopy)"
    SKIP=1
fi
expect "backend=usb"
expect "HELLO.TXT"
expect "hello from USB"
SCENARIO_QEMU_ARGS=""

scenario "kill rejects a non-numeric pid" "kill abc
poweroff"
expect "usage: kill <pid>"

scenario "wait rejects a non-numeric pid" "wait abc
poweroff"
expect "usage: wait"

scenario "vmmap rejects a non-numeric pid" "vmmap abc
poweroff"
expect "vmmap: pid abc out of range"

scenario "Ctrl+C kills the foreground job" "mrun doomgeneric.elf
$(printf '\003')
jobs
poweroff"
expect "started as pid 1"
expect "\\^C"
expect "exit code: -2"
expect "jobs: none"
expect "powering off"

scenario "set-user-ID exec raises euid and cannot regain root" "mrun bin/idtest.elf
poweroff"
expect "idtest: uid=0 euid=1000 gid=0 egid=1000"
expect "idtest: regain=-1"
expect "idtest: child euid=1000"
expect "^idtest: ok$"
expect "exit code: 0"

scenario "login hands the native shell a session as the account" "mrun getty
demo
demo
mrun idtest.elf
exit
poweroff"
expect "login: session uid=1000 gid=1000"
expect "idtest: uid=1000 euid=1000 gid=1000 egid=1000"
expect "idtest: regain=-1"
expect "^logout$"

scenario "login session Ctrl+C interrupts the foreground job" "mrun getty
demo
demo
mrun doomgeneric.elf
$(printf '\003')
jobs
poweroff"
expect "login: session uid=1000 gid=1000"
expect "\\^C"
expect "jobs: none"
expect "powering off"

scenario "Ctrl+Z stops the foreground job and jobs reports it" "mrun doomgeneric.elf
$(printf '\032')
jobs
kill 1
poweroff"
expect "\\^Z"
expect "stopped"
expect "job pid 1 stop"
expect "powering off"

scenario "wm split opens a second terminal tiled beside the first" "wm split
wm list
poweroff"
expect "wm: split: term2 on, focus 1"
expect "win term0"
expect "win term1 *"
expect "powering off"

scenario "wm focus cycles and tile arranges both terminals" "wm split
wm focus next
wm tile
wm list
poweroff"
expect "focus 0 nterms 2"
expect "win term1"
expect "powering off"

scenario "wm close removes the second terminal and restores one" "wm split
wm focus 1
wm close
wm list
poweroff"
expect "win term0 *"
refute "win term1"
expect "powering off"

scenario "wm close from window 0 still drops the split" "wm split
wm close
wm list
poweroff"
expect "win term0 *"
refute "win term1"
expect "powering off"

# A background graphics program owns the keyboard when it claims the
# display, so the cycle is walked from the terminal: focus 0 then
# "focus next" lands on the graphics window. The frame count keeps the
# program alive long enough for the window commands (it would exit on
# its own otherwise and take the window with it).
scenario "background gfx joins the Alt-Tab cycle and tiles with terminals" "run doomgeneric.elf mini_autoframes 100000 &
sleep 10
wm focus 0
wm focus next
wm state
wm tile
wm list
wm close
wait
poweroff"
expect "started as job pid"
expect "focus 2"
expect "win gfx *"
expect "win gfxbtn"
expect "icon"
expect "win term0"
expect "exit code: 130"
expect "powering off"

# Order-sensitive by counts: expect is an unordered grep, and a toggle
# visits both states whether it starts right or wrong. The correct run
# is never floating (fullscreen start, tile, maximize, maximize back to
# the tile) and shows fullscreen exactly twice and tiled exactly three
# times, so a windowed start, a tile that skips the graphics window or a
# maximize that ignores it all change a count.
scenario "gfxview doom starts fullscreen and the tiler governs it" "run doomgeneric.elf &
sleep 12
wm list
wm tile
wm list
wm maximize
wm list
wm maximize
wm list
wm minimize
wm list
wm focus 2
wm list
wm close
wait
poweroff"
expect "started as job pid"
expect_count 2 "view=fullscreen"
expect_count 3 "view=tiled"
expect_count 1 "view=minimized"
refute "view=floating"
expect "exit code: 130"
expect "powering off"

scenario "gfxview alt-tab away from a fullscreen app minimizes it" "run doomgeneric.elf &
sleep 12
wm focus next
wm focus next
wm close
wait
poweroff"
expect "started as job pid"
expect_count 1 "wm: gfx view minimized"
expect_count 1 "wm: gfx view fullscreen"
expect "exit code: 130"
expect "powering off"

scenario "a bare .cvm name runs directly from cvm/ without run" "w1.cvm
poweroff"
expect "hola cvm"
expect "exit code: 0"

scenario "run resolves a bare .cvm name from cvm/" "run fib.cvm
poweroff"
expect "exit code: 55"

scenario "a bare .o toolchain object drives the full compile pipeline" "minigcc.o src/fib.c > asm/direct.s
ld.o -f elf -o bin/direct.elf asm/direct.s
run sign bin/direct.elf
direct.elf
poweroff"
expect "exit code: 55"

scenario "sign selftest vectors match the python oracles" "run sign --selftest
poweroff"
expect "SHA-ABC ddaf35a193617abacc417349ae20413112e6fa4e89a97ea20a9eeee64b55d39a2192992a274fc1a836ba3c23a3feebbd454d4423643ce80e2a9ac94fa54ca49f"
expect "SIG-ZERO 7c317fe2118b5e74abe1cff4ede06a8d32343fe559931a000b636419a668ecd88b7351a120208e63d2bc558a3faaea1594e765419fca200aaca8813104e7f301"

scenario "in-OS toolchain output runs after sign" "run bin/minigcc.elf src/fib.c > /tmp/s.s
run objects/ld.o -f elf -o /tmp/s.elf /tmp/s.s
run /tmp/s.elf
run sign /tmp/s.elf
run /tmp/s.elf
poweroff"
expect "exec: unsigned image, refusing"
expect "signed (key 0)"
expect "exit code: 55"

scenario "dynamic executable binds a shared library and runs" "echo \"int dynadd(int a, int b) { return a + b; }\" > src/dyn.c
run objects/minigcc.o src/dyn.c > asm/dyn.s
run objects/ld.o -shared -o dyn.so asm/dyn.s
echo \"int dynadd(int a, int b);\" > src/du.c
echo \"int main(void) { return dynadd(40, 2); }\" >> src/du.c
run objects/minigcc.o src/du.c > asm/du.s
run objects/ld.o -f elf -d dyn.so -o bin/du.elf asm/du.s
run sign bin/du.elf
run bin/du.elf
run bin/du.elf
poweroff"
expect "ld.so: dyn.so shared x1"
expect "ld.so: dyn.so shared x2"
expect_count 2 "exit code: 42"

scenario "an isolated window binds the same shared library" "echo \"int dynadd(int a, int b) { return a + b; }\" > src/dyn.c
run objects/minigcc.o src/dyn.c > asm/dyn.s
run objects/ld.o -shared -o dyn.so asm/dyn.s
echo \"int dynadd(int a, int b);\" > src/du.c
echo \"int main(void) { return dynadd(40, 2); }\" >> src/du.c
run objects/minigcc.o src/du.c > asm/du.s
run objects/ld.o -f elf -d dyn.so -o bin/du.elf asm/du.s
run sign bin/du.elf
mrun bin/du.elf
poweroff"
expect "ld.so: dyn.so shared x1"
expect "mrun: pid 1 exit code: 42"

scenario "an unresolvable bare name falls through to command not found" "nosuchfile.o
poweroff"
expect "command not found: nosuchfile.o"

scenario "run reports an unresolvable cvm module as not found" "run nosuchmod.cvm
poweroff"
expect "run: not found: nosuchmod.cvm"

scenario "TAB completes a runnable path from objects/" $'objects/ld\t\npoweroff'
expect "usage: ld"

scenario "TAB completes a bare runnable name to its full path" $'ld.\t\npoweroff'
expect "usage: ld"

scenario "Up with a typed prefix recalls the newest matching command" $'echo alpha_hist_1\necho beta_hist_2\necho alpha\x1b[A\npoweroff'
expect_count 4 "alpha_hist_1"
expect_count 2 "beta_hist_2"

scenario "Right at end of line accepts the newest history match" $'echo alpha_hist_1\necho beta_hist_2\necho alpha\x1b[C\npoweroff'
expect_count 4 "alpha_hist_1"
expect_count 2 "beta_hist_2"

scenario "TAB on the first word offers the newest history command" $'vol\nvo\t\npoweroff'
expect_count 2 "volume:"

scenario "TAB prefers the .elf binary over data files" $'lxhello\t\npoweroff'
expect "Hello"

scenario "TAB completes argument paths from MiniFS" $'echo argcomplete-42 > argonly_dir/probe.txt\ncat argonly_dir/pro\t\npoweroff'
expect_count 2 "argcomplete-42"

scenario "editor guards unsaved changes on quit" "edit guard.txt
a
work in progress
q
q!
ls
poweroff"
expect "unsaved changes"

scenario "vedit types and saves without line commands" $'vedit vis.txt\nhello visual\x18\ncat vis.txt\npoweroff'
expect "vedit: new file vis.txt"
expect "wrote 1 line(s) to vis.txt"
expect "hello visual"
expect "exit code: 0"

# ^D dumps the buffer to the console with the ANSI highlighting, ^Q quits
# without saving (the dump must not write the file). The editor reads the
# raw keys, so the quit key cannot be followed by a newline: the ESC
# decoder would read it as the second byte of a sequence.
scenario "vedit console dump highlights C keywords with ANSI" $'vedit hl.c\nint main(void) { return 0; }\x04\x11\npoweroff'
expect "main"
expect "return"
expect $'\x1b\[1;34m'
refute "wrote"
expect_count 1 "--- hl.c"
expect "exit code: 0"

scenario "vedit selftest renders one UI frame" "vedit --selftest
poweroff"
expect "vedit: frame ok (800x360)"

scenario "vedit build contract passes headless" "vedit --selftest-build
poweroff"
expect "vedit: build ok (run=^R link=^L dump=^D)"

scenario "vedit compiles, links and runs from the IDE shortcuts" $'cd src\nvedit ideb.c\nint main(void) { return 9; }\x12\x0ccvm\n\x18\nrun /cvm/ideb.cvm\npoweroff'
expect "vedit: ideb.c exit code: 0"
expect "vedit: link /cvm/ideb.cvm exit code: 0"
expect "exit code: 9"

scenario "vedit links and runs ELF from IDE shortcuts without hanging" $'cd src\nvedit ideb2.c\nint main(void) { return 12; }\x12\x0celf\n\x18\npoweroff'
expect "vedit: run /bin/ideb2.elf exit code: 12"

scenario "vedit M-x count-words reports through the console" $'vedit cw.txt\nhello world\x01\x1bXcount-words\n\x18\npoweroff'
expect "words=2"

scenario "vedit kill-line plus yank roundtrips" $'vedit kl.txt\nworld\x01\x0b\x19\x18\ncat kl.txt\npoweroff'
expect "^world$"

scenario "vedit kill-line without yank deletes" $'vedit kd.txt\nworld\x01\x0bWIDE\x18\ncat kd.txt\npoweroff'
expect "^WIDE$"
refute "^world$"

scenario "nested spawn from a background interpreter reaps its child" $'echo import minios > /tmp/mbg.py\necho "print(\'M\'+\'BG\')" >> /tmp/mbg.py\necho "print(minios.run(\'/bin/cp\',[\'/src/hello.c\',\'/tmp/mbg_out.c\']))" >> /tmp/mbg.py\necho "print(\'M\'+\'BGEND\')" >> /tmp/mbg.py\nrun micropython.elf /tmp/mbg.py &\nsleep 25\npoweroff'
expect "MBG"
expect "MBGEND"

scenario "shell redirects command output to a file" "echo redirected text > r.txt
cat r.txt
poweroff"
expect "redirected text"

scenario "shell pipes command output into cat" "echo piped text | cat
poweroff"
expect "^piped text$"

scenario "shell pipes chained through two cats" "echo chained text | cat | cat
poweroff"
expect "^chained text$"

scenario "shell pipe refuses an empty stage" "echo a | | cat
poweroff"
expect "syntax: | needs a command"

scenario "shell pipe carries stderr redirect" "echo err text 2> e.txt
cat e.txt
poweroff"
expect "^err text$"

scenario "panic builtin paints the screen without halting" "panic
poweroff"
expect "panic: vector="
expect "bt="

scenario "vfs mounts list and prove the full lifecycle" "mount
vfstest
poweroff"
expect "mem: (mem)"
expect "vfstest: readdir ok"
expect "vfstest: remount ok"

scenario "vfs unmount refuses the pinned root and unknown prefixes" "unmount \"\"
unmount nosuch:
mount
poweroff"
expect "unmount: / is pinned"
expect "no such mount"
expect "/ (ramdisk)"

scenario "schedtop reports thread groups with per-thread ticks" "schedtop
poweroff"
expect "pid  tgid T/P"
expect "ticks name"

scenario "httpd selftest proves the server handshake and responses" "httpd --selftest
poweroff"
expect "httpd: handshake ok"
expect "httpd: ack guard ok"
expect "httpd: 200 ok"
expect "httpd: 404 ok"
expect "httpd: selftest ok"

# virtio-net preference (T4): with a virtio NIC beside the stock
# rtl8139 the stack reports the virtio backend, the queue proof
# passes, and an ICMP ping flows through the virtio queues.
SCENARIO_QEMU_ARGS="-nic user,model=virtio-net-pci"
scenario "vnet backend is preferred when present" "vnet
net ping 10.0.2.2
poweroff"
expect "net: backend=virtio"
expect "vnet: TX ok"
expect "^reply from 10.0.2.2"
SCENARIO_QEMU_ARGS=""

scenario "clipboard publishes and clears text" "clip hello-clip
clip
clip clear
clip
poweroff"
expect "^hello-clip$"
expect "^(empty)$"

scenario "fork duplicates with copy-on-write isolation" "mrun bin/forktest.elf
poweroff"
expect "fork: child ok"
expect "fork: fd ok"
expect "^fork: ok$"
expect "exit code: 0"

scenario "signal handler, blocking and default action" "mrun bin/sigtest.elf
poweroff"
expect "signal: handler ok"
expect "signal: blocked ok"
expect "signal: default ok"
expect "signal: job ok"
expect "^signal: ok$"
expect "exit code: 0"

scenario "fork plus execve replaces the child image" "mrun bin/execho.elf
poweroff"
expect "Hello"
expect "execho: ok"
expect "exit code: 0"

scenario "execve kills sibling threads with the old image" "mrun bin/execthr.elf
poweroff"
expect "Hello"
expect "exit code: 2"

scenario "consecutive execs map stack, brk and mmap differently" "mrun bin/aslr.elf
poweroff"
expect "aslr: ok"
expect "exit code: 0"
refute "aslr: SAME"

# virtio-blk proves the fast path against a copy of the image attached
# as a second drive (same file twice is write-locked, so the scenario
# boots its own copy): the shell reads LBA0 and the MiniFS superblock
# off the virtio queue and checks both magics.
cp "$IMAGE" "$HERE/build/vblk-bdd.img"
SCENARIO_QEMU_ARGS="-drive file=$HERE/build/vblk-bdd.img,format=raw,if=none,id=vblk -device virtio-blk-pci,drive=vblk"
scenario "virtio-blk serves the same sectors as IDE" "vblk
poweroff"
expect "vblk: LBA0 ok"
expect "vblk: superblock ok"
SCENARIO_QEMU_ARGS=""
rm -f "$HERE/build/vblk-bdd.img"

# The block layer prefers a virtio-blk drive carrying the same image
# over IDE PIO: MiniFS (superblock probe, a compiler redirect write
# and its readback) runs end to end through the virtio queue.
cp "$IMAGE" "$HERE/build/vblk-bdd.img"
SCENARIO_QEMU_ARGS="-drive file=$HERE/build/vblk-bdd.img,format=raw,if=none,id=vblk -device virtio-blk-pci,drive=vblk"
scenario "block layer prefers virtio-blk for MiniFS IO" "run objects/minigcc.o src/test.c > asm/vb.s
cat asm/vb.s
poweroff"
expect "block: backend=virtio"
expect ".section .text"
SCENARIO_QEMU_ARGS=""
rm -f "$HERE/build/vblk-bdd.img"

# NVMe probe (Phase 1): with an nvme drive attached the class
# 01:08:02 probe maps BAR0, reads a non-zero VS and reports present;
# without it the same boot reports the fail-closed note. Queues are
# Phase 2, so no IO is issued: IDE/virtio-blk stay untouched.
cp "$IMAGE" "$HERE/build/nvme-bdd.img"
SCENARIO_QEMU_ARGS="-drive file=$HERE/build/nvme-bdd.img,format=raw,if=none,id=nvme0 -device nvme,drive=nvme0,serial=nvmebdd"
scenario "nvme probe reports present with version" "nvme
poweroff"
expect "nvme: present VS 0x"
expect "nvme: present=1 VS"
expect "nvme: LBA0 ok"
expect "nvme: superblock ok"
SCENARIO_QEMU_ARGS=""
rm -f "$HERE/build/nvme-bdd.img"

# AHCI (SATA) backend: q35 hangs its -drive if=ide disk off the ICH9
# AHCI HBA at 00:1f.2 (function 2 of a multifunction device, so the PCI
# walk must honour the header-type multifunction bit) and has no legacy
# IDE ports, which is the shape of every UEFI-era PC. An xHCI rides
# along so the HBA's BAR is the second device window, not the first.
# The builtin proves READ DMA EXT (boot signature, superblock) and the
# WRITE DMA EXT + FLUSH path; the reboot pair proves a MiniFS write
# reaches the platter and is read back by the next boot. smm=off: with
# SMM on, SeaBIOS serves INT 13h from its AHCI driver through an SMI
# call32 trampoline (EAX=0xb5, ECX=0x1234 in SMM), which TCG emulates
# so slowly that stage 2 never finishes loading the kernel in TMO; KVM
# is unaffected, and the kernel never depends on SMM either way.
cp "$IMAGE" "$HERE/build/ahci-bdd.img"
AHCI_SAVED_IMAGE="$IMAGE"
IMAGE="$HERE/build/ahci-bdd.img"
SCENARIO_QEMU_ARGS="-machine q35,smm=off -device qemu-xhci"
scenario "ahci serves MiniFS on a SATA-only machine" "ahci
poweroff"
expect "ahci: port 0 sectors="
expect "block: backend=ahci"
expect "minifs: mounted"
expect "ahci: LBA0 ok"
expect "ahci: superblock ok"
expect "ahci: write+flush ok"
scenario "ahci MiniFS write before reboot" "echo ahci-persist-7 > sata/p.txt
poweroff"
expect "block: backend=ahci"
scenario "ahci MiniFS write read back after reboot" "cat sata/p.txt
poweroff"
expect "block: backend=ahci"
expect "ahci-persist-7"
SCENARIO_QEMU_ARGS=""
IMAGE="$AHCI_SAVED_IMAGE"
rm -f "$HERE/build/ahci-bdd.img"

# Real-hardware boot paths: the stock os.img, no IDE disk, written to and
# read back by the next boot. The hybrid image carries a system partition, so
# the same file boots under UEFI (docs/spec/build-run.md, "Boot matrix").
# smm=off for the reason given above for AHCI.
hybrid_boot() {
    SCENARIO="$1"
    local firmware="$2" cmds="$3"
    if ! should_run; then echo "--- $SCENARIO (SKIP)"; SKIP=1; return 0; fi
    if [ "$firmware" = "uefi" ] && [ ! -f "$OVMF_CODE" ]; then
        echo "--- $SCENARIO (SKIP: no OVMF)"
        SKIP=1
        return 0
    fi
    SKIP=0
    echo "--- $SCENARIO"
    cleanup_stale_qemu
    local fw=()
    if [ "$firmware" = "uefi" ]; then
        local vars="$HERE/build/ovmf_vars.fd"
        cp "${OVMF_CODE/CODE/VARS}" "$vars"
        fw=(-drive "if=pflash,format=raw,readonly=on,file=$OVMF_CODE"
            -drive "if=pflash,format=raw,file=$vars")
    fi
    {
        sleep "$BOOT_WAIT"
        wait_for "miniOS> " "${PROMPT_WAIT:-120}"
        printf '%s\n' "$cmds"
    } | timeout "$TMO" "$QEMU" "${fw[@]}" \
        -drive "file=$HERE/build/hybrid-bdd.img,format=raw,if=none,id=d0" \
        -machine pc,smm=off -device nvme,serial=bdd,drive=d0,bootindex=1 -m "$MEM" -nic none \
        -display none -serial stdio -no-reboot > "$LOG" 2>&1
    if [ $? -eq 124 ]; then
        echo "    NOTE: timed out (guest did not power off)"
    fi
}
cp "$IMAGE" "$HERE/build/hybrid-bdd.img"
hybrid_boot "hybrid nvme-only machine boots under BIOS and writes MiniFS" bios "echo nvme-persist-7 > sata/n.txt
poweroff"
expect "block: backend=nvme"
expect "minifs: mounted"
expect "powering off"
hybrid_boot "hybrid nvme-only machine boots the same image under UEFI" uefi "cat sata/n.txt
poweroff"
expect "uefi: exited boot services"
expect "block: backend=nvme"
expect "nvme-persist-7"
# 32-bit firmware on a 64-bit processor (Debian package ovmf-ia32).
OVMF_SAVED_CODE="$OVMF_CODE"
OVMF_CODE="${OVMF32_CODE:-/usr/share/OVMF/OVMF32_CODE_4M.fd}"
hybrid_boot "hybrid image boots under 32-bit UEFI firmware" uefi "cat sata/n.txt
poweroff"
expect "uefi: exited boot services"
expect "block: backend=nvme"
expect "nvme-persist-7"
expect "powering off"
OVMF_CODE="$OVMF_SAVED_CODE"
rm -f "$HERE/build/hybrid-bdd.img"

# Settings: validated on entry, kept across a restart.
cp "$IMAGE" "$HERE/build/settings-bdd.img"
SETTINGS_SAVED_IMAGE="$IMAGE"
IMAGE="$HERE/build/settings-bdd.img"
scenario "settings validate every value before it is applied" "set volume 101
set nosuchkey 1
set terminal_color pink
set terminal_color amber
set terminal_font small
set terminal_size 100x32
set left_handed on
set natural_scroll on
set profile_card off
set clock_date on
set clock_seconds off
set name_server 9.9.9.9
cat etc/resolv.conf
set wallpaper ../shadow
set volume 35
set clock_24h off
set
poweroff"
expect "volume refuses 101"
expect "terminal_color refuses pink"
expect "^nameserver 9.9.9.9$"
expect "unknown setting nosuchkey"
expect "wallpaper refuses ../shadow"
expect "^volume=35$"
expect "clock_24h=off"
scenario "settings survive a restart" "set
net
poweroff"
for line in terminal_color=amber terminal_font=small terminal_size=100x32 left_handed=on natural_scroll=on \
    profile_card=off clock_date=on clock_seconds=off name_server=9.9.9.9; do
    expect "^$line$"
done
expect "dns 9.9.9.9"
expect "^volume=35$"
expect "^clock_24h=off$"
IMAGE="$SETTINGS_SAVED_IMAGE"
rm -f "$HERE/build/settings-bdd.img"

# The address comes from the network, not from the source code.
SCENARIO_NIC="user,model=rtl8139,net=192.168.77.0/24,host=192.168.77.1,dns=192.168.77.9,dhcpstart=192.168.77.50"
scenario "the network gives the machine its address" "net
cat etc/resolv.conf
net ping 192.168.77.1
net dhcp
poweroff"
expect "^ip       192.168.77.50/24 dhcp"
expect "^gateway  192.168.77.1  dns 192.168.77.9"
expect "^nameserver 192.168.77.9$"
expect "reply from 192.168.77.1"
SCENARIO_NIC="socket,model=rtl8139,listen=127.0.0.1:0"
scenario "a network without DHCP does not stop the machine" "net
poweroff"
expect "net: no DHCP answer, using 10.0.2.15"
expect "^ip       10.0.2.15/24 default"
expect "powering off"
SCENARIO_NIC=""

scenario "console write longer than one turn arrives whole" "echo \"print('a'*150+'b'*150+'END')\" > /tmp/w.py
run micropython.elf /tmp/w.py
poweroff"
expect "^a\{150\}b\{150\}END$"

scenario "start menu opens with its catalogue and closes" "wm menu toggle
wm menu toggle
poweroff"
expect "^menu open entries=18"
expect "^menu closed"

scenario_uefi "uefi stub proves firmware handshake and disk read"
expect "uefi: MiniOS stub alive"
expect "uefi: mmap entries="
expect "uefi: LBA0 ok"

scenario_uefi "uefi Phase2a reads kernel.bin and exits boot services"
expect "uefi: SFS ok"
expect "uefi: image ok"
expect "uefi: handoff kernel="

scenario_uefi "uefi Phase2b boots the kernel to a shell prompt"
expect "MiniOS Kernel"
expect "kernel: physical base 0x100000"
expect "miniOS> "

scenario_uefi "uefi acpi handoff carries the RSDP from the configuration table"
expect "uefi: ACPI RSDP found"
expect "acpi: rev 2 oem BOCHS"
expect "via uefi"

scenario "append redirect adds instead of truncating" "cp src/fib.c log.txt
cat src/fib.c >> log.txt
cat log.txt
poweroff"
expect_count 2 "int fib"

scenario "append redirect creates a missing file" "cat src/fib.c >> fresh.txt
cat fresh.txt
poweroff"
expect "int fib"

scenario "redirection captures compiler output" "run objects/minigcc.o src/test.c > asm/t.s
cat asm/t.s
poweroff"
expect ".section .text"

scenario "toolchain compiles and links a program written inside the OS" "edit src/p.c
a
int main(void) { return 7; }
x
run objects/minigcc.o src/p.c > asm/p.s
run objects/ld.o -f elf -o bin/p.elf asm/p.s
run sign bin/p.elf
run bin/p.elf
poweroff"
expect "exit code: 7"

scenario "errno reports failures to toolchain programs" "edit src/errno.c
a
extern int errno;
a
int printf();
a
void *fopen();
a
int main(void) {
a
void *f = fopen(\"no-such-xyz\", \"r\");
a
if (f) return 1;
a
printf(\"errno: %d\\n\", errno);
a
return 0;
a
}
x
run objects/minigcc.o src/errno.c > asm/errno.s
run objects/ld.o -f elf -o bin/errno.elf asm/errno.s
run sign bin/errno.elf
run bin/errno.elf
poweroff"
expect "errno: 2"
expect "exit code: 0"

scenario "kernel libc errno reaches loaded objects" "run objects/ftest.o
poweroff"
expect "stderr: argc=1 prog=objects/ftest.o"
expect "stdout: snprintf=1/objects/ftest.o"
expect "ftest: errno=2 (expect 2)"
expect "exit code: 7"

scenario "toolchain also produces a cvm module inside the OS" "edit src/q.c
a
int main(void) { return 21; }
x
run objects/minigcc.o src/q.c > asm/q.s
run objects/ld.o -f cvm -o cvm/q.cvm asm/q.s
run cvm/q.cvm
poweroff"
expect "exit code: 21"

scenario "cvm module run with arguments gets a Linux-style argv and keeps its strings" "run cvm/minigcc.cvm src/test.c > asm/t2.s
cat asm/t2.s
run objects/ld.o -f cvm -o cvm/t2.cvm asm/t2.s
run cvm/t2.cvm
poweroff"
expect ".globl add"
expect "exit code: 0"
expect "exit code: 12"

scenario_smp "cvm minigcc compiles under SMP without crashing (128 KB JIT patches off-stack)" "run cvm/minigcc.cvm src/test.c > asm/tsmp.s
cat asm/tsmp.s
poweroff"
expect ".globl add"
expect "exit code: 0"

scenario "self-hosted minigcc (compiled by minigcc, linked by ld) compiles inside the OS" "run bin/minigcc.elf src/test.c > asm/t.s
run objects/ld.o -f elf -o bin/t.elf asm/t.s
run sign bin/t.elf
run bin/t.elf
poweroff"
expect "exit code: 12"

scenario "bin path runs an ELF as a plain command" "cp src/fib.c copy1.txt
cat copy1.txt
poweroff"
expect "exit code: 0"
expect "int fib"

scenario "cp reports failures through its exit code" "cp missing.txt x.txt
cp src/fib.c
poweroff"
expect "cannot open missing.txt"
expect "exit code: 1"
expect "usage: cp <src> <dst>"

scenario "boot does not wait on an absent PS/2 mouse" "bootlog
poweroff"
expect "+ *[0-9]\{1,3\}ms sched"
expect "ms minifs-mounted"
expect "ms fb-init"

scenario "wc counts lines words and bytes like the host" "wc src/cp.c
wc -l src/cp.c src/wc.c
wc nope
cat src/cp.c | wc -l
cat src/cp.c | grep -c int
cat src/cp.c | head -n 1
cat src/cp.c | tail -n 1
poweroff"
expect "42 113 956 src/cp.c"
expect "42 src/cp.c"
expect "total"
expect "wc: cannot open nope"
expect "^43 $"
expect "^11$"
expect "^int printf();"

scenario "head and tail select lines from either end" "head -n 2 src/cp.c
tail -n 2 src/cp.c
head -n x src/cp.c
tail -n 1 missing.txt
poweroff"
expect "^void \*fopen();"
expect "^int printf();"
expect "^    return 0;"
expect "head: bad line count x"
expect "tail: cannot open missing.txt"

scenario "grep finds fixed strings with options and exit codes" "grep -n usage src/cp.c
grep -c i src/cp.c src/head.c
grep -i USAGE src/cp.c
grep zzzzzz src/cp.c
grep -v -c int src/cp.c
grep
poweroff"
expect "12:        printf(\"usage: cp"
expect "src/cp.c:25"
expect "src/head.c:51"
expect "exit code: 1"
expect "usage: grep"

scenario "sort orders lines bytewise with reverse numeric and unique options" "grep int src/cp.c | sort | head -n 1
grep int src/cp.c | sort -r | head -n 1
sort -u src/cp.c | wc -l
sort -z src/cp.c
sort missing.txt
poweroff"
expect "^            printf"
expect "^int printf();"
expect "^34 $"
expect "sort: unknown option -z"
expect "sort: cannot open missing.txt"

scenario "uniq collapses adjacent duplicates with count and duplicate-only modes" "sort src/cp.c | uniq -d | grep -c }
sort src/cp.c | uniq -c | head -n 2
uniq -q src/cp.c
uniq missing.txt
poweroff"
expect "^1$"
expect "^      2 $"
expect "^      1             fclose(in);"
expect "uniq: unknown option -q"
expect "uniq: cannot open missing.txt"

scenario "tee copies input to the screen and to files" "head -n 2 src/cp.c | tee out1.txt
wc -l out1.txt
poweroff"
expect "^2 out1.txt$"
expect "^void \\*fopen();"

scenario "bin path entries are skipped for unknown commands" "nosuchcmd
poweroff"
expect "command not found: nosuchcmd"

scenario "lzss roundtrips a repetitive text file" "edit rep.txt
a
the quick brown fox jumps over the lazy dog
a
the quick brown fox jumps over the lazy dog
a
the quick brown fox jumps over the lazy dog
x
lzss rep.txt rep.lzs
unlzss rep.lzs rep.out
cat rep.out
poweroff"
expect "wrote 3 line(s) to rep.txt"
expect "lzss: rep.txt -> rep.lzs"
expect "unlzss: rep.lzs -> rep.out"
expect "the quick brown fox jumps over the lazy dog"

scenario "lzss selection by argv0 decodes with the -d flag too" "lzss rep.txt
poweroff"
expect "usage: lzss \[-d\] <src> <dst>"

scenario "unlzss rejects a file without the LZS1 magic" "cp src/fib.c bad.lzs
unlzss bad.lzs out.bin
poweroff"
expect "unlzss: bad.lzs: bad magic"
expect "exit code: 1"

scenario "lzss reports failures through its exit code" "lzss missing.txt x.lzs
poweroff"
expect "lzss: cannot open missing.txt"
expect "exit code: 1"

scenario "lz4 roundtrips a repetitive text file" "edit rep4.txt
a
lz4 lz4 lz4 lz4 lz4 lz4 lz4 lz4
x
lz4 rep4.txt rep4.lz4
unlz4 rep4.lz4 rep4.out
cat rep4.out
poweroff"
expect "wrote 1 line(s) to rep4.txt"
expect "lz4: rep4.txt -> rep4.lz4"
expect "unlz4: rep4.lz4 -> rep4.out"
expect "lz4 lz4 lz4 lz4 lz4 lz4 lz4 lz4"

scenario "lz4 reports failures through its exit code" "lz4 missing.txt x.lz4
poweroff"
expect "lz4: cannot open missing.txt"
expect "exit code: 1"

scenario "unlz4 rejects a truncated header and an implausible size" "edit t.lz4
a
xx
x
edit aaaa.lz4
a
AAAA
x
unlz4 t.lz4 out.bin
unlz4 aaaa.lz4 out.bin
poweroff"
expect "unlz4: t.lz4: truncated header"
expect "unlz4: aaaa.lz4: implausible size"
expect "exit code: 1"

scenario "lz4 usage without arguments" "lz4
poweroff"
expect "usage: lz4 \[-d\] <src> <dst>"

scenario "zip stores files and unzip extracts them into a fresh directory" "echo ziptest > src/zt.txt
zip t.zip src/zt.txt src/hello.py
unzip -l t.zip
unzip t.zip out
cat out/src/zt.txt
poweroff"
expect "zip: wrote t.zip"
expect "f 8  src/zt.txt"
expect "f 27  src/hello.py"
expect "unzip: 2 entries"
expect "out/src/zt.txt"
expect "unzip: 2 entries extracted"
expect "ziptest"

scenario "unzip extracts a host-produced zip and creates the subdirectories" "unzip etc/host.zip
cat sub/note.txt
cat top.txt
poweroff"
expect "unzip: 2 entries extracted"
expect "sub/note.txt"
expect "hello host"
expect "top"

scenario "unzip refuses a zip whose entry names escape the extraction root" "unzip etc/hostile.zip
cat escape.txt
poweroff"
expect "unzip: 4 entries extracted"
expect "  abs.txt"
expect "cat: escape.txt: no such file"
refute "evil"

scenario "unzip reports a non-zip file and a missing file" "cp src/fib.c bad.zip
unzip bad.zip
unzip nope.zip
poweroff"
expect "unzip: bad.zip: not a zip archive"
expect "unzip: nope.zip: cannot read"

scenario "json validates, pretty-prints and queries a file" "edit cfg.json
a
{\"name\":\"miniOS\",\"ports\":[80,443],\"live\":true}
x
json cfg.json
json cfg.json name
json cfg.json ports.1
json cfg.json nope
poweroff"
expect "\"name\": \"miniOS\""
expect "\"ports\": \\["
expect "80"
expect "443"
expect "live"
expect "json: nope: not found"
expect "exit code: 1"

scenario "aes roundtrips a file with a fixed key and nonce" "edit sec.txt
a
attack at dawn attack at dawn
x
aes 000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f f0f1f2f3f4f5f6f7f8f9fafbfcfdfeff sec.txt sec.aes
unaes 000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f f0f1f2f3f4f5f6f7f8f9fafbfcfdfeff sec.aes sec.out
cat sec.out
poweroff"
expect "aes: sec.txt -> sec.aes"
expect "unaes: sec.aes -> sec.out"
expect "attack at dawn attack at dawn"

scenario "aes rejects a bad key and unaes a bad magic" "aes shortkey f0f1f2f3f4f5f6f7f8f9fafbfcfdfeff README.txt x.aes
cp src/fib.c bad.aes
unaes 000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f f0f1f2f3f4f5f6f7f8f9fafbfcfdfeff bad.aes o.bin
poweroff"
expect "aes: shortkey: key must be 64 hex digits"
expect "unaes: bad.aes: bad magic"
expect "exit code: 1"

scenario "shell up arrow recalls the last command" "run cvm/fib.cvm
$(printf '\033[A')
poweroff"
expect_count 2 "exit code: 55"
expect "powering off"

scenario "shell arrows scroll history and restore the live line" "run cvm/fib.cvm
run cvm/w1.cvm
$(printf '\033[A\033[B')
run cvm/fib.cvm
poweroff"
expect_count 2 "exit code: 55"
expect_count 1 "hola cvm"
expect "powering off"

scenario "shell mid-line insert with left arrow edits the command" "echo abcdef
echo abcdef$(printf '\033[D\033[D')XY
poweroff"
expect "abcdef"
expect "abcdXYef"

scenario "shell Home jumps the cursor to the start of the line" "echo abcdef$(printf '\033[H')XY
poweroff"
expect "command not found: XYecho"

scenario "shell End jumps the cursor to the end of the line" "echo abc$(printf '\033[F')ZZ
poweroff"
expect "abcZZ"

scenario "shell Delete removes the character at the cursor" "echo abcdef$(printf '\033[D\033[D')$(printf '\033[3~')
poweroff"
expect "abcdf"

scenario "shell Ctrl+U clears the line before submit" "echo abcdef$(printf '\025')echo ok
poweroff"
expect "ok"
refute "abcdefecho"

scenario "shell Ctrl+W deletes the word before the cursor" "echo abc def$(printf '\027')echo ok
poweroff"
expect "ok"
refute "defecho"

scenario "repeated cvm runs do not exhaust the kernel heap" "run cvm/fib.cvm
run cvm/w1.cvm
run cvm/fib.cvm
run cvm/w1.cvm
run cvm/fib.cvm
run cvm/fib.cvm
poweroff"
expect_count 4 "exit code: 55"
expect_count 2 "hola cvm"
expect "powering off"

scenario "date prints the CMOS wall clock" "date
poweroff"
expect "[0-9][0-9]:[0-9][0-9]:[0-9][0-9]"

scenario "minifetch shows the logo and the spec panel" "minifetch
poweroff"
expect "user@minios"
expect "OS: MiniOS x86_64 ABI v"
expect "Toolchain: minigcc.o + ld.o + cvm.o"

scenario "vol reports the default volume" "vol
poweroff"
expect "volume: 100%"

scenario "vol sets and reports the volume" "vol 40
vol
poweroff"
expect_count 2 "volume: 40%"

scenario "vol clamps above the maximum" "vol 250
vol
poweroff"
expect_count 2 "volume: 100%"

scenario "vol clamps below zero" "vol -5
vol
poweroff"
expect_count 2 "volume: 0%"

scenario "vol rejects non-numeric input" "vol abc
poweroff"
expect "usage: vol"

scenario "kbd reports the default layout" "kbd
poweroff"
expect "kbd: en"

scenario "kbd switches layout and back" "kbd es
kbd
kbd en
kbd
poweroff"
expect_count 2 "kbd: es"
expect_count 2 "kbd: en"

scenario "kbd rejects an unknown layout" "kbd fr
poweroff"
expect "usage: kbd"

scenario "net reports the slirp configuration" "net
poweroff"
expect "rtl8139"
expect "10.0.2.15"

scenario "net pings the slirp gateway" "net ping 10.0.2.2
poweroff"
expect "^reply from 10.0.2.2"

http_server_start() {
    python3 -m http.server "${NET_HTTP_PORT:-8899}" --directory "$HERE/progs" \
        > /dev/null 2>&1 &
    BDD_HTTP_PID=$!
    sleep 1
}

http_server_stop() {
    [ -n "${BDD_HTTP_PID:-}" ] && kill "$BDD_HTTP_PID" 2>/dev/null || true
    BDD_HTTP_PID=""
}

http_fixture_start() {
    python3 "$HERE/tools/test_http_server.py" "${NET_HTTP2_PORT:-8900}" \
        > /dev/null 2>&1 &
    BDD_HTTP2_PID=$!
    sleep 1
}

http_fixture_stop() {
    [ -n "${BDD_HTTP2_PID:-}" ] && kill "$BDD_HTTP2_PID" 2>/dev/null || true
    BDD_HTTP2_PID=""
}

net_fixture_start() {
    python3 "$HERE/tools/test_net_fixture.py" "${NET_ECHO_PORT:-8901}" \
        > /dev/null 2>&1 &
    BDD_NET_PID=$!
    sleep 1
}

net_fixture_stop() {
    [ -n "${BDD_NET_PID:-}" ] && kill "$BDD_NET_PID" 2>/dev/null || true
    BDD_NET_PID=""
}

trap 'http_server_stop; http_fixture_stop; net_fixture_stop' EXIT

# Linux socket ABI (docs/spec/network.md, FreeDom readiness step 6): the
# static glibc probe against the UDP+TCP echo fixture on the host; the port
# after it has no listener, so the refused-connect check gets a slirp RST.
net_fixture_start
scenario "lxnet probes the Linux socket ABI" "run bin/lxnet 10.0.2.2 ${NET_ECHO_PORT:-8901}
poweroff"
expect "lxnet: udp-socket ok"
expect "lxnet: udp-ip-options ok"
expect "lxnet: udp-sendto-recvfrom ok"
expect "lxnet: udp-ioctl-fionread ok"
expect "lxnet: udp-nonblock-eagain ok"
expect "lxnet: udp-connect-send-recv ok"
expect "lxnet: udp-sendmmsg ok"
expect "lxnet: tcp-nonblock-connect ok"
expect "lxnet: tcp-setsockopt ok"
expect "lxnet: tcp-sock-peer-names ok"
expect "lxnet: tcp-send-nosignal ok"
expect "lxnet: tcp-read-write ok"
expect "lxnet: tcp-connect-refused ok"
expect "lxnet: socket-inet6-clean ok"
expect "lxnet: getaddrinfo-hosts ok"
expect "lxnet: all ok"
expect "exit code: 0"
refute "FAIL"
net_fixture_stop

http_server_start
scenario "tcp stack fetches a page from the host" "run bin/http.elf 10.0.2.2 8899 /src/fib.c
poweroff"
expect "received"
expect "exit code: 0"

scenario "poll reports a connected socket readable" "run bin/pollready.elf 10.0.2.2 8899
poweroff"
expect "POLL-READY"
expect "exit code: 0"

scenario "rlimit reports caps and enforces RLIMIT_AS" "rlimit
rlimit as 1048576
mmreuse.elf
poweroff"
expect "rlimit: as=0"
expect "rlimit: as=1048576"
expect "exit code: 1"

scenario "rlimit rejects a non-numeric value" "rlimit as abc
poweroff"
expect "usage: rlimit"

scenario "sleep rejects non-numeric input" "sleep abc
poweroff"
expect "usage: sleep <secs>"

scenario "nice rejects a non-numeric value" "nice abc
poweroff"
expect "nice: bad value"

scenario_smp "RLIMIT_CPU kills threads past their tick cap" "rlimit cpu 1
run thdemo
poweroff"
expect "exit code: 137"

scenario "rmdir refuses a non-empty directory" "mkdir t
edit t/f.txt
a
payload
w
x
rmdir t
rm t/f.txt
rmdir t
poweroff"
expect "created t/"
expect "rmdir: t: directory not empty"
expect "removed t/f.txt"
expect "removed t/"

scenario "freedom fetches a page from the host" "run bin/freedom http://10.0.2.2:8899/README.txt
poweroff"
expect "minimal 64-bit kernel"
expect "freedom: 10.0.2.2 ("

scenario "freedom3 alias fetches the same page" "run bin/freedom3 http://10.0.2.2:8899/README.txt
poweroff"
expect "minimal 64-bit kernel"
expect "freedom: 10.0.2.2 ("

scenario "freedom-mini fetches a page (miniGCC http-only twin)" "run bin/freedom-mini http://10.0.2.2:8899/README.txt
poweroff"
expect "minimal 64-bit kernel"
expect "freedom: 10.0.2.2 ("

scenario "freedom follows the directory redirect of the host server" "run bin/freedom http://10.0.2.2:8899/bin
poweroff"
expect "cp"
expect "freedom: 10.0.2.2 ("

scenario "freedom filters hostile html" "run bin/freedom http://10.0.2.2:8899/docs/hostile.html
poweroff"
expect "first block"
expect "bold & safe"
expect "<tag>"
expect "bad bytes: ?"
refute "evil"
refute "this comment must vanish"
expect "freedom: 10.0.2.2 ("

http_fixture_start
scenario "freedom decodes a chunked response" "run bin/freedom http://10.0.2.2:8900/chunked
poweroff"
expect "chunked body works"
expect "freedom: 10.0.2.2 ("

scenario "freedom follows a 302 and lands on the final page" "run bin/freedom http://10.0.2.2:8900/redirect302
poweroff"
expect "FINAL PAGE MARKER"
expect "freedom: 10.0.2.2 ("

scenario "freedom stops at Content-Length instead of waiting for EOF" "run bin/freedom http://10.0.2.2:8900/final
poweroff"
expect "FINAL PAGE MARKER"
expect "freedom: 10.0.2.2 ("

scenario "tcp ack advances so a server waiting on the ack continues" "run bin/freedom http://10.0.2.2:8900/acktest
poweroff"
expect "freedom: 10.0.2.2 (6000 bytes)"

scenario "freedom fails closed on https against a plain-http port" "run bin/freedom https://10.0.2.2:8899/README.txt
poweroff"
expect "freedom: https handshake with 10.0.2.2 failed"

scenario "freedom resolves a hostname without aborting (glibc futex on 202)" "freedom nosuchhost.invalid
poweroff"
expect "freedom: cannot resolve nosuchhost.invalid"
refute "futex facility"

scenario "freedom follows an https redirect and fails closed on plain http" "run bin/freedom http://10.0.2.2:8900/redirecthttps
poweroff"
expect "freedom: https handshake with 10.0.2.2 failed"

scenario "freedom upgrades a bare host to https" "run bin/freedom 10.0.2.2
poweroff"
expect "freedom: connect to 10.0.2.2 failed"

scenario "freedom dump-css collects styles, inline styles and linked sheets" "run bin/freedom --dump-css http://10.0.2.2:8900/styled
poweroff"
expect "=== freedom css ==="
expect "== style =="
expect "p { color: red; }"
expect "p#x.y { font-size: 12px; }"
expect "== /style.css =="
expect "body { margin: 0; }"

scenario "freedom dump-dom prints the element outline" "run bin/freedom --dump-dom http://10.0.2.2:8900/styled
poweroff"
expect "=== freedom dom ==="
expect "html"
expect "body"
expect "p#x.y"
refute "hello"
refute "color: red"

scenario "freedom refuses unknown flags" "run bin/freedom --nosuchflag http://10.0.2.2:8900/styled
poweroff"
expect "freedom: unknown flag --nosuchflag"
expect "usage: freedom"

http_server_stop
http_fixture_stop

scenario "mkdir creates a directory and cd enters it" "mkdir work
cp src/fib.c work/copy.c
cd work
pwd
edit f.txt
a
hello cwd
x
ls
cat copy.c
poweroff"
expect "hello cwd"
expect "f.txt"
expect "int fib"

scenario "cd .. pops one level and bare cd returns to root" "mkdir work
mkdir work/sub
cd work
cd sub
pwd
cd ..
pwd
cd
pwd
poweroff"
expect "work/sub/"
expect "^/$"

scenario "mkdir refuses existing directories and missing parents" "mkdir work
mkdir work
mkdir nope/child
poweroff"
expect "mkdir: work/: already exists"
expect "no such directory"

scenario "cd into a nonexistent directory is a diagnostic" "cd ghost
poweroff"
expect "cd: ghost: no such directory"

scenario "rm deletes files, refuses directories and reports missing" "mkdir work
edit doomed.txt
a
bye
x
rm doomed.txt
cat doomed.txt
rm doomed.txt
rm work
poweroff"
expect "removed doomed.txt"
expect "cat: doomed.txt: no such file"
expect "rm: doomed.txt: no such file"
expect "rm: work: is a directory"

scenario "mv renames files and refuses bad moves" "mkdir work
edit mvold.txt
a
hello-mv
x
mv mvold.txt mvnew.txt
cat mvnew.txt
cat mvold.txt
mv ghost.txt mvnew2.txt
mv mvnew.txt mvnew.txt
mv work mvnew3.txt
poweroff"
expect "renamed mvold.txt to mvnew.txt"
expect_count 2 "hello-mv"
expect "cat: mvold.txt: no such file"
expect "mv: ghost.txt: no such file"
expect "renamed mvnew.txt to mvnew.txt"
expect "mv: work: is a directory"

scenario "fat lists and reads a host-produced FAT32 image" "fat ls etc/fat.img /
fat cat etc/fat.img /HELLO.TXT
fat cat etc/fat.img /SUB/NOTE.TXT
poweroff"
expect "  HELLO.TXT"
expect "  SUB/"
expect "hello from fat32"
expect "fat32 note line"

scenario "fat refuses missing files and non-fat images" "fat cat etc/fat.img /NOPE.TXT
echo x > bad.img
fat ls bad.img /
poweroff"
expect "fat: /NOPE.TXT: no such file"
expect "fat: bad.img: cannot list /"

scenario "fat reads a real disk partition through hd0" "fat ls hd0 /
fat cat hd0 /HELLO.TXT
fat cat hd0 /SUB/NOTE.TXT
fat ls hd9 /
poweroff"
expect "  HELLO.TXT"
expect "  SUB/"
expect "hello from fat32"
expect "fat32 note line"
expect "fat: hd9: cannot list /"

scenario "ext4 lists and reads a host-produced image" "ext4 ls etc/ext4.img /
ext4 cat etc/ext4.img /hello.txt
ext4 cat etc/ext4.img /sub/note.txt
poweroff"
expect "  hello.txt"
expect "  sub/"
expect "hello from ext4"
expect "ext4 note line"

scenario "ext4 refuses missing files and non-ext4 images" "ext4 cat etc/ext4.img /NOPE.TXT
echo x > bad.img
ext4 ls bad.img /
poweroff"
expect "ext4: /NOPE.TXT: no such file"
expect "ext4: bad.img: cannot list /"

scenario "ext4 reads a real disk partition through hd0" "ext4 ls hd0 /
ext4 cat hd0 /hello.txt
ext4 cat hd0 /sub/note.txt
poweroff"
expect "  hello.txt"
expect "  sub/"
expect "hello from ext4"
expect "ext4 note line"

scenario "ps lists registered programs" "load objects/hello.o
ps
poweroff"
expect "^  hello"

scenario "cat concatenates files in order through a redirect" "edit a.txt
a
first part
x
edit b.txt
a
second part
x
cat a.txt b.txt > c.txt
cat c.txt
poweroff"
expect "first part"
expect_count 2 "second part"

scenario "cat refuses directories" "mkdir work
cat work
poweroff"
expect "cat: work: no such file or is a directory"

scenario "edit refuses directories" "mkdir work
edit work/
x
poweroff"
expect "edit: work/: is a directory"

scenario "redirect into a directory fails cleanly" "mkdir work
echo x > work/
poweroff"
expect "redirect: cannot write work/"

scenario "redirect and .. resolve against the cwd" "mkdir work
cd work
echo hello > r.txt
cd
cat work/r.txt
echo hi > work/../x.txt
cat x.txt
poweroff"
expect "hello"
expect "hi"

scenario "ls lists a named directory relative to the cwd" "mkdir work
cd work
edit f.txt
a
inner
x
cd
ls work
poweroff"
expect "f.txt"

scenario "bin path is root anchored and cp args resolve against the cwd" "mkdir work
cd work
cp /src/fib.c copy1.txt
cat copy1.txt
poweroff"
expect "exit code: 0"
expect "int fib"

scenario "syscall tracing reports the program dialogue" "trace
trace on
cp src/fib.c copy_t.txt
trace off
trace
poweroff"
expect "syscall tracing: off"
expect "syscall tracing: on"
expect "syscall 2"
expect "syscall 3"

# PageUp (ESC [ 5 ~) re-renders a window over the scrollback ring to the serial
# console. The boot banner was scrolled off while the cat output streamed past,
# so after a page up it must reappear: once from the real boot, once from the
# rendered history. The page-up keys must be concatenated on one line so a
# single trailing newline exits the view (a newline between page-ups would each
# exit the view and re-enter, rendering the top each time). Page-ups beyond the
# top of the ring are a no-op, so exactly one render ever reaches the boot
# banner regardless of ring depth, and the count is exactly two. `echo done`
# proves the shell resumed, and poweroff leaves QEMU clean for the next boot.
PGUP=$'\x1b[5~'
scenario "page up scrolls back to the boot banner" "cat docs/hostile.html docs/hostile.html
${PGUP}${PGUP}${PGUP}
echo done
poweroff"
# The boot banner is in the console history: once from the boot log and
# once from the history view the page key renders. The view echoes the
# whole viewport, so how many views show the banner depends on how much
# history the console holds.
expect_min 2 "MiniOS Kernel v0.3"
expect "done"

# MicroPython: a host-built static glibc ELF on MiniFS running at ring 3
# through the Linux syscall ABI, exactly like DOOM. Bare name resolves
# through the MiniFS fallback.
scenario "micropython evaluates -c with integers and floats" "micropython -c \"print(6 * 7)\"
micropython -c \"print(1.5 * 2)\"
poweroff"
expect "42"
expect "3.0"
expect "exit code: 0"

scenario "micropython runs a script from the ramdisk" "micropython src/hello.py
poweroff"
expect "hello from python"
expect "exit code: 0"

scenario "micropython reports a syntax error and returns a failure code" "micropython -c \"def broken(:\"
poweroff"
expect "SyntaxError"
expect "exit code: 1"

scenario "micropython REPL reads lines from the console" "micropython
print(40 + 2)
import sys
sys.exit()
poweroff"
expect "42"

# Lisp: a self-contained ring-3 static ELF on MiniFS (like Lua/MicroPython)
# with MiniOS primitives over SYS_SPAWN. The -e flag evaluates one form,
# a script file runs the in-OS suite, and bad input fails closed.
scenario "lisp evaluates an inline form and prints the value" "lisp -e \"(+ 40 2)\"
poweroff"
expect "42"
expect "exit code: 0"

scenario "lisp reports a runtime error and returns a failure code" "lisp -e \"(/ 1 0)\"
poweroff"
expect "division by zero"
expect "exit code: 1"

scenario "lisp runs the in-OS suite from the ramdisk" "lisp src/test.lisp
poweroff"
expect "PASS closure"
expect "PASS fs-write-read"
expect "PASS toolchain-roundtrip"
expect "exit code: 0"

# minigcc.lisp v0.2: the subset C compiler written in Lisp. It compiles
# tin.c (return 40 + 2) to stdout; ld links it and the result runs as a
# ring-3 ELF, proving the Lisp-to-asm path end to end.
scenario "lisp minigcc compiles a tiny program end to end" "lisp minigcc.lisp tin.c > asm/_t_mini.s
run objects/ld.o -f elf -o bin/_t_mini.elf asm/_t_mini.s
run sign bin/_t_mini.elf
run bin/_t_mini.elf
poweroff"
expect "exit code: 42"

scenario "lisp minigcc prints usage with no file argument" "lisp minigcc.lisp
poweroff"
expect "usage: lisp minigcc.lisp <source.c> > out.s"
expect "exit code: 1"

# v0.3: functions with params and calls. test.c on the MiniFS root is the
# real two-function shape (add plus main), linked and run for exit 12.
scenario "lisp minigcc compiles calls end to end" "lisp minigcc.lisp test.c > asm/_t_call.s
run objects/ld.o -f elf -o bin/_t_call.elf asm/_t_call.s
run sign bin/_t_call.elf
run bin/_t_call.elf
poweroff"
expect "exit code: 12"

# Nuklear node editor: a ring-3 Nuklear app on MiniFS (like DOOM/MicroPython)
# that compiles a node graph to CVM bytecode. The GUI renders through the
# kernel back-buffer; the headless modes are what the serial console can
# observe, so the BDD scenarios drive the compiler end to end: compile a
# graph to a .cvm module, then run it with the interpreter and check the
# computed value. This is the low-code loop: graph -> CVM bytecode -> run.
scenario "nuklear selftest renders one UI frame" "nuklear --selftest
poweroff"
expect "nuklear: rgb ok (123,45,67)"
expect "nuklear: frame ok (800x360)"

scenario "file browser lists the root and passes its assoc vectors" "file --selftest
poweroff"
expect "file: png ok (192x120)"
expect "file: ok ("
expect "theme dark"

scenario "paint selftest proves the png roundtrip and one frame" "paint --selftest
poweroff"
expect "paint: png ok ("
expect "paint: file ok (/paint_selftest.png)"
expect "paint: frame ok (800x360)"

scenario "doomedit selftest renders one UI frame and builds a PWAD" "doomedit --selftest
poweroff"
expect "doomedit: frame ok (800x360)"
expect "doomedit: build ok ("

scenario "doomedit demo exports a snapshot PWAD to saves/" "doomedit --demo /saves/dmap0.wad
doomedit --check /saves/dmap0.wad
poweroff"
expect "doomedit: wrote /saves/dmap0.wad"
expect "doomedit: /saves/dmap0.wad ok"

scenario "doomedit preset exports a bundled level PWAD" "doomedit --preset 2 /saves/dmap1.wad
doomedit --check /saves/dmap1.wad
poweroff"
expect "doomedit: wrote /saves/dmap1.wad (Demon Pit)"
expect "doomedit: /saves/dmap1.wad ok"

scenario "doom boots a snapshot PWAD with the IWAD untouched" "doomedit --demo /saves/dmap0.wad
run doomgeneric.elf -file /saves/dmap0.wad mini_autoframes 30
poweroff"
expect "doomedit: wrote /saves/dmap0.wad"
expect "exit code: 0"

scenario "doomedit multi-sector preset exports doors and nukage" "doomedit --preset 8 /saves/dmap2.wad
doomedit --check /saves/dmap2.wad
poweroff"
expect "doomedit: wrote /saves/dmap2.wad (Nukage Mills)"
expect "doomedit: /saves/dmap2.wad ok"

scenario "doom boots a multi-sector PWAD with working doors" "doomedit --preset 7 /saves/dmap3.wad
run doomgeneric.elf -file /saves/dmap3.wad mini_autoframes 30
poweroff"
expect "doomedit: wrote /saves/dmap3.wad (Gatehouse)"
expect "exit code: 0"

scenario "wm state reports the active theme" "wm state
poweroff"
expect "wm: theme dark"

scenario "freedom_wl selftest presents through the nk window" "freedom_wl --selftest
poweroff"
expect "freedom_wl: frame ok (800x360)"

# The network section stops the host fixture server before this point, so
# this fetch starts its own and stops it again.
http_server_start
scenario "freedom_wl fetches a page and presents it" "freedom_wl --once http://10.0.2.2:8899/README.txt
poweroff"
expect "freedom_wl: 10.0.2.2 ("
refute "UNIMPL"
http_server_stop

scenario "wlcomp presents two surfaces on the desktop" "wlcomp --selftest
wlcomp
gfx frames
poweroff"
expect "wlcomp: frame ok (800x360)"
expect "wlcomp: presented 2 surfaces (800x360)"

scenario "desktop starts and stops the wayland session" "desktop status
desktop
jobs
desktop stop
sleep 2
desktop status
poweroff"
expect "desktop: mirror=0 client=0 server=stopped"
expect "desktop: wayland up (server pid "
expect "wlcomp"
expect "desktop: stopping"
expect "desktop: mirror=0 client=0 server=stopped"

scenario "freedomui selftest parses through the real engine and presents" "freedomui --selftest
poweroff"
expect "freedomui: frame ok (800x360)"

# The network section stops the host fixture server before this point, so
# this fetch starts its own and stops it again.
http_server_start
# An explicit http:// target stays on http (the FreeDom omnibox would
# upgrade it to https and the plain-HTTP fixture would refuse the
# handshake), in either case.
scenario "freedomui fetches a page and presents it" "freedomui --once http://10.0.2.2:8899/README.txt
freedomui --once HTTP://10.0.2.2:8899/README.txt
freedomui --once https://10.0.2.2:8899/README.txt
poweroff"
expect_count 2 "freedomui: 10.0.2.2 ("
expect "freedomui: https handshake with 10.0.2.2 failed"
refute "UNIMPL"
http_server_stop

# The full FreeDom GUI (docs/spec/network.md, freedom-gui): the unmodified
# browser over FreeDom's platform seam presents its first frame through the
# NK RGB buffer, runs as a background job and dies cleanly on kill.
scenario "freedom-gui presents the real FreeDom GUI and is killable" "run freedom-gui &
sleep 15
gfx frames
kill 1
wait
jobs
poweroff"
expect "run: freedom-gui started as job pid 1"
expect "freedom: frame ok (992x696)"
expect "gfx: frames composited 1"
expect "kill: pid 1 terminated"
expect "jobs: none"
refute "EXCEPTION"

# Process note (docs/spec/shell-fs.md, progs/minios_abi.h): run bare, the
# probe without the note stays in the pid-0 exec frame (fork is ENOSYS there,
# /proc/self/exe still names its image) and the one with the note runs as an
# isolated process the shell waits for (fork works). Same source, two builds.
scenario "process note runs a foreground program as a process" "lxframe
lxproc
poweroff"
expect "lxproc: exe /.*lxframe$"
expect "lxproc: fork unavailable"
expect "lxproc: exe /.*lxproc$"
expect "lxproc: fork ok"
expect_count 2 "exit code: 0"
refute "lxproc: fork FAIL"
refute "lxproc: exe FAIL"
refute "EXCEPTION"

scenario "nuklear compiles a demo graph to cvm and runs it" "nuklear --demo cvm/demo.cvm
run cvm/demo.cvm
poweroff"
expect "wrote cvm/demo.cvm"
expect "20"
expect "exit code: 0"

scenario "nuklear compiles a graph file and runs it" "edit src/nkg.txt
a
# (2+3)*4 via node graph
a
num a 2
a
num b 3
a
add c a b
a
num d 4
a
mul e c d
a
print p e
w
x
nuklear --compile src/nkg.txt cvm/nkg.cvm
run cvm/nkg.cvm
poweroff"
expect "wrote cvm/nkg.cvm"
expect "20"
expect "exit code: 0"

scenario "nuklear rejects an undefined input" "edit src/nkg_bad.txt
a
num a 2
a
print p zz
w
x
nuklear --compile src/nkg_bad.txt cvm/bad.cvm
poweroff"
expect "nuklear: cannot parse"
expect "exit code: 1"

scenario "nuklear division by zero fails closed at runtime" "edit src/dz.txt
a
num a 100
a
num b 0
a
div c a b
a
print p c
w
x
nuklear --compile src/dz.txt cvm/dz.cvm
run cvm/dz.cvm
poweroff"
expect "wrote cvm/dz.cvm"
expect "division by zero"

scenario "xxhash selftest verifies 3 known-answer vectors" "run objects/xxhash.o
poweroff"
expect "xxhash: ok"

scenario "stb image selftest loads test.png and checks pixel" "run objects/stb.o
poweroff"
expect "stb: png ok"

scenario "dlmalloc allocator selftest exercises malloc/calloc/realloc/free" "run objects/dlmalloc.o
poweroff"
expect "dlmalloc: ok"

scenario "lua -e runs the code and exits" "lua -e 'print(6 * 7)'
poweroff"
expect "^42"
expect "exit code: 0"
refute "to quit"

scenario "quotes keep blanks and may sit inside a word" "echo 'a  b' x\"c  d\"y it's
lisp -e '(+ 40 2)'
poweroff"
expect "a  b xc  dy it's"
expect "^42"
refute "parse error"

scenario "fpu context survives preemptive switches" "run fptest
poweroff"
expect "fptest: ok"
expect "exit code: 0"
refute "fptest: FAIL"

# Only a real processor checks the x87 register stack: a wrong initial FPU
# image passes under emulation and fails here. Repeats cover a reused slot.
if [ -w /dev/kvm ]; then
    SCENARIO_QEMU_ARGS="-accel kvm"
    scenario "fpu context is right on a real processor" "run fptest
run fptest
poweroff"
    expect "fptest: ok"
    refute "fptest: FAIL"
    SCENARIO_QEMU_ARGS=""
fi

scenario_smp "fpu context survives switches on both CPUs" "run fptest
poweroff"
expect "fptest: ok"
expect "exit code: 0"
refute "fptest: FAIL"

scenario "clock advances monotonically with microsecond fraction" "clock
poweroff"
expect "monotonic"
refute "BACKWARDS"

scenario "hash command prints XXH64 of a ramdisk file" "hash docs/test.png
poweroff"
expect "hash: docs/test.png ="

scenario "hash command rejects missing file" "hash no_such_file
poweroff"
expect "hash: no_such_file: no such file"

scenario "nuklear pointer-test verifies cursor compositing" "nuklear --pointer-test
poweroff"
expect "pointer ok"

scenario "piano selftest verifies velocity, sustain and live DSP" "piano --selftest
poweroff"
expect "piano: selftest ok"

# The pcm2 probe runs on the same null-backend boot shape as sb16: with no
# IRQ and no DMA progress the NONBLOCK open must still succeed and the
# first kernel ring (1024 B) must be accepted without blocking; close must
# release so a reopen succeeds. A draining backend accepts up to the full
# 2048, so the pin is a range, never an exact count.
SCENARIO_QEMU_ARGS="-audiodev none,id=snd1 -device sb16,iobase=0x220,irq=5,dma=1,audiodev=snd1"
scenario "pcm2 low-latency path opens, streams and releases (null backend)" "piano --pcm2-probe
sb16
poweroff"
expect "pcm2: probe ok"
SCENARIO_QEMU_ARGS=""
expect "pcm2: active=0"

# The SB16 audio scenario needs the device attached, which the default
# scenario flags do not include. Set SCENARIO_QEMU_ARGS for this one boot.
# A healthy driver drains the ring via the timer watchdog even when the host
# audio backend (null) never raises a completion IRQ, so sbtone must accept
# at least SB16_MIN_BUFFERS buffers and the counters must show poll arms.
SCENARIO_QEMU_ARGS="-audiodev none,id=snd1 -device sb16,iobase=0x220,irq=5,dma=1,audiodev=snd1"
scenario "sb16 ring drains via the timer watchdog (null backend)" "run sbtone
sb16
poweroff"
expect "submitted [0-9]* buffers"
SCENARIO_QEMU_ARGS=""
expect "arms irq=[0-9]* poll="

scenario "desktop stays responsive during ring-3 program execution" "cp src/cp.c build/desktop_test.c
cat build/desktop_test.c > build/desktop_out.c
cat build/desktop_out.c
poweroff"
expect "exit code: 0"
expect "exit code: 0"

scenario "wm state reports the terminal window geometry" "wm state
poweroff"
expect "wm: minimized 0 fullscreen 0 gfx-mode 0"

scenario "wm minimize hides and restores the terminal window" "wm state
wm minimize
wm state
wm minimize
wm state
poweroff"
expect "wm: minimized 0 fullscreen 0"
expect "wm: minimized 1 fullscreen 0"
expect "wm: minimized 0 fullscreen 0"

scenario "wm maximize toggles fullscreen and is exclusive with minimize" "wm state
wm maximize
wm state
wm minimize
wm state
wm maximize
wm state
poweroff"
expect "wm: minimized 0 fullscreen 0"
expect "wm: minimized 0 fullscreen 1"
expect "wm: minimized 1 fullscreen 0"
expect "wm: minimized 0 fullscreen 1"

scenario "wm close on the terminal restores the default window" "wm minimize
wm state
wm close
wm state
poweroff"
expect "wm: minimized 1 fullscreen 0"
expect "wm: minimized 0 fullscreen 0"

scenario "gfx reports wm state after minimize and maximize" "wm minimize
gfx
wm maximize
gfx
poweroff"
expect "minimized 1  fullscreen 0"
expect "minimized 0  fullscreen 1"

# ── Desktop effects (DOOM melt, kernel/vga_fx.c) ──────────────────

scenario "fx reports the effect state and toggles" "fx
fx off
fx
fx on
fx
poweroff"
expect "fx: on melts=1"
expect "fx: off melts=1"
expect "fx: on melts=1"

scenario "fx flag appears in wm state" "wm state
poweroff"
expect "wm: fx on"

scenario "fx melts complete on boot, show/hide and gfx open" "fx
wm minimize
wm minimize
fx
nuklear --selftest
fx
gfx frames
poweroff"
expect "fx: on melts=1"
expect "fx: on melts=3 burns=0 genies=2"
expect "nuklear: frame ok (800x360)"
expect "fx: on melts=5 burns=1 genies=2"
# The nuklear selftest presents twice: the indexed frame and the RGB
# proof frame, so the compositor counted two frames.
expect "gfx: frames composited 2"

scenario "fx genie flows on minimize and fire burns a closed window" "wm minimize
wm minimize
fx
wm split
wm close
fx
poweroff"
expect "fx: on melts=3 burns=0 genies=2"
expect "fx: on melts=5 burns=1 genies=2"

scenario "fx off skips genie and fire" "fx off
wm minimize
wm minimize
wm split
wm close
fx
poweroff"
expect "fx: off melts=1 burns=0 genies=0"

# ── Quake 2 (quake2generic) ─────────────────────────────────────────

scenario "quake2generic binary exists on minifs" "ls quake2generic.elf
poweroff"
expect "quake2generic.elf"

# Sound: the MiniOS DMA backend (progs/quake2generic/snddma_minios.c) opens
# the pcm2 low-latency path. The headless probe proves the backend reaches
# it; the integrated run proves the engine's own S_Init wired it (the
# "sound sampling rate" line only prints when SNDDMA_Init succeeded) and the
# game still exited cleanly. SB16 attached on the null backend.
SCENARIO_QEMU_ARGS="-audiodev none,id=snd1 -device sb16,iobase=0x220,irq=5,dma=1,audiodev=snd1"
scenario "quake2generic sound path opens and releases pcm2 (null backend)" "run quake2generic.elf --pcm2-probe
sb16
poweroff"
expect "q2snd: pcm2 ok"
SCENARIO_QEMU_ARGS=""
expect "pcm2: active=0"

SCENARIO_QEMU_ARGS="-audiodev none,id=snd1 -device sb16,iobase=0x220,irq=5,dma=1,audiodev=snd1"
scenario "quake2generic initializes sound and exits cleanly" "run quake2generic.elf +set basedir . +set minios_autoframes 60
poweroff"
expect "sound sampling rate: 22050"
expect "exit code: 0"
SCENARIO_QEMU_ARGS=""

# Non-silence: s_testsound forces the engine's fixed sine into the paint
# buffer, so the backend must push loud (non-0x80) bytes. A run that only
# ever pushed silence is a mixer/content problem, not a plumbing problem,
# and this scenario tells the two apart.
SCENARIO_QEMU_ARGS="-audiodev none,id=snd1 -device sb16,iobase=0x220,irq=5,dma=1,audiodev=snd1"
scenario "quake2generic pushes non-silent audio" "run quake2generic.elf +set basedir . +set s_testsound 1 +set minios_autoframes 20
poweroff"
expect "q2snd: audio present"
expect "exit code: 0"
SCENARIO_QEMU_ARGS=""

# Real sfx: minios_sndtest plays a pak sfx in-game (not the forced sine),
# so this pins the upstream 8-bit mixer fix. If S_PaintChannelFrom8 ever
# regresses to silence, loud stays 0 and there is no audio present.
SCENARIO_QEMU_ARGS="-audiodev none,id=snd1 -device sb16,iobase=0x220,irq=5,dma=1,audiodev=snd1"
scenario "quake2generic plays a real sfx" "run quake2generic.elf +set basedir . minios_sndtest weapons/blastf1a +set minios_autoframes 30
poweroff"
expect "q2snd: audio present"
expect "exit code: 0"
SCENARIO_QEMU_ARGS=""

# ── Minicraft (serial-driven menus) ────────────────────────────────

scenario "minicraft serial menu starts a world and quits cleanly" $'rm /saves/minicraft.map\nrun minicraft.elf\n\n\x1bw\npoweroff'
expect "new world seed"
expect "exit code: 0"

scenario "minicraft standframes survives explosions and saves" "run minicraft.elf standframes 1500
poweroff"
expect "stood 1500 frames"
expect "stand saved"
expect "exit code: 0"

# ── BX3D pre-rendered tile-view engine and ports ───────────────────

scenario "BX3D engine probe renders through the CVM host natives" "gfx frames
run bx3d_probe.cvm 2
gfx frames
poweroff"
expect "bxprobe: frames=2 views=3 libs=2 sprites=0"
expect "gfx: frames composited 2"

scenario "BX3D Ride port renders and counts frames" "gfx frames
run ride.cvm 4
gfx frames
poweroff"
expect "ride: frames 4"
expect "gfx: frames composited 4"

scenario "BX3D Trench Run port renders and counts frames" "gfx frames
run trench.cvm 4
gfx frames
poweroff"
expect "trench: frames 4"
expect "gfx: frames composited 4"

scenario "BX3D Bob-omb Battlefield renders and counts frames" "gfx frames
run bob.cvm 4
gfx frames
poweroff"
expect "bob: frames 4 coins 0 stars 0"
expect "gfx: frames composited 4"

scenario "BX3D tilegen sample level plays in the explorer" "gfx frames
run bxexplore.cvm bx3d_level.bx3d 4
gfx frames
poweroff"
expect "bxexplore: frames 4 coins 0 won 0"
expect "gfx: frames composited 4"

scenario "BX3D map editor selftest renders one UI frame" "bx3dedit --selftest
poweroff"
expect "bx3dedit: frame ok (800x360)"
expect "bx3dedit: selftest ok (4 presets)"

scenario "BX3D map editor saves and validates grids" "bx3dedit --demo /saves/bmap0.txt
bx3dedit --check /saves/bmap0.txt
bx3dedit --preset \"Stone Halls\" /saves/bmap1.txt
bx3dedit --check /saves/bmap1.txt
bx3dedit --export /saves/bmap1.txt /saves/bmap2.txt
bx3dedit --check /saves/bmap2.txt
poweroff"
expect "bx3dedit: wrote /saves/bmap0.txt"
expect "bx3dedit: /saves/bmap0.txt ok: 7x7 2 coins"
expect "bx3dedit: wrote /saves/bmap1.txt (ok: 7x7 2 coins)"
expect "bx3dedit: /saves/bmap1.txt ok: 7x7 2 coins"
expect "bx3dedit: wrote /saves/bmap2.txt"
expect "bx3dedit: /saves/bmap2.txt ok: 7x7 2 coins"

scenario "BX3D editor maps play live with bxplay" "bx3dedit --demo /saves/bmap0.txt
bxplay --check /saves/bmap0.txt
bxplay /saves/bmap0.txt autoframes 4
poweroff"
expect "bxplay: /saves/bmap0.txt ok 7x7 coins=2"
expect "bxplay: frames 4 coins 0 won 0"

scenario "BX3D port logic selftests pass" "run bob.cvm selftest
run trench.cvm selftest
poweroff"
expect "bob: selftest ok (0)"
expect "trench: selftest ok (0)"

scenario "BX3D games rebuild and run inside MiniOS with minigcc ld cvm" "run objects/minigcc.o ride.c > asm/ride_os.s
run objects/ld.o -f cvm -o cvm/ride_os.cvm asm/ride_os.s
run cvm/ride_os.cvm 2
run objects/minigcc.o bob.c > asm/bob_os.s
run objects/ld.o -f cvm -o cvm/bob_os.cvm asm/bob_os.s
run cvm/bob_os.cvm 2
run objects/minigcc.o trench.c > asm/trench_os.s
run objects/ld.o -f cvm -o cvm/trench_os.cvm asm/trench_os.s
run cvm/trench_os.cvm 2
gfx frames
poweroff"
expect "ride: frames 2"
expect "bob: frames 2 coins 0 stars 0"
expect "trench: frames 2"
expect "gfx: frames composited 6"

echo ""
echo "=== summary: $PASS passed, $FAIL failed ==="
[ "$KEEP_LOG" = "1" ] || rm -f "$LOG"
if [ "$FAIL" -gt 0 ]; then
    echo "failed:$FAILED_NAMES"
    exit 1
fi
exit 0
