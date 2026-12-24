# `headers/startmenu_model.h`

> Source: [headers/startmenu_model.h:1](../../headers/startmenu_model.h#L1) | language `h` | coverage 56.5% | [API index](../index.md)

Docstring: startmenu_model.h -- the start menu without pixels

## Contents

- **Structs:** [`sm_entry_t`](#sm_entry_t), [`sm_layout_t`](#sm_layout_t)
- **Functions:** [`sm_field`](#sm_field), [`sm_parse`](#sm_parse), [`sm_lower`](#sm_lower), [`sm_contains`](#sm_contains), [`sm_filter`](#sm_filter), [`sm_layout`](#sm_layout), [`sm_rows_y`](#sm_rows_y), [`sm_hit`](#sm_hit), [`sm_clamp`](#sm_clamp)
- **Macros:** [`SM_MAX_ENTRIES`](#sm_max_entries), [`SM_GROUP_LEN`](#sm_group_len), [`SM_NAME_LEN`](#sm_name_len), [`SM_ICON_LEN`](#sm_icon_len), [`SM_CMD_LEN`](#sm_cmd_len), [`SM_QUERY_LEN`](#sm_query_len), [`SM_W`](#sm_w), [`SM_PAD`](#sm_pad), [`SM_MARGIN`](#sm_margin), [`SM_MAX_ROWS`](#sm_max_rows), [`SM_FOOTER_BTNS`](#sm_footer_btns)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class sm_entry_t
    <<struct>> sm_entry_t
    class sm_layout_t
    <<struct>> sm_layout_t
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_startmenu_model_h__sm_parse(["sm_parse"])
    n_headers_startmenu_model_h__sm_field(["sm_field"])
    n_headers_startmenu_model_h__sm_contains(["sm_contains"])
    n_headers_startmenu_model_h__sm_lower(["sm_lower"])
    n_headers_startmenu_model_h__sm_filter(["sm_filter"])
    n_headers_startmenu_model_h__sm_hit(["sm_hit"])
    n_headers_startmenu_model_h__sm_rows_y(["sm_rows_y"])
    n_headers_startmenu_model_h__sm_parse --> n_headers_startmenu_model_h__sm_field
    n_headers_startmenu_model_h__sm_contains --> n_headers_startmenu_model_h__sm_lower
    n_headers_startmenu_model_h__sm_filter --> n_headers_startmenu_model_h__sm_contains
    n_headers_startmenu_model_h__sm_hit --> n_headers_startmenu_model_h__sm_rows_y
```

## Structs

<a id="sm_entry_t"></a>

### `sm_entry_t`

`struct` | [headers/startmenu_model.h:18](../../headers/startmenu_model.h#L18)

```c
typedef struct
```

Docstring: One launchable application: etc/startmenu, one per line.

---

<a id="sm_layout_t"></a>

### `sm_layout_t`

`struct` | [headers/startmenu_model.h:44](../../headers/startmenu_model.h#L44)

```c
typedef struct
```

Docstring: Placed menu: panel rect and visible row count.

---

## Functions

<a id="sm_field"></a>

### `sm_field`

`function` `const` `inline` `static` | [headers/startmenu_model.h:52](../../headers/startmenu_model.h#L52)

```c
static inline const char *sm_field(const char *s, char *dst, int cap, int last)
```

Docstring: Copy one |-separated field with surrounding blanks dropped.

Returns the next field's start, or 0 when the field is empty or does not fit: a truncated command must never be launched.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `dst` | `char *` |  |  |
| `cap` | `int` |  |  |
| `last` | `int` |  |  |

**Returns:** `char *`

*Called by:* [`sm_parse`](#sm_parse)

---

<a id="sm_parse"></a>

### `sm_parse`

`function` `inline` `static` | [headers/startmenu_model.h:69](../../headers/startmenu_model.h#L69)

```c
static inline int sm_parse(const char *line, sm_entry_t *e)
```

Docstring: Parse "group|name|icon|command".

Comments, blank lines and malformed ones answer 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` | `char *` |  |  |
| `e` | `sm_entry_t *` |  |  |

**Returns:** `int`

*Calls:* [`sm_field`](#sm_field)

*Called by:* [`startmenu_init`](kernel.startmenu.c.md#startmenu_init)

---

<a id="sm_lower"></a>

### `sm_lower`

`function` `inline` `static` | [headers/startmenu_model.h:79](../../headers/startmenu_model.h#L79)

```c
static inline char sm_lower(char c)
```

Docstring: ASCII lower case.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `char` |  |  |

**Returns:** `char`

*Called by:* [`sm_contains`](#sm_contains)

---

<a id="sm_contains"></a>

### `sm_contains`

`function` `inline` `static` | [headers/startmenu_model.h:84](../../headers/startmenu_model.h#L84)

```c
static inline int sm_contains(const char *hay, const char *needle)
```

Docstring: Case-insensitive substring test.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `hay` | `char *` |  |  |
| `needle` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`sm_lower`](#sm_lower)

*Called by:* [`sm_filter`](#sm_filter)

---

<a id="sm_filter"></a>

### `sm_filter`

`function` `inline` `static` | [headers/startmenu_model.h:96](../../headers/startmenu_model.h#L96)

```c
static inline int sm_filter(const sm_entry_t *all, int n, const char *query, unsigned char *out)
```

Docstring: Entries matching a query by name, group or command, in catalogue order.

Returns how many indices were written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `all` | `sm_entry_t *` |  |  |
| `n` | `int` |  |  |
| `query` | `char *` |  |  |
| `out` | `unsigned char *` |  |  |

**Returns:** `int`

*Calls:* [`sm_contains`](#sm_contains)

---

<a id="sm_layout"></a>

### `sm_layout`

`function` `inline` `static` | [headers/startmenu_model.h:107](../../headers/startmenu_model.h#L107)

```c
static inline int sm_layout(int w, int h, int bar, sm_layout_t *l)
```

Docstring: Place the menu above a taskbar of height bar on a w x h display, with as many rows as fit.

Returns 0 when nothing usable fits.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `int` |  |  |
| `h` | `int` |  |  |
| `bar` | `int` |  |  |
| `l` | `sm_layout_t *` |  |  |

**Returns:** `int`

---

<a id="sm_rows_y"></a>

### `sm_rows_y`

`function` `inline` `static` | [headers/startmenu_model.h:121](../../headers/startmenu_model.h#L121)

```c
static inline int sm_rows_y(const sm_layout_t *l)
```

Docstring: Top edge of the row list.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `sm_layout_t *` |  |  |

**Returns:** `int`

*Called by:* [`sm_hit`](#sm_hit)

---

<a id="sm_hit"></a>

### `sm_hit`

`function` `inline` `static` | [headers/startmenu_model.h:127](../../headers/startmenu_model.h#L127)

```c
static inline int sm_hit(const sm_layout_t *l, int px, int py, int *idx)
```

Docstring: Classify a point; idx receives the visible row or the footer button.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `sm_layout_t *` |  |  |
| `px` | `int` |  |  |
| `py` | `int` |  |  |
| `idx` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`sm_rows_y`](#sm_rows_y)

*Called by:* [`startmenu_pointer`](kernel.startmenu.c.md#startmenu_pointer)

---

<a id="sm_clamp"></a>

### `sm_clamp`

`function` `inline` `static` | [headers/startmenu_model.h:143](../../headers/startmenu_model.h#L143)

```c
static inline void sm_clamp(int count, int rows, int *sel, int *top)
```

Docstring: Keep a selection inside [0, count) and scrolled into view.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `count` | `int` |  |  |
| `rows` | `int` |  |  |
| `sel` | `int *` |  |  |
| `top` | `int *` |  |  |

---

## Macros

<a id="sm_max_entries"></a>

### `SM_MAX_ENTRIES`

`macro` | [headers/startmenu_model.h:10](../../headers/startmenu_model.h#L10)

```c
#define SM_MAX_ENTRIES
```

---

<a id="sm_group_len"></a>

### `SM_GROUP_LEN`

`macro` | [headers/startmenu_model.h:11](../../headers/startmenu_model.h#L11)

```c
#define SM_GROUP_LEN
```

---

<a id="sm_name_len"></a>

### `SM_NAME_LEN`

`macro` | [headers/startmenu_model.h:12](../../headers/startmenu_model.h#L12)

```c
#define SM_NAME_LEN
```

---

<a id="sm_icon_len"></a>

### `SM_ICON_LEN`

`macro` | [headers/startmenu_model.h:13](../../headers/startmenu_model.h#L13)

```c
#define SM_ICON_LEN
```

---

<a id="sm_cmd_len"></a>

### `SM_CMD_LEN`

`macro` | [headers/startmenu_model.h:14](../../headers/startmenu_model.h#L14)

```c
#define SM_CMD_LEN
```

---

<a id="sm_query_len"></a>

### `SM_QUERY_LEN`

`macro` | [headers/startmenu_model.h:15](../../headers/startmenu_model.h#L15)

```c
#define SM_QUERY_LEN
```

---

<a id="sm_w"></a>

### `SM_W`

`macro` | [headers/startmenu_model.h:26](../../headers/startmenu_model.h#L26)

```c
#define SM_W
```

Docstring: Fixed metrics in pixels.

---

<a id="sm_pad"></a>

### `SM_PAD`

`macro` | [headers/startmenu_model.h:27](../../headers/startmenu_model.h#L27)

```c
#define SM_PAD
```

---

<a id="sm_margin"></a>

### `SM_MARGIN`

`macro` | [headers/startmenu_model.h:31](../../headers/startmenu_model.h#L31)

```c
#define SM_MARGIN
```

---

<a id="sm_max_rows"></a>

### `SM_MAX_ROWS`

`macro` | [headers/startmenu_model.h:32](../../headers/startmenu_model.h#L32)

```c
#define SM_MAX_ROWS
```

---

<a id="sm_footer_btns"></a>

### `SM_FOOTER_BTNS`

`macro` | [headers/startmenu_model.h:33](../../headers/startmenu_model.h#L33)

```c
#define SM_FOOTER_BTNS
```

---
