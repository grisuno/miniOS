/** big_stack.c - run the FreeDom GUI on a thread with a Linux-sized stack
 * (docs/spec/network.md, freedom-gui).
 *
 * Upstream FreeDom lays pages out with frames of several hundred kilobytes
 * (layout_for_frame alone reserves about 360 KB) and assumes the 8 MB main
 * stack of a Linux process. A MiniOS process has MINIOS_USER_STACK_SIZE (1 MB),
 * so the first nested layout faulted past the guard. The link wraps
 * ui_run_browser (-Wl,--wrap=ui_run_browser) and this file runs the real one on
 * a pthread whose stack is allocated here, leaving the kernel layout untouched.
 */
#include <errno.h>
#include <pthread.h>
#include <stddef.h>

#include "ui.h"

#define FREEDOM_GUI_THREAD_STACK_BYTES (16UL * 1024UL * 1024UL)

extern ui_status __real_ui_run_browser(const char *start_url);

typedef struct gui_job {
    const char *start_url;
    ui_status   status;
} gui_job;

/** Thread entry: runs the browser to completion and records its status. */
static void *gui_thread_main(void *arg) {
    gui_job *job = (gui_job *)arg;
    job->status = __real_ui_run_browser(job->start_url);
    return NULL;
}

/** Runs ui_run_browser on the large stack; falls back to the caller's own stack
 * when a thread cannot be made, so a refused thread degrades to the old
 * behaviour instead of refusing to start. */
ui_status __wrap_ui_run_browser(const char *start_url) {
    gui_job job = { start_url, UI_ERR_INTERNAL };
    pthread_attr_t attr;
    pthread_t tid;
    if (pthread_attr_init(&attr) != 0) return __real_ui_run_browser(start_url);
    if (pthread_attr_setstacksize(&attr, FREEDOM_GUI_THREAD_STACK_BYTES) != 0 ||
        pthread_create(&tid, &attr, gui_thread_main, &job) != 0) {
        pthread_attr_destroy(&attr);
        return __real_ui_run_browser(start_url);
    }
    pthread_attr_destroy(&attr);
    (void)pthread_join(tid, NULL);
    return job.status;
}
