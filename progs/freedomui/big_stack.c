/** big_stack.c - run the FreeDom GUI on a Linux-sized stack
 * (docs/spec/network.md, freedom-gui).
 *
 * Upstream FreeDom lays pages out with frames of several hundred kilobytes
 * (layout_for_frame alone reserves about 360 KB) and assumes the 8 MB main
 * stack of a Linux process. A MiniOS process has MINIOS_USER_STACK_SIZE (1 MB),
 * so the first nested layout faulted past the guard. The link wraps
 * ui_run_browser (-Wl,--wrap=ui_run_browser) and this file runs the real one on
 * a mapped stack, still on the main thread.
 *
 * The main thread matters: every page lives in a forked, re-executed worker,
 * and the MiniOS kernel refuses fork from a CLONE_VM thread, so a GUI running
 * on a pthread answered "Failed to spawn sandboxed tab" to every page.
 */
#include <stddef.h>
#include <sys/mman.h>
#include <ucontext.h>

#include "ui.h"

#define FREEDOM_GUI_STACK_BYTES (16UL * 1024UL * 1024UL)
#define FREEDOM_GUI_GUARD_BYTES 4096UL

extern ui_status __real_ui_run_browser(const char *start_url);

/** The one GUI run of the process: makecontext passes no pointers portably. */
static struct {
    const char *start_url;
    ui_status   status;
} gui_job;

/** Context entry: runs the browser to completion and records its status. */
static void gui_context_main(void) {
    gui_job.status = __real_ui_run_browser(gui_job.start_url);
}

/** Runs ui_run_browser on the large stack; falls back to the caller's own stack
 * when it cannot be mapped or entered, so a refusal degrades to small pages
 * instead of refusing to start. */
ui_status __wrap_ui_run_browser(const char *start_url) {
    ucontext_t back, gui;
    void *stack = mmap(NULL, FREEDOM_GUI_STACK_BYTES, PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (stack == MAP_FAILED) return __real_ui_run_browser(start_url);
    (void)mprotect(stack, FREEDOM_GUI_GUARD_BYTES, PROT_NONE);
    gui_job.start_url = start_url;
    gui_job.status = UI_ERR_INTERNAL;
    if (getcontext(&gui) != 0) {
        (void)munmap(stack, FREEDOM_GUI_STACK_BYTES);
        return __real_ui_run_browser(start_url);
    }
    gui.uc_stack.ss_sp = stack;
    gui.uc_stack.ss_size = FREEDOM_GUI_STACK_BYTES;
    gui.uc_link = &back;
    makecontext(&gui, gui_context_main, 0);
    if (swapcontext(&back, &gui) != 0) gui_job.status = UI_ERR_INTERNAL;
    (void)munmap(stack, FREEDOM_GUI_STACK_BYTES);
    return gui_job.status;
}
