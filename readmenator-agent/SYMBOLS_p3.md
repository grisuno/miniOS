# Symbols (page 3 of 28)
Previous: [SYMBOLS_p2.md](SYMBOLS_p2.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `fat_clus_ok` | function | `fs/fat32.c:224` | `static int fat_clus_ok(const fat_geo_t *g, unsigned c)` |
| `fat_dev_base` | function | `fs/fat32.c:192` | `long fat_dev_base(void)` |
| `fat_entry` | function | `fs/fat32.c:231` | `static int fat_entry(const fsimg_t *img, const fat_geo_t *g,                      unsigned clus, ...` |
| `fat_eoc` | function | `fs/fat32.c:248` | `static int fat_eoc(unsigned v)` |
| `fat_geo_t` | struct | `fs/fat32.c:51` | `` |
| `fat_img_open` | function | `fs/fat32.c:29` | `static int fat_img_open(const char *resolved, fsimg_t *img)` |
| `fat_ld16` | function | `fs/fat32.c:18` | `static unsigned fat_ld16(const unsigned char *p)` |
| `fat_ld32` | function | `fs/fat32.c:22` | `static unsigned fat_ld32(const unsigned char *p)` |
| `fat_match` | function | `fs/fat32.c:305` | `static int fat_match(const unsigned char *de, const char name8[8],                      const cha...` |
| `fat_mbr_is_fat` | function | `fs/fat32.c:120` | `static int fat_mbr_is_fat(unsigned char t)` |
| `fat_parse_bpb` | function | `fs/fat32.c:62` | `static int fat_parse_bpb(const fsimg_t *img, fat_geo_t *g)` |
| `fat_qword` | function | `fs/fat32.c:274` | `static int fat_qword(const char *q, unsigned qlen, char name8[8],                      char ext3[3])` |
| `fat_resolve` | function | `fs/fat32.c:321` | `static int fat_resolve(const fsimg_t *img, const fat_geo_t *g,                        const char ...` |
| `fat_seek` | function | `fs/fat32.c:556` | `static int fat_seek(const fat32_handle_t *h, unsigned long pos,                     unsigned *clu...` |
| `fat_views` | function | `fs/fat32.c:537` | `static void fat_views(const fat32_handle_t *h, fsimg_t *img,                       fat_geo_t *g)` |
| `fsimg_dev_read` | function | `fs/fsimg.c:72` | `static int fsimg_dev_read(const fsimg_t *img, unsigned long off,                           void *...` |
| `fsimg_open_dev` | function | `fs/fsimg.c:51` | `int fsimg_open_dev(unsigned long base_lba, unsigned long nsec,                    fsimg_t *img)` |
| `fsimg_open_file` | function | `fs/fsimg.c:15` | `int fsimg_open_file(const char *resolved, fsimg_t *img)` |
| `fsimg_read` | function | `fs/fsimg.c:96` | `int fsimg_read(const fsimg_t *img, unsigned long off, void *buf,                unsigned long len)` |
| `fsimg_split` | function | `fs/fsimg.c:112` | `int fsimg_split(const char *path, char *left, unsigned llen,                 char *right, unsigne...` |
| `directory` | function | `fs/kfile.c:379` | `* empty directory by a directory (-20/-21 for a kind mismatch, -39 for a  * non-empty directory)....` |
| `fs_drop` | function | `fs/kfile.c:70` | `static inline void fs_drop(irqflags_t flags)` |
| `fs_rename_on_minifs` | function | `fs/kfile.c:361` | `static int fs_rename_on_minifs(const char *dst)` |
| `fs_take` | function | `fs/kfile.c:66` | `static inline void fs_take(irqflags_t *flags)` |
| `kevent_create` | function | `fs/kfile.c:148` | `KFILE *kevent_create(unsigned long long initval, int semaphore)` |
| `kevent_read` | function | `fs/kfile.c:163` | `long kevent_read(KFILE *f, unsigned long long *out)` |
| `kevent_readable` | function | `fs/kfile.c:199` | `int kevent_readable(KFILE *f)` |
| `kevent_writable` | function | `fs/kfile.c:204` | `int kevent_writable(KFILE *f)` |
| `kfclose` | function | `fs/kfile.c:432` | `int kfclose(KFILE *f)` |
| `kfflush` | function | `fs/kfile.c:676` | `int kfflush(KFILE *f)` |
| `kfgetc` | function | `fs/kfile.c:477` | `int kfgetc(KFILE *f)` |
| `kfgets` | function | `fs/kfile.c:518` | `char *kfgets(char *buf, int size, KFILE *f)` |
| `kfile_corrupt` | function | `fs/kfile.c:33` | `static int kfile_corrupt(const KFILE *f)` |
| `kfile_stderr` | function | `fs/kfile.c:17` | `KFILE *kfile_stderr(void)` |
| `kfile_stdin` | function | `fs/kfile.c:15` | `KFILE *kfile_stdin(void)` |
| `kfile_stdout` | function | `fs/kfile.c:16` | `KFILE *kfile_stdout(void)` |
| `kfopen` | function | `fs/kfile.c:264` | `KFILE *kfopen(const char *path, const char *mode)` |
| `kfopen_dir` | function | `fs/kfile.c:243` | `KFILE *kfopen_dir(const char *resolved)` |
| `kfputc` | function | `fs/kfile.c:708` | `int kfputc(int c, KFILE *f)` |
| `kfputs` | function | `fs/kfile.c:702` | `int kfputs(const char *s, KFILE *f)` |
| `kfread` | function | `fs/kfile.c:539` | `unsigned long kfread(void *ptr, unsigned long size, unsigned long n, KFILE *f)` |
| `kfseek` | function | `fs/kfile.c:651` | `int kfseek(KFILE *f, long offset, int whence)` |
| `kftell` | function | `fs/kfile.c:672` | `long kftell(KFILE *f)` |
| `kfungetc` | function | `fs/kfile.c:532` | `int kfungetc(int c, KFILE *f)` |
| `kfwrite` | function | `fs/kfile.c:585` | `unsigned long kfwrite(const void *ptr, unsigned long size, unsigned long n, KFILE *f)` |
| `kpipe_grow` | function | `fs/kfile.c:216` | `static int kpipe_grow(pipe_ring_t *ring)` |
| `kpipe_is_write_end` | function | `fs/kfile.c:209` | `int kpipe_is_write_end(KFILE *f)` |
| `kpipe_pair` | function | `fs/kfile.c:78` | `int kpipe_pair(KFILE **rend_out, KFILE **wend_out)` |
| `kpipe_state` | function | `fs/kfile.c:130` | `int kpipe_state(KFILE *f, unsigned *avail, unsigned *space, int *wopen, int *ropen)` |
| `krewind` | function | `fs/kfile.c:713` | `void krewind(KFILE *f)` |
| `recovery` | function | `fs/kfile.c:28` | `* halts the machine with no recovery (the DOOM ABI-drift black screen),  * so every public KFILE ...` |
| `DE_NAME` | macro | `fs/minifs.c:13` | `#define DE_NAME(de)` |
| `DE_NAME_W` | macro | `fs/minifs.c:14` | `#define DE_NAME_W(de)` |
| `MINIFS_INODE_CRC_OFF` | macro | `fs/minifs.c:130` | `#define MINIFS_INODE_CRC_OFF` |
| `blk_free` | function | `fs/minifs.c:100` | `static void blk_free(unsigned char *b)` |
| `blk_new` | function | `fs/minifs.c:22` | `static unsigned char *blk_new(void);` |
| `blocks` | function | `fs/minifs.c:555` | `* blocks (self-protection);` |
| `bm_clear` | function | `fs/minifs.c:209` | `static void bm_clear(unsigned char *bm, unsigned int bit)` |
| `bm_set` | function | `fs/minifs.c:205` | `static void bm_set(unsigned char *bm, unsigned int bit)` |
| `bm_test` | function | `fs/minifs.c:201` | `static int bm_test(unsigned char *bm, unsigned int bit)` |
| `div_round_up` | function | `fs/minifs.c:83` | `static unsigned int div_round_up(unsigned int n, unsigned int d)` |
| `first` | function | `fs/minifs.c:556` | `* keep the first (oldest) snapshot. */ void minifs_journal_touch(unsigned int phys)` |
| `fs_inode_check` | function | `fs/minifs.c:142` | `static int fs_inode_check(const MiniFSInode *in)` |
| `fs_inode_free_all_blocks` | function | `fs/minifs.c:364` | `static void fs_inode_free_all_blocks(MiniFSInode *inode)` |
| `fs_inode_set_block` | function | `fs/minifs.c:289` | `static int fs_inode_set_block(MiniFSInode *inode, unsigned int logblk,                           ...` |
| `fs_namecmp` | function | `fs/minifs.c:683` | `static int fs_namecmp(const char *a, unsigned char alen, const char *b)` |
| `fs_read_inode` | function | `fs/minifs.c:167` | `static int fs_read_inode(unsigned int num, MiniFSInode *out)` |
| `fs_write_inode` | function | `fs/minifs.c:179` | `static int fs_write_inode(unsigned int num, const MiniFSInode *in)` |
| `fs_write_super` | function | `fs/minifs.c:107` | `static int fs_write_super(void)` |
| `instead` | function | `fs/minifs.c:127` | `* kernel stored the same crc at offset 76 instead (byte order the old  * write path used), so a r...` |
| `journal_load_super` | function | `fs/minifs.c:446` | `static void journal_load_super(void)` |
| `journal_save_entries` | function | `fs/minifs.c:478` | `static void journal_save_entries(void)` |
| `journal_save_super` | function | `fs/minifs.c:464` | `static void journal_save_super(unsigned int state)` |
| `minifs_access` | function | `fs/minifs.c:1445` | `int minifs_access(const char *path)` |
| `minifs_alloc_block` | function | `fs/minifs.c:215` | `int minifs_alloc_block(void)` |
| `minifs_alloc_inode` | function | `fs/minifs.c:240` | `int minifs_alloc_inode(void)` |
| `minifs_compress` | function | `fs/minifs.c:35` | `unsigned int minifs_compress(const void *src, unsigned int src_len,                              ...` |
| `minifs_crc16` | function | `fs/minifs.c:57` | `static unsigned short minifs_crc16(const void *data, unsigned int len)` |
| `minifs_crc32` | function | `fs/minifs.c:69` | `static unsigned int minifs_crc32(const void *data, unsigned int len)` |
| `minifs_create` | function | `fs/minifs.c:974` | `int minifs_create(const char *path, unsigned short mode)` |
| `minifs_decompress` | function | `fs/minifs.c:46` | `unsigned int minifs_decompress(const void *src, unsigned int src_len,                            ...` |
| `minifs_dir_add_entry` | function | `fs/minifs.c:722` | `int minifs_dir_add_entry(int dir_ino, const char *name, int child_ino,                           ...` |
| `minifs_dir_is_empty` | function | `fs/minifs.c:1148` | `static int minifs_dir_is_empty(int dir_ino)` |
| `minifs_dir_lookup` | function | `fs/minifs.c:692` | `int minifs_dir_lookup(int dir_ino, const char *name)` |
| `minifs_dir_read` | function | `fs/minifs.c:891` | `int minifs_dir_read(int dir_ino, int index, MiniFSDirEntry *out, char *name_out)` |
| `minifs_dir_remove_entry` | function | `fs/minifs.c:860` | `int minifs_dir_remove_entry(int dir_ino, const char *name)` |
| `minifs_file_close` | function | `fs/minifs.c:1647` | `int minifs_file_close(MiniFSFile *f)` |
| `minifs_file_open` | function | `fs/minifs.c:1633` | `MiniFSFile *minifs_file_open(int inode_num, int flags)` |
| `minifs_free_block` | function | `fs/minifs.c:232` | `void minifs_free_block(unsigned int block)` |
| `minifs_free_inode` | function | `fs/minifs.c:252` | `void minifs_free_inode(int num)` |
| `minifs_get_lba_start` | function | `fs/minifs.c:1459` | `unsigned int minifs_get_lba_start(void)` |
| `minifs_get_total_blocks` | function | `fs/minifs.c:1654` | `unsigned int minifs_get_total_blocks(void)` |
| `minifs_init` | function | `fs/minifs.c:1451` | `void minifs_init(void)` |
| `minifs_inode_alloc_block` | function | `fs/minifs.c:343` | `int minifs_inode_alloc_block(MiniFSInode *inode, unsigned int logblk)` |
| `minifs_inode_get_block` | function | `fs/minifs.c:260` | `int minifs_inode_get_block(MiniFSInode *inode, unsigned int logblk,                            un...` |
| `minifs_is_mounted` | function | `fs/minifs.c:1460` | `int minifs_is_mounted(void)` |
| `minifs_journal_abort` | function | `fs/minifs.c:531` | `void minifs_journal_abort(void)` |
| `minifs_journal_add_block` | function | `fs/minifs.c:504` | `void minifs_journal_add_block(unsigned int block)` |
| `minifs_journal_begin` | function | `fs/minifs.c:495` | `void minifs_journal_begin(unsigned int txn_id)` |
| `minifs_journal_clear` | function | `fs/minifs.c:521` | `void minifs_journal_clear(void)` |
| `minifs_journal_commit` | function | `fs/minifs.c:511` | `int minifs_journal_commit(unsigned int txn_id)` |
| `minifs_journal_recover` | function | `fs/minifs.c:597` | `void minifs_journal_recover(void)` |
| `minifs_journal_touch` | function | `fs/minifs.c:16` | `void minifs_journal_touch(unsigned int phys);` |
| `minifs_mkdir` | function | `fs/minifs.c:1027` | `int minifs_mkdir(const char *path, unsigned short mode)` |
| `minifs_mount` | function | `fs/minifs.c:1468` | `int minifs_mount(void)` |
| `minifs_read` | function | `fs/minifs.c:1266` | `int minifs_read(int inode_num, void *buf, unsigned int offset, unsigned int len)` |
| `minifs_rename` | function | `fs/minifs.c:1175` | `int minifs_rename(const char *oldpath, const char *newpath)` |
| `minifs_resolve_path` | function | `fs/minifs.c:941` | `int minifs_resolve_path(const char *path)` |
| `minifs_rmdir` | function | `fs/minifs.c:1225` | `int minifs_rmdir(const char *path)` |
| `minifs_split_parent` | function | `fs/minifs.c:1119` | `static int minifs_split_parent(const char *path, char *parent_out,                               ...` |
| `minifs_stat` | function | `fs/minifs.c:1441` | `int minifs_stat(int inode_num, MiniFSInode *out)` |
| `minifs_sync` | function | `fs/minifs.c:1618` | `int minifs_sync(void)` |
| `minifs_truncate` | function | `fs/minifs.c:1424` | `int minifs_truncate(int inode_num, unsigned int new_size)` |
| `minifs_unlink` | function | `fs/minifs.c:1076` | `int minifs_unlink(const char *path)` |
| `minifs_usage` | function | `fs/minifs.c:1659` | `void minifs_usage(unsigned int *free_b, unsigned int *total_b,                   unsigned int *fr...` |
| `minifs_write` | function | `fs/minifs.c:1337` | `int minifs_write(int inode_num, const void *buf, unsigned int offset,                  unsigned i...` |
| `returns` | function | `fs/minifs.c:92` | `* overflowed the slot and smashed returns (measured ring-0 #UD on  * lua->lua->cp). Every scratch...` |
| `roundup4` | function | `fs/minifs.c:81` | `static unsigned int roundup4(unsigned int v)` |
| `match` | function | `fs/pcache.c:230` | `* a phys match (owned, ref dropped unless already zero), 0  * otherwise. */ int pcache_put_if(int...` |
| `pcache_data` | function | `fs/pcache.c:285` | `unsigned char *pcache_data(int slot)` |
| `pcache_get` | function | `fs/pcache.c:71` | `int pcache_get(int ino, unsigned index, int *is_new)` |
| `pcache_init` | function | `fs/pcache.c:42` | `void pcache_init(void)` |
| `pcache_invalidate_ino` | function | `fs/pcache.c:299` | `void pcache_invalidate_ino(int ino)` |
| `pcache_lookup` | function | `fs/pcache.c:54` | `int pcache_lookup(int ino, unsigned index)` |
| `pcache_mark_dirty` | function | `fs/pcache.c:291` | `void pcache_mark_dirty(int slot)` |
| `pcache_owns_phys` | function | `fs/pcache.c:277` | `int pcache_owns_phys(unsigned long phys)` |
| `pcache_publish` | function | `fs/pcache.c:128` | `int pcache_publish(int ino, unsigned index, const unsigned char *data)` |
| `pcache_put` | function | `fs/pcache.c:179` | `void pcache_put(int slot)` |
| `pcache_ref` | function | `fs/pcache.c:192` | `int pcache_ref(int ino, unsigned index)` |
| `pcache_ref_if` | function | `fs/pcache.c:255` | `int pcache_ref_if(int ino, unsigned index, unsigned long phys)` |
| `pcache_slot_phys` | function | `fs/pcache.c:222` | `static unsigned long pcache_slot_phys(int slot)` |
| `pcache_slot_t` | struct | `fs/pcache.c:17` | `` |
| `pcache_stats` | function | `fs/pcache.c:314` | `void pcache_stats(unsigned long *pages_out, unsigned long *hits_out,         unsigned long *miss_...` |
| `pcache_unmap` | function | `fs/pcache.c:216` | `void pcache_unmap(int ino, unsigned index)` |
| `RDSuper` | struct | `fs/ramdisk.c:26` | `` |
| `RD_DATA_MIN` | macro | `fs/ramdisk.c:18` | `#define RD_DATA_MIN` |
| `RD_DATA_SPARE` | macro | `fs/ramdisk.c:19` | `#define RD_DATA_SPARE` |
| `RD_ENTRY_FLG_OFF` | macro | `fs/ramdisk.c:23` | `#define RD_ENTRY_FLG_OFF` |
| `RD_ENTRY_OFF_OFF` | macro | `fs/ramdisk.c:22` | `#define RD_ENTRY_OFF_OFF` |
| `RD_ENTRY_RAW_OFF` | macro | `fs/ramdisk.c:20` | `#define RD_ENTRY_RAW_OFF` |
| `RD_ENTRY_SIZE` | macro | `fs/ramdisk.c:17` | `#define RD_ENTRY_SIZE` |
| `RD_ENTRY_STO_OFF` | macro | `fs/ramdisk.c:21` | `#define RD_ENTRY_STO_OFF` |
| `RD_FLAG_DEFLATE` | macro | `fs/ramdisk.c:24` | `#define RD_FLAG_DEFLATE` |
| `RD_HEADER_SIZE` | macro | `fs/ramdisk.c:16` | `#define RD_HEADER_SIZE` |
| `RD_MAGIC` | macro | `fs/ramdisk.c:15` | `#define RD_MAGIC` |
| `ramdisk_count` | function | `fs/ramdisk.c:230` | `int ramdisk_count(void)` |
| `ramdisk_create` | function | `fs/ramdisk.c:171` | `RDFile *ramdisk_create(const char *name, unsigned size)` |
| `ramdisk_delete` | function | `fs/ramdisk.c:247` | `int ramdisk_delete(RDFile *f)` |
| `ramdisk_file_name` | function | `fs/ramdisk.c:242` | `const char *ramdisk_file_name(int idx)` |
| `ramdisk_init` | function | `fs/ramdisk.c:128` | `void ramdisk_init(void)` |
| `ramdisk_list` | function | `fs/ramdisk.c:222` | `int ramdisk_list(RDFile **out, int max)` |
| `ramdisk_open` | function | `fs/ramdisk.c:145` | `RDFile *ramdisk_open(const char *name)` |
| `ramdisk_read` | function | `fs/ramdisk.c:155` | `int ramdisk_read(RDFile *f, void *buf, unsigned offset, unsigned len)` |
| `ramdisk_rename` | function | `fs/ramdisk.c:269` | `int ramdisk_rename(const char *oldname, const char *newname)` |
| `ramdisk_reserve` | function | `fs/ramdisk.c:37` | `static int ramdisk_reserve(unsigned long want)` |
| `ramdisk_resize` | function | `fs/ramdisk.c:185` | `int ramdisk_resize(RDFile *f, unsigned newsize)` |
| `ramdisk_setup_from` | function | `fs/ramdisk.c:55` | `void ramdisk_setup_from(void *data, unsigned size)` |
| `ramdisk_usage` | function | `fs/ramdisk.c:236` | `void ramdisk_usage(unsigned *used, unsigned *cap, unsigned *max)` |
| `ramdisk_write` | function | `fs/ramdisk.c:163` | `int ramdisk_write(RDFile *f, const void *buf, unsigned offset, unsigned len)` |
| `MEM_FILES` | macro | `fs/vfs.c:457` | `#define MEM_FILES` |
| `MEM_FNAME` | macro | `fs/vfs.c:458` | `#define MEM_FNAME` |
| `MEM_FSIZE` | macro | `fs/vfs.c:459` | `#define MEM_FSIZE` |
| `fs_dir_exists` | function | `fs/vfs.c:613` | `int fs_dir_exists(const char *dir)` |
| `fs_is_dir` | function | `fs/vfs.c:638` | `int fs_is_dir(const char *resolved)` |
| `fs_resolve` | function | `fs/vfs.c:580` | `int fs_resolve(const char *path, char *out, unsigned cap)` |
| `mem_close` | function | `fs/vfs.c:526` | `static int mem_close(void *handle)` |
| `mem_file_t` | struct | `fs/vfs.c:461` | `` |
| `mem_fstat` | function | `fs/vfs.c:530` | `static int mem_fstat(void *handle, unsigned long *size_out)` |
| `mem_lookup` | function | `fs/vfs.c:470` | `static int mem_lookup(const char *path)` |
| `mem_open` | function | `fs/vfs.c:478` | `static int mem_open(const char *path, int mode, void **handle)` |
| `mem_read` | function | `fs/vfs.c:505` | `static int mem_read(void *handle, void *buf, unsigned long pos, unsigned long len)` |
| `mem_readdir` | function | `fs/vfs.c:548` | `static int mem_readdir(const char *path, vfs_dirent_t *ents, int cap)` |
| `mem_slot` | function | `fs/vfs.c:498` | `static int mem_slot(void *handle)` |
| `mem_truncate` | function | `fs/vfs.c:537` | `static int mem_truncate(void *handle, unsigned long size)` |
| `mem_write` | function | `fs/vfs.c:515` | `static int mem_write(void *handle, const void *buf, unsigned long pos, unsigned long len)` |
| `minifs_handle_t` | struct | `fs/vfs.c:346` | `` |
| `minifs_mkdir_p` | function | `fs/vfs.c:651` | `int minifs_mkdir_p(const char *resolved)` |
| `minifs_vfs_close` | function | `fs/vfs.c:396` | `static int minifs_vfs_close(void *handle)` |
| `minifs_vfs_fstat` | function | `fs/vfs.c:402` | `static int minifs_vfs_fstat(void *handle, unsigned long *size_out)` |
| `minifs_vfs_open` | function | `fs/vfs.c:351` | `static int minifs_vfs_open(const char *path, int mode, void **handle)` |
| `minifs_vfs_read` | function | `fs/vfs.c:379` | `static int minifs_vfs_read(void *handle, void *buf, unsigned long pos, unsigned long len)` |
| `minifs_vfs_truncate` | function | `fs/vfs.c:409` | `static int minifs_vfs_truncate(void *handle, unsigned long size)` |
| `minifs_vfs_write` | function | `fs/vfs.c:388` | `static int minifs_vfs_write(void *handle, const void *buf, unsigned long pos, unsigned long len)` |
| `open` | function | `fs/vfs.c:688` | `* open (loopback image file plus in-image path), so one registration  * serves every image. */ in...` |
| `ramdisk_handle_t` | struct | `fs/vfs.c:196` | `` |
| `ramdisk_vfs_close` | function | `fs/vfs.c:255` | `static int ramdisk_vfs_close(void *handle)` |
| `ramdisk_vfs_fstat` | function | `fs/vfs.c:261` | `static int ramdisk_vfs_fstat(void *handle, unsigned long *size_out)` |
| `ramdisk_vfs_open` | function | `fs/vfs.c:212` | `static int ramdisk_vfs_open(const char *path, int mode, void **handle)` |
| `ramdisk_vfs_read` | function | `fs/vfs.c:238` | `static int ramdisk_vfs_read(void *handle, void *buf, unsigned long pos, unsigned long len)` |
| `ramdisk_vfs_readdir` | function | `fs/vfs.c:278` | `static int ramdisk_vfs_readdir(const char *path, vfs_dirent_t *ents,         int cap)` |
| `ramdisk_vfs_truncate` | function | `fs/vfs.c:268` | `static int ramdisk_vfs_truncate(void *handle, unsigned long size)` |
| `ramdisk_vfs_write` | function | `fs/vfs.c:247` | `static int ramdisk_vfs_write(void *handle, const void *buf, unsigned long pos, unsigned long len)` |
| `taken` | function | `fs/vfs.c:160` | `* refcount is taken (ops tables are static, never freed), so a  * listing can never pin an unmoun...` |
| `vfs_close` | function | `fs/vfs.c:734` | `int vfs_close(vfs_file_t *f)` |
| `vfs_fstat` | function | `fs/vfs.c:752` | `int vfs_fstat(vfs_file_t *f, unsigned long *size_out)` |
| `vfs_init` | function | `fs/vfs.c:22` | `void vfs_init(void)` |
| `vfs_mount_t` | struct | `fs/vfs.c:10` | `` |
| `vfs_open` | function | `fs/vfs.c:106` | `int vfs_open(const char *path, int mode, vfs_file_t *f)` |
| `vfs_read` | function | `fs/vfs.c:709` | `int vfs_read(vfs_file_t *f, void *buf, unsigned long len)` |
| `vfs_register` | function | `fs/vfs.c:27` | `int vfs_register(const char *prefix, const vfs_ops_t *ops, const char *driver)` |
| `vfs_register_builtins` | function | `fs/vfs.c:674` | `void vfs_register_builtins(void)` |
| `vfs_unregister` | function | `fs/vfs.c:62` | `int vfs_unregister(const char *prefix)` |
| `vfs_write` | function | `fs/vfs.c:718` | `int vfs_write(vfs_file_t *f, const void *buf, unsigned long len)` |
| `marker` | function | `fs/zip.c:50` | `* marker (trailing '/') is preserved by the caller, not here. */ static int zip_sanitize_name(con...` |
| `mz_zip_writer_mem_ptr` | function | `fs/zip.c:18` | `void *mz_zip_writer_mem_ptr(mz_zip_archive *pZip);` |
| `mz_zip_writer_mem_size` | function | `fs/zip.c:19` | `size_t mz_zip_writer_mem_size(mz_zip_archive *pZip);` |
| `root` | function | `fs/zip.c:8` | `* names are hostile data: each is normalized to forward slashes and rejected * when it escapes the extraction root...` |
| `shell_cmd_unzip` | function | `fs/zip.c:176` | `void shell_cmd_unzip(int argc, char **argv)` |
| `shell_cmd_zip` | function | `fs/zip.c:254` | `void shell_cmd_zip(int argc, char **argv)` |
| `zip_build_path` | function | `fs/zip.c:79` | `static int zip_build_path(const char *destdir, const char *name, char *out)` |
| `zip_do_entry` | function | `fs/zip.c:117` | `static int zip_do_entry(mz_zip_archive *zip, mz_uint idx, const char *destdir)` |
| `zip_ensure_dir_tree` | function | `fs/zip.c:95` | `static int zip_ensure_dir_tree(const char *dir)` |
| `zip_read_whole` | function | `fs/zip.c:25` | `static unsigned char *zip_read_whole(const char *path, unsigned long *size)` |
| `ABI_BAD_FORMAT` | macro | `headers/abi.h:18` | `#define ABI_BAD_FORMAT` |
| `ABI_CHECKSUM_MISMATCH` | macro | `headers/abi.h:20` | `#define ABI_CHECKSUM_MISMATCH` |
| `ABI_H` | macro | `headers/abi.h:14` | `#define ABI_H` |
| `ABI_MANIFEST_MAX` | macro | `headers/abi.h:23` | `#define ABI_MANIFEST_MAX` |
| `ABI_MANIFEST_NAME` | macro | `headers/abi.h:22` | `#define ABI_MANIFEST_NAME` |
| `ABI_NO_MANIFEST` | macro | `headers/abi.h:17` | `#define ABI_NO_MANIFEST` |
| `ABI_OK` | macro | `headers/abi.h:16` | `#define ABI_OK` |
| `ABI_VERSION_MISMATCH` | macro | `headers/abi.h:19` | `#define ABI_VERSION_MISMATCH` |
| `abi_check_manifest` | function | `headers/abi.h:28` | `int abi_check_manifest(void);` |
| `abi_verify` | function | `headers/abi.h:25` | `int abi_verify(const char *text, long version, unsigned long checksum);` |
| `ACPI_BOOT_ARCH_8042` | macro | `headers/acpi.h:51` | `#define ACPI_BOOT_ARCH_8042` |
| `ACPI_FADT_HW_REDUCED` | macro | `headers/acpi.h:50` | `#define ACPI_FADT_HW_REDUCED` |
| `ACPI_FADT_RESET_REG_SUP` | macro | `headers/acpi.h:49` | `#define ACPI_FADT_RESET_REG_SUP` |
| `ACPI_GAS_SPACE_IO` | macro | `headers/acpi.h:48` | `#define ACPI_GAS_SPACE_IO` |
| `ACPI_GAS_SPACE_MEMORY` | macro | `headers/acpi.h:47` | `#define ACPI_GAS_SPACE_MEMORY` |
| `ACPI_H` | macro | `headers/acpi.h:2` | `#define ACPI_H` |
| `ACPI_HEADER_LEN` | macro | `headers/acpi.h:33` | `#define ACPI_HEADER_LEN` |
| `ACPI_LAPIC_FLAG_ENABLED` | macro | `headers/acpi.h:44` | `#define ACPI_LAPIC_FLAG_ENABLED` |
| `ACPI_LAPIC_FLAG_ONLINE_CAP` | macro | `headers/acpi.h:45` | `#define ACPI_LAPIC_FLAG_ONLINE_CAP` |
| `ACPI_MADT_FLAG_PCAT_COMPAT` | macro | `headers/acpi.h:43` | `#define ACPI_MADT_FLAG_PCAT_COMPAT` |
| `ACPI_MAX_CPUS` | macro | `headers/acpi.h:39` | `#define ACPI_MAX_CPUS` |
| `ACPI_MAX_IOAPICS` | macro | `headers/acpi.h:40` | `#define ACPI_MAX_IOAPICS` |
| `ACPI_MAX_ISOS` | macro | `headers/acpi.h:41` | `#define ACPI_MAX_ISOS` |
| `ACPI_MAX_TABLES` | macro | `headers/acpi.h:38` | `#define ACPI_MAX_TABLES` |
| `ACPI_OEM_ID_LEN` | macro | `headers/acpi.h:32` | `#define ACPI_OEM_ID_LEN` |
| `ACPI_PM1_SCI_EN` | macro | `headers/acpi.h:56` | `#define ACPI_PM1_SCI_EN` |
| `ACPI_PM1_SLP_EN` | macro | `headers/acpi.h:55` | `#define ACPI_PM1_SLP_EN` |
| `ACPI_PM1_SLP_TYP_MASK` | macro | `headers/acpi.h:54` | `#define ACPI_PM1_SLP_TYP_MASK` |
| `ACPI_PM1_SLP_TYP_SHIFT` | macro | `headers/acpi.h:53` | `#define ACPI_PM1_SLP_TYP_SHIFT` |
| `ACPI_RSDP_ALIGN` | macro | `headers/acpi.h:36` | `#define ACPI_RSDP_ALIGN` |
| `ACPI_RSDP_V1_LEN` | macro | `headers/acpi.h:34` | `#define ACPI_RSDP_V1_LEN` |
| `ACPI_RSDP_V2_LEN` | macro | `headers/acpi.h:35` | `#define ACPI_RSDP_V2_LEN` |
| `ACPI_SIG_LEN` | macro | `headers/acpi.h:31` | `#define ACPI_SIG_LEN` |
| `ACPI_TABLE_MAX` | macro | `headers/acpi.h:37` | `#define ACPI_TABLE_MAX` |
| `acpi_checksum` | function | `headers/acpi.h:135` | `uint8_t acpi_checksum(const void *p, uint32_t len);` |
| `acpi_cpu_t` | struct | `headers/acpi.h:66` | `` |
| `acpi_info_t` | struct | `headers/acpi.h:90` | `` |
| `acpi_ioapic_t` | struct | `headers/acpi.h:72` | `` |
| `acpi_iso_t` | struct | `headers/acpi.h:81` | `` |
| `acpi_pm1_sleep_value` | function | `headers/acpi.h:156` | `uint16_t acpi_pm1_sleep_value(uint16_t cur, uint8_t typ);` |
| `acpi_rsdp_scan` | function | `headers/acpi.h:144` | `long acpi_rsdp_scan(const void *buf, uint32_t len);` |
| `acpi_rsdp_valid` | function | `headers/acpi.h:140` | `int acpi_rsdp_valid(const void *p, uint32_t avail);` |
| `otherwise` | function | `headers/acpi.h:160` | `* 0 otherwise (out->valid stays 0). Individual bad tables are rejected and * counted without failing the parse. */...` |
| `stream` | function | `headers/acpi.h:147` | `* byte stream (the DSDT body). Accepts the NameOp form with or without the * root prefix, PkgLength encodings of one...` |
| `ACPI_HW_H` | macro | `headers/acpi_hw.h:2` | `#define ACPI_HW_H` |
| `acpi_init` | function | `headers/acpi_hw.h:19` | `int acpi_init(void);` |
| `acpi_platform` | function | `headers/acpi_hw.h:20` | `const acpi_info_t *acpi_platform(void);` |
| `acpi_poweroff` | function | `headers/acpi_hw.h:21` | `int acpi_poweroff(void);` |
| `acpi_report` | function | `headers/acpi_hw.h:23` | `void acpi_report(void);` |
| `acpi_reset` | function | `headers/acpi_hw.h:22` | `int acpi_reset(void);` |
| `platform_poweroff` | function | `headers/acpi_hw.h:24` | `void platform_poweroff(void) __attribute__((noreturn));` |
| `platform_reboot` | function | `headers/acpi_hw.h:25` | `void platform_reboot(void) __attribute__((noreturn));` |
| `A20_CONTROL_PORT` | macro | `headers/arch/x86/boot/bootdefs.h:177` | `#define A20_CONTROL_PORT` |
| `A20_ENABLE_BIT` | macro | `headers/arch/x86/boot/bootdefs.h:178` | `#define A20_ENABLE_BIT` |
| `A20_RESET_CLEAR_MASK` | macro | `headers/arch/x86/boot/bootdefs.h:179` | `#define A20_RESET_CLEAR_MASK` |
| `AP_STUB_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:219` | `#define AP_STUB_ADDR` |
| `BIOS_DISK_EXT_ACK_MAGIC` | macro | `headers/arch/x86/boot/bootdefs.h:118` | `#define BIOS_DISK_EXT_ACK_MAGIC` |
| `BIOS_DISK_EXT_CHECK` | macro | `headers/arch/x86/boot/bootdefs.h:116` | `#define BIOS_DISK_EXT_CHECK` |
| `BIOS_DISK_EXT_PACKET_BIT` | macro | `headers/arch/x86/boot/bootdefs.h:119` | `#define BIOS_DISK_EXT_PACKET_BIT` |
| `BIOS_DISK_EXT_REQ_MAGIC` | macro | `headers/arch/x86/boot/bootdefs.h:117` | `#define BIOS_DISK_EXT_REQ_MAGIC` |
| `BIOS_DISK_INT` | macro | `headers/arch/x86/boot/bootdefs.h:115` | `#define BIOS_DISK_INT` |
| `BIOS_DISK_READ_EXT` | macro | `headers/arch/x86/boot/bootdefs.h:120` | `#define BIOS_DISK_READ_EXT` |
| `BIOS_EBDA_MAX` | macro | `headers/arch/x86/boot/bootdefs.h:91` | `#define BIOS_EBDA_MAX` |
| `BIOS_EBDA_MIN` | macro | `headers/arch/x86/boot/bootdefs.h:90` | `#define BIOS_EBDA_MIN` |
| `BIOS_EBDA_SCAN_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:89` | `#define BIOS_EBDA_SCAN_BYTES` |
| `BIOS_EBDA_SEG_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:87` | `#define BIOS_EBDA_SEG_ADDR` |
| `BIOS_EBDA_SEG_SHIFT` | macro | `headers/arch/x86/boot/bootdefs.h:88` | `#define BIOS_EBDA_SEG_SHIFT` |
| `BIOS_ROM_SCAN_END` | macro | `headers/arch/x86/boot/bootdefs.h:93` | `#define BIOS_ROM_SCAN_END` |
| `BIOS_ROM_SCAN_START` | macro | `headers/arch/x86/boot/bootdefs.h:92` | `#define BIOS_ROM_SCAN_START` |
| `BIOS_VBE_GET_MODE_INFO` | macro | `headers/arch/x86/boot/bootdefs.h:137` | `#define BIOS_VBE_GET_MODE_INFO` |
| `BIOS_VBE_SET_MODE` | macro | `headers/arch/x86/boot/bootdefs.h:138` | `#define BIOS_VBE_SET_MODE` |
| `BIOS_VIDEO_INT` | macro | `headers/arch/x86/boot/bootdefs.h:122` | `#define BIOS_VIDEO_INT` |
| `BIOS_VIDEO_SET_MODE` | macro | `headers/arch/x86/boot/bootdefs.h:125` | `#define BIOS_VIDEO_SET_MODE` |
| `BIOS_VIDEO_TTY_ATTR` | macro | `headers/arch/x86/boot/bootdefs.h:124` | `#define BIOS_VIDEO_TTY_ATTR` |
| `BIOS_VIDEO_TTY_WRITE` | macro | `headers/arch/x86/boot/bootdefs.h:123` | `#define BIOS_VIDEO_TTY_WRITE` |
| `BOOTDEFS_H` | macro | `headers/arch/x86/boot/bootdefs.h:55` | `#define BOOTDEFS_H` |
| `BOOT_BIOS_MAX_SECTORS` | macro | `headers/arch/x86/boot/bootdefs.h:106` | `#define BOOT_BIOS_MAX_SECTORS` |
| `BOOT_CHUNK_SECTORS` | macro | `headers/arch/x86/boot/bootdefs.h:105` | `#define BOOT_CHUNK_SECTORS` |
| `BOOT_DAP_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:67` | `#define BOOT_DAP_ADDR` |
| `BOOT_DAP_OFF_COUNT` | macro | `headers/arch/x86/boot/bootdefs.h:69` | `#define BOOT_DAP_OFF_COUNT` |
| `BOOT_DAP_OFF_LBA_HI` | macro | `headers/arch/x86/boot/bootdefs.h:73` | `#define BOOT_DAP_OFF_LBA_HI` |
| `BOOT_DAP_OFF_LBA_LO` | macro | `headers/arch/x86/boot/bootdefs.h:72` | `#define BOOT_DAP_OFF_LBA_LO` |
| `BOOT_DAP_OFF_OFFSET` | macro | `headers/arch/x86/boot/bootdefs.h:70` | `#define BOOT_DAP_OFF_OFFSET` |
| `BOOT_DAP_OFF_SEGMENT` | macro | `headers/arch/x86/boot/bootdefs.h:71` | `#define BOOT_DAP_OFF_SEGMENT` |
| `BOOT_DAP_SIZE` | macro | `headers/arch/x86/boot/bootdefs.h:68` | `#define BOOT_DAP_SIZE` |
| `BOOT_DRIVE_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:74` | `#define BOOT_DRIVE_ADDR` |
| `BOOT_KASLR_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:75` | `#define BOOT_KASLR_ADDR` |
| `BOOT_KERNEL_BUF_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:101` | `#define BOOT_KERNEL_BUF_ADDR` |
| `BOOT_KERNEL_BUF_SEG` | macro | `headers/arch/x86/boot/bootdefs.h:102` | `#define BOOT_KERNEL_BUF_SEG` |
| `BOOT_KERNEL_LBA` | macro | `headers/arch/x86/boot/bootdefs.h:100` | `#define BOOT_KERNEL_LBA` |
| `BOOT_KERNEL_PHYS_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:103` | `#define BOOT_KERNEL_PHYS_ADDR` |
| `BOOT_PCM2_DMA_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:112` | `#define BOOT_PCM2_DMA_ADDR` |
| `BOOT_PCM2_DMA_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:113` | `#define BOOT_PCM2_DMA_BYTES` |
| `BOOT_PM_STACK_TOP` | macro | `headers/arch/x86/boot/bootdefs.h:108` | `#define BOOT_PM_STACK_TOP` |
| `BOOT_RSDP_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:84` | `#define BOOT_RSDP_ADDR` |
| `BOOT_RSDP_MAGIC` | macro | `headers/arch/x86/boot/bootdefs.h:86` | `#define BOOT_RSDP_MAGIC` |
| `BOOT_RSDP_MAGIC_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:85` | `#define BOOT_RSDP_MAGIC_ADDR` |
| `BOOT_SB16_DMA_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:110` | `#define BOOT_SB16_DMA_ADDR` |
| `BOOT_SB16_DMA_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:111` | `#define BOOT_SB16_DMA_BYTES` |
| `BOOT_SEG_NULL` | macro | `headers/arch/x86/boot/bootdefs.h:64` | `#define BOOT_SEG_NULL` |
| `BOOT_SIGNATURE` | macro | `headers/arch/x86/boot/bootdefs.h:61` | `#define BOOT_SIGNATURE` |
| `BOOT_SIGNATURE_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:62` | `#define BOOT_SIGNATURE_BYTES` |
| `BOOT_STACK_TOP` | macro | `headers/arch/x86/boot/bootdefs.h:65` | `#define BOOT_STACK_TOP` |
| `BOOT_STAGE2_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:97` | `#define BOOT_STAGE2_ADDR` |
| `BOOT_STAGE2_LBA` | macro | `headers/arch/x86/boot/bootdefs.h:95` | `#define BOOT_STAGE2_LBA` |
| `BOOT_STAGE2_SECTORS` | macro | `headers/arch/x86/boot/bootdefs.h:96` | `#define BOOT_STAGE2_SECTORS` |
| `BOOT_STAGE2_SEG` | macro | `headers/arch/x86/boot/bootdefs.h:98` | `#define BOOT_STAGE2_SEG` |
| `CMOS_DATA_PORT` | macro | `headers/arch/x86/boot/bootdefs.h:313` | `#define CMOS_DATA_PORT` |
| `CMOS_EXTMEM_BASE` | macro | `headers/arch/x86/boot/bootdefs.h:318` | `#define CMOS_EXTMEM_BASE` |
| `CMOS_EXTMEM_UNIT` | macro | `headers/arch/x86/boot/bootdefs.h:319` | `#define CMOS_EXTMEM_UNIT` |
| `CMOS_INDEX_PORT` | macro | `headers/arch/x86/boot/bootdefs.h:312` | `#define CMOS_INDEX_PORT` |
| `CMOS_NMI_DISABLE` | macro | `headers/arch/x86/boot/bootdefs.h:314` | `#define CMOS_NMI_DISABLE` |
| `CMOS_REG_EXTMEM_HI` | macro | `headers/arch/x86/boot/bootdefs.h:317` | `#define CMOS_REG_EXTMEM_HI` |
| `CMOS_REG_EXTMEM_LO` | macro | `headers/arch/x86/boot/bootdefs.h:316` | `#define CMOS_REG_EXTMEM_LO` |
| `CMOS_REG_HOURS` | macro | `headers/arch/x86/boot/bootdefs.h:322` | `#define CMOS_REG_HOURS` |
| `CMOS_REG_MINUTES` | macro | `headers/arch/x86/boot/bootdefs.h:321` | `#define CMOS_REG_MINUTES` |
| `CMOS_REG_SECONDS` | macro | `headers/arch/x86/boot/bootdefs.h:320` | `#define CMOS_REG_SECONDS` |
| `CR0_CD` | macro | `headers/arch/x86/boot/bootdefs.h:189` | `#define CR0_CD` |
| `CR0_EM` | macro | `headers/arch/x86/boot/bootdefs.h:187` | `#define CR0_EM` |
| `CR0_MP` | macro | `headers/arch/x86/boot/bootdefs.h:186` | `#define CR0_MP` |
| `CR0_NW` | macro | `headers/arch/x86/boot/bootdefs.h:188` | `#define CR0_NW` |
| `CR0_PE` | macro | `headers/arch/x86/boot/bootdefs.h:181` | `#define CR0_PE` |
| `CR0_PE_CLEAR_MASK` | macro | `headers/arch/x86/boot/bootdefs.h:182` | `#define CR0_PE_CLEAR_MASK` |
| `CR0_PG` | macro | `headers/arch/x86/boot/bootdefs.h:183` | `#define CR0_PG` |
| `CR0_WP` | macro | `headers/arch/x86/boot/bootdefs.h:184` | `#define CR0_WP` |
| `CR4_OSFXSR` | macro | `headers/arch/x86/boot/bootdefs.h:190` | `#define CR4_OSFXSR` |
| `CR4_OSXMMEXCPT` | macro | `headers/arch/x86/boot/bootdefs.h:191` | `#define CR4_OSXMMEXCPT` |
| `CR4_PAE` | macro | `headers/arch/x86/boot/bootdefs.h:185` | `#define CR4_PAE` |
| `EFER_LME` | macro | `headers/arch/x86/boot/bootdefs.h:194` | `#define EFER_LME` |
| `EFER_NXE` | macro | `headers/arch/x86/boot/bootdefs.h:195` | `#define EFER_NXE` |
| `GDT32_CODE16_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:199` | `#define GDT32_CODE16_SEL` |
| `GDT32_CODE32_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:197` | `#define GDT32_CODE32_SEL` |
| `GDT32_DATA16_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:200` | `#define GDT32_DATA16_SEL` |
| `GDT32_DATA32_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:198` | `#define GDT32_DATA32_SEL` |
| `GDT32_DESC_CODE16` | macro | `headers/arch/x86/boot/bootdefs.h:205` | `#define GDT32_DESC_CODE16` |
| `GDT32_DESC_CODE32` | macro | `headers/arch/x86/boot/bootdefs.h:203` | `#define GDT32_DESC_CODE32` |
| `GDT32_DESC_DATA16` | macro | `headers/arch/x86/boot/bootdefs.h:206` | `#define GDT32_DESC_DATA16` |
| `GDT32_DESC_DATA32` | macro | `headers/arch/x86/boot/bootdefs.h:204` | `#define GDT32_DESC_DATA32` |
| `GDT32_DESC_NULL` | macro | `headers/arch/x86/boot/bootdefs.h:202` | `#define GDT32_DESC_NULL` |
| `GDT64_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:208` | `#define GDT64_ADDR` |
| `GDT64_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:209` | `#define GDT64_BYTES` |
| `GDT64_CODE_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:220` | `#define GDT64_CODE_SEL` |
| `GDT64_DATA_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:221` | `#define GDT64_DATA_SEL` |
| `GDT64_DESC_CODE` | macro | `headers/arch/x86/boot/bootdefs.h:225` | `#define GDT64_DESC_CODE` |
| `GDT64_DESC_DATA` | macro | `headers/arch/x86/boot/bootdefs.h:226` | `#define GDT64_DESC_DATA` |
| `GDT64_DESC_NULL` | macro | `headers/arch/x86/boot/bootdefs.h:224` | `#define GDT64_DESC_NULL` |
| `GDT64_DESC_UCODE` | macro | `headers/arch/x86/boot/bootdefs.h:228` | `#define GDT64_DESC_UCODE` |
| `GDT64_DESC_UDATA` | macro | `headers/arch/x86/boot/bootdefs.h:227` | `#define GDT64_DESC_UDATA` |
| `GDT64_SMP_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:214` | `#define GDT64_SMP_BYTES` |
| `GDT64_USER_CODE_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:223` | `#define GDT64_USER_CODE_SEL` |
| `GDT64_USER_DATA_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:222` | `#define GDT64_USER_DATA_SEL` |
| `KASLR_ALIGN_SHIFT` | macro | `headers/arch/x86/boot/bootdefs.h:306` | `#define KASLR_ALIGN_SHIFT` |
| `KASLR_IMAGE_SPAN` | macro | `headers/arch/x86/boot/bootdefs.h:310` | `#define KASLR_IMAGE_SPAN` |
| `KASLR_IMG_OFF_1MB` | macro | `headers/arch/x86/boot/bootdefs.h:308` | `#define KASLR_IMG_OFF_1MB` |
| `KASLR_IMG_OFF_2MB` | macro | `headers/arch/x86/boot/bootdefs.h:309` | `#define KASLR_IMG_OFF_2MB` |
| `KASLR_MAX_UNITS` | macro | `headers/arch/x86/boot/bootdefs.h:307` | `#define KASLR_MAX_UNITS` |
| `KASLR_MIN_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:305` | `#define KASLR_MIN_ADDR` |
| `KMM_DEVICE_PDPT_SLOT` | macro | `headers/arch/x86/boot/bootdefs.h:265` | `#define KMM_DEVICE_PDPT_SLOT` |
| `MSR_EFER` | macro | `headers/arch/x86/boot/bootdefs.h:193` | `#define MSR_EFER` |
| `PT_ADDR_MASK` | macro | `headers/arch/x86/boot/bootdefs.h:243` | `#define PT_ADDR_MASK` |
| `PT_ENTRY_PRESENT` | macro | `headers/arch/x86/boot/bootdefs.h:246` | `#define PT_ENTRY_PRESENT` |
| `PT_ENTRY_USER` | macro | `headers/arch/x86/boot/bootdefs.h:247` | `#define PT_ENTRY_USER` |
| `PT_FILL_ENTRIES` | macro | `headers/arch/x86/boot/bootdefs.h:272` | `#define PT_FILL_ENTRIES` |
| `PT_FILL_START_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:271` | `#define PT_FILL_START_ADDR` |
| `PT_FILL_START_INDEX` | macro | `headers/arch/x86/boot/bootdefs.h:270` | `#define PT_FILL_START_INDEX` |
| `PT_FLAGS_NX` | macro | `headers/arch/x86/boot/bootdefs.h:242` | `#define PT_FLAGS_NX` |
| `PT_FLAGS_PCD` | macro | `headers/arch/x86/boot/bootdefs.h:240` | `#define PT_FLAGS_PCD` |
| `PT_FLAGS_PRESENT_RW` | macro | `headers/arch/x86/boot/bootdefs.h:236` | `#define PT_FLAGS_PRESENT_RW` |
| `PT_FLAGS_PRESENT_RW_PS` | macro | `headers/arch/x86/boot/bootdefs.h:237` | `#define PT_FLAGS_PRESENT_RW_PS` |
| `PT_FLAGS_PS` | macro | `headers/arch/x86/boot/bootdefs.h:238` | `#define PT_FLAGS_PS` |
| `PT_FLAGS_PWT` | macro | `headers/arch/x86/boot/bootdefs.h:241` | `#define PT_FLAGS_PWT` |
| `PT_FLAGS_UNCACHED` | macro | `headers/arch/x86/boot/bootdefs.h:259` | `#define PT_FLAGS_UNCACHED` |
| `PT_FLAGS_USER` | macro | `headers/arch/x86/boot/bootdefs.h:239` | `#define PT_FLAGS_USER` |
| `PT_PDPT_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:231` | `#define PT_PDPT_ADDR` |
| `PT_PD_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:232` | `#define PT_PD_ADDR` |
| `PT_PD_ENTRIES` | macro | `headers/arch/x86/boot/bootdefs.h:266` | `#define PT_PD_ENTRIES` |
| `PT_PD_ENTRY_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:267` | `#define PT_PD_ENTRY_BYTES` |
| `PT_PD_INDEX_SHIFT` | macro | `headers/arch/x86/boot/bootdefs.h:269` | `#define PT_PD_INDEX_SHIFT` |
| `PT_PD_PAGE_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:268` | `#define PT_PD_PAGE_BYTES` |
| `PT_PML4_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:230` | `#define PT_PML4_ADDR` |
| `PT_USER0_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:233` | `#define PT_USER0_ADDR` |
| `PT_USER1_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:234` | `#define PT_USER1_ADDR` |
| `PT_USER_ENTRY` | macro | `headers/arch/x86/boot/bootdefs.h:244` | `#define PT_USER_ENTRY` |
| `PT_USER_NX_ENTRY` | macro | `headers/arch/x86/boot/bootdefs.h:245` | `#define PT_USER_NX_ENTRY` |
| `PT_USER_TABLES_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:292` | `#define PT_USER_TABLES_ADDR` |
| `PT_USER_TABLES_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:293` | `#define PT_USER_TABLES_BYTES` |
| `PT_ZERO_DWORDS` | macro | `headers/arch/x86/boot/bootdefs.h:235` | `#define PT_ZERO_DWORDS` |
| `SB16_DMA_PT_ENTRY` | macro | `headers/arch/x86/boot/bootdefs.h:253` | `#define SB16_DMA_PT_ENTRY` |
| `SB16_DMA_PT_PAGES` | macro | `headers/arch/x86/boot/bootdefs.h:254` | `#define SB16_DMA_PT_PAGES` |
| `SECTOR_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:57` | `#define SECTOR_BYTES` |
| `SECTOR_DWORD_SHIFT` | macro | `headers/arch/x86/boot/bootdefs.h:59` | `#define SECTOR_DWORD_SHIFT` |
| `SECTOR_PARAGRAPH_SHIFT` | macro | `headers/arch/x86/boot/bootdefs.h:58` | `#define SECTOR_PARAGRAPH_SHIFT` |
| `VBE_ATTR_LFB` | macro | `headers/arch/x86/boot/bootdefs.h:149` | `#define VBE_ATTR_LFB` |
| `VBE_ATTR_SUPPORTED` | macro | `headers/arch/x86/boot/bootdefs.h:148` | `#define VBE_ATTR_SUPPORTED` |
| `VBE_BPP_24` | macro | `headers/arch/x86/boot/bootdefs.h:156` | `#define VBE_BPP_24` |
| `VBE_BPP_32` | macro | `headers/arch/x86/boot/bootdefs.h:157` | `#define VBE_BPP_32` |
| `VBE_BPP_8` | macro | `headers/arch/x86/boot/bootdefs.h:155` | `#define VBE_BPP_8` |
| `VBE_INFO_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:169` | `#define VBE_INFO_ADDR` |
| `VBE_INFO_BPP_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:175` | `#define VBE_INFO_BPP_OFF` |
| `VBE_INFO_BPP_SRC_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:154` | `#define VBE_INFO_BPP_SRC_OFF` |
| `VBE_INFO_BYTES_SCAN_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:152` | `#define VBE_INFO_BYTES_SCAN_OFF` |
| `VBE_INFO_FBBASE_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:170` | `#define VBE_INFO_FBBASE_OFF` |
| `VBE_INFO_HEIGHT_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:173` | `#define VBE_INFO_HEIGHT_OFF` |
| `VBE_INFO_PHYSBASE_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:153` | `#define VBE_INFO_PHYSBASE_OFF` |
| `VBE_INFO_PITCH_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:171` | `#define VBE_INFO_PITCH_OFF` |
| `VBE_INFO_VALID_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:174` | `#define VBE_INFO_VALID_OFF` |
| `VBE_INFO_WIDTH_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:172` | `#define VBE_INFO_WIDTH_OFF` |
| `VBE_INFO_XRES_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:150` | `#define VBE_INFO_XRES_OFF` |
| `VBE_INFO_YRES_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:151` | `#define VBE_INFO_YRES_OFF` |
| `VBE_MODE_1024x768x32` | macro | `headers/arch/x86/boot/bootdefs.h:139` | `#define VBE_MODE_1024x768x32` |
| `VBE_MODE_1024x768x8` | macro | `headers/arch/x86/boot/bootdefs.h:142` | `#define VBE_MODE_1024x768x8` |
| `VBE_MODE_640x480x32` | macro | `headers/arch/x86/boot/bootdefs.h:141` | `#define VBE_MODE_640x480x32` |
| `VBE_MODE_640x480x8` | macro | `headers/arch/x86/boot/bootdefs.h:144` | `#define VBE_MODE_640x480x8` |
| `VBE_MODE_800x600x32` | macro | `headers/arch/x86/boot/bootdefs.h:140` | `#define VBE_MODE_800x600x32` |
| `VBE_MODE_800x600x8` | macro | `headers/arch/x86/boot/bootdefs.h:143` | `#define VBE_MODE_800x600x8` |
| `VBE_MODE_ATTR_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:147` | `#define VBE_MODE_ATTR_OFF` |
| `VBE_MODE_INFO_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:146` | `#define VBE_MODE_INFO_ADDR` |
| `VBE_MODE_LFB` | macro | `headers/arch/x86/boot/bootdefs.h:145` | `#define VBE_MODE_LFB` |
| `address` | function | `headers/arch/x86/boot/bootdefs.h:217` | `* address (below 1 MB so a real-mode SIPI can reach it) and executed by every * AP. It reuses the page tables and...` |
| `ARCH_X86_CPU_SETUP_H` | macro | `headers/arch/x86/cpu_setup.h:10` | `#define ARCH_X86_CPU_SETUP_H` |
| `cpu_enable_caches` | function | `headers/arch/x86/cpu_setup.h:30` | `static inline void cpu_enable_caches(void)` |
| `HAL_IO_H` | macro | `headers/arch/x86/hal_io.h:13` | `#define HAL_IO_H` |
| `HAL_LAPIC_EOI_ADDR` | macro | `headers/arch/x86/hal_io.h:100` | `#define HAL_LAPIC_EOI_ADDR` |
| `HAL_MOUSE_BUTTON_MASK` | macro | `headers/arch/x86/hal_io.h:93` | `#define HAL_MOUSE_BUTTON_MASK` |
| `HAL_MOUSE_CMD_DEFAULTS` | macro | `headers/arch/x86/hal_io.h:72` | `#define HAL_MOUSE_CMD_DEFAULTS` |
| `HAL_MOUSE_CMD_DISABLE` | macro | `headers/arch/x86/hal_io.h:76` | `#define HAL_MOUSE_CMD_DISABLE` |
| `HAL_MOUSE_CMD_ENABLE` | macro | `headers/arch/x86/hal_io.h:74` | `#define HAL_MOUSE_CMD_ENABLE` |
| `HAL_MOUSE_CMD_GET_ID` | macro | `headers/arch/x86/hal_io.h:70` | `#define HAL_MOUSE_CMD_GET_ID` |
| `HAL_MOUSE_CMD_RESET` | macro | `headers/arch/x86/hal_io.h:66` | `#define HAL_MOUSE_CMD_RESET` |
| `HAL_MOUSE_CMD_SET_RATE` | macro | `headers/arch/x86/hal_io.h:68` | `#define HAL_MOUSE_CMD_SET_RATE` |
| `HAL_MOUSE_HW_TIMEOUT` | macro | `headers/arch/x86/hal_io.h:86` | `#define HAL_MOUSE_HW_TIMEOUT` |
| `HAL_MOUSE_ID_INTELLI` | macro | `headers/arch/x86/hal_io.h:84` | `#define HAL_MOUSE_ID_INTELLI` |
| `HAL_MOUSE_OVF_BITS` | macro | `headers/arch/x86/hal_io.h:91` | `#define HAL_MOUSE_OVF_BITS` |
| `HAL_MOUSE_PACKET_LEN` | macro | `headers/arch/x86/hal_io.h:95` | `#define HAL_MOUSE_PACKET_LEN` |
| `HAL_MOUSE_RATE_KNOCK_100` | macro | `headers/arch/x86/hal_io.h:80` | `#define HAL_MOUSE_RATE_KNOCK_100` |
| `HAL_MOUSE_RATE_KNOCK_200` | macro | `headers/arch/x86/hal_io.h:78` | `#define HAL_MOUSE_RATE_KNOCK_200` |
| `HAL_MOUSE_RATE_KNOCK_80` | macro | `headers/arch/x86/hal_io.h:82` | `#define HAL_MOUSE_RATE_KNOCK_80` |
| `HAL_MOUSE_SCALE` | macro | `headers/arch/x86/hal_io.h:97` | `#define HAL_MOUSE_SCALE` |
| `HAL_MOUSE_SYNC_BIT` | macro | `headers/arch/x86/hal_io.h:89` | `#define HAL_MOUSE_SYNC_BIT` |
| `HAL_PIC1_CMD` | macro | `headers/arch/x86/hal_io.h:16` | `#define HAL_PIC1_CMD` |
| `HAL_PIC1_DATA` | macro | `headers/arch/x86/hal_io.h:18` | `#define HAL_PIC1_DATA` |
| `HAL_PIC2_CMD` | macro | `headers/arch/x86/hal_io.h:20` | `#define HAL_PIC2_CMD` |
| `HAL_PIC2_DATA` | macro | `headers/arch/x86/hal_io.h:22` | `#define HAL_PIC2_DATA` |
| `HAL_PIC_EOI` | macro | `headers/arch/x86/hal_io.h:24` | `#define HAL_PIC_EOI` |
| `HAL_PIT_CH0` | macro | `headers/arch/x86/hal_io.h:29` | `#define HAL_PIT_CH0` |
| `HAL_PIT_CMD` | macro | `headers/arch/x86/hal_io.h:27` | `#define HAL_PIT_CMD` |
| `HAL_PS2_CMD_DISABLE_AUX` | macro | `headers/arch/x86/hal_io.h:46` | `#define HAL_PS2_CMD_DISABLE_AUX` |
| `HAL_PS2_CMD_DISABLE_KBD` | macro | `headers/arch/x86/hal_io.h:50` | `#define HAL_PS2_CMD_DISABLE_KBD` |
| `HAL_PS2_CMD_ENABLE_AUX` | macro | `headers/arch/x86/hal_io.h:44` | `#define HAL_PS2_CMD_ENABLE_AUX` |
| `HAL_PS2_CMD_ENABLE_KBD` | macro | `headers/arch/x86/hal_io.h:48` | `#define HAL_PS2_CMD_ENABLE_KBD` |
| `HAL_PS2_CMD_READ_CONFIG` | macro | `headers/arch/x86/hal_io.h:52` | `#define HAL_PS2_CMD_READ_CONFIG` |
| `HAL_PS2_CMD_WRITE_CONFIG` | macro | `headers/arch/x86/hal_io.h:54` | `#define HAL_PS2_CMD_WRITE_CONFIG` |
| `HAL_PS2_CMD_WRITE_MOUSE` | macro | `headers/arch/x86/hal_io.h:42` | `#define HAL_PS2_CMD_WRITE_MOUSE` |
| `HAL_PS2_CONFIG_DISABLE_AUX` | macro | `headers/arch/x86/hal_io.h:62` | `#define HAL_PS2_CONFIG_DISABLE_AUX` |
| `HAL_PS2_CONFIG_DISABLE_KBD` | macro | `headers/arch/x86/hal_io.h:60` | `#define HAL_PS2_CONFIG_DISABLE_KBD` |
| `HAL_PS2_CONFIG_IRQ1` | macro | `headers/arch/x86/hal_io.h:56` | `#define HAL_PS2_CONFIG_IRQ1` |
| `HAL_PS2_CONFIG_IRQ12` | macro | `headers/arch/x86/hal_io.h:58` | `#define HAL_PS2_CONFIG_IRQ12` |
| `HAL_PS2_CONFIG_TRANSLATE` | macro | `headers/arch/x86/hal_io.h:64` | `#define HAL_PS2_CONFIG_TRANSLATE` |
| `HAL_PS2_DATA` | macro | `headers/arch/x86/hal_io.h:34` | `#define HAL_PS2_DATA` |
| `HAL_PS2_IBF_EMPTY` | macro | `headers/arch/x86/hal_io.h:38` | `#define HAL_PS2_IBF_EMPTY` |
| `HAL_PS2_MOUSE_OBF` | macro | `headers/arch/x86/hal_io.h:36` | `#define HAL_PS2_MOUSE_OBF` |
| `HAL_PS2_OBF_FULL` | macro | `headers/arch/x86/hal_io.h:40` | `#define HAL_PS2_OBF_FULL` |
| `HAL_PS2_STATUS` | macro | `headers/arch/x86/hal_io.h:32` | `#define HAL_PS2_STATUS` |
| `hal_inb` | function | `headers/arch/x86/hal_io.h:196` | `static inline unsigned char hal_inb(unsigned short port)` |
| `hal_inb` | function | `headers/arch/x86/hal_io.h:235` | `static inline unsigned char hal_inb(unsigned short port)` |
| `hal_inw` | function | `headers/arch/x86/hal_io.h:209` | `static inline unsigned short hal_inw(unsigned short port)` |
| `hal_inw` | function | `headers/arch/x86/hal_io.h:247` | `static inline unsigned short hal_inw(unsigned short port)` |
| `hal_io_stub_lapic_eois` | variable | `headers/arch/x86/hal_io.h:184` | `extern unsigned hal_io_stub_lapic_eois;` |
| `hal_io_stub_last_port` | variable | `headers/arch/x86/hal_io.h:180` | `extern unsigned hal_io_stub_last_port;` |
| `hal_io_stub_last_val` | variable | `headers/arch/x86/hal_io.h:182` | `extern unsigned hal_io_stub_last_val;` |
| `hal_io_stub_read_val` | variable | `headers/arch/x86/hal_io.h:186` | `extern unsigned char hal_io_stub_read_val;` |
| `hal_io_stub_writes` | variable | `headers/arch/x86/hal_io.h:178` | `extern unsigned hal_io_stub_writes;` |
| `hal_lapic_eoi` | function | `headers/arch/x86/hal_io.h:215` | `static inline void hal_lapic_eoi(void)` |
| `hal_lapic_eoi` | function | `headers/arch/x86/hal_io.h:254` | `static inline void hal_lapic_eoi(void)` |
| `hal_mmio_mb` | function | `headers/arch/x86/hal_io.h:171` | `static inline void hal_mmio_mb(void)` |
| `hal_mmio_read16` | function | `headers/arch/x86/hal_io.h:139` | `static inline unsigned short hal_mmio_read16(const volatile unsigned short *addr)` |
| `hal_mmio_read64` | function | `headers/arch/x86/hal_io.h:128` | `static inline unsigned long long hal_mmio_read64(const volatile unsigned long long *addr)` |
| `hal_mmio_read8` | function | `headers/arch/x86/hal_io.h:150` | `static inline unsigned char hal_mmio_read8(const volatile unsigned char *addr)` |
| `hal_mmio_rmb` | function | `headers/arch/x86/hal_io.h:166` | `static inline void hal_mmio_rmb(void)` |
| `hal_mmio_wmb` | function | `headers/arch/x86/hal_io.h:161` | `static inline void hal_mmio_wmb(void)` |

Next: [SYMBOLS_p4.md](SYMBOLS_p4.md)
