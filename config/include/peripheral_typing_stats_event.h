/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Event raised on the peripheral when typing statistics arrive from central.
 */

#pragma once

#include <zephyr/kernel.h>
#include <zmk/event_manager.h>

struct peripheral_typing_stats_event {
    uint8_t wpm;
    uint32_t keystrokes;
};

ZMK_EVENT_DECLARE(peripheral_typing_stats_event);
