# `headers/ksignal.h`

> Source: [headers/ksignal.h:1](../../headers/ksignal.h#L1) | language `h` | coverage 10.8% | [API index](../index.md)

Docstring: ksignal.h -- Linux x86-64 signal ABI and pure helpers.

## Contents

- **Structs:** [`kernel_sigaction_t`](#kernel_sigaction_t), [`signal_altstack_t`](#signal_altstack_t), [`ksignal_mcontext_t`](#ksignal_mcontext_t), [`ksignal_ucontext_t`](#ksignal_ucontext_t), [`ksignal_siginfo_t`](#ksignal_siginfo_t), [`ksignal_frame_t`](#ksignal_frame_t)
- **Functions:** [`signal_bit`](#signal_bit), [`signal_set_member`](#signal_set_member), [`signal_set_add`](#signal_set_add), [`signal_set_del`](#signal_set_del), [`signal_set_normalize`](#signal_set_normalize), [`signal_next_pending`](#signal_next_pending), [`signal_default_action`](#signal_default_action), [`signal_handler_mask`](#signal_handler_mask), [`signal_rflags_restore`](#signal_rflags_restore)
- **Macros:** [`LINUX_NSIG`](#linux_nsig), [`LINUX_SIGNAL_MAX`](#linux_signal_max), [`LINUX_SIGSET_BYTES`](#linux_sigset_bytes), [`LINUX_SS_ONSTACK`](#linux_ss_onstack), [`LINUX_SS_DISABLE`](#linux_ss_disable), [`LINUX_SS_AUTODISARM`](#linux_ss_autodisarm), [`LINUX_STACK_T_BYTES`](#linux_stack_t_bytes), [`LINUX_MINSIGSTKSZ`](#linux_minsigstksz), [`LINUX_SIGHUP`](#linux_sighup), [`LINUX_SIGINT`](#linux_sigint), [`LINUX_SIGQUIT`](#linux_sigquit), [`LINUX_SIGILL`](#linux_sigill), [`LINUX_SIGTRAP`](#linux_sigtrap), [`LINUX_SIGABRT`](#linux_sigabrt), [`LINUX_SIGBUS`](#linux_sigbus), [`LINUX_SIGFPE`](#linux_sigfpe), [`LINUX_SIGKILL`](#linux_sigkill), [`LINUX_SIGUSR1`](#linux_sigusr1), [`LINUX_SIGSEGV`](#linux_sigsegv), [`LINUX_SIGUSR2`](#linux_sigusr2), [`LINUX_SIGPIPE`](#linux_sigpipe), [`LINUX_SIGALRM`](#linux_sigalrm), [`LINUX_SIGTERM`](#linux_sigterm), [`LINUX_SIGCHLD`](#linux_sigchld), [`LINUX_SIGCONT`](#linux_sigcont), [`LINUX_SIGSTOP`](#linux_sigstop), [`LINUX_SIGTSTP`](#linux_sigtstp), [`LINUX_SIGTTIN`](#linux_sigttin), [`LINUX_SIGTTOU`](#linux_sigttou), [`LINUX_SIGURG`](#linux_sigurg), [`LINUX_SIGWINCH`](#linux_sigwinch), [`LINUX_SIGSYS`](#linux_sigsys), [`LINUX_SIGRTMIN`](#linux_sigrtmin), [`LINUX_SIG_DFL`](#linux_sig_dfl), [`LINUX_SIG_IGN`](#linux_sig_ign), [`LINUX_SA_NOCLDSTOP`](#linux_sa_nocldstop), [`LINUX_SA_NOCLDWAIT`](#linux_sa_nocldwait), [`LINUX_SA_SIGINFO`](#linux_sa_siginfo), [`LINUX_SA_RESTORER`](#linux_sa_restorer), [`LINUX_SA_ONSTACK`](#linux_sa_onstack), [`LINUX_SA_RESTART`](#linux_sa_restart), [`LINUX_SA_NODEFER`](#linux_sa_nodefer), [`LINUX_SA_RESETHAND`](#linux_sa_resethand), [`LINUX_SIG_BLOCK`](#linux_sig_block), [`LINUX_SIG_UNBLOCK`](#linux_sig_unblock), [`LINUX_SIG_SETMASK`](#linux_sig_setmask), [`SIGDEF_TERM`](#sigdef_term), [`SIGDEF_CORE`](#sigdef_core), [`SIGDEF_IGNORE`](#sigdef_ignore), [`SIGDEF_STOP`](#sigdef_stop), [`SIGDEF_CONT`](#sigdef_cont), [`LINUX_SI_USER`](#linux_si_user), [`LINUX_SI_KERNEL`](#linux_si_kernel), [`LINUX_SI_TKILL`](#linux_si_tkill), [`LINUX_CLD_EXITED`](#linux_cld_exited), [`LINUX_CLD_KILLED`](#linux_cld_killed), [`LINUX_CLD_DUMPED`](#linux_cld_dumped), [`LINUX_CLD_STOPPED`](#linux_cld_stopped), [`LINUX_CLD_CONTINUED`](#linux_cld_continued), [`KERNEL_SIGACTION_BYTES`](#kernel_sigaction_bytes), [`SIGREG_R8`](#sigreg_r8), [`SIGREG_R9`](#sigreg_r9), [`SIGREG_R10`](#sigreg_r10), [`SIGREG_R11`](#sigreg_r11), [`SIGREG_R12`](#sigreg_r12), [`SIGREG_R13`](#sigreg_r13), [`SIGREG_R14`](#sigreg_r14), [`SIGREG_R15`](#sigreg_r15), [`SIGREG_RDI`](#sigreg_rdi), [`SIGREG_RSI`](#sigreg_rsi), [`SIGREG_RBP`](#sigreg_rbp), [`SIGREG_RBX`](#sigreg_rbx), [`SIGREG_RDX`](#sigreg_rdx), [`SIGREG_RAX`](#sigreg_rax), [`SIGREG_RCX`](#sigreg_rcx), [`SIGREG_RSP`](#sigreg_rsp), [`SIGREG_RIP`](#sigreg_rip), [`SIGREG_EFL`](#sigreg_efl), [`SIGREG_CSGSFS`](#sigreg_csgsfs), [`SIGREG_ERR`](#sigreg_err), [`SIGREG_TRAPNO`](#sigreg_trapno), [`SIGREG_OLDMASK`](#sigreg_oldmask), [`SIGREG_CR2`](#sigreg_cr2), [`SIGREG_NGREG`](#sigreg_ngreg), [`KSIGNAL_UCONTEXT_BYTES`](#ksignal_ucontext_bytes), [`KSIGNAL_UC_SIGMASK_OFF`](#ksignal_uc_sigmask_off), [`KSIGNAL_SIGINFO_BYTES`](#ksignal_siginfo_bytes), [`KSIGNAL_INFO_KILL_PID_OFF`](#ksignal_info_kill_pid_off), [`KSIGNAL_INFO_KILL_UID_OFF`](#ksignal_info_kill_uid_off), [`KSIGNAL_INFO_CHLD_STATUS_OFF`](#ksignal_info_chld_status_off), [`KSIGNAL_INFO_FAULT_ADDR_OFF`](#ksignal_info_fault_addr_off), [`KSIGNAL_FPSTATE_BYTES`](#ksignal_fpstate_bytes), [`KSIGNAL_FPSTATE_MXCSR_OFF`](#ksignal_fpstate_mxcsr_off), [`KSIGNAL_MXCSR_VALID`](#ksignal_mxcsr_valid), [`KSIGNAL_FRAME_BYTES`](#ksignal_frame_bytes), [`KSIGNAL_FRAME_SLACK`](#ksignal_frame_slack), [`KSIGNAL_PRETCODE_BYTES`](#ksignal_pretcode_bytes), [`KSIGNAL_UC_OFF`](#ksignal_uc_off), [`KSIGNAL_MCONTEXT_OFF`](#ksignal_mcontext_off), [`KSIGNAL_SIGMASK_OFF`](#ksignal_sigmask_off), [`KSIGNAL_INFO_OFF`](#ksignal_info_off), [`KSIGNAL_FPSTATE_OFF`](#ksignal_fpstate_off), [`KSIGNAL_RFLAGS_KEEP`](#ksignal_rflags_keep), [`KSIGNAL_RFLAGS_FORCE`](#ksignal_rflags_force)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class kernel_sigaction_t
    <<struct>> kernel_sigaction_t
    class signal_altstack_t
    <<struct>> signal_altstack_t
    class ksignal_mcontext_t
    <<struct>> ksignal_mcontext_t
    class ksignal_ucontext_t
    <<struct>> ksignal_ucontext_t
    class ksignal_siginfo_t
    <<struct>> ksignal_siginfo_t
    class ksignal_frame_t
    <<struct>> ksignal_frame_t
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_ksignal_h__signal_set_add(["signal_set_add"])
    n_headers_ksignal_h__signal_bit(["signal_bit"])
    n_headers_ksignal_h__signal_set_del(["signal_set_del"])
    n_headers_ksignal_h__signal_set_normalize(["signal_set_normalize"])
    n_headers_ksignal_h__signal_next_pending(["signal_next_pending"])
    n_headers_ksignal_h__signal_handler_mask(["signal_handler_mask"])
    n_headers_ksignal_h__signal_set_add --> n_headers_ksignal_h__signal_bit
    n_headers_ksignal_h__signal_set_del --> n_headers_ksignal_h__signal_bit
    n_headers_ksignal_h__signal_set_normalize --> n_headers_ksignal_h__signal_bit
    n_headers_ksignal_h__signal_next_pending --> n_headers_ksignal_h__signal_set_normalize
    n_headers_ksignal_h__signal_handler_mask --> n_headers_ksignal_h__signal_bit
    n_headers_ksignal_h__signal_handler_mask --> n_headers_ksignal_h__signal_set_normalize
```

## Structs

<a id="kernel_sigaction_t"></a>

### `kernel_sigaction_t`

`struct` | [headers/ksignal.h:94](../../headers/ksignal.h#L94)

```c
typedef struct
```

rt_sigaction argument: the layout glibc translates to before the syscall (uapi struct sigaction).

The kernel requires sigsetsize 8.

---

<a id="signal_altstack_t"></a>

### `signal_altstack_t`

`struct` | [headers/ksignal.h:101](../../headers/ksignal.h#L101)

```c
typedef struct
```

---

<a id="ksignal_mcontext_t"></a>

### `ksignal_mcontext_t`

`struct` | [headers/ksignal.h:136](../../headers/ksignal.h#L136)

```c
typedef struct
```

---

<a id="ksignal_ucontext_t"></a>

### `ksignal_ucontext_t`

`struct` | [headers/ksignal.h:142](../../headers/ksignal.h#L142)

```c
typedef struct
```

---

<a id="ksignal_siginfo_t"></a>

### `ksignal_siginfo_t`

`struct` | [headers/ksignal.h:156](../../headers/ksignal.h#L156)

```c
typedef struct
```

---

<a id="ksignal_frame_t"></a>

### `ksignal_frame_t`

`struct` | [headers/ksignal.h:178](../../headers/ksignal.h#L178)

```c
typedef struct
```

---

## Functions

<a id="signal_bit"></a>

### `signal_bit`

`function` `inline` `static` | [headers/ksignal.h:204](../../headers/ksignal.h#L204)

```c
static inline uint64_t signal_bit(int sig)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sig` | `int` |  |  |

**Returns:** `uint64_t`

*Called by:* [`signal_handler_mask`](#signal_handler_mask), [`signal_set_add`](#signal_set_add), [`signal_set_del`](#signal_set_del), [`signal_set_normalize`](#signal_set_normalize), [`signal_send`](kernel.signal.c.md#signal_send)

---

<a id="signal_set_member"></a>

### `signal_set_member`

`function` `inline` `static` | [headers/ksignal.h:208](../../headers/ksignal.h#L208)

```c
static inline int signal_set_member(uint64_t set, int sig)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `set` | `uint64_t` |  |  |
| `sig` | `int` |  |  |

**Returns:** `int`

---

<a id="signal_set_add"></a>

### `signal_set_add`

`function` `inline` `static` | [headers/ksignal.h:212](../../headers/ksignal.h#L212)

```c
static inline uint64_t signal_set_add(uint64_t set, int sig)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `set` | `uint64_t` |  |  |
| `sig` | `int` |  |  |

**Returns:** `uint64_t`

*Calls:* [`signal_bit`](#signal_bit)

---

<a id="signal_set_del"></a>

### `signal_set_del`

`function` `inline` `static` | [headers/ksignal.h:216](../../headers/ksignal.h#L216)

```c
static inline uint64_t signal_set_del(uint64_t set, int sig)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `set` | `uint64_t` |  |  |
| `sig` | `int` |  |  |

**Returns:** `uint64_t`

*Calls:* [`signal_bit`](#signal_bit)

*Called by:* [`signal_deliver_at_return`](kernel.signal.c.md#signal_deliver_at_return)

---

<a id="signal_set_normalize"></a>

### `signal_set_normalize`

`function` `inline` `static` | [headers/ksignal.h:221](../../headers/ksignal.h#L221)

```c
static inline uint64_t signal_set_normalize(uint64_t set)
```

A blocked set never keeps SIGKILL or SIGSTOP: both act regardless.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `set` | `uint64_t` |  |  |

**Returns:** `uint64_t`

*Calls:* [`signal_bit`](#signal_bit)

*Called by:* [`signal_handler_mask`](#signal_handler_mask), [`signal_next_pending`](#signal_next_pending), [`signal_blocked_set`](kernel.signal.c.md#signal_blocked_set), [`sys_linux_sigaction`](kernel.signal.c.md#sys_linux_sigaction), [`sys_linux_sigprocmask`](kernel.signal.c.md#sys_linux_sigprocmask), [`sys_linux_sigreturn`](kernel.signal.c.md#sys_linux_sigreturn)

---

<a id="signal_next_pending"></a>

### `signal_next_pending`

`function` `inline` `static` | [headers/ksignal.h:226](../../headers/ksignal.h#L226)

```c
static inline int signal_next_pending(uint64_t pending, uint64_t blocked)
```

Lowest pending signal not blocked, 0 when none is deliverable.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pending` | `uint64_t` |  |  |
| `blocked` | `uint64_t` |  |  |

**Returns:** `int`

*Calls:* [`signal_set_normalize`](#signal_set_normalize)

*Called by:* [`signal_deliver_at_return`](kernel.signal.c.md#signal_deliver_at_return), [`signal_pending_locked`](kernel.signal.c.md#signal_pending_locked)

---

<a id="signal_default_action"></a>

### `signal_default_action`

`function` `inline` `static` | [headers/ksignal.h:238](../../headers/ksignal.h#L238)

```c
static inline int signal_default_action(int sig)
```

Default action class of a signal with handler SIG_DFL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sig` | `int` |  |  |

**Returns:** `int`

*Called by:* [`signal_deliver_at_return`](kernel.signal.c.md#signal_deliver_at_return), [`signal_pending_locked`](kernel.signal.c.md#signal_pending_locked), [`signal_send`](kernel.signal.c.md#signal_send)

---

<a id="signal_handler_mask"></a>

### `signal_handler_mask`

`function` `inline` `static` | [headers/ksignal.h:268](../../headers/ksignal.h#L268)

```c
static inline uint64_t signal_handler_mask(uint64_t blocked, int sig, uint64_t sa_mask, uint64_t sa_flags)
```

The blocked set a handler runs under: the process mask plus the handler's own mask plus the delivered signal itself, unless SA_NODEFER.

Always normalized (KILL/STOP never block).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `blocked` | `uint64_t` |  |  |
| `sig` | `int` |  |  |
| `sa_mask` | `uint64_t` |  |  |
| `sa_flags` | `uint64_t` |  |  |

**Returns:** `uint64_t`

*Calls:* [`signal_bit`](#signal_bit), [`signal_set_normalize`](#signal_set_normalize)

*Called by:* [`signal_deliver_at_return`](kernel.signal.c.md#signal_deliver_at_return)

---

<a id="signal_rflags_restore"></a>

### `signal_rflags_restore`

`function` `inline` `static` | [headers/ksignal.h:277](../../headers/ksignal.h#L277)

```c
static inline uint64_t signal_rflags_restore(uint64_t saved)
```

rflags restored by sigreturn from a user frame.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `saved` | `uint64_t` |  |  |

**Returns:** `uint64_t`

*Called by:* [`sys_linux_sigreturn`](kernel.signal.c.md#sys_linux_sigreturn)

---

## Macros

<a id="linux_nsig"></a>

### `LINUX_NSIG`

`macro` | [headers/ksignal.h:24](../../headers/ksignal.h#L24)

```c
#define LINUX_NSIG
```

---

<a id="linux_signal_max"></a>

### `LINUX_SIGNAL_MAX`

`macro` | [headers/ksignal.h:25](../../headers/ksignal.h#L25)

```c
#define LINUX_SIGNAL_MAX
```

Linux signal numbers 1..LINUX_SIGNAL_MAX; a fatal one ends its target.

The foreground shell reports a signal death as exit code 128 + sig.

> **Inherited:** Documentation from [`LINUX_SIGNAL_MAX`](#linux_signal_max) (headers/syscalls_proc.h:36).

---

<a id="linux_sigset_bytes"></a>

### `LINUX_SIGSET_BYTES`

`macro` | [headers/ksignal.h:26](../../headers/ksignal.h#L26)

```c
#define LINUX_SIGSET_BYTES
```

---

<a id="linux_ss_onstack"></a>

### `LINUX_SS_ONSTACK`

`macro` | [headers/ksignal.h:27](../../headers/ksignal.h#L27)

```c
#define LINUX_SS_ONSTACK
```

---

<a id="linux_ss_disable"></a>

### `LINUX_SS_DISABLE`

`macro` | [headers/ksignal.h:28](../../headers/ksignal.h#L28)

```c
#define LINUX_SS_DISABLE
```

---

<a id="linux_ss_autodisarm"></a>

### `LINUX_SS_AUTODISARM`

`macro` | [headers/ksignal.h:29](../../headers/ksignal.h#L29)

```c
#define LINUX_SS_AUTODISARM
```

---

<a id="linux_stack_t_bytes"></a>

### `LINUX_STACK_T_BYTES`

`macro` | [headers/ksignal.h:30](../../headers/ksignal.h#L30)

```c
#define LINUX_STACK_T_BYTES
```

---

<a id="linux_minsigstksz"></a>

### `LINUX_MINSIGSTKSZ`

`macro` | [headers/ksignal.h:31](../../headers/ksignal.h#L31)

```c
#define LINUX_MINSIGSTKSZ
```

---

<a id="linux_sighup"></a>

### `LINUX_SIGHUP`

`macro` | [headers/ksignal.h:33](../../headers/ksignal.h#L33)

```c
#define LINUX_SIGHUP
```

---

<a id="linux_sigint"></a>

### `LINUX_SIGINT`

`macro` | [headers/ksignal.h:34](../../headers/ksignal.h#L34)

```c
#define LINUX_SIGINT
```

---

<a id="linux_sigquit"></a>

### `LINUX_SIGQUIT`

`macro` | [headers/ksignal.h:35](../../headers/ksignal.h#L35)

```c
#define LINUX_SIGQUIT
```

---

<a id="linux_sigill"></a>

### `LINUX_SIGILL`

`macro` | [headers/ksignal.h:36](../../headers/ksignal.h#L36)

```c
#define LINUX_SIGILL
```

---

<a id="linux_sigtrap"></a>

### `LINUX_SIGTRAP`

`macro` | [headers/ksignal.h:37](../../headers/ksignal.h#L37)

```c
#define LINUX_SIGTRAP
```

---

<a id="linux_sigabrt"></a>

### `LINUX_SIGABRT`

`macro` | [headers/ksignal.h:38](../../headers/ksignal.h#L38)

```c
#define LINUX_SIGABRT
```

---

<a id="linux_sigbus"></a>

### `LINUX_SIGBUS`

`macro` | [headers/ksignal.h:39](../../headers/ksignal.h#L39)

```c
#define LINUX_SIGBUS
```

---

<a id="linux_sigfpe"></a>

### `LINUX_SIGFPE`

`macro` | [headers/ksignal.h:40](../../headers/ksignal.h#L40)

```c
#define LINUX_SIGFPE
```

---

<a id="linux_sigkill"></a>

### `LINUX_SIGKILL`

`macro` | [headers/ksignal.h:41](../../headers/ksignal.h#L41)

```c
#define LINUX_SIGKILL
```

---

<a id="linux_sigusr1"></a>

### `LINUX_SIGUSR1`

`macro` | [headers/ksignal.h:42](../../headers/ksignal.h#L42)

```c
#define LINUX_SIGUSR1
```

---

<a id="linux_sigsegv"></a>

### `LINUX_SIGSEGV`

`macro` | [headers/ksignal.h:43](../../headers/ksignal.h#L43)

```c
#define LINUX_SIGSEGV
```

---

<a id="linux_sigusr2"></a>

### `LINUX_SIGUSR2`

`macro` | [headers/ksignal.h:44](../../headers/ksignal.h#L44)

```c
#define LINUX_SIGUSR2
```

---

<a id="linux_sigpipe"></a>

### `LINUX_SIGPIPE`

`macro` | [headers/ksignal.h:45](../../headers/ksignal.h#L45)

```c
#define LINUX_SIGPIPE
```

---

<a id="linux_sigalrm"></a>

### `LINUX_SIGALRM`

`macro` | [headers/ksignal.h:46](../../headers/ksignal.h#L46)

```c
#define LINUX_SIGALRM
```

---

<a id="linux_sigterm"></a>

### `LINUX_SIGTERM`

`macro` | [headers/ksignal.h:47](../../headers/ksignal.h#L47)

```c
#define LINUX_SIGTERM
```

---

<a id="linux_sigchld"></a>

### `LINUX_SIGCHLD`

`macro` | [headers/ksignal.h:48](../../headers/ksignal.h#L48)

```c
#define LINUX_SIGCHLD
```

---

<a id="linux_sigcont"></a>

### `LINUX_SIGCONT`

`macro` | [headers/ksignal.h:49](../../headers/ksignal.h#L49)

```c
#define LINUX_SIGCONT
```

---

<a id="linux_sigstop"></a>

### `LINUX_SIGSTOP`

`macro` | [headers/ksignal.h:50](../../headers/ksignal.h#L50)

```c
#define LINUX_SIGSTOP
```

---

<a id="linux_sigtstp"></a>

### `LINUX_SIGTSTP`

`macro` | [headers/ksignal.h:51](../../headers/ksignal.h#L51)

```c
#define LINUX_SIGTSTP
```

---

<a id="linux_sigttin"></a>

### `LINUX_SIGTTIN`

`macro` | [headers/ksignal.h:52](../../headers/ksignal.h#L52)

```c
#define LINUX_SIGTTIN
```

---

<a id="linux_sigttou"></a>

### `LINUX_SIGTTOU`

`macro` | [headers/ksignal.h:53](../../headers/ksignal.h#L53)

```c
#define LINUX_SIGTTOU
```

---

<a id="linux_sigurg"></a>

### `LINUX_SIGURG`

`macro` | [headers/ksignal.h:54](../../headers/ksignal.h#L54)

```c
#define LINUX_SIGURG
```

---

<a id="linux_sigwinch"></a>

### `LINUX_SIGWINCH`

`macro` | [headers/ksignal.h:55](../../headers/ksignal.h#L55)

```c
#define LINUX_SIGWINCH
```

---

<a id="linux_sigsys"></a>

### `LINUX_SIGSYS`

`macro` | [headers/ksignal.h:56](../../headers/ksignal.h#L56)

```c
#define LINUX_SIGSYS
```

---

<a id="linux_sigrtmin"></a>

### `LINUX_SIGRTMIN`

`macro` | [headers/ksignal.h:57](../../headers/ksignal.h#L57)

```c
#define LINUX_SIGRTMIN
```

---

<a id="linux_sig_dfl"></a>

### `LINUX_SIG_DFL`

`macro` | [headers/ksignal.h:59](../../headers/ksignal.h#L59)

```c
#define LINUX_SIG_DFL
```

---

<a id="linux_sig_ign"></a>

### `LINUX_SIG_IGN`

`macro` | [headers/ksignal.h:60](../../headers/ksignal.h#L60)

```c
#define LINUX_SIG_IGN
```

---

<a id="linux_sa_nocldstop"></a>

### `LINUX_SA_NOCLDSTOP`

`macro` | [headers/ksignal.h:62](../../headers/ksignal.h#L62)

```c
#define LINUX_SA_NOCLDSTOP
```

---

<a id="linux_sa_nocldwait"></a>

### `LINUX_SA_NOCLDWAIT`

`macro` | [headers/ksignal.h:63](../../headers/ksignal.h#L63)

```c
#define LINUX_SA_NOCLDWAIT
```

---

<a id="linux_sa_siginfo"></a>

### `LINUX_SA_SIGINFO`

`macro` | [headers/ksignal.h:64](../../headers/ksignal.h#L64)

```c
#define LINUX_SA_SIGINFO
```

---

<a id="linux_sa_restorer"></a>

### `LINUX_SA_RESTORER`

`macro` | [headers/ksignal.h:65](../../headers/ksignal.h#L65)

```c
#define LINUX_SA_RESTORER
```

---

<a id="linux_sa_onstack"></a>

### `LINUX_SA_ONSTACK`

`macro` | [headers/ksignal.h:66](../../headers/ksignal.h#L66)

```c
#define LINUX_SA_ONSTACK
```

---

<a id="linux_sa_restart"></a>

### `LINUX_SA_RESTART`

`macro` | [headers/ksignal.h:67](../../headers/ksignal.h#L67)

```c
#define LINUX_SA_RESTART
```

---

<a id="linux_sa_nodefer"></a>

### `LINUX_SA_NODEFER`

`macro` | [headers/ksignal.h:68](../../headers/ksignal.h#L68)

```c
#define LINUX_SA_NODEFER
```

---

<a id="linux_sa_resethand"></a>

### `LINUX_SA_RESETHAND`

`macro` | [headers/ksignal.h:69](../../headers/ksignal.h#L69)

```c
#define LINUX_SA_RESETHAND
```

---

<a id="linux_sig_block"></a>

### `LINUX_SIG_BLOCK`

`macro` | [headers/ksignal.h:71](../../headers/ksignal.h#L71)

```c
#define LINUX_SIG_BLOCK
```

---

<a id="linux_sig_unblock"></a>

### `LINUX_SIG_UNBLOCK`

`macro` | [headers/ksignal.h:72](../../headers/ksignal.h#L72)

```c
#define LINUX_SIG_UNBLOCK
```

---

<a id="linux_sig_setmask"></a>

### `LINUX_SIG_SETMASK`

`macro` | [headers/ksignal.h:73](../../headers/ksignal.h#L73)

```c
#define LINUX_SIG_SETMASK
```

---

<a id="sigdef_term"></a>

### `SIGDEF_TERM`

`macro` | [headers/ksignal.h:76](../../headers/ksignal.h#L76)

```c
#define SIGDEF_TERM
```

Default-action classes (signal(7)).

---

<a id="sigdef_core"></a>

### `SIGDEF_CORE`

`macro` | [headers/ksignal.h:77](../../headers/ksignal.h#L77)

```c
#define SIGDEF_CORE
```

---

<a id="sigdef_ignore"></a>

### `SIGDEF_IGNORE`

`macro` | [headers/ksignal.h:78](../../headers/ksignal.h#L78)

```c
#define SIGDEF_IGNORE
```

---

<a id="sigdef_stop"></a>

### `SIGDEF_STOP`

`macro` | [headers/ksignal.h:79](../../headers/ksignal.h#L79)

```c
#define SIGDEF_STOP
```

---

<a id="sigdef_cont"></a>

### `SIGDEF_CONT`

`macro` | [headers/ksignal.h:80](../../headers/ksignal.h#L80)

```c
#define SIGDEF_CONT
```

---

<a id="linux_si_user"></a>

### `LINUX_SI_USER`

`macro` | [headers/ksignal.h:83](../../headers/ksignal.h#L83)

```c
#define LINUX_SI_USER
```

siginfo si_code values the kernel produces.

---

<a id="linux_si_kernel"></a>

### `LINUX_SI_KERNEL`

`macro` | [headers/ksignal.h:84](../../headers/ksignal.h#L84)

```c
#define LINUX_SI_KERNEL
```

---

<a id="linux_si_tkill"></a>

### `LINUX_SI_TKILL`

`macro` | [headers/ksignal.h:85](../../headers/ksignal.h#L85)

```c
#define LINUX_SI_TKILL
```

---

<a id="linux_cld_exited"></a>

### `LINUX_CLD_EXITED`

`macro` | [headers/ksignal.h:86](../../headers/ksignal.h#L86)

```c
#define LINUX_CLD_EXITED
```

---

<a id="linux_cld_killed"></a>

### `LINUX_CLD_KILLED`

`macro` | [headers/ksignal.h:87](../../headers/ksignal.h#L87)

```c
#define LINUX_CLD_KILLED
```

---

<a id="linux_cld_dumped"></a>

### `LINUX_CLD_DUMPED`

`macro` | [headers/ksignal.h:88](../../headers/ksignal.h#L88)

```c
#define LINUX_CLD_DUMPED
```

---

<a id="linux_cld_stopped"></a>

### `LINUX_CLD_STOPPED`

`macro` | [headers/ksignal.h:89](../../headers/ksignal.h#L89)

```c
#define LINUX_CLD_STOPPED
```

---

<a id="linux_cld_continued"></a>

### `LINUX_CLD_CONTINUED`

`macro` | [headers/ksignal.h:90](../../headers/ksignal.h#L90)

```c
#define LINUX_CLD_CONTINUED
```

---

<a id="kernel_sigaction_bytes"></a>

### `KERNEL_SIGACTION_BYTES`

`macro` | [headers/ksignal.h:108](../../headers/ksignal.h#L108)

```c
#define KERNEL_SIGACTION_BYTES
```

---

<a id="sigreg_r8"></a>

### `SIGREG_R8`

`macro` | [headers/ksignal.h:111](../../headers/ksignal.h#L111)

```c
#define SIGREG_R8
```

mcontext gregs indexes (glibc REG_* order).

---

<a id="sigreg_r9"></a>

### `SIGREG_R9`

`macro` | [headers/ksignal.h:112](../../headers/ksignal.h#L112)

```c
#define SIGREG_R9
```

---

<a id="sigreg_r10"></a>

### `SIGREG_R10`

`macro` | [headers/ksignal.h:113](../../headers/ksignal.h#L113)

```c
#define SIGREG_R10
```

---

<a id="sigreg_r11"></a>

### `SIGREG_R11`

`macro` | [headers/ksignal.h:114](../../headers/ksignal.h#L114)

```c
#define SIGREG_R11
```

---

<a id="sigreg_r12"></a>

### `SIGREG_R12`

`macro` | [headers/ksignal.h:115](../../headers/ksignal.h#L115)

```c
#define SIGREG_R12
```

---

<a id="sigreg_r13"></a>

### `SIGREG_R13`

`macro` | [headers/ksignal.h:116](../../headers/ksignal.h#L116)

```c
#define SIGREG_R13
```

---

<a id="sigreg_r14"></a>

### `SIGREG_R14`

`macro` | [headers/ksignal.h:117](../../headers/ksignal.h#L117)

```c
#define SIGREG_R14
```

---

<a id="sigreg_r15"></a>

### `SIGREG_R15`

`macro` | [headers/ksignal.h:118](../../headers/ksignal.h#L118)

```c
#define SIGREG_R15
```

---

<a id="sigreg_rdi"></a>

### `SIGREG_RDI`

`macro` | [headers/ksignal.h:119](../../headers/ksignal.h#L119)

```c
#define SIGREG_RDI
```

---

<a id="sigreg_rsi"></a>

### `SIGREG_RSI`

`macro` | [headers/ksignal.h:120](../../headers/ksignal.h#L120)

```c
#define SIGREG_RSI
```

---

<a id="sigreg_rbp"></a>

### `SIGREG_RBP`

`macro` | [headers/ksignal.h:121](../../headers/ksignal.h#L121)

```c
#define SIGREG_RBP
```

---

<a id="sigreg_rbx"></a>

### `SIGREG_RBX`

`macro` | [headers/ksignal.h:122](../../headers/ksignal.h#L122)

```c
#define SIGREG_RBX
```

---

<a id="sigreg_rdx"></a>

### `SIGREG_RDX`

`macro` | [headers/ksignal.h:123](../../headers/ksignal.h#L123)

```c
#define SIGREG_RDX
```

---

<a id="sigreg_rax"></a>

### `SIGREG_RAX`

`macro` | [headers/ksignal.h:124](../../headers/ksignal.h#L124)

```c
#define SIGREG_RAX
```

---

<a id="sigreg_rcx"></a>

### `SIGREG_RCX`

`macro` | [headers/ksignal.h:125](../../headers/ksignal.h#L125)

```c
#define SIGREG_RCX
```

---

<a id="sigreg_rsp"></a>

### `SIGREG_RSP`

`macro` | [headers/ksignal.h:126](../../headers/ksignal.h#L126)

```c
#define SIGREG_RSP
```

---

<a id="sigreg_rip"></a>

### `SIGREG_RIP`

`macro` | [headers/ksignal.h:127](../../headers/ksignal.h#L127)

```c
#define SIGREG_RIP
```

---

<a id="sigreg_efl"></a>

### `SIGREG_EFL`

`macro` | [headers/ksignal.h:128](../../headers/ksignal.h#L128)

```c
#define SIGREG_EFL
```

---

<a id="sigreg_csgsfs"></a>

### `SIGREG_CSGSFS`

`macro` | [headers/ksignal.h:129](../../headers/ksignal.h#L129)

```c
#define SIGREG_CSGSFS
```

---

<a id="sigreg_err"></a>

### `SIGREG_ERR`

`macro` | [headers/ksignal.h:130](../../headers/ksignal.h#L130)

```c
#define SIGREG_ERR
```

---

<a id="sigreg_trapno"></a>

### `SIGREG_TRAPNO`

`macro` | [headers/ksignal.h:131](../../headers/ksignal.h#L131)

```c
#define SIGREG_TRAPNO
```

---

<a id="sigreg_oldmask"></a>

### `SIGREG_OLDMASK`

`macro` | [headers/ksignal.h:132](../../headers/ksignal.h#L132)

```c
#define SIGREG_OLDMASK
```

---

<a id="sigreg_cr2"></a>

### `SIGREG_CR2`

`macro` | [headers/ksignal.h:133](../../headers/ksignal.h#L133)

```c
#define SIGREG_CR2
```

---

<a id="sigreg_ngreg"></a>

### `SIGREG_NGREG`

`macro` | [headers/ksignal.h:134](../../headers/ksignal.h#L134)

```c
#define SIGREG_NGREG
```

---

<a id="ksignal_ucontext_bytes"></a>

### `KSIGNAL_UCONTEXT_BYTES`

`macro` | [headers/ksignal.h:153](../../headers/ksignal.h#L153)

```c
#define KSIGNAL_UCONTEXT_BYTES
```

---

<a id="ksignal_uc_sigmask_off"></a>

### `KSIGNAL_UC_SIGMASK_OFF`

`macro` | [headers/ksignal.h:154](../../headers/ksignal.h#L154)

```c
#define KSIGNAL_UC_SIGMASK_OFF
```

---

<a id="ksignal_siginfo_bytes"></a>

### `KSIGNAL_SIGINFO_BYTES`

`macro` | [headers/ksignal.h:164](../../headers/ksignal.h#L164)

```c
#define KSIGNAL_SIGINFO_BYTES
```

---

<a id="ksignal_info_kill_pid_off"></a>

### `KSIGNAL_INFO_KILL_PID_OFF`

`macro` | [headers/ksignal.h:165](../../headers/ksignal.h#L165)

```c
#define KSIGNAL_INFO_KILL_PID_OFF
```

---

<a id="ksignal_info_kill_uid_off"></a>

### `KSIGNAL_INFO_KILL_UID_OFF`

`macro` | [headers/ksignal.h:166](../../headers/ksignal.h#L166)

```c
#define KSIGNAL_INFO_KILL_UID_OFF
```

---

<a id="ksignal_info_chld_status_off"></a>

### `KSIGNAL_INFO_CHLD_STATUS_OFF`

`macro` | [headers/ksignal.h:167](../../headers/ksignal.h#L167)

```c
#define KSIGNAL_INFO_CHLD_STATUS_OFF
```

---

<a id="ksignal_info_fault_addr_off"></a>

### `KSIGNAL_INFO_FAULT_ADDR_OFF`

`macro` | [headers/ksignal.h:168](../../headers/ksignal.h#L168)

```c
#define KSIGNAL_INFO_FAULT_ADDR_OFF
```

---

<a id="ksignal_fpstate_bytes"></a>

### `KSIGNAL_FPSTATE_BYTES`

`macro` | [headers/ksignal.h:174](../../headers/ksignal.h#L174)

```c
#define KSIGNAL_FPSTATE_BYTES
```

The FPU image is the legacy fxsave area (512 bytes, 16-aligned), placed after the siginfo so every glibc-visible offset above is unchanged. uc_mcontext.fpregs points at it; rt_sigreturn restores it when the handler leaves that pointer alone.

---

<a id="ksignal_fpstate_mxcsr_off"></a>

### `KSIGNAL_FPSTATE_MXCSR_OFF`

`macro` | [headers/ksignal.h:175](../../headers/ksignal.h#L175)

```c
#define KSIGNAL_FPSTATE_MXCSR_OFF
```

---

<a id="ksignal_mxcsr_valid"></a>

### `KSIGNAL_MXCSR_VALID`

`macro` | [headers/ksignal.h:176](../../headers/ksignal.h#L176)

```c
#define KSIGNAL_MXCSR_VALID
```

---

<a id="ksignal_frame_bytes"></a>

### `KSIGNAL_FRAME_BYTES`

`macro` | [headers/ksignal.h:185](../../headers/ksignal.h#L185)

```c
#define KSIGNAL_FRAME_BYTES
```

---

<a id="ksignal_frame_slack"></a>

### `KSIGNAL_FRAME_SLACK`

`macro` | [headers/ksignal.h:186](../../headers/ksignal.h#L186)

```c
#define KSIGNAL_FRAME_SLACK
```

---

<a id="ksignal_pretcode_bytes"></a>

### `KSIGNAL_PRETCODE_BYTES`

`macro` | [headers/ksignal.h:187](../../headers/ksignal.h#L187)

```c
#define KSIGNAL_PRETCODE_BYTES
```

---

<a id="ksignal_uc_off"></a>

### `KSIGNAL_UC_OFF`

`macro` | [headers/ksignal.h:188](../../headers/ksignal.h#L188)

```c
#define KSIGNAL_UC_OFF
```

---

<a id="ksignal_mcontext_off"></a>

### `KSIGNAL_MCONTEXT_OFF`

`macro` | [headers/ksignal.h:189](../../headers/ksignal.h#L189)

```c
#define KSIGNAL_MCONTEXT_OFF
```

---

<a id="ksignal_sigmask_off"></a>

### `KSIGNAL_SIGMASK_OFF`

`macro` | [headers/ksignal.h:190](../../headers/ksignal.h#L190)

```c
#define KSIGNAL_SIGMASK_OFF
```

---

<a id="ksignal_info_off"></a>

### `KSIGNAL_INFO_OFF`

`macro` | [headers/ksignal.h:191](../../headers/ksignal.h#L191)

```c
#define KSIGNAL_INFO_OFF
```

---

<a id="ksignal_fpstate_off"></a>

### `KSIGNAL_FPSTATE_OFF`

`macro` | [headers/ksignal.h:192](../../headers/ksignal.h#L192)

```c
#define KSIGNAL_FPSTATE_OFF
```

---

<a id="ksignal_rflags_keep"></a>

### `KSIGNAL_RFLAGS_KEEP`

`macro` | [headers/ksignal.h:197](../../headers/ksignal.h#L197)

```c
#define KSIGNAL_RFLAGS_KEEP
```

User rflags bits a sigreturn may restore: arithmetic flags, DF and OF.

IF is forced on (ring 3 never runs with it off) and IOPL, NT, TF, VM, RF, AC and the ID bit never come back from a user frame.

---

<a id="ksignal_rflags_force"></a>

### `KSIGNAL_RFLAGS_FORCE`

`macro` | [headers/ksignal.h:198](../../headers/ksignal.h#L198)

```c
#define KSIGNAL_RFLAGS_FORCE
```

---
