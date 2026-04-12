/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Event raised on the peripheral when a keycode name arrives from central.
 * Used to trigger display widget redraws.
 */

#pragma once

#include <zephyr/kernel.h>
#include <zmk/event_manager.h>

struct peripheral_last_keycode_event {
    char name[12];
};

ZMK_EVENT_DECLARE(peripheral_last_keycode_event);
