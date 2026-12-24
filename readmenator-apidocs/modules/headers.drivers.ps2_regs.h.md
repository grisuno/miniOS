# `headers/drivers/ps2_regs.h`

> Source: [headers/drivers/ps2_regs.h:1](../../headers/drivers/ps2_regs.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

Docstring: Register, command and packet constants of the PS/2 controller

## Contents

- **Macros:** [`HAL_PS2_STATUS`](#hal_ps2_status), [`HAL_PS2_DATA`](#hal_ps2_data), [`HAL_PS2_MOUSE_OBF`](#hal_ps2_mouse_obf), [`HAL_PS2_IBF_EMPTY`](#hal_ps2_ibf_empty), [`HAL_PS2_OBF_FULL`](#hal_ps2_obf_full), [`HAL_PS2_CMD_WRITE_MOUSE`](#hal_ps2_cmd_write_mouse), [`HAL_PS2_CMD_ENABLE_AUX`](#hal_ps2_cmd_enable_aux), [`HAL_PS2_CMD_DISABLE_AUX`](#hal_ps2_cmd_disable_aux), [`HAL_PS2_CMD_ENABLE_KBD`](#hal_ps2_cmd_enable_kbd), [`HAL_PS2_CMD_DISABLE_KBD`](#hal_ps2_cmd_disable_kbd), [`HAL_PS2_CMD_READ_CONFIG`](#hal_ps2_cmd_read_config), [`HAL_PS2_CMD_WRITE_CONFIG`](#hal_ps2_cmd_write_config), [`HAL_PS2_CONFIG_IRQ1`](#hal_ps2_config_irq1), [`HAL_PS2_CONFIG_IRQ12`](#hal_ps2_config_irq12), [`HAL_PS2_CONFIG_DISABLE_KBD`](#hal_ps2_config_disable_kbd), [`HAL_PS2_CONFIG_DISABLE_AUX`](#hal_ps2_config_disable_aux), [`HAL_PS2_CONFIG_TRANSLATE`](#hal_ps2_config_translate), [`HAL_MOUSE_CMD_RESET`](#hal_mouse_cmd_reset), [`HAL_MOUSE_CMD_SET_RATE`](#hal_mouse_cmd_set_rate), [`HAL_MOUSE_CMD_GET_ID`](#hal_mouse_cmd_get_id), [`HAL_MOUSE_CMD_DEFAULTS`](#hal_mouse_cmd_defaults), [`HAL_MOUSE_CMD_ENABLE`](#hal_mouse_cmd_enable), [`HAL_MOUSE_CMD_DISABLE`](#hal_mouse_cmd_disable), [`HAL_MOUSE_RATE_KNOCK_200`](#hal_mouse_rate_knock_200), [`HAL_MOUSE_RATE_KNOCK_100`](#hal_mouse_rate_knock_100), [`HAL_MOUSE_RATE_KNOCK_80`](#hal_mouse_rate_knock_80), [`HAL_MOUSE_ID_INTELLI`](#hal_mouse_id_intelli), [`HAL_MOUSE_HW_TIMEOUT`](#hal_mouse_hw_timeout), [`HAL_MOUSE_SYNC_BIT`](#hal_mouse_sync_bit), [`HAL_MOUSE_OVF_BITS`](#hal_mouse_ovf_bits), [`HAL_MOUSE_BUTTON_MASK`](#hal_mouse_button_mask), [`HAL_MOUSE_PACKET_LEN`](#hal_mouse_packet_len), [`HAL_MOUSE_SCALE`](#hal_mouse_scale)

## Macros

<a id="hal_ps2_status"></a>

### `HAL_PS2_STATUS`

`macro` | [headers/drivers/ps2_regs.h:9](../../headers/drivers/ps2_regs.h#L9)

```c
#define HAL_PS2_STATUS
```

Docstring: PS/2 controller status port.

---

<a id="hal_ps2_data"></a>

### `HAL_PS2_DATA`

`macro` | [headers/drivers/ps2_regs.h:11](../../headers/drivers/ps2_regs.h#L11)

```c
#define HAL_PS2_DATA
```

Docstring: PS/2 controller data port.

---

<a id="hal_ps2_mouse_obf"></a>

### `HAL_PS2_MOUSE_OBF`

`macro` | [headers/drivers/ps2_regs.h:13](../../headers/drivers/ps2_regs.h#L13)

```c
#define HAL_PS2_MOUSE_OBF
```

Docstring: PS/2 status bit for mouse output buffer full.

---

<a id="hal_ps2_ibf_empty"></a>

### `HAL_PS2_IBF_EMPTY`

`macro` | [headers/drivers/ps2_regs.h:15](../../headers/drivers/ps2_regs.h#L15)

```c
#define HAL_PS2_IBF_EMPTY
```

Docstring: PS/2 status bit for input buffer empty.

---

<a id="hal_ps2_obf_full"></a>

### `HAL_PS2_OBF_FULL`

`macro` | [headers/drivers/ps2_regs.h:17](../../headers/drivers/ps2_regs.h#L17)

```c
#define HAL_PS2_OBF_FULL
```

Docstring: PS/2 status bit for output buffer full.

---

<a id="hal_ps2_cmd_write_mouse"></a>

### `HAL_PS2_CMD_WRITE_MOUSE`

`macro` | [headers/drivers/ps2_regs.h:19](../../headers/drivers/ps2_regs.h#L19)

```c
#define HAL_PS2_CMD_WRITE_MOUSE
```

Docstring: PS/2 controller command: forward next byte to the mouse.

---

<a id="hal_ps2_cmd_enable_aux"></a>

### `HAL_PS2_CMD_ENABLE_AUX`

`macro` | [headers/drivers/ps2_regs.h:21](../../headers/drivers/ps2_regs.h#L21)

```c
#define HAL_PS2_CMD_ENABLE_AUX
```

Docstring: PS/2 controller command: enable the auxiliary (mouse) port.

---

<a id="hal_ps2_cmd_disable_aux"></a>

### `HAL_PS2_CMD_DISABLE_AUX`

`macro` | [headers/drivers/ps2_regs.h:23](../../headers/drivers/ps2_regs.h#L23)

```c
#define HAL_PS2_CMD_DISABLE_AUX
```

Docstring: PS/2 controller command: disable the auxiliary (mouse) port.

---

<a id="hal_ps2_cmd_enable_kbd"></a>

### `HAL_PS2_CMD_ENABLE_KBD`

`macro` | [headers/drivers/ps2_regs.h:25](../../headers/drivers/ps2_regs.h#L25)

```c
#define HAL_PS2_CMD_ENABLE_KBD
```

Docstring: PS/2 controller command: enable the keyboard port.

---

<a id="hal_ps2_cmd_disable_kbd"></a>

### `HAL_PS2_CMD_DISABLE_KBD`

`macro` | [headers/drivers/ps2_regs.h:27](../../headers/drivers/ps2_regs.h#L27)

```c
#define HAL_PS2_CMD_DISABLE_KBD
```

Docstring: PS/2 controller command: disable the keyboard port.

---

<a id="hal_ps2_cmd_read_config"></a>

### `HAL_PS2_CMD_READ_CONFIG`

`macro` | [headers/drivers/ps2_regs.h:29](../../headers/drivers/ps2_regs.h#L29)

```c
#define HAL_PS2_CMD_READ_CONFIG
```

Docstring: PS/2 controller command: read the config byte.

---

<a id="hal_ps2_cmd_write_config"></a>

### `HAL_PS2_CMD_WRITE_CONFIG`

`macro` | [headers/drivers/ps2_regs.h:31](../../headers/drivers/ps2_regs.h#L31)

```c
#define HAL_PS2_CMD_WRITE_CONFIG
```

Docstring: PS/2 controller command: write the config byte.

---

<a id="hal_ps2_config_irq1"></a>

### `HAL_PS2_CONFIG_IRQ1`

`macro` | [headers/drivers/ps2_regs.h:33](../../headers/drivers/ps2_regs.h#L33)

```c
#define HAL_PS2_CONFIG_IRQ1
```

Docstring: PS/2 config byte bit: enable IRQ1 keyboard interrupts.

---

<a id="hal_ps2_config_irq12"></a>

### `HAL_PS2_CONFIG_IRQ12`

`macro` | [headers/drivers/ps2_regs.h:35](../../headers/drivers/ps2_regs.h#L35)

```c
#define HAL_PS2_CONFIG_IRQ12
```

Docstring: PS/2 config byte bit: enable IRQ12 mouse interrupts.

---

<a id="hal_ps2_config_disable_kbd"></a>

### `HAL_PS2_CONFIG_DISABLE_KBD`

`macro` | [headers/drivers/ps2_regs.h:37](../../headers/drivers/ps2_regs.h#L37)

```c
#define HAL_PS2_CONFIG_DISABLE_KBD
```

Docstring: PS/2 config byte bit: disable the keyboard port when set.

---

<a id="hal_ps2_config_disable_aux"></a>

### `HAL_PS2_CONFIG_DISABLE_AUX`

`macro` | [headers/drivers/ps2_regs.h:39](../../headers/drivers/ps2_regs.h#L39)

```c
#define HAL_PS2_CONFIG_DISABLE_AUX
```

Docstring: PS/2 config byte bit: disable the mouse port when set.

---

<a id="hal_ps2_config_translate"></a>

### `HAL_PS2_CONFIG_TRANSLATE`

`macro` | [headers/drivers/ps2_regs.h:41](../../headers/drivers/ps2_regs.h#L41)

```c
#define HAL_PS2_CONFIG_TRANSLATE
```

Docstring: PS/2 config byte bit: translate set 2 to set 1.

---

<a id="hal_mouse_cmd_reset"></a>

### `HAL_MOUSE_CMD_RESET`

`macro` | [headers/drivers/ps2_regs.h:43](../../headers/drivers/ps2_regs.h#L43)

```c
#define HAL_MOUSE_CMD_RESET
```

Docstring: Mouse device command: reset.

---

<a id="hal_mouse_cmd_set_rate"></a>

### `HAL_MOUSE_CMD_SET_RATE`

`macro` | [headers/drivers/ps2_regs.h:45](../../headers/drivers/ps2_regs.h#L45)

```c
#define HAL_MOUSE_CMD_SET_RATE
```

Docstring: Mouse device command: set sample rate (next byte is the rate).

---

<a id="hal_mouse_cmd_get_id"></a>

### `HAL_MOUSE_CMD_GET_ID`

`macro` | [headers/drivers/ps2_regs.h:47](../../headers/drivers/ps2_regs.h#L47)

```c
#define HAL_MOUSE_CMD_GET_ID
```

Docstring: Mouse device command: report device id.

---

<a id="hal_mouse_cmd_defaults"></a>

### `HAL_MOUSE_CMD_DEFAULTS`

`macro` | [headers/drivers/ps2_regs.h:49](../../headers/drivers/ps2_regs.h#L49)

```c
#define HAL_MOUSE_CMD_DEFAULTS
```

Docstring: Mouse device command: restore defaults.

---

<a id="hal_mouse_cmd_enable"></a>

### `HAL_MOUSE_CMD_ENABLE`

`macro` | [headers/drivers/ps2_regs.h:51](../../headers/drivers/ps2_regs.h#L51)

```c
#define HAL_MOUSE_CMD_ENABLE
```

Docstring: Mouse device command: enable data reporting.

---

<a id="hal_mouse_cmd_disable"></a>

### `HAL_MOUSE_CMD_DISABLE`

`macro` | [headers/drivers/ps2_regs.h:53](../../headers/drivers/ps2_regs.h#L53)

```c
#define HAL_MOUSE_CMD_DISABLE
```

Docstring: Mouse device command: disable data reporting.

---

<a id="hal_mouse_rate_knock_200"></a>

### `HAL_MOUSE_RATE_KNOCK_200`

`macro` | [headers/drivers/ps2_regs.h:55](../../headers/drivers/ps2_regs.h#L55)

```c
#define HAL_MOUSE_RATE_KNOCK_200
```

Docstring: Intellimouse detect rate, first byte of the 200/100/80 knock.

---

<a id="hal_mouse_rate_knock_100"></a>

### `HAL_MOUSE_RATE_KNOCK_100`

`macro` | [headers/drivers/ps2_regs.h:57](../../headers/drivers/ps2_regs.h#L57)

```c
#define HAL_MOUSE_RATE_KNOCK_100
```

Docstring: Intellimouse detect rate, second byte of the knock.

---

<a id="hal_mouse_rate_knock_80"></a>

### `HAL_MOUSE_RATE_KNOCK_80`

`macro` | [headers/drivers/ps2_regs.h:59](../../headers/drivers/ps2_regs.h#L59)

```c
#define HAL_MOUSE_RATE_KNOCK_80
```

Docstring: Intellimouse detect rate, third byte of the knock.

---

<a id="hal_mouse_id_intelli"></a>

### `HAL_MOUSE_ID_INTELLI`

`macro` | [headers/drivers/ps2_regs.h:61](../../headers/drivers/ps2_regs.h#L61)

```c
#define HAL_MOUSE_ID_INTELLI
```

Docstring: Device id reported by a wheel (Intellimouse) mouse.

---

<a id="hal_mouse_hw_timeout"></a>

### `HAL_MOUSE_HW_TIMEOUT`

`macro` | [headers/drivers/ps2_regs.h:63](../../headers/drivers/ps2_regs.h#L63)

```c
#define HAL_MOUSE_HW_TIMEOUT
```

Docstring: Poll bound for mouse controller/data waits.

---

<a id="hal_mouse_sync_bit"></a>

### `HAL_MOUSE_SYNC_BIT`

`macro` | [headers/drivers/ps2_regs.h:66](../../headers/drivers/ps2_regs.h#L66)

```c
#define HAL_MOUSE_SYNC_BIT
```

Docstring: Mouse packet first-byte sync bit.

---

<a id="hal_mouse_ovf_bits"></a>

### `HAL_MOUSE_OVF_BITS`

`macro` | [headers/drivers/ps2_regs.h:68](../../headers/drivers/ps2_regs.h#L68)

```c
#define HAL_MOUSE_OVF_BITS
```

Docstring: Mouse packet first-byte overflow bits (X/Y counters wrapped).

---

<a id="hal_mouse_button_mask"></a>

### `HAL_MOUSE_BUTTON_MASK`

`macro` | [headers/drivers/ps2_regs.h:70](../../headers/drivers/ps2_regs.h#L70)

```c
#define HAL_MOUSE_BUTTON_MASK
```

Docstring: Mouse packet button mask.

---

<a id="hal_mouse_packet_len"></a>

### `HAL_MOUSE_PACKET_LEN`

`macro` | [headers/drivers/ps2_regs.h:72](../../headers/drivers/ps2_regs.h#L72)

```c
#define HAL_MOUSE_PACKET_LEN
```

Docstring: Mouse packet byte count for Intellimouse mode.

---

<a id="hal_mouse_scale"></a>

### `HAL_MOUSE_SCALE`

`macro` | [headers/drivers/ps2_regs.h:74](../../headers/drivers/ps2_regs.h#L74)

```c
#define HAL_MOUSE_SCALE
```

Docstring: Mouse motion scale factor.

---
