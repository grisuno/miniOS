/** Docstring: State of the task slots, shared by task.c (turns, ends) and
 * clone.c (Linux process calls). */
#ifndef PORT_TASK_H
#define PORT_TASK_H

#include "kernel.h"
#include "sched.h"
#include "arch/common/user.h"

/** Docstring: Slot 1 stays empty: the shell's slot calls its program 1. */
#define FIRST_TASK 2
#define KSTACK_BYTES 32768UL
/** Docstring: In kill_code: somebody chose an exit code, which may be 0. */
#define KILL_MARK 0x10000
#define KILL_CODE(k) ((k) & 0xFFFF)

typedef struct {
    unsigned long sp, user_ksp;
    unsigned long entry, user_sp;
    unsigned long *kstack;
    uspace_t *space;
    char cwd[RAMDISK_FNAME_LEN];
    char exe[RAMDISK_FNAME_LEN];
    /** Docstring: Slot of the program's first thread. */
    int group;
    /** Docstring: Runs as a program or in a call from one: it may be unwound. */
    int in_program;
    /** Docstring: KILL_MARK and the exit code somebody else chose, or 0. */
    int kill_code;
    /** Docstring: Ended by exit, not by a signal. */
    int exited;
    /** Docstring: Its parent waits for it, so the terminal is its own. */
    int waited;
    /** Docstring: Forked by a program: wait4 collects it, not the shell. */
    int forked;
    /** Docstring: Belongs to the foreground program and its terminal. */
    int terminal;
    /** Docstring: Nobody will collect it. */
    int orphan;
    /** Docstring: Uses its parent's space until execve or its end (vfork). */
    int borrows;
    /** Docstring: Program that lent the graphics window, -1 for none. */
    int graphics_from;
    /** Docstring: Registers a forked task starts with, on its kernel stack. */
    void *resume;
    unsigned long tls;
    /** Docstring: Where to store the thread id at the start, and 0 at the end. */
    unsigned long set_tid, clear_tid;
    /** Docstring: Futex slept on, the time to give up, whether it was woken. */
    unsigned long futex, deadline_us;
    int woken;
} task_t;

extern task_t port_tasks[MAX_PROCS];

static inline int task_group(void) {
    return port_tasks[current_pid].group;
}

/** Docstring: 1 while the slot holds a task that has not ended. */
int port_alive(int pid);
/** Docstring: Reserve a slot with a kernel stack that starts in
 * port_task_first; space and descriptors are the caller's to add, then
 * port_slot_start. Negative errno when there is none. */
int port_slot_new(const char *name);
void port_slot_cancel(int pid);
void port_slot_start(int pid);
/** Docstring: Collect an ended child of the current program: pid or -1 for
 * any; forked selects whose child it is. -1 when none has ended. */
int port_reap(int pid, int forked, int *code, int *exited);
/** Docstring: waitid core for the ports: WNOWAIT peek, P_PID/P_PGID/P_ALL,
 * and exited-only reporting (the ports have no stopped state). */
long port_waitid(int idtype, long id, int options, int *pid_out,
                 int *code_out, int *exited_out, int *uid_out);
/** Docstring: End every thread of a program, but not the caller. */
void port_end_group(int group, int code, int exited);
/** Docstring: Wake futex waiters of the current space; how many woke. */
int port_futex_wake(unsigned long addr, int most);
/** Docstring: Highest number of threads of the group besides the caller. */
int port_group_others(void);

#endif
