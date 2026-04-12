/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Matrix position -> LED column mapping for the Eyelash Sofle.
 *
 * Each half has 7 underglow LEDs — one per column. All keys in a column
 * share the same LED. The per-key color effect picks the color from the
 * first row of each column. The heatmap aggregates all keys in a column.
 */

#pragma once

#include <stdint.h>

#define NUM_MATRIX_POSITIONS 64
#define COLS_LEFT  6
#define COLS_RIGHT 6
#define NO_LED 0xFF

/*
 * Map a matrix position to an LED index (= column index within this half).
 * Returns NO_LED for positions on the other half or without a mapped LED.
 */
static inline uint8_t position_to_led(uint32_t pos) {
    if (pos >= NUM_MATRIX_POSITIONS) {
        return NO_LED;
    }

    uint8_t col;
    if (pos >= 52) {
        /* Row 4 (12 keys): pos 52-57 left, 58-63 right, no joystick gap. */
        uint8_t row4_idx = pos - 52;
        if (row4_idx < 6) {
            col = row4_idx; /* left half: 0-5 (but pos 52=encoder → col 0) */
        } else {
            col = row4_idx; /* right half: cols 6-11 → shift to 7-12 */
            col = row4_idx - 6 + 7;
        }
    } else {
        /* Rows 0-3 (13 keys per row). */
        col = pos % 13;
    }

    /* Left half: cols 0-5 → LEDs 0-5 */
#if (!IS_ENABLED(CONFIG_ZMK_SPLIT) || IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL))
    if (col <= 5) {
        return col;
    }
#else
    /* Right half: cols 7-12 → LEDs 0-5 (col 6 = joystick → LED 6 or skip) */
    if (col >= 7 && col <= 12) {
        return col - 7;
    }
    if (col == 6) {
        return 6; /* joystick LED, if it exists */
    }
#endif

    return NO_LED;
}

/*
 * Reverse: LED index -> representative matrix position (row 0 of that column).
 * Used by per-key effect to look up the color for each column's LED.
 */
static inline uint8_t led_to_position(uint8_t led) {
#if (!IS_ENABLED(CONFIG_ZMK_SPLIT) || IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL))
    /* Left: LED 0-5 → pos 0-5 (row 0, cols 0-5), LED 6 → pos 6 (joystick) */
    return (led <= 6) ? led : NO_LED;
#else
    /* Right: LED 0-5 → pos 7-12 (row 0, cols 7-12), LED 6 → pos 6 (joystick) */
    if (led <= 5) {
        return led + 7;
    }
    if (led == 6) {
        return 6;
    }
    return NO_LED;
#endif
}
