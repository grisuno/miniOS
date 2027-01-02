/*
 * ctx_sw.S  --  x86-64 context switch
 *
 *   void switch_to(proc_t *prev, proc_t *next);
 *   void switch_to_notrap(proc_t *prev, proc_t *next);
 *
 * switch_to saves all registers into prev->ctx, loads them from next->ctx.
 * switch_to_notrap skips the save and only restores: the ISR uses it after
 * parking a preempted ring-3 trap frame where next resumes from (see
 * resume_iretq below), because saving the ISR's own kernel registers over
 * that parked state would destroy it.  Both entries share the restore
 * sequence.  First-time processes have ctx.rip = user_trampoline and
 * ctx.rsp pointing at an iretq frame built by proc_create().
 *
 * RFLAGS: saved into ctx as metadata but NEVER restored by the switch.
 * Restoring them (popfq) before the final ret opens a two-instruction
 * window in which an IPI interrupts a half-switched context.  Every
 * resume path sets its own IF instead: resume_iretq and user_trampoline
 * iretq with the parked/spawned rflags, and kernel continuations re-enable
 * interrupts explicitly (schedule sti's after switch_to returns).
 *
 * FPU/SSE (Phase 0.1, ADR-0014): the save path fxsave's prev's image
 * and the restore path fxrstor's next's, so float-heavy threads keep
 * their XMM/x87 registers across preempts. The image pointer lives at
 * byte 296 of the PCB (PROC_FPU_OFF in sched.h; the C _Static_assert
 * pins the offset, this file mirrors it like the ctx offsets above).
 * A null image is skipped: idle contexts own none, and a skip is always
 * safe (nothing was ever saved there). resume_iretq needs no FPU work:
 * the switch that selected this thread already fxrstor'd its image.
 *
 * Restore order (rdi/rsi swap):
 *   1. rax = &next (freed after saving prev's regs)
 *   2. rdi loaded from next's PCB via rax
 *   3. rsi loaded from next's PCB via rax
 *   4. rdi/rsi swapped via xchg to restore correct values
 *   5. all other regs loaded from PCB via rax
 *   6. rsp switched, rflags restored
 *   7. rip pushed and ret'd into
 */
        .text
        .globl  switch_to
        .globl  switch_to_notrap
        .globl  switch_save_only
        .globl  sched_park_capture
/*
 * sched_park_capture -- park the live schedule() continuation (pure asm).
 * void sched_park_capture(proc_t *cur);  rdi = &cur (ctx at offset 0).
 *
 * Replaces the old __builtin_frame_address/__builtin_return_address C
 * helper with deterministic asm: no builtins, no optimizer interaction.
 * Entered with `call` and no prologue/epilogue, so by construction:
 *   8(%rbp) = schedule()'s return address   -> ctx.rip (see below)
 *   %rbp    = schedule()'s frame pointer     -> ctx.rsp = rbp + 16
 *   (%rbp)  = schedule()'s saved rbp         -> ctx.rbp
 * Only caller-saved regs are touched (rcx); switch_save_only already
 * captured the rest. Offsets mirror CTX_*_OFF in headers/sched.h
 * (asserted in C). Requires frame pointers (CFLAGS_KERN carries
 * -fno-omit-frame-pointer; without it %rbp is meaningless here).
 *
 * rip MUST be 8(%rbp) -- the return into schedule()'s CALLER (yield /
 * do_waitpid / do_exit) -- never (%rsp), the return into schedule()
 * itself. A resume into schedule's tail re-runs the publish/unlock/
 * switch sequence a second time (double unlock of sched_lock plus a
 * switch to the stale nxt), which hangs the machine; a resume into
 * the caller simply continues it (callees restore rsp from rbp with
 * `leave`, so the parked rsp=rbp+16 is exact). This mirrors what GCC
 * lowers __builtin_return_address(0) to (*(rbp+8)) and is the reason
 * the old comment insists the tail must never run twice.
 */
sched_park_capture:
        .cfi_startproc
        movq    8(%rbp), %rcx
        movq    %rcx, 120(%rdi)      /* ctx.rip */
        movq    %rbp, %rcx
        addq    $16, %rcx
        movq    %rcx, 128(%rdi)      /* ctx.rsp */
        movq    (%rbp), %rcx
        movq    %rcx, 48(%rdi)       /* ctx.rbp */
        movq    $0x202, 136(%rdi)    /* ctx.rflags */
        ret
        .cfi_endproc
switch_save_only:
        /* Save-only entry: rdi = prev, (%rsp) = return address.  Captures
         * the live continuation into prev->ctx and RETs to the caller.
         * schedule() uses it under sched_lock so a thread is published
         * READY only with a complete context.  r11d = 0 selects the
         * return; switch_to sets r11d = 1 and falls into the same save
         * before restoring next. */
        xorl    %r11d, %r11d
        jmp     2f
switch_to:
        movl    $1, %r11d
2:
        /* ==== SAVE current process (rdi = &prev) ==== */
        movq    %rax,  0(%rdi)
        movq    %rbx,  8(%rdi)
        movq    %rcx, 16(%rdi)
        movq    %rdx, 24(%rdi)
        movq    %rsi, 32(%rdi)
        movq    %rdi, 40(%rdi)
        movq    %rbp, 48(%rdi)
        movq    %r8,  56(%rdi)
        movq    %r9,  64(%rdi)
        movq    %r10, 72(%rdi)
        movq    %r11, 80(%rdi)
        movq    %r12, 88(%rdi)
        movq    %r13, 96(%rdi)
        movq    %r14,104(%rdi)
        movq    %r15,112(%rdi)
        movq    (%rsp), %rax
        movq    %rax, 120(%rdi)     /* rip */
        leaq    8(%rsp), %rax
        movq    %rax, 128(%rdi)     /* rsp */
        pushfq
        popq    %rax
        movq    %rax, 136(%rdi)     /* rflags */
        movq    %cr3, %rax
        movq    %rax, 144(%rdi)     /* cr3 */
        movq    296(%rdi), %rax     /* fpu_save (PROC_FPU_OFF); 0 skips */
        testq   %rax, %rax
        jz      4f
        fxsave  (%rax)
4:
        pushq   %rcx
        movl    $0xc0000100, %ecx
        rdmsr
        shlq    $32, %rdx
        orq     %rdx, %rax
        movq    %rax, 312(%rdi)     /* fsbase (PROC_FSBASE_OFF), one 64-bit store */
        popq    %rcx
        testl   %r11d, %r11d
        jz      3f
        jmp     switch_to_notrap
3:      ret
switch_to_notrap:
        /* ==== RESTORE next process (rsi = &next) ==== */

        /* 1. Switch page tables */
        movq    144(%rsi), %rax
        movq    %rax, %cr3

        /* 1b. FPU image: rsi still holds &next, so the pointer load can
         * be re-derived after fxrstor clobbers rax. Null skips. */
        movq    %rsi, %rax
        movq    296(%rax), %rax
        testq   %rax, %rax
        jz      5f
        fxrstor (%rax)
        movq    %rsi, %rax
5:

        /* 2. rax = &next (rsi is free to use as scratch now) */
        movq    %rsi, %rax

        /* 3. rdi/rsi cross-restore: load both, then swap */
        movq    32(%rax), %rdi      /* rdi = next->ctx.rsi (temp) */
        movq    40(%rax), %rsi      /* rsi = next->ctx.rdi */
        xchgq   %rdi, %rsi         /* rdi = next->ctx.rdi, rsi = next->ctx.rsi */

        /* 4. All other registers from PCB via rax */
        movq     8(%rax), %rbx
        movq    16(%rax), %rcx
        movq    24(%rax), %rdx
        movq    48(%rax), %rbp
        movq    56(%rax), %r8
        movq    64(%rax), %r9
        movq    72(%rax), %r10
        movq    80(%rax), %r11
        movq    88(%rax), %r12
        movq    96(%rax), %r13
        movq   104(%rax), %r14
        movq   112(%rax), %r15

        pushq   %rcx
        leaq    smp_ap_idle_loop(%rip), %rcx
        cmpq    %rcx, 120(%rax)
        popq    %rcx
        je      6f
        pushq   %rcx
        pushq   %rax
        pushq   %rdx
        movl    $0xc0000100, %ecx
        movq    312(%rax), %rax     /* rax = fsbase */
        movq    %rax, %rdx
        shrq    $32, %rdx           /* edx = high, eax = low */
        wrmsr
        popq    %rdx
        popq    %rax
        popq    %rcx
6:

        /* 5. rsp (switch to next's kernel stack) */
        movq   128(%rax), %rsp

        /* 6. rflags: NOT restored here.  Loading the incoming rflags
         * (IF=1 for a live thread) before the final ret leaves a
         * two-instruction window in which an IPI interrupts a
         * half-switched context — fatal under SMP.  Every resume path
         * sets its own IF instead: resume_iretq and user_trampoline
         * iretq with the parked/spawned rflags, and the AP idle loop
         * sti's explicitly after each switch_to return.  ctx.rflags is
         * saved (metadata, host tests) but never loaded by the switch. */

        /* 7. rip: push target address and ret into it */
        movq   120(%rax), %rax
        pushq  %rax
        ret


/*
 * user_trampoline -- first entry point for a new process.
 * proc_create() sets ctx.rip = user_trampoline and builds an iretq
 * frame on the kernel stack.  switch_to jumps here via ret.
 *
 * The frame at ctx.rsp is already a valid iretq image
 * ([rip, cs, rflags, rsp, ss]), so enter it directly: popping and
 * re-pushing the frame (as an older revision did) clobbers the
 * restored registers, which thread entry needs (the start routine
 * arrives with its argument in rdi, like a normal call).
 */
        .globl  user_trampoline
user_trampoline:
        iretq

/*
 * fork_trampoline -- first entry of a fork child. Identical to
 * user_trampoline except rax is zeroed first: switch_to restores
 * every GPR from the PCB except rax (its own scratch), so a fork
 * child would otherwise resume with whatever rax the previous
 * occupant left. The fork contract (0 in the child) needs it here,
 * in the one instruction before the iretq consumes the frame.
 */
        .globl  fork_trampoline
fork_trampoline:
        /* CLONE_CHILD_SETTID is stored by the child in its own window
         * (fork_child_settid). switch_to restored the caller's registers
         * from the PCB, so every register a C call may clobber is saved
         * around it; nine pushes keep the call 16-byte aligned (the
         * iretq frame top is kstack - 40). */
        pushq   %rax
        pushq   %rcx
        pushq   %rdx
        pushq   %rsi
        pushq   %rdi
        pushq   %r8
        pushq   %r9
        pushq   %r10
        pushq   %r11
        call    fork_child_settid
        popq    %r11
        popq    %r10
        popq    %r9
        popq    %r8
        popq    %rdi
        popq    %rsi
        popq    %rdx
        popq    %rcx
        popq    %rax
        xorl    %eax, %eax
        iretq

/*
 * exec_enter -- enter a freshly adopted image (do_execve tail).
 * rdi = iretq frame address on the new kstack. Zeroes every GPR (the
 * glibc _start contract: rdx must be 0 or it is registered as
 * rtld_fini), loads rsp from rdi, zeroes rdi itself, then iretqs
 * through user_trampoline. A C inline asm cannot do this: GCC may
 * allocate the frame address into a register the zeroing then
 * clobbers, landing rsp at 0 and iretq'ing out of the IVT (alive,
 * silent, IF=0). rdi is the only input and it is consumed last, so
 * no allocation hazard exists here.
 */
        .globl  exec_enter
exec_enter:
        xorl    %eax, %eax
        xorl    %ebx, %ebx
        xorl    %ecx, %ecx
        xorl    %edx, %edx
        xorl    %esi, %esi
        xorl    %ebp, %ebp
        xorl    %r8d, %r8d
        xorl    %r9d, %r9d
        xorl    %r10d, %r10d
        xorl    %r11d, %r11d
        xorl    %r12d, %r12d
        xorl    %r13d, %r13d
        xorl    %r14d, %r14d
        xorl    %r15d, %r15d
        movq    %rdi, %rsp
        xorl    %edi, %edi
        jmp     user_trampoline

/*
 * resume_iretq -- resume a process preempted from ring 3.
 * isr_dispatch copies the preempted trap frame to the process's own
 * kernel stack, points ctx.rsp at the copy and ctx.rip here; switch_to
 * rets here in ring 0, and this stub pops the saved registers and
 * iretqs back to ring 3 with the exact preempted state.  Resuming such
 * a context with a plain ret would keep executing user code at CPL 0.
 * GPR order must match trap_frame_t in kernel/sched.c.
 */
        .globl  resume_iretq
resume_iretq:
        popq    %rax
        popq    %rbx
        popq    %rcx
        popq    %rdx
        popq    %rsi
        popq    %rdi
        popq    %rbp
        popq    %r8
        popq    %r9
        popq    %r10
        popq    %r11
        popq    %r12
        popq    %r13
        popq    %r14
        popq    %r15
        iretq

/*
 * k_run_on_stack -- run an ET_REL child on a dedicated kernel stack.
 * int k_run_on_stack(void *stack_top, prog_entry_t entry, int argc,
 *                    char **argv);
 * rdi=top, rsi=entry, rdx=argc, rcx=argv. Runs entry(argc, argv) with
 * rsp inside the new stack and returns its value. The caller may own
 * only a 16 KB proc slot (SYS_SPAWN from an isolated window reaches
 * k_run_rel on procs[cur].kstack): minigcc/ld recurse deeper than
 * that and smashed whatever the slot abuts (historically the MiniFS
 * statics, losing the mount with no crash). Only caller-saved regs
 * are touched, with one deliberate deviation from SysV: entry is
 * delivered with rsp%16==8, the de facto convention of the legacy
 * spawn path (spawn_execute tail-calls into it), which the
 * sibling-built toolchain objects require -- minigcc's parse_function
 * faults its SIMD spills on a normalized rsp%16==0 (proven: E=0
 * breaks fib.c, E=8 fixes it; all five in-tree ET_REL objects pass
 * the gate under E=8). The caller rsp is stashed on the new stack
 * and restored before ret, so a kexit klongjmp that lands in an
 * outer ksetjmp (caller stack, frames intact) stays valid; both
 * return paths restore before use.
 */
        .globl  k_run_on_stack
k_run_on_stack:
        movq    %rsp, %r8
        movq    %rdi, %rsp
        andq    $-16, %rsp
        subq    $8, %rsp
        pushq   %r8
        movq    %rsi, %r9
        movq    %rdx, %rdi
        movq    %rcx, %rsi
        call    *%r9
        popq    %rsp
        ret
