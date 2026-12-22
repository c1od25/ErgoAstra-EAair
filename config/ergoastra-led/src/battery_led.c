/*
 * ErgoAstra Battery Level GPIO LED
 *
 * LED behavior:
 *   SOC >= 20%: steady on
 *   SOC < 20%:  blinking (500ms on / 500ms off)
 *   asleep:     off (zmk_activity_state_changed → ZMK_ACTIVITY_SLEEP)
 *
 * SPDX-License-Identifier: MIT
 */

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/init.h>

#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(ergoastra_battery_led, LOG_LEVEL_INF);

#include <zmk/event_manager.h>
#include <zmk/events/activity_state_changed.h>

#define DT_DRV_COMPAT zmk_ergoastra_battery_led

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

#define LED_NODE DT_PHANDLE(DT_INST(0, zmk_ergoastra_battery_led), led)
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED_NODE, gpios);

#define BATTERY_LOW_PCT     20
#define BATTERY_BLINK_MS    500
#define BATTERY_SOC_CHECK_MS 300000

static struct k_work_delayable battery_led_work;
static uint32_t soc_check_at;
static bool led_on;
static bool blinking;
static bool asleep;

static uint8_t read_soc(void)
{
    const struct device *bat = DEVICE_DT_GET(DT_NODELABEL(vbatt));
    struct sensor_value val;
    if (!device_is_ready(bat)) return 50;
    if (sensor_sample_fetch(bat) < 0) return 50;
    if (sensor_channel_get(bat, SENSOR_CHAN_GAUGE_VOLTAGE, &val) < 0) return 50;
    int32_t mv = val.val1 * 1000 + val.val2 / 1000;
    if (mv >= 4100) return 100;
    if (mv <= 3200) return 0;
    return (uint8_t)((mv - 3200) * 100 / 900);
}

static void battery_led_apply(void)
{
    if (asleep)
    {
        gpio_pin_set_dt(&led, 0);
        return;
    }

    if (blinking)
    {
        led_on = !led_on;
        gpio_pin_set_dt(&led, led_on ? 1 : 0);
    }
    else
    {
        led_on = true;
        gpio_pin_set_dt(&led, 1);
    }
}

static void battery_led_work_handler(struct k_work *work)
{
    uint32_t now = k_uptime_get();

    if (now >= soc_check_at)
    {
        uint8_t soc = read_soc();
        soc_check_at = now + BATTERY_SOC_CHECK_MS;
        blinking = soc < BATTERY_LOW_PCT;
        LOG_INF("Battery check: %u%% (%s)", soc, blinking ? "blink" : "steady");
    }

    battery_led_apply();
    k_work_schedule(&battery_led_work, K_MSEC(blinking ? BATTERY_BLINK_MS : BATTERY_SOC_CHECK_MS));
}

static int battery_led_activity_listener(const zmk_event_t *eh)
{
    const struct zmk_activity_state_changed *ev = as_zmk_activity_state_changed(eh);
    if (ev == NULL)
    {
        return ZMK_EV_EVENT_BUBBLE;
    }

    asleep = (ev->state == ZMK_ACTIVITY_SLEEP);
    if (asleep)
    {
        k_work_cancel_delayable(&battery_led_work);
        gpio_pin_set_dt(&led, 0);
        LOG_INF("Battery LED off (asleep)");
    }
    else
    {
        soc_check_at = 0; /* re-check immediately on wake */
        k_work_schedule(&battery_led_work, K_MSEC(100));
    }

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(battery_led_activity, battery_led_activity_listener);
ZMK_SUBSCRIPTION(battery_led_activity, zmk_activity_state_changed);

static int battery_led_init(void)
{
    if (!device_is_ready(led.port))
    {
        LOG_ERR("LED GPIO not ready");
        return -ENODEV;
    }

    gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    k_work_init_delayable(&battery_led_work, battery_led_work_handler);
    soc_check_at = 0;
    k_work_schedule(&battery_led_work, K_MSEC(500));
    LOG_INF("Battery LED initialized (pin P%d.%02d)",
            led.port->name[0] == 'A' ? 0 : 1, led.pin);
    return 0;
}

SYS_INIT(battery_led_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);

#endif
