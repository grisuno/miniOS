# `headers/sched.h`

> Source: [headers/sched.h:1](../../headers/sched.h#L1) | language `h` | coverage 27.6% | [API index](../index.md)

## Contents

- **Structs:** [`sigstate`](#sigstate), [`ctx_regs_t`](#ctx_regs_t), [`proc_t`](#proc_t), [`syscall_frame_t`](#syscall_frame_t), [`cpu`](#cpu)
- **Type Aliases:** [`kfd_view_t`](#kfd_view_t), [`limit`](#limit)
- **Functions:** [`wake_child_waiters_locked`](#wake_child_waiters_locked), [`io_event_seq`](#io_event_seq), [`io_event_post`](#io_event_post), [`io_event_nap`](#io_event_nap), [`tick_nap`](#tick_nap), [`idle_rest`](#idle_rest), [`kfd_view_copy`](#kfd_view_copy), [`kfd_view_release`](#kfd_view_release), [`cred_group_apply`](#cred_group_apply), [`cred_group_setgroups`](#cred_group_setgroups), [`cred_group_get`](#cred_group_get), [`kfd_view_cloexec`](#kfd_view_cloexec), [`kfd_view_root`](#kfd_view_root), [`bytes`](#bytes), [`first`](#first), [`syscall_frame_current`](#syscall_frame_current), [`sched_idle_on_kernel_cr3`](#sched_idle_on_kernel_cr3), [`__attribute__`](#__attribute__), [`sched_init`](#sched_init), [`kstack_report`](#kstack_report), [`schedtop_report`](#schedtop_report), [`irqstat_report`](#irqstat_report), [`gdb_regs_report`](#gdb_regs_report), [`gdb_dump_report`](#gdb_dump_report), [`tss_init_ap`](#tss_init_ap), [`smp_ap_idle_loop`](#smp_ap_idle_loop), [`proc_create`](#proc_create), [`proc_get`](#proc_get), [`schedule`](#schedule), [`sched_set_nice`](#sched_set_nice), [`seccomp_deny_one`](#seccomp_deny_one), [`seccomp_allow_one`](#seccomp_allow_one), [`seccomp_deny_all`](#seccomp_deny_all), [`seccomp_denied`](#seccomp_denied), [`seccomp_mask_word`](#seccomp_mask_word), [`rlimit_cpu_exceeded`](#rlimit_cpu_exceeded), [`rlimit_cpu_tick`](#rlimit_cpu_tick), [`switch_to`](#switch_to), [`switch_to_notrap`](#switch_to_notrap), [`switch_save_only`](#switch_save_only), [`resume_iretq`](#resume_iretq), [`yield`](#yield), [`do_exit`](#do_exit), [`do_clone`](#do_clone), [`do_fork`](#do_fork), [`do_fork_ex`](#do_fork_ex), [`do_linux_clone`](#do_linux_clone), [`do_group_exit`](#do_group_exit), [`proc_group_of`](#proc_group_of), [`mm_view_claim_current`](#mm_view_claim_current), [`do_kill_code`](#do_kill_code), [`sigstate_fork`](#sigstate_fork), [`sigstate_share`](#sigstate_share), [`sigstate_release`](#sigstate_release), [`sigstate_exec`](#sigstate_exec), [`signal_send`](#signal_send), [`signal_send_pgrp`](#signal_send_pgrp), [`signal_pending_current`](#signal_pending_current), [`signal_blocked_set`](#signal_blocked_set), [`signal_pending_locked`](#signal_pending_locked), [`signal_notify_locked`](#signal_notify_locked), [`signal_deliver_at_return`](#signal_deliver_at_return), [`sys_linux_sigaction`](#sys_linux_sigaction), [`sys_linux_sigaltstack`](#sys_linux_sigaltstack), [`sys_linux_sigprocmask`](#sys_linux_sigprocmask), [`sys_linux_sigreturn`](#sys_linux_sigreturn), [`fork_child_settid`](#fork_child_settid), [`aslr_stack_bytes`](#aslr_stack_bytes), [`aslr_brk_pages`](#aslr_brk_pages), [`aslr_mmap_pages`](#aslr_mmap_pages), [`aslr_dyn_base`](#aslr_dyn_base), [`failure`](#failure), [`do_execve`](#do_execve), [`do_thread_spawn`](#do_thread_spawn), [`do_waitpid`](#do_waitpid), [`do_waitpid_nb`](#do_waitpid_nb), [`shell_reap_nb`](#shell_reap_nb), [`shell_reap_one`](#shell_reap_one), [`shell_nchildren`](#shell_nchildren), [`do_waitpid_linux`](#do_waitpid_linux), [`do_waitid_linux`](#do_waitid_linux), [`do_kill`](#do_kill), [`do_getpgid`](#do_getpgid), [`do_setpgid`](#do_setpgid), [`do_setsid`](#do_setsid), [`do_getsid`](#do_getsid), [`timer_tick`](#timer_tick), [`pt_clone_user`](#pt_clone_user), [`pt_free_user`](#pt_free_user), [`caller`](#caller)
- **Macros:** [`PROC_FREE`](#proc_free), [`PROC_READY`](#proc_ready), [`PROC_RUNNING`](#proc_running), [`PROC_BLOCKED`](#proc_blocked), [`PROC_ZOMBIE`](#proc_zombie), [`PROC_SWITCHING`](#proc_switching), [`PROC_STOPPED`](#proc_stopped), [`MAX_PROCS`](#max_procs), [`PROC_UMASK_DEFAULT`](#proc_umask_default), [`PROC_KSTACK_SZ`](#proc_kstack_sz), [`PROC_CWD_LEN`](#proc_cwd_len), [`MAX_CPUS`](#max_cpus), [`BOOT_CPU`](#boot_cpu), [`CTX_RBP_OFF`](#ctx_rbp_off), [`CTX_RIP_OFF`](#ctx_rip_off), [`CTX_RSP_OFF`](#ctx_rsp_off), [`CTX_RFLAGS_OFF`](#ctx_rflags_off), [`PROC_T_SIZE`](#proc_t_size), [`NAP_IO`](#nap_io), [`NAP_TIME`](#nap_time), [`PROC_KSTACK_OFF`](#proc_kstack_off), [`PROC_FPU_OFF`](#proc_fpu_off), [`PROC_PID_OFF`](#proc_pid_off), [`PROC_FSBASE_OFF`](#proc_fsbase_off), [`FPU_SAVE_SZ`](#fpu_save_sz), [`FPU_MXCSR_OFF`](#fpu_mxcsr_off), [`FPU_MXCSR_DEFAULT`](#fpu_mxcsr_default), [`SECCOMP_MIN`](#seccomp_min), [`SECCOMP_MAX`](#seccomp_max), [`SECCOMP_WORDS`](#seccomp_words), [`SECCOMP_OP_DENY_ONE`](#seccomp_op_deny_one), [`SECCOMP_OP_ALLOW_ONE`](#seccomp_op_allow_one), [`SECCOMP_OP_DENY_ALL`](#seccomp_op_deny_all), [`RLIM_OP_SET`](#rlim_op_set), [`RLIM_OP_GET`](#rlim_op_get), [`RLIM_AS`](#rlim_as), [`RLIM_CPU`](#rlim_cpu), [`RLIM_NOFILE`](#rlim_nofile), [`RLIM_EXIT_CPU`](#rlim_exit_cpu), [`NICE_MIN`](#nice_min), [`NICE_MAX`](#nice_max), [`NICE_DEFAULT`](#nice_default), [`SCHED_BASE_QUANTUM`](#sched_base_quantum), [`SCHED_NICE_MULT_KEY`](#sched_nice_mult_key), [`SCHED_NICE_MULT_CHARGE`](#sched_nice_mult_charge), [`SCHED_NICE_OFFSET`](#sched_nice_offset), [`CLONE_VM`](#clone_vm), [`CLONE_FILES`](#clone_files), [`LINUX_CLONE_SIGNAL_MASK`](#linux_clone_signal_mask), [`LINUX_CLONE_VM`](#linux_clone_vm), [`LINUX_CLONE_FS`](#linux_clone_fs), [`LINUX_CLONE_FILES`](#linux_clone_files), [`LINUX_CLONE_SIGHAND`](#linux_clone_sighand), [`LINUX_CLONE_PIDFD`](#linux_clone_pidfd), [`LINUX_CLONE_PTRACE`](#linux_clone_ptrace), [`LINUX_CLONE_VFORK`](#linux_clone_vfork), [`LINUX_CLONE_PARENT`](#linux_clone_parent), [`LINUX_CLONE_THREAD`](#linux_clone_thread), [`LINUX_CLONE_NEWNS`](#linux_clone_newns), [`LINUX_CLONE_SYSVSEM`](#linux_clone_sysvsem), [`LINUX_CLONE_SETTLS`](#linux_clone_settls), [`LINUX_CLONE_PARENT_SETTID`](#linux_clone_parent_settid), [`LINUX_CLONE_CHILD_CLEARTID`](#linux_clone_child_cleartid), [`LINUX_CLONE_DETACHED`](#linux_clone_detached), [`LINUX_CLONE_UNTRACED`](#linux_clone_untraced), [`LINUX_CLONE_CHILD_SETTID`](#linux_clone_child_settid), [`LINUX_CLONE_NEWNS_MASK`](#linux_clone_newns_mask), [`LINUX_CLONE_IO`](#linux_clone_io), [`LINUX_SIGCHLD`](#linux_sigchld), [`LINUX_CLONE_THREAD_OK`](#linux_clone_thread_ok), [`LINUX_CLONE_FORK_OK`](#linux_clone_fork_ok), [`current_pid`](#current_pid), [`DESKTOP_TICK_INTERVAL`](#desktop_tick_interval), [`TSS_SEL`](#tss_sel), [`USER_FAULT_SIGNAL`](#user_fault_signal), [`EXECVE_MAX_ARGS`](#execve_max_args), [`EXECVE_MAX_ARG`](#execve_max_arg), [`WAITPID_NONE`](#waitpid_none), [`LINUX_WNOHANG`](#linux_wnohang), [`WAITPID_EINTR`](#waitpid_eintr), [`WAIT_KIND_NONE`](#wait_kind_none), [`WAIT_KIND_STOPPED`](#wait_kind_stopped), [`WAIT_KIND_CONTINUED`](#wait_kind_continued), [`LINUX_WUNTRACED`](#linux_wuntraced), [`LINUX_WCONTINUED`](#linux_wcontinued), [`WAITPID_NOCHILD`](#waitpid_nochild), [`LINUX_WEXITED`](#linux_wexited), [`LINUX_WNOWAIT`](#linux_wnowait), [`LINUX_WSTOPPED`](#linux_wstopped), [`LINUX_P_ALL`](#linux_p_all), [`LINUX_P_PID`](#linux_p_pid), [`LINUX_P_PGID`](#linux_p_pgid), [`LINUX_P_PIDFD`](#linux_p_pidfd)
- **Variables:** [`cpus`](#cpus), [`cpu_count`](#cpu_count), [`procs`](#procs), [`proc_count`](#proc_count), [`sys_ticks`](#sys_ticks), [`user_program_active`](#user_program_active), [`cvm_foreground_active`](#cvm_foreground_active), [`sched_lock`](#sched_lock), [`sched_ready`](#sched_ready), [`ap_idle_proc`](#ap_idle_proc), [`smp_dispatches`](#smp_dispatches), [`smp_idle_polls`](#smp_idle_polls), [`cpu_idle_ticks`](#cpu_idle_ticks), [`smp_dbg_bad_gs`](#smp_dbg_bad_gs), [`bsp_idtr`](#bsp_idtr), [`isr_cnt_kbd`](#isr_cnt_kbd), [`isr_cnt_mouse`](#isr_cnt_mouse), [`isr_cnt_sb16`](#isr_cnt_sb16)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class kfd_view_t
    <<type_alias>> kfd_view_t
    class sigstate
    <<struct>> sigstate
    class ctx_regs_t
    <<struct>> ctx_regs_t
    class proc_t
    <<struct>> proc_t
    proc_t : group()
    class syscall_frame_t
    <<struct>> syscall_frame_t
    class cpu
    <<struct>> cpu
    class limit
    <<type_alias>> limit
```

## Structs

<a id="sigstate"></a>

### `sigstate`

`struct` | [headers/sched.h:15](../../headers/sched.h#L15)

```c
struct sigstate;
```

Signal state (kernel/signal.c, headers/ksignal.h): opaque here so the PCB carries one pointer; the definition stays in the signal contract.

---

<a id="ctx_regs_t"></a>

### `ctx_regs_t`

`struct` | [headers/sched.h:43](../../headers/sched.h#L43)

```c
typedef struct
```

---- Per-process saved registers (offsets must match ctx_sw.S) ----

---

<a id="proc_t"></a>

### `proc_t`

`struct` | [headers/sched.h:60](../../headers/sched.h#L60)

```c
typedef struct
```

---- Process Control Block ----

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`group`](#proc_t-group) | method |  |

<a id="proc_t-group"></a>

#### `proc_t.group`

`method` | [headers/sched.h:117](../../headers/sched.h#L117)

```c
* process is its own group (tgid == pid);
```

**Returns:** `* process is its own`

---

<a id="syscall_frame_t"></a>

### `syscall_frame_t`

`struct` | [headers/sched.h:303](../../headers/sched.h#L303)

```c
typedef struct
```

The frame syscall_entry.S builds on the per-proc kernel stack, lowest address first (SYSCALL_FRAME_WORDS in syscall_asm.h).

It ends exactly at the saved top (sc_top_save[pid]); a fork or clone child copies the user registers from here so it resumes with the caller's full state.

---

<a id="cpu"></a>

### `cpu`

`struct` | [headers/sched.h:336](../../headers/sched.h#L336)

```c
typedef struct cpu
```

---- Per-CPU state ----

One instance per logical processor.  The BSP (boot processor) is always
cpus[0]; APs (application processors) receive their index from the AP
counter during smp_ap_entry.  The first qword of each cpu_t is a
self-pointer so that this_cpu() can dereference it via gs:0 without
knowing the CPU index at compile time.

---

## Type Aliases

<a id="kfd_view_t"></a>

### `kfd_view_t`

`type_alias` | [headers/sched.h:12](../../headers/sched.h#L12)

```c
typedef struct kfd_view kfd_view_t;
```

Forward: full view lives in kernel.h (needs KFILE first); the PCB only carries a pointer, so the incomplete type suffices here and sched.h stays includable without kernel.h.

---

<a id="limit"></a>

### `limit`

`type_alias` | [headers/sched.h:445](../../headers/sched.h#L445)

```c
typedef struct __attribute__((packed)) { uint16_t limit;
```

Exported IDTR for APs to load during SMP bring-up.

---

## Functions

<a id="wake_child_waiters_locked"></a>

### `wake_child_waiters_locked`

`function` | [headers/sched.h:176](../../headers/sched.h#L176)

```c
void wake_child_waiters_locked(int parent);
```

Single source of truth for the PCB footprint (review fix for the 0a92118 imulq drift): the syscall_entry trampoline in arch/x86/syscall_entry.S cannot use C, so it multiplies pid by PROC_T_SIZE and adds PROC_KSTACK_OFF.

Both immediates derive from headers/syscall_asm.h; the _Static_asserts in kernel.c and kernel/sched.c prove header == struct. Adding a field changes the macros' values automatically on rebuild -- no asm hunt. procs[] itself is a static 64-entry .bss array (~38 KB at 600 B/entry), far below the * USER_LOAD_BASE budget enforced by `make check-size`. define PROC_T_SIZE 600

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `parent` | `int` |  |  |

*Called by:* [`signal_send`](kernel.signal.c.md#signal_send)

---

<a id="io_event_seq"></a>

### `io_event_seq`

`function` | [headers/sched.h:183](../../headers/sched.h#L183)

```c
unsigned io_event_seq(void);
```

Waiting without spinning (docs/spec/smp-sched.md, "Naps"): read the sequence, test the condition, then nap on that sequence.

An event posted in between makes the nap return at once; every nap also ends at the next * timer tick, so a condition nobody posts is only noticed later. define NAP_IO   1 define NAP_TIME 2

**Returns:** `unsigned`

*Called by:* [`kfile_user_read`](kernel.kfd_io.c.md#kfile_user_read), [`kfile_user_write`](kernel.kfd_io.c.md#kfile_user_write), [`net_sys_poll`](net.net.c.md#net_sys_poll)

---

<a id="io_event_post"></a>

### `io_event_post`

`function` | [headers/sched.h:184](../../headers/sched.h#L184)

```c
void io_event_post(void);
```

*Called by:* [`kevent_read`](fs.kfile.c.md#kevent_read), [`kfclose`](fs.kfile.c.md#kfclose), [`kfgetc`](fs.kfile.c.md#kfgetc), [`kfread`](fs.kfile.c.md#kfread), [`kfwrite`](fs.kfile.c.md#kfwrite), [`signal_send`](kernel.signal.c.md#signal_send), [`net_sys_close`](net.net.c.md#net_sys_close)

---

<a id="io_event_nap"></a>

### `io_event_nap`

`function` | [headers/sched.h:185](../../headers/sched.h#L185)

```c
void io_event_nap(unsigned seq);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `seq` | `unsigned` |  |  |

*Called by:* [`kfile_user_read`](kernel.kfd_io.c.md#kfile_user_read), [`kfile_user_write`](kernel.kfd_io.c.md#kfile_user_write), [`net_sys_poll`](net.net.c.md#net_sys_poll)

---

<a id="tick_nap"></a>

### `tick_nap`

`function` | [headers/sched.h:187](../../headers/sched.h#L187)

```c
void tick_nap(void);
```

Sleep to the next timer tick, whatever is posted meanwhile.

*Called by:* [`NAP_TICK_US`](kernel.syscalls.c.md#nap_tick_us)

---

<a id="idle_rest"></a>

### `idle_rest`

`function` | [headers/sched.h:192](../../headers/sched.h#L192)

```c
int idle_rest(int (*pending)(void));
```

One round of a loop that waits and must keep polling: let a ready process run or, when every other one waits too, halt the processor to the next interrupt. pending (may be null) is asked with interrupts off just before halting; true skips the halt.

Returns 1 when it halted.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `void` | `int (*pending)( )` |  |  |

**Returns:** `int`

*Called by:* [`console_job_get`](kernel.console_in.c.md#console_job_get)

---

<a id="kfd_view_copy"></a>

### `kfd_view_copy`

`function` | [headers/sched.h:198](../../headers/sched.h#L198)

```c
int kfd_view_copy(proc_t *child, proc_t *parent);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `child` | `proc_t *` |  |  |
| `parent` | `proc_t *` |  |  |

**Returns:** `int`

*Called by:* [`do_fork_ex`](kernel.sched.c.md#do_fork_ex), [`proc_create`](kernel.sched.c.md#proc_create), [`untouched`](kernel.syscalls.c.md#untouched)

---

<a id="kfd_view_release"></a>

### `kfd_view_release`

`function` | [headers/sched.h:199](../../headers/sched.h#L199)

```c
void kfd_view_release(proc_t *p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `proc_t *` |  |  |

*Called by:* [`do_exit`](kernel.sched.c.md#do_exit), [`do_fork_ex`](kernel.sched.c.md#do_fork_ex), [`NULL`](kernel.syscalls.c.md#null)

---

<a id="cred_group_apply"></a>

### `cred_group_apply`

`function` | [headers/sched.h:204](../../headers/sched.h#L204)

```c
int cred_group_apply(cred_op_t op, uint32_t a, uint32_t b, uint32_t c, uint32_t *old_id);
```

Thread-group credentials: a transition is applied to every live slot of the caller's group under sched_lock (0 or CRED_EPERM; the setfs* operations report the previous id through old_id).

The snapshot is consistent for handlers that return several ids at once.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `op` | `cred_op_t` |  |  |
| `a` | `uint32_t` |  |  |
| `b` | `uint32_t` |  |  |
| `c` | `uint32_t` |  |  |
| `old_id` | `uint32_t *` |  |  |

**Returns:** `int`

---

<a id="cred_group_setgroups"></a>

### `cred_group_setgroups`

`function` | [headers/sched.h:206](../../headers/sched.h#L206)

```c
int cred_group_setgroups(uint32_t n, const uint32_t *list);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `uint32_t` |  |  |
| `list` | `uint32_t *` |  |  |

**Returns:** `int`

---

<a id="cred_group_get"></a>

### `cred_group_get`

`function` | [headers/sched.h:207](../../headers/sched.h#L207)

```c
void cred_group_get(cred_t *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `cred_t *` |  |  |

---

<a id="kfd_view_cloexec"></a>

### `kfd_view_cloexec`

`function` | [headers/sched.h:208](../../headers/sched.h#L208)

```c
void kfd_view_cloexec(void);
```

*Called by:* [`do_execve`](kernel.sched.c.md#do_execve)

---

<a id="kfd_view_root"></a>

### `kfd_view_root`

`function` | [headers/sched.h:209](../../headers/sched.h#L209)

```c
kfd_view_t *kfd_view_root(void);
```

**Returns:** `kfd_view_t *`

*Called by:* [`spawn_restore`](kernel.spawn.c.md#spawn_restore)

---

<a id="bytes"></a>

### `bytes`

`function` | [headers/sched.h:241](../../headers/sched.h#L241)

```c
* RLIM_AS total user bytes (brk growth + mmap) beyond the load base * RLIM_CPU timer ticks of CPU time, then SIGKILL-equivalent (137) * RLIM_NOFILE open-file count in the process's own fd view (enforc
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mmap` | `brk growth +` |  |  |

**Returns:** `* RLIM_AS total user`

*Called by:* [`LogBuffer.bytes_from`](mcp.minios_mcp.py.md#logbuffer-bytes_from), [`SNDDMA_Shutdown`](progs.quake2generic.snddma_minios.c.md#snddma_shutdown), [`write_pack`](tools.bx3d_pack.py.md#write_pack), [`build_metadata`](tools.bx3d_tilegen.py.md#build_metadata), [`build_pack`](tools.bx3d_tilegen.py.md#build_pack), [`make_png`](tools.gen_icons.py.md#make_png), [`write_table`](tools.mbr_table.py.md#write_table), [`FS.read`](tools.minifs_dump.py.md#fs-read), [`FSCK.inode_crc_ok`](tools.minifs_fsck.py.md#fsck-inode_crc_ok), [`FSCK.read`](tools.minifs_fsck.py.md#fsck-read), [`FS.read_file`](tools.minifs_saves.py.md#fs-read_file), [`FS.read_file_raw`](tools.minifs_saves.py.md#fs-read_file_raw) and 11 more

---

<a id="first"></a>

### `first`

`function` | [headers/sched.h:300](../../headers/sched.h#L300)

```c
* address first (SYSCALL_FRAME_WORDS in syscall_asm.h). It ends exactly at * the saved top (sc_top_save[pid]);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `SYSCALL_FRAME_WORDS in syscall_asm.` |  |  |

**Returns:** `* address`

---

<a id="syscall_frame_current"></a>

### `syscall_frame_current`

`function` `const` | [headers/sched.h:313](../../headers/sched.h#L313)

```c
const syscall_frame_t *syscall_frame_current(void);
```

The current pid's frame, or 0 outside a ring-3 syscall.

**Returns:** `syscall_frame_t *`

*Called by:* [`proc_sec_filter`](kernel.proc_sec.c.md#proc_sec_filter), [`do_fork_ex`](kernel.sched.c.md#do_fork_ex), [`itself`](kernel.sched.c.md#itself), [`signal_deliver_at_return`](kernel.signal.c.md#signal_deliver_at_return), [`sys_linux_sigreturn`](kernel.signal.c.md#sys_linux_sigreturn)

---

<a id="sched_idle_on_kernel_cr3"></a>

### `sched_idle_on_kernel_cr3`

`function` | [headers/sched.h:429](../../headers/sched.h#L429)

```c
int sched_idle_on_kernel_cr3(int cpu);
```

1 when cpu's idle context is parked on the kernel page tables, never on a process's (whose tables are freed when it dies).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cpu` | `int` |  |  |

**Returns:** `int`

---

<a id="__attribute__"></a>

### `__attribute__`

`function` | [headers/sched.h:445](../../headers/sched.h#L445)

```c
typedef struct __attribute__((packed))
```

Exported IDTR for APs to load during SMP bring-up.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `packed` |  |  |  |

**Returns:** `typedef`

*Called by:* [`REGIONS_MAX`](arch.common.user.c.md#regions_max)

---

<a id="sched_init"></a>

### `sched_init`

`function` | [headers/sched.h:449](../../headers/sched.h#L449)

```c
void sched_init(void);
```

---- Functions ----

*Called by:* [`__attribute__`](kernel.c.md#__attribute__)

---

<a id="kstack_report"></a>

### `kstack_report`

`function` | [headers/sched.h:450](../../headers/sched.h#L450)

```c
void kstack_report(void);
```

---

<a id="schedtop_report"></a>

### `schedtop_report`

`function` | [headers/sched.h:451](../../headers/sched.h#L451)

```c
void schedtop_report(void);
```

---

<a id="irqstat_report"></a>

### `irqstat_report`

`function` | [headers/sched.h:452](../../headers/sched.h#L452)

```c
void irqstat_report(void);
```

---

<a id="gdb_regs_report"></a>

### `gdb_regs_report`

`function` | [headers/sched.h:453](../../headers/sched.h#L453)

```c
void gdb_regs_report(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`stub`](kernel.sched.c.md#stub)

---

<a id="gdb_dump_report"></a>

### `gdb_dump_report`

`function` | [headers/sched.h:454](../../headers/sched.h#L454)

```c
void gdb_dump_report(unsigned long addr, unsigned long len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

---

<a id="tss_init_ap"></a>

### `tss_init_ap`

`function` | [headers/sched.h:458](../../headers/sched.h#L458)

```c
void tss_init_ap(int cpu);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cpu` | `int` |  |  |

---

<a id="smp_ap_idle_loop"></a>

### `smp_ap_idle_loop`

`function` | [headers/sched.h:459](../../headers/sched.h#L459)

```c
void smp_ap_idle_loop(void);
```

---

<a id="proc_create"></a>

### `proc_create`

`function` | [headers/sched.h:460](../../headers/sched.h#L460)

```c
int proc_create(const char *name, int parent_pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |
| `parent_pid` | `int` |  |  |

**Returns:** `int`

---

<a id="proc_get"></a>

### `proc_get`

`function` | [headers/sched.h:461](../../headers/sched.h#L461)

```c
proc_t *proc_get(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `proc_t *`

*Called by:* [`kfd_poll_revents`](arch.common.linux_sys.c.md#kfd_poll_revents), [`pcm2_open`](drivers.pcm2.c.md#pcm2_open), [`pcm2_write`](drivers.pcm2.c.md#pcm2_write), [`proc_sec_prctl`](kernel.proc_sec.c.md#proc_sec_prctl), [`code`](kernel.shell.c.md#code), [`signal_blocked_set`](kernel.signal.c.md#signal_blocked_set), [`signal_deliver_at_return`](kernel.signal.c.md#signal_deliver_at_return), [`signal_pending_current`](kernel.signal.c.md#signal_pending_current), [`signal_send`](kernel.signal.c.md#signal_send), [`sys_linux_sigaction`](kernel.signal.c.md#sys_linux_sigaction), [`sys_linux_sigaltstack`](kernel.signal.c.md#sys_linux_sigaltstack), [`sys_linux_sigprocmask`](kernel.signal.c.md#sys_linux_sigprocmask) and 6 more

---

<a id="schedule"></a>

### `schedule`

`function` | [headers/sched.h:462](../../headers/sched.h#L462)

```c
void schedule(void);
```

*Called by:* [`pcm2_write`](drivers.pcm2.c.md#pcm2_write)

---

<a id="sched_set_nice"></a>

### `sched_set_nice`

`function` | [headers/sched.h:463](../../headers/sched.h#L463)

```c
int sched_set_nice(int pid, int nice);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `nice` | `int` |  |  |

**Returns:** `int`

---

<a id="seccomp_deny_one"></a>

### `seccomp_deny_one`

`function` | [headers/sched.h:464](../../headers/sched.h#L464)

```c
int seccomp_deny_one(int pid, int n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `n` | `int` |  |  |

**Returns:** `int`

*Called by:* [`sys_minios_seccomp`](kernel.syscalls_proc.c.md#sys_minios_seccomp)

---

<a id="seccomp_allow_one"></a>

### `seccomp_allow_one`

`function` | [headers/sched.h:465](../../headers/sched.h#L465)

```c
int seccomp_allow_one(int pid, int n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `n` | `int` |  |  |

**Returns:** `int`

*Called by:* [`sys_minios_seccomp`](kernel.syscalls_proc.c.md#sys_minios_seccomp)

---

<a id="seccomp_deny_all"></a>

### `seccomp_deny_all`

`function` | [headers/sched.h:466](../../headers/sched.h#L466)

```c
int seccomp_deny_all(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`sys_minios_seccomp`](kernel.syscalls_proc.c.md#sys_minios_seccomp)

---

<a id="seccomp_denied"></a>

### `seccomp_denied`

`function` | [headers/sched.h:467](../../headers/sched.h#L467)

```c
int seccomp_denied(int pid, int n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `n` | `int` |  |  |

**Returns:** `int`

---

<a id="seccomp_mask_word"></a>

### `seccomp_mask_word`

`function` | [headers/sched.h:468](../../headers/sched.h#L468)

```c
unsigned long seccomp_mask_word(int pid, int word);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `word` | `int` |  |  |

**Returns:** `unsigned long`

---

<a id="rlimit_cpu_exceeded"></a>

### `rlimit_cpu_exceeded`

`function` | [headers/sched.h:469](../../headers/sched.h#L469)

```c
int rlimit_cpu_exceeded(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

---

<a id="rlimit_cpu_tick"></a>

### `rlimit_cpu_tick`

`function` | [headers/sched.h:470](../../headers/sched.h#L470)

```c
void rlimit_cpu_tick(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`isr_dispatch`](kernel.sched.c.md#isr_dispatch)

---

<a id="switch_to"></a>

### `switch_to`

`function` | [headers/sched.h:471](../../headers/sched.h#L471)

```c
void switch_to(proc_t *prev, proc_t *next);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prev` | `proc_t *` |  |  |
| `next` | `proc_t *` |  |  |

*Called by:* [`smp_ap_idle_loop`](kernel.sched.c.md#smp_ap_idle_loop)

---

<a id="switch_to_notrap"></a>

### `switch_to_notrap`

`function` | [headers/sched.h:472](../../headers/sched.h#L472)

```c
void switch_to_notrap(proc_t *prev, proc_t *next);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prev` | `proc_t *` |  |  |
| `next` | `proc_t *` |  |  |

*Called by:* [`isr_dispatch`](kernel.sched.c.md#isr_dispatch), [`schedule`](kernel.sched.c.md#schedule)

---

<a id="switch_save_only"></a>

### `switch_save_only`

`function` | [headers/sched.h:473](../../headers/sched.h#L473)

```c
void switch_save_only(proc_t *prev);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prev` | `proc_t *` |  |  |

*Called by:* [`schedule`](kernel.sched.c.md#schedule)

---

<a id="resume_iretq"></a>

### `resume_iretq`

`function` | [headers/sched.h:480](../../headers/sched.h#L480)

```c
void resume_iretq(void);
```

---

<a id="yield"></a>

### `yield`

`function` | [headers/sched.h:481](../../headers/sched.h#L481)

```c
void yield(void);
```

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall), [`port_user_irq`](arch.common.user.c.md#port_user_irq), [`intel_nic_send`](drivers.intel_nic.c.md#intel_nic_send), [`pty_read`](kernel.pty.c.md#pty_read), [`pty_write`](kernel.pty.c.md#pty_write), [`NAP_TICK_US`](kernel.syscalls.c.md#nap_tick_us), [`sys_linux_yield`](kernel.syscalls_proc.c.md#sys_linux_yield), [`net_sys_poll`](net.net.c.md#net_sys_poll), [`net_sys_unix_send`](net.net.c.md#net_sys_unix_send), [`RTL_TX_YIELD_EVERY`](net.rtl8139.c.md#rtl_tx_yield_every)

---

<a id="do_exit"></a>

### `do_exit`

`function` | [headers/sched.h:482](../../headers/sched.h#L482)

```c
void do_exit(int code);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |

---

<a id="do_clone"></a>

### `do_clone`

`function` | [headers/sched.h:483](../../headers/sched.h#L483)

```c
long do_clone(long flags, long newsp);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flags` | `long` |  |  |
| `newsp` | `long` |  |  |

**Returns:** `long`

*Called by:* [`sys_minios_clone`](kernel.syscalls_proc.c.md#sys_minios_clone)

---

<a id="do_fork"></a>

### `do_fork`

`function` | [headers/sched.h:484](../../headers/sched.h#L484)

```c
long do_fork(void);
```

**Returns:** `long`

*Called by:* [`sys_linux_fork`](kernel.syscalls_proc.c.md#sys_linux_fork)

---

<a id="do_fork_ex"></a>

### `do_fork_ex`

`function` | [headers/sched.h:485](../../headers/sched.h#L485)

```c
long do_fork_ex(uint64_t set_tid, uint64_t clear_tid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `set_tid` | `uint64_t` |  |  |
| `clear_tid` | `uint64_t` |  |  |

**Returns:** `long`

---

<a id="do_linux_clone"></a>

### `do_linux_clone`

`function` | [headers/sched.h:486](../../headers/sched.h#L486)

```c
long do_linux_clone(unsigned long flags, unsigned long newsp, unsigned long ptid, unsigned long ctid, unsigned long tls);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flags` | `unsigned long` |  |  |
| `newsp` | `unsigned long` |  |  |
| `ptid` | `unsigned long` |  |  |
| `ctid` | `unsigned long` |  |  |
| `tls` | `unsigned long` |  |  |

**Returns:** `long`

*Called by:* [`sys_linux_clone`](kernel.syscalls_proc.c.md#sys_linux_clone)

---

<a id="do_group_exit"></a>

### `do_group_exit`

`function` | [headers/sched.h:488](../../headers/sched.h#L488)

```c
void do_group_exit(int code);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |

*Called by:* [`pledge_check`](kernel.pledge.c.md#pledge_check)

---

<a id="proc_group_of"></a>

### `proc_group_of`

`function` | [headers/sched.h:490](../../headers/sched.h#L490)

```c
int proc_group_of(int pid);
```

First thread of pid's process; a slot that is no thread answers itself.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`pledge_active`](kernel.pledge.c.md#pledge_active), [`pledge_check`](kernel.pledge.c.md#pledge_check), [`pledge_inherit`](kernel.pledge.c.md#pledge_inherit), [`sys_pledge`](kernel.pledge.c.md#sys_pledge), [`sys_unveil`](kernel.pledge.c.md#sys_unveil), [`unveil_check`](kernel.pledge.c.md#unveil_check), [`proc_sec_exec`](kernel.proc_sec.c.md#proc_sec_exec)

---

<a id="mm_view_claim_current"></a>

### `mm_view_claim_current`

`function` | [headers/sched.h:491](../../headers/sched.h#L491)

```c
void mm_view_claim_current(void);
```

*Called by:* [`spawn_restore`](kernel.spawn.c.md#spawn_restore)

---

<a id="do_kill_code"></a>

### `do_kill_code`

`function` | [headers/sched.h:492](../../headers/sched.h#L492)

```c
int do_kill_code(int pid, int code);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `code` | `int` |  |  |

**Returns:** `int`

*Called by:* [`signal_send`](kernel.signal.c.md#signal_send)

---

<a id="sigstate_fork"></a>

### `sigstate_fork`

`function` | [headers/sched.h:495](../../headers/sched.h#L495)

```c
struct sigstate *sigstate_fork(struct sigstate *parent);
```

Signals (kernel/signal.c): lifecycle of the per-process state and the delivery hook the syscall return path calls.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `parent` | `struct sigstate *` |  |  |

**Returns:** `sigstate *`

*Called by:* [`do_fork_ex`](kernel.sched.c.md#do_fork_ex)

---

<a id="sigstate_share"></a>

### `sigstate_share`

`function` | [headers/sched.h:496](../../headers/sched.h#L496)

```c
struct sigstate *sigstate_share(struct sigstate *parent);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `parent` | `struct sigstate *` |  |  |

**Returns:** `sigstate *`

*Called by:* [`do_thread_spawn`](kernel.sched.c.md#do_thread_spawn)

---

<a id="sigstate_release"></a>

### `sigstate_release`

`function` | [headers/sched.h:497](../../headers/sched.h#L497)

```c
void sigstate_release(struct sigstate *st);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `struct sigstate *` |  |  |

---

<a id="sigstate_exec"></a>

### `sigstate_exec`

`function` | [headers/sched.h:498](../../headers/sched.h#L498)

```c
void sigstate_exec(struct sigstate *st);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `struct sigstate *` |  |  |

*Called by:* [`do_execve`](kernel.sched.c.md#do_execve)

---

<a id="signal_send"></a>

### `signal_send`

`function` | [headers/sched.h:499](../../headers/sched.h#L499)

```c
int signal_send(int pid, int sig);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `sig` | `int` |  |  |

**Returns:** `int`

*Called by:* [`sig`](kernel.syscalls_proc.c.md#sig)

---

<a id="signal_send_pgrp"></a>

### `signal_send_pgrp`

`function` | [headers/sched.h:500](../../headers/sched.h#L500)

```c
int signal_send_pgrp(int pgid, int sig);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pgid` | `int` |  |  |
| `sig` | `int` |  |  |

**Returns:** `int`

*Called by:* [`sig`](kernel.syscalls_proc.c.md#sig)

---

<a id="signal_pending_current"></a>

### `signal_pending_current`

`function` | [headers/sched.h:501](../../headers/sched.h#L501)

```c
int signal_pending_current(void);
```

**Returns:** `int`

*Called by:* [`kfile_user_read`](kernel.kfd_io.c.md#kfile_user_read), [`kfile_user_write`](kernel.kfd_io.c.md#kfile_user_write), [`NAP_TICK_US`](kernel.syscalls.c.md#nap_tick_us), [`net_sys_poll`](net.net.c.md#net_sys_poll)

---

<a id="signal_blocked_set"></a>

### `signal_blocked_set`

`function` | [headers/sched.h:502](../../headers/sched.h#L502)

```c
int signal_blocked_set(uint64_t mask, uint64_t *oldmask);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mask` | `uint64_t` |  |  |
| `oldmask` | `uint64_t *` |  |  |

**Returns:** `int`

*Called by:* [`sys_linux_epoll_pwait`](kernel.select.c.md#sys_linux_epoll_pwait), [`sys_linux_ppoll`](kernel.select.c.md#sys_linux_ppoll)

---

<a id="signal_pending_locked"></a>

### `signal_pending_locked`

`function` | [headers/sched.h:504](../../headers/sched.h#L504)

```c
int signal_pending_locked(const proc_t *p);
```

The same question for a slot whose sched_lock the caller holds.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `proc_t *` |  |  |

**Returns:** `int`

*Called by:* [`do_waitid_linux`](kernel.sched.c.md#do_waitid_linux), [`do_waitpid_linux`](kernel.sched.c.md#do_waitpid_linux)

---

<a id="signal_notify_locked"></a>

### `signal_notify_locked`

`function` | [headers/sched.h:505](../../headers/sched.h#L505)

```c
void signal_notify_locked(proc_t *parent, int sig);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `parent` | `proc_t *` |  |  |
| `sig` | `int` |  |  |

*Called by:* [`do_exit`](kernel.sched.c.md#do_exit), [`do_group_exit`](kernel.sched.c.md#do_group_exit), [`do_kill_code`](kernel.sched.c.md#do_kill_code), [`signal_send`](kernel.signal.c.md#signal_send)

---

<a id="signal_deliver_at_return"></a>

### `signal_deliver_at_return`

`function` | [headers/sched.h:506](../../headers/sched.h#L506)

```c
void signal_deliver_at_return(void);
```

*Called by:* [`ksyscall`](kernel.syscalls.c.md#ksyscall)

---

<a id="sys_linux_sigaction"></a>

### `sys_linux_sigaction`

`function` | [headers/sched.h:507](../../headers/sched.h#L507)

```c
long sys_linux_sigaction(long a1, long a2, long a3, long a4, long a5, long a6);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

---

<a id="sys_linux_sigaltstack"></a>

### `sys_linux_sigaltstack`

`function` | [headers/sched.h:508](../../headers/sched.h#L508)

```c
long sys_linux_sigaltstack(long a1, long a2, long a3, long a4, long a5, long a6);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

---

<a id="sys_linux_sigprocmask"></a>

### `sys_linux_sigprocmask`

`function` | [headers/sched.h:509](../../headers/sched.h#L509)

```c
long sys_linux_sigprocmask(long a1, long a2, long a3, long a4, long a5, long a6);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

---

<a id="sys_linux_sigreturn"></a>

### `sys_linux_sigreturn`

`function` | [headers/sched.h:510](../../headers/sched.h#L510)

```c
long sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

---

<a id="fork_child_settid"></a>

### `fork_child_settid`

`function` | [headers/sched.h:513](../../headers/sched.h#L513)

```c
void fork_child_settid(void);
```

int      signal_send(int pid, int sig); int      signal_send_pgrp(int pgid, int sig); int      signal_pending_current(void); int      signal_blocked_set(uint64_t mask, uint64_t *oldmask); /* The same question for a slot whose sched_lock the caller holds. int      signal_pending_locked(const proc_t *p); void     signal_notify_locked(proc_t *parent, int sig); void     signal_deliver_at_return(void); long     sys_linux_sigaction(long a1, long a2, long a3, long a4, long a5, long a6); long     sys_linux_sigaltstack(long a1, long a2, long a3, long a4, long a5, long a6); long     sys_linux_sigprocmask(long a1, long a2, long a3, long a4, long a5, long a6); long     sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6); /* Signal a ring-3 fault reports through wait4 (SIGSEGV). define USER_FAULT_SIGNAL 11

---

<a id="aslr_stack_bytes"></a>

### `aslr_stack_bytes`

`function` | [headers/sched.h:523](../../headers/sched.h#L523)

```c
unsigned long aslr_stack_bytes(void);
```

ASLR jitter, fresh per exec (TSC + ticks + per-exec counter, never zero for stack/brk so consecutive execs differ observably): stack top slides 1..4096 bytes, brk start 1..256 pages past the image, mmap cursor up to 255 pages down, ET_DYN base up to 47 2 MB slots up.

**Returns:** `unsigned long`

*Called by:* [`ETREL_CHILD_STACK_SZ`](kernel.exec.c.md#etrel_child_stack_sz)

---

<a id="aslr_brk_pages"></a>

### `aslr_brk_pages`

`function` | [headers/sched.h:524](../../headers/sched.h#L524)

```c
unsigned long aslr_brk_pages(void);
```

**Returns:** `unsigned long`

*Called by:* [`exec_initial_brk`](kernel.loader.c.md#exec_initial_brk), [`load_exec_elf`](kernel.loader.c.md#load_exec_elf)

---

<a id="aslr_mmap_pages"></a>

### `aslr_mmap_pages`

`function` | [headers/sched.h:525](../../headers/sched.h#L525)

```c
unsigned long aslr_mmap_pages(void);
```

**Returns:** `unsigned long`

*Called by:* [`load_exec_elf`](kernel.loader.c.md#load_exec_elf)

---

<a id="aslr_dyn_base"></a>

### `aslr_dyn_base`

`function` | [headers/sched.h:526](../../headers/sched.h#L526)

```c
unsigned long aslr_dyn_base(void);
```

**Returns:** `unsigned long`

*Called by:* [`load_exec_elf`](kernel.loader.c.md#load_exec_elf), [`load_exec_elf_into`](kernel.loader.c.md#load_exec_elf_into)

---

<a id="failure"></a>

### `failure`

`function` | [headers/sched.h:531](../../headers/sched.h#L531)

```c
* failure (negative errno);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `errno` | `negative` |  |  |

**Returns:** `*`

---

<a id="do_execve"></a>

### `do_execve`

`function` | [headers/sched.h:532](../../headers/sched.h#L532)

```c
long do_execve(char *kpath, int kargc, char **kargv);
```

do_execve() - replace the caller's image with a fresh ET_EXEC/ET_DYN program (kernel/sched.c).

The caller keeps pid, parent, children, kstack slot family, fd table and limits; everything else (window, VMA, brk view, stack, FPU, FSBASE, name) is rebuilt. Returns only on failure (negative errno); success enters ring 3 and never returns.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kpath` | `char *` |  |  |
| `kargc` | `int` |  |  |
| `kargv` | `char **` |  |  |

**Returns:** `long`

*Called by:* [`sys_linux_execve`](kernel.syscalls_proc.c.md#sys_linux_execve)

---

<a id="do_thread_spawn"></a>

### `do_thread_spawn`

`function` | [headers/sched.h:533](../../headers/sched.h#L533)

```c
long do_thread_spawn(unsigned long fn, unsigned long stack, unsigned long arg);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fn` | `unsigned long` |  |  |
| `stack` | `unsigned long` |  |  |
| `arg` | `unsigned long` |  |  |

**Returns:** `long`

*Called by:* [`sys_minios_thread_spawn`](kernel.syscalls_proc.c.md#sys_minios_thread_spawn)

---

<a id="do_waitpid"></a>

### `do_waitpid`

`function` | [headers/sched.h:535](../../headers/sched.h#L535)

```c
int do_waitpid(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

---

<a id="do_waitpid_nb"></a>

### `do_waitpid_nb`

`function` | [headers/sched.h:536](../../headers/sched.h#L536)

```c
int do_waitpid_nb(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

---

<a id="shell_reap_nb"></a>

### `shell_reap_nb`

`function` | [headers/sched.h:537](../../headers/sched.h#L537)

```c
int shell_reap_nb(int *pid_out, int *code_out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid_out` | `int *` |  |  |
| `code_out` | `int *` |  |  |

**Returns:** `int`

*Called by:* [`shell_run`](kernel.shell.c.md#shell_run)

---

<a id="shell_reap_one"></a>

### `shell_reap_one`

`function` | [headers/sched.h:538](../../headers/sched.h#L538)

```c
int shell_reap_one(int pid, int *code_out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `code_out` | `int *` |  |  |

**Returns:** `int`

---

<a id="shell_nchildren"></a>

### `shell_nchildren`

`function` | [headers/sched.h:539](../../headers/sched.h#L539)

```c
int shell_nchildren(void);
```

**Returns:** `int`

---

<a id="do_waitpid_linux"></a>

### `do_waitpid_linux`

`function` | [headers/sched.h:558](../../headers/sched.h#L558)

```c
int do_waitpid_linux(int pid, int options, int *found, int *kind, unsigned long *cpu_out);
```

define WAITPID_EINTR       (-0x7FFD) define WAIT_KIND_NONE      0 define WAIT_KIND_STOPPED   1 define WAIT_KIND_CONTINUED 2 define LINUX_WUNTRACED     2 define LINUX_WCONTINUED    8 define WAITPID_NOCHILD (-0x7FFE) define LINUX_WEXITED   4 define LINUX_WNOWAIT   0x01000000 define LINUX_WSTOPPED  2 define LINUX_P_ALL     0 define LINUX_P_PID     1 define LINUX_P_PGID    2 define LINUX_P_PIDFD   3

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `options` | `int` |  |  |
| `found` | `int *` |  |  |
| `kind` | `int *` |  |  |
| `cpu_out` | `unsigned long *` |  |  |

**Returns:** `int`

*Called by:* [`sys_linux_wait4`](kernel.syscalls_proc.c.md#sys_linux_wait4)

---

<a id="do_waitid_linux"></a>

### `do_waitid_linux`

`function` | [headers/sched.h:560](../../headers/sched.h#L560)

```c
int do_waitid_linux(int idtype, long id, int options, int *found, int *kind, int *code, unsigned int *uid, unsigned long *cpu, int peek);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idtype` | `int` |  |  |
| `id` | `long` |  |  |
| `options` | `int` |  |  |
| `found` | `int *` |  |  |
| `kind` | `int *` |  |  |
| `code` | `int *` |  |  |
| `uid` | `unsigned int *` |  |  |
| `cpu` | `unsigned long *` |  |  |
| `peek` | `int` |  |  |

**Returns:** `int`

*Called by:* [`sys_linux_waitid`](kernel.syscalls_proc.c.md#sys_linux_waitid)

---

<a id="do_kill"></a>

### `do_kill`

`function` | [headers/sched.h:562](../../headers/sched.h#L562)

```c
int do_kill(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

---

<a id="do_getpgid"></a>

### `do_getpgid`

`function` | [headers/sched.h:567](../../headers/sched.h#L567)

```c
int do_getpgid(int pid);
```

Process groups and sessions (POSIX job control): 0 means the caller for the pid argument and "the target's own pid" for a new group.

The do_* helpers return the id or a negative errno; only the syscall layer touches user pointers.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`sig`](kernel.syscalls_proc.c.md#sig), [`sys_linux_getpgid`](kernel.syscalls_proc.c.md#sys_linux_getpgid), [`sys_linux_getpgrp`](kernel.syscalls_proc.c.md#sys_linux_getpgrp)

---

<a id="do_setpgid"></a>

### `do_setpgid`

`function` | [headers/sched.h:568](../../headers/sched.h#L568)

```c
int do_setpgid(int pid, int pgid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `pgid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall), [`sys_linux_setpgid`](kernel.syscalls_proc.c.md#sys_linux_setpgid)

---

<a id="do_setsid"></a>

### `do_setsid`

`function` | [headers/sched.h:569](../../headers/sched.h#L569)

```c
int do_setsid(void);
```

**Returns:** `int`

*Called by:* [`sys_linux_setsid`](kernel.syscalls_proc.c.md#sys_linux_setsid)

---

<a id="do_getsid"></a>

### `do_getsid`

`function` | [headers/sched.h:570](../../headers/sched.h#L570)

```c
int do_getsid(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`sys_linux_getsid`](kernel.syscalls_proc.c.md#sys_linux_getsid)

---

<a id="timer_tick"></a>

### `timer_tick`

`function` | [headers/sched.h:571](../../headers/sched.h#L571)

```c
void timer_tick(void);
```

---

<a id="pt_clone_user"></a>

### `pt_clone_user`

`function` | [headers/sched.h:574](../../headers/sched.h#L574)

```c
uint64_t pt_clone_user(uint64_t parent_cr3);
```

---- Per-process page tables ----

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `parent_cr3` | `uint64_t` |  |  |

**Returns:** `uint64_t`

*Called by:* [`ETREL_CHILD_STACK_SZ`](kernel.exec.c.md#etrel_child_stack_sz), [`proc_create`](kernel.sched.c.md#proc_create)

---

<a id="pt_free_user"></a>

### `pt_free_user`

`function` | [headers/sched.h:575](../../headers/sched.h#L575)

```c
void pt_free_user(uint64_t cr3);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr3` | `uint64_t` |  |  |

*Called by:* [`ETREL_CHILD_STACK_SZ`](kernel.exec.c.md#etrel_child_stack_sz), [`exec_image_close`](kernel.exec_image.c.md#exec_image_close), [`CPU`](kernel.mm.cow.c.md#cpu), [`do_execve`](kernel.sched.c.md#do_execve), [`do_fork_ex`](kernel.sched.c.md#do_fork_ex)

---

<a id="caller"></a>

### `caller`

`function` | [headers/sched.h:580](../../headers/sched.h#L580)

```c
* caller (shell mrun) reaps it with do_waitpid. Returns pid or -1. * Programs using mmap/VMA or expecting a shared fd table beyond * O_RDONLY stdin-style use are best-effort in this revision. */ int p
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mrun` | `shell` |  |  |

**Returns:** `*`

---

## Macros

<a id="proc_free"></a>

### `PROC_FREE`

`macro` | [headers/sched.h:18](../../headers/sched.h#L18)

```c
#define PROC_FREE
```

---- Process states ----

---

<a id="proc_ready"></a>

### `PROC_READY`

`macro` | [headers/sched.h:19](../../headers/sched.h#L19)

```c
#define PROC_READY
```

---

<a id="proc_running"></a>

### `PROC_RUNNING`

`macro` | [headers/sched.h:20](../../headers/sched.h#L20)

```c
#define PROC_RUNNING
```

---

<a id="proc_blocked"></a>

### `PROC_BLOCKED`

`macro` | [headers/sched.h:21](../../headers/sched.h#L21)

```c
#define PROC_BLOCKED
```

---

<a id="proc_zombie"></a>

### `PROC_ZOMBIE`

`macro` | [headers/sched.h:22](../../headers/sched.h#L22)

```c
#define PROC_ZOMBIE
```

---

<a id="proc_switching"></a>

### `PROC_SWITCHING`

`macro` | [headers/sched.h:26](../../headers/sched.h#L26)

```c
#define PROC_SWITCHING
```

Transient: the owner CPU is between "decided to switch away" and "context fully saved".

Never claimable: a steal here would resume a stale context.  schedule() turns it into READY only after the save.

---

<a id="proc_stopped"></a>

### `PROC_STOPPED`

`macro` | [headers/sched.h:30](../../headers/sched.h#L30)

```c
#define PROC_STOPPED
```

Job control: stopped by SIGSTOP/SIGTSTP (or a default stop signal), resumed by SIGCONT.

A stopped process is not runnable and not a zombie; wait4(WUNTRACED) reports the stop.

---

<a id="max_procs"></a>

### `MAX_PROCS`

`macro` | [headers/sched.h:33](../../headers/sched.h#L33)

```c
#define MAX_PROCS
```

---- Limits ----

---

<a id="proc_umask_default"></a>

### `PROC_UMASK_DEFAULT`

`macro` | [headers/sched.h:34](../../headers/sched.h#L34)

```c
#define PROC_UMASK_DEFAULT
```

---

<a id="proc_kstack_sz"></a>

### `PROC_KSTACK_SZ`

`macro` | [headers/sched.h:35](../../headers/sched.h#L35)

```c
#define PROC_KSTACK_SZ
```

---

<a id="proc_cwd_len"></a>

### `PROC_CWD_LEN`

`macro` | [headers/sched.h:36](../../headers/sched.h#L36)

```c
#define PROC_CWD_LEN
```

---

<a id="max_cpus"></a>

### `MAX_CPUS`

`macro` | [headers/sched.h:39](../../headers/sched.h#L39)

```c
#define MAX_CPUS
```

---- SMP limits ----

---

<a id="boot_cpu"></a>

### `BOOT_CPU`

`macro` | [headers/sched.h:40](../../headers/sched.h#L40)

```c
#define BOOT_CPU
```

---

<a id="ctx_rbp_off"></a>

### `CTX_RBP_OFF`

`macro` | [headers/sched.h:54](../../headers/sched.h#L54)

```c
#define CTX_RBP_OFF
```

Byte offsets into ctx_regs_t for the pure-asm park capture (sched_park_capture in arch/x86/ctx_sw.S, which cannot use C).

Proven by _Static_asserts in kernel/sched.c; never hand-sync.

---

<a id="ctx_rip_off"></a>

### `CTX_RIP_OFF`

`macro` | [headers/sched.h:55](../../headers/sched.h#L55)

```c
#define CTX_RIP_OFF
```

---

<a id="ctx_rsp_off"></a>

### `CTX_RSP_OFF`

`macro` | [headers/sched.h:56](../../headers/sched.h#L56)

```c
#define CTX_RSP_OFF
```

---

<a id="ctx_rflags_off"></a>

### `CTX_RFLAGS_OFF`

`macro` | [headers/sched.h:57](../../headers/sched.h#L57)

```c
#define CTX_RFLAGS_OFF
```

---

<a id="proc_t_size"></a>

### `PROC_T_SIZE`

`macro` | [headers/sched.h:175](../../headers/sched.h#L175)

```c
#define PROC_T_SIZE
```

Single source of truth for the PCB footprint (review fix for the 0a92118 imulq drift): the syscall_entry trampoline in arch/x86/syscall_entry.S cannot use C, so it multiplies pid by PROC_T_SIZE and adds PROC_KSTACK_OFF.

Both immediates derive from headers/syscall_asm.h; the _Static_asserts in kernel.c and kernel/sched.c prove header == struct. Adding a field changes the macros' values automatically on rebuild -- no asm hunt. procs[] itself is a static 64-entry .bss array (~38 KB at 600 B/entry), far below the USER_LOAD_BASE budget enforced by `make check-size`.

---

<a id="nap_io"></a>

### `NAP_IO`

`macro` | [headers/sched.h:181](../../headers/sched.h#L181)

```c
#define NAP_IO
```

Waiting without spinning (docs/spec/smp-sched.md, "Naps"): read the sequence, test the condition, then nap on that sequence.

An event posted in between makes the nap return at once; every nap also ends at the next timer tick, so a condition nobody posts is only noticed later.

---

<a id="nap_time"></a>

### `NAP_TIME`

`macro` | [headers/sched.h:182](../../headers/sched.h#L182)

```c
#define NAP_TIME
```

---

<a id="proc_kstack_off"></a>

### `PROC_KSTACK_OFF`

`macro` | [headers/sched.h:210](../../headers/sched.h#L210)

```c
#define PROC_KSTACK_OFF
```

---

<a id="proc_fpu_off"></a>

### `PROC_FPU_OFF`

`macro` | [headers/sched.h:215](../../headers/sched.h#L215)

```c
#define PROC_FPU_OFF
```

Offset of fpu_save inside proc_t: the ctx_sw.S save/restore paths address it as imm(proc) without C, so it is named here beside PROC_T_SIZE (same imulq-drift lesson: the _Static_asserts in kernel/sched.c prove offset and size against the struct).

---

<a id="proc_pid_off"></a>

### `PROC_PID_OFF`

`macro` | [headers/sched.h:222](../../headers/sched.h#L222)

```c
#define PROC_PID_OFF
```

TLS base offset inside proc_t (saved/restored by ctx_sw.S; the pid field at 152 selects kernel contexts that keep live bases).

Only FSBASE rides the switch: the user GS slot is re-armed to the kernel base by sched_rearm_kgs after every switch, and nothing in the guest ABI consumes a persistent user GS, so storing it would only risk landing a stale user value in the entry swapgs.

---

<a id="proc_fsbase_off"></a>

### `PROC_FSBASE_OFF`

`macro` | [headers/sched.h:223](../../headers/sched.h#L223)

```c
#define PROC_FSBASE_OFF
```

---

<a id="fpu_save_sz"></a>

### `FPU_SAVE_SZ`

`macro` | [headers/sched.h:225](../../headers/sched.h#L225)

```c
#define FPU_SAVE_SZ
```

fxsave/fxrstor image footprint; MXCSR lives at byte 24 of it.

---

<a id="fpu_mxcsr_off"></a>

### `FPU_MXCSR_OFF`

`macro` | [headers/sched.h:226](../../headers/sched.h#L226)

```c
#define FPU_MXCSR_OFF
```

---

<a id="fpu_mxcsr_default"></a>

### `FPU_MXCSR_DEFAULT`

`macro` | [headers/sched.h:227](../../headers/sched.h#L227)

```c
#define FPU_MXCSR_DEFAULT
```

---

<a id="seccomp_min"></a>

### `SECCOMP_MIN`

`macro` | [headers/sched.h:231](../../headers/sched.h#L231)

```c
#define SECCOMP_MIN
```

Seccomp-basic: one bit per MiniOS syscall in the side table owned by proc_sec.c (200..343, three 64-bit words).

Linux-ABI numbers stay unfiltered so a filter cannot break exit.

---

<a id="seccomp_max"></a>

### `SECCOMP_MAX`

`macro` | [headers/sched.h:232](../../headers/sched.h#L232)

```c
#define SECCOMP_MAX
```

---

<a id="seccomp_words"></a>

### `SECCOMP_WORDS`

`macro` | [headers/sched.h:233](../../headers/sched.h#L233)

```c
#define SECCOMP_WORDS
```

---

<a id="seccomp_op_deny_one"></a>

### `SECCOMP_OP_DENY_ONE`

`macro` | [headers/sched.h:236](../../headers/sched.h#L236)

```c
#define SECCOMP_OP_DENY_ONE
```

Seccomp modes for SYS_SECCOMP (238): deny one syscall, allow one back, or deny the whole filterable window except an explicit keep mask.

---

<a id="seccomp_op_allow_one"></a>

### `SECCOMP_OP_ALLOW_ONE`

`macro` | [headers/sched.h:237](../../headers/sched.h#L237)

```c
#define SECCOMP_OP_ALLOW_ONE
```

---

<a id="seccomp_op_deny_all"></a>

### `SECCOMP_OP_DENY_ALL`

`macro` | [headers/sched.h:238](../../headers/sched.h#L238)

```c
#define SECCOMP_OP_DENY_ALL
```

---

<a id="rlim_op_set"></a>

### `RLIM_OP_SET`

`macro` | [headers/sched.h:245](../../headers/sched.h#L245)

```c
#define RLIM_OP_SET
```

Rlimit/cgroups-lite (SYS_RLIMIT, 240): per-process resource caps, all 0 = unlimited (the default).

Inherited across proc_create/clone/spawn. RLIM_AS    total user bytes (brk growth + mmap) beyond the load base RLIM_CPU   timer ticks of CPU time, then SIGKILL-equivalent (137) RLIM_NOFILE open-file count in the process's own fd view (enforced at open against that view, attributed to the opener)

---

<a id="rlim_op_get"></a>

### `RLIM_OP_GET`

`macro` | [headers/sched.h:246](../../headers/sched.h#L246)

```c
#define RLIM_OP_GET
```

---

<a id="rlim_as"></a>

### `RLIM_AS`

`macro` | [headers/sched.h:247](../../headers/sched.h#L247)

```c
#define RLIM_AS
```

---

<a id="rlim_cpu"></a>

### `RLIM_CPU`

`macro` | [headers/sched.h:248](../../headers/sched.h#L248)

```c
#define RLIM_CPU
```

---

<a id="rlim_nofile"></a>

### `RLIM_NOFILE`

`macro` | [headers/sched.h:249](../../headers/sched.h#L249)

```c
#define RLIM_NOFILE
```

---

<a id="rlim_exit_cpu"></a>

### `RLIM_EXIT_CPU`

`macro` | [headers/sched.h:250](../../headers/sched.h#L250)

```c
#define RLIM_EXIT_CPU
```

---

<a id="nice_min"></a>

### `NICE_MIN`

`macro` | [headers/sched.h:252](../../headers/sched.h#L252)

```c
#define NICE_MIN
```

Nice range for SYS_NICE (239): clamped on set, default 0.

---

<a id="nice_max"></a>

### `NICE_MAX`

`macro` | [headers/sched.h:253](../../headers/sched.h#L253)

```c
#define NICE_MAX
```

---

<a id="nice_default"></a>

### `NICE_DEFAULT`

`macro` | [headers/sched.h:254](../../headers/sched.h#L254)

```c
#define NICE_DEFAULT
```

---

<a id="sched_base_quantum"></a>

### `SCHED_BASE_QUANTUM`

`macro` | [headers/sched.h:259](../../headers/sched.h#L259)

```c
#define SCHED_BASE_QUANTUM
```

Fair-share scheduling weights (sched_next_locked): the key that picks the next READY task is vruntime + (nice + OFFSET) * MULT_KEY, and the winner is charged BASE_QUANTUM + (nice + OFFSET) * MULT_CHARGE.

Equal nice degrades to round-robin via the rotating start.

---

<a id="sched_nice_mult_key"></a>

### `SCHED_NICE_MULT_KEY`

`macro` | [headers/sched.h:260](../../headers/sched.h#L260)

```c
#define SCHED_NICE_MULT_KEY
```

---

<a id="sched_nice_mult_charge"></a>

### `SCHED_NICE_MULT_CHARGE`

`macro` | [headers/sched.h:261](../../headers/sched.h#L261)

```c
#define SCHED_NICE_MULT_CHARGE
```

---

<a id="sched_nice_offset"></a>

### `SCHED_NICE_OFFSET`

`macro` | [headers/sched.h:262](../../headers/sched.h#L262)

```c
#define SCHED_NICE_OFFSET
```

---

<a id="clone_vm"></a>

### `CLONE_VM`

`macro` | [headers/sched.h:265](../../headers/sched.h#L265)

```c
#define CLONE_VM
```

clone() flags

---

<a id="clone_files"></a>

### `CLONE_FILES`

`macro` | [headers/sched.h:266](../../headers/sched.h#L266)

```c
#define CLONE_FILES
```

share address space (same CR3)

---

<a id="linux_clone_signal_mask"></a>

### `LINUX_CLONE_SIGNAL_MASK`

`macro` | [headers/sched.h:268](../../headers/sched.h#L268)

```c
#define LINUX_CLONE_SIGNAL_MASK
```

Linux clone(2) flags beyond the MiniOS pair (docs/spec/smp-sched.md).

---

<a id="linux_clone_vm"></a>

### `LINUX_CLONE_VM`

`macro` | [headers/sched.h:269](../../headers/sched.h#L269)

```c
#define LINUX_CLONE_VM
```

exit signal in the low byte

---

<a id="linux_clone_fs"></a>

### `LINUX_CLONE_FS`

`macro` | [headers/sched.h:270](../../headers/sched.h#L270)

```c
#define LINUX_CLONE_FS
```

---

<a id="linux_clone_files"></a>

### `LINUX_CLONE_FILES`

`macro` | [headers/sched.h:271](../../headers/sched.h#L271)

```c
#define LINUX_CLONE_FILES
```

---

<a id="linux_clone_sighand"></a>

### `LINUX_CLONE_SIGHAND`

`macro` | [headers/sched.h:272](../../headers/sched.h#L272)

```c
#define LINUX_CLONE_SIGHAND
```

---

<a id="linux_clone_pidfd"></a>

### `LINUX_CLONE_PIDFD`

`macro` | [headers/sched.h:273](../../headers/sched.h#L273)

```c
#define LINUX_CLONE_PIDFD
```

---

<a id="linux_clone_ptrace"></a>

### `LINUX_CLONE_PTRACE`

`macro` | [headers/sched.h:274](../../headers/sched.h#L274)

```c
#define LINUX_CLONE_PTRACE
```

---

<a id="linux_clone_vfork"></a>

### `LINUX_CLONE_VFORK`

`macro` | [headers/sched.h:275](../../headers/sched.h#L275)

```c
#define LINUX_CLONE_VFORK
```

---

<a id="linux_clone_parent"></a>

### `LINUX_CLONE_PARENT`

`macro` | [headers/sched.h:276](../../headers/sched.h#L276)

```c
#define LINUX_CLONE_PARENT
```

---

<a id="linux_clone_thread"></a>

### `LINUX_CLONE_THREAD`

`macro` | [headers/sched.h:277](../../headers/sched.h#L277)

```c
#define LINUX_CLONE_THREAD
```

---

<a id="linux_clone_newns"></a>

### `LINUX_CLONE_NEWNS`

`macro` | [headers/sched.h:278](../../headers/sched.h#L278)

```c
#define LINUX_CLONE_NEWNS
```

---

<a id="linux_clone_sysvsem"></a>

### `LINUX_CLONE_SYSVSEM`

`macro` | [headers/sched.h:279](../../headers/sched.h#L279)

```c
#define LINUX_CLONE_SYSVSEM
```

---

<a id="linux_clone_settls"></a>

### `LINUX_CLONE_SETTLS`

`macro` | [headers/sched.h:280](../../headers/sched.h#L280)

```c
#define LINUX_CLONE_SETTLS
```

---

<a id="linux_clone_parent_settid"></a>

### `LINUX_CLONE_PARENT_SETTID`

`macro` | [headers/sched.h:281](../../headers/sched.h#L281)

```c
#define LINUX_CLONE_PARENT_SETTID
```

---

<a id="linux_clone_child_cleartid"></a>

### `LINUX_CLONE_CHILD_CLEARTID`

`macro` | [headers/sched.h:282](../../headers/sched.h#L282)

```c
#define LINUX_CLONE_CHILD_CLEARTID
```

---

<a id="linux_clone_detached"></a>

### `LINUX_CLONE_DETACHED`

`macro` | [headers/sched.h:283](../../headers/sched.h#L283)

```c
#define LINUX_CLONE_DETACHED
```

---

<a id="linux_clone_untraced"></a>

### `LINUX_CLONE_UNTRACED`

`macro` | [headers/sched.h:284](../../headers/sched.h#L284)

```c
#define LINUX_CLONE_UNTRACED
```

---

<a id="linux_clone_child_settid"></a>

### `LINUX_CLONE_CHILD_SETTID`

`macro` | [headers/sched.h:285](../../headers/sched.h#L285)

```c
#define LINUX_CLONE_CHILD_SETTID
```

---

<a id="linux_clone_newns_mask"></a>

### `LINUX_CLONE_NEWNS_MASK`

`macro` | [headers/sched.h:286](../../headers/sched.h#L286)

```c
#define LINUX_CLONE_NEWNS_MASK
```

---

<a id="linux_clone_io"></a>

### `LINUX_CLONE_IO`

`macro` | [headers/sched.h:287](../../headers/sched.h#L287)

```c
#define LINUX_CLONE_IO
```

every CLONE_NEW* namespace bit

---

<a id="linux_sigchld"></a>

### `LINUX_SIGCHLD`

`macro` | [headers/sched.h:288](../../headers/sched.h#L288)

```c
#define LINUX_SIGCHLD
```

---

<a id="linux_clone_thread_ok"></a>

### `LINUX_CLONE_THREAD_OK`

`macro` | [headers/sched.h:291](../../headers/sched.h#L291)

```c
#define LINUX_CLONE_THREAD_OK
```

Flags a thread-shaped clone may carry (glibc NPTL sends exactly these plus CLONE_DETACHED on old ABIs); anything else is -EINVAL.

---

<a id="linux_clone_fork_ok"></a>

### `LINUX_CLONE_FORK_OK`

`macro` | [headers/sched.h:296](../../headers/sched.h#L296)

```c
#define LINUX_CLONE_FORK_OK
```

Flags a fork-shaped clone may carry besides the exit signal.

---

<a id="current_pid"></a>

### `current_pid`

`macro` | [headers/sched.h:378](../../headers/sched.h#L378)

```c
#define current_pid
```

---

<a id="desktop_tick_interval"></a>

### `DESKTOP_TICK_INTERVAL`

`macro` | [headers/sched.h:382](../../headers/sched.h#L382)

```c
#define DESKTOP_TICK_INTERVAL
```

---- Limits ----

---

<a id="tss_sel"></a>

### `TSS_SEL`

`macro` | [headers/sched.h:442](../../headers/sched.h#L442)

```c
#define TSS_SEL(cpu)
```

Per-CPU TSS selectors: slot 5 + 2*cpu in the runtime GDT (each TSS descriptor occupies two 8-byte slots).

CPU 0 keeps selector 0x28, exactly as before.

*Called by:* [`tss_init_ap`](kernel.sched.c.md#tss_init_ap)

---

<a id="user_fault_signal"></a>

### `USER_FAULT_SIGNAL`

`macro` | [headers/sched.h:512](../../headers/sched.h#L512)

```c
#define USER_FAULT_SIGNAL
```

Signal a ring-3 fault reports through wait4 (SIGSEGV).

---

<a id="execve_max_args"></a>

### `EXECVE_MAX_ARGS`

`macro` | [headers/sched.h:516](../../headers/sched.h#L516)

```c
#define EXECVE_MAX_ARGS
```

execve argument bounds: at most 32 words, each at most 255 chars plus NUL.

Past either bound the call refuses with -E2BIG, never truncates.

---

<a id="execve_max_arg"></a>

### `EXECVE_MAX_ARG`

`macro` | [headers/sched.h:517](../../headers/sched.h#L517)

```c
#define EXECVE_MAX_ARG
```

---

<a id="waitpid_none"></a>

### `WAITPID_NONE`

`macro` | [headers/sched.h:540](../../headers/sched.h#L540)

```c
#define WAITPID_NONE
```

---

<a id="linux_wnohang"></a>

### `LINUX_WNOHANG`

`macro` | [headers/sched.h:543](../../headers/sched.h#L543)

```c
#define LINUX_WNOHANG
```

Job-control report kinds and the wait4 option bits that request them.

---

<a id="waitpid_eintr"></a>

### `WAITPID_EINTR`

`macro` | [headers/sched.h:544](../../headers/sched.h#L544)

```c
#define WAITPID_EINTR
```

---

<a id="wait_kind_none"></a>

### `WAIT_KIND_NONE`

`macro` | [headers/sched.h:545](../../headers/sched.h#L545)

```c
#define WAIT_KIND_NONE
```

---

<a id="wait_kind_stopped"></a>

### `WAIT_KIND_STOPPED`

`macro` | [headers/sched.h:546](../../headers/sched.h#L546)

```c
#define WAIT_KIND_STOPPED
```

---

<a id="wait_kind_continued"></a>

### `WAIT_KIND_CONTINUED`

`macro` | [headers/sched.h:547](../../headers/sched.h#L547)

```c
#define WAIT_KIND_CONTINUED
```

---

<a id="linux_wuntraced"></a>

### `LINUX_WUNTRACED`

`macro` | [headers/sched.h:548](../../headers/sched.h#L548)

```c
#define LINUX_WUNTRACED
```

---

<a id="linux_wcontinued"></a>

### `LINUX_WCONTINUED`

`macro` | [headers/sched.h:549](../../headers/sched.h#L549)

```c
#define LINUX_WCONTINUED
```

---

<a id="waitpid_nochild"></a>

### `WAITPID_NOCHILD`

`macro` | [headers/sched.h:550](../../headers/sched.h#L550)

```c
#define WAITPID_NOCHILD
```

---

<a id="linux_wexited"></a>

### `LINUX_WEXITED`

`macro` | [headers/sched.h:551](../../headers/sched.h#L551)

```c
#define LINUX_WEXITED
```

---

<a id="linux_wnowait"></a>

### `LINUX_WNOWAIT`

`macro` | [headers/sched.h:552](../../headers/sched.h#L552)

```c
#define LINUX_WNOWAIT
```

---

<a id="linux_wstopped"></a>

### `LINUX_WSTOPPED`

`macro` | [headers/sched.h:553](../../headers/sched.h#L553)

```c
#define LINUX_WSTOPPED
```

---

<a id="linux_p_all"></a>

### `LINUX_P_ALL`

`macro` | [headers/sched.h:554](../../headers/sched.h#L554)

```c
#define LINUX_P_ALL
```

---

<a id="linux_p_pid"></a>

### `LINUX_P_PID`

`macro` | [headers/sched.h:555](../../headers/sched.h#L555)

```c
#define LINUX_P_PID
```

---

<a id="linux_p_pgid"></a>

### `LINUX_P_PGID`

`macro` | [headers/sched.h:556](../../headers/sched.h#L556)

```c
#define LINUX_P_PGID
```

---

<a id="linux_p_pidfd"></a>

### `LINUX_P_PIDFD`

`macro` | [headers/sched.h:557](../../headers/sched.h#L557)

```c
#define LINUX_P_PIDFD
```

---

## Variables

<a id="cpus"></a>

### `cpus`

`variable` `extern` | [headers/sched.h:362](../../headers/sched.h#L362)

```c
extern cpu_t cpus[MAX_CPUS];
```

---

<a id="cpu_count"></a>

### `cpu_count`

`variable` `extern` | [headers/sched.h:363](../../headers/sched.h#L363)

```c
extern int cpu_count;
```

---

<a id="procs"></a>

### `procs`

`variable` `extern` | [headers/sched.h:399](../../headers/sched.h#L399)

```c
extern proc_t procs[MAX_PROCS];
```

---- Shared scheduler data (protected by sched_lock) ----

Invariant: these structures are accessed by the BSP (boot processor)
and will be accessed by APs (application processors) when SMP
scheduling is enabled.  All modifications must hold sched_lock.

Per-CPU data (no lock needed):
  - cpu_t cpus[]: each CPU reads only its own entry via this_cpu()
  - GS base: set to &cpus[cpu_id] for kernel execution

Shared data (protected by sched_lock):
  - procs[]: the process table
  - proc_count: the high-water mark of PIDs
  - scheduler state in schedule(), do_exit(), do_waitpid()

---

<a id="proc_count"></a>

### `proc_count`

`variable` `extern` | [headers/sched.h:400](../../headers/sched.h#L400)

```c
extern int proc_count;
```

---

<a id="sys_ticks"></a>

### `sys_ticks`

`variable` `extern` | [headers/sched.h:401](../../headers/sched.h#L401)

```c
extern volatile uint64_t sys_ticks;
```

---

<a id="user_program_active"></a>

### `user_program_active`

`variable` `extern` | [headers/sched.h:402](../../headers/sched.h#L402)

```c
extern volatile int user_program_active;
```

---

<a id="cvm_foreground_active"></a>

### `cvm_foreground_active`

`variable` `extern` | [headers/sched.h:406](../../headers/sched.h#L406)

```c
extern volatile int cvm_foreground_active;
```

A .cvm module runs synchronously in the shell's foreground frame: it owns PS/2 like user_program_active does, but the timer ISR must not run the desktop tick from inside the interpreter's graphics present path.

---

<a id="sched_lock"></a>

### `sched_lock`

`variable` `extern` | [headers/sched.h:407](../../headers/sched.h#L407)

```c
extern spinlock_t sched_lock;
```

---

<a id="sched_ready"></a>

### `sched_ready`

`variable` `extern` | [headers/sched.h:408](../../headers/sched.h#L408)

```c
extern volatile int sched_ready;
```

---

<a id="ap_idle_proc"></a>

### `ap_idle_proc`

`variable` `extern` | [headers/sched.h:426](../../headers/sched.h#L426)

```c
extern proc_t ap_idle_proc[MAX_CPUS];
```

---- SMP thread execution (roadmap Phase 2.2, first increment) ----

APs (application processors) run CLONE_VM threads: same CR3 as their
parent, so no brk/mmap view switch and no TLB shootdown is needed.
Non-CLONE_VM processes stay on the BSP, which owns the shared
g_brk/user_mmap_cur globals (guarded by mm_lock against concurrent
brk/mmap syscalls from AP threads).

Per-CPU idle contexts: an AP with no READY thread parks in
ap_idle_proc[cpu] (pid -1, never in procs[], never picked by scans)
instead of borrowing procs[0], which the BSP owns.  current_pid == -1
on a CPU means that CPU is idle.

smp_dispatches[cpu] counts threads first dispatched on that CPU; the
`smp` shell builtin reports it, so parallel execution is observable
over the serial console without a framebuffer.

---

<a id="smp_dispatches"></a>

### `smp_dispatches`

`variable` `extern` | [headers/sched.h:430](../../headers/sched.h#L430)

```c
extern volatile unsigned long smp_dispatches[MAX_CPUS];
```

---

<a id="smp_idle_polls"></a>

### `smp_idle_polls`

`variable` `extern` | [headers/sched.h:431](../../headers/sched.h#L431)

```c
extern volatile unsigned long smp_idle_polls[MAX_CPUS];
```

---

<a id="cpu_idle_ticks"></a>

### `cpu_idle_ticks`

`variable` `extern` | [headers/sched.h:434](../../headers/sched.h#L434)

```c
extern volatile unsigned long cpu_idle_ticks[MAX_CPUS];
```

Per-CPU idle ticks at 100 Hz for the MINFO cpu selector (see the sibling definition in kernel/sched.c).

---

<a id="smp_dbg_bad_gs"></a>

### `smp_dbg_bad_gs`

`variable` `extern` | [headers/sched.h:437](../../headers/sched.h#L437)

```c
extern volatile unsigned smp_dbg_bad_gs;
```

Timer ticks that arrived with a GS base outside cpus[] (fail-safe EOI, no scheduling action).

Zero in a healthy boot.

---

<a id="bsp_idtr"></a>

### `bsp_idtr`

`variable` `extern` | [headers/sched.h:446](../../headers/sched.h#L446)

```c
extern idtr_t bsp_idtr;
```

---

<a id="isr_cnt_kbd"></a>

### `isr_cnt_kbd`

`variable` `extern` | [headers/sched.h:455](../../headers/sched.h#L455)

```c
extern volatile unsigned long isr_cnt_kbd;
```

---

<a id="isr_cnt_mouse"></a>

### `isr_cnt_mouse`

`variable` `extern` | [headers/sched.h:456](../../headers/sched.h#L456)

```c
extern volatile unsigned long isr_cnt_mouse;
```

---

<a id="isr_cnt_sb16"></a>

### `isr_cnt_sb16`

`variable` `extern` | [headers/sched.h:457](../../headers/sched.h#L457)

```c
extern volatile unsigned long isr_cnt_sb16;
```

---
