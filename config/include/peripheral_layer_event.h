/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Event raised on the peripheral when layer state is received from central.
 * Used to trigger display widget redraws.
 */

#pragma once

#include <zephyr/kernel.h>
#include <zmk/event_manager.h>

struct peripheral_layer_state_event {
    uint8_t layer_idx;
};

ZMK_EVENT_DECLARE(peripheral_layer_state_event);
