/** Docstring: Programs: address spaces (user.c), system calls
 * (linux_sys.c) and turns (task.c). docs/spec/portability.md, "Programs on
 * the ports". */
#ifndef PORT_USER_H
#define PORT_USER_H

#include "arch/common/port.h"

#define UPAGE 4096UL
#define UPAGE_UP(v) (((v) + UPAGE - 1UL) & ~(UPAGE - 1UL))

#define UPROT_READ 1u
#define UPROT_WRITE 2u
#define UPROT_EXEC 4u

/** Docstring: Exit codes for a program the kernel ends, as a shell reports
 * them: 128 plus the signal Linux would have sent. */
#define UEXIT_INTERRUPT 130
#define UEXIT_ILLEGAL 132
#define UEXIT_NO_MEMORY 137
#define UEXIT_FAULT 139

/** Docstring: Hook the program windows into the boot page table; runs before
 * the MMU is on. l1 maps one gigabyte per entry. */
void port_user_tables(unsigned long *l1);

/** Docstring: Address spaces. One is in use at a time; every call below and
 * the ELF loader act on that one. port_space_new returns 0 without memory. */
typedef struct uspace uspace_t;
uspace_t *port_space_shell(void);
uspace_t *port_space_new(void);
uspace_t *port_space_current(void);
void port_space_use(uspace_t *sp);
/** Docstring: One more user of a space, and one less: the last frees it. */
uspace_t *port_space_share(uspace_t *sp);
void port_space_delete(uspace_t *sp);
/** Docstring: Copy of the space in use; 0 without memory. */
uspace_t *port_space_fork(void);
/** Docstring: Free the memory in the shell's space, which nobody uses. */
void port_space_empty_shell(void);
/** Docstring: Entry stack of the loaded program; 0 after printing why not.
 * envp 0 gives the environment of a login. */
unsigned long port_user_stack(int argc, char **argv, char **envp);

/** Docstring: Address-space calls. Addresses are page aligned and results
 * negative Linux errno values on failure. */
long port_user_brk(unsigned long end);
long port_user_map(unsigned long addr, unsigned long len, unsigned prot, int fixed);
long port_user_unmap(unsigned long addr, unsigned long len);
long port_user_protect(unsigned long addr, unsigned long len, unsigned prot);
/** Docstring: Zero anonymous pages again; note that a mapping holds a file;
 * limit writable memory (0 for none). */
long port_user_discard(unsigned long addr, unsigned long len);
void port_user_mark_file(unsigned long addr);
void port_user_data_max(unsigned long bytes);
/** Docstring: 1 when every page of the range may be written. */
int port_user_writable(unsigned long p, unsigned long len);
/** Docstring: Copy into program memory whatever its protection. */
int port_user_poke(unsigned long va, const void *src, unsigned long len);

/** Docstring: End the running program, all its threads; does not return.
 * Callable from its system calls and from an interrupt that arrived while it was running. */
void port_user_exit(int code) __attribute__((noreturn));

/** Docstring: The same for exit (every thread or only the caller): its parent
 * sees an exit code, not a signal. */
void port_task_exit(int code, int whole_program) __attribute__((noreturn));
/** Docstring: Run the desktop (clock, pointer, dock) when it is due. The shell
 * does while it waits for a key; while a program runs in its place nobody
 * else would. Called where no kernel lock is held. */
void port_desktop_turn(void);
/** Docstring: End the foreground program and what it forked when Ctrl+C is
 * waiting on its terminal. */
void port_check_interrupt(void);
/** Docstring: The same from the terminal, while a program reads it. */
void port_terminal_signal(int group, int sig);
/** Docstring: Around a foreground program: its task state, and at its end the
 * wait for its threads. Returns the final exit code. */
void port_program_begin(const char *name);
int port_program_end(int code);

/** Docstring: 1 when va belongs to the running program: a kernel fault there is
 * the program's fault. */
int port_user_owns(unsigned long va);

/** Docstring: What the trap handler of a port calls for a program: a system
 * call (interrupts are masked again on return); a page fault that needed one of
 * UPROT_*; anything else, which ends the program with an exit code. cause is
 * the processor's number for it. */
void port_user_call(port_frame_t *f);
void port_user_touch(port_frame_t *f, unsigned long cause, unsigned long addr, unsigned need);
void port_user_fault(const port_frame_t *f, unsigned long cause, unsigned long addr, int code)
    __attribute__((noreturn));

/** Docstring: Interrupt taken while a program computed. */
void port_user_irq(port_frame_t *f);

/** Docstring: Dispatch the system call in f (PORT_NR_ARG, PORT_ARGS). */
long port_syscall(port_frame_t *f);
/** Docstring: Descriptor table and working directory of the current program.
 * With terminal set it also gets the terminal in line mode, given back at the
 * end. */
void port_syscall_start(int terminal);
void port_syscall_finish(int terminal);
/** Docstring: Descriptor table of a task: a new one, a copy of the current
 * one or the same one. 0 without memory. */
int port_files_new(int pid);
int port_files_fork(int pid);
void port_files_share(int pid);
void port_files_drop(int pid);
/** Docstring: Close what execve closes. */
void port_files_exec(void);
/** Docstring: 1 when the program may write there; the pages exist then. */
int port_user_out_ok(unsigned long p, unsigned long len);

/** Docstring: Turns (task.c). The kernel is never interrupted to run another
 * program: that happens where it waits, in yield, and on the tick while a
 * program computes. port_task_alone is 1 when nobody else can run. */
void port_tasks_init(void);
int port_task_alone(void);
/** Docstring: Wait for a child started with proc_spawn_elf; its exit code. */
int port_task_wait(int pid, const char *redirect);
/** Docstring: 1 when the current program may read the terminal. */
int port_task_has_terminal(void);
/** Docstring: The one graphics window: 1 when the current program holds it,
 * claim it (0 when another has it), give it back. */
int port_graphics_mine(void);
int port_graphics_claim(void);
void port_graphics_release(void);
/** Docstring: start.S: store the current stack in *save, continue on next. */
void port_switch(unsigned long *save, unsigned long next);
void port_task_first(void);
extern unsigned long port_user_ksp;

/** Docstring: Linux process calls (clone.c). Program pointers have been
 * checked; path, argv and envp are kernel copies. */
long port_clone(const port_frame_t *f, unsigned long flags, unsigned long stack,
                 unsigned long parent_tid, unsigned long tls, unsigned long child_tid);
long port_exec(port_frame_t *f, const char *path, int argc, char **argv, char **envp);
long port_wait4(long pid, int *status, long options);
long port_futex(const unsigned long *a);
long port_kill(long pid, long sig);
/** Docstring: Identity as programs see it: the shell's slot is 1. */
long port_group_pid(void);
long port_thread_id(void);
long port_parent_pid(void);
void port_clear_tid(unsigned long addr);
/** Docstring: Path of the running program (/proc/self/exe). */
const char *port_exe_path(void);
/** Docstring: Every thread has the working directory of the caller. */
void port_cwd_changed(void);

/** Docstring: start.S: enter a program, and unwind to the matching enter. */
long port_user_enter(unsigned long entry, unsigned long sp);
long port_user_resume(const void *frame, unsigned long sp, unsigned long tls);
void port_user_leave(long code) __attribute__((noreturn));

#endif
