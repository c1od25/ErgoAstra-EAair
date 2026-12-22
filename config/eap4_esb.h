/* SPDX-License-Identifier: MIT */
#pragma once
#include "eap4_keyboard.h"

#define AIR_KEY_PIPE(side) (3 + (side))
struct air_update {
    uint64_t before, held;
    struct eap4_recovery plan;
    uint8_t side;
};

void air_deliver(const struct air_update *update);
int air_send_keys(uint64_t bitmap);
bool air_connecting(void);
void air_disconnect(void);
