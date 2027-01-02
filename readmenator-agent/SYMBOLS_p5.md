# Symbols (page 5 of 36)
Previous: [SYMBOLS_p4.md](SYMBOLS_p4.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `xhc_ep_ctx` | function | `drivers/xhci.c:404` | `static unsigned char *xhc_ep_ctx(int slot, int ep)` |
| `xhc_ep_ctx_build` | function | `drivers/xhci.c:418` | `static void xhc_ep_ctx_build(unsigned char *ep, unsigned type,                              unsig...` |
| `xhc_ep_post` | function | `drivers/xhci.c:1162` | `static int xhc_ep_post(int index, int ep_index, void *buf, unsigned len)` |
| `xhc_evt_advance` | function | `drivers/xhci.c:559` | `static void xhc_evt_advance(void)` |
| `xhc_evt_next` | function | `drivers/xhci.c:535` | `static xhc_trb_t *xhc_evt_next(void)` |
| `xhc_evt_trb_ptr` | function | `drivers/xhci.c:552` | `static xhc_trb_t *xhc_evt_trb_ptr(xhc_trb_t *ev)` |
| `xhc_flush` | function | `drivers/xhci.c:386` | `static void xhc_flush(const void *p, unsigned long len)` |
| `xhc_free_all` | function | `drivers/xhci.c:1464` | `static void xhc_free_all(void)` |
| `xhc_get32` | function | `drivers/xhci.c:334` | `static unsigned xhc_get32(const unsigned char *base, unsigned off)` |
| `xhc_get_config_desc` | function | `drivers/xhci.c:1333` | `static int xhc_get_config_desc(int index, unsigned char *buf, unsigned *len)` |
| `xhc_get_device_desc` | function | `drivers/xhci.c:1316` | `static int xhc_get_device_desc(int index, unsigned char *buf)` |
| `xhc_got` | function | `drivers/xhci.c:1197` | `static int xhc_got(int token)` |
| `xhc_idle` | function | `drivers/xhci.c:393` | `static void xhc_idle(unsigned spin)` |
| `xhc_in_ep` | function | `drivers/xhci.c:413` | `static unsigned char *xhc_in_ep(int ci)` |
| `xhc_in_slot` | function | `drivers/xhci.c:409` | `static unsigned char *xhc_in_slot(void)` |
| `xhc_info` | function | `drivers/xhci.c:1798` | `int xhc_info(unsigned *version, unsigned *slots, unsigned *ports,              unsigned *caplength)` |
| `xhc_init` | function | `drivers/xhci.c:1658` | `int xhc_init(void)` |
| `xhc_inl` | function | `drivers/xhci.c:1458` | `static unsigned xhc_inl(unsigned short port)` |
| `xhc_now_ms` | function | `drivers/xhci.c:375` | `static unsigned long xhc_now_ms(void)` |
| `xhc_op_read32` | function | `drivers/xhci.c:359` | `static unsigned xhc_op_read32(unsigned off)` |
| `xhc_op_write32` | function | `drivers/xhci.c:363` | `static void xhc_op_write32(unsigned off, unsigned val)` |
| `xhc_open_interface` | function | `drivers/xhci.c:863` | `int xhc_open_interface(int index, unsigned cls, unsigned sub, unsigned proto,                    ...` |
| `xhc_outl` | function | `drivers/xhci.c:1454` | `static void xhc_outl(unsigned short port, unsigned val)` |
| `xhc_pending_claim` | function | `drivers/xhci.c:586` | `static int xhc_pending_claim(xhc_trb_t *trb)` |
| `xhc_pending_claim_len` | function | `drivers/xhci.c:570` | `static int xhc_pending_claim_len(xhc_trb_t *trb, unsigned len)` |
| `xhc_pending_drop` | function | `drivers/xhci.c:590` | `static void xhc_pending_drop(int token)` |
| `xhc_pending_t` | struct | `drivers/xhci.c:264` | `` |
| `xhc_poll` | function | `drivers/xhci.c:595` | `int xhc_poll(void)` |
| `xhc_poll_token` | function | `drivers/xhci.c:1252` | `int xhc_poll_token(int token)` |
| `xhc_poll_token_limit` | function | `drivers/xhci.c:1233` | `int xhc_poll_token_limit(int token, unsigned budget_ms)` |
| `xhc_port_count` | function | `drivers/xhci.c:749` | `int xhc_port_count(void)` |
| `xhc_port_reset` | function | `drivers/xhci.c:776` | `int xhc_port_reset(int port)` |
| `xhc_port_state` | function | `drivers/xhci.c:753` | `int xhc_port_state(int port, xhc_port_t *out)` |
| `xhc_probe_note` | function | `drivers/xhci.c:1794` | `const char *xhc_probe_note(void)` |
| `xhc_put16` | function | `drivers/xhci.c:345` | `static void xhc_put16(unsigned char *base, unsigned off, unsigned val)` |
| `xhc_put32` | function | `drivers/xhci.c:327` | `static void xhc_put32(unsigned char *base, unsigned off, unsigned val)` |
| `xhc_put64` | function | `drivers/xhci.c:339` | `static void xhc_put64(unsigned char *base, unsigned off,                       unsigned long long...` |
| `xhc_puttrb` | function | `drivers/xhci.c:350` | `static void xhc_puttrb(xhc_trb_t *trb, unsigned long long param,                        unsigned ...` |
| `xhc_reset_endpoint` | function | `drivers/xhci.c:723` | `int xhc_reset_endpoint(int index, int ep_index)` |
| `xhc_ring_maybe_arm` | function | `drivers/xhci.c:949` | `static void xhc_ring_maybe_arm(xhc_ring_t *ring)` |
| `xhc_ring_t` | struct | `drivers/xhci.c:250` | `` |
| `xhc_ring_wrap` | function | `drivers/xhci.c:936` | `static void xhc_ring_wrap(int index, xhc_ring_t *ring, int ep)` |
| `xhc_run_read32` | function | `drivers/xhci.c:371` | `static unsigned xhc_run_read32(unsigned off)` |
| `xhc_run_write32` | function | `drivers/xhci.c:367` | `static void xhc_run_write32(unsigned off, unsigned val)` |
| `xhc_setup_data` | function | `drivers/xhci.c:1082` | `static void xhc_setup_data(unsigned char *setup, unsigned char type,                            u...` |
| `xhc_setup_nodata` | function | `drivers/xhci.c:1069` | `static void xhc_setup_nodata(unsigned char *setup, unsigned char type,                           ...` |
| `xhc_slot_ctx` | function | `drivers/xhci.c:400` | `static unsigned char *xhc_slot_ctx(int slot)` |
| `xhc_slot_ctx_build` | function | `drivers/xhci.c:439` | `static void xhc_slot_ctx_build(unsigned char *sc, unsigned speed,                                ...` |
| `xhc_slot_doorbell` | function | `drivers/xhci.c:519` | `static void xhc_slot_doorbell(int slot, int ep)` |
| `xhc_start` | function | `drivers/xhci.c:1593` | `static int xhc_start(unsigned contexts)` |
| `xhc_status` | function | `drivers/xhci.c:654` | `static int xhc_status(int token)` |
| `xhc_stride` | function | `drivers/xhci.c:300` | `static unsigned xhc_stride(void)` |
| `xhc_transfer` | function | `drivers/xhci.c:1202` | `int xhc_transfer(int index, int ep_index, void *buf, unsigned len, int *got)` |
| `xhc_transfer_async` | function | `drivers/xhci.c:1222` | `int xhc_transfer_async(int index, int ep_index, void *buf, unsigned len)` |
| `xhc_trb_t` | struct | `drivers/xhci.c:239` | `` |
| `xhc_wait` | function | `drivers/xhci.c:638` | `static int xhc_wait(int token, unsigned budget_ms)` |
| `EXT4_ENCRYPT_FL` | macro | `fs/ext4.c:27` | `#define EXT4_ENCRYPT_FL` |
| `EXT4_EXTENTS_FL` | macro | `fs/ext4.c:25` | `#define EXT4_EXTENTS_FL` |
| `EXT4_EXT_MAGIC` | macro | `fs/ext4.c:20` | `#define EXT4_EXT_MAGIC` |
| `EXT4_EXT_UNINIT` | macro | `fs/ext4.c:29` | `#define EXT4_EXT_UNINIT` |
| `EXT4_INDEX_FL` | macro | `fs/ext4.c:26` | `#define EXT4_INDEX_FL` |
| `EXT4_INLINE_FL` | macro | `fs/ext4.c:28` | `#define EXT4_INLINE_FL` |
| `EXT4_MAGIC` | macro | `fs/ext4.c:19` | `#define EXT4_MAGIC` |
| `EXT4_MBR_LINUX` | macro | `fs/ext4.c:30` | `#define EXT4_MBR_LINUX` |
| `EXT4_SUPER_OFF` | macro | `fs/ext4.c:18` | `#define EXT4_SUPER_OFF` |
| `EXT4_S_IFDIR` | macro | `fs/ext4.c:23` | `#define EXT4_S_IFDIR` |
| `EXT4_S_IFLNK` | macro | `fs/ext4.c:24` | `#define EXT4_S_IFLNK` |
| `EXT4_S_IFMT` | macro | `fs/ext4.c:21` | `#define EXT4_S_IFMT` |
| `EXT4_S_IFREG` | macro | `fs/ext4.c:22` | `#define EXT4_S_IFREG` |
| `ext4_list` | function | `fs/ext4.c:489` | `int ext4_list(const char *imgpath, const char *dirpath,               char names[][EXT4_NAME_MAX ...` |
| `ext4_vfs_close` | function | `fs/ext4.c:688` | `int ext4_vfs_close(void *handle)` |
| `ext4_vfs_fstat` | function | `fs/ext4.c:693` | `int ext4_vfs_fstat(void *handle, unsigned long *size_out)` |
| `ext4_vfs_open` | function | `fs/ext4.c:589` | `int ext4_vfs_open(const char *path, int mode, void **handle)` |
| `ext4_vfs_owner` | function | `fs/ext4.c:700` | `int ext4_vfs_owner(void *handle, unsigned *uid, unsigned *gid)` |
| `ext4_vfs_read` | function | `fs/ext4.c:639` | `int ext4_vfs_read(void *handle, void *buf, unsigned long pos,                   unsigned long len)` |
| `ext4_vfs_readdir` | function | `fs/ext4.c:717` | `static int ext4_vfs_readdir(const char *path, vfs_dirent_t *ents,         int cap)` |
| `ext4_vfs_truncate` | function | `fs/ext4.c:708` | `int ext4_vfs_truncate(void *handle, unsigned long size)` |
| `ext4_vfs_write` | function | `fs/ext4.c:679` | `int ext4_vfs_write(void *handle, const void *buf, unsigned long pos,                    unsigned ...` |
| `ext_dev_base` | function | `fs/ext4.c:813` | `long ext_dev_base(void)` |
| `ext_file_block` | function | `fs/ext4.c:468` | `static int ext_file_block(const fsimg_t *img, const ext_geo_t *g,                           const...` |
| `ext_geo_t` | struct | `fs/ext4.c:44` | `` |
| `ext_ino_t` | struct | `fs/ext4.c:115` | `` |
| `ext_inode_off` | function | `fs/ext4.c:92` | `static int ext_inode_off(const fsimg_t *img, const ext_geo_t *g,                          unsigne...` |
| `ext_ld16` | function | `fs/ext4.c:32` | `static unsigned ext_ld16(const unsigned char *p)` |
| `ext_ld32` | function | `fs/ext4.c:36` | `static unsigned long ext_ld32(const unsigned char *p)` |
| `ext_map` | function | `fs/ext4.c:175` | `static int ext_map(const fsimg_t *img, const ext_geo_t *g,                    const unsigned char...` |
| `ext_map_down` | function | `fs/ext4.c:172` | `static int ext_map_down(const fsimg_t *img, const ext_geo_t *g, const unsigned char *root, unsigned nent, unsigned...` |
| `ext_map_leaf` | function | `fs/ext4.c:215` | `static int ext_map_leaf(const fsimg_t *img, const ext_geo_t *g,                         const uns...` |
| `ext_mbr_entry` | function | `fs/ext4.c:767` | `static int ext_mbr_entry(const unsigned char *mbr, int idx,                          unsigned lon...` |
| `ext_parse_sb` | function | `fs/ext4.c:55` | `static int ext_parse_sb(const fsimg_t *img, ext_geo_t *g)` |
| `ext_read_inode` | function | `fs/ext4.c:124` | `static int ext_read_inode(const fsimg_t *img, const ext_geo_t *g,                           unsig...` |
| `ext_resolve` | function | `fs/ext4.c:360` | `static int ext_resolve(const fsimg_t *img, const ext_geo_t *g,                        const char ...` |
| `ext_scan_dev` | function | `fs/ext4.c:792` | `static int ext_scan_dev(unsigned long total_sec,                         unsigned long *base_out)` |
| `ext_split` | function | `fs/ext4.c:584` | `static int ext_split(const char *path, char *img, char *extp)` |
| `only` | function | `fs/ext4.c:356` | `* listings only ('.' skipped, '..' refused). "" or "/" is root (2). */ static int ext_file_block(const fsimg_t *img...` |
| `FAT_MBR_COUNT_OFF` | macro | `fs/fat32.c:117` | `#define FAT_MBR_COUNT_OFF` |
| `FAT_MBR_ENTRY_SZ` | macro | `fs/fat32.c:113` | `#define FAT_MBR_ENTRY_SZ` |
| `FAT_MBR_GPT_PROT` | macro | `fs/fat32.c:118` | `#define FAT_MBR_GPT_PROT` |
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
| `GETDENTS64_ALIGN` | macro | `fs/kfile.c:938` | `#define GETDENTS64_ALIGN` |
| `GETDENTS64_NAME_OFF` | macro | `fs/kfile.c:937` | `#define GETDENTS64_NAME_OFF` |
| `LINUX_DT_DIR` | macro | `fs/kfile.c:935` | `#define LINUX_DT_DIR` |
| `LINUX_DT_REG` | macro | `fs/kfile.c:936` | `#define LINUX_DT_REG` |
| `directory` | function | `fs/kfile.c:397` | `* empty directory by a directory (-20/-21 for a kind mismatch, -39 for a  * non-empty directory)....` |
| `fs_drop` | function | `fs/kfile.c:74` | `static inline void fs_drop(irqflags_t flags)` |
| `fs_rename_on_minifs` | function | `fs/kfile.c:379` | `static int fs_rename_on_minifs(const char *dst)` |
| `fs_take` | function | `fs/kfile.c:70` | `static inline void fs_take(irqflags_t *flags)` |
| `kevent_create` | function | `fs/kfile.c:152` | `KFILE *kevent_create(unsigned long long initval, int semaphore)` |
| `kevent_read` | function | `fs/kfile.c:167` | `long kevent_read(KFILE *f, unsigned long long *out)` |
| `kevent_readable` | function | `fs/kfile.c:205` | `int kevent_readable(KFILE *f)` |
| `kevent_writable` | function | `fs/kfile.c:210` | `int kevent_writable(KFILE *f)` |
| `kfclose` | function | `fs/kfile.c:486` | `int kfclose(KFILE *f)` |
| `kfflush` | function | `fs/kfile.c:885` | `int kfflush(KFILE *f)` |
| `kfgetc` | function | `fs/kfile.c:547` | `int kfgetc(KFILE *f)` |
| `kfgets` | function | `fs/kfile.c:595` | `char *kfgets(char *buf, int size, KFILE *f)` |
| `kfile_corrupt` | function | `fs/kfile.c:37` | `static int kfile_corrupt(const KFILE *f)` |
| `kfile_getdents64` | function | `fs/kfile.c:964` | `long kfile_getdents64(KFILE *f, char *out, unsigned long cap)` |
| `kfile_load_persistent` | function | `fs/kfile.c:453` | `int kfile_load_persistent(const char *path, char *buf, unsigned cap)` |
| `kfile_nonseekable` | function | `fs/kfile.c:770` | `static int kfile_nonseekable(const KFILE *f)` |
| `kfile_pread` | function | `fs/kfile.c:777` | `long kfile_pread(KFILE *f, char *buf, long cnt, unsigned long long off)` |
| `kfile_pwrite` | function | `fs/kfile.c:824` | `long kfile_pwrite(KFILE *f, const char *buf, long cnt, unsigned long long off)` |
| `kfile_save_persistent` | function | `fs/kfile.c:470` | `int kfile_save_persistent(const char *path, const char *tmp, const char *buf, unsigned len)` |
| `kfile_stderr` | function | `fs/kfile.c:21` | `KFILE *kfile_stderr(void)` |
| `kfile_stdin` | function | `fs/kfile.c:19` | `KFILE *kfile_stdin(void)` |
| `kfile_stdout` | function | `fs/kfile.c:20` | `KFILE *kfile_stdout(void)` |
| `kfile_truncate` | function | `fs/kfile.c:860` | `long kfile_truncate(KFILE *f, unsigned long long size)` |
| `kfopen` | function | `fs/kfile.c:270` | `KFILE *kfopen(const char *path, const char *mode)` |
| `kfopen_dir` | function | `fs/kfile.c:249` | `KFILE *kfopen_dir(const char *resolved)` |
| `kfputc` | function | `fs/kfile.c:919` | `int kfputc(int c, KFILE *f)` |
| `kfputs` | function | `fs/kfile.c:913` | `int kfputs(const char *s, KFILE *f)` |
| `kfread` | function | `fs/kfile.c:616` | `unsigned long kfread(void *ptr, unsigned long size, unsigned long n, KFILE *f)` |
| `kfseek` | function | `fs/kfile.c:745` | `int kfseek(KFILE *f, long offset, int whence)` |
| `kftell` | function | `fs/kfile.c:766` | `long kftell(KFILE *f)` |
| `kfungetc` | function | `fs/kfile.c:609` | `int kfungetc(int c, KFILE *f)` |
| `kfwrite` | function | `fs/kfile.c:672` | `unsigned long kfwrite(const void *ptr, unsigned long size, unsigned long n, KFILE *f)` |
| `kpipe_grow` | function | `fs/kfile.c:222` | `static int kpipe_grow(pipe_ring_t *ring)` |
| `kpipe_is_write_end` | function | `fs/kfile.c:215` | `int kpipe_is_write_end(KFILE *f)` |
| `kpipe_pair` | function | `fs/kfile.c:82` | `int kpipe_pair(KFILE **rend_out, KFILE **wend_out)` |
| `kpipe_state` | function | `fs/kfile.c:134` | `int kpipe_state(KFILE *f, unsigned *avail, unsigned *space, int *wopen, int *ropen)` |
| `krewind` | function | `fs/kfile.c:924` | `void krewind(KFILE *f)` |
| `recovery` | function | `fs/kfile.c:32` | `* halts the machine with no recovery (the DOOM ABI-drift black screen),  * so every public KFILE ...` |
| `CONTENT_VERSIONS` | macro | `fs/minifs.c:18` | `#define CONTENT_VERSIONS` |
| `DE_NAME` | macro | `fs/minifs.c:29` | `#define DE_NAME(de)` |
| `DE_NAME_W` | macro | `fs/minifs.c:30` | `#define DE_NAME_W(de)` |
| `MINIFS_INODE_CRC_OFF` | macro | `fs/minifs.c:148` | `#define MINIFS_INODE_CRC_OFF` |
| `MINIFS_RUN_BLOCKS` | macro | `fs/minifs.c:1338` | `#define MINIFS_RUN_BLOCKS` |
| `blk_free` | function | `fs/minifs.c:118` | `static void blk_free(unsigned char *b)` |
| `blk_new` | function | `fs/minifs.c:38` | `static unsigned char *blk_new(void);` |
| `blocks` | function | `fs/minifs.c:573` | `* blocks (self-protection);` |
| `bm_clear` | function | `fs/minifs.c:227` | `static void bm_clear(unsigned char *bm, unsigned int bit)` |
| `bm_set` | function | `fs/minifs.c:223` | `static void bm_set(unsigned char *bm, unsigned int bit)` |
| `bm_test` | function | `fs/minifs.c:219` | `static int bm_test(unsigned char *bm, unsigned int bit)` |
| `content_changed` | function | `fs/minifs.c:25` | `static void content_changed(int ino)` |
| `div_round_up` | function | `fs/minifs.c:101` | `static unsigned int div_round_up(unsigned int n, unsigned int d)` |
| `first` | function | `fs/minifs.c:574` | `* keep the first (oldest) snapshot. */ void minifs_journal_touch(unsigned int phys)` |
| `fs_access` | function | `fs/minifs.c:1002` | `static int fs_access(const MiniFSInode *in, int want)` |
| `fs_dir_perm` | function | `fs/minifs.c:1008` | `static int fs_dir_perm(int pin, const MiniFSInode *child, int want)` |
| `fs_gid` | function | `fs/minifs.c:999` | `static uint32_t fs_gid(void)` |
| `fs_inode_check` | function | `fs/minifs.c:160` | `static int fs_inode_check(const MiniFSInode *in)` |
| `fs_inode_free_all_blocks` | function | `fs/minifs.c:382` | `static void fs_inode_free_all_blocks(MiniFSInode *inode)` |
| `fs_inode_set_block` | function | `fs/minifs.c:307` | `static int fs_inode_set_block(MiniFSInode *inode, unsigned int logblk,                           ...` |
| `fs_namecmp` | function | `fs/minifs.c:701` | `static int fs_namecmp(const char *a, unsigned char alen, const char *b)` |
| `fs_path_parent` | function | `fs/minifs.c:1019` | `static int fs_path_parent(const char *path, int *pin, char *name)` |
| `fs_read_inode` | function | `fs/minifs.c:185` | `static int fs_read_inode(unsigned int num, MiniFSInode *out)` |
| `fs_root` | function | `fs/minifs.c:1000` | `static int fs_root(void)` |
| `fs_uid` | function | `fs/minifs.c:998` | `static uint32_t fs_uid(void)` |
| `fs_write_inode` | function | `fs/minifs.c:197` | `static int fs_write_inode(unsigned int num, const MiniFSInode *in)` |
| `fs_write_super` | function | `fs/minifs.c:125` | `static int fs_write_super(void)` |
| `instead` | function | `fs/minifs.c:145` | `* kernel stored the same crc at offset 76 instead (byte order the old  * write path used), so a r...` |
| `journal_load_super` | function | `fs/minifs.c:464` | `static void journal_load_super(void)` |
| `journal_save_entries` | function | `fs/minifs.c:496` | `static void journal_save_entries(void)` |
| `journal_save_super` | function | `fs/minifs.c:482` | `static void journal_save_super(unsigned int state)` |
| `minifs_access` | function | `fs/minifs.c:1564` | `int minifs_access(const char *path)` |
| `minifs_access_ino` | function | `fs/minifs.c:1568` | `int minifs_access_ino(int inode_num, int want)` |
| `minifs_alloc_block` | function | `fs/minifs.c:233` | `int minifs_alloc_block(void)` |
| `minifs_alloc_inode` | function | `fs/minifs.c:258` | `int minifs_alloc_inode(void)` |
| `minifs_chmod` | function | `fs/minifs.c:1609` | `int minifs_chmod(const char *path, unsigned short mode)` |
| `minifs_chmod_ino` | function | `fs/minifs.c:1574` | `int minifs_chmod_ino(int ino, unsigned short mode)` |
| `minifs_chown` | function | `fs/minifs.c:1613` | `int minifs_chown(const char *path, unsigned int uid, unsigned int gid)` |
| `minifs_chown_ino` | function | `fs/minifs.c:1584` | `int minifs_chown_ino(int ino, unsigned int uid, unsigned int gid)` |
| `minifs_compress` | function | `fs/minifs.c:53` | `unsigned int minifs_compress(const void *src, unsigned int src_len,                              ...` |
| `minifs_content_version` | function | `fs/minifs.c:21` | `unsigned minifs_content_version(int ino)` |
| `minifs_crc16` | function | `fs/minifs.c:75` | `static unsigned short minifs_crc16(const void *data, unsigned int len)` |
| `minifs_crc32` | function | `fs/minifs.c:87` | `static unsigned int minifs_crc32(const void *data, unsigned int len)` |
| `minifs_create` | function | `fs/minifs.c:1028` | `int minifs_create(const char *path, unsigned short mode)` |
| `minifs_decompress` | function | `fs/minifs.c:64` | `unsigned int minifs_decompress(const void *src, unsigned int src_len,                            ...` |
| `minifs_dir_add_entry` | function | `fs/minifs.c:740` | `int minifs_dir_add_entry(int dir_ino, const char *name, int child_ino,                           ...` |
| `minifs_dir_is_empty` | function | `fs/minifs.c:1213` | `static int minifs_dir_is_empty(int dir_ino)` |
| `minifs_dir_lookup` | function | `fs/minifs.c:710` | `int minifs_dir_lookup(int dir_ino, const char *name)` |
| `minifs_dir_read` | function | `fs/minifs.c:909` | `int minifs_dir_read(int dir_ino, int index, MiniFSDirEntry *out, char *name_out)` |
| `minifs_dir_remove_entry` | function | `fs/minifs.c:878` | `int minifs_dir_remove_entry(int dir_ino, const char *name)` |
| `minifs_file_close` | function | `fs/minifs.c:1815` | `int minifs_file_close(MiniFSFile *f)` |
| `minifs_file_open` | function | `fs/minifs.c:1801` | `MiniFSFile *minifs_file_open(int inode_num, int flags)` |
| `minifs_free_block` | function | `fs/minifs.c:250` | `void minifs_free_block(unsigned int block)` |
| `minifs_free_inode` | function | `fs/minifs.c:270` | `void minifs_free_inode(int num)` |
| `minifs_get_lba_start` | function | `fs/minifs.c:1627` | `unsigned int minifs_get_lba_start(void)` |
| `minifs_get_total_blocks` | function | `fs/minifs.c:1822` | `unsigned int minifs_get_total_blocks(void)` |
| `minifs_init` | function | `fs/minifs.c:1619` | `void minifs_init(void)` |
| `minifs_inode_alloc_block` | function | `fs/minifs.c:361` | `int minifs_inode_alloc_block(MiniFSInode *inode, unsigned int logblk)` |
| `minifs_inode_get_block` | function | `fs/minifs.c:278` | `int minifs_inode_get_block(MiniFSInode *inode, unsigned int logblk,                            un...` |
| `minifs_is_mounted` | function | `fs/minifs.c:1628` | `int minifs_is_mounted(void)` |
| `minifs_journal_abort` | function | `fs/minifs.c:549` | `void minifs_journal_abort(void)` |
| `minifs_journal_add_block` | function | `fs/minifs.c:522` | `void minifs_journal_add_block(unsigned int block)` |
| `minifs_journal_begin` | function | `fs/minifs.c:513` | `void minifs_journal_begin(unsigned int txn_id)` |
| `minifs_journal_clear` | function | `fs/minifs.c:539` | `void minifs_journal_clear(void)` |
| `minifs_journal_commit` | function | `fs/minifs.c:529` | `int minifs_journal_commit(unsigned int txn_id)` |
| `minifs_journal_recover` | function | `fs/minifs.c:615` | `void minifs_journal_recover(void)` |
| `minifs_journal_touch` | function | `fs/minifs.c:32` | `void minifs_journal_touch(unsigned int phys);` |
| `minifs_mkdir` | function | `fs/minifs.c:1084` | `int minifs_mkdir(const char *path, unsigned short mode)` |
| `minifs_mount` | function | `fs/minifs.c:1636` | `int minifs_mount(void)` |
| `minifs_read` | function | `fs/minifs.c:1376` | `int minifs_read(int inode_num, void *buf, unsigned int offset, unsigned int len)` |
| `minifs_read_runs` | function | `fs/minifs.c:1360` | `static int minifs_read_runs(MiniFSInode *inode, unsigned char *dst,                             u...` |
| `minifs_rename` | function | `fs/minifs.c:1240` | `int minifs_rename(const char *oldpath, const char *newpath)` |
| `minifs_resolve_path` | function | `fs/minifs.c:959` | `int minifs_resolve_path(const char *path)` |
| `minifs_rmdir` | function | `fs/minifs.c:1292` | `int minifs_rmdir(const char *path)` |
| `minifs_set_times` | function | `fs/minifs.c:1596` | `int minifs_set_times(int ino, unsigned int atime, unsigned int mtime)` |
| `minifs_split_parent` | function | `fs/minifs.c:1184` | `static int minifs_split_parent(const char *path, char *parent_out,                               ...` |
| `minifs_stat` | function | `fs/minifs.c:1560` | `int minifs_stat(int inode_num, MiniFSInode *out)` |
| `minifs_sync` | function | `fs/minifs.c:1786` | `int minifs_sync(void)` |
| `minifs_truncate` | function | `fs/minifs.c:1542` | `int minifs_truncate(int inode_num, unsigned int new_size)` |
| `minifs_unlink` | function | `fs/minifs.c:1136` | `int minifs_unlink(const char *path)` |
| `minifs_usage` | function | `fs/minifs.c:1827` | `void minifs_usage(unsigned int *free_b, unsigned int *total_b,                   unsigned int *fr...` |
| `minifs_write` | function | `fs/minifs.c:1453` | `int minifs_write(int inode_num, const void *buf, unsigned int offset,                  unsigned i...` |
| `returns` | function | `fs/minifs.c:110` | `* overflowed the slot and smashed returns (measured ring-0 #UD on  * lua->lua->cp). Every scratch...` |
| `roundup4` | function | `fs/minifs.c:99` | `static unsigned int roundup4(unsigned int v)` |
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
| `PROCFS_DECIMAL` | macro | `fs/procfs.c:20` | `#define PROCFS_DECIMAL` |
| `PROCFS_FILE_MAX` | macro | `fs/procfs.c:15` | `#define PROCFS_FILE_MAX` |
| `PROCFS_KB` | macro | `fs/procfs.c:17` | `#define PROCFS_KB` |
| `PROCFS_PAGE` | macro | `fs/procfs.c:16` | `#define PROCFS_PAGE` |
| `PROCFS_ROOT` | macro | `fs/procfs.c:13` | `#define PROCFS_ROOT` |
| `PROCFS_SELF` | macro | `fs/procfs.c:14` | `#define PROCFS_SELF` |
| `PROCFS_USEC` | macro | `fs/procfs.c:18` | `#define PROCFS_USEC` |
| `PROCFS_USEC_CENTI` | macro | `fs/procfs.c:19` | `#define PROCFS_USEC_CENTI` |
| `entry_find` | function | `fs/procfs.c:184` | `static const proc_entry_t *entry_find(const proc_entry_t *list, unsigned count, const char *name)` |
| `facts_of` | function | `fs/procfs.c:54` | `static void facts_of(int pid, proc_facts_t *out)` |
| `lookup` | function | `fs/procfs.c:209` | `static const proc_entry_t *lookup(const char *name, int *pid)` |
| `own_process` | function | `fs/procfs.c:192` | `static int own_process(void)` |
| `parse_pid` | function | `fs/procfs.c:197` | `static const char *parse_pid(const char *s, int *pid)` |
| `proc_entry_t` | struct | `fs/procfs.c:30` | `` |
| `proc_facts_t` | struct | `fs/procfs.c:37` | `` |
| `proc_text_t` | struct | `fs/procfs.c:22` | `` |
| `procfs_kfopen` | function | `fs/procfs.c:240` | `int procfs_kfopen(const char *path, int reading, KFILE **out)` |
| `snapshot` | function | `fs/procfs.c:221` | `static KFILE *snapshot(const proc_entry_t *e, int pid)` |
| `state_letter` | function | `fs/procfs.c:45` | `static char state_letter(int state)` |
| `write_cmdline` | function | `fs/procfs.c:76` | `static unsigned write_cmdline(const proc_text_t *t)` |
| `write_comm` | function | `fs/procfs.c:80` | `static unsigned write_comm(const proc_text_t *t)` |
| `write_cpuinfo` | function | `fs/procfs.c:134` | `static unsigned write_cpuinfo(const proc_text_t *t)` |
| `write_filesystems` | function | `fs/procfs.c:168` | `static unsigned write_filesystems(const proc_text_t *t)` |
| `write_loadavg` | function | `fs/procfs.c:154` | `static unsigned write_loadavg(const proc_text_t *t)` |
| `write_maps` | function | `fs/procfs.c:121` | `static unsigned write_maps(const proc_text_t *t)` |
| `write_meminfo` | function | `fs/procfs.c:125` | `static unsigned write_meminfo(const proc_text_t *t)` |
| `write_stat` | function | `fs/procfs.c:87` | `static unsigned write_stat(const proc_text_t *t)` |
| `write_statm` | function | `fs/procfs.c:102` | `static unsigned write_statm(const proc_text_t *t)` |
| `write_status` | function | `fs/procfs.c:110` | `static unsigned write_status(const proc_text_t *t)` |
| `write_uptime` | function | `fs/procfs.c:148` | `static unsigned write_uptime(const proc_text_t *t)` |
| `write_version` | function | `fs/procfs.c:164` | `static unsigned write_version(const proc_text_t *t)` |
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
| `ARCH_ARM64_HAL_IO_H` | macro | `headers/arch/arm64/hal_io.h:3` | `#define ARCH_ARM64_HAL_IO_H` |
| `hal_mmio_mb` | function | `headers/arch/arm64/hal_io.h:20` | `static inline void hal_mmio_mb(void)` |
| `hal_mmio_rmb` | function | `headers/arch/arm64/hal_io.h:15` | `static inline void hal_mmio_rmb(void)` |
| `hal_mmio_wmb` | function | `headers/arch/arm64/hal_io.h:10` | `static inline void hal_mmio_wmb(void)` |
| `ARCH_ARM64_MACHINE_H` | macro | `headers/arch/arm64/machine.h:3` | `#define ARCH_ARM64_MACHINE_H` |
| `ISAR0_FIELD` | macro | `headers/arch/arm64/machine.h:132` | `#define ISAR0_FIELD` |
| `ISAR0_RNDR_SHIFT` | macro | `headers/arch/arm64/machine.h:131` | `#define ISAR0_RNDR_SHIFT` |
| `PORT_ARGS` | macro | `headers/arch/arm64/machine.h:27` | `#define PORT_ARGS(f)` |
| `PORT_EM_MACHINE` | macro | `headers/arch/arm64/machine.h:7` | `#define PORT_EM_MACHINE` |
| `PORT_HIGH_GB` | macro | `headers/arch/arm64/machine.h:15` | `#define PORT_HIGH_GB` |
| `PORT_HWCAP` | macro | `headers/arch/arm64/machine.h:10` | `#define PORT_HWCAP` |
| `PORT_LOW_START` | macro | `headers/arch/arm64/machine.h:17` | `#define PORT_LOW_START` |
| `PORT_MAP_GB` | macro | `headers/arch/arm64/machine.h:14` | `#define PORT_MAP_GB` |
| `PORT_NR_ARG` | macro | `headers/arch/arm64/machine.h:28` | `#define PORT_NR_ARG` |
| `PORT_RETURN_ADDRESS` | macro | `headers/arch/arm64/machine.h:29` | `#define PORT_RETURN_ADDRESS(f)` |
| `PORT_UTS_MACHINE` | macro | `headers/arch/arm64/machine.h:8` | `#define PORT_UTS_MACHINE` |
| `PTE_ACCESSED` | macro | `headers/arch/arm64/machine.h:50` | `#define PTE_ACCESSED` |
| `PTE_ADDR_BITS` | macro | `headers/arch/arm64/machine.h:45` | `#define PTE_ADDR_BITS` |
| `PTE_ATTR` | macro | `headers/arch/arm64/machine.h:46` | `#define PTE_ATTR(i)` |
| `PTE_BORROWED` | macro | `headers/arch/arm64/machine.h:55` | `#define PTE_BORROWED` |
| `PTE_INNER_SHARED` | macro | `headers/arch/arm64/machine.h:49` | `#define PTE_INNER_SHARED` |
| `PTE_NORMAL` | macro | `headers/arch/arm64/machine.h:56` | `#define PTE_NORMAL` |
| `PTE_PXN` | macro | `headers/arch/arm64/machine.h:51` | `#define PTE_PXN` |
| `PTE_READONLY` | macro | `headers/arch/arm64/machine.h:48` | `#define PTE_READONLY` |
| `PTE_TABLE_BITS` | macro | `headers/arch/arm64/machine.h:44` | `#define PTE_TABLE_BITS` |
| `PTE_USER` | macro | `headers/arch/arm64/machine.h:47` | `#define PTE_USER` |
| `PTE_UXN` | macro | `headers/arch/arm64/machine.h:52` | `#define PTE_UXN` |
| `PTE_VALID` | macro | `headers/arch/arm64/machine.h:43` | `#define PTE_VALID` |
| `port_code_clean` | function | `headers/arch/arm64/machine.h:118` | `static inline void port_code_clean(const unsigned char *page, unsigned long bytes)` |
| `port_code_sync` | function | `headers/arch/arm64/machine.h:122` | `static inline void port_code_sync(void)` |
| `port_cpu_random` | function | `headers/arch/arm64/machine.h:143` | `static inline int port_cpu_random(unsigned long *out)` |
| `port_cpu_random_present` | function | `headers/arch/arm64/machine.h:134` | `static inline int port_cpu_random_present(void)` |
| `port_frame_t` | struct | `headers/arch/arm64/machine.h:20` | `` |
| `port_own_call` | function | `headers/arch/arm64/machine.h:151` | `static inline int port_own_call(long nr, long *result)` |
| `port_percpu_set` | function | `headers/arch/arm64/machine.h:127` | `static inline void port_percpu_set(const void *self)` |
| `port_pte_sync` | function | `headers/arch/arm64/machine.h:97` | `static inline void port_pte_sync(void)` |
| `port_tlb_flush_all` | function | `headers/arch/arm64/machine.h:105` | `static inline void port_tlb_flush_all(void)` |
| `port_tlb_flush_page` | function | `headers/arch/arm64/machine.h:101` | `static inline void port_tlb_flush_page(unsigned long va)` |
| `port_translate_with` | function | `headers/arch/arm64/machine.h:111` | `static inline void port_translate_with(const unsigned long *l1)` |
| `port_user_regs_get` | function | `headers/arch/arm64/machine.h:32` | `static inline void port_user_regs_get(const port_frame_t *f, unsigned long *sp, unsigned long *tls)` |
| `port_user_regs_start` | function | `headers/arch/arm64/machine.h:38` | `static inline void port_user_regs_start(port_frame_t *f, unsigned long entry, unsigned long sp)` |
| `pte_address` | function | `headers/arch/arm64/machine.h:58` | `static inline unsigned long pte_address(unsigned long pte)` |
| `pte_executable` | function | `headers/arch/arm64/machine.h:72` | `static inline int pte_executable(unsigned long pte)` |
| `pte_kernel_code` | function | `headers/arch/arm64/machine.h:92` | `static inline unsigned long pte_kernel_code(unsigned long pa)` |

Next: [SYMBOLS_p6.md](SYMBOLS_p6.md)
