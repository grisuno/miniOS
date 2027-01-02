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
#include "sched.h"
#include "ksignal.h"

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

#define EPOLL_MAX_ITEMS        128
#define EPOLL_MAX_EVENTS       1024
#define EPOLL_EVENT_BYTES      12
#define EPOLL_CTL_ADD          1
#define EPOLL_CTL_DEL          2
#define EPOLL_CTL_MOD          3
#define EPOLL_CLOEXEC          0x80000
#define EPOLLIN                0x001u
#define EPOLLPRI               0x002u
#define EPOLLOUT               0x004u
#define EPOLLERR               0x008u
#define EPOLLHUP               0x010u
#define EPOLLNVAL              0x020u
#define EPOLLRDNORM            0x040u
#define EPOLLRDBAND            0x080u
#define EPOLLWRNORM            0x100u
#define EPOLLWRBAND            0x200u
#define EPOLLMSG               0x400u
#define EPOLLRDHUP             0x2000u
#define EPOLLWAKEUP            0x20000000u
#define EPOLLEXCLUSIVE         0x10000000u
#define EPOLLONESHOT           0x40000000u
#define EPOLLET                0x80000000u
#define EPOLL_VALID_MASK       (EPOLLIN | EPOLLPRI | EPOLLOUT | EPOLLERR | \
                                EPOLLHUP | EPOLLRDNORM | EPOLLRDBAND | \
                                EPOLLWRNORM | EPOLLWRBAND | EPOLLMSG | \
                                EPOLLRDHUP | EPOLLWAKEUP | EPOLLEXCLUSIVE | \
                                EPOLLONESHOT | EPOLLET)
#define EPOLL_ERR_MASK         (EPOLLERR | EPOLLHUP | EPOLLRDHUP)

struct epoll_item {
    long fd;
    KFILE *target;
    unsigned long long cookie;
    unsigned int events;
    unsigned long long data;
    unsigned int last_ready;
    unsigned int gen;
    unsigned int disabled;
    unsigned int used;
};

struct epoll_state {
    spinlock_t lock;
    int count;
    struct epoll_item items[EPOLL_MAX_ITEMS];
};

struct linux_epoll_event {
    unsigned int events;
    unsigned long long data;
} __attribute__((packed));

_Static_assert(sizeof(struct linux_epoll_event) == EPOLL_EVENT_BYTES,
               "linux epoll_event layout");

/** Docstring: Translate poll(2) bits into the requested epoll event set
 * plus the always-reported error/hangup bits. */
static unsigned int epoll_map_poll(int poll_rev, unsigned int want) {
    unsigned int ev = 0;
    if (poll_rev & NET_POLLIN) ev |= EPOLLIN | EPOLLRDNORM;
    if (poll_rev & NET_POLLOUT) ev |= EPOLLOUT | EPOLLWRNORM;
    if (poll_rev & NET_POLLERR) ev |= EPOLLERR;
    if (poll_rev & NET_POLLHUP) ev |= EPOLLHUP | EPOLLRDHUP;
    if (poll_rev & NET_POLLNVAL) ev |= EPOLLERR | EPOLLHUP | EPOLLRDHUP;
    return ev & (want | EPOLL_ERR_MASK);
}

/** Docstring: 1 when the watched fd still names the same description.
 * Non-sockets compare the pinned KFILE; sockets compare the generation
 * cookie, so close and fd-number reuse both make the item stale. */
static int epoll_item_live_locked(const struct epoll_item *it) {
    if (it->target) return kfd_same_file((int)it->fd, it->target);
    {
        unsigned long long ck = net_fd_cookie(it->fd);
        return ck != 0 && ck == it->cookie;
    }
}

/** Docstring: Drop one item under st->lock, returning the KFILE the
 * caller must kfd_put after unlocking (NULL for sockets or absent). */
static KFILE *epoll_item_clear_locked(struct epoll_state *st, int i) {
    KFILE *drop = st->items[i].target;
    st->items[i].used = 0;
    st->items[i].target = 0;
    st->items[i].cookie = 0;
    if (st->count > 0) st->count--;
    return drop;
}

/** Docstring: Create one epoll instance descriptor, close-on-exec when
 * EPOLL_CLOEXEC is set. */
long sys_linux_epoll_create1(long a1, long a2, long a3, long a4,
                             long a5, long a6) {
    struct epoll_state *st;
    KFILE *f;
    long fd;
    (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    if (a1 & ~(long)EPOLL_CLOEXEC) return -22;
    st = (struct epoll_state *)kmalloc(sizeof(*st));
    if (!st) return -12;
    kmemset(st, 0, sizeof(*st));
    spin_init(&st->lock);
    f = (KFILE *)kmalloc(sizeof(*f));
    if (!f) { kfree(st); return -12; }
    kmemset(f, 0, sizeof(*f));
    f->minifs_ino = -1;
    f->is_epoll = 1;
    f->epoll = st;
    f->ref = 1;
    fd = kfd_claim_file(f, (a1 & EPOLL_CLOEXEC) != 0);
    if (fd < 0) {
        kfree(st);
        kfree(f);
        return fd;
    }
    return fd;
}

void epoll_release(struct epoll_state *st) {
    int i;
    if (!st) return;
    for (i = 0; i < EPOLL_MAX_ITEMS; i++) {
        KFILE *t = st->items[i].target;
        st->items[i].target = 0;
        st->items[i].used = 0;
        if (t) kfd_put(t);
    }
    kfree(st);
}

/** Docstring: epoll_ctl core after the handler copied the event. Watched
 * descriptions are pinned (KFILE) or generation-cookie identified
 * (sockets), nested epoll adds are refused, and state mutates under the
 * per-instance lock. */
static long epoll_ctl_file(long epfd, long op, long fd,
                           unsigned int events, unsigned long long data) {
    KFILE *epf;
    KFILE *new_target = 0, *drop = 0;
    struct epoll_state *st;
    unsigned long long new_cookie = 0;
    irqflags_t flags;
    int i, found = -1;
    long rc = 0;
    if (fd < 0 || fd == epfd) return -22;
    epf = kfd_get((int)epfd);
    if (!epf) return -9;
    if (!epf->is_epoll || !epf->epoll) { kfd_put(epf); return -22; }
    st = epf->epoll;
    if (op == EPOLL_CTL_ADD) {
        if (fd >= NET_FD_BASE) {
            new_cookie = net_fd_cookie(fd);
            if (!new_cookie) { kfd_put(epf); return -9; }
        } else {
            new_target = kfd_get((int)fd);
            if (!new_target) { kfd_put(epf); return -9; }
            if (new_target->is_epoll) {
                kfd_put(new_target);
                kfd_put(epf);
                return -22;
            }
        }
    }
    spin_lock_irqsave(&st->lock, &flags);
    if (op == EPOLL_CTL_ADD) {
        for (i = 0; i < EPOLL_MAX_ITEMS; i++) {
            struct epoll_item *it = &st->items[i];
            if (!it->used || it->fd != fd) continue;
            if (epoll_item_live_locked(it)) { rc = -17; break; }
            drop = epoll_item_clear_locked(st, i);
        }
        if (rc == 0) {
            for (i = 0; i < EPOLL_MAX_ITEMS; i++)
                if (!st->items[i].used) { found = i; break; }
            if (found < 0) rc = -28;
            else {
                struct epoll_item *it = &st->items[found];
                it->used = 1;
                it->fd = fd;
                it->target = new_target;
                it->cookie = new_cookie;
                it->events = events;
                it->data = data;
                it->last_ready = 0;
                it->disabled = 0;
                it->gen++;
                st->count++;
                new_target = 0;
            }
        }
    } else if (op == EPOLL_CTL_MOD) {
        for (i = 0; i < EPOLL_MAX_ITEMS; i++)
            if (st->items[i].used && st->items[i].fd == fd) { found = i; break; }
        if (found < 0) rc = -2;
        else if (!epoll_item_live_locked(&st->items[found])) {
            drop = epoll_item_clear_locked(st, found);
            rc = -2;
        } else {
            struct epoll_item *it = &st->items[found];
            it->events = events;
            it->data = data;
            it->last_ready = 0;
            it->disabled = 0;
            it->gen++;
        }
    } else if (op == EPOLL_CTL_DEL) {
        for (i = 0; i < EPOLL_MAX_ITEMS; i++)
            if (st->items[i].used && st->items[i].fd == fd) { found = i; break; }
        if (found < 0) rc = -2;
        else if (!epoll_item_live_locked(&st->items[found])) {
            drop = epoll_item_clear_locked(st, found);
            rc = -2;
        } else {
            drop = epoll_item_clear_locked(st, found);
        }
    } else {
        rc = -22;
    }
    spin_unlock_irqrestore(&st->lock, flags);
    if (drop) kfd_put(drop);
    if (new_target) kfd_put(new_target);
    kfd_put(epf);
    return rc;
}

/** Docstring: epoll_wait core: scans the interest set under the per-epoll
 * lock, polls each live item outside it, honors level, edge and oneshot
 * semantics, purges closed/reused fds, and waits on io_event_nap or
 * yield for sockets. */
static long epoll_wait_file(long epfd, long out, long maxevents, long timeout_ms) {
    KFILE *epf;
    struct epoll_state *st;
    unsigned long start;
    irqflags_t flags;
    if (maxevents <= 0) return -22;
    if (maxevents > EPOLL_MAX_EVENTS) maxevents = EPOLL_MAX_EVENTS;
    epf = kfd_get((int)epfd);
    if (!epf) return -9;
    if (!epf->is_epoll || !epf->epoll) { kfd_put(epf); return -22; }
    st = epf->epoll;
    start = net_time_ms();
    for (;;) {
        unsigned seq = io_event_seq();
        long n = 0;
        int i, sockets = 0;
        for (i = 0; i < EPOLL_MAX_ITEMS && n < maxevents; i++) {
            struct epoll_item it;
            KFILE *drop = 0;
            unsigned int raw, ready = 0;
            int have = 0, emit = 0, poll_rev;
            spin_lock_irqsave(&st->lock, &flags);
            if (st->items[i].used) {
                if (!epoll_item_live_locked(&st->items[i])) {
                    drop = epoll_item_clear_locked(st, i);
                } else {
                    it = st->items[i];
                    have = 1;
                }
            }
            spin_unlock_irqrestore(&st->lock, flags);
            if (drop) kfd_put(drop);
            if (!have) continue;
            if (it.disabled) continue;
            if (it.fd >= NET_FD_BASE) sockets = 1;
            poll_rev = net_fd_revents(it.fd);
            raw = epoll_map_poll(poll_rev, it.events);
            if (it.events & EPOLLET) {
                ready = raw & ~it.last_ready;
            } else {
                ready = raw;
            }
            if (ready || (it.events & EPOLLET)) {
                KFILE *later_drop = 0;
                spin_lock_irqsave(&st->lock, &flags);
                if (st->items[i].used && st->items[i].gen == it.gen) {
                    if (!epoll_item_live_locked(&st->items[i])) {
                        later_drop = epoll_item_clear_locked(st, i);
                    } else {
                        if (it.events & EPOLLET) st->items[i].last_ready = raw;
                        if (ready && (it.events & EPOLLONESHOT))
                            st->items[i].disabled = 1;
                        if (ready) emit = 1;
                    }
                }
                spin_unlock_irqrestore(&st->lock, flags);
                if (later_drop) kfd_put(later_drop);
            }
            if (emit) {
                struct linux_epoll_event ev;
                ev.events = ready;
                ev.data = it.data;
                kmemcpy((void *)(out + n * EPOLL_EVENT_BYTES), &ev, sizeof(ev));
                n++;
            }
        }
        if (n > 0) { kfd_put(epf); return n; }
        if (timeout_ms == 0) { kfd_put(epf); return 0; }
        if (signal_pending_current()) { kfd_put(epf); return -4; }
        if (timeout_ms > 0 &&
            net_time_ms() - start >= (unsigned long)timeout_ms) {
            kfd_put(epf);
            return 0;
        }
        if (sockets) yield();
        else io_event_nap(seq);
    }
}

/** Docstring: Readiness of the epoll descriptor itself for poll/epoll:
 * translated from each live item's epoll event mask, never hardcoded to
 * POLLIN. */
int epoll_poll_revents(KFILE *f) {
    struct epoll_state *st;
    int i, rev = 0;
    if (!f || !f->is_epoll || !f->epoll) return NET_POLLNVAL;
    st = f->epoll;
    for (i = 0; i < EPOLL_MAX_ITEMS; i++) {
        struct epoll_item it;
        KFILE *drop = 0;
        irqflags_t flags;
        unsigned int ev;
        int have = 0;
        spin_lock_irqsave(&st->lock, &flags);
        if (st->items[i].used) {
            if (!epoll_item_live_locked(&st->items[i])) {
                drop = epoll_item_clear_locked(st, i);
            } else {
                it = st->items[i];
                have = 1;
            }
        }
        spin_unlock_irqrestore(&st->lock, flags);
        if (drop) kfd_put(drop);
        if (!have || it.disabled) continue;
        ev = epoll_map_poll(net_fd_revents(it.fd), it.events);
        if (ev & (EPOLLIN | EPOLLRDNORM | EPOLLRDBAND)) rev |= NET_POLLIN;
        if (ev & (EPOLLOUT | EPOLLWRNORM | EPOLLWRBAND)) rev |= NET_POLLOUT;
        if (ev & EPOLLERR) rev |= NET_POLLERR;
        if (ev & EPOLLHUP) rev |= NET_POLLHUP;
        if (rev) return rev;
    }
    return 0;
}

/** Docstring: epoll_ctl(233): validate and copy one epoll_event then
 * call the instance mutator. DEL ignores the event pointer. */
long sys_linux_epoll_ctl(long a1, long a2, long a3, long a4,
                         long a5, long a6) {
    unsigned int events = 0;
    unsigned long long data = 0;
    (void)a5; (void)a6;
    if (a2 == EPOLL_CTL_ADD || a2 == EPOLL_CTL_MOD) {
        const unsigned char *ev = (const unsigned char *)a4;
        unsigned char raw[EPOLL_EVENT_BYTES];
        SANITIZE_RANGE(ev, EPOLL_EVENT_BYTES);
        kmemcpy(raw, ev, EPOLL_EVENT_BYTES);
        kmemcpy(&events, raw, sizeof(events));
        kmemcpy(&data, raw + 4, sizeof(data));
        if (events & ~(unsigned int)EPOLL_VALID_MASK) return -22;
        if (events & EPOLLEXCLUSIVE) {
            if (a2 != EPOLL_CTL_ADD) return -22;
            if (events & EPOLLONESHOT) return -22;
        }
    } else if (a2 != EPOLL_CTL_DEL) {
        return -22;
    }
    return epoll_ctl_file(a1, a2, a3, events, data);
}

/** Docstring: epoll_wait(232): wait for ready events on an epoll fd. */
long sys_linux_epoll_wait(long a1, long a2, long a3, long a4,
                          long a5, long a6) {
    long cap = a3;
    void *out = (void *)a2;
    (void)a5; (void)a6;
    if (a3 <= 0) return -22;
    if (cap > EPOLL_MAX_EVENTS) cap = EPOLL_MAX_EVENTS;
    SANITIZE_RANGE(out, (unsigned long)cap * EPOLL_EVENT_BYTES);
    return epoll_wait_file(a1, (long)out, a3, a4);
}

/** Docstring: epoll_pwait(281): epoll_wait with a temporary signal mask. */
long sys_linux_epoll_pwait(long a1, long a2, long a3, long a4,
                           long a5, long a6) {
    long cap = a3;
    void *out = (void *)a2;
    uint64_t oldmask = 0, set = 0;
    int swapped = 0;
    long rc;
    if (a3 <= 0) return -22;
    if (cap > EPOLL_MAX_EVENTS) cap = EPOLL_MAX_EVENTS;
    SANITIZE_RANGE(out, (unsigned long)cap * EPOLL_EVENT_BYTES);
    if (a5) {
        const unsigned char *sm = (const unsigned char *)a5;
        if (a6 != (long)LINUX_SIGSET_BYTES) return -22;
        SANITIZE_RANGE(sm, LINUX_SIGSET_BYTES);
        kmemcpy(&set, sm, sizeof(set));
        rc = signal_blocked_set(set, &oldmask);
        if (rc) return rc;
        swapped = 1;
    }
    rc = epoll_wait_file(a1, (long)out, a3, a4);
    if (swapped) signal_blocked_set(oldmask, 0);
    return rc;
}

/** Docstring: ppoll(271): poll(2) with a timespec timeout and optional
 * temporary signal mask. */
long sys_linux_ppoll(long a1, long a2, long a3, long a4, long a5, long a6) {
    long timeout_ms = -1;
    uint64_t oldmask = 0, set = 0;
    int swapped = 0;
    long rc;
    (void)a6;
    if (a2 < 0 || (unsigned long)a2 > (USER_LOAD_END - USER_LOAD_BASE) / 8)
        return -22;
    if (a2 > 0) SANITIZE_RANGE(a1, (unsigned long)a2 * 8);
    if (a3) {
        const long *ts = (const long *)a3;
        unsigned long ms;
        SANITIZE_RANGE(ts, 16);
        if (ts[0] < 0 || ts[1] < 0 || ts[1] > 999999999L) return -22;
        if (ts[0] > SELECT_TIMEOUT_MS_MAX / 1000L) {
            timeout_ms = SELECT_TIMEOUT_MS_MAX;
        } else {
            ms = (unsigned long)ts[0] * 1000UL;
            if (ts[1]) ms += ((unsigned long)ts[1] + 999999UL) / 1000000UL;
            if (ms > (unsigned long)SELECT_TIMEOUT_MS_MAX)
                ms = (unsigned long)SELECT_TIMEOUT_MS_MAX;
            timeout_ms = (long)ms;
        }
    }
    if (a4) {
        const unsigned char *sm = (const unsigned char *)a4;
        if (a5 != (long)LINUX_SIGSET_BYTES) return -22;
        SANITIZE_RANGE(sm, LINUX_SIGSET_BYTES);
        kmemcpy(&set, sm, sizeof(set));
        rc = signal_blocked_set(set, &oldmask);
        if (rc) return rc;
        swapped = 1;
    }
    rc = net_sys_poll(a1, a2, timeout_ms);
    if (swapped) signal_blocked_set(oldmask, 0);
    return rc;
}
