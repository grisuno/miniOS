/** Docstring: Process services of the device-tree ports that are data or refusals.
 *
 * Programs and their turns are in task.c. This file owns the tables the shared
 * code reads and answers what the port does not have with a failure and a
 * reason, never with a pretended success.
 */
#include "kernel.h"
#include "sched.h"
#include "sanitize.h"
#include "spawn.h"
#include "arch/common/user.h"

#define EPERM_NOPROC (-1)
#define ESRCH_NOPROC (-3)

cpu_t cpus[MAX_CPUS];
int cpu_count = 1;
/** Docstring: Idle time is not measured here. */
volatile unsigned long cpu_idle_ticks[MAX_CPUS];
void vga_gfx_ran_set(int on) { (void)on; }
proc_t procs[MAX_PROCS];
int proc_count = 1;
volatile uint64_t sys_ticks;
volatile int user_program_active;
spinlock_t sched_lock = SPINLOCK_INIT;
volatile unsigned long smp_dispatches[MAX_CPUS];
volatile unsigned long smp_idle_polls[MAX_CPUS];
volatile unsigned smp_dbg_bad_gs;
unsigned long g_brk, g_brk_limit, user_mmap_cur;
unsigned lapic_cal_10ms;
int lapic_cal_valid;

int sched_idle_on_kernel_cr3(int cpu) {
    (void)cpu;
    return 1;
}

const syscall_frame_t *syscall_frame_current(void) {
    return 0;
}

void *elf_load(void *data, unsigned size, void **base_out) {
    (void)data; (void)size;
    if (base_out) *base_out = 0;
    vga_puts("kernel extensions (.o) are x86-64 only\n");
    return 0;
}

int elf_wants_process(const void *data, unsigned size) {
    (void)data; (void)size;
    return 0;
}

int k_run_rel(prog_entry_t entry, int argc, char **argv) {
    (void)entry; (void)argc; (void)argv;
    return EPERM_NOPROC;
}

int signal_pending_current(void) {
    return 0;
}

void kexit(int code) {
    (void)code;
}

/** Docstring: Called by a seccomp filter to end its program. code is a negated
 * signal. One thread cannot be ended alone here, so both end the program. */
long do_proc_exit(long code) {
    port_user_exit(128 - (int)code);
}

void do_group_exit(int code) {
    port_user_exit(128 - code);
}

int seccomp_allow_one(int pid, int n) {
    (void)pid; (void)n;
    return ESRCH_NOPROC;
}

int seccomp_deny_one(int pid, int n) {
    (void)pid; (void)n;
    return ESRCH_NOPROC;
}

KFILE *kfd_override(int fd, KFILE *f) {
    (void)fd; (void)f;
    return 0;
}

void kfd_put(KFILE *f) {
    if (f) kfclose(f);
}

void syscall_trace_set(int on) { (void)on; }
void syscall_trace_verbose_set(int on) { (void)on; }
long syscall_trace_enabled(void) { return 0; }
long syscall_trace_verbose_enabled(void) { return 0; }
unsigned long syscall_trace_shown(void) { return 0; }
unsigned long tlb_shootdown_count(void) { return 0; }
unsigned long tlb_shootdown_timeouts(void) { return 0; }

static void not_here(const char *what) {
    kprintf("%s: not available on " ARCH_NAME "\n", what);
}

void sc_record_dump(int pid) { (void)pid; not_here("syscall record"); }
void schedtop_report(void) { not_here("schedtop"); }
void kstack_report(void) { not_here("kstack"); }
void irqstat_report(void) { kprintf("irqstat: timer %lu\n", (unsigned long)sys_ticks); }
void gdb_regs_report(int pid) { (void)pid; not_here("gdb regs"); }
void gdb_dump_report(unsigned long addr, unsigned long len) { (void)addr; (void)len; not_here("gdb dump"); }
void bootlog_report(void) { not_here("bootlog"); }
void acpi_report(void) { not_here("acpi"); }

/** Docstring: Ring-0 TLS sessions are not part of this build. */
void tls_free_fd(int fd) {
    (void)fd;
}
