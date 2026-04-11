/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Stores layer state received from central via the split BLE layer sync.
 * Raises peripheral_layer_state_event to trigger display widget redraws.
 */

#include <string.h>
#include <zephyr/logging/log.h>

#include "peripheral_layer_state.h"
#include "peripheral_layer_event.h"

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

static uint8_t current_layer_idx;
static char current_layer_name[16];

void on_peripheral_layer_state_changed(uint8_t layer_idx, const char *layer_name) {
    current_layer_idx = layer_idx;
    strncpy(current_layer_name, layer_name ? layer_name : "", sizeof(current_layer_name) - 1);
    current_layer_name[sizeof(current_layer_name) - 1] = '\0';
    LOG_DBG("Peripheral layer: idx=%d name=%s", current_layer_idx, current_layer_name);

    raise_peripheral_layer_state_event(
        (struct peripheral_layer_state_event){.layer_idx = layer_idx});
}

uint8_t peripheral_layer_index(void) {
    return current_layer_idx;
}

const char *peripheral_layer_name(void) {
    return current_layer_name;
}
