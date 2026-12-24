# `tools.check_no_telemetry`

> Source: [tools/check_no_telemetry.py:1](../../tools/check_no_telemetry.py#L1) | language `py` | coverage 100.0% | [API index](../index.md)

No-telemetry gate for the first-party runtime sources.

MiniOS never reports to anyone: nothing the kernel or a shipped program does
by default may name a remote service. This gate scans the first-party runtime
sources and fails on any URL literal whose host is not on the placeholder
allowlist, and on any telemetry vocabulary. Build-time helpers (tools/*.sh
fetching a pinned upstream the user asked to build) and vendored third-party
trees are out of scope: they run on the developer host, never in the OS.

Usage: python3 tools/check_no_telemetry.py
Inputs: the glob list in Config.scan_globs, relative to the repository root.
Outputs: one FAIL line per finding, or a single ok line.
Failure modes: a URL literal with a host outside Config.allowed_hosts, or a
word from Config.forbidden_words, in a scanned file. Fix the source or, when
the host is a test placeholder, add it to Config.allowed_hosts with a reason.

## Contents

- **Classes:** [`Config`](#config)
- **Functions:** [`scan_files`](#scan_files), [`check_file`](#check_file), [`main`](#main)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_check_no_telemetry_py__main(["main"])
    n_tools_check_no_telemetry_py__Config(["Config"])
    n_tools_check_no_telemetry_py__check_file(["check_file"])
    n_tools_check_no_telemetry_py__scan_files(["scan_files"])
    n_tools_check_no_telemetry_py__main --> n_tools_check_no_telemetry_py__Config
    n_tools_check_no_telemetry_py__main --> n_tools_check_no_telemetry_py__check_file
    n_tools_check_no_telemetry_py__main --> n_tools_check_no_telemetry_py__scan_files
```

## Classes

<a id="config"></a>

### `Config`

`class` | [tools/check_no_telemetry.py:23](../../tools/check_no_telemetry.py#L23)

```python
class Config
```

Centralized tunables for the telemetry gate.

**Attributes**

| Name | Type | Default | Description |
|---|---|---|---|
| [`scan_globs`](#config-scan_globs) |  | `('*.c', '*.h', 'net/*.c', 'net/*.h', 'kernel/*.c', 'kernel/*.h', 'drivers/*.c', 'drivers/*.h', 'fs/*.c', 'fs/*.h', 'arch/*.c', 'arch/*.h', 'headers/*.h', 'progs/src/*.c', 'progs/src/*.h', 'progs/src/*.py', 'progs/src/*.lua', 'progs/*.c', 'progs/*.h', 'progs/freedomui/*.c', 'progs/freedomui/*.h')` |  |
| [`allowed_hosts`](#config-allowed_hosts) |  | `{'host': 'documentation placeholder in a URL parser test', 'example.com': 'RFC 2606 reserved name used by the python selftest', '10.0.2.2': 'QEMU user-network gateway, the host under test'}` |  |
| [`forbidden_words`](#config-forbidden_words) |  | `('telemetry', 'analytics', 'phone-home', 'phone_home', 'crash_report', 'usage_stats', 'beacon')` |  |
| [`url_pattern`](#config-url_pattern) |  | `re.compile('https?://([A-Za-z0-9._-]+)')` |  |
| [`encoding`](#config-encoding) |  | `'utf-8'` |  |
| [`ok_message`](#config-ok_message) |  | `'check_no_telemetry: ok'` |  |

---

## Functions

<a id="scan_files"></a>

### `scan_files`

`function` | [tools/check_no_telemetry.py:47](../../tools/check_no_telemetry.py#L47)

```python
def scan_files(cfg)
```

Return the sorted unique list of files matched by the scan globs.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cfg` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="check_file"></a>

### `check_file`

`function` | [tools/check_no_telemetry.py:55](../../tools/check_no_telemetry.py#L55)

```python
def check_file(path, cfg)
```

Return the list of FAIL messages for one file.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` |  |  |  |
| `cfg` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/check_no_telemetry.py:72](../../tools/check_no_telemetry.py#L72)

```python
def main()
```

Run the gate and return the process exit status.

*Calls:* [`Config`](#config), [`check_file`](#check_file), [`scan_files`](#scan_files)

---
