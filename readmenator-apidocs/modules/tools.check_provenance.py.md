# `tools.check_provenance`

> Source: [tools/check_provenance.py:1](../../tools/check_provenance.py#L1) | language `py` | coverage 100.0% | [API index](../index.md)

Provenance gate for vendored dependencies.

Every dependency matched by the scan patterns in PROVENANCE.json must have
an entry recording its origin, license and upstream. An entry whose origin
is outside the allowed policy fails, as does a scan match without an entry
and an entry no scan pattern matches. The gate never guesses provenance: it
verifies that the recorded classification is complete and allowed, so a new
or updated dependency cannot enter the tree unclassified.

Usage: python3 tools/check_provenance.py
Inputs: PROVENANCE.json (schema, policy, scan patterns, entries).
Outputs: one FAIL line per problem, or a single ok line.
Failure modes: missing or unreadable manifest, wrong schema version, empty
required field, forbidden origin, stale entry.

## Contents

- **Classes:** [`Config`](#config)
- **Functions:** [`load_manifest`](#load_manifest), [`expand_scan`](#expand_scan), [`check_entry`](#check_entry), [`check_manifest`](#check_manifest), [`main`](#main)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_check_provenance_py__check_manifest(["check_manifest"])
    n_tools_check_provenance_py__check_entry(["check_entry"])
    n_tools_check_provenance_py__expand_scan(["expand_scan"])
    n_tools_check_provenance_py__main(["main"])
    n_tools_check_provenance_py__Config(["Config"])
    n_tools_check_provenance_py__load_manifest(["load_manifest"])
    n_tools_check_provenance_py__check_manifest --> n_tools_check_provenance_py__check_entry
    n_tools_check_provenance_py__check_manifest --> n_tools_check_provenance_py__expand_scan
    n_tools_check_provenance_py__main --> n_tools_check_provenance_py__Config
    n_tools_check_provenance_py__main --> n_tools_check_provenance_py__check_manifest
    n_tools_check_provenance_py__main --> n_tools_check_provenance_py__load_manifest
```

## Classes

<a id="config"></a>

### `Config`

`class` | [tools/check_provenance.py:22](../../tools/check_provenance.py#L22)

```python
class Config
```

Centralized tunables for the provenance gate.

**Attributes**

| Name | Type | Default | Description |
|---|---|---|---|
| [`manifest`](#config-manifest) |  | `'PROVENANCE.json'` |  |
| [`schema_version`](#config-schema_version) |  | `1` |  |
| [`schema_key`](#config-schema_key) |  | `'schema'` |  |
| [`policy_key`](#config-policy_key) |  | `'policy'` |  |
| [`scan_key`](#config-scan_key) |  | `'scan'` |  |
| [`entries_key`](#config-entries_key) |  | `'entries'` |  |
| [`allowed_key`](#config-allowed_key) |  | `'allowed_origins'` |  |
| [`required_fields`](#config-required_fields) |  | `('origin', 'license', 'upstream')` |  |

---

## Functions

<a id="load_manifest"></a>

### `load_manifest`

`function` | [tools/check_provenance.py:35](../../tools/check_provenance.py#L35)

```python
def load_manifest(cfg)
```

Read and return the manifest object, raising on unreadable JSON.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cfg` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="expand_scan"></a>

### `expand_scan`

`function` | [tools/check_provenance.py:41](../../tools/check_provenance.py#L41)

```python
def expand_scan(patterns)
```

Expand scan patterns to a sorted, deduplicated list of paths.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `patterns` |  |  |  |

*Called by:* [`check_manifest`](#check_manifest)

---

<a id="check_entry"></a>

### `check_entry`

`function` | [tools/check_provenance.py:49](../../tools/check_provenance.py#L49)

```python
def check_entry(path, entry, allowed, cfg)
```

Return failure strings for one manifest entry.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` |  |  |  |
| `entry` |  |  |  |
| `allowed` |  |  |  |
| `cfg` |  |  |  |

*Called by:* [`check_manifest`](#check_manifest)

---

<a id="check_manifest"></a>

### `check_manifest`

`function` | [tools/check_provenance.py:63](../../tools/check_provenance.py#L63)

```python
def check_manifest(manifest, cfg)
```

Return failure strings for the whole manifest.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `manifest` |  |  |  |
| `cfg` |  |  |  |

*Calls:* [`check_entry`](#check_entry), [`expand_scan`](#expand_scan)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/check_provenance.py:86](../../tools/check_provenance.py#L86)

```python
def main()
```

Entry point used by lint and CI.

*Calls:* [`Config`](#config), [`check_manifest`](#check_manifest), [`load_manifest`](#load_manifest)

---
