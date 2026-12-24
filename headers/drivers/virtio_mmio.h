/** Docstring: Polled virtio over memory-mapped registers.
 *
 * Transport for machines that list "virtio,mmio" windows in their device tree
 * instead of a PCI bus. A vmmio_t is one queue; a device with two (network)
 * copies the opened value and gives the copy its own ring. Register versions 1 (legacy) and 2 are both spoken. Rings
 * and buffers are identity-mapped heap memory, coherent with the device.
 */
#ifndef DRIVERS_VIRTIO_MMIO_H
#define DRIVERS_VIRTIO_MMIO_H

#define VIRTIO_ID_NET 1u
#define VIRTIO_ID_BLOCK 2u
#define VIRTIO_ID_ENTROPY 4u
#define VIRTIO_ID_INPUT 18u
#define VMMIO_QUEUE_MAX 64u
#define VMMIO_DESC_NEXT 1u
#define VMMIO_DESC_WRITE 2u

typedef struct {
    unsigned long addr;
    unsigned len;
    unsigned short flags;
    unsigned short next;
} vmmio_desc_t;

typedef struct {
    unsigned id;
    unsigned len;
} vmmio_used_t;

typedef struct {
    volatile unsigned char *base;
    unsigned version;
    unsigned features;
    unsigned index;
    unsigned num;
    volatile vmmio_desc_t *desc;
    volatile unsigned short *avail;
    volatile unsigned short *used;
    unsigned short last_used;
} vmmio_t;

/** Docstring: Reset the device behind base and claim it when its type is
 * device_id, accepting the offered subset of the low 32 feature bits in want.
 * Sets up queue 0 with up to num entries. 1 on success, 0 otherwise. The
 * device runs only after vmmio_start. */
int vmmio_open(vmmio_t *v, unsigned long base, unsigned device_id, unsigned want, unsigned num);

/** Docstring: Give v (a copy of an opened device) queue index. 1 or 0. */
int vmmio_queue(vmmio_t *v, unsigned index, unsigned num);

/** Docstring: Let the device run, once every queue is in place. */
void vmmio_start(const vmmio_t *v);

/** Docstring: Publish the chain starting at descriptor head and notify. */
void vmmio_submit(vmmio_t *v, unsigned short head);

/** Docstring: Take one completed chain. 1 and its head and length, or 0. */
int vmmio_take(vmmio_t *v, unsigned *head, unsigned *len);

/** Docstring: Read a 32-bit word of the device configuration. */
unsigned vmmio_config32(const vmmio_t *v, unsigned off);

#endif
