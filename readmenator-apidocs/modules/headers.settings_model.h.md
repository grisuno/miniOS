# `headers/settings_model.h`

> Source: [headers/settings_model.h:1](../../headers/settings_model.h#L1) | language `h` | coverage 59.1% | [API index](../index.md)

Docstring: settings_model.h - pure rules of the system settings.

## Contents

- **Structs:** [`set_def_t`](#set_def_t)
- **Functions:** [`set_streq`](#set_streq), [`set_find`](#set_find), [`set_parse_int`](#set_parse_int), [`set_enum_word`](#set_enum_word), [`set_parse_size`](#set_parse_size), [`set_name_ok`](#set_name_ok), [`set_parse_value`](#set_parse_value), [`set_format_value`](#set_format_value), [`set_split_line`](#set_split_line), [`set_shift_clock`](#set_shift_clock), [`set_month_days`](#set_month_days), [`set_shift_date`](#set_shift_date), [`set_parse_address`](#set_parse_address)
- **Macros:** [`SET_KEY_MAX`](#set_key_max), [`SET_VALUE_MAX`](#set_value_max), [`SET_LINE_MAX`](#set_line_max), [`SET_BOOL`](#set_bool), [`SET_ENUM`](#set_enum), [`SET_INT`](#set_int), [`SET_NAME`](#set_name)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_settings_model_h__set_find(["set_find"])
    n_headers_settings_model_h__set_streq(["set_streq"])
    n_headers_settings_model_h__set_parse_value(["set_parse_value"])
    n_headers_settings_model_h__set_enum_word(["set_enum_word"])
    n_headers_settings_model_h__set_parse_int(["set_parse_int"])
    n_headers_settings_model_h__set_format_value(["set_format_value"])
    n_headers_settings_model_h__set_shift_date(["set_shift_date"])
    n_headers_settings_model_h__set_month_days(["set_month_days"])
    n_headers_settings_model_h__set_find --> n_headers_settings_model_h__set_streq
    n_headers_settings_model_h__set_parse_value --> n_headers_settings_model_h__set_enum_word
    n_headers_settings_model_h__set_parse_value --> n_headers_settings_model_h__set_parse_int
    n_headers_settings_model_h__set_parse_value --> n_headers_settings_model_h__set_streq
    n_headers_settings_model_h__set_format_value --> n_headers_settings_model_h__set_enum_word
    n_headers_settings_model_h__set_shift_date --> n_headers_settings_model_h__set_month_days
```

## Structs

<a id="set_def_t"></a>

### `set_def_t`

`struct` | [headers/settings_model.h:23](../../headers/settings_model.h#L23)

```c
typedef struct
```

---

## Functions

<a id="set_streq"></a>

### `set_streq`

`function` `inline` `static` | [headers/settings_model.h:66](../../headers/settings_model.h#L66)

```c
static inline int set_streq(const char *a, const char *b)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `char *` |  |  |
| `b` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`set_find`](#set_find), [`set_parse_value`](#set_parse_value)

---

<a id="set_find"></a>

### `set_find`

`function` `inline` `static` | [headers/settings_model.h:72](../../headers/settings_model.h#L72)

```c
static inline int set_find(const char *key)
```

Docstring: Row of a key, -1 when unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `key` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`set_streq`](#set_streq)

*Called by:* [`settings_set`](kernel.settings.c.md#settings_set)

---

<a id="set_parse_int"></a>

### `set_parse_int`

`function` `inline` `static` | [headers/settings_model.h:81](../../headers/settings_model.h#L81)

```c
static inline int set_parse_int(const char *s, int *out)
```

Docstring: Decimal with an optional sign, whole string, bounded so it cannot overflow.

Returns 0 on anything else.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `out` | `int *` |  |  |

**Returns:** `int`

*Called by:* [`set_parse_value`](#set_parse_value)

---

<a id="set_enum_word"></a>

### `set_enum_word`

`function` `inline` `static` | [headers/settings_model.h:95](../../headers/settings_model.h#L95)

```c
static inline int set_enum_word(const char *spec, int idx, char *out, int cap)
```

Docstring: Copy word idx of an "a|b|c" spec.

Returns its length, 0 past the last one or when it does not fit.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `spec` | `char *` |  |  |
| `idx` | `int` |  |  |
| `out` | `char *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Called by:* [`set_format_value`](#set_format_value), [`set_parse_value`](#set_parse_value)

---

<a id="set_parse_size"></a>

### `set_parse_size`

`function` `inline` `static` | [headers/settings_model.h:108](../../headers/settings_model.h#L108)

```c
static inline int set_parse_size(const char *s, int *w, int *h)
```

Docstring: Split a "WxH" word.

Returns 0 for anything else ("auto").

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `w` | `int *` |  |  |
| `h` | `int *` |  |  |

**Returns:** `int`

*Called by:* [`settings_init`](kernel.settings.c.md#settings_init)

---

<a id="set_name_ok"></a>

### `set_name_ok`

`function` `inline` `static` | [headers/settings_model.h:125](../../headers/settings_model.h#L125)

```c
static inline int set_name_ok(const char *s)
```

Docstring: A name setting never carries a path: letters, digits, dot, dash and underscore, not starting with a dot.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`settings_set`](kernel.settings.c.md#settings_set)

---

<a id="set_parse_value"></a>

### `set_parse_value`

`function` `inline` `static` | [headers/settings_model.h:139](../../headers/settings_model.h#L139)

```c
static inline int set_parse_value(int id, const char *text, int *out)
```

Docstring: Validate text for a numeric kind and produce its value.

Returns 0 when it is out of range, unknown or the setting is a name.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `id` | `int` |  |  |
| `text` | `char *` |  |  |
| `out` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`set_enum_word`](#set_enum_word), [`set_parse_int`](#set_parse_int), [`set_streq`](#set_streq)

*Called by:* [`settings_set`](kernel.settings.c.md#settings_set)

---

<a id="set_format_value"></a>

### `set_format_value`

`function` `inline` `static` | [headers/settings_model.h:165](../../headers/settings_model.h#L165)

```c
static inline void set_format_value(int id, int v, char *out)
```

Docstring: Text of a numeric kind's value, the inverse of set_parse_value. out holds SET_VALUE_MAX bytes.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `id` | `int` |  |  |
| `v` | `int` |  |  |
| `out` | `char *` |  |  |

*Calls:* [`set_enum_word`](#set_enum_word)

*Called by:* [`settings_get`](kernel.settings.c.md#settings_get), [`settings_init`](kernel.settings.c.md#settings_init)

---

<a id="set_split_line"></a>

### `set_split_line`

`function` `inline` `static` | [headers/settings_model.h:189](../../headers/settings_model.h#L189)

```c
static inline int set_split_line(char *line, char **key, char **value)
```

Docstring: Split a "key=value" configuration line in place.

Blank lines, comments and lines without a key or a value return 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` | `char *` |  |  |
| `key` | `char **` |  |  |
| `value` | `char **` |  |  |

**Returns:** `int`

*Called by:* [`settings_init`](kernel.settings.c.md#settings_init)

---

<a id="set_shift_clock"></a>

### `set_shift_clock`

`function` `inline` `static` | [headers/settings_model.h:206](../../headers/settings_model.h#L206)

```c
static inline int set_shift_clock(int *h, int *m, int offset)
```

Docstring: Move a wall-clock hour and minute by a signed number of minutes, wrapping around midnight.

Returns the days crossed: -1, 0 or 1 for offsets of up to a day.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `int *` |  |  |
| `m` | `int *` |  |  |
| `offset` | `int` |  |  |

**Returns:** `int`

*Called by:* [`settings_clock_text`](kernel.settings.c.md#settings_clock_text)

---

<a id="set_month_days"></a>

### `set_month_days`

`function` `inline` `static` | [headers/settings_model.h:215](../../headers/settings_model.h#L215)

```c
static inline int set_month_days(int year, int month)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `year` | `int` |  |  |
| `month` | `int` |  |  |

**Returns:** `int`

*Called by:* [`set_shift_date`](#set_shift_date)

---

<a id="set_shift_date"></a>

### `set_shift_date`

`function` `inline` `static` | [headers/settings_model.h:222](../../headers/settings_model.h#L222)

```c
static inline void set_shift_date(int *year, int *month, int *day, int days)
```

Docstring: Move a date to the day before, itself or the day after.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `year` | `int *` |  |  |
| `month` | `int *` |  |  |
| `day` | `int *` |  |  |
| `days` | `int` |  |  |

*Calls:* [`set_month_days`](#set_month_days)

*Called by:* [`settings_clock_text`](kernel.settings.c.md#settings_clock_text)

---

<a id="set_parse_address"></a>

### `set_parse_address`

`function` `inline` `static` | [headers/settings_model.h:234](../../headers/settings_model.h#L234)

```c
static inline int set_parse_address(const char *s, unsigned char out[4])
```

Docstring: The four numbers of a dotted address.

Returns 0 for other text.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `out` | `unsigned char [4]` |  |  |

**Returns:** `int`

---

## Macros

<a id="set_key_max"></a>

### `SET_KEY_MAX`

`macro` | [headers/settings_model.h:11](../../headers/settings_model.h#L11)

```c
#define SET_KEY_MAX
```

---

<a id="set_value_max"></a>

### `SET_VALUE_MAX`

`macro` | [headers/settings_model.h:12](../../headers/settings_model.h#L12)

```c
#define SET_VALUE_MAX
```

---

<a id="set_line_max"></a>

### `SET_LINE_MAX`

`macro` | [headers/settings_model.h:13](../../headers/settings_model.h#L13)

```c
#define SET_LINE_MAX
```

---

<a id="set_bool"></a>

### `SET_BOOL`

`macro` | [headers/settings_model.h:18](../../headers/settings_model.h#L18)

```c
#define SET_BOOL
```

Docstring: Kinds.

BOOL is on/off; ENUM picks one word of spec ("a|b|c"); INT is min..max in steps; NAME is the bare name of a file in directory spec.

---

<a id="set_enum"></a>

### `SET_ENUM`

`macro` | [headers/settings_model.h:19](../../headers/settings_model.h#L19)

```c
#define SET_ENUM
```

---

<a id="set_int"></a>

### `SET_INT`

`macro` | [headers/settings_model.h:20](../../headers/settings_model.h#L20)

```c
#define SET_INT
```

---

<a id="set_name"></a>

### `SET_NAME`

`macro` | [headers/settings_model.h:21](../../headers/settings_model.h#L21)

```c
#define SET_NAME
```

---
