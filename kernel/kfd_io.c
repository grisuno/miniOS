/** Docstring: Linux read, write and poll on an open description, for every
 * port: what blocks, what answers EAGAIN and what a closed end means.
 *
 * The caller has validated the program's buffer and holds a reference on f.
 */
#include "kernel.h"
#include "sched.h"
#include "ksignal.h"
#include "net.h"
#include "pty.h"

#define LINUX_EVENTFD_WORD 8

/* Linux read on a description: an eventfd takes its counter, a pipe read
 * end blocks (yielding) while empty with the writer open unless
 * O_NONBLOCK (-EAGAIN), and reports EOF once the writer closed; every
 * other file reads through kfread. */
long kfile_user_read(KFILE *f, char *buf, long cnt) {
    if (f->is_eventfd) {
        unsigned long long v = 0;
        if (cnt < LINUX_EVENTFD_WORD) return -22;
        for (;;) {
            unsigned seq = io_event_seq();
            if (kevent_read(f, &v) == 0) {
                kmemcpy(buf, &v, LINUX_EVENTFD_WORD);
                return LINUX_EVENTFD_WORD;
            }
            if (f->nonblock) return -11;
            if (signal_pending_current()) return -4;
            io_event_nap(seq);
        }
    }
    if (cnt <= 0) return 0;
    if (f->is_pipe && !f->pipe_write) {
        for (;;) {
            unsigned seq = io_event_seq();
            long r = (long)kfread(buf, 1, (unsigned long)cnt, f);
            if (r > 0) return r;
            if (!kpipe_empty_wopen(f)) return 0;
            if (f->nonblock) return -11;
            if (signal_pending_current()) return -4;
            io_event_nap(seq);
        }
    }
    return (long)kfread(buf, 1, (unsigned long)cnt, f);
}

/* Linux write on a description: an eventfd adds to its counter, a pipe
 * write end blocks (yielding) while full unless O_NONBLOCK and answers
 * -EPIPE once the reader closed; every other file writes through
 * kfwrite. */
long kfile_user_write(KFILE *f, const char *buf, long cnt) {
    if (f->is_eventfd) {
        unsigned long long v = 0;
        long rc;
        if (cnt < LINUX_EVENTFD_WORD) return -22;
        kmemcpy(&v, buf, LINUX_EVENTFD_WORD);
        for (;;) {
            unsigned seq = io_event_seq();
            rc = kevent_write(f, v);
            if (rc == 0) return LINUX_EVENTFD_WORD;
            if (rc != -11 || f->nonblock) return rc;
            if (signal_pending_current()) return -4;
            io_event_nap(seq);
        }
    }
    if (cnt <= 0) return 0;
    if (f->is_pipe && f->pipe_write) {
        long done = 0;
        for (;;) {
            unsigned seq = io_event_seq();
            int wopen = 0, ropen = 0;
            if (kpipe_state(f, 0, 0, &wopen, &ropen) != 0) return -5;
            if (!ropen) return done > 0 ? done : -32;
            done += (long)kfwrite(buf + done, 1, (unsigned long)(cnt - done), f);
            if (done >= cnt) return done;
            if (f->nonblock) return done > 0 ? done : -11;
            if (signal_pending_current()) return done > 0 ? done : -4;
            io_event_nap(seq);
        }
    }
    return (long)kfwrite(buf, 1, (unsigned long)cnt, f);
}

/** Docstring: poll(2) readiness of an open description. */
int kfile_revents(KFILE *f) {
    int rev = 0;
    if (f->is_pty) {
        rev = pty_poll(f);
    } else if (f->is_eventfd) {
        if (kevent_readable(f)) rev |= NET_POLLIN;
        if (kevent_writable(f)) rev |= NET_POLLOUT;
    } else if (f->is_pipe) {
        unsigned avail = 0, space = 0;
        int wopen = 0, ropen = 0;
        if (kpipe_state(f, &avail, &space, &wopen, &ropen) == 0) {
            if (!f->pipe_write) {
                if (avail > 0u) rev |= NET_POLLIN;
                if (!wopen) rev |= NET_POLLHUP;
            } else {
                if (!ropen) rev |= NET_POLLERR;
                else if (space > 0u) rev |= NET_POLLOUT;
            }
        }
    } else {
        rev = NET_POLLIN | NET_POLLOUT;
    }
    return rev;
}
