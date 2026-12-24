/** Docstring: select(2) and pselect6(2) over net_sys_poll, for every port.
 *
 * The fd_set translation is headers/select_map.h. A port calls
 * select_common with the program's arguments as they came.
 */
#include "kernel.h"
#include "sanitize.h"
#include "net.h"
#include "select_map.h"
#include "syscalls_desktop.h"

#define SELECT_EINVAL (-22)
#define SELECT_ENOMEM (-12)
#define SELECT_EBADF (-9)

/* select(2)/pselect6(2).  Static glibc's select() enters pselect6 (270)
 * on x86-64; the fd_set translation lives in headers/select_map.h and the
 * polling itself goes through net_sys_poll, exactly like poll(2).  The
 * pselect6 sigmask argument (a6) is accepted and ignored: MiniOS delivers
 * no signals to ring-3 handlers, and nothing here dereferences it.
 * select's timeval is updated with the remaining budget like Linux;
 * pselect6's timespec is left alone, like Linux. */

#define SELECT_NFDS_MAX       SELECT_FD_SETSIZE
#define SELECT_TIMEVAL_BYTES  16
#define SELECT_TIMESPEC_BYTES 16
/* One day in milliseconds: Linux caps a select timeout to ~24 days; the
 * exact ceiling does not matter, only that the unsigned math cannot wrap. */
#define SELECT_TIMEOUT_MS_MAX (24L * 60L * 60L * 1000L)

/* Convert a sanitized timeval/timespec to a net_sys_poll budget:
 * 0 polls once, -1 waits forever (net_sys_poll's negative timeout).
 * Sub-millisecond fractions round up so a sleep never returns early.
 * Returns 0 on success, -1 on a negative or out-of-range field. */
static int select_timeout_ms(const long *t, int pselect, long *out) {
    long sec = t[0];
    long frac = t[1];
    long frac_limit = pselect ? 999999999L : 999999L;
    unsigned long scale = pselect ? 1000000UL : 1000UL;
    unsigned long ms;
    if (sec < 0 || frac < 0 || frac > frac_limit) return -1;
    if (sec > SELECT_TIMEOUT_MS_MAX / 1000L) {
        *out = SELECT_TIMEOUT_MS_MAX;
        return 0;
    }
    ms = (unsigned long)sec * 1000UL;
    if (frac) ms += ((unsigned long)frac + scale - 1UL) / scale;
    if (ms > (unsigned long)SELECT_TIMEOUT_MS_MAX) ms = (unsigned long)SELECT_TIMEOUT_MS_MAX;
    *out = (long)ms;
    return 0;
}

/* Shared select/pselect6 body.  The fd_sets are copied to the kernel
 * stack at the boundary (SANITIZE_RANGE), the pollfd array lives on the
 * heap (1024 entries do not fit a 16 KB stack frame under
 * -Werror=frame-larger-than=2048), and the result sets are copied back
 * only for the pointers the caller provided. */
long select_common(long nfds, long rp, long wp, long ep, long tp, int pselect) {
    unsigned char rset[SELECT_FD_SET_BYTES], wset[SELECT_FD_SET_BYTES], eset[SELECT_FD_SET_BYTES];
    unsigned char rout[SELECT_FD_SET_BYTES], wout[SELECT_FD_SET_BYTES], eout[SELECT_FD_SET_BYTES];
    unsigned long set_bytes;
    select_pollfd_t *pfd = 0;
    unsigned count = 0, ready = 0;
    long timeout_ms = -1;
    long ret;
    unsigned long t0 = 0;

    if (nfds < 0 || nfds > SELECT_NFDS_MAX) return SELECT_EINVAL;
    set_bytes = ((unsigned long)nfds + 7UL) / 8UL;
    kmemset(rset, 0, sizeof(rset));
    kmemset(wset, 0, sizeof(wset));
    kmemset(eset, 0, sizeof(eset));
    if (set_bytes) {
        if (rp) {
            SANITIZE_RANGE(rp, set_bytes);
            kmemcpy(rset, (const void *)rp, set_bytes);
        }
        if (wp) {
            SANITIZE_RANGE(wp, set_bytes);
            kmemcpy(wset, (const void *)wp, set_bytes);
        }
        if (ep) {
            SANITIZE_RANGE(ep, set_bytes);
            kmemcpy(eset, (const void *)ep, set_bytes);
        }
    }
    if (tp) {
        SANITIZE_RANGE(tp, pselect ? SELECT_TIMESPEC_BYTES : SELECT_TIMEVAL_BYTES);
        if (select_timeout_ms((const long *)tp, pselect, &timeout_ms)) return SELECT_EINVAL;
    }
    count = select_poll_count(rset, wset, eset, (unsigned)nfds);
    if (count) {
        pfd = (select_pollfd_t *)kmalloc((unsigned long)count * sizeof(select_pollfd_t));
        if (!pfd) return SELECT_ENOMEM;
        select_poll_build(pfd, rset, wset, eset, (unsigned)nfds);
    }
    if (timeout_ms > 0) t0 = net_time_ms();
    ret = net_sys_poll((long)pfd, (long)count, timeout_ms);
    if (ret >= 0) {
        if (select_poll_badfd(pfd, count)) {
            ret = SELECT_EBADF;
        } else if (count) {
            ready = select_poll_result(rout, rset, wout, wset, eout, eset, pfd, count);
        }
    }
    if (pfd) kfree(pfd);
    if (ret < 0) return ret;
    if (rp && set_bytes) kmemcpy((void *)rp, rout, set_bytes);
    if (wp && set_bytes) kmemcpy((void *)wp, wout, set_bytes);
    if (ep && set_bytes) kmemcpy((void *)ep, eout, set_bytes);
    if (tp && !pselect && timeout_ms > 0) {
        unsigned long elapsed = net_time_ms() - t0;
        long remaining = (long)elapsed >= timeout_ms ? 0 : timeout_ms - (long)elapsed;
        ((long *)tp)[0] = remaining / 1000;
        ((long *)tp)[1] = (remaining % 1000) * 1000;
    }
    return (long)ready;
}
