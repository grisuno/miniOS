# `tools.filter_menu`

> Source: [tools/filter_menu.py:1](../../tools/filter_menu.py#L1) | language `py` | coverage 100.0% | [API index](../index.md)

Keep only the dock and start-menu entries an image can run.

Purpose: progs/etc/shortcuts and progs/etc/startmenu list every program of the
x86-64 image. A port that ships fewer programs would offer icons that open
nothing.

Usage: filter_menu.py FILE... -- [PROGRAM | OLD=NEW]...
Input: menu files whose last |-separated field is a shell command, and the
names of the programs present. OLD=NEW runs NEW where the entry names OLD.
Output: the files are rewritten in place. Comments, builtin commands and the
order of the entries are kept.
Failure: exit status 2 and a message for wrong arguments or a missing file.

## Contents

- **Classes:** [`Config`](#config)
- **Functions:** [`rewrite_command`](#rewrite_command), [`filter_lines`](#filter_lines), [`main`](#main)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_filter_menu_py__filter_lines(["filter_lines"])
    n_tools_filter_menu_py__rewrite_command(["rewrite_command"])
    n_tools_filter_menu_py__main(["main"])
    n_tools_filter_menu_py__filter_lines --> n_tools_filter_menu_py__rewrite_command
    n_tools_filter_menu_py__main --> n_tools_filter_menu_py__filter_lines
```

## Classes

<a id="config"></a>

### `Config`

`class` | [tools/filter_menu.py:18](../../tools/filter_menu.py#L18)

```python
class Config
```

Tunable values.

**Attributes**

| Name | Type | Default | Description |
|---|---|---|---|
| [`builtins`](#config-builtins) |  | `('wm', 'mtop')` |  |
| [`launchers`](#config-launchers) |  | `('run',)` |  |
| [`separator`](#config-separator) |  | `'\|'` |  |
| [`comment`](#config-comment) |  | `'#'` |  |

---

## Functions

<a id="rewrite_command"></a>

### `rewrite_command`

`function` | [tools/filter_menu.py:27](../../tools/filter_menu.py#L27)

```python
def rewrite_command(command, present, alias)
```

Return the command to keep, or None when its program is absent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `command` |  |  |  |
| `present` |  |  |  |
| `alias` |  |  |  |

*Called by:* [`filter_lines`](#filter_lines)

---

<a id="filter_lines"></a>

### `filter_lines`

`function` | [tools/filter_menu.py:41](../../tools/filter_menu.py#L41)

```python
def filter_lines(lines, present, alias)
```

Return the lines whose program exists.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` |  |  |  |
| `present` |  |  |  |
| `alias` |  |  |  |

*Calls:* [`rewrite_command`](#rewrite_command)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/filter_menu.py:55](../../tools/filter_menu.py#L55)

```python
def main(argv)
```

Entry point; returns the exit status.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argv` |  |  |  |

*Calls:* [`filter_lines`](#filter_lines)

---
