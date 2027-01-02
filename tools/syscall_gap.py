#!/usr/bin/env python3
"""syscall_gap.py — LazyOwn <-> miniOS ABI gap meter (fase 0 del pendrive).

Mide: syscalls que el golden path de LazyOwn USA (strace -f) contra los que
miniOS IMPLEMENTA (dispatch, no defines). Reporta el gap rankeado por uso.

Doctrina:
  - fail-closed: comando sin traza o extraction vacia => inconclusive, jamas clean.
  - el gap es COTA INFERIOR por ambos lados (paths ejercitados / heuristica de dispatch).
  - evidencia verbatim file:line por cada syscall declarado implementado.
  - receipts con SHA-256; subcomando `verify` los re-chequea.

Lab-only. Requiere root (lazynmap/nmap) y strace. Stdlib puro, Python 3.10+.
Licencia: la misma que LazyOwn (AGPL-NOAI-1.0).
"""
import argparse, hashlib, json, os, re, shlex, shutil, signal, subprocess, sys, time
from collections import Counter
from datetime import datetime, timezone
from pathlib import Path

class Config:
    """Central tunables for the gap meter: schema, dispatch scope and defaults."""

    schema = "lazyown.syscall-gap/v1"
    default_dispatch_files = r"^kernel/syscalls\.c$"
    default_minios = "."
    default_out = "syscall_gap_out"
    default_target = "127.0.0.1"
    default_timeout_s = 120


SCHEMA = Config.schema

# ---------------- tabla x86-64 (fallback; el header local es autoridad) ----------------
NR_FALLBACK = """
read:0 write:1 open:2 close:3 stat:4 fstat:5 lstat:6 poll:7 lseek:8 mmap:9
mprotect:10 munmap:11 brk:12 rt_sigaction:13 rt_sigprocmask:14 rt_sigreturn:15
ioctl:16 pread64:17 pwrite64:18 readv:19 writev:20 access:21 pipe:22 select:23
sched_yield:24 mremap:25 msync:26 mincore:27 madvise:28 shmget:29 shmat:30
shmctl:31 dup:32 dup2:33 pause:34 nanosleep:35 getitimer:36 alarm:37 setitimer:38
getpid:39 sendfile:40 socket:41 connect:42 accept:43 sendto:44 recvfrom:45
sendmsg:46 recvmsg:47 shutdown:48 bind:49 listen:50 getsockname:51 getpeername:52
socketpair:53 setsockopt:54 getsockopt:55 clone:56 fork:57 vfork:58 execve:59
exit:60 wait4:61 kill:62 uname:63 semget:64 semop:65 semctl:66 shmdt:67 msgget:68
msgsnd:69 msgrcv:70 msgctl:71 fcntl:72 flock:73 fsync:74 fdatasync:75 truncate:76
ftruncate:77 getdents:78 getcwd:79 chdir:80 fchdir:81 rename:82 mkdir:83 rmdir:84
creat:85 link:86 unlink:87 symlink:88 readlink:89 chmod:90 fchmod:91 chown:92
fchown:93 lchown:94 umask:95 gettimeofday:96 getrlimit:97 getrusage:98 sysinfo:99
times:100 ptrace:101 getuid:102 syslog:103 getgid:104 setuid:105 setgid:106
geteuid:107 getegid:108 setpgid:109 getppid:110 getpgrp:111 setsid:112 setreuid:113
setregid:114 getgroups:115 setgroups:116 setresuid:117 getresuid:118 setresgid:119
getresgid:120 getpgid:121 setfsuid:122 setfsgid:123 getsid:124 capget:125 capset:126
rt_sigpending:127 rt_sigtimedwait:128 rt_sigqueueinfo:129 rt_sigsuspend:130
sigaltstack:131 utime:132 mknod:133 uselib:134 personality:135 ustat:136 statfs:137
fstatfs:138 sysfs:139 getpriority:140 setpriority:141 sched_setparam:142
sched_getparam:143 sched_setscheduler:144 sched_getscheduler:145
sched_get_priority_max:146 sched_get_priority_min:147 sched_rr_get_interval:148
mlock:149 munlock:150 mlockall:151 munlockall:152 vhangup:153 modify_ldt:154
pivot_root:155 _sysctl:156 prctl:157 arch_prctl:158 adjtimex:159 setrlimit:160
chroot:161 sync:162 acct:163 settimeofday:164 mount:165 umount2:166 swapon:167
swapoff:168 reboot:169 sethostname:170 setdomainname:171 iopl:172 ioperm:173
create_module:174 init_module:175 delete_module:176 get_kernel_syms:177
query_module:178 quotactl:179 nfsservctl:180 getpmsg:181 putpmsg:182 afs_syscall:183
tuxcall:184 security:185 gettid:186 readahead:187 setxattr:188 lsetxattr:189
fsetxattr:190 getxattr:191 lgetxattr:192 fgetxattr:193 listxattr:194 llistxattr:195
flistxattr:196 removexattr:197 lremovexattr:198 fremovexattr:199 tkill:200 time:201
futex:202 sched_setaffinity:203 sched_getaffinity:204 set_thread_area:205 io_setup:206
io_destroy:207 io_getevents:208 io_submit:209 io_cancel:210 get_thread_area:211
lookup_dcookie:212 epoll_create:213 epoll_ctl_old:214 epoll_wait_old:215
remap_file_pages:216 getdents64:217 set_tid_address:218 restart_syscall:219
semtimedop:220 fadvise64:221 timer_create:222 timer_settime:223 timer_gettime:224
timer_getoverrun:225 timer_delete:226 clock_settime:227 clock_gettime:228
clock_getres:229 clock_nanosleep:230 exit_group:231 epoll_wait:232 epoll_ctl:233
tgkill:234 utimes:235 vserver:236 mbind:237 set_mempolicy:238 get_mempolicy:239
mq_open:240 mq_unlink:241 mq_timedsend:242 mq_timedreceive:243 mq_notify:244
mq_getsetattr:245 kexec_load:246 waitid:247 add_key:248 request_key:249 keyctl:250
ioprio_set:251 ioprio_get:252 inotify_init:253 inotify_add_watch:254
inotify_rm_watch:255 migrate_pages:256 openat:257 mkdirat:258 mknodat:259
fchownat:260 futimesat:261 newfstatat:262 unlinkat:263 renameat:264 linkat:265
symlinkat:266 readlinkat:267 fchmodat:268 faccessat:269 pselect6:270 ppoll:271
unshare:272 set_robust_list:273 get_robust_list:274 splice:275 tee:276
sync_file_range:277 vmsplice:278 move_pages:279 utimensat:280 epoll_pwait:281
signalfd:282 timerfd_create:283 eventfd:284 fallocate:285 timerfd_settime:286
timerfd_gettime:287 accept4:288 signalfd4:289 eventfd2:290 epoll_create1:291 dup3:292
pipe2:293 inotify_init1:294 preadv:295 pwritev:296 rt_tgsigqueueinfo:297
perf_event_open:298 recvmmsg:299 fanotify_init:300 fanotify_mark:301 prlimit64:302
name_to_handle_at:303 open_by_handle_at:304 clock_adjtime:305 syncfs:306 sendmmsg:307
setns:308 getcpu:309 process_vm_readv:310 process_vm_writev:311 kcmp:312
finit_module:313 sched_setattr:314 sched_getattr:315 renameat2:316 seccomp:317
getrandom:318 memfd_create:319 kexec_file_load:320 bpf:321 execveat:322
userfaultfd:323 membarrier:324 mlock2:325 copy_file_range:326 preadv2:327 pwritev2:328
pkey_mprotect:329 pkey_alloc:330 pkey_free:331 statx:332 io_pgetevents:333 rseq:334
uretprobe:335 pidfd_send_signal:424 io_uring_setup:425 io_uring_enter:426
io_uring_register:427 open_tree:428 move_mount:429 fsopen:430 fsconfig:431 fsmount:432
fspick:433 pidfd_open:434 clone3:435 close_range:436 openat2:437 pidfd_getfd:438
faccessat2:439 process_madvise:440 epoll_pwait2:441 mount_setattr:442 quotactl_fd:443
landlock_create_ruleset:444 landlock_add_rule:445 landlock_restrict_self:446
memfd_secret:447 process_mrelease:448 futex_waitv:449 set_mempolicy_home_node:450
cachestat:451 fchmodat2:452 map_shadow_stack:453 futex_wake:454 futex_wait:455
futex_requeue:456 statmount:457 listmount:458 lsm_get_self_attr:459
lsm_set_self_attr:460 lsm_list_modules:461 mseal:462
"""

def load_nr_table():
    for h in ("/usr/include/x86_64-linux-gnu/asm/unistd_64.h",
              "/usr/include/asm/unistd_64.h"):
        p = Path(h)
        if p.is_file():
            pairs = re.findall(r"#define\s+__NR_(\w+)\s+(\d+)", p.read_text())
            if pairs:
                n2r = {n: int(r) for n, r in pairs}
                return n2r, {v: k for k, v in n2r.items()}, f"header:{h}"
    n2r = {}
    for tok in NR_FALLBACK.split():
        n, r = tok.rsplit(":", 1)
        n2r[n] = int(r)
    return n2r, {v: k for k, v in n2r.items()}, "embedded-fallback"

BUCKETS = {
    "net": "socket connect accept accept4 sendto recvfrom sendmsg recvmsg recvmmsg "
           "sendmmsg shutdown bind listen getsockname getpeername socketpair "
           "setsockopt getsockopt",
    "mem": "mmap mprotect munmap brk mremap madvise msync mincore mlock mlock2 "
           "munlock mlockall munlockall mbind set_mempolicy get_mempolicy "
           "migrate_pages move_pages remap_file_pages pkey_mprotect pkey_alloc "
           "pkey_free map_shadow_stack mseal process_madvise cachestat "
           "set_mempolicy_home_node",
    "sync": "futex futex_waitv futex_wake futex_wait futex_requeue membarrier "
            "restart_syscall sched_yield",
    "poll": "poll ppoll pselect6 select epoll_create epoll_create1 epoll_ctl "
            "epoll_wait epoll_pwait epoll_pwait2 eventfd eventfd2 signalfd "
            "signalfd4 inotify_init inotify_init1 inotify_add_watch "
            "inotify_rm_watch fanotify_init fanotify_mark io_uring_setup "
            "io_uring_enter io_uring_register io_setup io_destroy io_submit "
            "io_getevents io_cancel io_pgetevents",
    "signal": "rt_sigaction rt_sigprocmask rt_sigreturn rt_sigpending "
              "rt_sigtimedwait rt_sigqueueinfo rt_sigsuspend rt_tgsigqueueinfo "
              "sigaltstack kill tkill tgkill",
    "time": "nanosleep clock_nanosleep clock_gettime clock_getres clock_settime "
            "clock_adjtime adjtimex gettimeofday settimeofday time timer_create "
            "timer_settime timer_gettime timer_getoverrun timer_delete "
            "timerfd_create timerfd_settime timerfd_gettime getitimer setitimer alarm",
    "proc": "clone clone3 fork vfork execve execveat exit exit_group wait4 waitid "
            "getpid getppid gettid set_tid_address set_robust_list get_robust_list "
            "prctl arch_prctl capget capset ptrace unshare setns kcmp personality "
            "uname sysinfo getrlimit setrlimit prlimit64 getrusage times getcpu "
            "rseq process_vm_readv process_vm_writev pidfd_open pidfd_getfd "
            "pidfd_send_signal process_mrelease sched_setaffinity "
            "sched_getaffinity sched_setparam sched_getparam sched_setscheduler "
            "sched_getscheduler sched_setattr sched_getattr "
            "sched_get_priority_max sched_get_priority_min sched_rr_get_interval "
            "getuid geteuid getgid getegid setuid setgid setreuid setregid "
            "setresuid setresgid getresuid getresgid getgroups setgroups setfsuid "
            "setfsgid setpgid getpgid getpgrp setsid getsid",
    "ipc": "shmget shmat shmctl shmdt semget semop semctl semtimedop msgget "
           "msgsnd msgrcv msgctl mq_open mq_unlink mq_timedsend mq_timedreceive "
           "mq_notify mq_getsetattr add_key request_key keyctl",
    "crypto": "getrandom",
    "security": "seccomp bpf landlock_create_ruleset landlock_add_rule "
                "landlock_restrict_self lsm_get_self_attr lsm_set_self_attr "
                "lsm_list_modules",
}
BUCKET_OF = {n: b for b, names in BUCKETS.items() for n in names.split()}
FS_HINT = re.compile(r"(open|close|read|write|stat|dent|seek|dir|link|name|chmod|"
                     r"chown|utime|truncate|alloc|fcntl|flock|sync|dup|pipe|"
                     r"splice|tee|sendfile|memfd|creat|mknod|umask|mount|fsopen|"
                     r"fsconfig|fspick|handle|xattr|access|pread|pwrite|readv|"
                     r"writev|copy_file_range|fadvise|readahead|ustat|statfs)")

def bucket_of(name):
    if name in BUCKET_OF:
        return BUCKET_OF[name]
    return "fs" if FS_HINT.search(name) else "other"

def sha256(p):
    h = hashlib.sha256()
    with open(p, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 16), b""):
            h.update(chunk)
    return h.hexdigest()

def now():
    return datetime.now(timezone.utc).isoformat(timespec="seconds")

# ---------------- strace parsing ----------------
R_PID = r"^(?:\[pid\s+\d+\]\s+|\d+\s+)?"
R_START = re.compile(R_PID + r"([a-z0-9_]+)\(")
R_RESUME = re.compile(r"<\.\.\.\s+([a-z0-9_]+)\s+resumed>")
R_ERR = re.compile(r"=\s+-1\s+([A-Z][A-Z0-9_]+)")
R_EXIT = re.compile(r"\+\+\+ exited with (\d+) \+\+\+")

def norm_name(raw, nr2name):
    if raw.startswith("syscall_0x"):
        nr = int(raw.split("0x", 1)[1], 16)
        return nr2name.get(nr, f"unknown_{nr}")
    return raw

def parse_trace(path, nr2name):
    counts, errors, enosys, unknown, exits = Counter(), Counter(), Counter(), Counter(), set()
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            m = R_EXIT.search(line)
            if m:
                exits.add(int(m.group(1)))
                continue
            m = R_RESUME.search(line)
            if m:                                   # completion: no cuenta como call
                name = norm_name(m.group(1), nr2name)
            else:
                m = R_START.match(line)
                if not m:
                    continue
                name = norm_name(m.group(1), nr2name)
                counts[name] += 1
                if name.startswith("unknown_"):
                    unknown[name] += 1
            e = R_ERR.search(line)
            if e:
                errors[name] += 1
                if e.group(1) == "ENOSYS":
                    enosys[name] += 1
    return {"calls": dict(counts), "errors": dict(errors),
            "enosys": dict(enosys), "unknown": dict(unknown),
            "tracee_exits": sorted(exits)}

# ---------------- trace runner ----------------
def load_commands(path, target):
    cmds = []
    for i, raw in enumerate(Path(path).read_text().splitlines(), 1):
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        if "{target}" in line and not target:
            sys.exit(f"[syscall-gap] linea {i} usa {{target}} y no pasaste --target (fail-closed)")
        if target:
            line = line.replace("{target}", target)
        cmds.append({"id": f"c{i:03d}", "raw": line,
                     "mode": "shell" if line.startswith("!") else "verb",
                     "cmd": line[1:].strip() if line.startswith("!") else line})
    if not cmds:
        sys.exit("[syscall-gap] archivo de comandos vacio (fail-closed)")
    return cmds

def run_traced(cmd, args, outdir, nr2name):
    log = outdir / f"{cmd['id']}.strace"
    if cmd["mode"] == "verb":
        argv = shlex.split(args.shell)
        stdin_data = cmd["cmd"] + "\nexit\n"
        cwd = args.lazyown
    else:
        argv = shlex.split(cmd["cmd"])
        stdin_data = None
        cwd = args.lazyown or os.getcwd()
    full = [args.strace_bin, "-f", "-qq", "-s", "64", "-o", str(log), "--"] + argv
    env = {**os.environ, "LAZYOWN_AUTONOMOUS": "1"}
    partial, traced, err_tail, rc = False, False, "", None
    t0 = time.time()
    try:
        p = subprocess.Popen(full, stdin=subprocess.PIPE if stdin_data else subprocess.DEVNULL,
                             stdout=subprocess.DEVNULL, stderr=subprocess.PIPE,
                             cwd=cwd, env=env, text=True, start_new_session=True)
        try:
            _, err = p.communicate(input=stdin_data, timeout=args.timeout)
            rc = p.returncode
        except subprocess.TimeoutExpired:
            partial = True
            try:
                os.killpg(p.pid, signal.SIGKILL)
            except ProcessLookupError:
                pass
            _, err = p.communicate()
            rc = p.returncode
        err_tail = (err or "")[-400:]
    except FileNotFoundError as e:
        err_tail = str(e)
    parsed = {"calls": {}, "errors": {}, "enosys": {}, "unknown": {}, "tracee_exits": []}
    if log.is_file() and log.stat().st_size > 0:
        parsed = parse_trace(log, nr2name)
        traced = bool(parsed["calls"])
    return {"id": cmd["id"], "cmd": cmd["cmd"], "mode": cmd["mode"],
            "argv": full, "exit_code": rc, "traced": traced, "partial": partial,
            "elapsed_s": round(time.time() - t0, 1), "stderr_tail": err_tail,
            "log": str(log), "log_sha256": sha256(log) if log.is_file() else None,
            **parsed}

def cmd_trace(args):
    if not shutil.which(args.strace_bin):
        sys.exit("[syscall-gap] strace no instalado: apt install strace (fail-closed)")
    outdir = Path(args.out); outdir.mkdir(parents=True, exist_ok=True)
    name2nr, nr2name, nr_src = load_nr_table()
    cmds = load_commands(args.commands, args.target)
    if args.dry_run:
        for c in cmds:
            print(f"[plan] {c['id']} ({c['mode']}): {c['cmd']}")
        return
    print(f"[syscall-gap] LAB-ONLY · {len(cmds)} comandos · target={args.target} · "
          f"kernel={os.uname().release}")
    if os.geteuid() != 0:
        print("[syscall-gap] AVISO: sin root; lazynmap/setuid pueden fallar y quedar untraced")
    results = []
    for c in cmds:
        print(f"[trace] {c['id']}: {c['cmd']}")
        r = run_traced(c, args, outdir, nr2name)
        flag = "OK" if r["traced"] and not r["partial"] else ("PARTIAL" if r["partial"] else "UNTRACED")
        print(f"        {flag} calls={sum(r['calls'].values())} distinct={len(r['calls'])} rc={r['exit_code']}")
        results.append(r)
    ver = subprocess.run([args.strace_bin, "-V"], capture_output=True, text=True)
    manifest = {"schema": SCHEMA, "stage": "trace", "measured_at": now(),
                "scope": "lab_only", "target": args.target,
                "kernel": os.uname().release,
                "strace_version": (ver.stdout or ver.stderr).splitlines()[0] if (ver.stdout or ver.stderr) else "?",
                "nr_table_source": nr_src,
                "commands_file": str(Path(args.commands).resolve()),
                "commands_sha256": sha256(args.commands),
                "lazyown_dir": str(Path(args.lazyown).resolve()) if args.lazyown else None,
                "gap_is_lower_bound": True, "commands": results}
    (outdir / "trace_index.json").write_text(json.dumps(manifest, indent=2))
    print(f"[syscall-gap] trace_index -> {outdir/'trace_index.json'}")

# ---------------- miniOS extraction ----------------
RE_CASE = re.compile(r"\bcase\s+(?:__NR_|SYS_|NR_)([A-Za-z0-9_]+)\s*:")
RE_CASE_NUM = re.compile(r"^\s*case\s+(\d{1,3})\s*:")
RE_TABLE_ENTRY = re.compile(
    r"\[\s*(?:MINIOS_SYS_([A-Za-z0-9_]+)\s*-\s*MINIOS_SYSCALL_BASE|(\d+))\s*\]\s*=\s*"
    r"\{\s*[A-Za-z_][A-Za-z0-9_]*\s*,\s*\"([^\"]+)\"\s*\}"
)
RE_DEF = re.compile(r"^\s*#\s*define\s+(?:__NR_|SYS_|MINIOS_SYS_)([A-Za-z0-9_]+)\s+(\d+)\b")
RE_DEF_MACRO = re.compile(r"^\s*#\s*define\s+MINIOS_SYS_([A-Za-z0-9_]+)\s+(\d+)\b")
RE_HANDLER = re.compile(r"\b(?:linux_sys_|abi_sys_|sys_)([a-z0-9_]+)\s*\(")
SYSCALLISH = re.compile(r"syscall|abi|linux|compat", re.I)
SKIPDIR = re.compile(r"\.git|readmenator|docs/|issues/|tests?/", re.I)
RE_CASE_BLOCK_END = re.compile(r"^\s*(?:case\s+[0-9]+\s*:|default\s*:)")
RE_HANDLER_CALL = re.compile(r"\b(?:sys_|do_|k_|proc_)[A-Za-z0-9_]*\s*\(")

def git_info(src):
    def g(*a):
        r = subprocess.run(["git", "-C", str(src), *a], capture_output=True, text=True)
        return r.stdout.strip() if r.returncode == 0 else None
    return {"commit": g("rev-parse", "HEAD"),
            "dirty": bool(g("status", "--porcelain")) if g("status", "--porcelain") is not None else None}

def collect_source_files(src):
    files = []
    for p in sorted(src.rglob("*")):
        if not p.is_file() or p.suffix not in (".c", ".h", ".S", ".inc"):
            continue
        rel = str(p.relative_to(src))
        if SKIPDIR.search(rel):
            continue
        files.append((p, rel))
    return files

def cmd_extract(args):
    src = Path(args.minios)
    if not src.is_dir():
        sys.exit(f"[syscall-gap] --minios no existe: {src} (fail-closed)")
    name2nr, nr2name, _ = load_nr_table()
    source_files = collect_source_files(src)
    defines_map = {}
    for p, _rel in source_files:
        try:
            for line in p.read_text(errors="replace").splitlines():
                m = RE_DEF_MACRO.match(line)
                if m:
                    defines_map[m.group(1)] = int(m.group(2))
        except OSError:
            continue
    evidence = {}   # name -> list of {class,file,line,quote}
    scanned = 0
    for p, rel in source_files:
        scanned += 1
        if args.dispatch_files:
            is_sys = bool(re.search(args.dispatch_files, rel))
        else:
            is_sys = bool(SYSCALLISH.search(rel)) or bool(args.dispatch_hint and re.search(args.dispatch_hint, rel))
        dispatch_scope = is_sys if args.dispatch_files else True
        try:
            lines = p.read_text(errors="replace").splitlines()
        except OSError:
            continue
        for i, line in enumerate(lines):
            ln = i + 1
            hits = []
            if dispatch_scope:
                for m in RE_CASE.finditer(line):
                    hits.append((m.group(1), "dispatch"))
            if is_sys:
                for m in RE_CASE_NUM.finditer(line):
                    end = i + 1
                    while end < len(lines) and not RE_CASE_BLOCK_END.match(lines[end]):
                        end += 1
                    block = "\n".join(lines[i:end])
                    has_call = bool(RE_HANDLER_CALL.search(block))
                    is_stub = (not has_call) and bool(
                        re.search(r"\breturn\s+-38\s*;", block) or re.search(r"\breturn\s+-1\s*;", block))
                    hits.append((m.group(1), "dispatch_enosys" if is_stub else "dispatch"))
                for m in RE_TABLE_ENTRY.finditer(line):
                    macro, num, quoted = m.group(1), m.group(2), m.group(3)
                    if num:
                        hits.append((num, "dispatch"))
                    else:
                        value = defines_map.get(macro)
                        if value is not None and nr2name.get(value) == quoted.lower():
                            hits.append((quoted, "dispatch"))
                        else:
                            hits.append((quoted, "custom_table"))
            m = RE_DEF.match(line)
            if m:
                hits.append((m.group(1), "definition"))
            for m in RE_HANDLER.finditer(line):
                hits.append((m.group(1), "handler"))
            for raw, cls in hits:
                name = nr2name.get(int(raw), f"unknown_{raw}") if raw.isdigit() else raw.lower()
                evidence.setdefault(name, []).append(
                    {"class": cls, "file": rel, "line": ln, "quote": line.strip()[:200]})
    dispatch = sorted(n for n, ev in evidence.items()
                      if any(e["class"] == "dispatch" for e in ev) and not n.startswith("unknown_"))
    enosys_stubs = sorted(n for n, ev in evidence.items()
                          if any(e["class"] == "dispatch_enosys" for e in ev)
                          and not any(e["class"] == "dispatch" for e in ev))
    definitions = sorted(n for n, ev in evidence.items()
                         if any(e["class"] == "definition" for e in ev)
                         and not any(e["class"] in ("dispatch", "manual") for e in ev))
    manual = []
    if args.implemented_list:
        manual = [l.strip() for l in Path(args.implemented_list).read_text().splitlines()
                  if l.strip() and not l.startswith("#")]
        for n in manual:
            evidence.setdefault(n, []).append({"class": "manual", "file": args.implemented_list,
                                               "line": 0, "quote": n})
    implemented = sorted(set(dispatch) | set(manual) | (set(definitions) if args.accept_definitions else set()))
    out = {"schema": SCHEMA, "stage": "extract", "measured_at": now(),
           "minios_src": str(src.resolve()), "git": git_info(src),
           "files_scanned": scanned, "extraction": "manual+heuristic" if manual else "heuristic",
           "dispatch_hint": args.dispatch_hint, "dispatch_files": args.dispatch_files,
           "accept_definitions": args.accept_definitions,
           "implemented": implemented, "dispatch_only": dispatch,
           "dispatch_enosys_stubs": enosys_stubs,
           "definition_only": definitions, "evidence": evidence,
           "verdict": "ok" if implemented else "inconclusive_extraction"}
    outdir = Path(args.out); outdir.mkdir(parents=True, exist_ok=True)
    (outdir / "implemented.json").write_text(json.dumps(out, indent=2))
    print(f"[extract] archivos={scanned} dispatch={len(dispatch)} defines={len(definitions)} "
          f"manual={len(manual)} -> implemented={len(implemented)} verdict={out['verdict']}")
    if not implemented:
        print("[extract] SIN dispatch detectado. Revisa la evidencia o pasa --implemented-list "
              "con la tabla real, o --dispatch-hint 'regex-de-tu-archivo'. NO se calculara cobertura.")

# ---------------- diff ----------------
def cmd_diff(args):
    outdir = Path(args.out)
    tr = json.loads((outdir / "trace_index.json").read_text())
    im = json.loads((outdir / "implemented.json").read_text())
    name2nr, _, _ = load_nr_table()
    used, errs, eno, per_cmd = Counter(), Counter(), Counter(), {}
    untraced, partials = [], []
    for c in tr["commands"]:
        if not c["traced"]:
            untraced.append(c["id"]); continue
        if c["partial"]:
            partials.append(c["id"])
        per_cmd[c["id"]] = c["cmd"]
        for n, k in c["calls"].items():
            used[n] += k
            errs[n] += c["errors"].get(n, 0)
            eno[n] += c["enosys"].get(n, 0)
    optional = sorted(n for n in used if eno.get(n, 0) == used[n] and not args.include_optional)
    hard = {n: k for n, k in used.items() if n not in optional}
    impl = set(im["implemented"])
    have_impl = bool(impl)
    gap = None; coverage = None; deftrap = []
    if have_impl:
        gap = [{"name": n, "nr": name2nr.get(n), "bucket": bucket_of(n),
                "calls": k, "errors": errs.get(n, 0),
                "commands": [cid for cid, c in zip(
                    [c["id"] for c in tr["commands"] if c["traced"]],
                    [c for c in tr["commands"] if c["traced"]]) if n in c["calls"]]}
               for n, k in sorted(hard.items(), key=lambda kv: (-kv[1], kv[0])) if n not in impl]
        covered = sum(1 for n in hard if n in impl)
        coverage = round(100.0 * covered / len(hard), 1) if hard else None
        deftrap = sorted(n for n in hard if n in set(im["definition_only"]) and n not in impl)
    if untraced:
        verdict = "inconclusive_untraced"
    elif not have_impl:
        verdict = "inconclusive_extraction"
    elif partials:
        verdict = "inconclusive_partial"
    else:
        verdict = "measured_lower_bound"     # jamas 'complete'
    report = {**{k: tr[k] for k in ("schema", "scope", "target", "kernel",
                                   "strace_version", "nr_table_source",
                                   "commands_file", "commands_sha256")},
              "stage": "diff", "measured_at": now(),
              "minios_git": im["git"], "extraction": im["extraction"],
              "dispatch_files": im.get("dispatch_files"),
              "dispatch_enosys_stubs": im.get("dispatch_enosys_stubs", []),
              "gap_is_lower_bound": True,
              "commands_total": len(tr["commands"]),
              "commands": {c["id"]: c["cmd"] for c in tr["commands"]},
              "untraced": untraced, "partial": partials,
              "used_hard": dict(sorted(hard.items(), key=lambda kv: -kv[1])),
              "optional_enosys_only": optional,
              "unknown_syscalls": sorted({n for n in used if n.startswith("unknown_")}),
              "implemented_count": len(impl),
              "coverage_pct": coverage, "verdict": verdict,
              "gap": gap, "definition_only_used_TRAP": deftrap,
              "receipts": {"trace_index_sha256": sha256(outdir / "trace_index.json"),
                           "implemented_sha256": sha256(outdir / "implemented.json"),
                           "logs": {c["id"]: c["log_sha256"] for c in tr["commands"]}}}
    (outdir / "report.json").write_text(json.dumps(report, indent=2))
    # markdown
    md = [f"# syscall-gap · fase 0 · {report['measured_at']}",
          f"veredicto: **{verdict}** · scope: lab_only · target: `{report['target']}`",
          f"usados(duros)={len(hard)} · implementados(dispatch)={len(impl)} · "
          f"faltantes={len(gap) if gap is not None else 'N/A'} · cobertura={coverage}%",
          "", "> COTA INFERIOR por ambos lados: strace solo vio paths ejercitados; "
          "la extraccion de dispatch es heuristica hasta confirmacion manual.", ""]
    if untraced:
        md.append(f"**UNTRACED (fail-closed):** {', '.join(untraced)}")
    if gap:
        md += ["| # | syscall | nr | bucket | calls | comandos |", "|---|---|---|---|---|---|"]
        md += [f"| {idx} | {g['name']} | {g['nr']} | {g['bucket']} | {g['calls']} | "
               f"{','.join(g['commands'])} |" for idx, g in enumerate(gap[:60], 1)]
    if deftrap:
        md += ["", "## TRAMPA: definidos sin dispatch, y USADOS", ", ".join(deftrap)]
    if optional:
        md += ["", "## Opcionales (ENOSYS en Linux, fallback glibc)", ", ".join(optional)]
    md += ["", "## Hints de fase (heuristicos)",
           "- bucket `net` faltante => bloquea fases 2-3 (beacon/C2 nativos).",
           "- `futex/clone3/set_tid_address/set_robust_list` => threads de CPython (fase 5).",
           "- `epoll*/eventfd*` => asyncio/Flask; `io_uring*` es opcional (FreeDom lo bloquea en workers).",
           "- `memfd_create/execveat` => doctrina diskless ya nativa; `getrandom` => lb2/crypto.",
           "", "## Comandos trazados",
           *[f"- `{cid}`: `{cmd}`" for cid, cmd in report["commands"].items()],
           "", f"miniOS git: `{im['git']['commit']}` dirty={im['git']['dirty']} · "
           f"strace: {report['strace_version']} · nr-table: {report['nr_table_source']}"]
    (outdir / "report.md").write_text("\n".join(md))
    print(f"\n[syscall-gap] === NUMERO FASE 0 === faltantes={len(gap) if gap is not None else 'N/A'} "
          f"de {len(hard)} usados · cobertura={coverage}% · verdict={verdict} (cota inferior)")
    print(f"[syscall-gap] report -> {outdir/'report.md'}")

def cmd_verify(args):
    outdir = Path(args.out)
    r = json.loads((outdir / "report.json").read_text())
    ok = True
    for rel, want in [("trace_index.json", r["receipts"]["trace_index_sha256"]),
                      ("implemented.json", r["receipts"]["implemented_sha256"])]:
        got = sha256(outdir / rel)
        ok &= got == want
        print(f"[verify] {rel}: {'OK' if got == want else 'MISMATCH'}")
    for cid, want in r["receipts"]["logs"].items():
        p = outdir / f"{cid}.strace"
        got = sha256(p) if p.is_file() else None
        ok &= got == want
        if got != want:
            print(f"[verify] {cid}.strace: MISMATCH")
    print(f"[verify] {'PASS' if ok else 'FAIL'}")
    sys.exit(0 if ok else 1)

GOLDEN = """# golden path LazyOwn (ESSENTIALS) — verbos del shell cmd2
ping {target}
lazynmap {target}
auto_populate {target}
facts_show
recommend_next
auto_loop --target {target} --rounds 1 --dry-run
# comandos externos crudos (prefijo !), mismo target de lab:
!nmap -sT -p 22,80,445 {target}
!curl -sI http://{target}/
"""

def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="sub", required=True)
    def common(p, need_minios=False):
        p.add_argument("--out", default=Config.default_out)
        p.add_argument("--lazyown", default=os.path.expanduser("~/LazyOwn"))
        p.add_argument("--minios", default=os.path.expanduser("~/src/miniOS"))
        p.add_argument("--target", default=None)
        p.add_argument("--commands", default="golden.txt")
        p.add_argument("--shell", default=None, help="argv del shell LazyOwn (default: python3 <lazyown>/lazyown.py)")
        p.add_argument("--timeout", type=int, default=180)
        p.add_argument("--strace-bin", default="strace")
        p.add_argument("--dispatch-hint", default=None, help="regex extra de archivos de dispatch de miniOS")
        p.add_argument("--dispatch-files", default=None, help="regex exclusivo de archivos con dispatch x86-64 (p.ej. '^kernel/syscalls\\.c$')")
        p.add_argument("--implemented-list", default=None)
        p.add_argument("--accept-definitions", action="store_true")
        p.add_argument("--include-optional", action="store_true")
        p.add_argument("--dry-run", action="store_true")
    for name in ("trace", "extract", "diff", "all", "verify"):
        common(sub.add_parser(name))
    t = sub.add_parser("template"); t.add_argument("--dest", default="golden.txt")
    args = ap.parse_args()
    if args.sub == "template":
        Path(args.dest).write_text(GOLDEN)
        print(f"[template] {args.dest} escrito — ajusta verbos/flags a tu version real")
        return
    if getattr(args, "shell", None) is None and hasattr(args, "lazyown"):
        args.shell = f"python3 {args.lazyown}/lazyown.py"
    if args.sub in ("trace", "all"):
        cmd_trace(args)
    if args.sub in ("extract", "all"):
        cmd_extract(args)
    if args.sub in ("diff", "all"):
        cmd_diff(args)
    if args.sub == "verify":
        cmd_verify(args)

if __name__ == "__main__":
    main()
