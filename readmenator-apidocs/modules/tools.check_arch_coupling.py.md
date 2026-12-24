# `tools.check_arch_coupling`

> Source: [tools/check_arch_coupling.py:1](../../tools/check_arch_coupling.py#L1) | language `py` | coverage 100.0% | [API index](../index.md)

check_arch_coupling.py - gate on x86 coupling outside the architecture layer.

Purpose: MiniOS is x86-64 today; a RISC-V or other port needs the arch-specific
code to live behind arch/ and headers/arch/. This tool counts, per source file
outside those layers, the lines that reach straight into x86: inline assembly,
port I/O and x86 register or instruction names. The counts are compared with a
committed baseline, so coupling can fall but never grow unnoticed.

Usage:
    python3 tools/check_arch_coupling.py            gate: fail when a file grew
    python3 tools/check_arch_coupling.py --update   rewrite the baseline
    python3 tools/check_arch_coupling.py --report   print the per-file table

Inputs: the kernel sources under the repository root (progs/, third_party/,
tools/ and arch layers are out of scope), and tools/arch_coupling_baseline.json.
Outputs: exit 0 when no file exceeds its baseline, 1 otherwise, 2 on bad input.
Failure modes: a missing or malformed baseline is reported with exit 2; a new
file with any coupling counts against a baseline of zero.

## Contents

- **Classes:** [`Config`](#config)
- **Functions:** [`scan`](#scan), [`load_baseline`](#load_baseline), [`main`](#main)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_check_arch_coupling_py__main(["main"])
    n_tools_check_arch_coupling_py__load_baseline(["load_baseline"])
    n_tools_check_arch_coupling_py__scan(["scan"])
    n_tools_check_arch_coupling_py__main --> n_tools_check_arch_coupling_py__load_baseline
    n_tools_check_arch_coupling_py__main --> n_tools_check_arch_coupling_py__scan
```

## Classes

<a id="config"></a>

### `Config`

`class` | [tools/check_arch_coupling.py:29](../../tools/check_arch_coupling.py#L29)

```python
class Config
```

Every tunable of the gate in one place.

**Attributes**

| Name | Type | Default | Description |
|---|---|---|---|
| [`ROOT`](#config-root) |  | `Path(__file__).resolve().parent.parent` |  |
| [`BASELINE`](#config-baseline) |  | `Path(__file__).resolve().parent / 'arch_coupling_baseline.json'` |  |
| [`SUFFIXES`](#config-suffixes) |  | `('.c', '.h', '.S')` |  |
| [`EXCLUDED_PREFIXES`](#config-excluded_prefixes) |  | `('progs/', 'third_party/', 'tools/', 'arch/', 'headers/arch/', 'docs/', 'mcp/', 'build/')` |  |
| [`PATTERNS`](#config-patterns) |  | `(re.compile('__asm__\|asm\\s+volatile\|\\basm\\s*\\('), re.compile('\\b(?:hal_)?(?:inb\|outb\|inw\|outw\|inl\|outl)\\s*\\('), re.compile('\\b(?:rdmsr\|wrmsr\|cpuid\|rdtsc\|invlpg\|swapgs)\\b'), re.compile('\\b(?:cr0\|cr2\|cr3\|cr4)\\b'))` |  |
| [`EXIT_OK`](#config-exit_ok) |  | `0` |  |
| [`EXIT_GROWN`](#config-exit_grown) |  | `1` |  |
| [`EXIT_BAD_INPUT`](#config-exit_bad_input) |  | `2` |  |

---

## Functions

<a id="scan"></a>

### `scan`

`function` | [tools/check_arch_coupling.py:47](../../tools/check_arch_coupling.py#L47)

```python
def scan(root)
```

Return {relative path: coupled line count} for every in-scope file.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="load_baseline"></a>

### `load_baseline`

`function` | [tools/check_arch_coupling.py:65](../../tools/check_arch_coupling.py#L65)

```python
def load_baseline()
```

Read the committed baseline, or raise ValueError when unusable.

**Raises**

- `ValueError`: (raised in the body, not documented)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/check_arch_coupling.py:76](../../tools/check_arch_coupling.py#L76)

```python
def main(argv)
```

Entry point; returns the process exit status.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argv` |  |  |  |

*Calls:* [`load_baseline`](#load_baseline), [`scan`](#scan)

---
