# `tools.profile_guest`

> Source: [tools/profile_guest.py:1](../../tools/profile_guest.py#L1) | language `py` | coverage 60.0% | [API index](../index.md)

profile_guest.py -- where the kernel spends its time, by sampling a guest.

Purpose: find what to make faster before changing anything. Boots os.img under
QEMU, runs one desktop scenario and, while it lasts, reads the instruction
pointer through the QEMU monitor. The kernel needs no support and is not
slowed: the samples are taken from outside.

Usage:   tools/profile_guest.py idle|drag|type|scroll [--top N] [--seconds S]
         TMPDIR must have room for the QEMU sockets.
Inputs:  os.img and kernel.elf of the same build.
Outputs: one line per place, busiest first: share of samples, then "halted",
         "program" (ring 3) or the kernel function; last, the busy share.
Failure: exit 1 when the image, the symbols or the desktop are missing.

Scenarios: idle, a still desktop; drag, the terminal window follows the
pointer in circles; type, keys go to FreeDom's address bar; scroll, FreeDom's
start page moves under the wheel.

## Contents

- **Classes:** [`Config`](#config), [`Symbols`](#symbols), [`Monitor`](#monitor)
- **Functions:** [`drag`](#drag), [`typing`](#typing), [`scroll`](#scroll), [`browser`](#browser), [`title_bar`](#title_bar), [`main`](#main)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class Config
    Config : ROOT
    Config : KERNEL
    Config : SECONDS
    Config : TOP
    Config : SAMPLE_GAP_S
    Config : BOOT_TIMEOUT_S
    Config : BROWSER_SETTLE_S
    Config : REGISTERS
    Config : DRAG_RADIUS
    Config : DRAG_STEPS
    Config : TITLE_POINT
    Config : INPUT_GAP_S
    class Symbols
    Symbols : __init__()
    Symbols : name()
    class Monitor
    Monitor : __init__()
    Monitor : call()
    Monitor : registers()
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_profile_guest_py__Monitor___init__(["Monitor.__init__"])
    n_tools_profile_guest_py__Monitor_call(["Monitor.call"])
    n_tools_profile_guest_py__Monitor_registers(["Monitor.registers"])
    n_tools_profile_guest_py__main(["main"])
    n_tools_profile_guest_py__Symbols___init__(["Symbols.__init__"])
    n_tools_profile_guest_py__Symbols_name(["Symbols.name"])
    n_tools_profile_guest_py__browser(["browser"])
    n_tools_profile_guest_py__title_bar(["title_bar"])
    n_tools_minios_hyper_py__Guest___init__["minios_hyper.Guest.__init__"]
    n_tools_minios_hyper_py__Guest_stop["minios_hyper.Guest.stop"]
    n_tools_minios_hyper_py__Guest_wait_for["minios_hyper.Guest.wait_for"]
    n_tools_profile_guest_py__Monitor___init__ --> n_tools_profile_guest_py__Monitor_call
    n_tools_profile_guest_py__Monitor_registers --> n_tools_profile_guest_py__Monitor_call
    n_tools_profile_guest_py__main --> n_tools_profile_guest_py__Monitor___init__
    n_tools_profile_guest_py__main --> n_tools_profile_guest_py__Monitor_registers
    n_tools_profile_guest_py__main --> n_tools_profile_guest_py__Symbols___init__
    n_tools_profile_guest_py__main --> n_tools_profile_guest_py__Symbols_name
    n_tools_profile_guest_py__main --> n_tools_profile_guest_py__browser
    n_tools_profile_guest_py__main --> n_tools_profile_guest_py__title_bar
    n_tools_profile_guest_py__main -.-> n_tools_minios_hyper_py__Guest___init__
    n_tools_profile_guest_py__main -.-> n_tools_minios_hyper_py__Guest_stop
    n_tools_profile_guest_py__main -.-> n_tools_minios_hyper_py__Guest_wait_for
```

## Classes

<a id="config"></a>

### `Config`

`class` | [tools/profile_guest.py:40](../../tools/profile_guest.py#L40)

```python
class Config
```

Every tunable.

**Attributes**

| Name | Type | Default | Description |
|---|---|---|---|
| [`ROOT`](#config-root) |  | `os.path.dirname(os.path.dirname(os.path.abspath(__file__)))` |  |
| [`KERNEL`](#config-kernel) |  | `os.path.join(ROOT, 'kernel.elf')` |  |
| [`SECONDS`](#config-seconds) |  | `12.0` |  |
| [`TOP`](#config-top) |  | `18` |  |
| [`SAMPLE_GAP_S`](#config-sample_gap_s) |  | `0.002` |  |
| [`BOOT_TIMEOUT_S`](#config-boot_timeout_s) |  | `90` |  |
| [`BROWSER_SETTLE_S`](#config-browser_settle_s) |  | `3` |  |
| [`REGISTERS`](#config-registers) |  | `re.compile('RIP=([0-9a-f]+).*?CPL=(\\d).*?HLT=(\\d)', re.S)` |  |
| [`DRAG_RADIUS`](#config-drag_radius) |  | `6` |  |
| [`DRAG_STEPS`](#config-drag_steps) |  | `40` |  |
| [`TITLE_POINT`](#config-title_point) |  | `(300, 24)` |  |
| [`INPUT_GAP_S`](#config-input_gap_s) |  | `0.012` |  |

---

<a id="symbols"></a>

### `Symbols`

`class` | [tools/profile_guest.py:56](../../tools/profile_guest.py#L56)

```python
class Symbols
```

Function names of kernel.elf by address.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`__init__`](#symbols-__init__) | constructor |  |
| [`name`](#symbols-name) | method |  |

<a id="symbols-__init__"></a>

#### `Symbols.__init__`

`constructor` | [tools/profile_guest.py:59](../../tools/profile_guest.py#L59)

```python
def __init__(self, path)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` |  |  |  |

*Called by:* [`main`](#main)

<a id="symbols-name"></a>

#### `Symbols.name`

`method` | [tools/profile_guest.py:66](../../tools/profile_guest.py#L66)

```python
def name(self, address)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `address` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="monitor"></a>

### `Monitor`

`class` | [tools/profile_guest.py:71](../../tools/profile_guest.py#L71)

```python
class Monitor
```

A second QMP connection, so that sampling never waits for input.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`__init__`](#monitor-__init__) | constructor |  |
| [`call`](#monitor-call) | method |  |
| [`registers`](#monitor-registers) | method |  |

<a id="monitor-__init__"></a>

#### `Monitor.__init__`

`constructor` | [tools/profile_guest.py:74](../../tools/profile_guest.py#L74)

```python
def __init__(self, path)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` |  |  |  |

*Calls:* [`Monitor.call`](#monitor-call)

*Called by:* [`main`](#main)

<a id="monitor-call"></a>

#### `Monitor.call`

`method` | [tools/profile_guest.py:81](../../tools/profile_guest.py#L81)

```python
def call(self, command)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `command` |  |  |  |

*Called by:* [`Monitor.__init__`](#monitor-__init__), [`Monitor.registers`](#monitor-registers)

<a id="monitor-registers"></a>

#### `Monitor.registers`

`method` | [tools/profile_guest.py:89](../../tools/profile_guest.py#L89)

```python
def registers(self)
```

*Calls:* [`Monitor.call`](#monitor-call)

*Called by:* [`main`](#main)

---

## Functions

<a id="drag"></a>

### `drag`

`function` | [tools/profile_guest.py:95](../../tools/profile_guest.py#L95)

```python
def drag(guest, stop)
```

Hold the terminal's title bar and move in circles.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `guest` |  |  |  |
| `stop` |  |  |  |

---

<a id="typing"></a>

### `typing`

`function` | [tools/profile_guest.py:107](../../tools/profile_guest.py#L107)

```python
def typing(guest, stop)
```

Keys into the focused address bar, erased again as they come.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `guest` |  |  |  |
| `stop` |  |  |  |

---

<a id="scroll"></a>

### `scroll`

`function` | [tools/profile_guest.py:114](../../tools/profile_guest.py#L114)

```python
def scroll(guest, stop)
```

The wheel, a stretch down and a stretch up.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `guest` |  |  |  |
| `stop` |  |  |  |

---

<a id="browser"></a>

### `browser`

`function` | [tools/profile_guest.py:122](../../tools/profile_guest.py#L122)

```python
def browser(guest)
```

Open FreeDom and point at its page.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `guest` |  |  |  |

**Raises**

- `SystemExit`: (raised in the body, not documented)

*Called by:* [`main`](progs.file.file.c.md#main), [`main`](#main)

---

<a id="title_bar"></a>

### `title_bar`

`function` | [tools/profile_guest.py:131](../../tools/profile_guest.py#L131)

```python
def title_bar(guest)
```

Put the pointer, which starts at the centre, on the terminal's title.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `guest` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/profile_guest.py:139](../../tools/profile_guest.py#L139)

```python
def main()
```

**Raises**

- `SystemExit`: (raised in the body, not documented)

*Calls:* [`Guest.__init__`](tools.minios_hyper.py.md#guest-__init__), [`Guest.stop`](tools.minios_hyper.py.md#guest-stop), [`Guest.wait_for`](tools.minios_hyper.py.md#guest-wait_for), [`Monitor.__init__`](#monitor-__init__), [`Monitor.registers`](#monitor-registers), [`Symbols.__init__`](#symbols-__init__), [`Symbols.name`](#symbols-name), [`browser`](#browser), [`title_bar`](#title_bar)

---
