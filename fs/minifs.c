/* MiniFS: minimal Unix-like filesystem for MiniOS.
 *
 * Inode-based, bitmap-allocated. Stores files on an IDE disk after
 * the kernel image. Directory entries are variable-length records
 * inside inode data blocks. */

#include "kernel.h"
#include "minifs.h"
#include "perm.h"
#include "sched.h"
#include "block.h"
#include "ide.h"
#include "lz4_kernel.h"
#include "pcache.h"

/* Bumped by every write, truncate and unlink. Inodes sharing a counter only
 * cost an extra reload of a program that did not change. */
#define CONTENT_VERSIONS 256U
static unsigned content_version[CONTENT_VERSIONS];

unsigned minifs_content_version(int ino) {
    return __atomic_load_n(&content_version[(unsigned)ino % CONTENT_VERSIONS], __ATOMIC_ACQUIRE);
}

static void content_changed(int ino) {
    __atomic_fetch_add(&content_version[(unsigned)ino % CONTENT_VERSIONS], 1U, __ATOMIC_RELEASE);
}

#define DE_NAME(de) ((const char *)((de) + 1))
#define DE_NAME_W(de) ((char *)((de) + 1))

void minifs_journal_touch(unsigned int phys);
void minifs_journal_clear(void);
void minifs_journal_abort(void);
static int fs_read_inode(unsigned int num, MiniFSInode *out);
int minifs_inode_get_block(MiniFSInode *inode, unsigned int logical_block,
                           unsigned int *phys_block);
static unsigned char *blk_new(void);
static void blk_free(unsigned char *b);
static unsigned int minifs_crc32(const void *data, unsigned int len);
int minifs_resolve_path(const char *path);
static int minifs_split_parent(const char *path, char *parent_out,
                               char *name_out);

static MiniFSSuper fs_sb;
static unsigned char *fs_ibitmap;
static unsigned char *fs_bbitmap;
static unsigned int fs_lba_start;
static unsigned int fs_next_txn;
static int fs_mounted;

/* ---- Compression wrappers ---- */
unsigned int minifs_compress(const void *src, unsigned int src_len,
                             void *dst, unsigned int dst_cap) {
    if (dst_cap <= 4) return 0;
    int ret = LZ4_compress_default((const char *)src, (char *)dst + 4,
                                   (int)src_len, (int)(dst_cap - 4));
    if (ret <= 0 || (unsigned)ret >= src_len) return 0;
    /* Store original size in first 4 bytes */
    *(unsigned int *)dst = src_len;
    return (unsigned int)ret + 4;
}

unsigned int minifs_decompress(const void *src, unsigned int src_len,
                               void *dst, unsigned int dst_cap) {
    if (src_len <= 4) return 0;
    unsigned int orig_size = *(const unsigned int *)src;
    if (orig_size > dst_cap) return 0;
    int ret = LZ4_decompress_safe((const char *)src + 4, (char *)dst,
                                   (int)(src_len - 4), (int)dst_cap);
    if (ret < 0 || (unsigned)ret != orig_size) return 0;
    return orig_size;
}

static unsigned short minifs_crc16(const void *data, unsigned int len) {
    const unsigned char *p = (const unsigned char *)data;
    unsigned short crc = 0xFFFF;
    unsigned int i, j;
    for (i = 0; i < len; i++) {
        crc ^= (unsigned short)p[i];
        for (j = 0; j < 8; j++)
            crc = (crc >> 1) ^ ((crc & 1) ? 0xA001 : 0);
    }
    return crc;
}

static unsigned int minifs_crc32(const void *data, unsigned int len) {
    const unsigned char *p = (const unsigned char *)data;
    unsigned int crc = 0xFFFFFFFF;
    unsigned int i, j;
    for (i = 0; i < len; i++) {
        crc ^= (unsigned int)p[i];
        for (j = 0; j < 8; j++)
            crc = (crc >> 1) ^ ((crc & 1) ? 0xEDB88320 : 0);
    }
    return crc ^ 0xFFFFFFFF;
}

static unsigned int roundup4(unsigned int v) { return (v + 3) & ~3u; }

static unsigned int div_round_up(unsigned int n, unsigned int d) {
    return (n + d - 1) / d;
}

/* ---- Heap scratch blocks ----
 *
 * No function in the runtime MiniFS path holds a block-sized stack
 * scratch: isolated procs run syscalls on 16 KB pool slots and
 * create/write chains nest block helpers 4+ deep, so 4 KB stack frames
 * overflowed the slot and smashed returns (measured ring-0 #UD on
 * lua->lua->cp). Every scratch below comes from the heap, fail-closed
 * on OOM. Only mount/mkfs keep stack scratch (boot-time, deep stacks).
 */
static unsigned char *blk_new(void) {
    return (unsigned char *)kmalloc(MINIFS_BLOCK_SIZE);
}

static void blk_free(unsigned char *b) {
    if (b) kfree(b);
}

/* ---- Superblock I/O ---- */


static int fs_write_super(void) {
    unsigned char *buf = blk_new();
    int rc;
    if (!buf) return -1;
    kmemset(buf, 0, MINIFS_BLOCK_SIZE);
    fs_sb.checksum = minifs_crc16(&fs_sb, sizeof(MiniFSSuper) - 2);
    kmemcpy(buf, &fs_sb, sizeof(MiniFSSuper));
    rc = block_write(0, buf);
    blk_free(buf);
    return rc;
}

/* ---- Inode I/O ---- */

/* Inode integrity, mkfs-compatible: the crc32 over the first 124 bytes of
 * the 128-byte slot lives at slot offset 124 (where mkfs/minifs_fsck
 * read and write it). The struct's legacy checksum field (offset 76)
 * stays zero so both sides compute over identical bytes. A slot whose
 * checksum does not verify fails closed on read: its block pointers can
 * never reach a write, a free or a resolve. Images written by an older
 * kernel stored the same crc at offset 76 instead (byte order the old
 * write path used), so a read accepts either home: a foreign image
 * stays readable, a freshly sealed one is still fully verified. */
#define MINIFS_INODE_CRC_OFF 124
static void fs_inode_seal(MiniFSInode *in) {
    unsigned char *p = (unsigned char *)in;
    unsigned int c;
    p[76] = p[77] = p[78] = p[79] = 0;
    p[124] = p[125] = p[126] = p[127] = 0;
    c = minifs_crc32(p, MINIFS_INODE_CRC_OFF);
    p[124] = (unsigned char)(c & 255);
    p[125] = (unsigned char)((c >> 8) & 255);
    p[126] = (unsigned char)((c >> 16) & 255);
    p[127] = (unsigned char)(c >> 24);
}
static int fs_inode_check(const MiniFSInode *in) {
    unsigned char tmp[sizeof(MiniFSInode)];
    const unsigned char *p = (const unsigned char *)in;
    unsigned int c = minifs_crc32(p, MINIFS_INODE_CRC_OFF);
    unsigned int s = (unsigned int)p[124] |
        ((unsigned int)p[125] << 8) |
        ((unsigned int)p[126] << 16) |
        ((unsigned int)p[127] << 24);
    unsigned int legacy = (unsigned int)p[76] |
        ((unsigned int)p[77] << 8) |
        ((unsigned int)p[78] << 16) |
        ((unsigned int)p[79] << 24);
    if (c == s) return 0;
    /* Old-kernel slot: the crc was computed over the struct while the
     * checksum field still read zero, then stored AT offset 76. Recompute
     * with that field zeroed before comparing, or a foreign image would
     * fail every read. */
    if (legacy != 0) {
        kmemcpy(tmp, p, MINIFS_INODE_CRC_OFF);
        tmp[76] = tmp[77] = tmp[78] = tmp[79] = 0;
        if (minifs_crc32(tmp, MINIFS_INODE_CRC_OFF) == legacy) return 0;
    }
    return -1;
}

static int fs_read_inode(unsigned int num, MiniFSInode *out) {
    unsigned int block = fs_sb.inode_table_start + (num / MINIFS_INODES_PER_BLOCK);
    unsigned int offset = (num % MINIFS_INODES_PER_BLOCK) * sizeof(MiniFSInode);
    unsigned char *buf = blk_new();
    if (!buf) return -1;
    if (block_read(block, buf) < 0) { blk_free(buf); return -1; }
    kmemcpy(out, buf + offset, sizeof(MiniFSInode));
    blk_free(buf);
    if (out->mode != 0 && fs_inode_check(out) < 0) return -1;
    return 0;
}

static int fs_write_inode(unsigned int num, const MiniFSInode *in) {
    unsigned int block = fs_sb.inode_table_start + (num / MINIFS_INODES_PER_BLOCK);
    minifs_journal_touch(block);
    unsigned int offset = (num % MINIFS_INODES_PER_BLOCK) * sizeof(MiniFSInode);
    unsigned char *buf = blk_new();
    MiniFSInode sealed;
    int rc;
    if (!buf) return -1;
    if (block_read(block, buf) < 0) { blk_free(buf); return -1; }
    /* Single choke point: every persisted inode is sealed here, so a
     * caller that mutates size or mappings (dir append, write grow)
     * cannot store a stale checksum. Sealing is idempotent. */
    sealed = *in;
    fs_inode_seal(&sealed);
    kmemcpy(buf + offset, &sealed, sizeof(MiniFSInode));
    rc = block_write(block, buf);
    blk_free(buf);
    return rc;
}

/* ---- Bitmap helpers ---- */

static int bm_test(unsigned char *bm, unsigned int bit) {
    return (bm[bit / 8] >> (bit % 8)) & 1;
}

static void bm_set(unsigned char *bm, unsigned int bit) {
    bm[bit / 8] |= (unsigned char)(1u << (bit % 8));
}

static void bm_clear(unsigned char *bm, unsigned int bit) {
    bm[bit / 8] &= (unsigned char)~(1u << (bit % 8));
}

/* ---- Block allocator ---- */

int minifs_alloc_block(void) {
    unsigned int total = fs_sb.total_blocks;
    unsigned int start = fs_sb.first_free_hint;
    unsigned int i;
    for (i = 0; i < total; i++) {
        unsigned int idx = (start + i) % total;
        if (idx < 3) continue;
        if (!bm_test(fs_bbitmap, idx)) {
            bm_set(fs_bbitmap, idx);
            fs_sb.free_blocks--;
            fs_sb.first_free_hint = (idx + 1) % total;
            return (int)idx;
        }
    }
    return -1;
}

void minifs_free_block(unsigned int block) {
    if (block >= fs_sb.total_blocks) return;
    bm_clear(fs_bbitmap, block);
    fs_sb.free_blocks++;
}

/* ---- Inode allocator ---- */

int minifs_alloc_inode(void) {
    unsigned int i;
    for (i = MINIFS_ROOT_INODE; i < fs_sb.total_inodes; i++) {
        if (!bm_test(fs_ibitmap, i)) {
            bm_set(fs_ibitmap, i);
            fs_sb.free_inodes--;
            return (int)i;
        }
    }
    return -1;
}

void minifs_free_inode(int num) {
    if (num < 0 || (unsigned int)num >= fs_sb.total_inodes) return;
    bm_clear(fs_ibitmap, (unsigned int)num);
    fs_sb.free_inodes++;
}

/* ---- Inode block mapping ---- */

int minifs_inode_get_block(MiniFSInode *inode, unsigned int logblk,
                           unsigned int *phys) {
    unsigned int per = MINIFS_BLOCK_SIZE / 4;
    unsigned char *buf = blk_new();
    int rc = -1;
    if (!buf) return -1;
    if (logblk < 10) { *phys = inode->direct[logblk]; rc = 0; goto out; }
    logblk -= 10;
    if (logblk < per) {
        if (inode->indirect == 0) { *phys = 0; rc = 0; goto out; }
        if (block_read(inode->indirect, buf) < 0) goto out;
        *phys = ((unsigned int *)buf)[logblk];
        rc = 0;
        goto out;
    }
    logblk -= per;
    if (inode->dindirect == 0) { *phys = 0; rc = 0; goto out; }
    if (block_read(inode->dindirect, buf) < 0) goto out;
    {   unsigned int l1 = ((unsigned int *)buf)[logblk / per];
        if (l1 == 0) { *phys = 0; rc = 0; goto out; }
        if (block_read(l1, buf) < 0) goto out;
        *phys = ((unsigned int *)buf)[logblk % per];
    }
    rc = 0;
out:
    blk_free(buf);
    return rc;
}

static int fs_inode_set_block(MiniFSInode *inode, unsigned int logblk,
                              unsigned int phys) {
    unsigned int per = MINIFS_BLOCK_SIZE / 4;
    unsigned char *buf = blk_new();
    int rc = -1;
    if (!buf) return -1;
    if (logblk < 10) { inode->direct[logblk] = phys; rc = 0; goto out; }
    logblk -= 10;
    if (logblk < per) {
        if (inode->indirect == 0) {
            int b = minifs_alloc_block();
            if (b < 0) goto out;
            inode->indirect = (unsigned int)b;
            kmemset(buf, 0, MINIFS_BLOCK_SIZE);
            if (block_write((unsigned int)b, buf) < 0) goto out;
        }
        if (block_read(inode->indirect, buf) < 0) goto out;
        ((unsigned int *)buf)[logblk] = phys;
        rc = block_write(inode->indirect, buf);
        goto out;
    }
    logblk -= per;
    if (inode->dindirect == 0) {
        int b = minifs_alloc_block();
        if (b < 0) goto out;
        inode->dindirect = (unsigned int)b;
        kmemset(buf, 0, MINIFS_BLOCK_SIZE);
        if (block_write((unsigned int)b, buf) < 0) goto out;
    }
    {   unsigned char *dibuf = blk_new();
        if (!dibuf) goto out;
        if (block_read(inode->dindirect, dibuf) < 0) { blk_free(dibuf); goto out; }
        unsigned int l1idx = logblk / per;
        unsigned int l2idx = logblk % per;
        unsigned int l1 = ((unsigned int *)dibuf)[l1idx];
        if (l1 == 0) {
            int b = minifs_alloc_block();
            if (b < 0) { blk_free(dibuf); goto out; }
            l1 = (unsigned int)b;
            ((unsigned int *)dibuf)[l1idx] = l1;
            if (block_write(inode->dindirect, dibuf) < 0) { blk_free(dibuf); goto out; }
            kmemset(buf, 0, MINIFS_BLOCK_SIZE);
            if (block_write(l1, buf) < 0) { blk_free(dibuf); goto out; }
        }
        blk_free(dibuf);
        if (block_read(l1, buf) < 0) goto out;
        ((unsigned int *)buf)[l2idx] = phys;
        rc = block_write(l1, buf);
    }
out:
    blk_free(buf);
    return rc;
}

int minifs_inode_alloc_block(MiniFSInode *inode, unsigned int logblk) {
    unsigned char *buf = blk_new();
    int b;
    int rc;
    if (!buf) return -1;
    b = minifs_alloc_block();
    if (b < 0) { blk_free(buf); return -1; }
    kmemset(buf, 0, MINIFS_BLOCK_SIZE);
    if (block_write((unsigned int)b, buf) < 0) {
        blk_free(buf);
        minifs_free_block((unsigned int)b); return -1;
    }
    if (fs_inode_set_block(inode, logblk, (unsigned int)b) < 0) {
        blk_free(buf);
        minifs_free_block((unsigned int)b); return -1;
    }
    rc = b;
    blk_free(buf);
    return rc;
}

static void fs_inode_free_all_blocks(MiniFSInode *inode) {
    unsigned int i;
    unsigned int blocks = (inode->size + MINIFS_BLOCK_SIZE - 1) / MINIFS_BLOCK_SIZE;
    unsigned char *buf = blk_new();
    unsigned char *dibuf;
    if (!buf) return;
    for (i = 0; i < blocks && i < 10; i++) {
        if (inode->direct[i]) {
            minifs_free_block(inode->direct[i]);
            inode->direct[i] = 0;
        }
    }
    if (inode->indirect) {
        if (block_read(inode->indirect, buf) == 0) {
            unsigned int per = MINIFS_BLOCK_SIZE / 4;
            unsigned int j;
            for (j = 0; j < per; j++)
                if (((unsigned int *)buf)[j])
                    minifs_free_block(((unsigned int *)buf)[j]);
        }
        minifs_free_block(inode->indirect);
        inode->indirect = 0;
    }
    dibuf = blk_new();
    if (!dibuf) { blk_free(buf); return; }
    if (inode->dindirect) {
        if (block_read(inode->dindirect, dibuf) == 0) {
            unsigned int per = MINIFS_BLOCK_SIZE / 4;
            unsigned int j, k;
            for (j = 0; j < per; j++) {
                unsigned int l1 = ((unsigned int *)dibuf)[j];
                if (l1) {
                    if (block_read(l1, buf) == 0) {
                        for (k = 0; k < per; k++)
                            if (((unsigned int *)buf)[k])
                                minifs_free_block(((unsigned int *)buf)[k]);
                    }
                    minifs_free_block(l1);
                }
            }
        }
        minifs_free_block(inode->dindirect);
        inode->dindirect = 0;
    }
    blk_free(dibuf);
    blk_free(buf);
    inode->size = 0;
}

/* ---- Journal (write-ahead logging) ----
 *
 * Journal area layout (MINIFS_JOURNAL_BLOCKS blocks at end of filesystem):
 *   Block 0: MiniFSJournalSuper — magic, state, next_txn, count
 *   Blocks 1..N: MiniFSJournalEntry array (one per dirty metadata block)
 *   Last block: scratch buffer for block copy during commit
 *
 * Protocol (write-ahead undo log):
 *   1. minifs_journal_begin(txn) — start a new transaction
 *   2. minifs_journal_commit(txn) — persist entries, mark DIRTY
 *      (pre-write barrier: a crash after this replays the undo log)
 *   3. protected writes run; each first touch of a physical block
 *      snapshots the old content via minifs_journal_touch (called
 *      directly or automatically by the fs_write_inode hook and the
 *      directory entry paths). Freshly allocated blocks need no undo.
 *   4. minifs_journal_clear() — mark CLEAN (post-write barrier).
 *      minifs_journal_abort() restores snapshots and clears on error.
 *   5. minifs_journal_recover() — on mount, if the journal is dirty,
 *      overwrite each affected block with its saved old content (undo).
 *      File content blocks are NOT journaled (metadata-only log);
 *      bitmaps are RAM-resident until sync, so a crash can leak but
 *      never corrupt reachable structures.
 */

static unsigned int journal_start;    /* first data block of journal area */
static unsigned int journal_blocks;   /* number of blocks in journal area */
static unsigned int journal_next_txn;

static MiniFSJournalEntry journal_entries[MINIFS_JOURNAL_MAX_ENTRIES];
static unsigned int journal_entry_count;
static unsigned int journal_current_txn;
static int journal_active;

static void journal_load_super(void) {
    unsigned char *buf = blk_new();
    if (!buf) return;
    block_read(journal_start, buf);
    MiniFSJournalSuper *js = (MiniFSJournalSuper *)buf;
    if (js->magic == 0x4A4F5552) {
        journal_next_txn = js->next_txn;
    } else {
        js->magic = 0x4A4F5552;
        js->state = MINIFS_JSTATE_CLEAN;
        js->next_txn = 1;
        js->count = 0;
        js->checksum = minifs_crc32((unsigned char *)js, MINIFS_BLOCK_SIZE - 4);
        block_write(journal_start, buf);
    }
    blk_free(buf);
}

static void journal_save_super(unsigned int state) {
    unsigned char *buf = blk_new();
    MiniFSJournalSuper *js;
    if (!buf) return;
    block_read(journal_start, buf);
    js = (MiniFSJournalSuper *)buf;
    js->state = state;
    js->next_txn = journal_next_txn;
    js->count = journal_entry_count;
    js->checksum = minifs_crc32((unsigned char *)js, MINIFS_BLOCK_SIZE - 4);
    block_write(journal_start, buf);
    blk_free(buf);
}

static void journal_save_entries(void) {
    unsigned int slots_per_block = (MINIFS_BLOCK_SIZE / sizeof(MiniFSJournalEntry));
    unsigned int i;
    unsigned char *buf = blk_new();
    if (!buf) return;
    for (i = 0; i < journal_entry_count; i++) {
        unsigned int slot = i % slots_per_block;
        unsigned int blk = 1 + (i / slots_per_block);
        if (slot == 0) kmemset(buf, 0, MINIFS_BLOCK_SIZE);
        else block_read(journal_start + blk, buf);
        kmemcpy(buf + slot * sizeof(MiniFSJournalEntry),
                &journal_entries[i], sizeof(MiniFSJournalEntry));
        block_write(journal_start + blk, buf);
    }
    blk_free(buf);
}

void minifs_journal_begin(unsigned int txn_id) {
    journal_current_txn = txn_id ? txn_id : journal_next_txn++;
    journal_entry_count = 0;
    journal_active = 1;
    kmemset(journal_entries, 0, sizeof(journal_entries));
}

/* Deprecated alias: historically took an inode number (wrong layer).
 * Takes a physical block now; prefer minifs_journal_touch. */
void minifs_journal_add_block(unsigned int block) {
    minifs_journal_touch(block);
}

/* Pre-write barrier: persist the entry array and mark the journal
 * DIRTY before any protected data block is modified. A crash after this
 * point replays the undo log in minifs_journal_recover. */
int minifs_journal_commit(unsigned int txn_id) {
    (void)txn_id;
    if (!journal_active) return 0;
    journal_save_entries();
    journal_save_super(MINIFS_JSTATE_DIRTY);
    return 0;
}

/* Post-write barrier: the protected writes are all on disk, so the undo
 * log is no longer needed. */
void minifs_journal_clear(void) {
    if (!journal_active) return;
    journal_save_super(MINIFS_JSTATE_CLEAN);
    journal_entry_count = 0;
    journal_active = 0;
}

/* Error path after the DIRTY barrier: restore every snapshotted block
 * from the journal data area, then clear. Only undoes blocks recorded
 * in the live in-RAM entry array. */
void minifs_journal_abort(void) {
    unsigned int slots_per_block = MINIFS_BLOCK_SIZE / sizeof(MiniFSJournalEntry);
    unsigned int hdr_blocks = (MINIFS_JOURNAL_MAX_ENTRIES + slots_per_block - 1) / slots_per_block;
    unsigned int data_base = journal_start + 1 + hdr_blocks;
    unsigned int i;
    unsigned char *orig;
    if (!journal_active) return;
    orig = blk_new();
    if (!orig) return;
    for (i = 0; i < journal_entry_count; i++) {
        unsigned int phys = journal_entries[i].affected_blocks[0];
        if (phys >= fs_sb.total_blocks) continue;
        block_read(data_base + i, orig);
        block_write(phys, orig);
    }
    blk_free(orig);
    minifs_journal_clear();
}

/* Snapshot-on-first-touch for a physical block: records the entry,
 * persists the entry array, then copies the original content into the
 * journal data area. The caller writes the new content only after this
 * returns, so the on-disk undo log always precedes the data it protects.
 * No-op when no transaction is active; never snapshots journal-area
 * blocks (self-protection); duplicate touches of one block in a txn
 * keep the first (oldest) snapshot. */
void minifs_journal_touch(unsigned int phys) {
    unsigned int slots_per_block;
    unsigned int hdr_blocks;
    unsigned int data_base;
    unsigned int data_slot;
    unsigned int i;
    unsigned char *orig;
    MiniFSJournalEntry *e;
    if (!journal_active) return;
    if (phys >= fs_sb.total_blocks) return;
    if (phys >= journal_start && phys < journal_start + journal_blocks) return;
    for (i = 0; i < journal_entry_count; i++)
        if (journal_entries[i].affected_blocks[0] == phys) return;
    if (journal_entry_count >= MINIFS_JOURNAL_MAX_ENTRIES) return;
    slots_per_block = MINIFS_BLOCK_SIZE / sizeof(MiniFSJournalEntry);
    hdr_blocks = (MINIFS_JOURNAL_MAX_ENTRIES + slots_per_block - 1) / slots_per_block;
    if (1 + hdr_blocks + journal_entry_count >= journal_blocks) return;
    orig = blk_new();
    if (!orig) return;
    data_base = journal_start + 1 + hdr_blocks;
    data_slot = journal_entry_count;
    e = &journal_entries[journal_entry_count];
    e->txn_id = journal_current_txn;
    e->committed = 0;
    e->num_blocks = 1;
    e->affected_blocks[0] = phys;
    block_read(phys, orig);
    e->checksum = minifs_crc32((unsigned char *)e, sizeof(MiniFSJournalEntry) - 4);
    journal_entry_count++;
    journal_save_entries();
    block_write(data_base + data_slot, orig);
    blk_free(orig);
}

/* Mount-time recovery: replays the undo log left by a crash between
 * the DIRTY barrier and the CLEAN mark. Every on-disk field is hostile
 * data (a crafted image must not cause arbitrary block overwrites):
 * super checksum, entry count bound, per-entry checksum and the target
 * block range are all validated; invalid entries are skipped and
 * counted, never applied. */
void minifs_journal_recover(void) {
    unsigned char *buf = blk_new();
    unsigned char *ebuf;
    unsigned char *orig;
    unsigned int slots_per_block = MINIFS_BLOCK_SIZE / sizeof(MiniFSJournalEntry);
    unsigned int hdr_blocks = (MINIFS_JOURNAL_MAX_ENTRIES + slots_per_block - 1) / slots_per_block;
    unsigned int data_base = journal_start + 1 + hdr_blocks;
    unsigned int count;
    unsigned int skipped = 0;
    unsigned int applied = 0;
    unsigned int i;
    if (!buf) return;
    ebuf = blk_new();
    if (!ebuf) { blk_free(buf); return; }
    orig = blk_new();
    if (!orig) { blk_free(ebuf); blk_free(buf); return; }
    block_read(journal_start, buf);
    {
        MiniFSJournalSuper *js = (MiniFSJournalSuper *)buf;
        unsigned int want;
        if (js->magic != 0x4A4F5552 || js->state != MINIFS_JSTATE_DIRTY) {
            journal_load_super();
            goto out;
        }
        want = minifs_crc32(buf, MINIFS_BLOCK_SIZE - 4);
        if (want != js->checksum) {
            kprintf("minifs: journal super checksum bad, discarding log\n");
            journal_save_super(MINIFS_JSTATE_CLEAN);
            journal_load_super();
            goto out;
        }
        if (js->count > MINIFS_JOURNAL_MAX_ENTRIES) {
            kprintf("minifs: journal count %u out of range, discarding log\n",
                    js->count);
            journal_save_super(MINIFS_JSTATE_CLEAN);
            journal_load_super();
            goto out;
        }
        count = js->count;
        kprintf("minifs: recovering journal (%u entries)\n", count);
    }

    for (i = 0; i < count; i++) {
        unsigned int slot = i % slots_per_block;
        unsigned int blk = 1 + (i / slots_per_block);
        MiniFSJournalEntry e;
        unsigned int want;
        if (blk >= journal_blocks || data_base + i >= journal_start + journal_blocks) {
            skipped++;
            continue;
        }
        block_read(journal_start + blk, ebuf);
        kmemcpy(&e, ebuf + slot * sizeof(MiniFSJournalEntry), sizeof(MiniFSJournalEntry));
        want = minifs_crc32((unsigned char *)&e, sizeof(MiniFSJournalEntry) - 4);
        if (want != e.checksum) {
            skipped++;
            continue;
        }
        if (e.num_blocks != 1 || e.affected_blocks[0] >= fs_sb.total_blocks) {
            skipped++;
            continue;
        }
        if (e.affected_blocks[0] >= journal_start &&
            e.affected_blocks[0] < journal_start + journal_blocks) {
            skipped++;
            continue;
        }

        /* Restore the original block content */
        block_read(data_base + i, orig);
        block_write(e.affected_blocks[0], orig);
        applied++;
    }

    journal_save_super(MINIFS_JSTATE_CLEAN);
    journal_load_super();
    kprintf("minifs: journal recovery complete (%u applied, %u skipped)\n",
            applied, skipped);
out:
    blk_free(orig);
    blk_free(ebuf);
    blk_free(buf);
}

/* ---- Path resolution ---- */

static int fs_namecmp(const char *a, unsigned char alen, const char *b) {
    unsigned int blen = (unsigned int)kstrlen(b);
    if (alen != blen) return 1;
    unsigned int i;
    for (i = 0; i < alen; i++)
        if (a[i] != b[i]) return 1;
    return 0;
}

int minifs_dir_lookup(int dir_ino, const char *name) {
    MiniFSInode dir;
    unsigned int total_blocks, b;
    unsigned char *buf = blk_new();
    int rc = -1;
    if (!buf) return -1;
    if (fs_read_inode((unsigned int)dir_ino, &dir) < 0) goto out;
    if (!(dir.mode & MINIFS_S_IFDIR)) goto out;
    total_blocks = (dir.size + MINIFS_BLOCK_SIZE - 1) / MINIFS_BLOCK_SIZE;
    for (b = 0; b < total_blocks; b++) {
        unsigned int phys;
        unsigned int off;
        if (minifs_inode_get_block(&dir, b, &phys) < 0 || phys == 0) continue;
        if (block_read(phys, buf) < 0) continue;
        off = 0;
        while (off < MINIFS_BLOCK_SIZE) {
            MiniFSDirEntry *de = (MiniFSDirEntry *)(buf + off);
            if (de->rec_len == 0) break;
            if (de->inode != 0 && fs_namecmp(DE_NAME(de), de->name_len, name) == 0) {
                rc = (int)de->inode;
                goto out;
            }
            off += de->rec_len;
        }
    }
out:
    blk_free(buf);
    return rc;
}

int minifs_dir_add_entry(int dir_ino, const char *name, int child_ino,
                          unsigned char type) {
    MiniFSInode dir;
    unsigned int namelen = (unsigned int)kstrlen(name);
    unsigned int entry_len = roundup4(MINIFS_DIR_ENTRY_HDR_SIZE + namelen);
    unsigned int total_blocks, b;
    unsigned char *buf = blk_new();
    int rc = -1;
    if (!buf) return -1;
    if (fs_read_inode((unsigned int)dir_ino, &dir) < 0) goto out;
    if (!(dir.mode & MINIFS_S_IFDIR)) goto out;

    total_blocks = (dir.size + MINIFS_BLOCK_SIZE - 1) / MINIFS_BLOCK_SIZE;
    for (b = 0; b < total_blocks; b++) {
        unsigned int phys;
        unsigned int off;
        if (minifs_inode_get_block(&dir, b, &phys) < 0 || phys == 0) continue;
        if (block_read(phys, buf) < 0) continue;
        off = 0;
        while (off < MINIFS_BLOCK_SIZE) {
            MiniFSDirEntry *de = (MiniFSDirEntry *)(buf + off);
            if (de->rec_len == 0) break;
            if (de->inode == 0 && de->rec_len >= entry_len) {
                de->inode = (unsigned int)child_ino;
                de->name_len = (unsigned char)namelen;
                de->file_type = type;
                kmemcpy(DE_NAME_W(de), name, namelen);
                unsigned int extra = de->rec_len - entry_len;
                de->rec_len = (unsigned short)entry_len;
                if (extra >= sizeof(MiniFSDirEntry)) {
                    MiniFSDirEntry *next = (MiniFSDirEntry *)((char *)de + entry_len);
                    next->inode = 0;
                    next->rec_len = (unsigned short)extra;
                    next->name_len = 0;
                    next->file_type = 0;
                }
                minifs_journal_touch(phys);
                rc = block_write(phys, buf);
                goto out;
            }
            off += de->rec_len;
        }
    }

    if (dir.size == 0) {
        int nb = minifs_inode_alloc_block(&dir, 0);
        if (nb < 0) goto out;
        dir.size = MINIFS_BLOCK_SIZE;
        if (fs_write_inode((unsigned int)dir_ino, &dir) < 0) goto out;
        kmemset(buf, 0, MINIFS_BLOCK_SIZE);
        MiniFSDirEntry *de = (MiniFSDirEntry *)buf;
        de->inode = (unsigned int)child_ino;
        de->name_len = (unsigned char)namelen;
        de->file_type = type;
        de->rec_len = (unsigned short)MINIFS_BLOCK_SIZE;
        kmemcpy(DE_NAME_W(de), name, namelen);
        rc = block_write((unsigned int)nb, buf);
        goto out;
    }

    unsigned int last_b = total_blocks - 1;
    unsigned int last_phys;
    if (minifs_inode_get_block(&dir, last_b, &last_phys) < 0) goto out;
    if (block_read(last_phys, buf) < 0) goto out;
    unsigned int off = 0;
    MiniFSDirEntry *last_de = 0;
    while (off < MINIFS_BLOCK_SIZE) {
        MiniFSDirEntry *de = (MiniFSDirEntry *)(buf + off);
        if (de->rec_len == 0) break;
        last_de = de;
        off += de->rec_len;
    }
    if (last_de) {
        /* Tail append: last_de is the final record in the block, so free
         * space is everything past it, BLOCK - (O + tail), where tail is
         * last_de shrunk to its own minimum. The old formula added
         * (tail - rec_len) to a rounded remainder, which collapses to the
         * padding bytes and both starves appends (spurious new blocks)
         * and, when it did fit, stamped ne->rec_len from the previous
         * name length instead of the block remainder (the saves/
         * minicraft.map entry landed with rec 16 for a 13-char name,
         * overlapping the next header). A last record shorter than its
         * own minimum is a corrupt chain: fail closed, never overlap. */
        unsigned long last_off = (unsigned long)last_de - (unsigned long)buf;
        if (last_de->inode != 0) {
            unsigned int tail = roundup4(MINIFS_DIR_ENTRY_HDR_SIZE + last_de->name_len);
            unsigned int new_off;
            if (last_de->rec_len < tail)
                goto out;
            if (tail > MINIFS_BLOCK_SIZE - last_off)
                goto out;
            new_off = (unsigned int)last_off + tail;
            if (MINIFS_BLOCK_SIZE - new_off >= entry_len) {
                last_de->rec_len = (unsigned short)tail;
                MiniFSDirEntry *ne = (MiniFSDirEntry *)((char *)last_de + tail);
                ne->inode = (unsigned int)child_ino;
                ne->name_len = (unsigned char)namelen;
                ne->file_type = type;
                ne->rec_len = (unsigned short)(MINIFS_BLOCK_SIZE - new_off);
                kmemcpy(DE_NAME_W(ne), name, namelen);
                minifs_journal_touch(last_phys);
                rc = block_write(last_phys, buf);
                goto out;
            }
        } else {
            /* Free tail slot: reuse it in place only when the new name
             * fits inside its own record. The old code checked free space
             * past the slot instead, so a 13-char name landed in a
             * 16-byte slot and bled 5 bytes into the next header. */
            if (last_de->rec_len >= entry_len) {
                last_de->inode = (unsigned int)child_ino;
                last_de->name_len = (unsigned char)namelen;
                last_de->file_type = type;
                kmemcpy(DE_NAME_W(last_de), name, namelen);
                minifs_journal_touch(last_phys);
                rc = block_write(last_phys, buf);
                goto out;
            }
        }
    }

    int nb = minifs_inode_alloc_block(&dir, total_blocks);
    if (nb < 0) goto out;
    dir.size += MINIFS_BLOCK_SIZE;
    if (fs_write_inode((unsigned int)dir_ino, &dir) < 0) goto out;
    kmemset(buf, 0, MINIFS_BLOCK_SIZE);
    MiniFSDirEntry *nde = (MiniFSDirEntry *)buf;
    nde->inode = (unsigned int)child_ino;
    nde->name_len = (unsigned char)namelen;
    nde->file_type = type;
    nde->rec_len = (unsigned short)MINIFS_BLOCK_SIZE;
    kmemcpy(DE_NAME_W(nde), name, namelen);
    rc = block_write((unsigned int)nb, buf);
out:
    blk_free(buf);
    return rc;
}

int minifs_dir_remove_entry(int dir_ino, const char *name) {
    MiniFSInode dir;
    unsigned int total_blocks, b;
    unsigned char *buf = blk_new();
    int rc = -1;
    if (!buf) return -1;
    if (fs_read_inode((unsigned int)dir_ino, &dir) < 0) goto out;
    total_blocks = (dir.size + MINIFS_BLOCK_SIZE - 1) / MINIFS_BLOCK_SIZE;
    for (b = 0; b < total_blocks; b++) {
        unsigned int phys;
        unsigned int off;
        if (minifs_inode_get_block(&dir, b, &phys) < 0 || phys == 0) continue;
        if (block_read(phys, buf) < 0) continue;
        off = 0;
        while (off < MINIFS_BLOCK_SIZE) {
            MiniFSDirEntry *de = (MiniFSDirEntry *)(buf + off);
            if (de->rec_len == 0) break;
            if (de->inode != 0 && fs_namecmp(DE_NAME(de), de->name_len, name) == 0) {
                de->inode = 0;
                minifs_journal_touch(phys);
                rc = block_write(phys, buf);
                goto out;
            }
            off += de->rec_len;
        }
    }
out:
    blk_free(buf);
    return rc;
}

int minifs_dir_read(int dir_ino, int index, MiniFSDirEntry *out, char *name_out) {
    MiniFSInode dir;
    unsigned int total_blocks, b;
    int count = 0;
    unsigned char *buf = blk_new();
    int rc = -1;
    if (!buf) return -1;
    if (fs_read_inode((unsigned int)dir_ino, &dir) < 0) goto out;
    if (!(dir.mode & MINIFS_S_IFDIR)) goto out;
    total_blocks = (dir.size + MINIFS_BLOCK_SIZE - 1) / MINIFS_BLOCK_SIZE;
    for (b = 0; b < total_blocks; b++) {
        unsigned int phys;
        unsigned int off;
        if (minifs_inode_get_block(&dir, b, &phys) < 0 || phys == 0) continue;
        if (block_read(phys, buf) < 0) continue;
        off = 0;
        while (off < MINIFS_BLOCK_SIZE) {
            MiniFSDirEntry *de = (MiniFSDirEntry *)(buf + off);
            if (de->rec_len == 0) break;
            /* A name longer than every caller buffer would smash the
             * 64-byte name_out all six callers pass, and a lying
             * name_len could read past the block: skip such entries
             * (resolved paths cap leaves at 63, so nothing reachable
             * is hidden; exact lookup still finds them). */
            if (de->name_len >= RAMDISK_FNAME_LEN ||
                off + MINIFS_DIR_ENTRY_HDR_SIZE + de->name_len >
                MINIFS_BLOCK_SIZE) {
                off += de->rec_len;
                continue;
            }
            if (de->inode != 0) {
                if (count == index) {
                    kmemcpy(out, de, sizeof(MiniFSDirEntry));
                    kmemcpy(name_out, DE_NAME(de), de->name_len);
                    name_out[de->name_len] = 0;
                    rc = 0;
                    goto out;
                }
                count++;
            }
            off += de->rec_len;
        }
    }
out:
    blk_free(buf);
    return rc;
}

/* ---- Resolve a path to an inode number ---- */

int minifs_resolve_path(const char *path) {
    int ino = MINIFS_ROOT_INODE;
    const char *p = path;
    char namebuf[MINIFS_MAX_FILENAME + 1];

    if (*p == '/') p++;
    if (*p == 0) return MINIFS_ROOT_INODE;

    while (*p) {
        const char *start = p;
        while (*p && *p != '/') p++;
        unsigned int len = (unsigned int)(p - start);
        if (len == 0 || (len == 1 && start[0] == '.')) {
            if (*p) p++;
            continue;
        }
        if (len == 2 && start[0] == '.' && start[1] == '.') {
            /* stay at root for simplicity */
            if (*p) p++;
            continue;
        }
        if (len > MINIFS_MAX_FILENAME) return -1;
        kmemcpy(namebuf, start, len);
        namebuf[len] = 0;
        ino = minifs_dir_lookup(ino, namebuf);
        if (ino < 0) return -1;
        if (*p) p++;
    }
    return ino;
}

/* ---- Ownership and permission checks ----
 *
 * Every path operation asks the same question: may the caller touch this
 * inode, or add entries to this directory? The answer is perm_check
 * (headers/perm.h) with the caller's filesystem ids, as docs/spec/users.md
 * specifies. The sticky bit additionally restricts deletion inside shared
 * directories: only the file owner, the directory owner or root may
 * remove an entry. */
static uint32_t fs_uid(void) { return procs[current_pid].cred.fsuid; }
static uint32_t fs_gid(void) { return procs[current_pid].cred.fsgid; }
static int fs_root(void) { return procs[current_pid].cred.euid == 0; }

static int fs_access(const MiniFSInode *in, int want) {
    cred_t c = procs[current_pid].cred;
    return perm_check_groups(in->mode, in->uid, in->gid, fs_uid(), fs_gid(),
                             c.groups, c.ngroups, want);
}

static int fs_dir_perm(int pin, const MiniFSInode *child, int want) {
    MiniFSInode dir;
    if (pin < 0) return -1;
    if (fs_read_inode((unsigned int)pin, &dir) < 0) return -1;
    if (fs_access(&dir, want) < 0) return -1;
    if ((dir.mode & MINIFS_S_ISVTX) && !fs_root() &&
        fs_uid() != dir.uid && (!child || fs_uid() != child->uid))
        return -1;
    return 0;
}

static int fs_path_parent(const char *path, int *pin, char *name) {
    char parent[RAMDISK_FNAME_LEN];
    if (minifs_split_parent(path, parent, name) < 0) return -1;
    *pin = parent[0] ? minifs_resolve_path(parent) : MINIFS_ROOT_INODE;
    return *pin < 0 ? -1 : 0;
}

/* ---- File operations ---- */

int minifs_create(const char *path, unsigned short mode) {
    char parent_buf[RAMDISK_FNAME_LEN];
    char *name_start;
    int parent_ino, child_ino;
    MiniFSInode inode;

    kstrncpy(parent_buf, path, RAMDISK_FNAME_LEN - 1);
    parent_buf[RAMDISK_FNAME_LEN - 1] = 0;

    name_start = parent_buf;
    {   char *slash = kstrchr(parent_buf, '/');
        while (slash) { name_start = slash + 1; slash = kstrchr(slash + 1, '/'); }
    }

    char child_name[MINIFS_MAX_FILENAME + 1];
    kstrncpy(child_name, name_start, MINIFS_MAX_FILENAME);
    child_name[MINIFS_MAX_FILENAME] = 0;

    if (name_start > parent_buf) {
        parent_buf[name_start - parent_buf - 1] = 0;
        parent_ino = minifs_resolve_path(parent_buf);
    } else {
        parent_ino = MINIFS_ROOT_INODE;
    }
    if (parent_ino < 0) return -1;
    if (fs_dir_perm(parent_ino, 0, PERM_W | PERM_X) < 0) return -1;

    child_ino = minifs_alloc_inode();
    if (child_ino < 0) return -1;

    kmemset(&inode, 0, sizeof(MiniFSInode));
    inode.mode = MINIFS_S_IFREG | (mode & 0777 & ~procs[current_pid].umask);
    inode.link_count = 1;
    inode.size = 0;
    inode.uid = fs_uid();
    inode.gid = fs_gid();

    /* Transaction: DIRTY barrier first, then mutations (each auto-touch
     * snapshots its old block), then CLEAN; errors undo via abort. */
    minifs_journal_begin(0);
    minifs_journal_commit(0);

    if (fs_write_inode((unsigned int)child_ino, &inode) < 0) {
        minifs_journal_abort();
        minifs_free_inode(child_ino);
        return -1;
    }
    if (minifs_dir_add_entry(parent_ino, child_name, child_ino, MINIFS_FT_FILE) < 0) {
        minifs_journal_abort();
        minifs_free_inode(child_ino);
        return -1;
    }
    minifs_journal_clear();
    return child_ino;
}

int minifs_mkdir(const char *path, unsigned short mode) {
    char parent_buf[RAMDISK_FNAME_LEN];
    char *name_start;
    int parent_ino, child_ino;
    MiniFSInode inode;

    kstrncpy(parent_buf, path, RAMDISK_FNAME_LEN - 1);
    parent_buf[RAMDISK_FNAME_LEN - 1] = 0;

    name_start = parent_buf;
    {   char *slash = kstrchr(parent_buf, '/');
        while (slash) { name_start = slash + 1; slash = kstrchr(slash + 1, '/'); }
    }

    char child_name[MINIFS_MAX_FILENAME + 1];
    kstrncpy(child_name, name_start, MINIFS_MAX_FILENAME);
    child_name[MINIFS_MAX_FILENAME] = 0;

    if (name_start > parent_buf) {
        parent_buf[name_start - parent_buf - 1] = 0;
        parent_ino = minifs_resolve_path(parent_buf);
    } else {
        parent_ino = MINIFS_ROOT_INODE;
    }
    if (parent_ino < 0) return -1;
    if (fs_dir_perm(parent_ino, 0, PERM_W | PERM_X) < 0) return -1;

    child_ino = minifs_alloc_inode();
    if (child_ino < 0) return -1;

    kmemset(&inode, 0, sizeof(MiniFSInode));
    inode.mode = MINIFS_S_IFDIR | (mode & 0777 & ~procs[current_pid].umask);
    inode.link_count = 2;
    inode.size = 0;
    inode.uid = fs_uid();
    inode.gid = fs_gid();
    minifs_journal_begin(0);
    minifs_journal_commit(0);
    if (fs_write_inode((unsigned int)child_ino, &inode) < 0) {
        minifs_journal_abort();
        minifs_free_inode(child_ino);
        return -1;
    }
    if (minifs_dir_add_entry(parent_ino, child_name, child_ino, MINIFS_FT_DIR) < 0) {
        minifs_journal_abort();
        minifs_free_inode(child_ino);
        return -1;
    }
    minifs_journal_clear();
    return child_ino;
}

int minifs_unlink(const char *path) {
    int ino = minifs_resolve_path(path);
    MiniFSInode inode;
    int pin;
    char pname[MINIFS_MAX_FILENAME + 1];
    if (ino < 0) return -1;
    if (fs_read_inode((unsigned int)ino, &inode) < 0) return -1;
    if (inode.mode & MINIFS_S_IFDIR) return -1;
    if (fs_path_parent(path, &pin, pname) < 0) return -1;
    if (fs_dir_perm(pin, &inode, PERM_W | PERM_X) < 0) return -1;
    minifs_journal_begin(0);
    minifs_journal_commit(0);
    fs_inode_free_all_blocks(&inode);
    inode.mode = 0;
    inode.size = 0;
    inode.link_count = 0;
    fs_write_inode((unsigned int)ino, &inode);
    minifs_free_inode(ino);
    pcache_invalidate_ino(ino);
    content_changed(ino);

    char parent_buf[RAMDISK_FNAME_LEN];
    char *name_start;
    kstrncpy(parent_buf, path, RAMDISK_FNAME_LEN - 1);
    parent_buf[RAMDISK_FNAME_LEN - 1] = 0;
    name_start = parent_buf;
    {   char *slash = kstrchr(parent_buf, '/');
        while (slash) { name_start = slash + 1; slash = kstrchr(slash + 1, '/'); }
    }
    char child_name[MINIFS_MAX_FILENAME + 1];
    kstrncpy(child_name, name_start, MINIFS_MAX_FILENAME);
    child_name[MINIFS_MAX_FILENAME] = 0;
    int parent_ino;
    if (name_start > parent_buf) {
        parent_buf[name_start - parent_buf - 1] = 0;
        parent_ino = minifs_resolve_path(parent_buf);
    } else {
        parent_ino = MINIFS_ROOT_INODE;
    }
    if (parent_ino >= 0)
        minifs_dir_remove_entry(parent_ino, child_name);
    minifs_journal_clear();
    return 0;
}

/* Split a resolved path into its parent directory path ("" for root) and
 * its leaf name. Single copy for minifs_rename; create/mkdir/unlink keep
 * their inline splits untouched. */
static int minifs_split_parent(const char *path, char *parent_out,
                               char *name_out) {
    char tmp[RAMDISK_FNAME_LEN];
    char *name_start;
    kstrncpy(tmp, path, RAMDISK_FNAME_LEN - 1);
    tmp[RAMDISK_FNAME_LEN - 1] = 0;
    name_start = tmp;
    {
        char *slash = kstrchr(tmp, '/');
        while (slash) { name_start = slash + 1; slash = kstrchr(slash + 1, '/'); }
    }
    kstrncpy(name_out, name_start, MINIFS_MAX_FILENAME);
    name_out[MINIFS_MAX_FILENAME] = 0;
    if (!name_out[0]) return -1;
    if (name_start > tmp) {
        unsigned plen = (unsigned)(name_start - tmp - 1);
        if (plen >= RAMDISK_FNAME_LEN) return -1;
        kmemcpy(parent_out, tmp, plen);
        parent_out[plen] = 0;
    } else {
        parent_out[0] = 0;
    }
    return 0;
}

/* An entry removal only clears the record in place, so a directory's
 * size never shrinks. Emptiness must therefore be decided by scanning
 * for a live inode; trusting size kept every directory that ever held a
 * file non-empty and broke nested shutil.rmtree. */
static int minifs_dir_is_empty(int dir_ino) {
    MiniFSInode dir;
    unsigned int total_blocks, b;
    unsigned char *buf;
    if (fs_read_inode((unsigned int)dir_ino, &dir) < 0) return 0;
    if (!(dir.mode & MINIFS_S_IFDIR)) return 0;
    buf = blk_new();
    if (!buf) return 0;
    total_blocks = (dir.size + MINIFS_BLOCK_SIZE - 1) / MINIFS_BLOCK_SIZE;
    for (b = 0; b < total_blocks; b++) {
        unsigned int phys, off;
        int empty = 1;
        if (minifs_inode_get_block(&dir, b, &phys) < 0 || phys == 0) continue;
        if (block_read(phys, buf) < 0) { blk_free(buf); return 0; }
        off = 0;
        while (off < MINIFS_BLOCK_SIZE) {
            MiniFSDirEntry *de = (MiniFSDirEntry *)(buf + off);
            if (de->rec_len == 0) break;
            if (de->inode != 0) { empty = 0; break; }
            off += de->rec_len;
        }
        if (!empty) { blk_free(buf); return 0; }
    }
    blk_free(buf);
    return 1;
}

int minifs_rename(const char *oldpath, const char *newpath) {
    char old_parent[RAMDISK_FNAME_LEN], new_parent[RAMDISK_FNAME_LEN];
    char old_name[MINIFS_MAX_FILENAME + 1], new_name[MINIFS_MAX_FILENAME + 1];
    int old_pin, new_pin, child;
    MiniFSInode st;
    if (!oldpath || !newpath) return -1;
    if (kstrcmp(oldpath, newpath) == 0) return 0;
    if (minifs_split_parent(oldpath, old_parent, old_name) < 0) return -1;
    if (minifs_split_parent(newpath, new_parent, new_name) < 0) return -1;
    old_pin = old_parent[0] ? minifs_resolve_path(old_parent) : MINIFS_ROOT_INODE;
    new_pin = new_parent[0] ? minifs_resolve_path(new_parent) : MINIFS_ROOT_INODE;
    if (old_pin < 0 || new_pin < 0) return -1;
    child = minifs_dir_lookup(old_pin, old_name);
    if (child < 0) return -1;
    if (fs_read_inode((unsigned)child, &st) < 0) return -1;
    if (fs_dir_perm(old_pin, &st, PERM_W | PERM_X) < 0) return -1;
    if (fs_dir_perm(new_pin, 0, PERM_W | PERM_X) < 0) return -1;
    {
        int dst = minifs_dir_lookup(new_pin, new_name);
        if (dst == child) return 0;
        if (dst >= 0) {
            MiniFSInode dst_st;
            if (fs_read_inode((unsigned)dst, &dst_st) < 0) return -1;
            if ((st.mode & MINIFS_S_IFDIR) != (dst_st.mode & MINIFS_S_IFDIR))
                return (st.mode & MINIFS_S_IFDIR) ? -20 : -21;
            if (st.mode & MINIFS_S_IFDIR) {
                if (!minifs_dir_is_empty(dst)) return -39;
                if (minifs_rmdir(newpath) < 0) return -39;
            } else {
                if (minifs_unlink(newpath) < 0) return -1;
            }
        }
    }
    minifs_journal_begin(0);
    minifs_journal_commit(0);
    if (minifs_dir_remove_entry(old_pin, old_name) < 0) {
        minifs_journal_abort();
        return -1;
    }
    if (minifs_dir_add_entry(new_pin, new_name, child,
                             (st.mode & MINIFS_S_IFDIR) ? MINIFS_FT_DIR
                                                        : MINIFS_FT_FILE) < 0) {
        minifs_dir_add_entry(old_pin, old_name, child,
                             (st.mode & MINIFS_S_IFDIR) ? MINIFS_FT_DIR
                                                        : MINIFS_FT_FILE);
        minifs_journal_abort();
        return -1;
    }
    minifs_journal_clear();
    return 0;
}

int minifs_rmdir(const char *path) {
    int ino = minifs_resolve_path(path);
    MiniFSInode inode;
    int pin;
    char pname[MINIFS_MAX_FILENAME + 1];
    if (ino < 0) return -1;
    if (ino == MINIFS_ROOT_INODE) return -1;
    if (fs_read_inode((unsigned int)ino, &inode) < 0) return -1;
    if (!(inode.mode & MINIFS_S_IFDIR)) return -1;
    if (fs_path_parent(path, &pin, pname) < 0) return -1;
    if (fs_dir_perm(pin, &inode, PERM_W | PERM_X) < 0) return -1;
    if (!minifs_dir_is_empty(ino)) return -1;
    minifs_journal_begin(0);
    minifs_journal_commit(0);
    fs_inode_free_all_blocks(&inode);
    inode.mode = 0;
    inode.size = 0;
    inode.link_count = 0;
    fs_write_inode((unsigned int)ino, &inode);
    minifs_free_inode(ino);

    char parent_buf[RAMDISK_FNAME_LEN];
    char *name_start;
    kstrncpy(parent_buf, path, RAMDISK_FNAME_LEN - 1);
    parent_buf[RAMDISK_FNAME_LEN - 1] = 0;
    name_start = parent_buf;
    {   char *slash = kstrchr(parent_buf, '/');
        while (slash) { name_start = slash + 1; slash = kstrchr(slash + 1, '/'); }
    }
    char child_name[MINIFS_MAX_FILENAME + 1];
    kstrncpy(child_name, name_start, MINIFS_MAX_FILENAME);
    child_name[MINIFS_MAX_FILENAME] = 0;
    int parent_ino;
    if (name_start > parent_buf) {
        parent_buf[name_start - parent_buf - 1] = 0;
        parent_ino = minifs_resolve_path(parent_buf);
    } else {
        parent_ino = MINIFS_ROOT_INODE;
    }
    if (parent_ino >= 0)
        minifs_dir_remove_entry(parent_ino, child_name);
    minifs_journal_clear();
    return 0;
}

/** Docstring: Blocks one streaming read moves per device command. */
#define MINIFS_RUN_BLOCKS 8u

/** Docstring: Whole physically contiguous blocks starting at logblk, at
 * most max of them. Returns the count and the first physical block, 0 for a
 * hole or a mapping error (the caller's block path answers those). */
static unsigned int minifs_run_length(MiniFSInode *inode, unsigned int logblk,
                                      unsigned int max, unsigned int *first) {
    unsigned int n = 0, phys;
    if (max > MINIFS_RUN_BLOCKS) max = MINIFS_RUN_BLOCKS;
    while (n < max) {
        if (minifs_inode_get_block(inode, logblk + n, &phys) < 0 || phys == 0) break;
        if (n == 0) *first = phys;
        else if (phys != *first + n) break;
        n++;
    }
    return n;
}

/** Docstring: Stream whole contiguous blocks through a heap bounce buffer
 * (dst may be user memory, which no device may address). Advances *done and
 * stops at the first block that needs the careful path; returns -1 on a
 * device error. */
static int minifs_read_runs(MiniFSInode *inode, unsigned char *dst,
                            unsigned int offset, unsigned int len,
                            unsigned int *done, unsigned char *run) {
    while (((offset + *done) % MINIFS_BLOCK_SIZE) == 0 &&
           len - *done >= 2u * MINIFS_BLOCK_SIZE) {
        unsigned int first = 0;
        unsigned int n = minifs_run_length(inode, (offset + *done) / MINIFS_BLOCK_SIZE,
                                           (len - *done) / MINIFS_BLOCK_SIZE, &first);
        if (n < 2) break;
        if (block_read_multi(first, n, run) < 0) return -1;
        kmemcpy(dst + *done, run, n * MINIFS_BLOCK_SIZE);
        *done += n * MINIFS_BLOCK_SIZE;
    }
    return 0;
}

int minifs_read(int inode_num, void *buf, unsigned int offset, unsigned int len) {
    unsigned char *run = 0;
    MiniFSInode inode;
    unsigned char *dst = (unsigned char *)buf;
    unsigned char *blkbuf = blk_new();
    int rc = -1;
    if (!blkbuf) return -1;
    if (fs_read_inode((unsigned int)inode_num, &inode) < 0) goto out;

    /* If file is compressed, read compressed data, decompress, then extract */
    if (inode.flags & MINIFS_INODE_COMPRESSED) {
        unsigned int clen = inode.size;
        unsigned char *cbuf = (unsigned char *)kmalloc(clen);
        if (!cbuf) goto out;
        unsigned int done = 0;
        while (done < clen) {
            unsigned int logblk = done / MINIFS_BLOCK_SIZE;
            unsigned int blkoff = done % MINIFS_BLOCK_SIZE;
            unsigned int toread = clen - done;
            if (toread > MINIFS_BLOCK_SIZE - blkoff) toread = MINIFS_BLOCK_SIZE - blkoff;
            unsigned int phys;
            if (minifs_inode_get_block(&inode, logblk, &phys) < 0 || phys == 0) {
                kmemset(cbuf + done, 0, toread);
                done += toread;
                continue;
            }
            if (block_read(phys, blkbuf) < 0) { kfree(cbuf); goto out; }
            kmemcpy(cbuf + done, blkbuf + blkoff, toread);
            done += toread;
        }
        /* Decompress */
        unsigned int osize = *(unsigned int *)cbuf;
        unsigned char *obuf;
        unsigned int dsize;
        if (osize == 0 || osize > MINIFS_BLOCK_SIZE * 1024) { kfree(cbuf); goto out; }
        obuf = (unsigned char *)kmalloc(osize);
        if (!obuf) { kfree(cbuf); goto out; }
        dsize = minifs_decompress(cbuf, clen, obuf, osize);
        kfree(cbuf);
        if (dsize == 0) { kfree(obuf); goto out; }
        if (offset >= dsize) { kfree(obuf); rc = 0; goto out; }
        if (offset + len > dsize) len = dsize - offset;
        kmemcpy(dst, obuf + offset, len);
        kfree(obuf);
        rc = (int)len;
        goto out;
    }

    if (offset >= inode.size) { rc = 0; goto out; }
    if (len > inode.size - offset) len = inode.size - offset;
    unsigned int done = 0;
    if (len >= 2u * MINIFS_BLOCK_SIZE)
        run = (unsigned char *)kmalloc(MINIFS_RUN_BLOCKS * MINIFS_BLOCK_SIZE);
    while (done < len) {
        if (run && minifs_read_runs(&inode, dst, offset, len, &done, run) < 0) goto out;
        if (done >= len) break;
        unsigned int logblk = (offset + done) / MINIFS_BLOCK_SIZE;
        unsigned int blkoff = (offset + done) % MINIFS_BLOCK_SIZE;
        unsigned int toread = len - done;
        if (toread > MINIFS_BLOCK_SIZE - blkoff) toread = MINIFS_BLOCK_SIZE - blkoff;
        unsigned int phys;
        if (minifs_inode_get_block(&inode, logblk, &phys) < 0 || phys == 0) {
            kmemset(dst + done, 0, toread);
            done += toread;
            continue;
        }
        if (block_read(phys, blkbuf) < 0) goto out;
        kmemcpy(dst + done, blkbuf + blkoff, toread);
        done += toread;
    }
    rc = (int)done;
out:
    if (run) kfree(run);
    blk_free(blkbuf);
    return rc;
}

int minifs_write(int inode_num, const void *buf, unsigned int offset,
                 unsigned int len) {
    MiniFSInode inode;
    const unsigned char *src = (const unsigned char *)buf;
    /* Heap staging, never stack: this runs on 16 KB isolated kstacks
     * under ISR nesting, where two 4 KB locals plus frames overflow
     * into the neighbour slot and smash returns (ring-0 #UD). */
    unsigned char *blkbuf = (unsigned char *)kmalloc(MINIFS_BLOCK_SIZE);
    unsigned int done = 0;
    int rc;
    if (!blkbuf) return -1;
    if (fs_read_inode((unsigned int)inode_num, &inode) < 0) { kfree(blkbuf); return -1; }
    content_changed(inode_num);
    while (done < len) {
        unsigned int logblk = (offset + done) / MINIFS_BLOCK_SIZE;
        unsigned int blkoff = (offset + done) % MINIFS_BLOCK_SIZE;
        unsigned int towrite = len - done;
        if (towrite > MINIFS_BLOCK_SIZE - blkoff) towrite = MINIFS_BLOCK_SIZE - blkoff;
        unsigned int phys;
        if (minifs_inode_get_block(&inode, logblk, &phys) < 0 || phys == 0) {
            if (minifs_inode_alloc_block(&inode, logblk) < 0) { kfree(blkbuf); return -1; }
            if (minifs_inode_get_block(&inode, logblk, &phys) < 0) { kfree(blkbuf); return -1; }
            /* NOTE: do NOT re-read the inode here.  minifs_inode_alloc_block
             * records the fresh block only in the LOCAL inode struct; the
             * inode is persisted by the fs_write_inode at the end of this
             * function.  Reloading it from disk would reset direct[0] (and
             * every other freshly mapped block) to 0, so the data would be
             * written to a block the on-disk inode never references and the
             * file would read back as zeros -- the failure the MiniOS write
             * fallback hit on the lua/MicroPython in-OS test files. */
        }
        if (blkoff > 0 || towrite < MINIFS_BLOCK_SIZE) {
            if (block_read(phys, blkbuf) < 0) { kfree(blkbuf); return -1; }
            kmemcpy(blkbuf + blkoff, src + done, towrite);
            if (block_write(phys, blkbuf) < 0) { kfree(blkbuf); return -1; }
        } else {
            kmemcpy(blkbuf, src + done, MINIFS_BLOCK_SIZE);
            if (block_write(phys, blkbuf) < 0) { kfree(blkbuf); return -1; }
        }
        done += towrite;
    }
    if (offset + len > inode.size) {
        inode.size = offset + len;
    }
    inode.mtime = 0;
    fs_write_inode((unsigned int)inode_num, &inode);
    rc = (int)done;
    content_changed(inode_num);
    kfree(blkbuf);
    return rc;
}

/* Write a whole file, optionally compressing with LZ4.
 * Returns the number of bytes written (compressed size), or -1 on error. */
int minifs_write_compressed(int inode_num, const void *buf, unsigned int len) {
    MiniFSInode inode;
    if (fs_read_inode((unsigned int)inode_num, &inode) < 0) return -1;

    /* Truncate first */
    minifs_truncate((unsigned int)inode_num, 0);
    if (fs_read_inode((unsigned int)inode_num, &inode) < 0) return -1;

    /* Try compression for files > 64 bytes */
    if (len > 64) {
        unsigned int cap = len + (len / 255) + 16 + 4;
        unsigned char *cbuf = (unsigned char *)kmalloc(cap);
        if (cbuf) {
            unsigned int clen = minifs_compress(buf, len, cbuf, cap);
            if (clen > 0 && clen < len) {
                inode.flags |= MINIFS_INODE_COMPRESSED;
                fs_write_inode((unsigned int)inode_num, &inode);
                int ret = minifs_write(inode_num, cbuf, 0, clen);
                kfree(cbuf);
                if (ret < 0) return -1;
                if (fs_read_inode((unsigned int)inode_num, &inode) < 0) return -1;
                inode.size = clen;
                            fs_write_inode((unsigned int)inode_num, &inode);
                return (int)clen;
            }
            kfree(cbuf);
        }
    }

    /* Uncompressed path */
    inode.flags &= ~MINIFS_INODE_COMPRESSED;
    fs_write_inode((unsigned int)inode_num, &inode);
    return minifs_write(inode_num, buf, 0, len);
}

int minifs_truncate(int inode_num, unsigned int new_size) {
    MiniFSInode inode;
    if (fs_read_inode((unsigned int)inode_num, &inode) < 0) return -1;
    unsigned int old_blocks = (inode.size + MINIFS_BLOCK_SIZE - 1) / MINIFS_BLOCK_SIZE;
    unsigned int new_blocks = (new_size + MINIFS_BLOCK_SIZE - 1) / MINIFS_BLOCK_SIZE;
    unsigned int i;
    if (new_size < inode.size) {
        for (i = new_blocks; i < old_blocks && i < 10; i++) {
            if (inode.direct[i]) { minifs_free_block(inode.direct[i]); inode.direct[i] = 0; }
        }
    }
    inode.size = new_size;
    if (fs_write_inode((unsigned int)inode_num, &inode) < 0) return -1;
    pcache_invalidate_ino((int)inode_num);
    content_changed((int)inode_num);
    return 0;
}

int minifs_stat(int inode_num, MiniFSInode *out) {
    return fs_read_inode((unsigned int)inode_num, out);
}

int minifs_access(const char *path) {
    return minifs_resolve_path(path) >= 0 ? 0 : -1;
}

int minifs_access_ino(int inode_num, int want) {
    MiniFSInode in;
    if (fs_read_inode((unsigned int)inode_num, &in) < 0) return -1;
    return fs_access(&in, want);
}

int minifs_chmod_ino(int ino, unsigned short mode) {
    MiniFSInode in;
    if (ino < 0) return -1;
    if (fs_read_inode((unsigned int)ino, &in) < 0) return -1;
    if (!fs_root() && fs_uid() != in.uid) return -1;
    in.mode = (unsigned short)((in.mode & MINIFS_S_IFMT) |
                               (mode & MINIFS_PERM_MASK));
    return fs_write_inode((unsigned int)ino, &in);
}

int minifs_chown_ino(int ino, unsigned int uid, unsigned int gid) {
    MiniFSInode in;
    if (ino < 0) return -1;
    if (fs_read_inode((unsigned int)ino, &in) < 0) return -1;
    if (!fs_root()) return -1;
    if (uid != (unsigned int)-1) in.uid = uid;
    if (gid != (unsigned int)-1) in.gid = gid;
    return fs_write_inode((unsigned int)ino, &in);
}

/** Docstring: Set atime/mtime on one MiniFS inode (utimensat). Only the
 * owner or root may change timestamps; ctime follows the wall clock. */
int minifs_set_times(int ino, unsigned int atime, unsigned int mtime) {
    MiniFSInode in;
    if (ino < 0) return -1;
    if (fs_read_inode((unsigned int)ino, &in) < 0) return -1;
    if (!fs_root() && fs_uid() != in.uid) return -1;
    in.atime = atime;
    in.mtime = mtime;
    in.ctime = (unsigned int)(wall_us_now() / 1000000UL);
    if (fs_write_inode((unsigned int)ino, &in) < 0) return -1;
    content_changed(ino);
    return 0;
}

int minifs_chmod(const char *path, unsigned short mode) {
    return minifs_chmod_ino(minifs_resolve_path(path), mode);
}

int minifs_chown(const char *path, unsigned int uid, unsigned int gid) {
    return minifs_chown_ino(minifs_resolve_path(path), uid, gid);
}

/* ---- Init / mount / mkfs ---- */

void minifs_init(void) {
    fs_mounted = 0;
    fs_ibitmap = 0;
    fs_bbitmap = 0;
    fs_lba_start = 0;
    fs_next_txn = 1;
}

unsigned int minifs_get_lba_start(void) { return fs_lba_start; }
int minifs_is_mounted(void) { return fs_mounted; }

/* Boot-time exemption from the -Wframe-larger-than=2048 gate: mount and
 * mkfs run once on deep boot stacks, never on 16 KB proc slots, so their
 * single 4 KB probe scratch is safe and keeps heap pressure off the
 * early boot path. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wframe-larger-than="
int minifs_mount(void) {
    unsigned long total_sec = block_disk_sectors();
    unsigned int total_sectors = total_sec > 0xFFFFFFFFUL ?
        0xFFFFFFFFu : (unsigned int)total_sec;
    unsigned int fs_lba_raw;
    unsigned int ibm_blocks, bbm_blocks;
    unsigned int i;

    if (total_sectors == 0) return -1;

#ifdef KERNEL_SECTORS
    fs_lba_raw = 9 + KERNEL_SECTORS;
#else
    fs_lba_raw = 9;
    /* ramdisk_image_size() reads the absolute linker symbol by address
     * (see kernel.h); no pointer subtraction in C (undefined behaviour,
     * cppcheck subtractPointers). Production always defines
     * KERNEL_SECTORS; this is the fallback path only. */
    {   unsigned int ksize = (unsigned int)ramdisk_image_size();
        if (ksize == 0) ksize = 1;
        fs_lba_raw += (ksize + IDE_SECTOR_SIZE - 1) / IDE_SECTOR_SIZE;
    }
#endif

    fs_lba_start = (fs_lba_raw + 2047) & ~2047u;

    /* The KERNEL_SECTORS fast path is compiled into stage2 only; this
     * translation unit never sees it, and the ramdisk-size fallback above
     * underestimates the kernel image (ramdisk != kernel.bin), so a
     * computed LBA silently lands before the real partition. Probe the
     * disk for the superblock instead: try the computed guess first,
     * then every 2048-sector aligned candidate. The first magic + version
     * + block-size hit wins. */
    {
        MiniFSSuper probe;
        unsigned char blk[MINIFS_BLOCK_SIZE];
        unsigned int cand;
        int found = 0;
        unsigned int guess = fs_lba_start;
        if (guess + 8 <= total_sectors) {
            block_set_base(guess);
            if (block_read(0, blk) == 0) {
                kmemcpy(&probe, blk, sizeof(probe));
                if (probe.magic == MINIFS_MAGIC &&
                    probe.version == MINIFS_VERSION &&
                    probe.block_size == MINIFS_BLOCK_SIZE) {
                    fs_sb = probe;
                    fs_lba_start = guess;
                    found = 1;
                }
            }
        }
        for (cand = 2048; !found && cand + 8 <= total_sectors; cand += 2048) {
            if (cand == guess)
                continue;
            block_set_base(cand);
            if (block_read(0, blk) < 0)
                continue;
            kmemcpy(&probe, blk, sizeof(probe));
            if (probe.magic == MINIFS_MAGIC &&
                probe.version == MINIFS_VERSION &&
                probe.block_size == MINIFS_BLOCK_SIZE) {
                fs_sb = probe;
                fs_lba_start = cand;
                found = 1;
            }
        }
        if (!found) {
            kprintf("minifs: no valid filesystem, run mkfs first\n");
            return -1;
        }
    }

    unsigned int fs_sectors = total_sectors - fs_lba_start;
    if (fs_sectors < SECTORS_PER_BLOCK * 4) {
        kprintf("minifs: not enough space after kernel (%u sectors, start=%u)\n",
                fs_sectors, fs_lba_start);
        return -1;
    }

    kprintf("minifs: looking for superblock at LBA %u\n", fs_lba_start);
    block_set_base(fs_lba_start);
    /* fs_sb already holds the probed superblock; the self-check below
     * validates it. */
    /* Boot-time fsck-lite (boyscout fix for no-journaling corruption):
     * fail closed on an impossible superblock instead of mounting garbage
     * and corrupting further. The full checker stays host-side
     * (minifs_fsck.py); this is the in-guest gate. */
    if (fs_sb.version != MINIFS_VERSION ||
        fs_sb.block_size != MINIFS_BLOCK_SIZE ||
        fs_sb.total_blocks < 16 || fs_sb.total_blocks > (1u << 20) ||
        fs_sb.total_inodes == 0 || fs_sb.total_inodes > fs_sb.total_blocks * 64 ||
        fs_sb.free_blocks > fs_sb.total_blocks ||
        fs_sb.free_inodes > fs_sb.total_inodes ||
        fs_sb.root_inode != MINIFS_ROOT_INODE ||
        !(fs_sb.inode_bitmap_start < fs_sb.block_bitmap_start &&
          fs_sb.block_bitmap_start < fs_sb.inode_table_start &&
          fs_sb.inode_table_start < fs_sb.data_start &&
          fs_sb.data_start < fs_sb.total_blocks)) {
        kprintf("minifs: superblock failed self-check, refusing mount (run fsck on host)");
        return -1;
    }

    ibm_blocks = div_round_up(fs_sb.total_inodes, MINIFS_BLOCK_SIZE * 8);
    bbm_blocks = div_round_up(fs_sb.total_blocks, MINIFS_BLOCK_SIZE * 8);

    /* Defensive: clamp bbm_blocks so the bitmap does not overflow into the
     * inode table.  A mismatch between mkfs and the kernel (e.g. mkfs wrote
     * 1 bitmap block but the kernel calculates 2 for 65536 blocks) would
     * otherwise let minifs_sync overwrite inode table data. */
    if (fs_sb.inode_table_start > fs_sb.block_bitmap_start &&
        bbm_blocks > fs_sb.inode_table_start - fs_sb.block_bitmap_start) {
        kprintf("minifs: bbm_blocks %u overflows inode table, clamping to %u\n",
                bbm_blocks, fs_sb.inode_table_start - fs_sb.block_bitmap_start);
        bbm_blocks = fs_sb.inode_table_start - fs_sb.block_bitmap_start;
    }

    fs_ibitmap = (unsigned char *)kmalloc(ibm_blocks * MINIFS_BLOCK_SIZE);
    fs_bbitmap = (unsigned char *)kmalloc(bbm_blocks * MINIFS_BLOCK_SIZE);
    if (!fs_ibitmap || !fs_bbitmap) return -1;

    for (i = 0; i < ibm_blocks; i++)
        block_read(fs_sb.inode_bitmap_start + i,
                   fs_ibitmap + i * MINIFS_BLOCK_SIZE);
    for (i = 0; i < bbm_blocks; i++)
        block_read(fs_sb.block_bitmap_start + i,
                   fs_bbitmap + i * MINIFS_BLOCK_SIZE);

    fs_mounted = 1;

    /* Set up journal area at the end of the filesystem. The data area
     * must precede it and the area must fit: a short filesystem refuses
     * the mount instead of letting the journal overlap live data. */
    if (fs_sb.total_blocks < MINIFS_JOURNAL_BLOCKS + 16 ||
        fs_sb.data_start + 1 >= fs_sb.total_blocks - MINIFS_JOURNAL_BLOCKS) {
        kprintf("minifs: filesystem too small for journal area, refusing mount\n");
        return -1;
    }
    journal_start = fs_sb.total_blocks - MINIFS_JOURNAL_BLOCKS;
    journal_blocks = MINIFS_JOURNAL_BLOCKS;
    journal_load_super();
    minifs_journal_recover();

    kprintf("minifs: mounted, %u/%u blocks free, %u/%u inodes free\n",
            fs_sb.free_blocks, fs_sb.total_blocks,
            fs_sb.free_inodes, fs_sb.total_inodes);
    return 0;
}
#pragma GCC diagnostic pop

int minifs_sync(void) {
    if (!fs_mounted) return -1;
    unsigned int ibm_blocks = div_round_up(fs_sb.total_inodes, MINIFS_BLOCK_SIZE * 8);
    unsigned int bbm_blocks = div_round_up(fs_sb.total_blocks, MINIFS_BLOCK_SIZE * 8);
    unsigned int i;
    for (i = 0; i < ibm_blocks; i++)
        block_write(fs_sb.inode_bitmap_start + i,
                    fs_ibitmap + i * MINIFS_BLOCK_SIZE);
    for (i = 0; i < bbm_blocks; i++)
        block_write(fs_sb.block_bitmap_start + i,
                    fs_bbitmap + i * MINIFS_BLOCK_SIZE);
    fs_write_super();
    return 0;
}

MiniFSFile *minifs_file_open(int inode_num, int flags) {
    MiniFSInode inode;
    if (fs_read_inode((unsigned int)inode_num, &inode) < 0) return 0;
    MiniFSFile *f = (MiniFSFile *)kmalloc(sizeof(MiniFSFile));
    if (!f) return 0;
    f->inode_num = inode_num;
    f->pos = 0;
    f->flags = flags;
    f->inode_cache = (MiniFSInode *)kmalloc(sizeof(MiniFSInode));
    if (!f->inode_cache) { kfree(f); return 0; }
    kmemcpy(f->inode_cache, &inode, sizeof(MiniFSInode));
    return f;
}

int minifs_file_close(MiniFSFile *f) {
    if (!f) return 0;
    if (f->inode_cache) kfree(f->inode_cache);
    kfree(f);
    return 0;
}

unsigned int minifs_get_total_blocks(void) {
    return fs_sb.total_blocks;
}

/** Docstring: Filesystem usage snapshot for the mem builtin. */
void minifs_usage(unsigned int *free_b, unsigned int *total_b,
                  unsigned int *free_i, unsigned int *total_i) {
    if (free_b != 0) *free_b = fs_sb.free_blocks;
    if (total_b != 0) *total_b = fs_sb.total_blocks;
    if (free_i != 0) *free_i = fs_sb.free_inodes;
    if (total_i != 0) *total_i = fs_sb.total_inodes;
}
