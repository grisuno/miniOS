# tools: profile_guest

*Community 12 | 4 files | cohesion 1.00*

## Definition

This community groups 4 file(s) rooted at `tools` with dominant language py (cohesion 1.00). Central symbols: `Config`, `Guest`, `Monitor`, `Symbols`, `__init__`, `_connect`, `_qmp`, `_reader`. Core file: `tools/test_gui_freedom.py` (32 symbols). Documented purpose: where the kernel spends its time, by sampling a guest.  Purpose: find what to make faster before changing anything. Boots os.img under QEMU, runs one desktop sc.

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tools/profile_guest.py` | py | utility | 14 | yes |
| `tools/test_gui_freedom.py` | py | testing | 32 | yes |
| `tools/test_gui_freedom_page.py` | py | testing | 9 | yes |
| `tools/test_idle.py` | py | testing | 7 | yes |

## Key Symbols

- `Config` (class, `tools/profile_guest.py:40`) `class Config` - Every tunable.
- `Symbols` (class, `tools/profile_guest.py:56`) `class Symbols` - Function names of kernel.elf by address.
- `__init__` (method, `tools/profile_guest.py:59`) `def __init__(self, path)`
- `name` (method, `tools/profile_guest.py:66`) `def name(self, address)`
- `Monitor` (class, `tools/profile_guest.py:71`) `class Monitor` - A second QMP connection, so that sampling never waits for input.
- `__init__` (method, `tools/profile_guest.py:74`) `def __init__(self, path)`
- `call` (method, `tools/profile_guest.py:81`) `def call(self, command)`
- `registers` (method, `tools/profile_guest.py:89`) `def registers(self)`
- `drag` (function, `tools/profile_guest.py:95`) `def drag(guest, stop)` - Hold the terminal's title bar and move in circles.
- `typing` (function, `tools/profile_guest.py:107`) `def typing(guest, stop)` - Keys into the focused address bar, erased again as they come.
- `scroll` (function, `tools/profile_guest.py:114`) `def scroll(guest, stop)` - The wheel, a stretch down and a stretch up.
- `browser` (function, `tools/profile_guest.py:122`) `def browser(guest)` - Open FreeDom and point at its page.
- `title_bar` (function, `tools/profile_guest.py:131`) `def title_bar(guest)` - Put the pointer, which starts at the centre, on the terminal's title.
- `main` (function, `tools/profile_guest.py:139`) `def main()`
- `Config` (class, `tools/test_gui_freedom.py:46`) `class Config` - Every tunable of the proof in one place.
- `note` (function, `tools/test_gui_freedom.py:96`) `def note(ok, msg)` - Print one PASS/FAIL line and remember failures.
- `Guest` (class, `tools/test_gui_freedom.py:103`) `class Guest` - QEMU guest with a unix-socket serial console and a QMP socket.
- `__init__` (method, `tools/test_gui_freedom.py:106`) `def __init__(self, work, extra)`
- `_connect` (method, `tools/test_gui_freedom.py:130`) `def _connect(self, path)`
- `_serial` (method, `tools/test_gui_freedom.py:139`) `def _serial(self)`
- `_reader` (method, `tools/test_gui_freedom.py:144`) `def _reader(self)`
- `snapshot` (method, `tools/test_gui_freedom.py:155`) `def snapshot(self)`
- `wait_for` (method, `tools/test_gui_freedom.py:159`) `def wait_for(self, text, timeout, since)` - Wait for text in the console output past offset `since`.
- `send` (method, `tools/test_gui_freedom.py:168`) `def send(self, line, settle)` - Pace bytes so the 16-byte UART FIFO never drops a line head.
- `qmp_cmd` (method, `tools/test_gui_freedom.py:179`) `def qmp_cmd(self, obj)`
- `_qmp` (method, `tools/test_gui_freedom.py:186`) `def _qmp(self, obj)`
- `keys` (method, `tools/test_gui_freedom.py:194`) `def keys(self, events)` - events: list of (qcode, down) pairs sent in one batch each.
- `tap` (method, `tools/test_gui_freedom.py:202`) `def tap(self, qcode)`
- `chord` (method, `tools/test_gui_freedom.py:205`) `def chord(self, mod, qcode)`
- `rel` (method, `tools/test_gui_freedom.py:208`) `def rel(self, dx, dy)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 3
- Cross-boundary resolved imports (EXTRACTED): 0

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- What would break if the most connected file in tools: profile_guest changed?
- Should tools: profile_guest be split, given cohesion 1.00?

## Sources

- `tools/profile_guest.py`
- `tools/test_gui_freedom.py`
- `tools/test_gui_freedom_page.py`
- `tools/test_idle.py`
