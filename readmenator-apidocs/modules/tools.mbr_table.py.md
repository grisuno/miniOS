# `tools.mbr_table`

> Source: [tools/mbr_table.py:1](../../tools/mbr_table.py#L1) | language `py` | coverage 100.0% | [API index](../index.md)

mbr_table.py - write the four primary entries of a disk image's MBR.

Purpose: os.img boots through its own boot code on a BIOS and through an EFI
system partition on UEFI; both the firmware and other systems need a
partition table to see what is where. The boot code in the same sector is
never touched, and an image whose boot code reaches the table is refused.

Usage: mbr_table.py IMAGE TYPE:START:SECTORS[:boot] ...
       TYPE is hexadecimal; START and SECTORS are decimal sector numbers.
Output: the image, edited in place, and one line per partition.
Failure modes: exit 2 and an untouched image when an entry is malformed,
overlaps another, leaves the disk, or the sector is not a boot sector.

## Contents

- **Classes:** [`Config`](#config)
- **Functions:** [`parse`](#parse), [`check_layout`](#check_layout), [`write_table`](#write_table), [`main`](#main)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_mbr_table_py__write_table(["write_table"])
    n_tools_mbr_table_py__check_layout(["check_layout"])
    n_tools_mbr_table_py__main(["main"])
    n_tools_mbr_table_py__parse(["parse"])
    n_headers_sched_h__bytes["sched.bytes"]
    n_tools_mbr_table_py__write_table --> n_tools_mbr_table_py__check_layout
    n_tools_mbr_table_py__main --> n_tools_mbr_table_py__parse
    n_tools_mbr_table_py__main --> n_tools_mbr_table_py__write_table
    n_tools_mbr_table_py__write_table -.-> n_headers_sched_h__bytes
```

## Classes

<a id="config"></a>

### `Config`

`class` | [tools/mbr_table.py:20](../../tools/mbr_table.py#L20)

```python
class Config
```

Layout of an MBR sector and the limits of one entry.

**Attributes**

| Name | Type | Default | Description |
|---|---|---|---|
| [`SECTOR`](#config-sector) |  | `512` |  |
| [`TABLE`](#config-table) |  | `446` |  |
| [`ENTRY`](#config-entry) |  | `struct.Struct('<B3sB3sII')` |  |
| [`COUNT`](#config-count) |  | `4` |  |
| [`SIGNATURE`](#config-signature) |  | `b'U\xaa'` |  |
| [`CHS_BEYOND`](#config-chs_beyond) |  | `b'\xfe\xff\xff'` |  |
| [`ACTIVE`](#config-active) |  | `128` |  |
| [`MAX_LBA`](#config-max_lba) |  | `4294967295` |  |

---

## Functions

<a id="parse"></a>

### `parse`

`function` | [tools/mbr_table.py:33](../../tools/mbr_table.py#L33)

```python
def parse(text)
```

Turn TYPE:START:SECTORS[:boot] into (type, start, sectors, active).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` |  |  |  |

**Raises**

- `ValueError`: (raised in the body, not documented)

*Called by:* [`main`](#main)

---

<a id="check_layout"></a>

### `check_layout`

`function` | [tools/mbr_table.py:44](../../tools/mbr_table.py#L44)

```python
def check_layout(entries, total)
```

Refuse overlapping entries and entries past the end of the disk.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `entries` |  |  |  |
| `total` |  |  |  |

**Raises**

- `ValueError`: (raised in the body, not documented)

*Called by:* [`write_table`](#write_table)

---

<a id="write_table"></a>

### `write_table`

`function` | [tools/mbr_table.py:55](../../tools/mbr_table.py#L55)

```python
def write_table(path, entries)
```

Rewrite the partition table of the image at path.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` |  |  |  |
| `entries` |  |  |  |

**Raises**

- `ValueError`: (raised in the body, not documented)

*Calls:* [`bytes`](headers.sched.h.md#bytes), [`check_layout`](#check_layout)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/mbr_table.py:74](../../tools/mbr_table.py#L74)

```python
def main(argv)
```

Entry point.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argv` |  |  |  |

*Calls:* [`parse`](#parse), [`write_table`](#write_table)

---
