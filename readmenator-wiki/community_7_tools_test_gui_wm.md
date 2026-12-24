# tools: test_gui_wm

*Community 7 | 7 files | cohesion 1.00*

## Definition

This community groups 7 file(s) rooted at `tools` with dominant language py (cohesion 1.00). Central symbols: `Config`, `Guest`, `Pointer`, `__init__`, `_qmp`, `_reader`, `_ser`, `btn`. Core file: `tools/test_gui_wm.py` (17 symbols). Documented purpose: pixel + serial proof of the graphics view contract.  Purpose Proves that the tiling WM governs graphics apps (headers/wm_gfxview.h, kernel/vga_fb.c): DOOM start.

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tools/test_gui_gfxview.py` | py | testing | 7 | yes |
| `tools/test_gui_menu.py` | py | testing | 1 | yes |
| `tools/test_gui_pointer.py` | py | testing | 9 | yes |
| `tools/test_gui_term.py` | py | testing | 3 | yes |
| `tools/test_gui_wm.py` | py | testing | 17 | yes |
| `tools/test_gui_zoom.py` | py | testing | 1 | yes |
| `tools/test_readme_shot.py` | py | testing | 8 | yes |

## Key Symbols

- `Config` (class, `tools/test_gui_gfxview.py:39`) `class Config` - Every tunable of the run in one place.
- `note` (function, `tools/test_gui_gfxview.py:56`) `def note(ok, msg)` - Record one assertion.
- `last_line` (function, `tools/test_gui_gfxview.py:63`) `def last_line(g, prefix)` - Last serial line starting with prefix, or an empty string.
- `gfx_row` (function, `tools/test_gui_gfxview.py:73`) `def gfx_row(g)` - Fresh `win gfx` line from `wm list` as a dict of key=value fields.
- `dark_share` (function, `tools/test_gui_gfxview.py:85`) `def dark_share(img, box)` - Fraction of near-black pixels inside box (x0, y0, x1, y1).
- `wait_frames` (function, `tools/test_gui_gfxview.py:95`) `def wait_frames(g, want)` - Poll `gfx frames` until the counter reaches want.
- `main` (function, `tools/test_gui_gfxview.py:110`) `def main()`
- `main` (function, `tools/test_gui_menu.py:20`) `def main()`
- `Config` (class, `tools/test_gui_pointer.py:22`) `class Config` - Every tunable of the test in one place.
- `Pointer` (class, `tools/test_gui_pointer.py:38`) `class Pointer` - Button and wheel events for one guest, and what they changed.
- `__init__` (method, `tools/test_gui_pointer.py:41`) `def __init__(self, guest)`
- `button` (method, `tools/test_gui_pointer.py:44`) `def button(self, name, down)` - Press or release one button; the wheel is two of them.
- `click` (method, `tools/test_gui_pointer.py:49`) `def click(self, name)` - Press, hold for a desktop tick, release.
- `turn` (method, `tools/test_gui_pointer.py:56`) `def turn(self, name, notches)` - Turn the wheel one notch at a time.
- `changes` (method, `tools/test_gui_pointer.py:64`) `def changes(self, area, action)` - Whether an action changes an area of the screen.
- `check` (function, `tools/test_gui_pointer.py:74`) `def check(pointer)` - Yield (what, passed) for every rule.
- `main` (function, `tools/test_gui_pointer.py:98`) `def main()` - Boot, run every check, return the exit status.
- `Config` (class, `tools/test_gui_term.py:24`) `class Config` - Every tunable of the test in one place.
- `full_lines` (function, `tools/test_gui_term.py:40`) `def full_lines(frame)` - Terminal lines full of "@", each one unbroken band of bright pixel rows.
- `main` (function, `tools/test_gui_term.py:54`) `def main()` - Run the program, look at two frames, return the exit status.
- `note` (function, `tools/test_gui_wm.py:40`) `def note(ok, msg)`
- `Guest` (class, `tools/test_gui_wm.py:46`) `class Guest`
- `__init__` (method, `tools/test_gui_wm.py:47`) `def __init__(self)`
- `_ser` (method, `tools/test_gui_wm.py:75`) `def _ser(self)`
- `_reader` (method, `tools/test_gui_wm.py:87`) `def _reader(self)`
- `snapshot` (method, `tools/test_gui_wm.py:103`) `def snapshot(self)`
- `wait_prompt` (method, `tools/test_gui_wm.py:107`) `def wait_prompt(self, timeout)`
- `send` (method, `tools/test_gui_wm.py:115`) `def send(self, line, settle)`
- `qmp_cmd` (method, `tools/test_gui_wm.py:130`) `def qmp_cmd(self, obj)`
- `_qmp` (method, `tools/test_gui_wm.py:143`) `def _qmp(self, obj)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 6
- Cross-boundary resolved imports (EXTRACTED): 0

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- What would break if the most connected file in tools: test_gui_wm changed?
- Should tools: test_gui_wm be split, given cohesion 1.00?

## Sources

- `tools/test_gui_gfxview.py`
- `tools/test_gui_menu.py`
- `tools/test_gui_pointer.py`
- `tools/test_gui_term.py`
- `tools/test_gui_wm.py`
- `tools/test_gui_zoom.py`
- `tools/test_readme_shot.py`
