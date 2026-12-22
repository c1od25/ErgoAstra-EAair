/* SPDX-License-Identifier: MIT */
#pragma once

#include <zephyr/devicetree.h>
#include <dt-bindings/zmk/matrix_transform.h>

/* The shared keymap interleaves left/right rows. Compact only on ESB;
 * USB, BLE, Studio and the five direct switches retain their stock indices. */
static const uint16_t matrix_map[] = DT_PROP(DT_NODELABEL(default_transform), map);
BUILD_ASSERT(ARRAY_SIZE(matrix_map) == 77);

static inline int air_position(uint8_t side, uint8_t position, bool decode) {
    uint8_t local = 0;
    for (uint8_t global = 0; global < ARRAY_SIZE(matrix_map); ++global) {
        if ((KT_COL(matrix_map[global]) >= 8) != side) {
            continue;
        }
        if (position == (decode ? local : global)) {
            return decode ? global : local;
        }
        ++local;
    }
    return -EINVAL;
}

/* Separate event kind, never included in pressed-key snapshots. */
#define RF24_EC11_KIND 0xf9
