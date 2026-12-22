/* SPDX-License-Identifier: MIT */
#pragma once
#include <stdbool.h>
#include <stdint.h>

/* Key packets only: byte 4 stays reserved for the output query. Bytes 5..10
 * describe the TX stream immediately BEFORE this edge, never queued future keys. */
#define AIR_INPUT_TAG 0xA1u
#define AIR_HOLD_TIMEOUT_MS 400u

static inline uint64_t air_input_payload(uint64_t before, uint8_t query) {
    return ((uint64_t)AIR_INPUT_TAG << 56) | ((before & UINT64_C(0xffffffffffff)) << 8) | query;
}

static inline uint64_t air_input_before(const uint8_t pkt[12], uint64_t known, bool gap) {
    if (pkt[11] != AIR_INPUT_TAG) {
        return known;
    }
    uint64_t before = 0;
    for (int i = 10; i >= 5; --i) {
        before = (before << 8) | pkt[i];
    }
    /* Only reconstruct an opposite edge on this key with evidence of loss.
     * A first release after reconnect must never invent a tap. */
    uint64_t bit = UINT64_C(1) << pkt[2];
    return gap ? before : (before & ~bit) | (known & bit);
}
