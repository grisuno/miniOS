# Symbols (page 5 of 33)
Previous: [SYMBOLS_p4.md](SYMBOLS_p4.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `FAT_MBR_NENTRY` | macro | `fs/fat32.c:114` | `#define FAT_MBR_NENTRY` |
| `FAT_MBR_SIG_OFF` | macro | `fs/fat32.c:111` | `#define FAT_MBR_SIG_OFF` |
| `FAT_MBR_START_OFF` | macro | `fs/fat32.c:116` | `#define FAT_MBR_START_OFF` |
| `FAT_MBR_TAB_OFF` | macro | `fs/fat32.c:112` | `#define FAT_MBR_TAB_OFF` |
| `FAT_MBR_TYPE_OFF` | macro | `fs/fat32.c:115` | `#define FAT_MBR_TYPE_OFF` |
| `fat32_list` | function | `fs/fat32.c:421` | `int fat32_list(const char *imgpath, const char *dirpath,                char names[][FAT32_NAME_M...` |
| `fat32_vfs_close` | function | `fs/fat32.c:630` | `int fat32_vfs_close(void *handle)` |
| `fat32_vfs_fstat` | function | `fs/fat32.c:635` | `int fat32_vfs_fstat(void *handle, unsigned long *size_out)` |
| `fat32_vfs_open` | function | `fs/fat32.c:496` | `int fat32_vfs_open(const char *path, int mode, void **handle)` |
| `fat32_vfs_read` | function | `fs/fat32.c:581` | `int fat32_vfs_read(void *handle, void *buf, unsigned long pos,                    unsigned long len)` |
| `fat32_vfs_truncate` | function | `fs/fat32.c:642` | `int fat32_vfs_truncate(void *handle, unsigned long size)` |
| `fat32_vfs_write` | function | `fs/fat32.c:621` | `int fat32_vfs_write(void *handle, const void *buf, unsigned long pos,                     unsigne...` |
| `fat_badch` | function | `fs/fat32.c:262` | `static int fat_badch(char c)` |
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
| `GETDENTS64_ALIGN` | macro | `fs/kfile.c:787` | `#define GETDENTS64_ALIGN` |
| `GETDENTS64_NAME_OFF` | macro | `fs/kfile.c:786` | `#define GETDENTS64_NAME_OFF` |
| `LINUX_DT_DIR` | macro | `fs/kfile.c:784` | `#define LINUX_DT_DIR` |
| `LINUX_DT_REG` | macro | `fs/kfile.c:785` | `#define LINUX_DT_REG` |
| `directory` | function | `fs/kfile.c:390` | `* empty directory by a directory (-20/-21 for a kind mismatch, -39 for a  * non-empty directory)....` |
| `fs_drop` | function | `fs/kfile.c:72` | `static inline void fs_drop(irqflags_t flags)` |
| `fs_rename_on_minifs` | function | `fs/kfile.c:372` | `static int fs_rename_on_minifs(const char *dst)` |
| `fs_take` | function | `fs/kfile.c:68` | `static inline void fs_take(irqflags_t *flags)` |
| `kevent_create` | function | `fs/kfile.c:150` | `KFILE *kevent_create(unsigned long long initval, int semaphore)` |
| `kevent_read` | function | `fs/kfile.c:165` | `long kevent_read(KFILE *f, unsigned long long *out)` |
| `kevent_readable` | function | `fs/kfile.c:201` | `int kevent_readable(KFILE *f)` |
| `kevent_writable` | function | `fs/kfile.c:206` | `int kevent_writable(KFILE *f)` |
| `kfclose` | function | `fs/kfile.c:479` | `int kfclose(KFILE *f)` |
| `kfflush` | function | `fs/kfile.c:736` | `int kfflush(KFILE *f)` |
| `kfgetc` | function | `fs/kfile.c:529` | `int kfgetc(KFILE *f)` |
| `kfgets` | function | `fs/kfile.c:574` | `char *kfgets(char *buf, int size, KFILE *f)` |
| `kfile_corrupt` | function | `fs/kfile.c:35` | `static int kfile_corrupt(const KFILE *f)` |
| `kfile_getdents64` | function | `fs/kfile.c:813` | `long kfile_getdents64(KFILE *f, char *out, unsigned long cap)` |
| `kfile_load_persistent` | function | `fs/kfile.c:446` | `int kfile_load_persistent(const char *path, char *buf, unsigned cap)` |
| `kfile_save_persistent` | function | `fs/kfile.c:463` | `int kfile_save_persistent(const char *path, const char *tmp, const char *buf, unsigned len)` |
| `kfile_stderr` | function | `fs/kfile.c:19` | `KFILE *kfile_stderr(void)` |
| `kfile_stdin` | function | `fs/kfile.c:17` | `KFILE *kfile_stdin(void)` |
| `kfile_stdout` | function | `fs/kfile.c:18` | `KFILE *kfile_stdout(void)` |
| `kfopen` | function | `fs/kfile.c:266` | `KFILE *kfopen(const char *path, const char *mode)` |
| `kfopen_dir` | function | `fs/kfile.c:245` | `KFILE *kfopen_dir(const char *resolved)` |
| `kfputc` | function | `fs/kfile.c:768` | `int kfputc(int c, KFILE *f)` |
| `kfputs` | function | `fs/kfile.c:762` | `int kfputs(const char *s, KFILE *f)` |
| `kfread` | function | `fs/kfile.c:595` | `unsigned long kfread(void *ptr, unsigned long size, unsigned long n, KFILE *f)` |
| `kfseek` | function | `fs/kfile.c:711` | `int kfseek(KFILE *f, long offset, int whence)` |
| `kftell` | function | `fs/kfile.c:732` | `long kftell(KFILE *f)` |
| `kfungetc` | function | `fs/kfile.c:588` | `int kfungetc(int c, KFILE *f)` |
| `kfwrite` | function | `fs/kfile.c:643` | `unsigned long kfwrite(const void *ptr, unsigned long size, unsigned long n, KFILE *f)` |
| `kpipe_grow` | function | `fs/kfile.c:218` | `static int kpipe_grow(pipe_ring_t *ring)` |
| `kpipe_is_write_end` | function | `fs/kfile.c:211` | `int kpipe_is_write_end(KFILE *f)` |
| `kpipe_pair` | function | `fs/kfile.c:80` | `int kpipe_pair(KFILE **rend_out, KFILE **wend_out)` |
| `kpipe_state` | function | `fs/kfile.c:132` | `int kpipe_state(KFILE *f, unsigned *avail, unsigned *space, int *wopen, int *ropen)` |
| `krewind` | function | `fs/kfile.c:773` | `void krewind(KFILE *f)` |
| `recovery` | function | `fs/kfile.c:30` | `* halts the machine with no recovery (the DOOM ABI-drift black screen),  * so every public KFILE ...` |
| `DE_NAME` | macro | `fs/minifs.c:15` | `#define DE_NAME(de)` |
| `DE_NAME_W` | macro | `fs/minifs.c:16` | `#define DE_NAME_W(de)` |
| `MINIFS_INODE_CRC_OFF` | macro | `fs/minifs.c:134` | `#define MINIFS_INODE_CRC_OFF` |
| `MINIFS_RUN_BLOCKS` | macro | `fs/minifs.c:1323` | `#define MINIFS_RUN_BLOCKS` |
| `blk_free` | function | `fs/minifs.c:104` | `static void blk_free(unsigned char *b)` |
| `blk_new` | function | `fs/minifs.c:24` | `static unsigned char *blk_new(void);` |
| `blocks` | function | `fs/minifs.c:559` | `* blocks (self-protection);` |
| `bm_clear` | function | `fs/minifs.c:213` | `static void bm_clear(unsigned char *bm, unsigned int bit)` |
| `bm_set` | function | `fs/minifs.c:209` | `static void bm_set(unsigned char *bm, unsigned int bit)` |
| `bm_test` | function | `fs/minifs.c:205` | `static int bm_test(unsigned char *bm, unsigned int bit)` |
| `div_round_up` | function | `fs/minifs.c:87` | `static unsigned int div_round_up(unsigned int n, unsigned int d)` |
| `first` | function | `fs/minifs.c:560` | `* keep the first (oldest) snapshot. */ void minifs_journal_touch(unsigned int phys)` |
| `fs_access` | function | `fs/minifs.c:988` | `static int fs_access(const MiniFSInode *in, int want)` |
| `fs_dir_perm` | function | `fs/minifs.c:994` | `static int fs_dir_perm(int pin, const MiniFSInode *child, int want)` |
| `fs_gid` | function | `fs/minifs.c:985` | `static uint32_t fs_gid(void)` |
| `fs_inode_check` | function | `fs/minifs.c:146` | `static int fs_inode_check(const MiniFSInode *in)` |
| `fs_inode_free_all_blocks` | function | `fs/minifs.c:368` | `static void fs_inode_free_all_blocks(MiniFSInode *inode)` |
| `fs_inode_set_block` | function | `fs/minifs.c:293` | `static int fs_inode_set_block(MiniFSInode *inode, unsigned int logblk,                           ...` |
| `fs_namecmp` | function | `fs/minifs.c:687` | `static int fs_namecmp(const char *a, unsigned char alen, const char *b)` |
| `fs_path_parent` | function | `fs/minifs.c:1005` | `static int fs_path_parent(const char *path, int *pin, char *name)` |
| `fs_read_inode` | function | `fs/minifs.c:171` | `static int fs_read_inode(unsigned int num, MiniFSInode *out)` |
| `fs_root` | function | `fs/minifs.c:986` | `static int fs_root(void)` |
| `fs_uid` | function | `fs/minifs.c:984` | `static uint32_t fs_uid(void)` |
| `fs_write_inode` | function | `fs/minifs.c:183` | `static int fs_write_inode(unsigned int num, const MiniFSInode *in)` |
| `fs_write_super` | function | `fs/minifs.c:111` | `static int fs_write_super(void)` |
| `instead` | function | `fs/minifs.c:131` | `* kernel stored the same crc at offset 76 instead (byte order the old  * write path used), so a r...` |
| `journal_load_super` | function | `fs/minifs.c:450` | `static void journal_load_super(void)` |
| `journal_save_entries` | function | `fs/minifs.c:482` | `static void journal_save_entries(void)` |
| `journal_save_super` | function | `fs/minifs.c:468` | `static void journal_save_super(unsigned int state)` |
| `minifs_access` | function | `fs/minifs.c:1546` | `int minifs_access(const char *path)` |
| `minifs_access_ino` | function | `fs/minifs.c:1550` | `int minifs_access_ino(int inode_num, int want)` |
| `minifs_alloc_block` | function | `fs/minifs.c:219` | `int minifs_alloc_block(void)` |
| `minifs_alloc_inode` | function | `fs/minifs.c:244` | `int minifs_alloc_inode(void)` |
| `minifs_chmod` | function | `fs/minifs.c:1576` | `int minifs_chmod(const char *path, unsigned short mode)` |
| `minifs_chmod_ino` | function | `fs/minifs.c:1556` | `int minifs_chmod_ino(int ino, unsigned short mode)` |
| `minifs_chown` | function | `fs/minifs.c:1580` | `int minifs_chown(const char *path, unsigned int uid, unsigned int gid)` |
| `minifs_chown_ino` | function | `fs/minifs.c:1566` | `int minifs_chown_ino(int ino, unsigned int uid, unsigned int gid)` |
| `minifs_compress` | function | `fs/minifs.c:39` | `unsigned int minifs_compress(const void *src, unsigned int src_len,                              ...` |
| `minifs_crc16` | function | `fs/minifs.c:61` | `static unsigned short minifs_crc16(const void *data, unsigned int len)` |
| `minifs_crc32` | function | `fs/minifs.c:73` | `static unsigned int minifs_crc32(const void *data, unsigned int len)` |
| `minifs_create` | function | `fs/minifs.c:1014` | `int minifs_create(const char *path, unsigned short mode)` |
| `minifs_decompress` | function | `fs/minifs.c:50` | `unsigned int minifs_decompress(const void *src, unsigned int src_len,                            ...` |
| `minifs_dir_add_entry` | function | `fs/minifs.c:726` | `int minifs_dir_add_entry(int dir_ino, const char *name, int child_ino,                           ...` |
| `minifs_dir_is_empty` | function | `fs/minifs.c:1198` | `static int minifs_dir_is_empty(int dir_ino)` |
| `minifs_dir_lookup` | function | `fs/minifs.c:696` | `int minifs_dir_lookup(int dir_ino, const char *name)` |
| `minifs_dir_read` | function | `fs/minifs.c:895` | `int minifs_dir_read(int dir_ino, int index, MiniFSDirEntry *out, char *name_out)` |
| `minifs_dir_remove_entry` | function | `fs/minifs.c:864` | `int minifs_dir_remove_entry(int dir_ino, const char *name)` |
| `minifs_file_close` | function | `fs/minifs.c:1782` | `int minifs_file_close(MiniFSFile *f)` |
| `minifs_file_open` | function | `fs/minifs.c:1768` | `MiniFSFile *minifs_file_open(int inode_num, int flags)` |
| `minifs_free_block` | function | `fs/minifs.c:236` | `void minifs_free_block(unsigned int block)` |
| `minifs_free_inode` | function | `fs/minifs.c:256` | `void minifs_free_inode(int num)` |
| `minifs_get_lba_start` | function | `fs/minifs.c:1594` | `unsigned int minifs_get_lba_start(void)` |
| `minifs_get_total_blocks` | function | `fs/minifs.c:1789` | `unsigned int minifs_get_total_blocks(void)` |
| `minifs_init` | function | `fs/minifs.c:1586` | `void minifs_init(void)` |
| `minifs_inode_alloc_block` | function | `fs/minifs.c:347` | `int minifs_inode_alloc_block(MiniFSInode *inode, unsigned int logblk)` |
| `minifs_inode_get_block` | function | `fs/minifs.c:264` | `int minifs_inode_get_block(MiniFSInode *inode, unsigned int logblk,                            un...` |
| `minifs_is_mounted` | function | `fs/minifs.c:1595` | `int minifs_is_mounted(void)` |
| `minifs_journal_abort` | function | `fs/minifs.c:535` | `void minifs_journal_abort(void)` |
| `minifs_journal_add_block` | function | `fs/minifs.c:508` | `void minifs_journal_add_block(unsigned int block)` |
| `minifs_journal_begin` | function | `fs/minifs.c:499` | `void minifs_journal_begin(unsigned int txn_id)` |
| `minifs_journal_clear` | function | `fs/minifs.c:525` | `void minifs_journal_clear(void)` |
| `minifs_journal_commit` | function | `fs/minifs.c:515` | `int minifs_journal_commit(unsigned int txn_id)` |
| `minifs_journal_recover` | function | `fs/minifs.c:601` | `void minifs_journal_recover(void)` |
| `minifs_journal_touch` | function | `fs/minifs.c:18` | `void minifs_journal_touch(unsigned int phys);` |
| `minifs_mkdir` | function | `fs/minifs.c:1070` | `int minifs_mkdir(const char *path, unsigned short mode)` |
| `minifs_mount` | function | `fs/minifs.c:1603` | `int minifs_mount(void)` |
| `minifs_read` | function | `fs/minifs.c:1361` | `int minifs_read(int inode_num, void *buf, unsigned int offset, unsigned int len)` |
| `minifs_read_runs` | function | `fs/minifs.c:1345` | `static int minifs_read_runs(MiniFSInode *inode, unsigned char *dst,                             u...` |
| `minifs_rename` | function | `fs/minifs.c:1225` | `int minifs_rename(const char *oldpath, const char *newpath)` |
| `minifs_resolve_path` | function | `fs/minifs.c:945` | `int minifs_resolve_path(const char *path)` |
| `minifs_rmdir` | function | `fs/minifs.c:1277` | `int minifs_rmdir(const char *path)` |
| `minifs_split_parent` | function | `fs/minifs.c:1169` | `static int minifs_split_parent(const char *path, char *parent_out,                               ...` |
| `minifs_stat` | function | `fs/minifs.c:1542` | `int minifs_stat(int inode_num, MiniFSInode *out)` |
| `minifs_sync` | function | `fs/minifs.c:1753` | `int minifs_sync(void)` |
| `minifs_truncate` | function | `fs/minifs.c:1525` | `int minifs_truncate(int inode_num, unsigned int new_size)` |
| `minifs_unlink` | function | `fs/minifs.c:1122` | `int minifs_unlink(const char *path)` |
| `minifs_usage` | function | `fs/minifs.c:1794` | `void minifs_usage(unsigned int *free_b, unsigned int *total_b,                   unsigned int *fr...` |
| `minifs_write` | function | `fs/minifs.c:1438` | `int minifs_write(int inode_num, const void *buf, unsigned int offset,                  unsigned i...` |
| `returns` | function | `fs/minifs.c:96` | `* overflowed the slot and smashed returns (measured ring-0 #UD on  * lua->lua->cp). Every scratch...` |
| `roundup4` | function | `fs/minifs.c:85` | `static unsigned int roundup4(unsigned int v)` |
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
| `MEM_FILES` | macro | `fs/vfs.c:459` | `#define MEM_FILES` |
| `MEM_FNAME` | macro | `fs/vfs.c:460` | `#define MEM_FNAME` |
| `MEM_FSIZE` | macro | `fs/vfs.c:461` | `#define MEM_FSIZE` |
| `fs_dir_exists` | function | `fs/vfs.c:615` | `int fs_dir_exists(const char *dir)` |
| `fs_is_dir` | function | `fs/vfs.c:640` | `int fs_is_dir(const char *resolved)` |
| `fs_resolve` | function | `fs/vfs.c:582` | `int fs_resolve(const char *path, char *out, unsigned cap)` |
| `mem_close` | function | `fs/vfs.c:528` | `static int mem_close(void *handle)` |
| `mem_file_t` | struct | `fs/vfs.c:463` | `` |
| `mem_fstat` | function | `fs/vfs.c:532` | `static int mem_fstat(void *handle, unsigned long *size_out)` |
| `mem_lookup` | function | `fs/vfs.c:472` | `static int mem_lookup(const char *path)` |
| `mem_open` | function | `fs/vfs.c:480` | `static int mem_open(const char *path, int mode, void **handle)` |
| `mem_read` | function | `fs/vfs.c:507` | `static int mem_read(void *handle, void *buf, unsigned long pos, unsigned long len)` |
| `mem_readdir` | function | `fs/vfs.c:550` | `static int mem_readdir(const char *path, vfs_dirent_t *ents, int cap)` |
| `mem_slot` | function | `fs/vfs.c:500` | `static int mem_slot(void *handle)` |
| `mem_truncate` | function | `fs/vfs.c:539` | `static int mem_truncate(void *handle, unsigned long size)` |
| `mem_write` | function | `fs/vfs.c:517` | `static int mem_write(void *handle, const void *buf, unsigned long pos, unsigned long len)` |
| `minifs_handle_t` | struct | `fs/vfs.c:347` | `` |
| `minifs_mkdir_p` | function | `fs/vfs.c:653` | `int minifs_mkdir_p(const char *resolved)` |
| `minifs_vfs_close` | function | `fs/vfs.c:398` | `static int minifs_vfs_close(void *handle)` |
| `minifs_vfs_fstat` | function | `fs/vfs.c:404` | `static int minifs_vfs_fstat(void *handle, unsigned long *size_out)` |
| `minifs_vfs_open` | function | `fs/vfs.c:352` | `static int minifs_vfs_open(const char *path, int mode, void **handle)` |
| `minifs_vfs_read` | function | `fs/vfs.c:381` | `static int minifs_vfs_read(void *handle, void *buf, unsigned long pos, unsigned long len)` |
| `minifs_vfs_truncate` | function | `fs/vfs.c:411` | `static int minifs_vfs_truncate(void *handle, unsigned long size)` |
| `minifs_vfs_write` | function | `fs/vfs.c:390` | `static int minifs_vfs_write(void *handle, const void *buf, unsigned long pos, unsigned long len)` |
| `open` | function | `fs/vfs.c:690` | `* open (loopback image file plus in-image path), so one registration  * serves every image. */ in...` |
| `ramdisk_handle_t` | struct | `fs/vfs.c:197` | `` |
| `ramdisk_vfs_close` | function | `fs/vfs.c:256` | `static int ramdisk_vfs_close(void *handle)` |
| `ramdisk_vfs_fstat` | function | `fs/vfs.c:262` | `static int ramdisk_vfs_fstat(void *handle, unsigned long *size_out)` |
| `ramdisk_vfs_open` | function | `fs/vfs.c:213` | `static int ramdisk_vfs_open(const char *path, int mode, void **handle)` |
| `ramdisk_vfs_read` | function | `fs/vfs.c:239` | `static int ramdisk_vfs_read(void *handle, void *buf, unsigned long pos, unsigned long len)` |
| `ramdisk_vfs_readdir` | function | `fs/vfs.c:279` | `static int ramdisk_vfs_readdir(const char *path, vfs_dirent_t *ents,         int cap)` |
| `ramdisk_vfs_truncate` | function | `fs/vfs.c:269` | `static int ramdisk_vfs_truncate(void *handle, unsigned long size)` |
| `ramdisk_vfs_write` | function | `fs/vfs.c:248` | `static int ramdisk_vfs_write(void *handle, const void *buf, unsigned long pos, unsigned long len)` |
| `taken` | function | `fs/vfs.c:161` | `* refcount is taken (ops tables are static, never freed), so a  * listing can never pin an unmoun...` |
| `vfs_close` | function | `fs/vfs.c:736` | `int vfs_close(vfs_file_t *f)` |
| `vfs_fstat` | function | `fs/vfs.c:763` | `int vfs_fstat(vfs_file_t *f, unsigned long *size_out)` |
| `vfs_init` | function | `fs/vfs.c:23` | `void vfs_init(void)` |
| `vfs_mount_t` | struct | `fs/vfs.c:11` | `` |
| `vfs_open` | function | `fs/vfs.c:107` | `int vfs_open(const char *path, int mode, vfs_file_t *f)` |
| `vfs_owner` | function | `fs/vfs.c:754` | `int vfs_owner(vfs_file_t *f, unsigned *uid, unsigned *gid)` |
| `vfs_read` | function | `fs/vfs.c:711` | `int vfs_read(vfs_file_t *f, void *buf, unsigned long len)` |
| `vfs_register` | function | `fs/vfs.c:28` | `int vfs_register(const char *prefix, const vfs_ops_t *ops, const char *driver)` |
| `vfs_register_builtins` | function | `fs/vfs.c:676` | `void vfs_register_builtins(void)` |
| `vfs_unregister` | function | `fs/vfs.c:63` | `int vfs_unregister(const char *prefix)` |
| `vfs_write` | function | `fs/vfs.c:720` | `int vfs_write(vfs_file_t *f, const void *buf, unsigned long len)` |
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
| `ARCH_ARM64_CPU_OPS_H` | macro | `headers/arch/arm64/cpu_ops.h:7` | `#define ARCH_ARM64_CPU_OPS_H` |
| `arch_cpu_nop` | function | `headers/arch/arm64/cpu_ops.h:74` | `static inline void arch_cpu_nop(void)` |
| `arch_cpu_relax` | function | `headers/arch/arm64/cpu_ops.h:10` | `static inline void arch_cpu_relax(void)` |
| `arch_cycle_counter` | function | `headers/arch/arm64/cpu_ops.h:48` | `static inline unsigned long arch_cycle_counter(void)` |
| `arch_halt` | function | `headers/arch/arm64/cpu_ops.h:55` | `static inline void arch_halt(void)` |
| `arch_irq_disable` | function | `headers/arch/arm64/cpu_ops.h:31` | `static inline void arch_irq_disable(void)` |
| `arch_irq_enable` | function | `headers/arch/arm64/cpu_ops.h:36` | `static inline void arch_irq_enable(void)` |
| `arch_irq_restore` | function | `headers/arch/arm64/cpu_ops.h:26` | `static inline void arch_irq_restore(unsigned long flags)` |
| `arch_irq_save` | function | `headers/arch/arm64/cpu_ops.h:19` | `static inline unsigned long arch_irq_save(void)` |
| `arch_percpu_self` | function | `headers/arch/arm64/cpu_ops.h:41` | `static inline unsigned long arch_percpu_self(void)` |
| `arch_program_counter` | function | `headers/arch/arm64/cpu_ops.h:67` | `static inline unsigned long arch_program_counter(void)` |
| `arch_stack_pointer` | function | `headers/arch/arm64/cpu_ops.h:60` | `static inline unsigned long arch_stack_pointer(void)` |
| `arch_wait` | function | `headers/arch/arm64/cpu_ops.h:16` | `void arch_wait(void);` |
| `ARCH_ARM64_HAL_IO_H` | macro | `headers/arch/arm64/hal_io.h:8` | `#define ARCH_ARM64_HAL_IO_H` |
| `hal_inb` | function | `headers/arch/arm64/hal_io.h:33` | `static inline unsigned char hal_inb(unsigned short port)` |
| `hal_mmio_mb` | function | `headers/arch/arm64/hal_io.h:24` | `static inline void hal_mmio_mb(void)` |
| `hal_mmio_rmb` | function | `headers/arch/arm64/hal_io.h:19` | `static inline void hal_mmio_rmb(void)` |
| `hal_mmio_wmb` | function | `headers/arch/arm64/hal_io.h:14` | `static inline void hal_mmio_wmb(void)` |
| `hal_outb` | function | `headers/arch/arm64/hal_io.h:28` | `static inline void hal_outb(unsigned short port, unsigned char val)` |
| `ARCH_ARM64_PLATFORM_H` | macro | `headers/arch/arm64/platform.h:8` | `#define ARCH_ARM64_PLATFORM_H` |
| `ARCH_HEAP_BASE` | macro | `headers/arch/arm64/platform.h:21` | `#define ARCH_HEAP_BASE` |
| `ARCH_NAME` | macro | `headers/arch/arm64/platform.h:11` | `#define ARCH_NAME` |
| `ARCH_TEXT_BASE` | macro | `headers/arch/arm64/platform.h:17` | `#define ARCH_TEXT_BASE` |
| `ARCH_TEXT_CELLS` | macro | `headers/arch/arm64/platform.h:13` | `#define ARCH_TEXT_CELLS` |
| `arch_copy_bytes` | function | `headers/arch/arm64/platform.h:50` | `static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)` |
| `arch_fill_quads` | function | `headers/arch/arm64/platform.h:73` | `static inline void *arch_fill_quads(void *dst, unsigned long pat, unsigned long q)` |
| `arch_palette_read` | function | `headers/arch/arm64/platform.h:35` | `static inline void arch_palette_read(unsigned char pal[768])` |
| `arch_palette_write` | function | `headers/arch/arm64/platform.h:41` | `static inline void arch_palette_write(int first, const unsigned char *rgb, int count)` |
| `arch_ram_top` | function | `headers/arch/arm64/platform.h:24` | `unsigned long arch_ram_top(void);` |
| `arch_text_cursor_move` | function | `headers/arch/arm64/platform.h:26` | `static inline void arch_text_cursor_move(unsigned short pos)` |
| `arch_text_cursor_show` | function | `headers/arch/arm64/platform.h:30` | `static inline void arch_text_cursor_show(int on)` |
| `arm64_heap_start` | variable | `headers/arch/arm64/platform.h:20` | `extern char arm64_heap_start[];` |
| `arm64_text_cells` | variable | `headers/arch/arm64/platform.h:16` | `extern volatile char arm64_text_cells[ARCH_TEXT_CELLS * 2];` |
| `ARCH_ARM64_REGS_H` | macro | `headers/arch/arm64/regs.h:3` | `#define ARCH_ARM64_REGS_H` |
| `ARM64_FP_BYTES` | macro | `headers/arch/arm64/regs.h:41` | `#define ARM64_FP_BYTES` |
| `ARM64_FRAME_BYTES` | macro | `headers/arch/arm64/regs.h:39` | `#define ARM64_FRAME_BYTES` |
| `ARM64_IMAGE_FLAGS` | macro | `headers/arch/arm64/regs.h:8` | `#define ARM64_IMAGE_FLAGS` |
| `ARM64_IMAGE_MAGIC` | macro | `headers/arch/arm64/regs.h:9` | `#define ARM64_IMAGE_MAGIC` |
| `ARM64_SWITCH_BYTES` | macro | `headers/arch/arm64/regs.h:46` | `#define ARM64_SWITCH_BYTES` |
| `ARM64_SWITCH_LR` | macro | `headers/arch/arm64/regs.h:47` | `#define ARM64_SWITCH_LR` |
| `ARM64_TEXT_OFFSET` | macro | `headers/arch/arm64/regs.h:7` | `#define ARM64_TEXT_OFFSET` |
| `ARM64_USER_BYTES` | macro | `headers/arch/arm64/regs.h:43` | `#define ARM64_USER_BYTES` |
| `ATTR_DEVICE` | macro | `headers/arch/arm64/regs.h:27` | `#define ATTR_DEVICE` |
| `ATTR_NORMAL` | macro | `headers/arch/arm64/regs.h:28` | `#define ATTR_NORMAL` |
| `CPACR_FP_ON` | macro | `headers/arch/arm64/regs.h:15` | `#define CPACR_FP_ON` |
| `HCR_RW` | macro | `headers/arch/arm64/regs.h:11` | `#define HCR_RW` |
| `ICC_SRE_ON` | macro | `headers/arch/arm64/regs.h:36` | `#define ICC_SRE_ON` |
| `MAIR_VALUE` | macro | `headers/arch/arm64/regs.h:26` | `#define MAIR_VALUE` |
| `SCTLR_EL1_A` | macro | `headers/arch/arm64/regs.h:23` | `#define SCTLR_EL1_A` |
| `SCTLR_EL1_EL0` | macro | `headers/arch/arm64/regs.h:21` | `#define SCTLR_EL1_EL0` |
| `SCTLR_EL1_MMU` | macro | `headers/arch/arm64/regs.h:18` | `#define SCTLR_EL1_MMU` |
| `SCTLR_EL1_ON` | macro | `headers/arch/arm64/regs.h:22` | `#define SCTLR_EL1_ON` |
| `SCTLR_EL1_RES1` | macro | `headers/arch/arm64/regs.h:16` | `#define SCTLR_EL1_RES1` |
| `SPSR_EL1H_MASKED` | macro | `headers/arch/arm64/regs.h:12` | `#define SPSR_EL1H_MASKED` |
| `TCR_T0SZ` | macro | `headers/arch/arm64/regs.h:32` | `#define TCR_T0SZ` |
| `TCR_VALUE` | macro | `headers/arch/arm64/regs.h:33` | `#define TCR_VALUE` |
| `ARCH_CPU_OPS_H` | macro | `headers/arch/cpu_ops.h:7` | `#define ARCH_CPU_OPS_H` |
| `ARCH_HAL_IO_H` | macro | `headers/arch/hal_io.h:3` | `#define ARCH_HAL_IO_H` |
| `ARCH_MMIO_H` | macro | `headers/arch/mmio.h:7` | `#define ARCH_MMIO_H` |
| `hal_mmio_read16` | function | `headers/arch/mmio.h:31` | `static inline unsigned short hal_mmio_read16(const volatile unsigned short *addr)` |
| `hal_mmio_read32` | function | `headers/arch/mmio.h:10` | `static inline unsigned hal_mmio_read32(const volatile unsigned *addr)` |
| `hal_mmio_read64` | function | `headers/arch/mmio.h:20` | `static inline unsigned long long hal_mmio_read64(const volatile unsigned long long *addr)` |
| `hal_mmio_read8` | function | `headers/arch/mmio.h:42` | `static inline unsigned char hal_mmio_read8(const volatile unsigned char *addr)` |
| `hal_mmio_write16` | function | `headers/arch/mmio.h:36` | `static inline void hal_mmio_write16(volatile unsigned short *addr,                               ...` |
| `hal_mmio_write32` | function | `headers/arch/mmio.h:15` | `static inline void hal_mmio_write32(volatile unsigned *addr, unsigned val)` |
| `hal_mmio_write64` | function | `headers/arch/mmio.h:25` | `static inline void hal_mmio_write64(volatile unsigned long long *addr,                           ...` |
| `hal_mmio_write8` | function | `headers/arch/mmio.h:47` | `static inline void hal_mmio_write8(volatile unsigned char *addr,                                 ...` |
| `ARCH_PLATFORM_H` | macro | `headers/arch/platform.h:4` | `#define ARCH_PLATFORM_H` |
| `ARCH_PORT_IO_H` | macro | `headers/arch/port_io.h:7` | `#define ARCH_PORT_IO_H` |
| `A20_CONTROL_PORT` | macro | `headers/arch/x86/boot/bootdefs.h:181` | `#define A20_CONTROL_PORT` |
| `A20_ENABLE_BIT` | macro | `headers/arch/x86/boot/bootdefs.h:182` | `#define A20_ENABLE_BIT` |
| `A20_RESET_CLEAR_MASK` | macro | `headers/arch/x86/boot/bootdefs.h:183` | `#define A20_RESET_CLEAR_MASK` |
| `AP_STUB_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:230` | `#define AP_STUB_ADDR` |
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
| `CMOS_DATA_PORT` | macro | `headers/arch/x86/boot/bootdefs.h:335` | `#define CMOS_DATA_PORT` |
| `CMOS_EXTMEM_BASE` | macro | `headers/arch/x86/boot/bootdefs.h:340` | `#define CMOS_EXTMEM_BASE` |
| `CMOS_EXTMEM_UNIT` | macro | `headers/arch/x86/boot/bootdefs.h:341` | `#define CMOS_EXTMEM_UNIT` |
| `CMOS_INDEX_PORT` | macro | `headers/arch/x86/boot/bootdefs.h:334` | `#define CMOS_INDEX_PORT` |
| `CMOS_NMI_DISABLE` | macro | `headers/arch/x86/boot/bootdefs.h:336` | `#define CMOS_NMI_DISABLE` |
| `CMOS_REG_EXTMEM_HI` | macro | `headers/arch/x86/boot/bootdefs.h:339` | `#define CMOS_REG_EXTMEM_HI` |
| `CMOS_REG_EXTMEM_LO` | macro | `headers/arch/x86/boot/bootdefs.h:338` | `#define CMOS_REG_EXTMEM_LO` |
| `CMOS_REG_HOURS` | macro | `headers/arch/x86/boot/bootdefs.h:344` | `#define CMOS_REG_HOURS` |
| `CMOS_REG_MINUTES` | macro | `headers/arch/x86/boot/bootdefs.h:343` | `#define CMOS_REG_MINUTES` |
| `CMOS_REG_SECONDS` | macro | `headers/arch/x86/boot/bootdefs.h:342` | `#define CMOS_REG_SECONDS` |
| `CPUID_EXT_FEATURES` | macro | `headers/arch/x86/boot/bootdefs.h:202` | `#define CPUID_EXT_FEATURES` |
| `CPUID_EXT_MAX` | macro | `headers/arch/x86/boot/bootdefs.h:201` | `#define CPUID_EXT_MAX` |
| `CPUID_NEEDED_EDX` | macro | `headers/arch/x86/boot/bootdefs.h:203` | `#define CPUID_NEEDED_EDX` |
| `CR0_CD` | macro | `headers/arch/x86/boot/bootdefs.h:193` | `#define CR0_CD` |
| `CR0_EM` | macro | `headers/arch/x86/boot/bootdefs.h:191` | `#define CR0_EM` |
| `CR0_MP` | macro | `headers/arch/x86/boot/bootdefs.h:190` | `#define CR0_MP` |
| `CR0_NW` | macro | `headers/arch/x86/boot/bootdefs.h:192` | `#define CR0_NW` |
| `CR0_PE` | macro | `headers/arch/x86/boot/bootdefs.h:185` | `#define CR0_PE` |
| `CR0_PE_CLEAR_MASK` | macro | `headers/arch/x86/boot/bootdefs.h:186` | `#define CR0_PE_CLEAR_MASK` |
| `CR0_PG` | macro | `headers/arch/x86/boot/bootdefs.h:187` | `#define CR0_PG` |
| `CR0_WP` | macro | `headers/arch/x86/boot/bootdefs.h:188` | `#define CR0_WP` |
| `CR4_OSFXSR` | macro | `headers/arch/x86/boot/bootdefs.h:194` | `#define CR4_OSFXSR` |
| `CR4_OSXMMEXCPT` | macro | `headers/arch/x86/boot/bootdefs.h:195` | `#define CR4_OSXMMEXCPT` |
| `CR4_PAE` | macro | `headers/arch/x86/boot/bootdefs.h:189` | `#define CR4_PAE` |
| `EFER_LME` | macro | `headers/arch/x86/boot/bootdefs.h:205` | `#define EFER_LME` |
| `EFER_NXE` | macro | `headers/arch/x86/boot/bootdefs.h:206` | `#define EFER_NXE` |
| `EFLAGS_ID` | macro | `headers/arch/x86/boot/bootdefs.h:200` | `#define EFLAGS_ID` |
| `GDT32_CODE16_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:210` | `#define GDT32_CODE16_SEL` |
| `GDT32_CODE32_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:208` | `#define GDT32_CODE32_SEL` |
| `GDT32_DATA16_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:211` | `#define GDT32_DATA16_SEL` |
| `GDT32_DATA32_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:209` | `#define GDT32_DATA32_SEL` |
| `GDT32_DESC_CODE16` | macro | `headers/arch/x86/boot/bootdefs.h:216` | `#define GDT32_DESC_CODE16` |
| `GDT32_DESC_CODE32` | macro | `headers/arch/x86/boot/bootdefs.h:214` | `#define GDT32_DESC_CODE32` |
| `GDT32_DESC_DATA16` | macro | `headers/arch/x86/boot/bootdefs.h:217` | `#define GDT32_DESC_DATA16` |
| `GDT32_DESC_DATA32` | macro | `headers/arch/x86/boot/bootdefs.h:215` | `#define GDT32_DESC_DATA32` |
| `GDT32_DESC_NULL` | macro | `headers/arch/x86/boot/bootdefs.h:213` | `#define GDT32_DESC_NULL` |
| `GDT64_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:219` | `#define GDT64_ADDR` |
| `GDT64_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:220` | `#define GDT64_BYTES` |
| `GDT64_CODE_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:231` | `#define GDT64_CODE_SEL` |
| `GDT64_DATA_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:232` | `#define GDT64_DATA_SEL` |
| `GDT64_DESC_CODE` | macro | `headers/arch/x86/boot/bootdefs.h:236` | `#define GDT64_DESC_CODE` |
| `GDT64_DESC_DATA` | macro | `headers/arch/x86/boot/bootdefs.h:237` | `#define GDT64_DESC_DATA` |
| `GDT64_DESC_NULL` | macro | `headers/arch/x86/boot/bootdefs.h:235` | `#define GDT64_DESC_NULL` |
| `GDT64_DESC_UCODE` | macro | `headers/arch/x86/boot/bootdefs.h:239` | `#define GDT64_DESC_UCODE` |
| `GDT64_DESC_UDATA` | macro | `headers/arch/x86/boot/bootdefs.h:238` | `#define GDT64_DESC_UDATA` |
| `GDT64_SMP_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:225` | `#define GDT64_SMP_BYTES` |
| `GDT64_USER_CODE_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:234` | `#define GDT64_USER_CODE_SEL` |
| `GDT64_USER_DATA_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:233` | `#define GDT64_USER_DATA_SEL` |
| `KASLR_ALIGN_SHIFT` | macro | `headers/arch/x86/boot/bootdefs.h:328` | `#define KASLR_ALIGN_SHIFT` |
| `KASLR_IMAGE_SPAN` | macro | `headers/arch/x86/boot/bootdefs.h:332` | `#define KASLR_IMAGE_SPAN` |
| `KASLR_IMG_OFF_1MB` | macro | `headers/arch/x86/boot/bootdefs.h:330` | `#define KASLR_IMG_OFF_1MB` |
| `KASLR_IMG_OFF_2MB` | macro | `headers/arch/x86/boot/bootdefs.h:331` | `#define KASLR_IMG_OFF_2MB` |
| `KASLR_MAX_UNITS` | macro | `headers/arch/x86/boot/bootdefs.h:329` | `#define KASLR_MAX_UNITS` |
| `KASLR_MIN_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:327` | `#define KASLR_MIN_ADDR` |
| `KMM_DEVICE_PDPT_SLOT` | macro | `headers/arch/x86/boot/bootdefs.h:276` | `#define KMM_DEVICE_PDPT_SLOT` |
| `KMM_FB_MAX_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:280` | `#define KMM_FB_MAX_BYTES` |
| `KMM_FB_PDPT_SLOT` | macro | `headers/arch/x86/boot/bootdefs.h:279` | `#define KMM_FB_PDPT_SLOT` |
| `MSR_EFER` | macro | `headers/arch/x86/boot/bootdefs.h:197` | `#define MSR_EFER` |
| `MSR_PAT` | macro | `headers/arch/x86/boot/bootdefs.h:283` | `#define MSR_PAT` |
| `PAT_ENTRY1_SHIFT` | macro | `headers/arch/x86/boot/bootdefs.h:284` | `#define PAT_ENTRY1_SHIFT` |
| `PAT_ENTRY_MASK` | macro | `headers/arch/x86/boot/bootdefs.h:285` | `#define PAT_ENTRY_MASK` |
| `PAT_WRITE_COMBINING` | macro | `headers/arch/x86/boot/bootdefs.h:286` | `#define PAT_WRITE_COMBINING` |
| `PT_ADDR_MASK` | macro | `headers/arch/x86/boot/bootdefs.h:254` | `#define PT_ADDR_MASK` |
| `PT_ENTRY_PRESENT` | macro | `headers/arch/x86/boot/bootdefs.h:257` | `#define PT_ENTRY_PRESENT` |
| `PT_ENTRY_USER` | macro | `headers/arch/x86/boot/bootdefs.h:258` | `#define PT_ENTRY_USER` |
| `PT_FILL_ENTRIES` | macro | `headers/arch/x86/boot/bootdefs.h:294` | `#define PT_FILL_ENTRIES` |
| `PT_FILL_START_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:293` | `#define PT_FILL_START_ADDR` |
| `PT_FILL_START_INDEX` | macro | `headers/arch/x86/boot/bootdefs.h:292` | `#define PT_FILL_START_INDEX` |
| `PT_FLAGS_NX` | macro | `headers/arch/x86/boot/bootdefs.h:253` | `#define PT_FLAGS_NX` |
| `PT_FLAGS_PCD` | macro | `headers/arch/x86/boot/bootdefs.h:251` | `#define PT_FLAGS_PCD` |

Next: [SYMBOLS_p6.md](SYMBOLS_p6.md)
