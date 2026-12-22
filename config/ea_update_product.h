/* SPDX-License-Identifier: MIT */
#pragma once
#define EA_BOARD "NN2"
#define EA_LINEAGE "E"
#if defined(CONFIG_SHIELD_ERGOASTRA_V1_BLE_LEFT)
#define EA_TARGET "01010101"
#elif defined(CONFIG_SHIELD_ERGOASTRA_V1_BLE_RIGHT)
#define EA_TARGET "01010201"
#elif defined(CONFIG_SHIELD_ERGOASTRA_V1_BLE_DONGLE)
#define EA_TARGET "01010301"
#else
#error Unsupported EAair update target
#endif
