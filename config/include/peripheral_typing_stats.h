/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Typing statistics synced from central to peripheral via BLE.
 */

#pragma once

#include <stdint.h>

/** Current words-per-minute (0 on boot / idle). */
uint8_t peripheral_typing_stats_wpm(void);

/** Cumulative keystroke count for this session. */
uint32_t peripheral_typing_stats_keystrokes(void);
