/** Docstring: Register, command and packet constants of the PS/2 controller
 * and mouse. The keyboard layer speaks scancode set 1 whatever the source
 * is, so these names are shared by every architecture.
 */
#ifndef DRIVERS_PS2_REGS_H
#define DRIVERS_PS2_REGS_H

/** Docstring: PS/2 controller status port. */
#define HAL_PS2_STATUS 0x64
/** Docstring: PS/2 controller data port. */
#define HAL_PS2_DATA 0x60
/** Docstring: PS/2 status bit for mouse output buffer full. */
#define HAL_PS2_MOUSE_OBF 0x20
/** Docstring: PS/2 status bit for input buffer empty. */
#define HAL_PS2_IBF_EMPTY 0x02
/** Docstring: PS/2 status bit for output buffer full. */
#define HAL_PS2_OBF_FULL 0x01
/** Docstring: PS/2 controller command: forward next byte to the mouse. */
#define HAL_PS2_CMD_WRITE_MOUSE 0xD4
/** Docstring: PS/2 controller command: enable the auxiliary (mouse) port. */
#define HAL_PS2_CMD_ENABLE_AUX 0xA8
/** Docstring: PS/2 controller command: disable the auxiliary (mouse) port. */
#define HAL_PS2_CMD_DISABLE_AUX 0xA7
/** Docstring: PS/2 controller command: enable the keyboard port. */
#define HAL_PS2_CMD_ENABLE_KBD 0xAE
/** Docstring: PS/2 controller command: disable the keyboard port. */
#define HAL_PS2_CMD_DISABLE_KBD 0xAD
/** Docstring: PS/2 controller command: read the config byte. */
#define HAL_PS2_CMD_READ_CONFIG 0x20
/** Docstring: PS/2 controller command: write the config byte. */
#define HAL_PS2_CMD_WRITE_CONFIG 0x60
/** Docstring: PS/2 config byte bit: enable IRQ1 keyboard interrupts. */
#define HAL_PS2_CONFIG_IRQ1 0x01
/** Docstring: PS/2 config byte bit: enable IRQ12 mouse interrupts. */
#define HAL_PS2_CONFIG_IRQ12 0x02
/** Docstring: PS/2 config byte bit: disable the keyboard port when set. */
#define HAL_PS2_CONFIG_DISABLE_KBD 0x10
/** Docstring: PS/2 config byte bit: disable the mouse port when set. */
#define HAL_PS2_CONFIG_DISABLE_AUX 0x20
/** Docstring: PS/2 config byte bit: translate set 2 to set 1. */
#define HAL_PS2_CONFIG_TRANSLATE 0x40
/** Docstring: Mouse device command: reset. */
#define HAL_MOUSE_CMD_RESET 0xFF
/** Docstring: Mouse device command: set sample rate (next byte is the rate). */
#define HAL_MOUSE_CMD_SET_RATE 0xF3
/** Docstring: Mouse device command: report device id. */
#define HAL_MOUSE_CMD_GET_ID 0xF2
/** Docstring: Mouse device command: restore defaults. */
#define HAL_MOUSE_CMD_DEFAULTS 0xF6
/** Docstring: Mouse device command: enable data reporting. */
#define HAL_MOUSE_CMD_ENABLE 0xF4
/** Docstring: Mouse device command: disable data reporting. */
#define HAL_MOUSE_CMD_DISABLE 0xF5
/** Docstring: Intellimouse detect rate, first byte of the 200/100/80 knock. */
#define HAL_MOUSE_RATE_KNOCK_200 200
/** Docstring: Intellimouse detect rate, second byte of the knock. */
#define HAL_MOUSE_RATE_KNOCK_100 100
/** Docstring: Intellimouse detect rate, third byte of the knock. */
#define HAL_MOUSE_RATE_KNOCK_80 80
/** Docstring: Device id reported by a wheel (Intellimouse) mouse. */
#define HAL_MOUSE_ID_INTELLI 0x03
/** Docstring: Poll bound for mouse controller/data waits. */
#define HAL_MOUSE_HW_TIMEOUT 100000

/** Docstring: Mouse packet first-byte sync bit. */
#define HAL_MOUSE_SYNC_BIT 0x08
/** Docstring: Mouse packet first-byte overflow bits (X/Y counters wrapped). */
#define HAL_MOUSE_OVF_BITS 0xC0
/** Docstring: Mouse packet button mask. */
#define HAL_MOUSE_BUTTON_MASK 0x07
/** Docstring: Mouse packet byte count for Intellimouse mode. */
#define HAL_MOUSE_PACKET_LEN 4
/** Docstring: Mouse motion scale factor. */
#define HAL_MOUSE_SCALE 2

#endif
