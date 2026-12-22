/*
 * ErgoAstra BLE Connection Status LED
 *
 * Uses BT_CONN_CB_DEFINE callbacks for immediate response to
 * BLE connect/disconnect events — no polling delay.
 * LED on when any LE connection exists, off when all are gone.
 *
 * SPDX-License-Identifier: MIT
 */

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/init.h>
#include <zephyr/bluetooth/conn.h>

#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(ergoastra_ble_led, LOG_LEVEL_INF);

#define DT_DRV_COMPAT zmk_ergoastra_ble_led

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

#define LED_NODE DT_PHANDLE(DT_INST(0, zmk_ergoastra_ble_led), led)
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED_NODE, gpios);

static int connection_count;

static void ble_led_connected(struct bt_conn *conn, uint8_t err)
{
	if (err) {
		LOG_WRN("Connection failed (err %u)", err);
		return;
	}
	connection_count++;
	gpio_pin_set_dt(&led, 1);
	LOG_INF("BLE connected (total: %d), LED on", connection_count);
}

static void ble_led_disconnected(struct bt_conn *conn, uint8_t reason)
{
	connection_count--;
	if (connection_count == 0) {
		gpio_pin_set_dt(&led, 0);
		LOG_INF("BLE disconnected (total: 0), LED off");
	} else {
		LOG_INF("BLE disconnected (total: %d), LED stays on",
			connection_count);
	}
}

BT_CONN_CB_DEFINE(ergoastra_ble_led_cb) = {
	.connected    = ble_led_connected,
	.disconnected = ble_led_disconnected,
};

static int ble_led_init(void)
{
	if (!device_is_ready(led.port)) {
		LOG_ERR("LED GPIO device not ready");
		return -ENODEV;
	}

	gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);

	LOG_INF("BLE status LED initialized (pin P%d.%02d)",
		led.port->name[0] == 'A' ? 0 : 1, led.pin);
	return 0;
}

SYS_INIT(ble_led_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);

#endif
