/* SPDX-License-Identifier: MIT */
/* Included by the pinned ESB radio owner; never called from the IRQ callback. */
#include <zephyr/drivers/entropy.h>
#include <zephyr/sys/util.h>
#include <mbedtls/platform_util.h>
#include "eap4_root.h"
#include "eap4_esb.h"

BUILD_ASSERT(CONFIG_ESB_PIPE_COUNT > AIR_KEY_PIPE(1));
BUILD_ASSERT(CONFIG_ESB_MAX_PAYLOAD_LENGTH >= EAP4_MAX);

static int air_entropy(uint8_t out[16]) {
    const struct device *dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_entropy));
    return device_is_ready(dev) ? entropy_get_entropy(dev, out, 16) : -ENODEV;
}

static int air_ensure(struct eap4_keyboard *k, uint8_t side, uint32_t now) {
    if (!eap4_keyboard_due(k, now)) {
        return 0;
    }
    eap4_keyboard_stop(k);
    uint8_t root[16];
    int rc = -EINVAL;
    if (hex2bin(EAP4_ROOT_HEX, 32, root, sizeof(root)) == sizeof(root)) {
        rc = eap4_keyboard_start(k, EAP4_EAAIR, side, IS_RECEIVER, root, air_entropy, now,
                                  CONFIG_LAB_RF24_SEEN_WINDOW_MS * 2);
    }
    mbedtls_platform_zeroize(root, sizeof(root));
    return rc;
}

#if IS_RECEIVER
static struct eap4_keyboard sessions[2];

static void air_receive_keys(const struct esb_payload *packet) {
    uint8_t side = packet->pipe - AIR_KEY_PIPE(0);
    if (side >= ARRAY_SIZE(sessions) || packet->length != EAP4_MAX) {
        return;
    }
    struct eap4_keyboard *k = &sessions[side];
    uint32_t now = k_uptime_get_32();
    if (air_ensure(k, side, now)) {
        return;
    }
    struct air_update update = {.side = side, .before = k->keys.held};
    if (eap4_keyboard_rx(k, now, packet->data, packet->length, &update.plan)) {
        return;
    }
    if (k->session.phase == EAP4_ESTABLISHED) {
        update.held = k->keys.held;
        air_deliver(&update);
    }
    struct esb_payload ack = {.pipe = packet->pipe};
    int len = eap4_keyboard_tx(k, now, ack.data);
    if (len > 0) {
        ack.length = len;
        /* Full FIFO: the next poll retries. Never flush the other pipe. */
        esb_write_payload(&ack);
    }
}
#else
static struct eap4_keyboard sender;

bool air_connecting(void) {
    return sender.session.phase != EAP4_ESTABLISHED;
}

void air_disconnect(void) {
    eap4_keyboard_stop(&sender);
    sender.keys = (struct eap4_input){0};
}

int air_send_keys(uint64_t bitmap) {
    const uint8_t side = CONFIG_LAB_RF24_PERIPHERAL_ID;
    uint32_t now = k_uptime_get_32();
    int rc = air_ensure(&sender, side, now);
    if (rc) {
        return rc;
    }
    rc = eap4_keyboard_bitmap(&sender, bitmap, now);
    if (rc) {
        return rc;
    }
    uint8_t frame[EAP4_MAX];
    int len = eap4_keyboard_tx(&sender, now, frame);
    if (len < 0) {
        return len;
    }
    rc = send_on_pipe(AIR_KEY_PIPE(side), frame, len, false);
    if (initialized) {
        struct esb_payload ack;
        struct eap4_recovery empty;
        while (!esb_read_rx_payload(&ack)) {
            if (ack.pipe == AIR_KEY_PIPE(side)) {
                eap4_keyboard_rx(&sender, k_uptime_get_32(), ack.data, ack.length, &empty);
            }
        }
    }
    return rc;
}
#endif
