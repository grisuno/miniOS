/** Docstring: Host test for the signal ABI and pure helpers
 * (headers/ksignal.h, make test-signal).
 *
 * Pins the Linux x86-64 frame layout glibc depends on (ucontext,
 * mcontext, siginfo offsets), the set arithmetic the delivery path
 * uses, SIGKILL/SIGSTOP being unblockable, the default-action table
 * and the rflags a sigreturn may restore.
 */

#include <stdio.h>
#include <stddef.h>

#include "ksignal.h"

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { \
        failures++; \
        fprintf(stderr, "FAIL: %s (line %d)\n", (msg), __LINE__); \
    } \
} while (0)

_Static_assert(sizeof(ksignal_mcontext_t) == 256, "mcontext is 256 bytes");
_Static_assert(sizeof(ksignal_ucontext_t) == KSIGNAL_UCONTEXT_BYTES,
               "ucontext is 304 bytes");
_Static_assert(sizeof(ksignal_siginfo_t) == KSIGNAL_SIGINFO_BYTES,
               "siginfo is 128 bytes");
_Static_assert(sizeof(ksignal_frame_t) == KSIGNAL_FRAME_BYTES,
               "frame is 440 bytes");
_Static_assert(offsetof(ksignal_frame_t, uc) == KSIGNAL_UC_OFF,
               "ucontext starts after pretcode");
_Static_assert(offsetof(ksignal_frame_t, uc.uc_mcontext) == KSIGNAL_MCONTEXT_OFF,
               "mcontext at 40 inside ucontext");
_Static_assert(offsetof(ksignal_frame_t, uc.uc_sigmask) == KSIGNAL_SIGMASK_OFF,
               "sigmask after the 256-byte mcontext");
_Static_assert(offsetof(ksignal_frame_t, info) == KSIGNAL_INFO_OFF,
               "siginfo after ucontext");
_Static_assert(offsetof(ksignal_frame_t, fpstate) == KSIGNAL_FPSTATE_OFF,
               "fxsave slot after siginfo, 16-aligned for rsp 8 mod 16");
_Static_assert((KSIGNAL_FPSTATE_OFF % 16) == 8,
               "fxsave slot turns an 8-mod-16 frame into a 16-aligned slot");
_Static_assert(offsetof(ksignal_siginfo_t, si_fields) == 16,
               "siginfo payload starts at 16");
_Static_assert(sizeof(kernel_sigaction_t) == KERNEL_SIGACTION_BYTES,
               "rt_sigaction argument is 32 bytes");

int main(void)
{
    uint64_t set;

    CHECK(signal_valid(1) && signal_valid(LINUX_SIGNAL_MAX), "1..64 valid");
    CHECK(!signal_valid(0) && !signal_valid(-1) && !signal_valid(65),
          "0, negative and past 64 refused");

    CHECK(signal_bit(LINUX_SIGINT) == 0x2ULL, "SIGINT is bit 1");
    CHECK(signal_set_member(signal_set_add(0, LINUX_SIGUSR1), LINUX_SIGUSR1),
          "added signal is a member");
    CHECK(!signal_set_member(signal_set_del(signal_set_add(0, LINUX_SIGUSR1),
                                           LINUX_SIGUSR1), LINUX_SIGUSR1),
          "deleted signal is not a member");

    set = signal_set_normalize(signal_bit(LINUX_SIGKILL) |
                               signal_bit(LINUX_SIGSTOP) |
                               signal_bit(LINUX_SIGTERM));
    CHECK(set == signal_bit(LINUX_SIGTERM), "KILL and STOP never stay blocked");

    CHECK(signal_next_pending(0, 0) == 0, "nothing pending, nothing delivered");
    CHECK(signal_next_pending(signal_bit(LINUX_SIGTERM) |
                              signal_bit(LINUX_SIGINT), 0) == LINUX_SIGINT,
          "lowest pending wins");
    CHECK(signal_next_pending(signal_bit(LINUX_SIGINT), signal_bit(LINUX_SIGINT)) == 0,
          "blocked signal is not deliverable");
    CHECK(signal_next_pending(signal_bit(LINUX_SIGKILL), signal_bit(LINUX_SIGKILL))
              == LINUX_SIGKILL,
          "SIGKILL is delivered even with a poisoned blocked mask");
    CHECK(signal_next_pending(signal_bit(LINUX_SIGSTOP), signal_bit(LINUX_SIGSTOP))
              == LINUX_SIGSTOP,
          "SIGSTOP is delivered even with a poisoned blocked mask");

    CHECK(signal_default_action(LINUX_SIGTERM) == SIGDEF_TERM, "TERM terminates");
    CHECK(signal_default_action(LINUX_SIGSEGV) == SIGDEF_CORE, "SEGV cores");
    CHECK(signal_default_action(LINUX_SIGCHLD) == SIGDEF_IGNORE, "CHLD ignored");
    CHECK(signal_default_action(LINUX_SIGSTOP) == SIGDEF_STOP, "STOP stops");
    CHECK(signal_default_action(LINUX_SIGCONT) == SIGDEF_CONT, "CONT continues");
    CHECK(signal_default_action(LINUX_SIGRTMIN) == SIGDEF_TERM,
          "real-time signals terminate by default");

    set = signal_handler_mask(signal_bit(LINUX_SIGINT), LINUX_SIGUSR1,
                              signal_bit(LINUX_SIGALRM), 0);
    CHECK(signal_set_member(set, LINUX_SIGINT) &&
          signal_set_member(set, LINUX_SIGUSR1) &&
          signal_set_member(set, LINUX_SIGALRM),
          "handler mask blocks old mask, its own signal and sa_mask");
    set = signal_handler_mask(0, LINUX_SIGUSR1, 0, LINUX_SA_NODEFER);
    CHECK(!signal_set_member(set, LINUX_SIGUSR1),
          "SA_NODEFER leaves the signal unblocked");
    set = signal_handler_mask(signal_bit(LINUX_SIGKILL), LINUX_SIGUSR1,
                              signal_bit(LINUX_SIGSTOP), 0);
    CHECK(!signal_set_member(set, LINUX_SIGKILL) &&
          !signal_set_member(set, LINUX_SIGSTOP),
          "handler mask never blocks KILL or STOP");

    CHECK(signal_rflags_restore(0) == KSIGNAL_RFLAGS_FORCE,
          "rflags restore forces IF and bit 1");
    set = signal_rflags_restore(0x1ULL | 0x400ULL | 0x3000ULL | 0x4000ULL |
                               0x100ULL | 0x20000ULL);
    CHECK((set & 0x1ULL) && (set & 0x400ULL), "CF and DF survive");
    CHECK((set & 0x3000ULL) == 0 && (set & 0x4000ULL) == 0 &&
          (set & 0x100ULL) == 0 && (set & 0x20000ULL) == 0,
          "IOPL, NT, TF and VM are dropped");
    CHECK((set & 0x200ULL) != 0, "IF is forced on");

    if (failures == 0) {
        printf("signal: ok\n");
    }
    return failures != 0;
}
