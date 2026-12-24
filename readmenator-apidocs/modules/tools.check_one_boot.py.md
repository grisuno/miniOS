# `tools.check_one_boot`

> Source: [tools/check_one_boot.py:1](../../tools/check_one_boot.py#L1) | language `py` | coverage 100.0% | [API index](../index.md)

check_one_boot.py - judge a transcript of `sh src/test_all.sh`.

Purpose: the in-system suite prints a PASS marker after each command whether
or not the command worked, because the shell has no conditionals. This tool
reads the console transcript and checks the exit codes instead.

Usage: tools/boot_run.sh "sh src/test_all.sh" --timeout 200
       python3 tools/check_one_boot.py boot_run.log
       python3 tools/check_one_boot.py --selftest

Input:   the transcript of one run.
Output:  one line per problem, then a summary line.
Failure: exit 1 when the suite did not finish, a command returned an exit
         code other than the expected one, a program printed FAIL, or the
         shell did not find a command. Exit 2 when the file cannot be read.

## Contents

- **Classes:** [`Config`](#config)
- **Functions:** [`judge`](#judge), [`selftest`](#selftest), [`main`](#main)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_check_one_boot_py__selftest(["selftest"])
    n_tools_check_one_boot_py__judge(["judge"])
    n_tools_check_one_boot_py__main(["main"])
    n_tools_check_one_boot_py__selftest --> n_tools_check_one_boot_py__judge
    n_tools_check_one_boot_py__main --> n_tools_check_one_boot_py__judge
    n_tools_check_one_boot_py__main --> n_tools_check_one_boot_py__selftest
```

## Classes

<a id="config"></a>

### `Config`

`class` | [tools/check_one_boot.py:22](../../tools/check_one_boot.py#L22)

```python
class Config
```

Markers and the exit codes that are correct for them.

**Attributes**

| Name | Type | Default | Description |
|---|---|---|---|
| [`DONE`](#config-done) |  | `'PASS: ALL-TESTS-DONE'` |  |
| [`MARKER`](#config-marker) |  | `re.compile('^PASS: (\\S+)')` |  |
| [`EXIT`](#config-exit) |  | `re.compile('exit code: (-?\\d+)')` |  |
| [`TROUBLE`](#config-trouble) |  | `re.compile('\\bFAIL\\b\|command not found:\|run: not found:')` |  |
| [`FIB_RESULT`](#config-fib_result) |  | `55` |  |
| [`MEMORY_FAULT`](#config-memory_fault) |  | `139` |  |
| [`EXPECTED`](#config-expected) |  | `{'run-elf-ok': FIB_RESULT, 'bare-elf-ok': FIB_RESULT, 'heap-stability-ok': FIB_RESULT, 'nx-ok': MEMORY_FAULT, 'selfhost-run-ok': FIB_RESULT, 'lzss-error-ok': 1, 'lz4-error-ok': 1, 'lxhello-ok': 1, 'cpl-ok': 3, 'cvm-fib-ok': FIB_RESULT, 'strace-ok': 1, 'ltrace-ok': 1}` |  |

---

## Functions

<a id="judge"></a>

### `judge`

`function` | [tools/check_one_boot.py:47](../../tools/check_one_boot.py#L47)

```python
def judge(text)
```

Return (markers, problems) for one transcript.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` |  |  |  |

*Called by:* [`main`](#main), [`selftest`](#selftest)

---

<a id="selftest"></a>

### `selftest`

`function` | [tools/check_one_boot.py:73](../../tools/check_one_boot.py#L73)

```python
def selftest()
```

Check the judge against small transcripts.

*Calls:* [`judge`](#judge)

*Called by:* [`main`](progs.file.file.c.md#main), [`main`](progs.minicraft.minicraft.c.md#main), [`main`](progs.settings.settings.c.md#main), [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/check_one_boot.py:84](../../tools/check_one_boot.py#L84)

```python
def main(argv)
```

Entry point.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argv` |  |  |  |

*Calls:* [`judge`](#judge), [`selftest`](#selftest)

---
