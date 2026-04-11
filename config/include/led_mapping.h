/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Matrix position <-> LED strip index mapping for the Eyelash Sofle.
 *
 * Each half has 29 per-key WS2812 LEDs: 6 per row × 4 rows + 5 bottom row.
 * No LED on the encoder (left) or joystick (middle column).
 *
 * Left half strip is wired right-to-left (LED 0 = col 5, row 0).
 * Right half strip assumed left-to-right (LED 0 = col 7, row 0).
 * If the rainbow effect zigzags, the strip snakes — swap odd rows.
 *
 * Matrix transform positions (64 total):
 *   Rows 0-3 (13 per row): 6 left + 1 joystick + 6 right
 *   Row 4   (12 total):    6 left (encoder + 5 keys) + 6 right
 *
 * Bottom row is physically offset ~2 columns to the right vs rows above.
 */

#pragma once

#include <stdint.h>

#define NUM_MATRIX_POSITIONS 64
#define LEDS_PER_HALF 29
#define NO_LED 0xFF

/*
 * position_to_led: matrix position -> LED strip index on this half.
 * Returns NO_LED for positions not on this half or without an LED.
 */

/* Left half: strip wired right-to-left within each row. */
static const uint8_t position_to_led_left[NUM_MATRIX_POSITIONS] = {
    /* row 0: pos 0-5=left, 6=joy, 7-12=right */
     5,  4,  3,  2,  1,  0,   NO_LED,  NO_LED, NO_LED, NO_LED, NO_LED, NO_LED, NO_LED,
    /* row 1 */
    11, 10,  9,  8,  7,  6,   NO_LED,  NO_LED, NO_LED, NO_LED, NO_LED, NO_LED, NO_LED,
    /* row 2 */
    17, 16, 15, 14, 13, 12,   NO_LED,  NO_LED, NO_LED, NO_LED, NO_LED, NO_LED, NO_LED,
    /* row 3 */
    23, 22, 21, 20, 19, 18,   NO_LED,  NO_LED, NO_LED, NO_LED, NO_LED, NO_LED, NO_LED,
    /* row 4: pos52=encoder(no LED), 53-57=keys, 58-63=right */
    NO_LED, 28, 27, 26, 25, 24,   NO_LED, NO_LED, NO_LED, NO_LED, NO_LED, NO_LED,
};

/* Right half: strip wired left-to-right, no joystick LED. */
static const uint8_t position_to_led_right[NUM_MATRIX_POSITIONS] = {
    /* row 0 */
    NO_LED, NO_LED, NO_LED, NO_LED, NO_LED, NO_LED,   NO_LED,   0,  1,  2,  3,  4,  5,
    /* row 1 */
    NO_LED, NO_LED, NO_LED, NO_LED, NO_LED, NO_LED,   NO_LED,   6,  7,  8,  9, 10, 11,
    /* row 2 */
    NO_LED, NO_LED, NO_LED, NO_LED, NO_LED, NO_LED,   NO_LED,  12, 13, 14, 15, 16, 17,
    /* row 3 */
    NO_LED, NO_LED, NO_LED, NO_LED, NO_LED, NO_LED,   NO_LED,  18, 19, 20, 21, 22, 23,
    /* row 4: pos52-57=left, pos58=joy(no LED), 59-63=keys */
    NO_LED, NO_LED, NO_LED, NO_LED, NO_LED, NO_LED,   NO_LED,  24, 25, 26, 27, 28,
};

/*
 * led_to_position: LED strip index -> matrix position.
 * Used by per-key color effect to look up the color for each LED.
 */
static const uint8_t led_to_position_left[LEDS_PER_HALF] = {
    /* row 0, right-to-left */  5,  4,  3,  2,  1,  0,
    /* row 1 */                18, 17, 16, 15, 14, 13,
    /* row 2 */                31, 30, 29, 28, 27, 26,
    /* row 3 */                44, 43, 42, 41, 40, 39,
    /* row 4, 5 keys only (no encoder) */
                               57, 56, 55, 54, 53,
};

static const uint8_t led_to_position_right[LEDS_PER_HALF] = {
    /* row 0, left-to-right */  7,  8,  9, 10, 11, 12,
    /* row 1 */                20, 21, 22, 23, 24, 25,
    /* row 2 */                33, 34, 35, 36, 37, 38,
    /* row 3 */                46, 47, 48, 49, 50, 51,
    /* row 4, 5 keys only (no joystick) */
                               59, 60, 61, 62, 63,
};

/* Pick the right table for this half at compile time. */
#if (!IS_ENABLED(CONFIG_ZMK_SPLIT) || IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL))
#define position_to_led position_to_led_left
#define led_to_position led_to_position_left
#else
#define position_to_led position_to_led_right
#define led_to_position led_to_position_right
#endif
