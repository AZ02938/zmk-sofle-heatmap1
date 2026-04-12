/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Toggles PWM backlight brightness based on the active layer.
 *
 * On the central half: subscribes to zmk_layer_state_changed.
 * On peripherals: subscribes to peripheral_layer_state_event (synced via BLE).
 *
 * Layer 0 (base) turns the backlight off; any other layer turns it on.
 */

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <zmk/backlight.h>
#include <zmk/event_manager.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

static void apply_layer_backlight(uint8_t layer_idx) {
    if (layer_idx == 0) {
        zmk_backlight_off();
    } else {
        zmk_backlight_on();
    }
}

/* Central: react to local layer changes directly. */
#if IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL) || !IS_ENABLED(CONFIG_ZMK_SPLIT)

#include <zmk/keymap.h>
#include <zmk/events/layer_state_changed.h>

static int layer_bl_central_listener(const zmk_event_t *eh) {
    if (as_zmk_layer_state_changed(eh)) {
        apply_layer_backlight(zmk_keymap_highest_layer_active());
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(layer_bl_central, layer_bl_central_listener);
ZMK_SUBSCRIPTION(layer_bl_central, zmk_layer_state_changed);

#endif

/* Peripheral: react to layer state synced from central. */
#if !IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL) && IS_ENABLED(CONFIG_SPLIT_LAYER_STATE_SYNC)

#include <peripheral_layer_state.h>
#include <peripheral_layer_event.h>

static int layer_bl_peripheral_listener(const zmk_event_t *eh) {
    if (as_peripheral_layer_state_event(eh)) {
        apply_layer_backlight(peripheral_layer_index());
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(layer_bl_peripheral, layer_bl_peripheral_listener);
ZMK_SUBSCRIPTION(layer_bl_peripheral, peripheral_layer_state_event);

#endif
