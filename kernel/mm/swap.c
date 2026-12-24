/* swap.c - Swap-out/swap-in for the user window (LZ4-compressed disk swap).
 *
 * Extracted from kernel.c. Provides:
 *   swap_out  - write parent's user window to swap area, compressed
 *   swap_in   - restore parent's user window from swap area
 *
 * Currently unwired (the isolated-window spawn path superseded the
 * swap-out design); the entry points stay for that future use. Scratch
 * is lazy heap for the same reason: an uncalled path must not cost
 * .bss, and a called one fails closed when the heap is exhausted.
 */

#include "kernel.h"
#include "ide.h"
#include "block.h"
#include "lz4_kernel.h"

#define SWAP_CHUNK_RAW     65536
#define SWAP_CHUNK_CMP     (SWAP_CHUNK_RAW + 1024)
#define SWAP_CHUNK_SECTORS 128
#define SWAP_HDR_SECTORS   1
#define SWAP_MAX_SECTORS   131072
#define SWAP_MAGIC         0x53574150
#define MBR_SIG_OFF        510
#define MBR_TABLE_OFF      0x1BE
#define MBR_ENTRIES        4
#define MBR_ENTRY_BYTES    16
#define MBR_TYPE_OFF       4
#define MBR_START_OFF      8
#define MBR_COUNT_OFF      12
#define MBR_TYPE_SWAP      0x82

static unsigned char *swap_buf_raw = 0;
static unsigned char *swap_buf_cmp = 0;

/** Docstring: Lazily own both scratch buffers. Returns 0 on OOM. */
static int swap_ensure(void)
{
    if (!swap_buf_raw) {
        swap_buf_raw = (unsigned char *)kmalloc(SWAP_CHUNK_RAW);
        if (!swap_buf_raw) return 0;
    }
    if (!swap_buf_cmp) {
        swap_buf_cmp = (unsigned char *)kmalloc(SWAP_CHUNK_CMP);
        if (!swap_buf_cmp) return 0;
    }
    return 1;
}

/** Docstring: First sector of the declared swap partition, 0 when the disk
 * has none. Only a partition-table entry of the Linux swap type that is
 * large enough and inside the disk qualifies: swap never writes to space
 * nobody gave it. */
static unsigned long swap_lba(void) {
    unsigned long total = block_disk_sectors();
    unsigned long start = 0;
    int i;
    if (block_read_sectors(0, 1, swap_buf_raw) < 0) return 0;
    if (swap_buf_raw[MBR_SIG_OFF] != 0x55 || swap_buf_raw[MBR_SIG_OFF + 1] != 0xAA) return 0;
    for (i = 0; i < MBR_ENTRIES && !start; i++) {
        const unsigned char *e = swap_buf_raw + MBR_TABLE_OFF + i * MBR_ENTRY_BYTES;
        unsigned lba, count;
        kmemcpy(&lba, e + MBR_START_OFF, sizeof(lba));
        kmemcpy(&count, e + MBR_COUNT_OFF, sizeof(count));
        if (e[MBR_TYPE_OFF] == MBR_TYPE_SWAP && lba && count >= SWAP_MAX_SECTORS &&
            (unsigned long)lba + count <= total)
            start = lba;
    }
    return start;
}

int swap_out(unsigned long window_sz) {
    unsigned long slba;
    if (!swap_ensure()) return 0;
    slba = swap_lba();
    if (!slba) return 0;
    unsigned long nchunks = (window_sz + SWAP_CHUNK_RAW - 1) / SWAP_CHUNK_RAW;
    if (nchunks * SWAP_CHUNK_SECTORS + SWAP_HDR_SECTORS > SWAP_MAX_SECTORS)
        return 0;

    unsigned long data_lba = slba;
    for (unsigned long i = 0; i < nchunks; i++) {
        unsigned long off = i * SWAP_CHUNK_RAW;
        unsigned long raw_sz = window_sz - off;
        if (raw_sz > SWAP_CHUNK_RAW) raw_sz = SWAP_CHUNK_RAW;

        kmemcpy(swap_buf_raw, (void *)(USER_LOAD_BASE + off), raw_sz);
        if (raw_sz < SWAP_CHUNK_RAW)
            kmemset(swap_buf_raw + raw_sz, 0, SWAP_CHUNK_RAW - raw_sz);

        int csz = LZ4_compress_default((const char *)swap_buf_raw,
                    (char *)swap_buf_cmp + 4,
                    (int)SWAP_CHUNK_RAW, (int)(SWAP_CHUNK_CMP - 4));
        unsigned int disk_csz;
        if (csz > 0 && (unsigned long)csz < raw_sz) {
            disk_csz = (unsigned int)csz;
        } else {
            disk_csz = 0;
            kmemcpy(swap_buf_cmp + 4, swap_buf_raw, raw_sz);
        }
        *(unsigned int *)swap_buf_cmp = disk_csz;

        unsigned long total = 4 + (disk_csz ? disk_csz : raw_sz);
        unsigned long sects = (total + IDE_SECTOR_SIZE - 1) / IDE_SECTOR_SIZE;
        if (block_write_sectors((unsigned int)data_lba, (unsigned int)sects,
                              swap_buf_cmp) < 0)
            return 0;
        data_lba += sects;
    }

    unsigned long hdr_lba = slba + SWAP_MAX_SECTORS - SWAP_HDR_SECTORS;
    unsigned int *hdr = (unsigned int *)swap_buf_raw;
    kmemset(hdr, 0, IDE_SECTOR_SIZE);
    hdr[0] = SWAP_MAGIC;
    hdr[1] = (unsigned int)window_sz;
    hdr[2] = (unsigned int)nchunks;
    if (block_write_sectors((unsigned int)hdr_lba, SWAP_HDR_SECTORS, hdr) < 0)
        return 0;

    return 1;
}

int swap_in(void) {
    unsigned long slba;
    if (!swap_ensure()) return 0;
    slba = swap_lba();
    if (!slba) return 0;

    unsigned long hdr_lba = slba + SWAP_MAX_SECTORS - SWAP_HDR_SECTORS;
    unsigned int *hdr = (unsigned int *)swap_buf_raw;
    if (block_read_sectors((unsigned int)hdr_lba, SWAP_HDR_SECTORS, hdr) < 0)
        return 0;
    if (hdr[0] != SWAP_MAGIC) return 0;
    unsigned long window_sz = hdr[1];
    unsigned long nchunks   = hdr[2];

    unsigned long data_lba = slba;
    unsigned long dst = USER_LOAD_BASE;
    for (unsigned long i = 0; i < nchunks; i++) {
        if (block_read_sectors((unsigned int)data_lba, SWAP_CHUNK_SECTORS,
                             swap_buf_cmp) < 0)
            return 0;
        unsigned int csz = *(unsigned int *)swap_buf_cmp;

        unsigned long raw_sz = window_sz - (dst - USER_LOAD_BASE);
        if (raw_sz > SWAP_CHUNK_RAW) raw_sz = SWAP_CHUNK_RAW;

        if (csz) {
            int dsz = LZ4_decompress_safe((const char *)swap_buf_cmp + 4,
                        (char *)swap_buf_raw, (int)csz, (int)SWAP_CHUNK_RAW);
            if (dsz < 0 || (unsigned long)dsz != raw_sz)
                return 0;
        } else {
            kmemcpy(swap_buf_raw, swap_buf_cmp + 4, raw_sz);
        }
        kmemcpy((void *)dst, swap_buf_raw, raw_sz);
        dst += raw_sz;
        data_lba += SWAP_CHUNK_SECTORS;
    }
    return 1;
}
