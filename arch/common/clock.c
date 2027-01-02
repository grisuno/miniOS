/** Docstring: Time on a device-tree machine: a free-running counter whose rate
 * port_timer_hz reports, and the wall clock port_rtc_seconds reads. */
#include "kernel.h"
#include "sched.h"
#include "ktime.h"
#include "rtc.h"
#include "arch/common/port.h"

/** Docstring: Slowest counter accepted: one step per millisecond. */
#define MIN_TIMER_HZ 1000UL

static unsigned long timer_hz;
static unsigned long timer_start;

static void ktime_init(void) {
    timer_hz = port_timer_hz();
    if (timer_hz < MIN_TIMER_HZ) timer_hz = MIN_TIMER_HZ;
    timer_start = arch_cycle_counter();
}

unsigned long port_tick_period(void) {
    if (!timer_hz) ktime_init();
    return timer_hz / PORT_TICK_HZ;
}

unsigned long ktime_ms(void) {
    if (!timer_hz) ktime_init();
    return (arch_cycle_counter() - timer_start) / (timer_hz / 1000UL);
}

unsigned long ktime_us(void) {
    if (!timer_hz) ktime_init();
    return ktime_us_from_delta(arch_cycle_counter() - timer_start, timer_hz / 1000UL);
}

void port_tick(void) {
    sys_ticks++;
    if (current_pid >= 0 && current_pid < MAX_PROCS &&
        procs[current_pid].state == PROC_RUNNING)
        procs[current_pid].cpu_ticks++;
    port_input_poll();
}

int rtc_read_tod(int *hour, int *min, int *sec) {
    unsigned long t = port_rtc_seconds();
    if (!t || !hour || !min || !sec) return 0;
    *hour = (int)(t / 3600UL % 24UL);
    *min = (int)(t / 60UL % 60UL);
    *sec = (int)(t % 60UL);
    return 1;
}

int rtc_read_date(int *year, int *mon, int *day) {
    unsigned long t = port_rtc_seconds();
    if (!t || !year || !mon || !day) return 0;
    rtc_civil_from_days((long)(t / 86400UL), year, mon, day);
    return 1;
}

unsigned long wall_us_now(void) {
    static unsigned long boot_seconds;
    if (!boot_seconds) boot_seconds = port_rtc_seconds() - ktime_ms() / 1000UL;
    return boot_seconds * 1000000UL + ktime_us();
}

void platform_poweroff(void) {
    port_firmware_stop(0);
    for (;;) arch_halt();
}

void platform_reboot(void) {
    port_firmware_stop(1);
    for (;;) arch_halt();
}
