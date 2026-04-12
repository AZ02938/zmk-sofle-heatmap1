/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Stores the last keycode name received from central via the split BLE sync.
 * Raises peripheral_last_keycode_event to trigger display widget redraws.
 */

#include <string.h>
#include <zephyr/logging/log.h>

#include "peripheral_last_keycode.h"
#include "peripheral_last_keycode_event.h"

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

static char current_keycode_name[12];

void on_peripheral_last_keycode_changed(const char *name) {
    strncpy(current_keycode_name, name ? name : "", sizeof(current_keycode_name) - 1);
    current_keycode_name[sizeof(current_keycode_name) - 1] = '\0';
    LOG_DBG("Peripheral last keycode: %s", current_keycode_name);

    struct peripheral_last_keycode_event ev = {};
    strncpy(ev.name, current_keycode_name, sizeof(ev.name) - 1);
    raise_peripheral_last_keycode_event(ev);
}

const char *peripheral_last_keycode(void) {
    return current_keycode_name;
}
