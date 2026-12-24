/* SPDX-License-Identifier: MIT */
#include <errno.h>
#include <zephyr/drivers/hwinfo.h>
#include <zephyr/drivers/watchdog.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>

static const struct device *const wdt = DEVICE_DT_GET(DT_NODELABEL(wdt0));
static int channel;
static atomic_t tx_progress;

static int recovery_watchdog_status;

/* The permanent TX loop also runs every 200 ms in BLE and USB mode.
 * No ACK or receiver presence is required to demonstrate progress. */
void radio_tx_progress(void) { atomic_set(&tx_progress, 1); }

static void check_progress(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(health_check, check_progress);

static void check_progress(struct k_work *work) {
    ARG_UNUSED(work);
    if (atomic_clear(&tx_progress)) {
        recovery_watchdog_status = wdt_feed(wdt, channel);
    }
    k_work_schedule(&health_check, K_SECONDS(2));
}

static int recovery_init(void) {
    uint32_t cause;
    if (hwinfo_get_reset_cause(&cause) == 0) {
        hwinfo_clear_reset_cause();
    }

    const struct wdt_timeout_cfg timeout = {
        .window = {.max = 12000},
        .flags = WDT_FLAG_RESET_SOC,
    };
    channel = device_is_ready(wdt) ? wdt_install_timeout(wdt, &timeout) : -ENODEV;
    recovery_watchdog_status = channel < 0 ? channel : wdt_setup(wdt, WDT_OPT_PAUSE_HALTED_BY_DBG);
    if (recovery_watchdog_status == 0) {
        k_work_schedule(&health_check, K_SECONDS(2));
    }
    return recovery_watchdog_status;
}

SYS_INIT(recovery_init, APPLICATION, 99);
