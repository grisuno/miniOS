# Subsystem: tests (page 3 of 3)
Previous: [KB_tests_p2.md](KB_tests_p2.md)

## tests/test_vma_bench.c
- Doc: RB-tree vs sorted-list benchmark (boyscout gap #9).
- Layer: testing
- Language: c
- Symbols:
  - `now_us` (function, line 13) `static long now_us(void)`
  - `l_insert` (function, line 23) `static void l_insert(unsigned long b)`
  - `l_find` (function, line 28) `static int l_find(unsigned long b)`
  - `bench` (function, line 34) `static void bench(int n)`
  - `main` (function, line 54) `int main(void)`
  - `LIST_MAX` (macro, line 20) `#define LIST_MAX`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/time.h`, `headers/vma.h`

## tests/test_wl.c
- Doc: Host test for progs/wl/wl_mini.h (make test-wl).
- Layer: testing
- Language: c
- Symbols:
  - `main` (function, line 27) `int main(void)`
  - `CHECK` (macro, line 20) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`, `progs/minios_abi.h`, `progs/nk_palette.h`, `progs/wl/wl_mbox.h`, `progs/wl/wl_mini.h`, `progs/wl/wl_pixbuf.h`

## tests/test_wm.c
- Doc: Docstring: Host test for wm_geom.h and wm_events.h (make test-wm).
- Layer: testing
- Language: c
- Symbols:
  - `main` (function, line 29) `int main(void)`
  - `CHECK` (function, line 417) `CHECK(!wm_gfxview_covers(&(wm_gfxview_rect_t)`
  - `CHECK` (function, line 418) `CHECK(!wm_gfxview_covers(&(wm_gfxview_rect_t)`
  - `CHECK` (macro, line 22) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `headers/wm_events.h`, `headers/wm_focus.h`, `headers/wm_geom.h`, `headers/wm_gfxview.h`, `headers/wm_layout.h`, `headers/wm_render.h`, `headers/wm_tiling.h`, `headers/wm_window.h`

## tests/test_xhci.c
- Doc: Docstring: Host test for the xHCI controller driver (make test-xhci).
- Layer: testing
- Language: c
- Symbols:
  - `main` (function, line 30) `int main(void)`
  - `CHECK` (macro, line 23) `#define CHECK(cond, msg)`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `drivers/xhci.c`, `headers/drivers/xhci.h`

