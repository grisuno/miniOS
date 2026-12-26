/** Docstring: pledge.h -- the native sandbox: promises and unveiled paths
 * (docs/spec/philosophy.md, "pledge and unveil").
 *
 * State is kept per thread group and never widens. The system call
 * dispatchers ask pledge_check before a call runs; every handler that turns a
 * program's path into a file asks unveil_check with the resolved name. A
 * process that never called either pays one test per call.
 */
#ifndef PLEDGE_H
#define PLEDGE_H

/* What a path is wanted for, and what unveil granted. */
#define UNVEIL_R 1u
#define UNVEIL_W 2u
#define UNVEIL_X 4u
#define UNVEIL_C 8u

/* Longest promise string accepted, with its NUL. */
#define PLEDGE_STRING_MAX 256
/* Paths one process may unveil. */
#define UNVEIL_MAX 32

/* Lifecycle, called by proc_sec.c with the hooks of the same name. */
void pledge_inherit(int child, int parent);
void pledge_release(int pid);
void pledge_exec(int pid);

/* Judge system call n of the current program before it runs. Returns 0 to let
 * it run, 1 with the answer in *ret when it was refused and the program
 * promised "error"; otherwise a refusal ends the program. */
int pledge_check(long n, long a1, long a2, long a3, long *ret);
/* 1 when the current program is under pledge or unveil. Kernel objects are
 * refused to it: they call the kernel directly, where no promise holds. */
int pledge_active(void);
/* 0 when the current program may use a resolved path for all of want, else
 * -ENOENT (not unveiled) or -EACCES (unveiled for less). */
long unveil_check(const char *resolved, unsigned want);

/* The two system calls; arguments are program pointers. */
long sys_pledge(long promises, long execpromises);
long sys_unveil(long path, long permissions);

#endif
