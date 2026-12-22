/** gpu_unavailable.c - FreeDom GPU executor entry points for a build without
 * EGL and GLES (docs/spec/network.md, freedom-gui).
 *
 * FreeDom runs WebGL in a confined helper that links EGL and GLES only through
 * src/gpu_exec.c. MiniOS has no GPU stack, so the browser is built with
 * GPU_OBJ empty and this file instead: the executor never opens, and the
 * helper reports a failed GPU to the page, which is the fail-closed answer.
 */
#include <stddef.h>
#include <stdint.h>

#include "gpu_proc.h"

/** Refuses to open an executor: the caller serves no GPU. */
gpu_exec *gpu_exec_open(void) {
    return NULL;
}

/** Never reached, as gpu_exec_open never returns an executor; fails if it is. */
int gpu_exec_run(gpu_exec *x, const uint8_t *stream, size_t len,
                 uint8_t **reply, size_t *reply_len, size_t *reply_cap) {
    (void)x;
    (void)stream;
    (void)len;
    (void)reply;
    (void)reply_len;
    (void)reply_cap;
    return -1;
}

/** Nothing was opened, so there is nothing to close. */
void gpu_exec_close(gpu_exec *x) {
    (void)x;
}
