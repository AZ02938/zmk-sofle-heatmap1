/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Stores typing statistics received from central via the split BLE sync.
 * Raises peripheral_typing_stats_event to trigger display widget redraws.
 */

#include <zephyr/logging/log.h>

#include "peripheral_typing_stats.h"
#include "peripheral_typing_stats_event.h"

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

static uint8_t current_wpm;
static uint32_t current_keystrokes;

void on_peripheral_typing_stats_changed(uint8_t wpm, uint32_t keystrokes) {
    current_wpm = wpm;
    current_keystrokes = keystrokes;
    LOG_DBG("Peripheral typing stats: wpm=%d keys=%u", current_wpm, current_keystrokes);

    raise_peripheral_typing_stats_event(
        (struct peripheral_typing_stats_event){.wpm = wpm, .keystrokes = keystrokes});
}

uint8_t peripheral_typing_stats_wpm(void) {
    return current_wpm;
}

uint32_t peripheral_typing_stats_keystrokes(void) {
    return current_keystrokes;
}
