/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Per-key layer color RGB effect.
 *
 * Called by the standard RGB underglow tick when this effect is selected.
 * Uses led_mapping.h to translate between matrix positions and LED strip
 * indices (the wiring order differs between halves and doesn't match the
 * matrix transform order).
 */

#include <zephyr/kernel.h>
#include <zephyr/drivers/led_strip.h>

#include "rgb_perkey_map.h"
#include "led_mapping.h"

#if (!IS_ENABLED(CONFIG_ZMK_SPLIT) || IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL))
#include <zmk/keymap.h>
#define HAS_LOCAL_LAYER_STATE 1
#else
#define HAS_LOCAL_LAYER_STATE 0
#endif

#if IS_ENABLED(CONFIG_SPLIT_LAYER_STATE_SYNC) && !HAS_LOCAL_LAYER_STATE
#include "peripheral_layer_state.h"
#define HAS_SYNCED_LAYER_STATE 1
#else
#define HAS_SYNCED_LAYER_STATE 0
#endif

static inline struct led_rgb scale_brt(struct led_rgb c) {
    uint8_t pct = CONFIG_CUSTOM_RGB_BRT_MAX;
    c.r = (uint16_t)c.r * pct / 100;
    c.g = (uint16_t)c.g * pct / 100;
    c.b = (uint16_t)c.b * pct / 100;
    return c;
}

void rgb_effect_perkey(struct led_rgb *pixels, size_t num_pixels) {
    uint8_t layer = 0;
#if HAS_LOCAL_LAYER_STATE
    layer = zmk_keymap_highest_layer_active();
#elif HAS_SYNCED_LAYER_STATE
    layer = peripheral_layer_index();
#endif

    if (layer >= PERKEY_MAX_LAYERS || !perkey_layers[layer].active) {
        for (size_t i = 0; i < num_pixels; i++) {
            pixels[i] = (struct led_rgb){0};
        }
        return;
    }

    const struct perkey_layer_config *cfg = &perkey_layers[layer];

    if (cfg->per_led != NULL) {
        /* Per-key colors: map each LED strip index to its matrix position. */
        for (size_t i = 0; i < num_pixels; i++) {
            uint8_t pos = (i < LEDS_PER_HALF) ? led_to_position[i] : NO_LED;
            if (pos != NO_LED && pos < NUM_MATRIX_POSITIONS) {
                pixels[i] = scale_brt(cfg->per_led[pos]);
            } else {
                pixels[i] = (struct led_rgb){0};
            }
        }
    } else {
        /* Uniform color for all LEDs. */
        struct led_rgb color = scale_brt(cfg->color);
        for (size_t i = 0; i < num_pixels; i++) {
            pixels[i] = color;
        }
    }
}
