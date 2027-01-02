/** Docstring: Linux process calls of the device-tree ports: clone, execve, wait4,
 * kill and futex. docs/spec/portability.md, "fork, exec and threads".
 *
 * Kernel code runs until it calls yield(), so the tables need no locks. A call
 * that owns memory while it may wait clears in_program: a program ended
 * meanwhile then stops after the call has cleaned up.
 */
#include "kernel.h"
#include "ktime.h"
#include "futex.h"
#include "proc_sec.h"
#include "arch/common/task.h"

#define E_NOENT (-2)
#define E_SRCH (-3)
#define E_NOEXEC (-8)
#define E_CHILD (-10)
#define E_AGAIN (-11)
#define E_NOMEM (-12)
#define E_INVAL (-22)
#define E_NOSYS (-38)
#define E_TIMEDOUT (-110)

#define CLONE_SIGNAL_MASK 0xFFUL
#define CLONE_FS 0x200UL
#define CLONE_SIGHAND 0x800UL
#define CLONE_VFORK 0x4000UL
#define CLONE_THREAD 0x10000UL
#define CLONE_SYSVSEM 0x40000UL
#define CLONE_SETTLS 0x80000UL
#define CLONE_PARENT_SETTID 0x100000UL
#define CLONE_CHILD_CLEARTID 0x200000UL
#define CLONE_DETACHED 0x400000UL
#define CLONE_CHILD_SETTID 0x1000000UL
#define CLONE_KNOWN ((unsigned long)CLONE_VM | (unsigned long)CLONE_FILES | CLONE_SIGNAL_MASK | CLONE_FS | CLONE_SIGHAND | \
                     CLONE_VFORK | CLONE_THREAD | CLONE_SYSVSEM | CLONE_SETTLS | \
                     CLONE_PARENT_SETTID | CLONE_CHILD_CLEARTID | CLONE_DETACHED | CLONE_CHILD_SETTID)
#define CLONE_THREAD_NEEDS ((unsigned long)CLONE_VM | (unsigned long)CLONE_FILES | CLONE_SIGHAND)

#define WNOHANG 1
#define WUNTRACED 2
#define SIG_CHLD 17
#define SIG_CONT 18
#define SIG_URG 23
#define SIG_WINCH 28
#define SIG_MAX 64
#define TICK_US 10000UL
#define NO_DEADLINE (~0UL)
#define PROC_SELF_EXE "/proc/self/exe"

static task_t *self(void) {
    return &port_tasks[current_pid];
}

int proc_group_of(int pid) {
    return port_tasks[pid].group;
}

long port_group_pid(void) {
    return task_group() ? task_group() : 1;
}

long port_thread_id(void) {
    return current_pid ? current_pid : 1;
}

long port_parent_pid(void) {
    const int group = task_group();
    if (!port_tasks[group].forked) return 0;
    return procs[group].parent_pid ? procs[group].parent_pid : 1;
}

void port_clear_tid(unsigned long addr) {
    self()->clear_tid = addr;
}

const char *port_exe_path(void) {
    return port_tasks[task_group()].exe;
}

/** Docstring: 1 for the three mixes a C library asks for: threads, vfork and
 * fork. */
static int clone_known(unsigned long flags) {
    if (flags & ~CLONE_KNOWN) return 0;
    if (flags & CLONE_THREAD) return (flags & CLONE_THREAD_NEEDS) == CLONE_THREAD_NEEDS && !(flags & CLONE_VFORK);
    return (flags & CLONE_VM) ? (flags & CLONE_VFORK) != 0 : !(flags & (CLONE_SIGHAND | CLONE_FILES));
}

/** Docstring: Wait until a vfork child stops using our space. A parent that is
 * ended meanwhile ends the child first. */
static void wait_borrower(int pid) {
    task_t *me = self();
    me->in_program = 0;
    while (port_tasks[pid].borrows) {
        if (me->kill_code) port_end_group(pid, KILL_CODE(me->kill_code), 0);
        yield();
    }
    me->in_program = 1;
}

long port_clone(const port_frame_t *f, unsigned long flags, unsigned long stack,
                 unsigned long parent_tid, unsigned long tls, unsigned long child_tid) {
    const int thread = (flags & CLONE_THREAD) != 0;
    unsigned long live_sp, live_tls;
    port_frame_t *start;
    task_t *t;
    int pid;
    if (!clone_known(flags) || (thread && !stack)) return E_INVAL;
    pid = port_slot_new(procs[current_pid].name);
    if (pid < 0) return pid;
    t = &port_tasks[pid];
    t->space = (flags & CLONE_VM) ? port_space_share(port_space_current()) : port_space_fork();
    if (!t->space) {
        port_slot_cancel(pid);
        return E_NOMEM;
    }
    if (thread) port_files_share(pid);
    else if (!port_files_fork(pid)) {
        port_slot_cancel(pid);
        return E_NOMEM;
    }
    port_user_regs_get(f, &live_sp, &live_tls);
    start = t->resume;
    kmemcpy(start, f, PORT_USER_BYTES);
    PORT_ARGS(start)[0] = 0;
    t->user_sp = stack ? stack : live_sp;
    t->tls = (flags & CLONE_SETTLS) ? tls : live_tls;
    if (flags & CLONE_CHILD_SETTID) t->set_tid = child_tid;
    if (flags & CLONE_CHILD_CLEARTID) t->clear_tid = child_tid;
    kstrcpy(t->exe, port_exe_path());
    proc_sec_inherit(pid, current_pid);
    t->terminal = current_pid == 0 || self()->terminal;
    if (thread) t->group = task_group();
    else {
        t->forked = 1;
        t->borrows = (flags & CLONE_VM) != 0;
    }
    procs[pid].parent_pid = task_group();
    procs[pid].pgid = procs[current_pid].pgid;
    if (flags & CLONE_PARENT_SETTID) *(int *)parent_tid = pid;
    port_slot_start(pid);
    if (t->borrows) wait_borrower(pid);
    return pid;
}

/** Docstring: Absolute name of a program, for /proc/self/exe. A name without
 * a slash came from the shell, which found it in /bin. */
static void exe_name(char *out, const char *name) {
    char resolved[RAMDISK_FNAME_LEN];
    out[0] = 0;
    if (!kstrchr(name, '/')) {
        if (kstrlen(name) + sizeof("/bin/") <= RAMDISK_FNAME_LEN) ksprintf(out, "/bin/%s", name);
    } else if (fs_resolve(name, resolved, sizeof(resolved)) && kstrlen(resolved) + 2U <= RAMDISK_FNAME_LEN) {
        ksprintf(out, "/%s", resolved[0] == '/' ? resolved + 1 : resolved);
    }
}

void port_program_begin(const char *name) {
    task_t *t = self();
    exe_name(t->exe, name);
    t->exited = 0;
    t->clear_tid = 0;
    t->kill_code = 0;
    t->in_program = 1;
}

/** Docstring: Load the file into a new space. Returns its entry with the
 * stack in *sp and the space in use, or a negative errno with nothing changed. */
static long exec_load(const char *path, int argc, char **argv, char **envp, unsigned long *sp) {
    uspace_t *old = port_space_current(), *fresh;
    unsigned char *data = 0;
    unsigned size = 0;
    void *entry = 0;
    if (shell_read_elf_bytes(path, &data, &size)) return E_NOENT;
    if (size < sizeof(Elf64_Ehdr) || data[0] != 0x7F || data[1] != 'E' || data[2] != 'L' || data[3] != 'F') {
        kfree(data);
        return E_NOEXEC;
    }
    fresh = port_space_new();
    if (!fresh) {
        kfree(data);
        return E_NOMEM;
    }
    port_space_use(fresh);
    entry = load_exec_elf(data, size);
    kfree(data);
    *sp = entry ? port_user_stack(argc, argv, envp) : 0;
    if (*sp) return (long)(unsigned long)entry;
    port_space_use(old);
    port_space_delete(fresh);
    return E_NOEXEC;
}

long port_exec(port_frame_t *f, const char *path, int argc, char **argv, char **envp) {
    task_t *t = self();
    uspace_t *old = t->space;
    char exe[RAMDISK_FNAME_LEN];
    const char *base, *p;
    unsigned long sp = 0;
    long entry;
    if (port_group_others()) return E_AGAIN;
    if (kstrcmp(path, PROC_SELF_EXE) == 0) path = port_exe_path();
    exe_name(exe, path);
    t->in_program = 0;
    entry = exec_load(path, argc, argv, envp, &sp);
    t->in_program = 1;
    if (entry < 0) return entry;
    t->space = port_space_current();
    if (current_pid == 0 && old == port_space_shell()) port_space_empty_shell();
    else port_space_delete(old);
    t->borrows = 0;
    t->clear_tid = 0;
    kstrcpy(t->exe, exe);
    port_files_exec();
    proc_sec_exec(current_pid);
    proc_sec_set_args(current_pid, argc, argv);
    if (current_pid) {
        for (base = p = exe; *p; p++)
            if (*p == '/') base = p + 1;
        kmemset(procs[current_pid].name, 0, sizeof(procs[current_pid].name));
        kstrncpy(procs[current_pid].name, base, sizeof(procs[current_pid].name) - 1);
    }
    kmemset(f, 0, PORT_USER_BYTES);
    port_user_regs_start(f, (unsigned long)entry, sp);
    return 0;
}

static int has_children(long pid) {
    int i;
    for (i = FIRST_TASK; i < MAX_PROCS; i++)
        if (procs[i].state != PROC_FREE && port_tasks[i].forked && !port_tasks[i].orphan &&
            procs[i].parent_pid == task_group() && (pid == -1 || pid == i)) return 1;
    return 0;
}

/** Docstring: Nothing else to do: let the others run, or sleep to the next
 * interrupt when there are none. */
static void idle(void) {
    yield();
    port_check_interrupt();
    if (port_task_alone()) arch_halt();
}

/** Docstring: Whether child pid matches waitid's idtype/id filter. */
static int port_waitid_match(int pid, int idtype, long id) {
    if (idtype == LINUX_P_ALL) return 1;
    if (idtype == LINUX_P_PID) return pid == (int)id;
    if (idtype == LINUX_P_PGID) {
        int pg = id == 0 ? procs[task_group()].pgid : (int)id;
        return procs[pid].pgid == pg;
    }
    return 0;
}

/** Docstring: 1 while any matching child exists for waitid. */
static int port_waitid_has_child(int idtype, long id, int options) {
    int i;
    for (i = FIRST_TASK; i < MAX_PROCS; i++) {
        if (procs[i].state == PROC_FREE) continue;
        if (procs[i].parent_pid != task_group()) continue;
        if (!port_tasks[i].forked || port_tasks[i].orphan) continue;
        if (procs[i].state == PROC_ZOMBIE && !(options & LINUX_WEXITED)) continue;
        if (!port_waitid_match(i, idtype, id)) continue;
        return 1;
    }
    return 0;
}

long port_waitid(int idtype, long id, int options, int *pid_out,
                 int *code_out, int *exited_out, int *uid_out) {
    for (;;) {
        int i;
        for (i = FIRST_TASK; i < MAX_PROCS; i++) {
            int code = 0, exited = 0;
            if (procs[i].state != PROC_ZOMBIE ||
                procs[i].parent_pid != task_group()) continue;
            if (!port_tasks[i].forked || port_tasks[i].orphan) continue;
            if (!(options & LINUX_WEXITED)) continue;
            if (!port_waitid_match(i, idtype, id)) continue;
            if (pid_out) *pid_out = i;
            if (uid_out) *uid_out = procs[i].cred.uid;
            if (options & LINUX_WNOWAIT) {
                if (code_out) *code_out = procs[i].exit_code;
                if (exited_out) *exited_out = port_tasks[i].exited ? 1 : 0;
                return 0;
            }
            if (port_reap(i, 1, &code, &exited) != i) return E_CHILD;
            if (code_out) *code_out = code;
            if (exited_out) *exited_out = exited ? 1 : 0;
            return 0;
        }
        if (!port_waitid_has_child(idtype, id, options)) return E_CHILD;
        if (options & LINUX_WNOHANG) {
            if (pid_out) *pid_out = 0;
            return 0;
        }
        idle();
    }
}

long port_wait4(long pid, int *status, long options) {
    int code = 0, exited = 0, got;
    if (options & ~(long)(WNOHANG | WUNTRACED)) return E_INVAL;
    if (pid != -1 && (pid < FIRST_TASK || pid >= MAX_PROCS)) return E_CHILD;
    for (;;) {
        got = port_reap((int)pid, 1, &code, &exited);
        if (got >= 0) break;
        if (!has_children(pid)) return E_CHILD;
        if (options & WNOHANG) return 0;
        idle();
    }
    if (status) *status = !exited && code > 128 ? code - 128 : (code & 0xFF) << 8;
    return got;
}

long port_kill(long pid, long sig) {
    int target = pid == 1 ? 0 : (int)pid;
    if (sig < 0 || sig > SIG_MAX) return E_INVAL;
    if (pid <= 0) return E_NOSYS;
    if (pid >= MAX_PROCS || !port_alive(target)) return E_SRCH;
    target = port_tasks[target].group;
    if (target == 0 && !port_tasks[0].in_program && task_group() != 0) return E_SRCH;
    if (procs[current_pid].cred.euid != 0 && procs[current_pid].cred.euid != procs[target].cred.uid) return -1;
    if (sig == 0 || sig == SIG_CHLD || sig == SIG_CONT || sig == SIG_URG || sig == SIG_WINCH) return 0;
    if (target == task_group()) port_user_exit(128 + (int)sig);
    port_end_group(target, 128 + (int)sig, 0);
    return 0;
}

/** Docstring: Sleep until woken, the time is up or the program is ended (yield
 * does not return then). A waiter gets no turns meanwhile. */
static long futex_sleep(unsigned long addr, unsigned long deadline) {
    task_t *t = self();
    t->futex = addr;
    t->deadline_us = deadline;
    t->woken = 0;
    procs[current_pid].state = PROC_BLOCKED;
    while (procs[current_pid].state == PROC_BLOCKED) {
        yield();
        if (procs[current_pid].state != PROC_BLOCKED) break;
        port_check_interrupt();
        arch_halt();
    }
    procs[current_pid].state = PROC_RUNNING;
    t->futex = 0;
    if (t->kill_code && t->in_program) port_user_exit(KILL_CODE(t->kill_code));
    return t->woken ? 0 : E_TIMEDOUT;
}

/** Docstring: futex(addr, op, value, timeout, -, mask). The timeout is
 * relative for WAIT and a moment for WAIT_BITSET. */
long port_futex(const unsigned long *a) {
    const int cmd = (int)(a[1] & 0x7FUL);
    const int absolute = cmd == LINUX_FUTEX_WAIT_BITSET;
    unsigned long deadline = NO_DEADLINE;
    if (a[0] & 3UL) return E_INVAL;
    if (cmd == LINUX_FUTEX_WAKE || cmd == LINUX_FUTEX_WAKE_BITSET) return port_futex_wake(a[0], (int)a[2]);
    if (cmd != LINUX_FUTEX_WAIT && !absolute) return E_NOSYS;
    if (!user_range_ok(a[0], sizeof(int))) return EFAULT;
    if (a[3]) {
        const long *t = (const long *)a[3];
        unsigned long now = ktime_us(), us;
        if (!user_range_ok(a[3], 2 * sizeof(long))) return EFAULT;
        if (t[0] < 0 || t[1] < 0 || t[1] > 999999999L) return E_INVAL;
        us = (unsigned long)t[0] > NO_DEADLINE / 4000000UL ? NO_DEADLINE / 4UL
                                                             : (unsigned long)t[0] * 1000000UL + ((unsigned long)t[1] + 999UL) / 1000UL;
        if (absolute) {
            unsigned long clock = (a[1] & LINUX_FUTEX_CLOCK_REALTIME) ? wall_us_now() : now;
            us = us > clock ? us - clock : 0;
        }
        deadline = now + us;
    }
    if (*(const volatile int *)a[0] != (int)a[2]) return E_AGAIN;
    return futex_sleep(a[0], deadline);
}
