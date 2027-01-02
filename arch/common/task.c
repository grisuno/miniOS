/** Docstring: Several user programs in turns, on one processor.
 *
 * Slot 0 is the shell and the program it runs in the foreground. Every other
 * slot is a program started by `run x &`, `mrun`, MINIOS_SYS_SPAWN or fork, or
 * one more thread of a program (clone.c). The
 * kernel is never interrupted to run another program: turns change in yield(),
 * which waiting code calls and the timer calls when it interrupts a program.
 * Kernel code therefore needs no locks against other programs as long as it
 * does not call yield() half way through a change.
 */
#include "ksignal.h"
#include "ktime.h"
#include "proc_sec.h"
#include "pledge.h"
#include "spawn.h"
#include "tty.h"
#include "vga_fb.h"
#include "drivers/kbd.h"
#include "arch/common/task.h"

#define KSTACK_ALIGN 16UL
/** Docstring: Written at the far end of a kernel stack; found changed, the
 * stack overflowed. */
#define KSTACK_MARK 0x4d694e694f53a64eUL
#define EXIT_KILLED 137
#define E_PERM (-1)
#define E_SRCH (-3)
#define E_AGAIN (-11)
#define E_NOMEM (-12)
#define KEY_CTRL_C 0x03
#define SHELL_NAME "shell"

task_t port_tasks[MAX_PROCS];
#define tasks port_tasks
static int graphics_on, graphics_pid;

void vga_mode_set(int on) { graphics_on = on; }
int vga_mode_is_active(void) { return graphics_on; }

int port_alive(int pid) {
    return pid >= 0 && pid < MAX_PROCS && procs[pid].state != PROC_FREE && procs[pid].state != PROC_ZOMBIE;
}

/** Docstring: The window belongs to a program, whichever thread asks. */
int port_graphics_mine(void) {
    return graphics_on && graphics_pid == task_group();
}

int port_graphics_claim(void) {
    const int me = task_group();
    int from = -1;
    if (graphics_on && graphics_pid != me && port_alive(graphics_pid)) {
        if (!tasks[me].waited || procs[me].parent_pid != graphics_pid) return 0;
        from = graphics_pid;
    }
    if (!port_graphics_mine()) tasks[me].graphics_from = from;
    graphics_pid = me;
    return 1;
}

void port_graphics_release(void) {
    const int me = task_group();
    int from = tasks[me].graphics_from;
    if (!port_graphics_mine()) return;
    tasks[me].graphics_from = -1;
    if (from >= 0 && port_alive(from)) {
        graphics_pid = from;
        return;
    }
    vga_mode_set(0);
    kbd_raw_mode_set(0);
    kbd_flush_all();
    vga_fb_set_gfx_mode(0);
}

void port_tasks_init(void) {
    int i;
    for (i = 0; i < MAX_PROCS; i++) {
        procs[i].pid = i;
        tasks[i].graphics_from = -1;
    }
    procs[0].state = PROC_RUNNING;
    procs[0].parent_pid = -1;
    kstrcpy(procs[0].name, SHELL_NAME);
    tasks[0].space = port_space_shell();
}

proc_t *proc_get(int pid) {
    if (pid < 0 || pid >= MAX_PROCS) return 0;
    return &procs[pid];
}

/** Docstring: Futex waiters whose time is up. */
static void wake_due(void) {
    unsigned long now = 0;
    int i;
    for (i = 0; i < MAX_PROCS; i++) {
        if (procs[i].state != PROC_BLOCKED) continue;
        if (!now) now = ktime_us();
        if (now >= tasks[i].deadline_us) procs[i].state = PROC_READY;
    }
}

static int next_ready(void) {
    int i;
    wake_due();
    for (i = 1; i < MAX_PROCS; i++) {
        int pid = (current_pid + i) % MAX_PROCS;
        if (procs[pid].state == PROC_READY) return pid;
    }
    return -1;
}

int port_task_alone(void) {
    return next_ready() < 0;
}

/** Docstring: Give the others a turn. A program that was ended meanwhile does
 * not come back from here. */
void yield(void) {
    const int me = current_pid;
    task_t *from = &tasks[me], *to;
    unsigned long flags;
    int next;
    if (from->kill_code && from->in_program) port_user_exit(KILL_CODE(from->kill_code));
    next = next_ready();
    if (next < 0) {
        arch_cpu_relax();
        return;
    }
    to = &tasks[next];
    if (from->kstack && *from->kstack != KSTACK_MARK) {
        kprintf("arm64: kernel stack of %s overflowed\n", procs[me].name);
        for (;;) arch_halt();
    }
    flags = arch_irq_save();
    if (procs[me].state == PROC_RUNNING) procs[me].state = PROC_READY;
    procs[next].state = PROC_RUNNING;
    from->user_ksp = port_user_ksp;
    kstrcpy(from->cwd, fs_cwd);
    port_user_ksp = to->user_ksp;
    kstrcpy(fs_cwd, to->cwd);
    current_pid = next;
    port_space_use(to->space);
    port_switch(&from->sp, to->sp);
    if (from->kill_code && from->in_program) port_user_exit(KILL_CODE(from->kill_code));
    arch_irq_restore(flags);
}

void schedule(void) {
    yield();
}

void port_desktop_turn(void) {
    static int busy;
    if (busy || !tasks[0].in_program) return;
    busy = 1;
    vga_fb_poll_tick();
    busy = 0;
}

/** Docstring: Turn waiting kernel loops into turns for others. The shell polls
 * the keyboard and draws the desktop between turns, so it keeps the processor
 * for a round of polls first. */
int idle_rest(int (*pending)(void)) {
    (void)pending;
    arch_wait();
    return 0;
}

void arch_wait(void) {
    static unsigned polls;
    if ((++polls & 0xFFu) != 0) {
        arch_cpu_relax();
        return;
    }
    yield();
    port_desktop_turn();
}

int port_group_others(void) {
    int i, n = 0;
    for (i = 0; i < MAX_PROCS; i++)
        if (i != current_pid && port_alive(i) && tasks[i].group == task_group()) n++;
    return n;
}

void port_end_group(int group, int code, int exited) {
    int i;
    for (i = 0; i < MAX_PROCS; i++) {
        if (i == current_pid || !port_alive(i) || tasks[i].group != group) continue;
        tasks[i].kill_code = KILL_MARK | code;
        if (procs[i].state == PROC_BLOCKED) procs[i].state = PROC_READY;
    }
    tasks[group].exited = exited;
}

void port_user_exit(int code) {
    arch_irq_disable();
    if (!tasks[current_pid].kill_code) port_end_group(task_group(), code, 0);
    port_user_leave(code);
}

void port_task_exit(int code, int whole_program) {
    arch_irq_disable();
    if (whole_program) port_end_group(task_group(), code, 1);
    else if (current_pid == task_group()) tasks[current_pid].exited = 1;
    port_user_leave(code);
}

int port_futex_wake(unsigned long addr, int most) {
    static int first;
    int i, n = 0;
    for (i = 0; i < MAX_PROCS && n < most; i++) {
        const int pid = (first + i) % MAX_PROCS;
        if (procs[pid].state != PROC_BLOCKED || tasks[pid].futex != addr ||
            tasks[pid].space != tasks[current_pid].space) continue;
        tasks[pid].woken = 1;
        procs[pid].state = PROC_READY;
        n++;
    }
    first = (first + 1) % MAX_PROCS;
    return n;
}

/** Docstring: 1 when Ctrl+C is waiting for the program of this task, taken
 * from the keyboard. */
static int interrupt_waiting(void) {
    if (current_pid && !tasks[current_pid].terminal) return 0;
    if (port_graphics_mine() || !(console_tty.lflag & TTY_ISIG)) return 0;
    if (console_peek() != console_tty.cc[TTY_VINTR]) return 0;
    console_getc();
    vga_puts("^C\n");
    return 1;
}

/** Docstring: End what the shell runs in the foreground, except the caller. */
static void end_foreground(int code) {
    int i;
    for (i = 0; i < MAX_PROCS; i++)
        if ((i == 0 && tasks[0].in_program) || (i && port_alive(i) && tasks[i].terminal && tasks[i].group == i))
            port_end_group(i, code, 0);
}

void port_check_interrupt(void) {
    port_desktop_turn();
    if (!tasks[current_pid].in_program || !interrupt_waiting()) return;
    end_foreground(UEXIT_INTERRUPT);
    port_user_exit(UEXIT_INTERRUPT);
}

void port_terminal_signal(int group, int sig) {
    (void)group;
    if (current_pid == 0 || tasks[current_pid].terminal) end_foreground(128 + sig);
    port_user_exit(128 + sig);
}

/** Docstring: What a C library waits for in pthread_join. */
static void thread_gone(task_t *t) {
    if (t->clear_tid && port_user_out_ok(t->clear_tid, sizeof(int))) {
        *(volatile int *)t->clear_tid = 0;
        port_futex_wake(t->clear_tid, MAX_PROCS);
    }
    t->clear_tid = 0;
}

/** Docstring: End of a program's first thread: wait for the others, then let
 * go of the window and the children. Returns the program's exit code. */
static int group_finish(int code) {
    task_t *t = &tasks[current_pid];
    int i;
    t->in_program = 0;
    arch_irq_enable();
    thread_gone(t);
    while (port_group_others()) {
        if (interrupt_waiting()) end_foreground(UEXIT_INTERRUPT);
        yield();
    }
    if (t->kill_code) code = KILL_CODE(t->kill_code);
    t->kill_code = 0;
    proc_sec_release(current_pid);
    port_graphics_release();
    for (i = FIRST_TASK; i < MAX_PROCS; i++) {
        if (procs[i].state == PROC_FREE || procs[i].parent_pid != current_pid) continue;
        if (current_pid == 0 && !tasks[i].forked) continue;
        procs[i].parent_pid = 0;
        tasks[i].waited = tasks[i].terminal = 0;
        tasks[i].orphan = 1;
    }
    return code;
}

int port_program_end(int code) {
    task_t *t = &tasks[current_pid];
    code = group_finish(code);
    if (t->space != port_space_shell()) {
        port_space_use(port_space_shell());
        port_space_delete(t->space);
        t->space = port_space_shell();
    }
    return code;
}

void port_cwd_changed(void) {
    int i;
    for (i = 0; i < MAX_PROCS; i++)
        if (i != current_pid && port_alive(i) && tasks[i].group == task_group()) kstrcpy(tasks[i].cwd, fs_cwd);
}

/** Docstring: First thing a new task's kernel stack runs. Never returns: the
 * slot waits as a zombie until its parent collects the exit code, or until the
 * next look for a free slot when it has none. */
void port_task_first(void) {
    const int me = current_pid;
    task_t *t = &tasks[me];
    int code;
    t->in_program = 1;
    if (t->set_tid) port_user_poke(t->set_tid, &me, sizeof(me));
    if (t->kill_code) code = KILL_CODE(t->kill_code);
    else if (t->entry) code = (int)port_user_enter(t->entry, t->user_sp);
    else code = (int)port_user_resume(t->resume, t->user_sp, t->tls);
    if (t->group == me) {
        code = group_finish(code);
    } else {
        t->in_program = 0;
        arch_irq_enable();
        thread_gone(t);
    }
    port_syscall_finish(0);
    arch_irq_disable();
    port_space_use(port_space_shell());
    port_space_delete(t->space);
    t->space = port_space_shell();
    t->borrows = 0;
    procs[me].exit_code = code;
    {
        int grp = t->group;
        if (grp >= 0 && grp < MAX_PROCS && grp != me &&
            procs[grp].state != PROC_FREE) {
            procs[grp].cpu_ticks += procs[me].cpu_ticks;
        } else {
            int pp = procs[me].parent_pid;
            if (pp >= 0 && pp < MAX_PROCS && pp != me &&
                procs[pp].state != PROC_FREE)
                procs[pp].child_cpu_ticks += procs[me].cpu_ticks;
        }
    }
    procs[me].state = PROC_ZOMBIE;
    for (;;) yield();
}

static void slot_free(int pid) {
    proc_sec_release(pid);
    kfree_aligned(tasks[pid].kstack);
    tasks[pid].kstack = 0;
    procs[pid].state = PROC_FREE;
}

/** Docstring: Slots of ended tasks nobody collects: threads and orphans. */
static void bury(void) {
    int i;
    for (i = FIRST_TASK; i < MAX_PROCS; i++)
        if (i != current_pid && procs[i].state == PROC_ZOMBIE && (tasks[i].group != i || tasks[i].orphan))
            slot_free(i);
}

int port_slot_new(const char *name) {
    const char *base = name, *p;
    unsigned long *frame;
    task_t *t;
    int pid;
    bury();
    for (pid = FIRST_TASK; pid < MAX_PROCS && procs[pid].state != PROC_FREE; pid++) {}
    if (pid == MAX_PROCS) return E_AGAIN;
    t = &tasks[pid];
    kmemset(t, 0, sizeof(*t));
    t->graphics_from = -1;
    t->group = pid;
    t->kstack = kmalloc_aligned(KSTACK_BYTES, KSTACK_ALIGN);
    if (!t->kstack) return E_NOMEM;
    *t->kstack = KSTACK_MARK;
    t->resume = (char *)t->kstack + KSTACK_BYTES - PORT_USER_BYTES;
    frame = t->kstack + (KSTACK_BYTES - PORT_USER_BYTES - PORT_SWITCH_BYTES) / sizeof(*frame);
    kmemset(frame, 0, PORT_SWITCH_BYTES);
    frame[PORT_SWITCH_LR] = (unsigned long)port_task_first;
    t->sp = (unsigned long)frame;
    kstrcpy(t->cwd, fs_cwd);
    for (p = name; *p; p++)
        if (*p == '/') base = p + 1;
    kmemset(procs[pid].name, 0, sizeof(procs[pid].name));
    kstrncpy(procs[pid].name, base, sizeof(procs[pid].name) - 1);
    procs[pid].parent_pid = current_pid;
    procs[pid].cred = procs[current_pid].cred;
    procs[pid].nice = procs[current_pid].nice;
    procs[pid].exit_code = 0;
    procs[pid].pgid = pid;
    procs[pid].cpu_ticks = 0;
    procs[pid].child_cpu_ticks = 0;
    return pid;
}

void port_slot_cancel(int pid) {
    port_files_drop(pid);
    port_space_delete(tasks[pid].space);
    slot_free(pid);
}

void port_slot_start(int pid) {
    procs[pid].state = PROC_READY;
}

int proc_spawn_elf(const char *name, void *data, unsigned size, int argc, char **argv) {
    uspace_t *mine = tasks[current_pid].space;
    char *only[2];
    task_t *t;
    int pid = port_slot_new(name), rc = E_NOMEM;
    if (pid < 0) return pid;
    t = &tasks[pid];
    t->space = port_space_new();
    if (t->space && port_files_new(pid)) {
        only[0] = (char *)name;
        only[1] = 0;
        rc = E_PERM;
        port_space_use(t->space);
        t->entry = (unsigned long)load_exec_elf(data, size);
        if (t->entry) t->user_sp = port_user_stack(argc > 0 ? argc : 1, argc > 0 ? argv : only, 0);
        port_space_use(mine);
    }
    if (!t->entry || !t->user_sp) {
        port_slot_cancel(pid);
        return rc;
    }
    if (kstrlen(name) + sizeof("/bin/") <= sizeof(t->exe)) ksprintf(t->exe, kstrchr(name, '/') ? "%s" : "/bin/%s", name);
    proc_sec_set_args(pid, argc > 0 ? argc : 1, argc > 0 ? argv : only);
    pledge_inherit(pid, current_pid);
    pledge_exec(pid);
    port_slot_start(pid);
    return pid;
}

int port_reap(int pid, int forked, int *code, int *exited) {
    int i;
    bury();
    for (i = FIRST_TASK; i < MAX_PROCS; i++) {
        if (procs[i].state != PROC_ZOMBIE || procs[i].parent_pid != task_group()) continue;
        if (tasks[i].orphan || tasks[i].forked != forked || (pid != -1 && pid != i)) continue;
        *code = procs[i].exit_code;
        if (exited) *exited = tasks[i].exited;
        slot_free(i);
        return i;
    }
    return -1;
}

int shell_nchildren(void) {
    int i, n = 0;
    bury();
    for (i = FIRST_TASK; i < MAX_PROCS; i++)
        if (procs[i].state != PROC_FREE && procs[i].parent_pid == current_pid && !tasks[i].orphan &&
            !tasks[i].forked && tasks[i].group == i) n++;
    return n;
}

int shell_reap_nb(int *pid_out, int *code_out) {
    int code = 0, pid = port_reap(-1, 0, &code, 0);
    if (pid < 0) return 0;
    if (pid_out) *pid_out = pid;
    if (code_out) *code_out = code;
    return 1;
}

int shell_reap_one(int pid, int *code_out) {
    int code = 0;
    if (port_reap(pid, 0, &code, 0) < 0) return 0;
    if (code_out) *code_out = code;
    return 1;
}

/** Docstring: End a program with an exit code. It stops at its next turn. */
static int end_task(int pid, int code) {
    if (pid < FIRST_TASK || !port_alive(pid)) return E_SRCH;
    if (tasks[pid].group == task_group()) port_user_exit(code);
    port_end_group(tasks[pid].group, code, 0);
    return 0;
}

int do_kill(int pid) {
    return end_task(pid, EXIT_KILLED);
}

int do_setpgid(int pid, int pgid) {
    if (!port_alive(pid)) return E_SRCH;
    procs[pid].pgid = pgid;
    return 0;
}

/** Docstring: Only signals that end a program exist here; stopping one does
 * not. */
int signal_send_pgrp(int pgid, int sig) {
    int i, rc = E_SRCH;
    if (sig == LINUX_SIGTSTP || sig == LINUX_SIGCONT) return E_PERM;
    for (i = FIRST_TASK; i < MAX_PROCS; i++)
        if (i != current_pid && port_alive(i) && procs[i].pgid == pgid) rc = end_task(i, 128 + sig);
    if (port_alive(current_pid) && current_pid >= FIRST_TASK && procs[current_pid].pgid == pgid)
        rc = end_task(current_pid, 128 + sig);
    return rc;
}

int port_task_has_terminal(void) {
    return current_pid == 0 || tasks[task_group()].waited || tasks[current_pid].terminal ||
           (console_tty.fg_pgrp != 0 && console_tty.fg_pgrp == procs[current_pid].pgid);
}

/** Docstring: Wait for a child, its output going to a file when redirect names
 * one. Ctrl+C and the window's close button end the child, not the caller. A
 * caller that is itself ended stays until the child and the file are done. */
int port_task_wait(int pid, const char *redirect) {
    task_t *mine = &tasks[current_pid];
    const int was_in_program = mine->in_program;
    int code = 0, capture;
    tasks[pid].waited = 1;
    mine->in_program = 0;
    capture = redirect && redirect[0] && redirect_begin();
    while (port_reap(pid, 0, &code, 0) < 0) {
        vga_fb_wait_tick();
        if (mine->kill_code) {
            end_task(pid, KILL_CODE(mine->kill_code));
        } else if (wm_close_pending()) {
            wm_clear_close();
            end_task(pid, UEXIT_INTERRUPT);
        } else if (!(graphics_on && graphics_pid == pid) && console_peek() == KEY_CTRL_C) {
            console_getc();
            kprintf("^C\n");
            end_task(pid, UEXIT_INTERRUPT);
        }
        yield();
    }
    if (capture && redirect_commit(redirect, 0) != 0) kprintf("spawn: cannot write %s\n", redirect);
    mine->in_program = was_in_program;
    return code;
}

/** Docstring: Run a loaded image as a child of the caller and wait for it. */
int spawn_execute(const char *resolved, const char *redirect, unsigned char *data,
                  unsigned data_size, int argc, char **kargv, const char **uargv_fallback) {
    int pid = proc_spawn_elf(resolved, data, data_size, argc, kargv);
    (void)uargv_fallback;
    return pid < 0 ? pid : port_task_wait(pid, redirect);
}

/** Docstring: The naps of sched.h. This port has one processor and its yield
 * already sleeps to the next interrupt when nothing is ready, so a nap is a
 * yield and posting has nobody to wake. */
unsigned io_event_seq(void) {
    return 0;
}

void io_event_post(void) {}

void io_event_nap(unsigned seq) {
    (void)seq;
    yield();
}

void tick_nap(void) {
    yield();
}

/** Docstring: Regions are not listed here; the file reads empty. */
unsigned arch_proc_maps(char *buf, unsigned cap) {
    (void)buf;
    (void)cap;
    return 0;
}
