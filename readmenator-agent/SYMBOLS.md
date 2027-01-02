# Symbols (page 1 of 36)
Pages: [SYMBOLS.md](SYMBOLS.md), [SYMBOLS_p2.md](SYMBOLS_p2.md), [SYMBOLS_p3.md](SYMBOLS_p3.md), [SYMBOLS_p4.md](SYMBOLS_p4.md), [SYMBOLS_p5.md](SYMBOLS_p5.md), [SYMBOLS_p6.md](SYMBOLS_p6.md), [SYMBOLS_p7.md](SYMBOLS_p7.md), [SYMBOLS_p8.md](SYMBOLS_p8.md), [SYMBOLS_p9.md](SYMBOLS_p9.md), [SYMBOLS_p10.md](SYMBOLS_p10.md), [SYMBOLS_p11.md](SYMBOLS_p11.md), [SYMBOLS_p12.md](SYMBOLS_p12.md), [SYMBOLS_p13.md](SYMBOLS_p13.md), [SYMBOLS_p14.md](SYMBOLS_p14.md), [SYMBOLS_p15.md](SYMBOLS_p15.md), [SYMBOLS_p16.md](SYMBOLS_p16.md), [SYMBOLS_p17.md](SYMBOLS_p17.md), [SYMBOLS_p18.md](SYMBOLS_p18.md), [SYMBOLS_p19.md](SYMBOLS_p19.md), [SYMBOLS_p20.md](SYMBOLS_p20.md), [SYMBOLS_p21.md](SYMBOLS_p21.md), [SYMBOLS_p22.md](SYMBOLS_p22.md), [SYMBOLS_p23.md](SYMBOLS_p23.md), [SYMBOLS_p24.md](SYMBOLS_p24.md), [SYMBOLS_p25.md](SYMBOLS_p25.md), [SYMBOLS_p26.md](SYMBOLS_p26.md), [SYMBOLS_p27.md](SYMBOLS_p27.md), [SYMBOLS_p28.md](SYMBOLS_p28.md), [SYMBOLS_p29.md](SYMBOLS_p29.md), [SYMBOLS_p30.md](SYMBOLS_p30.md), [SYMBOLS_p31.md](SYMBOLS_p31.md), [SYMBOLS_p32.md](SYMBOLS_p32.md), [SYMBOLS_p33.md](SYMBOLS_p33.md), [SYMBOLS_p34.md](SYMBOLS_p34.md), [SYMBOLS_p35.md](SYMBOLS_p35.md), [SYMBOLS_p36.md](SYMBOLS_p36.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `EC_DATA_ABORT` | macro | `arch/arm64/platform.c:44` | `#define EC_DATA_ABORT` |
| `EC_DATA_ABORT_EL1` | macro | `arch/arm64/platform.c:41` | `#define EC_DATA_ABORT_EL1` |
| `EC_INSN_ABORT` | macro | `arch/arm64/platform.c:43` | `#define EC_INSN_ABORT` |
| `EC_SVC` | macro | `arch/arm64/platform.c:42` | `#define EC_SVC` |
| `ESR_WNR` | macro | `arch/arm64/platform.c:45` | `#define ESR_WNR` |
| `GICC_CTLR` | macro | `arch/arm64/platform.c:21` | `#define GICC_CTLR` |
| `GICC_EOIR` | macro | `arch/arm64/platform.c:24` | `#define GICC_EOIR` |
| `GICC_IAR` | macro | `arch/arm64/platform.c:23` | `#define GICC_IAR` |
| `GICC_PMR` | macro | `arch/arm64/platform.c:22` | `#define GICC_PMR` |
| `GICD_CTLR` | macro | `arch/arm64/platform.c:18` | `#define GICD_CTLR` |
| `GICD_IPRIORITYR` | macro | `arch/arm64/platform.c:20` | `#define GICD_IPRIORITYR` |
| `GICD_ISENABLER` | macro | `arch/arm64/platform.c:19` | `#define GICD_ISENABLER` |
| `GICD_V3_ENABLE_G1NS` | macro | `arch/arm64/platform.c:25` | `#define GICD_V3_ENABLE_G1NS` |
| `GICR_IGROUPR0` | macro | `arch/arm64/platform.c:31` | `#define GICR_IGROUPR0` |
| `GICR_IPRIORITYR` | macro | `arch/arm64/platform.c:33` | `#define GICR_IPRIORITYR` |
| `GICR_ISENABLER0` | macro | `arch/arm64/platform.c:32` | `#define GICR_ISENABLER0` |
| `GICR_SGI` | macro | `arch/arm64/platform.c:30` | `#define GICR_SGI` |
| `GICR_WAKER` | macro | `arch/arm64/platform.c:26` | `#define GICR_WAKER` |
| `GICR_WAKER_ASLEEP` | macro | `arch/arm64/platform.c:28` | `#define GICR_WAKER_ASLEEP` |
| `GICR_WAKER_SLEEP` | macro | `arch/arm64/platform.c:27` | `#define GICR_WAKER_SLEEP` |
| `GIC_PRIORITY` | macro | `arch/arm64/platform.c:36` | `#define GIC_PRIORITY` |
| `GIC_SPURIOUS` | macro | `arch/arm64/platform.c:35` | `#define GIC_SPURIOUS` |
| `GIC_WAKE_TMO_MS` | macro | `arch/arm64/platform.c:34` | `#define GIC_WAKE_TMO_MS` |
| `PSCI_SYSTEM_OFF` | macro | `arch/arm64/platform.c:47` | `#define PSCI_SYSTEM_OFF` |
| `PSCI_SYSTEM_RESET` | macro | `arch/arm64/platform.c:48` | `#define PSCI_SYSTEM_RESET` |
| `TIMER_INTID` | macro | `arch/arm64/platform.c:39` | `#define TIMER_INTID` |
| `UART_DR` | macro | `arch/arm64/platform.c:11` | `#define UART_DR` |
| `UART_FR` | macro | `arch/arm64/platform.c:12` | `#define UART_FR` |
| `UART_FR_RXFE` | macro | `arch/arm64/platform.c:13` | `#define UART_FR_RXFE` |
| `UART_FR_TXFF` | macro | `arch/arm64/platform.c:14` | `#define UART_FR_TXFF` |
| `UART_POLLS` | macro | `arch/arm64/platform.c:16` | `#define UART_POLLS` |
| `gic_v2_start` | function | `arch/arm64/platform.c:113` | `static int gic_v2_start(void)` |
| `port_fault` | function | `arch/arm64/platform.c:178` | `void port_fault(port_frame_t *f, unsigned long esr, unsigned long far)` |
| `port_firmware_stop` | function | `arch/arm64/platform.c:207` | `void port_firmware_stop(int restart)` |
| `port_irq` | function | `arch/arm64/platform.c:161` | `void port_irq(port_frame_t *f)` |
| `port_rtc_seconds` | function | `arch/arm64/platform.c:216` | `unsigned long port_rtc_seconds(void)` |
| `port_tick_start` | function | `arch/arm64/platform.c:154` | `int port_tick_start(void)` |
| `port_timer_hz` | function | `arch/arm64/platform.c:201` | `unsigned long port_timer_hz(void)` |
| `port_uart_init` | function | `arch/arm64/platform.c:66` | `void port_uart_init(void)` |
| `port_user_sync` | function | `arch/arm64/platform.c:193` | `void port_user_sync(port_frame_t *f, unsigned long esr, unsigned long far)` |
| `rd` | function | `arch/arm64/platform.c:58` | `static unsigned rd(volatile unsigned char *base, unsigned off)` |
| `serial_available` | function | `arch/arm64/platform.c:87` | `int serial_available(void)` |
| `serial_getc` | function | `arch/arm64/platform.c:91` | `int serial_getc(void)` |
| `serial_init` | function | `arch/arm64/platform.c:72` | `void serial_init(void)` |
| `serial_putc` | function | `arch/arm64/platform.c:76` | `void serial_putc(char c)` |
| `serial_puts` | function | `arch/arm64/platform.c:83` | `void serial_puts(const char *s)` |
| `timer_rearm` | function | `arch/arm64/platform.c:97` | `static void timer_rearm(int first)` |
| `wr` | function | `arch/arm64/platform.c:62` | `static void wr(volatile unsigned char *base, unsigned off, unsigned v)` |
| `_start` | function | `arch/arm64/start.S:12` | `` |
| `at_el1` | function | `arch/arm64/start.S:57` | `` |
| `fault_entry` | function | `arch/arm64/start.S:334` | `` |
| `irq_entry` | function | `arch/arm64/start.S:154` | `` |
| `park` | function | `arch/arm64/start.S:79` | `` |
| `port_mmu_on` | function | `arch/arm64/start.S:86` | `` |
| `port_switch` | function | `arch/arm64/start.S:293` | `` |
| `port_user_enter` | function | `arch/arm64/start.S:222` | `` |
| `port_user_ksp` | function | `arch/arm64/start.S:330` | `` |
| `port_user_leave` | function | `arch/arm64/start.S:277` | `` |
| `port_user_resume` | function | `arch/arm64/start.S:251` | `` |
| `port_vectors` | function | `arch/arm64/start.S:349` | `` |
| `user_irq_entry` | function | `arch/arm64/start.S:212` | `` |
| `user_sync_entry` | function | `arch/arm64/start.S:203` | `` |
| `ahci_init` | function | `arch/common/absent.c:35` | `int ahci_init(void)` |
| `ahci_note` | function | `arch/common/absent.c:40` | `const char *ahci_note(void)` |
| `ahci_port` | function | `arch/common/absent.c:37` | `int ahci_port(void)` |
| `ahci_ports_implemented` | function | `arch/common/absent.c:39` | `unsigned ahci_ports_implemented(void)` |
| `ahci_present` | function | `arch/common/absent.c:36` | `int ahci_present(void)` |
| `ahci_read_sectors` | function | `arch/common/absent.c:43` | `int ahci_read_sectors(unsigned lba, unsigned count, void *buf)` |
| `ahci_register_device` | function | `arch/common/absent.c:42` | `void ahci_register_device(void)` |
| `ahci_sectors` | function | `arch/common/absent.c:41` | `unsigned long ahci_sectors(void)` |
| `ahci_version` | function | `arch/common/absent.c:38` | `unsigned ahci_version(void)` |
| `ahci_write_sectors` | function | `arch/common/absent.c:47` | `int ahci_write_sectors(unsigned lba, unsigned count, const void *buf)` |
| `bochs_vbe_set` | function | `arch/common/absent.c:91` | `int bochs_vbe_set(int w, int h, int *pitch)` |
| `ide_init` | function | `arch/common/absent.c:24` | `void ide_init(void)` |
| `ide_read_sectors` | function | `arch/common/absent.c:26` | `int ide_read_sectors(unsigned int lba, unsigned int count, void *buf)` |
| `ide_total_sectors` | function | `arch/common/absent.c:25` | `unsigned int ide_total_sectors(void)` |
| `ide_write_sectors` | function | `arch/common/absent.c:30` | `int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf)` |
| `intel_nic_counters` | function | `arch/common/absent.c:114` | `void intel_nic_counters(unsigned int *tx, unsigned int *rx)` |
| `intel_nic_describe` | function | `arch/common/absent.c:116` | `void intel_nic_describe(void)` |
| `intel_nic_get_mac` | function | `arch/common/absent.c:113` | `void intel_nic_get_mac(unsigned char out[6])` |
| `intel_nic_init` | function | `arch/common/absent.c:110` | `int intel_nic_init(void)` |
| `intel_nic_link_up` | function | `arch/common/absent.c:115` | `int intel_nic_link_up(void)` |
| `intel_nic_poll` | function | `arch/common/absent.c:112` | `void intel_nic_poll(void)` |
| `intel_nic_send` | function | `arch/common/absent.c:111` | `int intel_nic_send(const unsigned char *frame, unsigned len)` |
| `nvme_init` | function | `arch/common/absent.c:52` | `int nvme_init(void)` |
| `nvme_note` | function | `arch/common/absent.c:55` | `const char *nvme_note(void)` |
| `nvme_present` | function | `arch/common/absent.c:53` | `int nvme_present(void)` |
| `nvme_read_sectors` | function | `arch/common/absent.c:58` | `int nvme_read_sectors(unsigned lba, unsigned count, void *buf)` |
| `nvme_register_device` | function | `arch/common/absent.c:57` | `void nvme_register_device(void)` |
| `nvme_sectors` | function | `arch/common/absent.c:56` | `unsigned long nvme_sectors(void)` |
| `nvme_version` | function | `arch/common/absent.c:54` | `unsigned nvme_version(void)` |
| `nvme_write_sectors` | function | `arch/common/absent.c:62` | `int nvme_write_sectors(unsigned lba, unsigned count, const void *buf)` |
| `pcm2_active` | function | `arch/common/absent.c:93` | `int pcm2_active(void)` |
| `pcm2_counters` | function | `arch/common/absent.c:94` | `void pcm2_counters(pcm2_counters_t *out)` |
| `pcspk_get_volume` | function | `arch/common/absent.c:105` | `unsigned pcspk_get_volume(void)` |
| `pcspk_init` | function | `arch/common/absent.c:102` | `void pcspk_init(void)` |
| `pcspk_off` | function | `arch/common/absent.c:104` | `void pcspk_off(void)` |
| `pcspk_release` | function | `arch/common/absent.c:108` | `void pcspk_release(int pid)` |
| `pcspk_set_owner` | function | `arch/common/absent.c:107` | `void pcspk_set_owner(int pid)` |
| `pcspk_set_volume` | function | `arch/common/absent.c:106` | `void pcspk_set_volume(unsigned v)` |
| `pcspk_tone` | function | `arch/common/absent.c:103` | `void pcspk_tone(unsigned freq)` |
| `rtl_counters` | function | `arch/common/absent.c:123` | `void rtl_counters(unsigned int *tx, unsigned int *rx)` |
| `rtl_get_mac` | function | `arch/common/absent.c:121` | `void rtl_get_mac(unsigned char out[NET_ETH_ALEN])` |
| `rtl_init` | function | `arch/common/absent.c:117` | `void rtl_init(void)` |
| `rtl_iobase` | function | `arch/common/absent.c:122` | `unsigned short rtl_iobase(void)` |
| `rtl_poll` | function | `arch/common/absent.c:120` | `void rtl_poll(void)` |
| `rtl_present` | function | `arch/common/absent.c:118` | `int rtl_present(void)` |
| `rtl_send` | function | `arch/common/absent.c:119` | `int rtl_send(const unsigned char *frame, unsigned len)` |
| `sb16_counters` | function | `arch/common/absent.c:99` | `void sb16_counters(sb16_counters_t *out)` |
| `sb16_mode_active` | function | `arch/common/absent.c:96` | `int sb16_mode_active(void)` |
| `sb16_present` | function | `arch/common/absent.c:95` | `int sb16_present(void)` |
| `sb16_ring_free` | function | `arch/common/absent.c:98` | `unsigned sb16_ring_free(void)` |
| `sb16_stream_count` | function | `arch/common/absent.c:97` | `int sb16_stream_count(void)` |
| `ubk_counters` | function | `arch/common/absent.c:70` | `void ubk_counters(ubk_counters_t *out)` |
| `ubk_init` | function | `arch/common/absent.c:67` | `int ubk_init(void)` |
| `ubk_present` | function | `arch/common/absent.c:68` | `int ubk_present(void)` |
| `ubk_sectors` | function | `arch/common/absent.c:69` | `unsigned long ubk_sectors(void)` |
| `usbhid_counters` | function | `arch/common/absent.c:75` | `void usbhid_counters(usbhid_counters_t *out)` |
| `usbhid_keyboard_present` | function | `arch/common/absent.c:74` | `int usbhid_keyboard_present(void)` |
| `usbhid_mouse_present` | function | `arch/common/absent.c:73` | `int usbhid_mouse_present(void)` |
| `usbhid_poll` | function | `arch/common/absent.c:72` | `int usbhid_poll(void)` |
| `xhc_counters` | function | `arch/common/absent.c:80` | `void xhc_counters(xhc_counters_t *out)` |
| `xhc_device_count` | function | `arch/common/absent.c:78` | `int xhc_device_count(void)` |
| `xhc_device_info` | function | `arch/common/absent.c:81` | `int xhc_device_info(int index, xhc_dev_t *out)` |
| `xhc_info` | function | `arch/common/absent.c:83` | `int xhc_info(unsigned *version, unsigned *slots, unsigned *ports, unsigned *ctx)` |
| `xhc_poll` | function | `arch/common/absent.c:77` | `int xhc_poll(void)` |
| `xhc_port_state` | function | `arch/common/absent.c:82` | `int xhc_port_state(int port, xhc_port_t *out)` |
| `xhc_probe_note` | function | `arch/common/absent.c:79` | `const char *xhc_probe_note(void)` |
| `MIN_TIMER_HZ` | macro | `arch/common/clock.c:10` | `#define MIN_TIMER_HZ` |
| `ktime_init` | function | `arch/common/clock.c:15` | `static void ktime_init(void)` |
| `ktime_ms` | function | `arch/common/clock.c:26` | `unsigned long ktime_ms(void)` |
| `ktime_us` | function | `arch/common/clock.c:31` | `unsigned long ktime_us(void)` |
| `platform_poweroff` | function | `arch/common/clock.c:66` | `void platform_poweroff(void)` |
| `platform_reboot` | function | `arch/common/clock.c:71` | `void platform_reboot(void)` |
| `port_tick` | function | `arch/common/clock.c:36` | `void port_tick(void)` |
| `port_tick_period` | function | `arch/common/clock.c:21` | `unsigned long port_tick_period(void)` |
| `rtc_read_date` | function | `arch/common/clock.c:53` | `int rtc_read_date(int *year, int *mon, int *day)` |
| `rtc_read_tod` | function | `arch/common/clock.c:44` | `int rtc_read_tod(int *hour, int *min, int *sec)` |
| `wall_us_now` | function | `arch/common/clock.c:60` | `unsigned long wall_us_now(void)` |
| `CLONE_CHILD_CLEARTID` | macro | `arch/common/clone.c:32` | `#define CLONE_CHILD_CLEARTID` |
| `CLONE_CHILD_SETTID` | macro | `arch/common/clone.c:34` | `#define CLONE_CHILD_SETTID` |
| `CLONE_DETACHED` | macro | `arch/common/clone.c:33` | `#define CLONE_DETACHED` |
| `CLONE_FS` | macro | `arch/common/clone.c:25` | `#define CLONE_FS` |
| `CLONE_KNOWN` | macro | `arch/common/clone.c:35` | `#define CLONE_KNOWN` |
| `CLONE_PARENT_SETTID` | macro | `arch/common/clone.c:31` | `#define CLONE_PARENT_SETTID` |
| `CLONE_SETTLS` | macro | `arch/common/clone.c:30` | `#define CLONE_SETTLS` |
| `CLONE_SIGHAND` | macro | `arch/common/clone.c:26` | `#define CLONE_SIGHAND` |
| `CLONE_SIGNAL_MASK` | macro | `arch/common/clone.c:24` | `#define CLONE_SIGNAL_MASK` |
| `CLONE_SYSVSEM` | macro | `arch/common/clone.c:29` | `#define CLONE_SYSVSEM` |
| `CLONE_THREAD` | macro | `arch/common/clone.c:28` | `#define CLONE_THREAD` |
| `CLONE_THREAD_NEEDS` | macro | `arch/common/clone.c:38` | `#define CLONE_THREAD_NEEDS` |
| `CLONE_VFORK` | macro | `arch/common/clone.c:27` | `#define CLONE_VFORK` |
| `E_AGAIN` | macro | `arch/common/clone.c:18` | `#define E_AGAIN` |
| `E_CHILD` | macro | `arch/common/clone.c:17` | `#define E_CHILD` |
| `E_INVAL` | macro | `arch/common/clone.c:20` | `#define E_INVAL` |
| `E_NOENT` | macro | `arch/common/clone.c:14` | `#define E_NOENT` |
| `E_NOEXEC` | macro | `arch/common/clone.c:16` | `#define E_NOEXEC` |
| `E_NOMEM` | macro | `arch/common/clone.c:19` | `#define E_NOMEM` |
| `E_NOSYS` | macro | `arch/common/clone.c:21` | `#define E_NOSYS` |
| `E_SRCH` | macro | `arch/common/clone.c:15` | `#define E_SRCH` |
| `E_TIMEDOUT` | macro | `arch/common/clone.c:22` | `#define E_TIMEDOUT` |
| `NO_DEADLINE` | macro | `arch/common/clone.c:48` | `#define NO_DEADLINE` |
| `PROC_SELF_EXE` | macro | `arch/common/clone.c:49` | `#define PROC_SELF_EXE` |
| `SIG_CHLD` | macro | `arch/common/clone.c:42` | `#define SIG_CHLD` |
| `SIG_CONT` | macro | `arch/common/clone.c:43` | `#define SIG_CONT` |
| `SIG_MAX` | macro | `arch/common/clone.c:46` | `#define SIG_MAX` |
| `SIG_URG` | macro | `arch/common/clone.c:44` | `#define SIG_URG` |
| `SIG_WINCH` | macro | `arch/common/clone.c:45` | `#define SIG_WINCH` |
| `TICK_US` | macro | `arch/common/clone.c:47` | `#define TICK_US` |
| `WNOHANG` | macro | `arch/common/clone.c:40` | `#define WNOHANG` |
| `WUNTRACED` | macro | `arch/common/clone.c:41` | `#define WUNTRACED` |
| `clone_known` | function | `arch/common/clone.c:83` | `static int clone_known(unsigned long flags)` |
| `exe_name` | function | `arch/common/clone.c:148` | `static void exe_name(char *out, const char *name)` |
| `exec_load` | function | `arch/common/clone.c:169` | `static long exec_load(const char *path, int argc, char **argv, char **envp, unsigned long *sp)` |
| `futex_sleep` | function | `arch/common/clone.c:332` | `static long futex_sleep(unsigned long addr, unsigned long deadline)` |
| `has_children` | function | `arch/common/clone.c:228` | `static int has_children(long pid)` |
| `idle` | function | `arch/common/clone.c:238` | `static void idle(void)` |
| `port_clear_tid` | function | `arch/common/clone.c:73` | `void port_clear_tid(unsigned long addr)` |
| `port_clone` | function | `arch/common/clone.c:101` | `long port_clone(const port_frame_t *f, unsigned long flags, unsigned long stack,                 ...` |
| `port_exe_path` | function | `arch/common/clone.c:77` | `const char *port_exe_path(void)` |
| `port_exec` | function | `arch/common/clone.c:194` | `long port_exec(port_frame_t *f, const char *path, int argc, char **argv, char **envp)` |
| `port_futex` | function | `arch/common/clone.c:352` | `long port_futex(const unsigned long *a)` |
| `port_group_pid` | function | `arch/common/clone.c:59` | `long port_group_pid(void)` |
| `port_kill` | function | `arch/common/clone.c:316` | `long port_kill(long pid, long sig)` |
| `port_parent_pid` | function | `arch/common/clone.c:67` | `long port_parent_pid(void)` |
| `port_program_begin` | function | `arch/common/clone.c:158` | `void port_program_begin(const char *name)` |
| `port_thread_id` | function | `arch/common/clone.c:63` | `long port_thread_id(void)` |
| `port_wait4` | function | `arch/common/clone.c:301` | `long port_wait4(long pid, int *status, long options)` |
| `port_waitid` | function | `arch/common/clone.c:269` | `long port_waitid(int idtype, long id, int options, int *pid_out,                  int *code_out, ...` |
| `port_waitid_has_child` | function | `arch/common/clone.c:256` | `static int port_waitid_has_child(int idtype, long id, int options)` |
| `port_waitid_match` | function | `arch/common/clone.c:245` | `static int port_waitid_match(int pid, int idtype, long id)` |
| `proc_group_of` | function | `arch/common/clone.c:55` | `int proc_group_of(int pid)` |
| `wait_borrower` | function | `arch/common/clone.c:91` | `static void wait_borrower(int pid)` |
| `ABS_RANGE` | macro | `arch/common/devices.c:160` | `#define ABS_RANGE` |
| `BLK_F_FLUSH` | macro | `arch/common/devices.c:15` | `#define BLK_F_FLUSH` |
| `BLK_QUEUE` | macro | `arch/common/devices.c:19` | `#define BLK_QUEUE` |
| `BLK_STATUS_NONE` | macro | `arch/common/devices.c:21` | `#define BLK_STATUS_NONE` |
| `BLK_TMO_MS` | macro | `arch/common/devices.c:20` | `#define BLK_TMO_MS` |
| `BLK_T_FLUSH` | macro | `arch/common/devices.c:18` | `#define BLK_T_FLUSH` |
| `BLK_T_IN` | macro | `arch/common/devices.c:16` | `#define BLK_T_IN` |
| `BLK_T_OUT` | macro | `arch/common/devices.c:17` | `#define BLK_T_OUT` |
| `BTN_LEFT` | macro | `arch/common/devices.c:157` | `#define BTN_LEFT` |
| `BTN_MIDDLE` | macro | `arch/common/devices.c:158` | `#define BTN_MIDDLE` |
| `EV_ABS` | macro | `arch/common/devices.c:155` | `#define EV_ABS` |
| `EV_KEY` | macro | `arch/common/devices.c:153` | `#define EV_KEY` |
| `EV_REL` | macro | `arch/common/devices.c:154` | `#define EV_REL` |
| `FB_ALIGN` | macro | `arch/common/devices.c:262` | `#define FB_ALIGN` |
| `FB_BPP_BYTES` | macro | `arch/common/devices.c:263` | `#define FB_BPP_BYTES` |
| `FOURCC_XR24` | macro | `arch/common/devices.c:261` | `#define FOURCC_XR24` |
| `FWCFG_DMA` | macro | `arch/common/devices.c:252` | `#define FWCFG_DMA` |
| `FWCFG_DMA_ERROR` | macro | `arch/common/devices.c:254` | `#define FWCFG_DMA_ERROR` |
| `FWCFG_DMA_READ` | macro | `arch/common/devices.c:255` | `#define FWCFG_DMA_READ` |
| `FWCFG_DMA_SELECT` | macro | `arch/common/devices.c:256` | `#define FWCFG_DMA_SELECT` |
| `FWCFG_DMA_WRITE` | macro | `arch/common/devices.c:257` | `#define FWCFG_DMA_WRITE` |
| `FWCFG_FILE_DIR` | macro | `arch/common/devices.c:253` | `#define FWCFG_FILE_DIR` |
| `FWCFG_MAX_FILES` | macro | `arch/common/devices.c:259` | `#define FWCFG_MAX_FILES` |
| `FWCFG_NAME_LEN` | macro | `arch/common/devices.c:258` | `#define FWCFG_NAME_LEN` |
| `FWCFG_TMO_MS` | macro | `arch/common/devices.c:260` | `#define FWCFG_TMO_MS` |
| `INPUT_EVENTS` | macro | `arch/common/devices.c:152` | `#define INPUT_EVENTS` |
| `INPUT_MAX` | macro | `arch/common/devices.c:151` | `#define INPUT_MAX` |
| `KEY_PC_LAST` | macro | `arch/common/devices.c:159` | `#define KEY_PC_LAST` |
| `REL_WHEEL` | macro | `arch/common/devices.c:156` | `#define REL_WHEEL` |
| `RNG_BYTES` | macro | `arch/common/devices.c:357` | `#define RNG_BYTES` |
| `RNG_TMO_MS` | macro | `arch/common/devices.c:358` | `#define RNG_TMO_MS` |
| `RNG_TRIES` | macro | `arch/common/devices.c:359` | `#define RNG_TRIES` |
| `SCAN_EXTENDED` | macro | `arch/common/devices.c:161` | `#define SCAN_EXTENDED` |
| `SCAN_RELEASE` | macro | `arch/common/devices.c:162` | `#define SCAN_RELEASE` |
| `SECTOR` | macro | `arch/common/devices.c:14` | `#define SECTOR` |
| `__attribute__` | function | `arch/common/devices.c:292` | `static volatile fwcfg_dma_t cmd __attribute__((aligned(16)));` |
| `blk_header_t` | struct | `arch/common/devices.c:24` | `` |
| `blk_range_ok` | function | `arch/common/devices.c:108` | `static int blk_range_ok(unsigned lba, unsigned count, const void *buf)` |
| `blk_request` | function | `arch/common/devices.c:67` | `static int blk_request(unsigned type, unsigned long lba, void *buf, unsigned long bytes)` |
| `fwcfg_dma` | function | `arch/common/devices.c:291` | `static int fwcfg_dma(unsigned control, void *buf, unsigned len)` |
| `fwcfg_dma_t` | struct | `arch/common/devices.c:266` | `` |
| `fwcfg_file_t` | struct | `arch/common/devices.c:272` | `` |
| `fwcfg_find` | function | `arch/common/devices.c:311` | `static unsigned fwcfg_find(const char *name)` |
| `input_event` | function | `arch/common/devices.c:225` | `static void input_event(const input_event_t *e)` |
| `input_event_t` | struct | `arch/common/devices.c:165` | `` |
| `input_key` | function | `arch/common/devices.c:205` | `static void input_key(unsigned code, int value)` |
| `ops_present` | function | `arch/common/devices.c:139` | `static int ops_present(device_t *dev)` |
| `ops_read` | function | `arch/common/devices.c:124` | `static int ops_read(device_t *dev, unsigned lba, unsigned count, void *buf)` |
| `ops_total` | function | `arch/common/devices.c:134` | `static unsigned ops_total(device_t *dev)` |
| `ops_write` | function | `arch/common/devices.c:129` | `static int ops_write(device_t *dev, unsigned lba, unsigned count, const void *buf)` |
| `port_display_init` | function | `arch/common/devices.c:326` | `int port_display_init(int width, int height)` |
| `port_entropy` | function | `arch/common/devices.c:394` | `int port_entropy(void *out, unsigned long len)` |
| `port_input_init` | function | `arch/common/devices.c:183` | `int port_input_init(void)` |
| `port_input_poll` | function | `arch/common/devices.c:240` | `void port_input_poll(void)` |
| `vblk_init` | function | `arch/common/devices.c:37` | `int vblk_init(void)` |
| `vblk_present` | function | `arch/common/devices.c:57` | `int vblk_present(void)` |
| `vblk_read_sectors` | function | `arch/common/devices.c:112` | `int vblk_read_sectors(unsigned lba, unsigned count, void *buf)` |
| `vblk_register_device` | function | `arch/common/devices.c:147` | `void vblk_register_device(void)` |
| `vblk_sectors` | function | `arch/common/devices.c:61` | `unsigned long vblk_sectors(void)` |
| `vblk_write_sectors` | function | `arch/common/devices.c:117` | `int vblk_write_sectors(unsigned lba, unsigned count, const void *buf)` |
| `virtio_entropy` | function | `arch/common/devices.c:363` | `static unsigned virtio_entropy(const unsigned char **data)` |
| `PORT_LIBC_ASSERT_H` | macro | `arch/common/libc/assert.h:3` | `#define PORT_LIBC_ASSERT_H` |
| `assert` | macro | `arch/common/libc/assert.h:5` | `#define assert(x)` |
| `EINVAL` | macro | `arch/common/libc/errno.h:5` | `#define EINVAL` |
| `ENOMEM` | macro | `arch/common/libc/errno.h:4` | `#define ENOMEM` |
| `PORT_LIBC_ERRNO_H` | macro | `arch/common/libc/errno.h:3` | `#define PORT_LIBC_ERRNO_H` |
| `FILE` | type_alias | `arch/common/libc/stdio.h:5` | `typedef struct port_file FILE;` |
| `PORT_LIBC_STDIO_H` | macro | `arch/common/libc/stdio.h:3` | `#define PORT_LIBC_STDIO_H` |
| `PORT_LIBC_STDLIB_H` | macro | `arch/common/libc/stdlib.h:3` | `#define PORT_LIBC_STDLIB_H` |
| `abort` | function | `arch/common/libc/stdlib.h:9` | `void abort(void);` |
| `abs` | function | `arch/common/libc/stdlib.h:10` | `int abs(int v);` |
| `calloc` | function | `arch/common/libc/stdlib.h:6` | `void *calloc(size_t n, size_t size);` |
| `free` | function | `arch/common/libc/stdlib.h:8` | `void free(void *p);` |
| `malloc` | function | `arch/common/libc/stdlib.h:5` | `void *malloc(size_t n);` |
| `realloc` | function | `arch/common/libc/stdlib.h:7` | `void *realloc(void *p, size_t n);` |
| `PORT_LIBC_STRING_H` | macro | `arch/common/libc/string.h:3` | `#define PORT_LIBC_STRING_H` |
| `memcmp` | function | `arch/common/libc/string.h:8` | `int memcmp(const void *a, const void *b, size_t n);` |
| `memcpy` | function | `arch/common/libc/string.h:5` | `void *memcpy(void *dst, const void *src, size_t n);` |
| `memmove` | function | `arch/common/libc/string.h:6` | `void *memmove(void *dst, const void *src, size_t n);` |
| `memset` | function | `arch/common/libc/string.h:7` | `void *memset(void *dst, int c, size_t n);` |
| `strlen` | function | `arch/common/libc/string.h:9` | `size_t strlen(const char *s);` |
| `PORT_LIBC_STRINGS_H` | macro | `arch/common/libc/strings.h:3` | `#define PORT_LIBC_STRINGS_H` |
| `PORT_LIBC_SYS_TYPES_H` | macro | `arch/common/libc/sys/types.h:3` | `#define PORT_LIBC_SYS_TYPES_H` |
| `PORT_LIBC_TIME_H` | macro | `arch/common/libc/time.h:3` | `#define PORT_LIBC_TIME_H` |
| `time_t` | type_alias | `arch/common/libc/time.h:4` | `typedef long time_t;` |
| `AT_EMPTY_PATH` | macro | `arch/common/linux_sys.c:48` | `#define AT_EMPTY_PATH` |
| `AT_FDCWD` | macro | `arch/common/linux_sys.c:46` | `#define AT_FDCWD` |
| `AT_REMOVEDIR` | macro | `arch/common/linux_sys.c:47` | `#define AT_REMOVEDIR` |
| `CLOCK_MAX` | macro | `arch/common/linux_sys.c:94` | `#define CLOCK_MAX` |
| `CLOCK_REALTIME` | macro | `arch/common/linux_sys.c:92` | `#define CLOCK_REALTIME` |
| `CLOCK_REALTIME_COARSE` | macro | `arch/common/linux_sys.c:93` | `#define CLOCK_REALTIME_COARSE` |
| `CLONE_CHILD_TID` | macro | `arch/common/linux_sys.c:109` | `#define CLONE_CHILD_TID` |
| `CLONE_PARENT_TID` | macro | `arch/common/linux_sys.c:108` | `#define CLONE_PARENT_TID` |
| `CLOSE_RANGE_CLOEXEC` | macro | `arch/common/linux_sys.c:101` | `#define CLOSE_RANGE_CLOEXEC` |
| `DENTS_MAX` | macro | `arch/common/linux_sys.c:63` | `#define DENTS_MAX` |
| `EFD_SEMAPHORE` | macro | `arch/common/linux_sys.c:61` | `#define EFD_SEMAPHORE` |
| `E_ACCES` | macro | `arch/common/linux_sys.c:31` | `#define E_ACCES` |
| `E_AGAIN` | macro | `arch/common/linux_sys.c:29` | `#define E_AGAIN` |
| `E_BADF` | macro | `arch/common/linux_sys.c:28` | `#define E_BADF` |
| `E_CHILD` | macro | `arch/common/linux_sys.c:27` | `#define E_CHILD` |
| `E_INVAL` | macro | `arch/common/linux_sys.c:34` | `#define E_INVAL` |
| `E_IO` | macro | `arch/common/linux_sys.c:43` | `#define E_IO` |
| `E_ISDIR` | macro | `arch/common/linux_sys.c:33` | `#define E_ISDIR` |
| `E_MFILE` | macro | `arch/common/linux_sys.c:35` | `#define E_MFILE` |
| `E_NAMETOOLONG` | macro | `arch/common/linux_sys.c:40` | `#define E_NAMETOOLONG` |
| `E_NOENT` | macro | `arch/common/linux_sys.c:25` | `#define E_NOENT` |
| `E_NOMEM` | macro | `arch/common/linux_sys.c:30` | `#define E_NOMEM` |
| `E_NOSYS` | macro | `arch/common/linux_sys.c:41` | `#define E_NOSYS` |
| `E_NOTDIR` | macro | `arch/common/linux_sys.c:32` | `#define E_NOTDIR` |
| `E_NOTEMPTY` | macro | `arch/common/linux_sys.c:42` | `#define E_NOTEMPTY` |
| `E_NOTTY` | macro | `arch/common/linux_sys.c:36` | `#define E_NOTTY` |
| `E_OPNOTSUPP` | macro | `arch/common/linux_sys.c:44` | `#define E_OPNOTSUPP` |
| `E_RANGE` | macro | `arch/common/linux_sys.c:39` | `#define E_RANGE` |
| `E_ROFS` | macro | `arch/common/linux_sys.c:38` | `#define E_ROFS` |
| `E_SPIPE` | macro | `arch/common/linux_sys.c:37` | `#define E_SPIPE` |
| `E_SRCH` | macro | `arch/common/linux_sys.c:26` | `#define E_SRCH` |
| `FD_CLOEXEC` | macro | `arch/common/linux_sys.c:60` | `#define FD_CLOEXEC` |
| `F_DUPFD` | macro | `arch/common/linux_sys.c:84` | `#define F_DUPFD` |
| `F_DUPFD_CLOEXEC` | macro | `arch/common/linux_sys.c:89` | `#define F_DUPFD_CLOEXEC` |
| `F_GETFD` | macro | `arch/common/linux_sys.c:85` | `#define F_GETFD` |
| `F_GETFL` | macro | `arch/common/linux_sys.c:87` | `#define F_GETFL` |
| `F_SETFD` | macro | `arch/common/linux_sys.c:86` | `#define F_SETFD` |
| `F_SETFL` | macro | `arch/common/linux_sys.c:88` | `#define F_SETFL` |
| `GAME_BUFFER_BYTES` | macro | `arch/common/linux_sys.c:112` | `#define GAME_BUFFER_BYTES` |
| `IOV_MAX` | macro | `arch/common/linux_sys.c:62` | `#define IOV_MAX` |
| `MADV_DONTNEED` | macro | `arch/common/linux_sys.c:100` | `#define MADV_DONTNEED` |
| `MAP_ANONYMOUS` | macro | `arch/common/linux_sys.c:91` | `#define MAP_ANONYMOUS` |
| `MAP_FIXED` | macro | `arch/common/linux_sys.c:90` | `#define MAP_FIXED` |
| `NS_PER_US` | macro | `arch/common/linux_sys.c:95` | `#define NS_PER_US` |
| `O_APPEND` | macro | `arch/common/linux_sys.c:52` | `#define O_APPEND` |
| `O_CLOEXEC` | macro | `arch/common/linux_sys.c:58` | `#define O_CLOEXEC` |
| `O_CREAT` | macro | `arch/common/linux_sys.c:51` | `#define O_CREAT` |
| `O_NONBLOCK` | macro | `arch/common/linux_sys.c:59` | `#define O_NONBLOCK` |
| `O_RDWR` | macro | `arch/common/linux_sys.c:50` | `#define O_RDWR` |
| `O_WRONLY` | macro | `arch/common/linux_sys.c:49` | `#define O_WRONLY` |
| `POLL_IN` | macro | `arch/common/linux_sys.c:104` | `#define POLL_IN` |
| `POLL_MAX` | macro | `arch/common/linux_sys.c:57` | `#define POLL_MAX` |
| `POLL_NVAL` | macro | `arch/common/linux_sys.c:106` | `#define POLL_NVAL` |
| `POLL_OUT` | macro | `arch/common/linux_sys.c:105` | `#define POLL_OUT` |
| `PORT_AT_EACCESS` | macro | `arch/common/linux_sys.c:506` | `#define PORT_AT_EACCESS` |
| `PORT_AT_SYMLINK_NOFOLLOW` | macro | `arch/common/linux_sys.c:505` | `#define PORT_AT_SYMLINK_NOFOLLOW` |
| `PORT_PIDFD_NONBLOCK` | macro | `arch/common/linux_sys.c:507` | `#define PORT_PIDFD_NONBLOCK` |
| `PORT_RAMFS_MAGIC` | macro | `arch/common/linux_sys.c:508` | `#define PORT_RAMFS_MAGIC` |
| `PORT_RLIMIT_HZ` | macro | `arch/common/linux_sys.c:509` | `#define PORT_RLIMIT_HZ` |
| `PORT_RUSAGE_BYTES` | macro | `arch/common/linux_sys.c:502` | `#define PORT_RUSAGE_BYTES` |
| `PORT_SIGINFO_BYTES` | macro | `arch/common/linux_sys.c:504` | `#define PORT_SIGINFO_BYTES` |
| `PORT_STATFS_BYTES` | macro | `arch/common/linux_sys.c:500` | `#define PORT_STATFS_BYTES` |
| `PORT_STATX_BYTES` | macro | `arch/common/linux_sys.c:501` | `#define PORT_STATX_BYTES` |
| `PORT_SYSINFO_BYTES` | macro | `arch/common/linux_sys.c:503` | `#define PORT_SYSINFO_BYTES` |
| `PORT_UTIME_NOW` | macro | `arch/common/linux_sys.c:498` | `#define PORT_UTIME_NOW` |
| `PORT_UTIME_OMIT` | macro | `arch/common/linux_sys.c:499` | `#define PORT_UTIME_OMIT` |
| `RLIMIT_CORE` | macro | `arch/common/linux_sys.c:99` | `#define RLIMIT_CORE` |
| `RLIMIT_DATA` | macro | `arch/common/linux_sys.c:97` | `#define RLIMIT_DATA` |
| `RLIMIT_NOFILE` | macro | `arch/common/linux_sys.c:102` | `#define RLIMIT_NOFILE` |
| `RLIMIT_STACK` | macro | `arch/common/linux_sys.c:98` | `#define RLIMIT_STACK` |
| `RLIMIT_STACK_BYTES` | macro | `arch/common/linux_sys.c:103` | `#define RLIMIT_STACK_BYTES` |
| `SOCKETS` | macro | `arch/common/linux_sys.c:56` | `#define SOCKETS` |
| `SPAWN_ARGS_MAX` | macro | `arch/common/linux_sys.c:110` | `#define SPAWN_ARGS_MAX` |
| `SPAWN_TEXT_MAX` | macro | `arch/common/linux_sys.c:111` | `#define SPAWN_TEXT_MAX` |
| `STAT_BLOCK` | macro | `arch/common/linux_sys.c:65` | `#define STAT_BLOCK` |
| `STAT_BYTES` | macro | `arch/common/linux_sys.c:64` | `#define STAT_BYTES` |
| `S_IFCHR_TTY` | macro | `arch/common/linux_sys.c:66` | `#define S_IFCHR_TTY` |
| `S_IFDIR_DEFAULT` | macro | `arch/common/linux_sys.c:70` | `#define S_IFDIR_DEFAULT` |
| `S_IFIFO_PIPE` | macro | `arch/common/linux_sys.c:67` | `#define S_IFIFO_PIPE` |
| `S_IFREG_DEFAULT` | macro | `arch/common/linux_sys.c:68` | `#define S_IFREG_DEFAULT` |
| `S_IFREG_EXEC` | macro | `arch/common/linux_sys.c:69` | `#define S_IFREG_EXEC` |
| `TCGETS` | macro | `arch/common/linux_sys.c:73` | `#define TCGETS` |
| `TCGETS2` | macro | `arch/common/linux_sys.c:77` | `#define TCGETS2` |
| `TCSETS` | macro | `arch/common/linux_sys.c:74` | `#define TCSETS` |
| `TCSETS2` | macro | `arch/common/linux_sys.c:78` | `#define TCSETS2` |
| `TCSETSF` | macro | `arch/common/linux_sys.c:75` | `#define TCSETSF` |
| `TCSETSF2` | macro | `arch/common/linux_sys.c:79` | `#define TCSETSF2` |
| `TERMINAL_SPEED` | macro | `arch/common/linux_sys.c:82` | `#define TERMINAL_SPEED` |
| `TERMIOS2_BYTES` | macro | `arch/common/linux_sys.c:80` | `#define TERMIOS2_BYTES` |
| `TERMIOS2_SPEED_AT` | macro | `arch/common/linux_sys.c:81` | `#define TERMIOS2_SPEED_AT` |
| `TERMIOS_BYTES` | macro | `arch/common/linux_sys.c:72` | `#define TERMIOS_BYTES` |
| `TIOCGWINSZ` | macro | `arch/common/linux_sys.c:83` | `#define TIOCGWINSZ` |
| `UFD_MAX` | macro | `arch/common/linux_sys.c:55` | `#define UFD_MAX` |
| `US_PER_S` | macro | `arch/common/linux_sys.c:96` | `#define US_PER_S` |
| `UTS_FIELD` | macro | `arch/common/linux_sys.c:71` | `#define UTS_FIELD` |
| `at_join` | function | `arch/common/linux_sys.c:334` | `static long at_join(long dirfd, long upath, char *out)` |
| `at_resolve` | function | `arch/common/linux_sys.c:352` | `static long at_resolve(long dirfd, long upath, char *out, unsigned want)` |
| `exec_args` | function | `arch/common/linux_sys.c:1472` | `static char **exec_args(unsigned long list, int *count)` |
| `fd_close` | function | `arch/common/linux_sys.c:217` | `static long fd_close(long fd)` |
| `fd_dup_from` | function | `arch/common/linux_sys.c:293` | `static long fd_dup_from(long fd, long lowest)` |
| `fd_install` | function | `arch/common/linux_sys.c:366` | `static long fd_install(KFILE *f, long flags)` |
| `fd_lowest` | function | `arch/common/linux_sys.c:204` | `static long fd_lowest(long from)` |
| `fd_read` | function | `arch/common/linux_sys.c:452` | `static long fd_read(long fd, char *buf, long len)` |
| `fd_share` | function | `arch/common/linux_sys.c:281` | `static long fd_share(long from, long to)` |
| `fd_slot` | function | `arch/common/linux_sys.c:166` | `static ufd_t *fd_slot(long fd)` |
| `fd_vector` | function | `arch/common/linux_sys.c:482` | `static long fd_vector(long fd, long uvec, long count, int writing)` |
| `fd_write` | function | `arch/common/linux_sys.c:465` | `static long fd_write(long fd, const char *buf, long len)` |
| `file_release` | function | `arch/common/linux_sys.c:170` | `static void file_release(KFILE *f)` |
| `file_wait` | function | `arch/common/linux_sys.c:442` | `static long file_wait(KFILE *f, char *buf, long len, int writing)` |
| `files_clear` | function | `arch/common/linux_sys.c:225` | `static void files_clear(files_t *files)` |
| `files_t` | struct | `arch/common/linux_sys.c:122` | `` |
| `is_socket` | function | `arch/common/linux_sys.c:139` | `static int is_socket(long fd)` |
| `kfd_claim_file` | function | `arch/common/linux_sys.c:194` | `long kfd_claim_file(KFILE *f, int cloexec)` |
| `kfd_get` | function | `arch/common/linux_sys.c:179` | `KFILE *kfd_get(int fd)` |
| `kfd_poll_revents` | function | `arch/common/linux_sys.c:1638` | `int kfd_poll_revents(int fd)` |
| `kfd_same_file` | function | `arch/common/linux_sys.c:187` | `int kfd_same_file(int fd, KFILE *f)` |
| `name_check` | function | `arch/common/linux_sys.c:1440` | `static long name_check(const char *path, unsigned want)` |
| `native_call` | function | `arch/common/linux_sys.c:1544` | `static long native_call(long nr, const unsigned long *a)` |
| `native_graphics` | function | `arch/common/linux_sys.c:1535` | `static long native_graphics(long on)` |
| `native_present` | function | `arch/common/linux_sys.c:1396` | `static long native_present(const unsigned long *a)` |
| `native_spawn` | function | `arch/common/linux_sys.c:1445` | `static long native_spawn(const unsigned long *a)` |
| `open_resolved` | function | `arch/common/linux_sys.c:379` | `static KFILE *open_resolved(const char *resolved, const char *mode)` |
| `open_wants` | function | `arch/common/linux_sys.c:358` | `static unsigned open_wants(long flags)` |
| `port_files_drop` | function | `arch/common/linux_sys.c:259` | `void port_files_drop(int pid)` |
| `port_files_exec` | function | `arch/common/linux_sys.c:272` | `void port_files_exec(void)` |
| `port_files_fork` | function | `arch/common/linux_sys.c:239` | `int port_files_fork(int pid)` |
| `port_files_new` | function | `arch/common/linux_sys.c:232` | `int port_files_new(int pid)` |
| `port_files_share` | function | `arch/common/linux_sys.c:254` | `void port_files_share(int pid)` |
| `port_rusage_fill` | function | `arch/common/linux_sys.c:977` | `static void port_rusage_fill(unsigned long *ru, unsigned long ticks)` |
| `port_statfs` | struct | `arch/common/linux_sys.c:511` | `` |
| `port_statfs_fill` | function | `arch/common/linux_sys.c:614` | `static void port_statfs_fill(struct port_statfs *fs, int minifs)` |
| `port_statx` | struct | `arch/common/linux_sys.c:532` | `` |
| `port_statx_from` | function | `arch/common/linux_sys.c:670` | `static void port_statx_from(const unsigned char *st, struct port_statx *x,                       ...` |
| `port_statx_ts` | struct | `arch/common/linux_sys.c:526` | `` |
| `port_syscall` | function | `arch/common/linux_sys.c:1699` | `long port_syscall(port_frame_t *fr)` |
| `port_syscall_finish` | function | `arch/common/linux_sys.c:314` | `void port_syscall_finish(int terminal)` |
| `port_syscall_start` | function | `arch/common/linux_sys.c:303` | `void port_syscall_start(int terminal)` |
| `port_sysinfo` | struct | `arch/common/linux_sys.c:559` | `` |
| `port_timespec` | struct | `arch/common/linux_sys.c:575` | `` |
| `port_user_out_ok` | function | `arch/common/linux_sys.c:329` | `int port_user_out_ok(unsigned long p, unsigned long len)` |
| `port_utimens_pick` | function | `arch/common/linux_sys.c:756` | `static long port_utimens_pick(const struct port_timespec *ts, unsigned int cur,                  ...` |
| `put_time` | function | `arch/common/linux_sys.c:1347` | `static long put_time(long out, unsigned long us, unsigned long unit)` |
| `slot_close` | function | `arch/common/linux_sys.c:211` | `static void slot_close(ufd_t *u)` |
| `socket_drop` | function | `arch/common/linux_sys.c:156` | `static long socket_drop(files_t *files, long fd)` |
| `socket_mine` | function | `arch/common/linux_sys.c:144` | `static int socket_mine(long fd)` |
| `socket_take` | function | `arch/common/linux_sys.c:148` | `static long socket_take(long fd)` |
| `spawn_args` | function | `arch/common/linux_sys.c:1413` | `static char **spawn_args(long argc, unsigned long uargv)` |
| `stat_fill` | function | `arch/common/linux_sys.c:1123` | `static void stat_fill(unsigned char *st, unsigned long ino, unsigned mode, unsigned uid,         ...` |
| `stat_path` | function | `arch/common/linux_sys.c:1138` | `static long stat_path(const char *resolved, unsigned char *st)` |
| `sys_chdir` | function | `arch/common/linux_sys.c:1223` | `static long sys_chdir(long upath)` |
| `sys_clock_gettime` | function | `arch/common/linux_sys.c:1354` | `static long sys_clock_gettime(long clock, long out)` |
| `sys_clone` | function | `arch/common/linux_sys.c:1505` | `static long sys_clone(const port_frame_t *fr)` |
| `sys_close_range` | function | `arch/common/linux_sys.c:1588` | `static long sys_close_range(unsigned long first, unsigned long last, long flags)` |
| `sys_copy_file_range` | function | `arch/common/linux_sys.c:845` | `static long sys_copy_file_range(const unsigned long *a)` |
| `sys_eventfd2` | function | `arch/common/linux_sys.c:430` | `static long sys_eventfd2(long start, long flags)` |
| `sys_execve` | function | `arch/common/linux_sys.c:1487` | `static long sys_execve(port_frame_t *fr)` |
| `sys_faccessat2` | function | `arch/common/linux_sys.c:833` | `static long sys_faccessat2(long dirfd, long upath, long mode, long flags)` |
| `sys_fadvise64` | function | `arch/common/linux_sys.c:920` | `static long sys_fadvise64(long fd, long off, long len, long advice)` |
| `sys_fchownat` | function | `arch/common/linux_sys.c:733` | `static long sys_fchownat(long dirfd, long upath, long uid, long gid,                          lon...` |
| `sys_fcntl` | function | `arch/common/linux_sys.c:1285` | `static long sys_fcntl(long fd, long cmd, long arg)` |
| `sys_fstat` | function | `arch/common/linux_sys.c:1157` | `static long sys_fstat(long fd, long out)` |
| `sys_fstatfs` | function | `arch/common/linux_sys.c:654` | `static long sys_fstatfs(long fd, long out)` |
| `sys_ftruncate` | function | `arch/common/linux_sys.c:604` | `static long sys_ftruncate(long fd, long len)` |
| `sys_getaffinity` | function | `arch/common/linux_sys.c:1600` | `static long sys_getaffinity(long size, long out)` |
| `sys_getcwd` | function | `arch/common/linux_sys.c:1238` | `static long sys_getcwd(long buf, long size)` |
| `sys_getdents64` | function | `arch/common/linux_sys.c:1246` | `static long sys_getdents64(long fd, long buf, long cap)` |
| `sys_getrandom` | function | `arch/common/linux_sys.c:1388` | `static long sys_getrandom(long out, long len)` |
| `sys_getrusage` | function | `arch/common/linux_sys.c:984` | `static long sys_getrusage(long who, long out)` |
| `sys_ioctl` | function | `arch/common/linux_sys.c:1256` | `static long sys_ioctl(long fd, long req, long arg)` |
| `sys_listxattr` | function | `arch/common/linux_sys.c:819` | `static long sys_listxattr(long upath, long buf, long size)` |
| `sys_lseek` | function | `arch/common/linux_sys.c:1109` | `static long sys_lseek(long fd, long off, long whence)` |
| `sys_mkdirat` | function | `arch/common/linux_sys.c:1207` | `static long sys_mkdirat(long dirfd, long upath, long mode)` |
| `sys_mlock` | function | `arch/common/linux_sys.c:930` | `static long sys_mlock(long addr, long len)` |
| `sys_mmap` | function | `arch/common/linux_sys.c:1312` | `static long sys_mmap(long addr, long len, long prot, long flags, long fd, long off)` |
| `sys_nanosleep` | function | `arch/common/linux_sys.c:1361` | `static long sys_nanosleep(long ureq)` |
| `sys_newfstatat` | function | `arch/common/linux_sys.c:1175` | `static long sys_newfstatat(long dirfd, long upath, long out, long flags)` |
| `sys_openat` | function | `arch/common/linux_sys.c:386` | `static long sys_openat(long dirfd, long upath, long flags)` |
| `sys_pidfd_open` | function | `arch/common/linux_sys.c:1018` | `static long sys_pidfd_open(long pid, long flags)` |
| `sys_pidfd_send_signal` | function | `arch/common/linux_sys.c:1035` | `static long sys_pidfd_send_signal(long pfd, long sig, long info, long flags)` |
| `sys_pipe2` | function | `arch/common/linux_sys.c:412` | `static long sys_pipe2(long out, long flags)` |
| `sys_pread64` | function | `arch/common/linux_sys.c:581` | `static long sys_pread64(long fd, long buf, long len, long off)` |
| `sys_prlimit` | function | `arch/common/linux_sys.c:1572` | `static long sys_prlimit(long which, long fresh, long old)` |
| `sys_pselect6` | function | `arch/common/linux_sys.c:1628` | `static long sys_pselect6(const unsigned long *a)` |
| `sys_pwrite64` | function | `arch/common/linux_sys.c:593` | `static long sys_pwrite64(long fd, long buf, long len, long off)` |
| `sys_readlinkat` | function | `arch/common/linux_sys.c:1609` | `static long sys_readlinkat(long dirfd, long upath, long out, long cap)` |
| `sys_renameat` | function | `arch/common/linux_sys.c:1216` | `static long sys_renameat(long from_dir, long from, long to_dir, long to)` |
| `sys_restart_syscall` | function | `arch/common/linux_sys.c:1105` | `static long sys_restart_syscall(void)` |
| `sys_setpgid` | function | `arch/common/linux_sys.c:1529` | `static long sys_setpgid(long pid, long pgid)` |
| `sys_sigaltstack` | function | `arch/common/linux_sys.c:945` | `static long sys_sigaltstack(long in, long out)` |
| `sys_socket_call` | function | `arch/common/linux_sys.c:1650` | `static long sys_socket_call(long nr, const unsigned long *a)` |
| `sys_statfs` | function | `arch/common/linux_sys.c:639` | `static long sys_statfs(long upath, long out)` |
| `sys_statx` | function | `arch/common/linux_sys.c:697` | `static long sys_statx(long dirfd, long upath, long flags, long mask, long out)` |
| `sys_sysinfo` | function | `arch/common/linux_sys.c:1000` | `static long sys_sysinfo(long out)` |
| `sys_uname` | function | `arch/common/linux_sys.c:1376` | `static long sys_uname(long out)` |
| `sys_unlinkat` | function | `arch/common/linux_sys.c:1186` | `static long sys_unlinkat(long dirfd, long upath, long flags)` |
| `sys_utimensat` | function | `arch/common/linux_sys.c:769` | `static long sys_utimensat(long dirfd, long upath, long upts, long flags)` |
| `sys_wait4` | function | `arch/common/linux_sys.c:1512` | `static long sys_wait4(long pid, long out, long options)` |
| `sys_waitid` | function | `arch/common/linux_sys.c:1053` | `static long sys_waitid(long idtype, long id, long out, long options)` |
| `ufd` | macro | `arch/common/linux_sys.c:130` | `#define ufd` |
| `ufd_t` | struct | `arch/common/linux_sys.c:116` | `` |
| `user_write_ok` | function | `arch/common/linux_sys.c:325` | `static int user_write_ok(unsigned long p, unsigned long len)` |
| `DISPLAY_H` | macro | `arch/common/main.c:22` | `#define DISPLAY_H` |
| `DISPLAY_W` | macro | `arch/common/main.c:21` | `#define DISPLAY_W` |
| `console_echo` | function | `arch/common/main.c:30` | `static void console_echo(int c)` |
| `port_main` | function | `arch/common/main.c:39` | `void port_main(const void *fdt)` |
| `port_ramdisk` | variable | `arch/common/main.c:25` | `extern char port_ramdisk[];` |
| `stop` | function | `arch/common/main.c:34` | `static void stop(const char *why)` |
| `GB` | macro | `arch/common/memory.c:10` | `#define GB` |
| `MB2` | macro | `arch/common/memory.c:11` | `#define MB2` |
| `TABLE_ENTRIES` | macro | `arch/common/memory.c:12` | `#define TABLE_ENTRIES` |
| `arch_ram_top` | function | `arch/common/memory.c:23` | `unsigned long arch_ram_top(void)` |
| `port_image_start` | variable | `arch/common/memory.c:14` | `extern char port_text_end[], port_image_start[];` |
| `port_memory_init` | function | `arch/common/memory.c:31` | `int port_memory_init(const void *fdt)` |
| `port_ram_bytes` | function | `arch/common/memory.c:27` | `unsigned long port_ram_bytes(void)` |
| `NET_BUF_BYTES` | macro | `arch/common/net_mmio.c:16` | `#define NET_BUF_BYTES` |

Next: [SYMBOLS_p2.md](SYMBOLS_p2.md)
