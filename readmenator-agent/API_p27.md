# API (page 27 of 27)
Previous: [API_p26.md](API_p26.md)

## tools/wm_layout_sync.py
- `WmLayoutSyncConfig.__init__` (method) `tools/wm_layout_sync.py:20` `def __init__(self, root)` -- Docstring: Bind all paths to one repository root.
- `WmLayoutSyncResult.__init__` (method) `tools/wm_layout_sync.py:39` `def __init__(self, modes, symbols, checks)` -- Docstring: Store discovered modes, symbols and check count.
- `WmLayoutSync.__init__` (method) `tools/wm_layout_sync.py:49` `def __init__(self, config)` -- Docstring: Hold config as the sole tunable source.
- `WmLayoutSync.discover` (method) `tools/wm_layout_sync.py:53` `def discover(self)` -- Docstring: Extract modes, symbols and test checks from sources.
- `WmLayoutSync.render` (method) `tools/wm_layout_sync.py:66` `def render(self, result)` -- Docstring: Build manifest markdown from discovery result.
- `WmLayoutSync.synchronize` (method) `tools/wm_layout_sync.py:101` `def synchronize(self, write)` -- Docstring: Discover, render and optionally write the manifest.
- `parse_args` (function) `tools/wm_layout_sync.py:151` `def parse_args(argv)` -- Docstring: Parse CLI flags for check or write modes.
- `main` (function) `tools/wm_layout_sync.py:159` `def main(argv)` -- Docstring: Run discovery and write or verify the manifest.

## tools/wm_scoped.sh
- `say` (function) `tools/wm_scoped.sh:8`
- `die` (function) `tools/wm_scoped.sh:9`

## vma.c
Depends on: `headers/vma.h`
- `vma_ctx_init` (function) `vma.c:37` `void vma_ctx_init(vma_ctx_t *c, vma_node_t *pool)`
- `vma_ctx_bind` (function) `vma.c:52` `void vma_ctx_bind(vma_ctx_t *c)`
- `vma_ctx_save` (function) `vma.c:64` `void vma_ctx_save(vma_ctx_t *c)`
- `vma_view_save` (function) `vma.c:74` `void vma_view_save(vma_view_t *v)`
- `vma_view_load` (function) `vma.c:86` `void vma_view_load(const vma_view_t *v)`
- `vma_tree_init` (function) `vma.c:98` `void vma_tree_init(void)`
- `vma_alloc_node` (function) `vma.c:113` `static vma_node_t *vma_alloc_node(void)`
- `vma_rotate_left` (function) `vma.c:124` `static void vma_rotate_left(vma_node_t **root, vma_node_t *x)`
- `vma_rotate_right` (function) `vma.c:136` `static void vma_rotate_right(vma_node_t **root, vma_node_t *x)`
- `vma_insert_fixup` (function) `vma.c:148` `static void vma_insert_fixup(vma_node_t **root, vma_node_t *z)`
- `vma_tree_insert` (function) `vma.c:187` `vma_node_t *vma_tree_insert(vma_node_t **root, unsigned long base, unsigned long len)`
- `vma_node_in_tree` (function) `vma.c:215` `static int vma_node_in_tree(vma_node_t *root, vma_node_t *n)` -- 1 when node n hangs in the tree rooted at root (live and free trees * share one pool and one cache, so a cached node...
- `vma_tree_find` (function) `vma.c:220` `vma_node_t *vma_tree_find(vma_node_t *root, unsigned long base)`
- `vma_tree_find_containing` (function) `vma.c:238` `vma_node_t *vma_tree_find_containing(vma_node_t *root, unsigned long va)` -- Docstring: Find the live node containing va (base <= va < base+len), or VMA_NIL.
- `vma_transplant` (function) `vma.c:252` `static void vma_transplant(vma_node_t **root, vma_node_t *u, vma_node_t *v)`
- `vma_tree_minimum` (function) `vma.c:259` `static vma_node_t *vma_tree_minimum(vma_node_t *x)`
- `vma_delete_fixup` (function) `vma.c:264` `static void vma_delete_fixup(vma_node_t **root, vma_node_t *x)`
- `vma_tree_delete` (function) `vma.c:319` `int vma_tree_delete(vma_node_t **root, unsigned long base)`

