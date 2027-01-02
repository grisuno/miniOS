# Symbols (page 4 of 36)
Previous: [SYMBOLS_p3.md](SYMBOLS_p3.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `PCM2_DMA_ADDR` | macro | `drivers/pcm2.c:52` | `#define PCM2_DMA_ADDR` |
| `PCM2_DMA_CH1_ADDR` | macro | `drivers/pcm2.c:44` | `#define PCM2_DMA_CH1_ADDR` |
| `PCM2_DMA_CH1_CNT` | macro | `drivers/pcm2.c:45` | `#define PCM2_DMA_CH1_CNT` |
| `PCM2_DMA_CH1_MASK` | macro | `drivers/pcm2.c:49` | `#define PCM2_DMA_CH1_MASK` |
| `PCM2_DMA_CH1_PAGE` | macro | `drivers/pcm2.c:46` | `#define PCM2_DMA_CH1_PAGE` |
| `PCM2_DMA_CH1_SINGLE` | macro | `drivers/pcm2.c:43` | `#define PCM2_DMA_CH1_SINGLE` |
| `PCM2_DMA_CH1_UNMASK` | macro | `drivers/pcm2.c:50` | `#define PCM2_DMA_CH1_UNMASK` |
| `PCM2_DMA_COUNT` | macro | `drivers/pcm2.c:53` | `#define PCM2_DMA_COUNT` |
| `PCM2_DMA_FF_CLR` | macro | `drivers/pcm2.c:48` | `#define PCM2_DMA_FF_CLR` |
| `PCM2_DMA_MASK` | macro | `drivers/pcm2.c:47` | `#define PCM2_DMA_MASK` |
| `PCM2_DMA_MODE_PORT` | macro | `drivers/pcm2.c:42` | `#define PCM2_DMA_MODE_PORT` |
| `PCM2_DSP_RESET` | macro | `drivers/pcm2.c:27` | `#define PCM2_DSP_RESET` |
| `PCM2_DSP_STATUS` | macro | `drivers/pcm2.c:29` | `#define PCM2_DSP_STATUS` |
| `PCM2_DSP_WRITE_DATA` | macro | `drivers/pcm2.c:28` | `#define PCM2_DSP_WRITE_DATA` |
| `PCM2_IRQ_ACK` | macro | `drivers/pcm2.c:30` | `#define PCM2_IRQ_ACK` |
| `PCM2_PROBE_WAIT` | macro | `drivers/pcm2.c:55` | `#define PCM2_PROBE_WAIT` |
| `PCM2_READY_MASK` | macro | `drivers/pcm2.c:54` | `#define PCM2_READY_MASK` |
| `PCM2_SILENCE` | macro | `drivers/pcm2.c:56` | `#define PCM2_SILENCE` |
| `loop` | function | `drivers/pcm2.c:150` | `* loop (the auto-init livelock is structurally impossible here). The IRQ  * path rejects a stray ...` |
| `pcm2_active` | function | `drivers/pcm2.c:179` | `int pcm2_active(void)` |
| `pcm2_arm_block` | function | `drivers/pcm2.c:135` | `static void pcm2_arm_block(void)` |
| `pcm2_close` | function | `drivers/pcm2.c:282` | `void pcm2_close(int owner)` |
| `pcm2_cmd` | function | `drivers/pcm2.c:90` | `static void pcm2_cmd(unsigned char c)` |
| `pcm2_counters` | function | `drivers/pcm2.c:318` | `void pcm2_counters(pcm2_counters_t *out)` |
| `pcm2_dma` | function | `drivers/pcm2.c:79` | `static unsigned char *pcm2_dma(void)` |
| `pcm2_dma_program` | function | `drivers/pcm2.c:95` | `static void pcm2_dma_program(void)` |
| `pcm2_dma_stop` | function | `drivers/pcm2.c:108` | `static void pcm2_dma_stop(void)` |
| `pcm2_dsp_play` | function | `drivers/pcm2.c:112` | `static void pcm2_dsp_play(void)` |
| `pcm2_irq` | function | `drivers/pcm2.c:293` | `void pcm2_irq(void)` |
| `pcm2_open` | function | `drivers/pcm2.c:183` | `int pcm2_open(unsigned flags, int owner)` |
| `pcm2_owner_live` | function | `drivers/pcm2.c:221` | `static int pcm2_owner_live(void)` |
| `pcm2_poll` | function | `drivers/pcm2.c:306` | `void pcm2_poll(void)` |
| `pcm2_release_locked` | function | `drivers/pcm2.c:226` | `static void pcm2_release_locked(void)` |
| `pcm2_wait_write` | function | `drivers/pcm2.c:83` | `static int pcm2_wait_write(void)` |
| `pcm2_wake_owner` | function | `drivers/pcm2.c:122` | `static void pcm2_wake_owner(void)` |
| `pcm2_write` | function | `drivers/pcm2.c:235` | `int pcm2_write(const unsigned char *user, unsigned len, int owner)` |
| `PCSPK_MAX_FREQ` | macro | `drivers/pcspk.c:20` | `#define PCSPK_MAX_FREQ` |
| `PCSPK_MIN_FREQ` | macro | `drivers/pcspk.c:19` | `#define PCSPK_MIN_FREQ` |
| `PIT_CH2_CMD` | macro | `drivers/pcspk.c:15` | `#define PIT_CH2_CMD` |
| `PIT_CH2_DATA` | macro | `drivers/pcspk.c:14` | `#define PIT_CH2_DATA` |
| `PIT_FREQ` | macro | `drivers/pcspk.c:17` | `#define PIT_FREQ` |
| `SPEAKER_DATA_BIT` | macro | `drivers/pcspk.c:22` | `#define SPEAKER_DATA_BIT` |
| `SPEAKER_ENABLE_BITS` | macro | `drivers/pcspk.c:24` | `#define SPEAKER_ENABLE_BITS` |
| `SPEAKER_GATE_BIT` | macro | `drivers/pcspk.c:23` | `#define SPEAKER_GATE_BIT` |
| `SPEAKER_PORT` | macro | `drivers/pcspk.c:16` | `#define SPEAKER_PORT` |
| `pcspk_gate` | function | `drivers/pcspk.c:37` | `static void pcspk_gate(unsigned on)` |
| `pcspk_get_volume` | function | `drivers/pcspk.c:94` | `unsigned pcspk_get_volume(void)` |
| `pcspk_init` | function | `drivers/pcspk.c:82` | `void pcspk_init(void)` |
| `pcspk_off` | function | `drivers/pcspk.c:114` | `void pcspk_off(void)` |
| `pcspk_ops_get_volume` | function | `drivers/pcspk.c:58` | `static unsigned pcspk_ops_get_volume(device_t *dev)` |
| `pcspk_ops_off` | function | `drivers/pcspk.c:48` | `static void pcspk_ops_off(device_t *dev)` |
| `pcspk_ops_set_volume` | function | `drivers/pcspk.c:53` | `static void pcspk_ops_set_volume(device_t *dev, unsigned vol)` |
| `pcspk_ops_tone` | function | `drivers/pcspk.c:43` | `static void pcspk_ops_tone(device_t *dev, unsigned freq)` |
| `pcspk_release` | function | `drivers/pcspk.c:123` | `void pcspk_release(int pid)` |
| `pcspk_set_owner` | function | `drivers/pcspk.c:119` | `void pcspk_set_owner(int pid)` |
| `pcspk_set_volume` | function | `drivers/pcspk.c:90` | `void pcspk_set_volume(unsigned volume)` |
| `pcspk_tone` | function | `drivers/pcspk.c:98` | `void pcspk_tone(unsigned freq)` |
| `RTC_BCD_FLAG` | macro | `drivers/rtc.c:22` | `#define RTC_BCD_FLAG` |
| `RTC_CMOS_ADDR` | macro | `drivers/rtc.c:9` | `#define RTC_CMOS_ADDR` |
| `RTC_CMOS_DATA` | macro | `drivers/rtc.c:10` | `#define RTC_CMOS_DATA` |
| `RTC_HOUR_MAX` | macro | `drivers/rtc.c:25` | `#define RTC_HOUR_MAX` |
| `RTC_HOUR_MIN` | macro | `drivers/rtc.c:24` | `#define RTC_HOUR_MIN` |
| `RTC_MIN_MAX` | macro | `drivers/rtc.c:27` | `#define RTC_MIN_MAX` |
| `RTC_MIN_MIN` | macro | `drivers/rtc.c:26` | `#define RTC_MIN_MIN` |
| `RTC_REG_DAY` | macro | `drivers/rtc.c:15` | `#define RTC_REG_DAY` |
| `RTC_REG_HOUR` | macro | `drivers/rtc.c:14` | `#define RTC_REG_HOUR` |
| `RTC_REG_MIN` | macro | `drivers/rtc.c:13` | `#define RTC_REG_MIN` |
| `RTC_REG_MON` | macro | `drivers/rtc.c:16` | `#define RTC_REG_MON` |
| `RTC_REG_SEC` | macro | `drivers/rtc.c:12` | `#define RTC_REG_SEC` |
| `RTC_REG_STATUS_A` | macro | `drivers/rtc.c:18` | `#define RTC_REG_STATUS_A` |
| `RTC_REG_STATUS_B` | macro | `drivers/rtc.c:19` | `#define RTC_REG_STATUS_B` |
| `RTC_REG_YEAR` | macro | `drivers/rtc.c:17` | `#define RTC_REG_YEAR` |
| `RTC_SEC_MAX` | macro | `drivers/rtc.c:29` | `#define RTC_SEC_MAX` |
| `RTC_SEC_MIN` | macro | `drivers/rtc.c:28` | `#define RTC_SEC_MIN` |
| `RTC_UPDATE_IN_PROGRESS` | macro | `drivers/rtc.c:21` | `#define RTC_UPDATE_IN_PROGRESS` |
| `RTC_UPDATE_WAIT` | macro | `drivers/rtc.c:33` | `#define RTC_UPDATE_WAIT` |
| `rtc_cmos_read` | function | `drivers/rtc.c:35` | `static inline unsigned char rtc_cmos_read(unsigned char reg)` |
| `rtc_from_bcd` | function | `drivers/rtc.c:40` | `static int rtc_from_bcd(unsigned char v)` |
| `rtc_month_len` | function | `drivers/rtc.c:68` | `static int rtc_month_len(long full_year, long mon)` |
| `rtc_read_date` | function | `drivers/rtc.c:78` | `int rtc_read_date(int *year, int *mon, int *day)` |
| `rtc_read_tod` | function | `drivers/rtc.c:44` | `int rtc_read_tod(int *hour, int *min, int *sec)` |
| `rtc_wall_seconds` | function | `drivers/rtc.c:102` | `int rtc_wall_seconds(unsigned long *out)` |
| `DMA_CH1_ADDR` | macro | `drivers/sb16.c:75` | `#define DMA_CH1_ADDR` |
| `DMA_CH1_CNT` | macro | `drivers/sb16.c:76` | `#define DMA_CH1_CNT` |
| `DMA_CH1_MASK` | macro | `drivers/sb16.c:81` | `#define DMA_CH1_MASK` |
| `DMA_CH1_PAGE` | macro | `drivers/sb16.c:77` | `#define DMA_CH1_PAGE` |
| `DMA_CH1_SINGLE_READ` | macro | `drivers/sb16.c:68` | `#define DMA_CH1_SINGLE_READ` |
| `DMA_CH1_UNMASK` | macro | `drivers/sb16.c:80` | `#define DMA_CH1_UNMASK` |
| `DMA_FF_CLR` | macro | `drivers/sb16.c:79` | `#define DMA_FF_CLR` |
| `DMA_MASK` | macro | `drivers/sb16.c:78` | `#define DMA_MASK` |
| `DMA_MODE_PORT` | macro | `drivers/sb16.c:67` | `#define DMA_MODE_PORT` |
| `IRQ` | function | `drivers/sb16.c:22` | `* QEMU audio backends never raise the completion IRQ (they only consume once * their engine buffer drains, which a...` |
| `SB16_BASE_PORT` | macro | `drivers/sb16.c:48` | `#define SB16_BASE_PORT` |
| `SB16_BUF` | macro | `drivers/sb16.c:85` | `#define SB16_BUF` |
| `SB16_CMD_PLAY8` | macro | `drivers/sb16.c:57` | `#define SB16_CMD_PLAY8` |
| `SB16_CMD_READ_VER` | macro | `drivers/sb16.c:55` | `#define SB16_CMD_READ_VER` |
| `SB16_CMD_SET_FREQ` | macro | `drivers/sb16.c:56` | `#define SB16_CMD_SET_FREQ` |
| `SB16_CMD_SPK_OFF` | macro | `drivers/sb16.c:59` | `#define SB16_CMD_SPK_OFF` |
| `SB16_CMD_SPK_ON` | macro | `drivers/sb16.c:58` | `#define SB16_CMD_SPK_ON` |
| `SB16_DMA_BUF0` | macro | `drivers/sb16.c:83` | `#define SB16_DMA_BUF0` |
| `SB16_DSP_RDSTATUS` | macro | `drivers/sb16.c:61` | `#define SB16_DSP_RDSTATUS` |
| `SB16_DSP_READY_MASK` | macro | `drivers/sb16.c:73` | `#define SB16_DSP_READY_MASK` |
| `SB16_DSP_READ_DATA` | macro | `drivers/sb16.c:50` | `#define SB16_DSP_READ_DATA` |
| `SB16_DSP_RESET` | macro | `drivers/sb16.c:49` | `#define SB16_DSP_RESET` |
| `SB16_DSP_STATUS` | macro | `drivers/sb16.c:52` | `#define SB16_DSP_STATUS` |
| `SB16_DSP_WRITE_DATA` | macro | `drivers/sb16.c:51` | `#define SB16_DSP_WRITE_DATA` |
| `SB16_FREQ_HI` | macro | `drivers/sb16.c:71` | `#define SB16_FREQ_HI` |
| `SB16_FREQ_LO` | macro | `drivers/sb16.c:70` | `#define SB16_FREQ_LO` |
| `SB16_IRQ_ACK` | macro | `drivers/sb16.c:53` | `#define SB16_IRQ_ACK` |
| `SB16_MODE_PCM` | macro | `drivers/sb16.c:89` | `#define SB16_MODE_PCM` |
| `SB16_MODE_TONE` | macro | `drivers/sb16.c:88` | `#define SB16_MODE_TONE` |
| `SB16_SILENCE_SLOT` | macro | `drivers/sb16.c:84` | `#define SB16_SILENCE_SLOT` |
| `SB16_SQ_CYCLE` | macro | `drivers/sb16.c:91` | `#define SB16_SQ_CYCLE` |
| `pending` | function | `drivers/sb16.c:535` | `* reading without it eats whatever byte happens to be pending (or * times out), so the probe used to fail or misread...` |
| `sb16_arm` | function | `drivers/sb16.c:355` | `static void sb16_arm(int from_irq)` |
| `sb16_cmd` | function | `drivers/sb16.c:282` | `static void sb16_cmd(unsigned char c)` |
| `sb16_counters` | function | `drivers/sb16.c:479` | `void sb16_counters(sb16_counters_t *out)` |
| `sb16_dma_play` | function | `drivers/sb16.c:323` | `static void sb16_dma_play(unsigned addr, unsigned len)` |
| `sb16_init` | function | `drivers/sb16.c:530` | `int sb16_init(void)` |
| `sb16_irq` | function | `drivers/sb16.c:449` | `void sb16_irq(void)` |
| `sb16_kring_reset` | function | `drivers/sb16.c:118` | `static void sb16_kring_reset(void)` |
| `sb16_legacy_busy` | function | `drivers/sb16.c:472` | `int sb16_legacy_busy(void)` |
| `sb16_mix_all` | function | `drivers/sb16.c:194` | `static void sb16_mix_all(void)` |
| `sb16_mode_active` | function | `drivers/sb16.c:467` | `int sb16_mode_active(void)` |
| `sb16_ops_pcm_close` | function | `drivers/sb16.c:498` | `static void sb16_ops_pcm_close(device_t *dev)` |
| `sb16_ops_pcm_open` | function | `drivers/sb16.c:491` | `static void sb16_ops_pcm_open(device_t *dev)` |
| `sb16_ops_pcm_submit` | function | `drivers/sb16.c:505` | `static int sb16_ops_pcm_submit(device_t *dev, const unsigned char *pcm, unsigned len)` |
| `sb16_ops_present` | function | `drivers/sb16.c:484` | `static int sb16_ops_present(device_t *dev)` |
| `sb16_pcm_close` | function | `drivers/sb16.c:422` | `void sb16_pcm_close(void)` |
| `sb16_pcm_open` | function | `drivers/sb16.c:398` | `void sb16_pcm_open(void)` |
| `sb16_pcm_submit` | function | `drivers/sb16.c:431` | `int sb16_pcm_submit(const unsigned char *pcm, unsigned len)` |
| `sb16_poll` | function | `drivers/sb16.c:457` | `void sb16_poll(void)` |
| `sb16_present` | function | `drivers/sb16.c:380` | `int sb16_present(void)` |
| `sb16_pump` | function | `drivers/sb16.c:236` | `void sb16_pump(void)` |
| `sb16_read_data` | function | `drivers/sb16.c:287` | `static int sb16_read_data(unsigned char *out)` |
| `sb16_refill` | function | `drivers/sb16.c:339` | `static void sb16_refill(int slot_index)` |
| `sb16_reset_dsp` | function | `drivers/sb16.c:297` | `static int sb16_reset_dsp(void)` |
| `sb16_ring_free` | function | `drivers/sb16.c:466` | `unsigned sb16_ring_free(void)` |
| `sb16_slot` | function | `drivers/sb16.c:130` | `static unsigned char *sb16_slot(unsigned i)` |
| `sb16_stream_close` | function | `drivers/sb16.c:154` | `void sb16_stream_close(int id)` |
| `sb16_stream_count` | function | `drivers/sb16.c:183` | `int sb16_stream_count(void)` |
| `sb16_stream_open` | function | `drivers/sb16.c:138` | `int sb16_stream_open(void)` |
| `sb16_stream_submit` | function | `drivers/sb16.c:162` | `int sb16_stream_submit(int id, const unsigned char *pcm, unsigned len)` |
| `sb16_stream_volume` | function | `drivers/sb16.c:177` | `void sb16_stream_volume(int id, unsigned char vol)` |
| `sb16_tone` | function | `drivers/sb16.c:382` | `void sb16_tone(unsigned freq)` |
| `sb16_wait_write` | function | `drivers/sb16.c:278` | `static int sb16_wait_write(void)` |
| `UBK_BULK_BURST` | macro | `drivers/usbblk.c:64` | `#define UBK_BULK_BURST` |
| `UBK_BULK_INTERVAL` | macro | `drivers/usbblk.c:63` | `#define UBK_BULK_INTERVAL` |
| `UBK_CBW_FLAG_IN` | macro | `drivers/usbblk.c:24` | `#define UBK_CBW_FLAG_IN` |
| `UBK_CBW_LEN` | macro | `drivers/usbblk.c:22` | `#define UBK_CBW_LEN` |
| `UBK_CBW_SIG` | macro | `drivers/usbblk.c:23` | `#define UBK_CBW_SIG` |
| `UBK_CDB6_LEN` | macro | `drivers/usbblk.c:181` | `#define UBK_CDB6_LEN` |
| `UBK_CDB_LEN` | macro | `drivers/usbblk.c:79` | `#define UBK_CDB_LEN` |
| `UBK_CLEAR_FEATURE` | macro | `drivers/usbblk.c:149` | `#define UBK_CLEAR_FEATURE` |
| `UBK_CSW_LEN` | macro | `drivers/usbblk.c:27` | `#define UBK_CSW_LEN` |
| `UBK_CSW_SIG` | macro | `drivers/usbblk.c:28` | `#define UBK_CSW_SIG` |
| `UBK_CSW_STATUS_FAILED` | macro | `drivers/usbblk.c:30` | `#define UBK_CSW_STATUS_FAILED` |
| `UBK_CSW_STATUS_PASSED` | macro | `drivers/usbblk.c:29` | `#define UBK_CSW_STATUS_PASSED` |
| `UBK_ENDP_HALT` | macro | `drivers/usbblk.c:150` | `#define UBK_ENDP_HALT` |
| `UBK_MAX_XFER_BLOCKS` | macro | `drivers/usbblk.c:70` | `#define UBK_MAX_XFER_BLOCKS` |
| `UBK_MS_RESET` | macro | `drivers/usbblk.c:148` | `#define UBK_MS_RESET` |
| `UBK_READY_TRIES` | macro | `drivers/usbblk.c:293` | `#define UBK_READY_TRIES` |
| `UBK_SCSI_INQUIRY` | macro | `drivers/usbblk.c:35` | `#define UBK_SCSI_INQUIRY` |
| `UBK_SCSI_READ10` | macro | `drivers/usbblk.c:37` | `#define UBK_SCSI_READ10` |
| `UBK_SCSI_READ_CAPACITY` | macro | `drivers/usbblk.c:36` | `#define UBK_SCSI_READ_CAPACITY` |
| `UBK_SCSI_REQUEST_SENSE` | macro | `drivers/usbblk.c:34` | `#define UBK_SCSI_REQUEST_SENSE` |
| `UBK_SCSI_TEST_UNIT_READY` | macro | `drivers/usbblk.c:33` | `#define UBK_SCSI_TEST_UNIT_READY` |
| `UBK_SCSI_WRITE10` | macro | `drivers/usbblk.c:38` | `#define UBK_SCSI_WRITE10` |
| `UBK_SENSE_LEN` | macro | `drivers/usbblk.c:261` | `#define UBK_SENSE_LEN` |
| `ubk_blk_present` | function | `drivers/usbblk.c:438` | `static int ubk_blk_present(device_t *dev)` |
| `ubk_blk_read` | function | `drivers/usbblk.c:421` | `static int ubk_blk_read(device_t *dev, unsigned lba, unsigned count,                         void...` |
| `ubk_blk_sectors` | function | `drivers/usbblk.c:433` | `static unsigned ubk_blk_sectors(device_t *dev)` |
| `ubk_blk_write` | function | `drivers/usbblk.c:427` | `static int ubk_blk_write(device_t *dev, unsigned lba, unsigned count,                          co...` |
| `ubk_build_cbw` | function | `drivers/usbblk.c:92` | `void ubk_build_cbw(unsigned char *out, unsigned tag, unsigned long lba,                    unsign...` |
| `ubk_cdb10` | function | `drivers/usbblk.c:80` | `static void ubk_cdb10(unsigned char *cdb, unsigned char opcode,                       unsigned lo...` |
| `ubk_check_csw` | function | `drivers/usbblk.c:121` | `int ubk_check_csw(const unsigned char *csw, unsigned tag, unsigned expect_len)` |
| `ubk_claim_eps` | function | `drivers/usbblk.c:377` | `static int ubk_claim_eps(int device, const xhc_iface_t *iface)` |
| `ubk_command` | function | `drivers/usbblk.c:279` | `static int ubk_command(unsigned char *cdb, unsigned cdb_len,                        unsigned char...` |
| `ubk_command_raw` | function | `drivers/usbblk.c:187` | `static int ubk_command_raw(unsigned char *cdb, unsigned cdb_len,                            unsig...` |
| `ubk_counters` | function | `drivers/usbblk.c:72` | `void ubk_counters(ubk_counters_t *out)` |
| `ubk_disk_t` | struct | `drivers/usbblk.c:44` | `` |
| `ubk_init` | function | `drivers/usbblk.c:457` | `int ubk_init(void)` |
| `ubk_present` | function | `drivers/usbblk.c:336` | `int ubk_present(void)` |
| `ubk_read_capacity` | function | `drivers/usbblk.c:311` | `static int ubk_read_capacity(unsigned long *sectors)` |
| `ubk_read_sectors` | function | `drivers/usbblk.c:365` | `int ubk_read_sectors(unsigned long lba, unsigned count, void *buf)` |
| `ubk_sectors` | function | `drivers/usbblk.c:340` | `unsigned long ubk_sectors(void)` |
| `ubk_sense` | function | `drivers/usbblk.c:262` | `static void ubk_sense(void)` |
| `ubk_unit_ready` | function | `drivers/usbblk.c:294` | `static int ubk_unit_ready(void)` |
| `ubk_write_sectors` | function | `drivers/usbblk.c:370` | `int ubk_write_sectors(unsigned long lba, unsigned count, const void *buf)` |
| `ubk_xfer` | function | `drivers/usbblk.c:347` | `static int ubk_xfer(unsigned long lba, unsigned count, void *buf, int read)` |
| `USBHID_INTERVAL` | macro | `drivers/usbhid.c:56` | `#define USBHID_INTERVAL` |
| `USBHID_MAX_DEVS` | macro | `drivers/usbhid.c:36` | `#define USBHID_MAX_DEVS` |
| `USBHID_MAX_SCANCODES` | macro | `drivers/usbhid.c:205` | `#define USBHID_MAX_SCANCODES` |
| `usbhid_claim` | function | `drivers/usbhid.c:354` | `static int usbhid_claim(int device, const xhc_iface_t *iface, int is_mouse)` |
| `usbhid_counters` | function | `drivers/usbhid.c:271` | `void usbhid_counters(usbhid_counters_t *out)` |
| `usbhid_dev_t` | struct | `drivers/usbhid.c:41` | `` |
| `usbhid_emit_mod` | function | `drivers/usbhid.c:166` | `static int usbhid_emit_mod(unsigned char *out, int max, int n, unsigned bit,                     ...` |
| `usbhid_emit_usage` | function | `drivers/usbhid.c:184` | `static int usbhid_emit_usage(unsigned char *out, int max, int n,                              uns...` |
| `usbhid_ep_taken` | function | `drivers/usbhid.c:313` | `static int usbhid_ep_taken(int ep_index)` |
| `usbhid_init` | function | `drivers/usbhid.c:385` | `int usbhid_init(void)` |
| `usbhid_is_mouse_maxp` | function | `drivers/usbhid.c:381` | `static int usbhid_is_mouse_maxp(int maxp)` |
| `usbhid_kbd_scancodes` | function | `drivers/usbhid.c:207` | `int usbhid_kbd_scancodes(const unsigned char prev[HID_KBD_REPORT_LEN],                          c...` |
| `usbhid_keyboard_present` | function | `drivers/usbhid.c:257` | `int usbhid_keyboard_present(void)` |
| `usbhid_mouse_decode` | function | `drivers/usbhid.c:242` | `void usbhid_mouse_decode(const unsigned char prev[HID_MOUSE_REPORT_LEN],                         ...` |
| `usbhid_mouse_present` | function | `drivers/usbhid.c:264` | `int usbhid_mouse_present(void)` |
| `usbhid_poll` | function | `drivers/usbhid.c:502` | `int usbhid_poll(void)` |
| `usbhid_poll_keyboard` | function | `drivers/usbhid.c:486` | `int usbhid_poll_keyboard(void)` |
| `usbhid_poll_mouse` | function | `drivers/usbhid.c:494` | `int usbhid_poll_mouse(void)` |
| `usbhid_poll_one` | function | `drivers/usbhid.c:423` | `static int usbhid_poll_one(usbhid_dev_t *d)` |
| `usbhid_press_kbd_report` | function | `drivers/usbhid.c:275` | `int usbhid_press_kbd_report(const unsigned char report[HID_KBD_REPORT_LEN])` |
| `usbhid_put` | function | `drivers/usbhid.c:154` | `static int usbhid_put(unsigned char *out, int max, int n, unsigned char sc)` |
| `usbhid_report_has` | function | `drivers/usbhid.c:139` | `static int usbhid_report_has(const unsigned char report[HID_KBD_REPORT_LEN],                     ...` |
| `usbhid_set1_from_usage` | function | `drivers/usbhid.c:118` | `int usbhid_set1_from_usage(unsigned usage, unsigned char *sc, int *e0)` |
| `usbhid_set_boot_protocol` | function | `drivers/usbhid.c:296` | `static int usbhid_set_boot_protocol(int device, int iface)` |
| `usbhid_take_ep` | function | `drivers/usbhid.c:326` | `static int usbhid_take_ep(int device, const xhc_iface_t *iface,                           int *maxp)` |
| `usbhid_usage_make` | function | `drivers/usbhid.c:129` | `static int usbhid_usage_make(unsigned usage, unsigned char *sc, int *e0)` |
| `VBLK_AVAIL_OFF` | macro | `drivers/virtio_blk.c:43` | `#define VBLK_AVAIL_OFF` |
| `VBLK_DESC_NEXT` | macro | `drivers/virtio_blk.c:47` | `#define VBLK_DESC_NEXT` |
| `VBLK_DESC_SZ` | macro | `drivers/virtio_blk.c:38` | `#define VBLK_DESC_SZ` |
| `VBLK_DESC_WRITE` | macro | `drivers/virtio_blk.c:48` | `#define VBLK_DESC_WRITE` |
| `VBLK_DEV_LEGACY` | macro | `drivers/virtio_blk.c:29` | `#define VBLK_DEV_LEGACY` |
| `VBLK_DEV_TRANS` | macro | `drivers/virtio_blk.c:30` | `#define VBLK_DEV_TRANS` |
| `VBLK_F_ACK` | macro | `drivers/virtio_blk.c:32` | `#define VBLK_F_ACK` |
| `VBLK_F_DRIVER` | macro | `drivers/virtio_blk.c:33` | `#define VBLK_F_DRIVER` |
| `VBLK_F_DRIVER_OK` | macro | `drivers/virtio_blk.c:35` | `#define VBLK_F_DRIVER_OK` |
| `VBLK_F_OK` | macro | `drivers/virtio_blk.c:34` | `#define VBLK_F_OK` |
| `VBLK_QAREA` | macro | `drivers/virtio_blk.c:45` | `#define VBLK_QAREA` |
| `VBLK_QNUM` | macro | `drivers/virtio_blk.c:37` | `#define VBLK_QNUM` |
| `VBLK_REQ_IN` | macro | `drivers/virtio_blk.c:50` | `#define VBLK_REQ_IN` |
| `VBLK_REQ_OUT` | macro | `drivers/virtio_blk.c:51` | `#define VBLK_REQ_OUT` |
| `VBLK_SECTOR` | macro | `drivers/virtio_blk.c:54` | `#define VBLK_SECTOR` |
| `VBLK_TMO_MS` | macro | `drivers/virtio_blk.c:53` | `#define VBLK_TMO_MS` |
| `VBLK_USED_OFF` | macro | `drivers/virtio_blk.c:44` | `#define VBLK_USED_OFF` |
| `VBLK_VENDOR` | macro | `drivers/virtio_blk.c:28` | `#define VBLK_VENDOR` |
| `vblk_avail_idx` | function | `drivers/virtio_blk.c:183` | `static unsigned short vblk_avail_idx(void)` |
| `vblk_avail_push` | function | `drivers/virtio_blk.c:188` | `static void vblk_avail_push(unsigned short head)` |
| `vblk_desc` | function | `drivers/virtio_blk.c:167` | `static void vblk_desc(unsigned idx, unsigned long addr, unsigned len,         unsigned short flag...` |
| `vblk_inb` | function | `drivers/virtio_blk.c:85` | `static unsigned char vblk_inb(unsigned short port)` |
| `vblk_init` | function | `drivers/virtio_blk.c:100` | `int vblk_init(void)` |
| `vblk_inl` | function | `drivers/virtio_blk.c:75` | `static unsigned vblk_inl(unsigned short port)` |
| `vblk_inw` | function | `drivers/virtio_blk.c:89` | `static unsigned short vblk_inw(unsigned short port)` |
| `vblk_ops_present` | function | `drivers/virtio_blk.c:302` | `static int vblk_ops_present(device_t *dev)` |
| `vblk_ops_read` | function | `drivers/virtio_blk.c:282` | `static int vblk_ops_read(device_t *dev, unsigned lba, unsigned count,         void *buf)` |
| `vblk_ops_total` | function | `drivers/virtio_blk.c:296` | `static unsigned vblk_ops_total(device_t *dev)` |
| `vblk_ops_write` | function | `drivers/virtio_blk.c:289` | `static int vblk_ops_write(device_t *dev, unsigned lba, unsigned count,         const void *buf)` |
| `vblk_outb` | function | `drivers/virtio_blk.c:81` | `static void vblk_outb(unsigned short port, unsigned char val)` |
| `vblk_outl` | function | `drivers/virtio_blk.c:71` | `static void vblk_outl(unsigned short port, unsigned val)` |
| `vblk_outw` | function | `drivers/virtio_blk.c:93` | `static void vblk_outw(unsigned short port, unsigned short val)` |
| `vblk_present` | function | `drivers/virtio_blk.c:158` | `int vblk_present(void)` |
| `vblk_register_device` | function | `drivers/virtio_blk.c:327` | `void vblk_register_device(void)` |
| `vblk_req_t` | struct | `drivers/virtio_blk.c:56` | `` |
| `vblk_request` | function | `drivers/virtio_blk.c:212` | `static int vblk_request(unsigned dir, unsigned long sector,         unsigned char *buf, unsigned ...` |
| `vblk_sectors` | function | `drivers/virtio_blk.c:163` | `unsigned long vblk_sectors(void)` |
| `vblk_used_idx` | function | `drivers/virtio_blk.c:199` | `static unsigned short vblk_used_idx(void)` |
| `vblk_write_sectors` | function | `drivers/virtio_blk.c:266` | `int vblk_write_sectors(unsigned lba, unsigned count, const void *buf)` |
| `ST_ACK` | macro | `drivers/virtio_mmio.c:30` | `#define ST_ACK` |
| `ST_DRIVER` | macro | `drivers/virtio_mmio.c:31` | `#define ST_DRIVER` |
| `ST_DRIVER_OK` | macro | `drivers/virtio_mmio.c:32` | `#define ST_DRIVER_OK` |
| `ST_FAILED` | macro | `drivers/virtio_mmio.c:34` | `#define ST_FAILED` |
| `ST_FEATURES_OK` | macro | `drivers/virtio_mmio.c:33` | `#define ST_FEATURES_OK` |
| `VM_CONFIG` | macro | `drivers/virtio_mmio.c:25` | `#define VM_CONFIG` |
| `VM_DEVICE_ID` | macro | `drivers/virtio_mmio.c:8` | `#define VM_DEVICE_ID` |
| `VM_DEV_FEATURES` | macro | `drivers/virtio_mmio.c:9` | `#define VM_DEV_FEATURES` |
| `VM_DEV_FEATURES_SEL` | macro | `drivers/virtio_mmio.c:10` | `#define VM_DEV_FEATURES_SEL` |
| `VM_DRV_FEATURES` | macro | `drivers/virtio_mmio.c:11` | `#define VM_DRV_FEATURES` |
| `VM_DRV_FEATURES_SEL` | macro | `drivers/virtio_mmio.c:12` | `#define VM_DRV_FEATURES_SEL` |
| `VM_F_VERSION_1_HI` | macro | `drivers/virtio_mmio.c:36` | `#define VM_F_VERSION_1_HI` |
| `VM_GUEST_PAGE_SIZE` | macro | `drivers/virtio_mmio.c:13` | `#define VM_GUEST_PAGE_SIZE` |
| `VM_LEGACY` | macro | `drivers/virtio_mmio.c:28` | `#define VM_LEGACY` |
| `VM_MAGIC` | macro | `drivers/virtio_mmio.c:6` | `#define VM_MAGIC` |
| `VM_MAGIC_VALUE` | macro | `drivers/virtio_mmio.c:27` | `#define VM_MAGIC_VALUE` |
| `VM_MODERN` | macro | `drivers/virtio_mmio.c:29` | `#define VM_MODERN` |
| `VM_PAGE` | macro | `drivers/virtio_mmio.c:37` | `#define VM_PAGE` |
| `VM_QUEUE_ALIGN` | macro | `drivers/virtio_mmio.c:17` | `#define VM_QUEUE_ALIGN` |
| `VM_QUEUE_AVAIL` | macro | `drivers/virtio_mmio.c:23` | `#define VM_QUEUE_AVAIL` |
| `VM_QUEUE_DESC` | macro | `drivers/virtio_mmio.c:22` | `#define VM_QUEUE_DESC` |
| `VM_QUEUE_NOTIFY` | macro | `drivers/virtio_mmio.c:20` | `#define VM_QUEUE_NOTIFY` |
| `VM_QUEUE_NUM` | macro | `drivers/virtio_mmio.c:16` | `#define VM_QUEUE_NUM` |
| `VM_QUEUE_NUM_MAX` | macro | `drivers/virtio_mmio.c:15` | `#define VM_QUEUE_NUM_MAX` |
| `VM_QUEUE_PFN` | macro | `drivers/virtio_mmio.c:18` | `#define VM_QUEUE_PFN` |
| `VM_QUEUE_READY` | macro | `drivers/virtio_mmio.c:19` | `#define VM_QUEUE_READY` |
| `VM_QUEUE_SEL` | macro | `drivers/virtio_mmio.c:14` | `#define VM_QUEUE_SEL` |
| `VM_QUEUE_USED` | macro | `drivers/virtio_mmio.c:24` | `#define VM_QUEUE_USED` |
| `VM_RING_PAGES` | macro | `drivers/virtio_mmio.c:40` | `#define VM_RING_PAGES` |
| `VM_STATUS` | macro | `drivers/virtio_mmio.c:21` | `#define VM_STATUS` |
| `VM_VERSION` | macro | `drivers/virtio_mmio.c:7` | `#define VM_VERSION` |
| `vm_fail` | function | `drivers/virtio_mmio.c:60` | `static int vm_fail(const vmmio_t *v)` |
| `vm_rd` | function | `drivers/virtio_mmio.c:42` | `static unsigned vm_rd(const vmmio_t *v, unsigned off)` |
| `vm_wr` | function | `drivers/virtio_mmio.c:46` | `static void vm_wr(const vmmio_t *v, unsigned off, unsigned val)` |
| `vm_wr_addr` | function | `drivers/virtio_mmio.c:50` | `static void vm_wr_addr(const vmmio_t *v, unsigned off, unsigned long addr)` |
| `vmmio_config32` | function | `drivers/virtio_mmio.c:55` | `unsigned vmmio_config32(const vmmio_t *v, unsigned off)` |
| `vmmio_open` | function | `drivers/virtio_mmio.c:65` | `int vmmio_open(vmmio_t *v, unsigned long base, unsigned device_id, unsigned want, unsigned num)` |
| `vmmio_queue` | function | `drivers/virtio_mmio.c:90` | `int vmmio_queue(vmmio_t *v, unsigned index, unsigned num)` |
| `vmmio_start` | function | `drivers/virtio_mmio.c:120` | `void vmmio_start(const vmmio_t *v)` |
| `vmmio_submit` | function | `drivers/virtio_mmio.c:124` | `void vmmio_submit(vmmio_t *v, unsigned short head)` |
| `vmmio_take` | function | `drivers/virtio_mmio.c:133` | `int vmmio_take(vmmio_t *v, unsigned *head, unsigned *len)` |
| `VNET_AVAIL_OFF` | macro | `drivers/virtio_net.c:40` | `#define VNET_AVAIL_OFF` |
| `VNET_CFG_MAC` | macro | `drivers/virtio_net.c:59` | `#define VNET_CFG_MAC` |
| `VNET_CFG_STATUS` | macro | `drivers/virtio_net.c:60` | `#define VNET_CFG_STATUS` |
| `VNET_DESC_NEXT` | macro | `drivers/virtio_net.c:44` | `#define VNET_DESC_NEXT` |
| `VNET_DESC_SZ` | macro | `drivers/virtio_net.c:39` | `#define VNET_DESC_SZ` |
| `VNET_DESC_WRITE` | macro | `drivers/virtio_net.c:45` | `#define VNET_DESC_WRITE` |
| `VNET_DEV_LEGACY` | macro | `drivers/virtio_net.c:30` | `#define VNET_DEV_LEGACY` |
| `VNET_DEV_TRANS` | macro | `drivers/virtio_net.c:31` | `#define VNET_DEV_TRANS` |
| `VNET_F_ACK` | macro | `drivers/virtio_net.c:33` | `#define VNET_F_ACK` |
| `VNET_F_DRIVER` | macro | `drivers/virtio_net.c:34` | `#define VNET_F_DRIVER` |
| `VNET_F_DRIVER_OK` | macro | `drivers/virtio_net.c:36` | `#define VNET_F_DRIVER_OK` |
| `VNET_F_OK` | macro | `drivers/virtio_net.c:35` | `#define VNET_F_OK` |
| `VNET_HDR_LEN` | macro | `drivers/virtio_net.c:50` | `#define VNET_HDR_LEN` |
| `VNET_MAX_FRAME` | macro | `drivers/virtio_net.c:55` | `#define VNET_MAX_FRAME` |
| `VNET_MIN_FRAME` | macro | `drivers/virtio_net.c:54` | `#define VNET_MIN_FRAME` |
| `VNET_POLL_MAX` | macro | `drivers/virtio_net.c:57` | `#define VNET_POLL_MAX` |
| `VNET_QAREA` | macro | `drivers/virtio_net.c:42` | `#define VNET_QAREA` |
| `VNET_QNUM` | macro | `drivers/virtio_net.c:38` | `#define VNET_QNUM` |
| `VNET_Q_RX` | macro | `drivers/virtio_net.c:47` | `#define VNET_Q_RX` |
| `VNET_Q_TX` | macro | `drivers/virtio_net.c:48` | `#define VNET_Q_TX` |
| `VNET_RX_BUFS` | macro | `drivers/virtio_net.c:51` | `#define VNET_RX_BUFS` |
| `VNET_RX_SIZE` | macro | `drivers/virtio_net.c:52` | `#define VNET_RX_SIZE` |
| `VNET_ST_LINK_UP` | macro | `drivers/virtio_net.c:61` | `#define VNET_ST_LINK_UP` |
| `VNET_TMO_MS` | macro | `drivers/virtio_net.c:56` | `#define VNET_TMO_MS` |
| `VNET_TX_SIZE` | macro | `drivers/virtio_net.c:53` | `#define VNET_TX_SIZE` |
| `VNET_USED_OFF` | macro | `drivers/virtio_net.c:41` | `#define VNET_USED_OFF` |
| `VNET_VENDOR` | macro | `drivers/virtio_net.c:29` | `#define VNET_VENDOR` |
| `unusable` | function | `drivers/virtio_net.c:181` | `* unusable (fail-closed, rtl8139 stays). */ int vnet_init(void)` |
| `vnet_avail_push` | function | `drivers/virtio_net.c:161` | `static void vnet_avail_push(unsigned char *page, unsigned qnum,         unsigned short head)` |
| `vnet_counters` | function | `drivers/virtio_net.c:239` | `void vnet_counters(unsigned int *tx_frames, unsigned int *rx_frames)` |
| `vnet_desc` | function | `drivers/virtio_net.c:144` | `static void vnet_desc(unsigned char *page, unsigned idx, unsigned long addr,         unsigned len...` |
| `vnet_get_mac` | function | `drivers/virtio_net.c:228` | `void vnet_get_mac(unsigned char out[6])` |
| `vnet_inb` | function | `drivers/virtio_net.c:93` | `static unsigned char vnet_inb(unsigned short port)` |
| `vnet_inl` | function | `drivers/virtio_net.c:105` | `static unsigned vnet_inl(unsigned short port)` |
| `vnet_inw` | function | `drivers/virtio_net.c:99` | `static unsigned short vnet_inw(unsigned short port)` |
| `vnet_iobase` | function | `drivers/virtio_net.c:234` | `unsigned short vnet_iobase(void)` |
| `vnet_link_up` | function | `drivers/virtio_net.c:277` | `int vnet_link_up(void)` |
| `vnet_outb` | function | `drivers/virtio_net.c:81` | `static void vnet_outb(unsigned short port, unsigned char v)` |
| `vnet_outl` | function | `drivers/virtio_net.c:89` | `static void vnet_outl(unsigned short port, unsigned v)` |
| `vnet_outw` | function | `drivers/virtio_net.c:85` | `static void vnet_outw(unsigned short port, unsigned short v)` |
| `vnet_poll` | function | `drivers/virtio_net.c:287` | `void vnet_poll(void)` |
| `vnet_present` | function | `drivers/virtio_net.c:223` | `int vnet_present(void)` |
| `vnet_queue_up` | function | `drivers/virtio_net.c:114` | `static unsigned vnet_queue_up(unsigned qsel)` |
| `vnet_used_idx` | function | `drivers/virtio_net.c:174` | `static unsigned short vnet_used_idx(unsigned char *used)` |
| `XF_LINK_TC` | macro | `drivers/xhci.c:455` | `#define XF_LINK_TC` |
| `XHC_CAP_DBOFF` | macro | `drivers/xhci.c:86` | `#define XHC_CAP_DBOFF` |
| `XHC_CAP_HCCP1` | macro | `drivers/xhci.c:85` | `#define XHC_CAP_HCCP1` |
| `XHC_CAP_HCSP1` | macro | `drivers/xhci.c:82` | `#define XHC_CAP_HCSP1` |
| `XHC_CAP_HCSP2` | macro | `drivers/xhci.c:83` | `#define XHC_CAP_HCSP2` |
| `XHC_CAP_HCSP3` | macro | `drivers/xhci.c:84` | `#define XHC_CAP_HCSP3` |
| `XHC_CAP_OFF` | macro | `drivers/xhci.c:55` | `#define XHC_CAP_OFF` |
| `XHC_CAP_RTSOFF` | macro | `drivers/xhci.c:87` | `#define XHC_CAP_RTSOFF` |
| `XHC_CC_SHORT_PACKET` | macro | `drivers/xhci.c:132` | `#define XHC_CC_SHORT_PACKET` |
| `XHC_CC_SUCCESS` | macro | `drivers/xhci.c:131` | `#define XHC_CC_SUCCESS` |
| `XHC_CFG_TOTAL_LEN_OFF` | macro | `drivers/xhci.c:227` | `#define XHC_CFG_TOTAL_LEN_OFF` |
| `XHC_CMD_RESET` | macro | `drivers/xhci.c:93` | `#define XHC_CMD_RESET` |
| `XHC_CMD_RUN` | macro | `drivers/xhci.c:92` | `#define XHC_CMD_RUN` |
| `XHC_CONTROL_TRIES` | macro | `drivers/xhci.c:1047` | `#define XHC_CONTROL_TRIES` |
| `XHC_CTX_DEVICE_BYTES` | macro | `drivers/xhci.c:175` | `#define XHC_CTX_DEVICE_BYTES` |
| `XHC_CTX_EP_BYTES` | macro | `drivers/xhci.c:176` | `#define XHC_CTX_EP_BYTES` |
| `XHC_CTX_SLOT_STRIDE` | macro | `drivers/xhci.c:173` | `#define XHC_CTX_SLOT_STRIDE` |
| `XHC_CTX_SLOT_STRIDE64` | macro | `drivers/xhci.c:174` | `#define XHC_CTX_SLOT_STRIDE64` |
| `XHC_DB_COMMAND` | macro | `drivers/xhci.c:515` | `#define XHC_DB_COMMAND` |
| `XHC_DB_STRIDE` | macro | `drivers/xhci.c:514` | `#define XHC_DB_STRIDE` |
| `XHC_DCBAA_ENTRIES` | macro | `drivers/xhci.c:193` | `#define XHC_DCBAA_ENTRIES` |
| `XHC_DEV_DESC_LEN_OFF` | macro | `drivers/xhci.c:224` | `#define XHC_DEV_DESC_LEN_OFF` |
| `XHC_DEV_DESC_NUM_CFG_OFF` | macro | `drivers/xhci.c:226` | `#define XHC_DEV_DESC_NUM_CFG_OFF` |
| `XHC_DEV_DESC_TYPE_OFF` | macro | `drivers/xhci.c:225` | `#define XHC_DEV_DESC_TYPE_OFF` |
| `XHC_DMA_ALIGN` | macro | `drivers/xhci.c:212` | `#define XHC_DMA_ALIGN` |
| `XHC_DT_CONFIG` | macro | `drivers/xhci.c:219` | `#define XHC_DT_CONFIG` |
| `XHC_DT_DEVICE` | macro | `drivers/xhci.c:218` | `#define XHC_DT_DEVICE` |
| `XHC_DT_ENDPOINT` | macro | `drivers/xhci.c:221` | `#define XHC_DT_ENDPOINT` |
| `XHC_DT_INTERFACE` | macro | `drivers/xhci.c:220` | `#define XHC_DT_INTERFACE` |
| `XHC_EPT_BULK_IN` | macro | `drivers/xhci.c:167` | `#define XHC_EPT_BULK_IN` |
| `XHC_EPT_BULK_OUT` | macro | `drivers/xhci.c:164` | `#define XHC_EPT_BULK_OUT` |
| `XHC_EPT_CONTROL` | macro | `drivers/xhci.c:162` | `#define XHC_EPT_CONTROL` |
| `XHC_EPT_INT_IN` | macro | `drivers/xhci.c:168` | `#define XHC_EPT_INT_IN` |
| `XHC_EPT_INT_OUT` | macro | `drivers/xhci.c:165` | `#define XHC_EPT_INT_OUT` |
| `XHC_EPT_ISO_IN` | macro | `drivers/xhci.c:166` | `#define XHC_EPT_ISO_IN` |
| `XHC_EPT_ISO_OUT` | macro | `drivers/xhci.c:163` | `#define XHC_EPT_ISO_OUT` |
| `XHC_EP_AVG_OFF` | macro | `drivers/xhci.c:153` | `#define XHC_EP_AVG_OFF` |
| `XHC_EP_BURST_SHIFT` | macro | `drivers/xhci.c:157` | `#define XHC_EP_BURST_SHIFT` |
| `XHC_EP_CERR` | macro | `drivers/xhci.c:169` | `#define XHC_EP_CERR` |
| `XHC_EP_DCS_BIT` | macro | `drivers/xhci.c:159` | `#define XHC_EP_DCS_BIT` |
| `XHC_EP_DEQ_OFF` | macro | `drivers/xhci.c:152` | `#define XHC_EP_DEQ_OFF` |
| `XHC_EP_DESC_ADDR_OFF` | macro | `drivers/xhci.c:232` | `#define XHC_EP_DESC_ADDR_OFF` |
| `XHC_EP_DESC_MAXP_OFF` | macro | `drivers/xhci.c:234` | `#define XHC_EP_DESC_MAXP_OFF` |
| `XHC_EP_DESC_TYPE_OFF` | macro | `drivers/xhci.c:233` | `#define XHC_EP_DESC_TYPE_OFF` |
| `XHC_EP_DW0_OFF` | macro | `drivers/xhci.c:150` | `#define XHC_EP_DW0_OFF` |
| `XHC_EP_DW1_OFF` | macro | `drivers/xhci.c:151` | `#define XHC_EP_DW1_OFF` |
| `XHC_EP_INTERVAL_SHIFT` | macro | `drivers/xhci.c:155` | `#define XHC_EP_INTERVAL_SHIFT` |
| `XHC_EP_MAXP_SHIFT` | macro | `drivers/xhci.c:158` | `#define XHC_EP_MAXP_SHIFT` |
| `XHC_EP_MULT_SHIFT` | macro | `drivers/xhci.c:154` | `#define XHC_EP_MULT_SHIFT` |
| `XHC_EP_TYPE_SHIFT` | macro | `drivers/xhci.c:156` | `#define XHC_EP_TYPE_SHIFT` |
| `XHC_ERDP_EHB` | macro | `drivers/xhci.c:79` | `#define XHC_ERDP_EHB` |
| `XHC_ERST_BYTES` | macro | `drivers/xhci.c:200` | `#define XHC_ERST_BYTES` |
| `XHC_ERST_CYCLE` | macro | `drivers/xhci.c:199` | `#define XHC_ERST_CYCLE` |
| `XHC_ERST_RING_HI` | macro | `drivers/xhci.c:197` | `#define XHC_ERST_RING_HI` |
| `XHC_ERST_RING_LO` | macro | `drivers/xhci.c:196` | `#define XHC_ERST_RING_LO` |
| `XHC_ERST_SIZE` | macro | `drivers/xhci.c:198` | `#define XHC_ERST_SIZE` |
| `XHC_EVT_CC` | macro | `drivers/xhci.c:136` | `#define XHC_EVT_CC(e)` |
| `XHC_EVT_CMD_COMPLETION` | macro | `drivers/xhci.c:140` | `#define XHC_EVT_CMD_COMPLETION` |
| `XHC_EVT_LEN` | macro | `drivers/xhci.c:138` | `#define XHC_EVT_LEN(e)` |
| `XHC_EVT_SLOT` | macro | `drivers/xhci.c:137` | `#define XHC_EVT_SLOT(e)` |
| `XHC_EVT_TRANSFER` | macro | `drivers/xhci.c:139` | `#define XHC_EVT_TRANSFER` |
| `XHC_EVT_TYPE` | macro | `drivers/xhci.c:135` | `#define XHC_EVT_TYPE(e)` |
| `XHC_HCC_AC64` | macro | `drivers/xhci.c:88` | `#define XHC_HCC_AC64` |
| `XHC_HCC_CSZ` | macro | `drivers/xhci.c:89` | `#define XHC_HCC_CSZ` |
| `XHC_ICTX_ADD_OFF` | macro | `drivers/xhci.c:190` | `#define XHC_ICTX_ADD_OFF` |
| `XHC_ICTX_BYTES` | macro | `drivers/xhci.c:177` | `#define XHC_ICTX_BYTES` |
| `XHC_ICTX_DROP_OFF` | macro | `drivers/xhci.c:189` | `#define XHC_ICTX_DROP_OFF` |
| `XHC_IFACE_CLASS_OFF` | macro | `drivers/xhci.c:229` | `#define XHC_IFACE_CLASS_OFF` |
| `XHC_IFACE_OFF` | macro | `drivers/xhci.c:228` | `#define XHC_IFACE_OFF` |
| `XHC_IFACE_PROTO_OFF` | macro | `drivers/xhci.c:231` | `#define XHC_IFACE_PROTO_OFF` |
| `XHC_IFACE_SUBCLASS_OFF` | macro | `drivers/xhci.c:230` | `#define XHC_IFACE_SUBCLASS_OFF` |
| `XHC_IMAN_IE` | macro | `drivers/xhci.c:78` | `#define XHC_IMAN_IE` |
| `XHC_IMAN_IP` | macro | `drivers/xhci.c:77` | `#define XHC_IMAN_IP` |
| `XHC_OP_CONFIG` | macro | `drivers/xhci.c:63` | `#define XHC_OP_CONFIG` |
| `XHC_OP_CRCR` | macro | `drivers/xhci.c:61` | `#define XHC_OP_CRCR` |
| `XHC_OP_DCBAAP` | macro | `drivers/xhci.c:62` | `#define XHC_OP_DCBAAP` |
| `XHC_OP_PAGESIZE` | macro | `drivers/xhci.c:60` | `#define XHC_OP_PAGESIZE` |
| `XHC_OP_PORTSC` | macro | `drivers/xhci.c:64` | `#define XHC_OP_PORTSC` |
| `XHC_OP_USBCMD` | macro | `drivers/xhci.c:58` | `#define XHC_OP_USBCMD` |
| `XHC_OP_USBSTS` | macro | `drivers/xhci.c:59` | `#define XHC_OP_USBSTS` |
| `XHC_PORT_CCS` | macro | `drivers/xhci.c:100` | `#define XHC_PORT_CCS` |
| `XHC_PORT_CHG_MASK` | macro | `drivers/xhci.c:106` | `#define XHC_PORT_CHG_MASK` |
| `XHC_PORT_PED` | macro | `drivers/xhci.c:101` | `#define XHC_PORT_PED` |
| `XHC_PORT_PP` | macro | `drivers/xhci.c:103` | `#define XHC_PORT_PP` |
| `XHC_PORT_PR` | macro | `drivers/xhci.c:102` | `#define XHC_PORT_PR` |
| `XHC_PORT_SPEED_MASK` | macro | `drivers/xhci.c:105` | `#define XHC_PORT_SPEED_MASK` |
| `XHC_PORT_SPEED_SHIFT` | macro | `drivers/xhci.c:104` | `#define XHC_PORT_SPEED_SHIFT` |
| `XHC_PORT_STRIDE` | macro | `drivers/xhci.c:65` | `#define XHC_PORT_STRIDE` |
| `XHC_RING_USABLE` | macro | `drivers/xhci.c:215` | `#define XHC_RING_USABLE` |
| `XHC_RUN_ERDP` | macro | `drivers/xhci.c:76` | `#define XHC_RUN_ERDP` |
| `XHC_RUN_ERSTBA` | macro | `drivers/xhci.c:75` | `#define XHC_RUN_ERSTBA` |
| `XHC_RUN_ERSTSZ` | macro | `drivers/xhci.c:74` | `#define XHC_RUN_ERSTSZ` |
| `XHC_RUN_IMAN` | macro | `drivers/xhci.c:72` | `#define XHC_RUN_IMAN` |
| `XHC_RUN_IMOD` | macro | `drivers/xhci.c:73` | `#define XHC_RUN_IMOD` |
| `XHC_RUN_INTR0` | macro | `drivers/xhci.c:71` | `#define XHC_RUN_INTR0` |
| `XHC_SLOT_ADDR_OFF` | macro | `drivers/xhci.c:183` | `#define XHC_SLOT_ADDR_OFF` |
| `XHC_SLOT_DW0_OFF` | macro | `drivers/xhci.c:181` | `#define XHC_SLOT_DW0_OFF` |
| `XHC_SLOT_DW1_OFF` | macro | `drivers/xhci.c:182` | `#define XHC_SLOT_DW1_OFF` |
| `XHC_SLOT_ENTRIES_SHIFT` | macro | `drivers/xhci.c:185` | `#define XHC_SLOT_ENTRIES_SHIFT` |
| `XHC_SLOT_RHPORT_SHIFT` | macro | `drivers/xhci.c:186` | `#define XHC_SLOT_RHPORT_SHIFT` |
| `XHC_SLOT_SPEED_SHIFT` | macro | `drivers/xhci.c:184` | `#define XHC_SLOT_SPEED_SHIFT` |
| `XHC_STS_ATE` | macro | `drivers/xhci.c:97` | `#define XHC_STS_ATE` |
| `XHC_STS_HALTED` | macro | `drivers/xhci.c:96` | `#define XHC_STS_HALTED` |
| `XHC_TRB_CYCLE` | macro | `drivers/xhci.c:110` | `#define XHC_TRB_CYCLE(t)` |
| `XHC_TRB_DIR` | macro | `drivers/xhci.c:926` | `#define XHC_TRB_DIR` |
| `XHC_TRB_IDT` | macro | `drivers/xhci.c:925` | `#define XHC_TRB_IDT` |
| `XHC_TRB_IOC` | macro | `drivers/xhci.c:924` | `#define XHC_TRB_IOC` |
| `XHC_TRB_MAKE_TYPE` | macro | `drivers/xhci.c:111` | `#define XHC_TRB_MAKE_TYPE(v)` |
| `XHC_TRB_TYPE` | macro | `drivers/xhci.c:109` | `#define XHC_TRB_TYPE(t)` |
| `XHC_TRB_TYPE_ADDRESS_DEVICE` | macro | `drivers/xhci.c:120` | `#define XHC_TRB_TYPE_ADDRESS_DEVICE` |
| `XHC_TRB_TYPE_CMD_COMPLETION` | macro | `drivers/xhci.c:127` | `#define XHC_TRB_TYPE_CMD_COMPLETION` |
| `XHC_TRB_TYPE_CONFIGURE_ENDPOINT` | macro | `drivers/xhci.c:121` | `#define XHC_TRB_TYPE_CONFIGURE_ENDPOINT` |
| `XHC_TRB_TYPE_DATA` | macro | `drivers/xhci.c:115` | `#define XHC_TRB_TYPE_DATA` |
| `XHC_TRB_TYPE_ENABLE_SLOT` | macro | `drivers/xhci.c:119` | `#define XHC_TRB_TYPE_ENABLE_SLOT` |
| `XHC_TRB_TYPE_LINK` | macro | `drivers/xhci.c:117` | `#define XHC_TRB_TYPE_LINK` |
| `XHC_TRB_TYPE_NOOP_CMD` | macro | `drivers/xhci.c:125` | `#define XHC_TRB_TYPE_NOOP_CMD` |
| `XHC_TRB_TYPE_NOOP_TRB` | macro | `drivers/xhci.c:118` | `#define XHC_TRB_TYPE_NOOP_TRB` |
| `XHC_TRB_TYPE_NORMAL` | macro | `drivers/xhci.c:113` | `#define XHC_TRB_TYPE_NORMAL` |
| `XHC_TRB_TYPE_PORT_STATUS` | macro | `drivers/xhci.c:128` | `#define XHC_TRB_TYPE_PORT_STATUS` |
| `XHC_TRB_TYPE_RESET_ENDPOINT` | macro | `drivers/xhci.c:122` | `#define XHC_TRB_TYPE_RESET_ENDPOINT` |
| `XHC_TRB_TYPE_SETUP` | macro | `drivers/xhci.c:114` | `#define XHC_TRB_TYPE_SETUP` |
| `XHC_TRB_TYPE_SET_DEQUEUE` | macro | `drivers/xhci.c:124` | `#define XHC_TRB_TYPE_SET_DEQUEUE` |
| `XHC_TRB_TYPE_STATUS` | macro | `drivers/xhci.c:116` | `#define XHC_TRB_TYPE_STATUS` |
| `XHC_TRB_TYPE_STOP_ENDPOINT` | macro | `drivers/xhci.c:123` | `#define XHC_TRB_TYPE_STOP_ENDPOINT` |
| `XHC_TRB_TYPE_TRANSFER_EVENT` | macro | `drivers/xhci.c:126` | `#define XHC_TRB_TYPE_TRANSFER_EVENT` |
| `XHC_TRT_IN` | macro | `drivers/xhci.c:928` | `#define XHC_TRT_IN` |
| `XHC_TRT_OUT` | macro | `drivers/xhci.c:927` | `#define XHC_TRT_OUT` |
| `xhc_address` | function | `drivers/xhci.c:1261` | `static int xhc_address(int index, int slot, int port, int speed)` |
| `xhc_alloc_all` | function | `drivers/xhci.c:1494` | `static int xhc_alloc_all(unsigned max_slots)` |
| `xhc_arm_link` | function | `drivers/xhci.c:465` | `static void xhc_arm_link(void)` |
| `xhc_arm_link_trb` | function | `drivers/xhci.c:458` | `static void xhc_arm_link_trb(xhc_trb_t *ring, unsigned gen)` |
| `xhc_cmd_maybe_arm` | function | `drivers/xhci.c:483` | `static void xhc_cmd_maybe_arm(void)` |
| `xhc_cmd_ring_doorbell` | function | `drivers/xhci.c:506` | `static void xhc_cmd_ring_doorbell(void)` |
| `xhc_cmd_run` | function | `drivers/xhci.c:709` | `static int xhc_cmd_run(unsigned type, unsigned long long param, unsigned slot,                   ...` |
| `xhc_cmd_run_ep` | function | `drivers/xhci.c:663` | `static int xhc_cmd_run_ep(unsigned type, unsigned long long param,                             un...` |
| `xhc_cmd_slot` | function | `drivers/xhci.c:494` | `static xhc_trb_t *xhc_cmd_slot(void)` |
| `xhc_cmd_wrap` | function | `drivers/xhci.c:477` | `static void xhc_cmd_wrap(void)` |
| `xhc_configure_endpoint` | function | `drivers/xhci.c:1100` | `int xhc_configure_endpoint(int index, int ep_index, int ep_addr, int ep_type,                    ...` |
| `xhc_control` | function | `drivers/xhci.c:1048` | `int xhc_control(int index, const unsigned char setup[8], void *data,                 unsigned len...` |
| `xhc_control_stage` | function | `drivers/xhci.c:979` | `static int xhc_control_stage(int index, const unsigned char setup[8],                            ...` |
| `xhc_counters` | function | `drivers/xhci.c:1790` | `void xhc_counters(xhc_counters_t *out)` |
| `xhc_dci` | function | `drivers/xhci.c:1093` | `static int xhc_dci(int ep_addr)` |
| `xhc_dev_alloc` | function | `drivers/xhci.c:833` | `static int xhc_dev_alloc(void)` |
| `xhc_dev_release` | function | `drivers/xhci.c:843` | `static void xhc_dev_release(int index)` |
| `xhc_device_count` | function | `drivers/xhci.c:806` | `int xhc_device_count(void)` |
| `xhc_device_info` | function | `drivers/xhci.c:814` | `int xhc_device_info(int index, xhc_dev_t *out)` |
| `xhc_devrec_t` | struct | `drivers/xhci.c:276` | `` |
| `xhc_enumerate` | function | `drivers/xhci.c:1358` | `int xhc_enumerate(int port)` |
| `xhc_enumerate_all` | function | `drivers/xhci.c:1444` | `int xhc_enumerate_all(void)` |
| `xhc_ep0_bump` | function | `drivers/xhci.c:971` | `static void xhc_ep0_bump(int index)` |
| `xhc_ep0_slot` | function | `drivers/xhci.c:959` | `static xhc_trb_t *xhc_ep0_slot(int index)` |
| `xhc_ep_b` | function | `drivers/xhci.c:296` | `static unsigned xhc_ep_b(void)` |
| `xhc_ep_command` | function | `drivers/xhci.c:719` | `static int xhc_ep_command(unsigned type, int slot, int dci)` |

Next: [SYMBOLS_p5.md](SYMBOLS_p5.md)
