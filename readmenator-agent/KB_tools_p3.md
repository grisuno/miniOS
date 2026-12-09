# Subsystem: tools (page 3 of 3)
Previous: [KB_tools_p2.md](KB_tools_p2.md)

## tools/wm_layout_sync.py
- Doc: Docstring: Synchronize the WM layout manifest from source truth.
- Layer: presentation
- Language: py
- Symbols:
  - `WmLayoutSyncConfig` (class, line 17) `class WmLayoutSyncConfig`
  - `WmLayoutSyncResult` (class, line 36) `class WmLayoutSyncResult`
  - `WmLayoutSync` (class, line 46) `class WmLayoutSync`
  - `parse_args` (function, line 151) `def parse_args(argv)`
  - `main` (function, line 159) `def main(argv)`
  - `__init__` (method, line 20) `def __init__(self, root)`
  - `__init__` (method, line 39) `def __init__(self, modes, symbols, checks)`
  - `__init__` (method, line 49) `def __init__(self, config)`
  - `discover` (method, line 53) `def discover(self)`
  - `render` (method, line 66) `def render(self, result)`
  - `synchronize` (method, line 101) `def synchronize(self, write)`
  - `_read_text` (method, line 110) `def _read_text(self, path)`
  - `_extract_modes` (method, line 116) `def _extract_modes(self, header_text)`
  - `_extract_symbols` (method, line 125) `def _extract_symbols(self, header_text)`
  - `_count_layout_checks` (method, line 133) `def _count_layout_checks(self, tests_text)`
  - `_require_modes` (method, line 138) `def _require_modes(self, modes)`
  - `_require_symbols` (method, line 144) `def _require_symbols(self, symbols)`

## tools/wm_scoped.sh
- Doc: Docstring: Scoped WM validation for Alt-Tab and tile across all windows.
- Layer: utility
- Language: sh
- Symbols:
  - `say` (function, line 8)
  - `die` (function, line 9)

