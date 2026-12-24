# `headers/drivers/nvme.h`

> Source: [headers/drivers/nvme.h:1](../../headers/drivers/nvme.h#L1) | language `h` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`nvme_init`](#nvme_init), [`nvme_present`](#nvme_present), [`nvme_version`](#nvme_version), [`nvme_note`](#nvme_note), [`nvme_sectors`](#nvme_sectors), [`nvme_read_sectors`](#nvme_read_sectors), [`nvme_write_sectors`](#nvme_write_sectors), [`nvme_register_device`](#nvme_register_device)

## Functions

<a id="nvme_init"></a>

### `nvme_init`

`function` | [headers/drivers/nvme.h:4](../../headers/drivers/nvme.h#L4)

```c
int nvme_init(void);
```

**Returns:** `int`

*Called by:* [`block_init`](drivers.block.c.md#block_init)

---

<a id="nvme_present"></a>

### `nvme_present`

`function` | [headers/drivers/nvme.h:5](../../headers/drivers/nvme.h#L5)

```c
int nvme_present(void);
```

**Returns:** `int`

---

<a id="nvme_version"></a>

### `nvme_version`

`function` | [headers/drivers/nvme.h:6](../../headers/drivers/nvme.h#L6)

```c
unsigned nvme_version(void);
```

**Returns:** `unsigned`

*Called by:* [`block_init`](drivers.block.c.md#block_init)

---

<a id="nvme_note"></a>

### `nvme_note`

`function` `const` | [headers/drivers/nvme.h:7](../../headers/drivers/nvme.h#L7)

```c
const char *nvme_note(void);
```

**Returns:** `char *`

*Called by:* [`block_init`](drivers.block.c.md#block_init)

---

<a id="nvme_sectors"></a>

### `nvme_sectors`

`function` | [headers/drivers/nvme.h:8](../../headers/drivers/nvme.h#L8)

```c
unsigned long nvme_sectors(void);
```

**Returns:** `unsigned long`

*Called by:* [`block_init`](drivers.block.c.md#block_init)

---

<a id="nvme_read_sectors"></a>

### `nvme_read_sectors`

`function` | [headers/drivers/nvme.h:11](../../headers/drivers/nvme.h#L11)

```c
int nvme_read_sectors(unsigned lba, unsigned count, void *buf);
```

Docstring: Any count is accepted and split into device commands.

0 on success, -1 on a bad range, a device error or a timeout.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lba` | `unsigned` |  |  |
| `count` | `unsigned` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

*Called by:* [`table`](drivers.block.c.md#table)

---

<a id="nvme_write_sectors"></a>

### `nvme_write_sectors`

`function` | [headers/drivers/nvme.h:14](../../headers/drivers/nvme.h#L14)

```c
int nvme_write_sectors(unsigned lba, unsigned count, const void *buf);
```

Docstring: Same contract; ends with FLUSH so the data survives a power cut.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lba` | `unsigned` |  |  |
| `count` | `unsigned` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

---

<a id="nvme_register_device"></a>

### `nvme_register_device`

`function` | [headers/drivers/nvme.h:16](../../headers/drivers/nvme.h#L16)

```c
void nvme_register_device(void);
```

Docstring: Publish namespace 1 as "nvme0" in the device registry.

*Called by:* [`block_init`](drivers.block.c.md#block_init)

---
