/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Heatmap RGB effect.
 *
 * Called by the standard RGB underglow tick when this effect is selected.
 * Tracks keypress frequency per key position. Recently pressed keys glow
 * red (hot), fading through blue to dark (cold). Resets on boot.
 *
 * Uses led_mapping.h for matrix position <-> LED strip index translation.
 */

#include <string.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/led_strip.h>

#include <zmk/event_manager.h>
#include <zmk/events/position_state_changed.h>
#include <zmk/workqueue.h>

#include "led_mapping.h"

#define KEYS_PER_ROW 13

static uint8_t key_heat[NUM_MATRIX_POSITIONS];

/* Forward declaration so the event listener can check current mode. */
bool rgb_heatmap_is_active(void);

/* --- Brightness --- */

static inline struct led_rgb scale_brt(struct led_rgb c) {
    uint8_t pct = CONFIG_CUSTOM_RGB_BRT_MAX;
    c.r = (uint16_t)c.r * pct / 100;
    c.g = (uint16_t)c.g * pct / 100;
    c.b = (uint16_t)c.b * pct / 100;
    return c;
}

/* --- Render (called by rgb_underglow tick) --- */

void rgb_effect_heatmap(struct led_rgb *pixels, size_t num_pixels) {
    for (size_t i = 0; i < num_pixels; i++) {
        /* Map LED strip index to matrix position. */
        uint8_t pos = (i < LEDS_PER_HALF) ? led_to_position[i] : NO_LED;
        uint8_t h = (pos != NO_LED && pos < NUM_MATRIX_POSITIONS) ? key_heat[pos] : 0;

        if (h == 0) {
            pixels[i] = (struct led_rgb){.r = 0, .g = 0, .b = 0};
        } else {
            uint16_t t = h;
            struct led_rgb c = {
                .r = (uint8_t)((t * t) >> 8),
                .g = 0,
                .b = (uint8_t)(((256 - t) * h) >> 8),
            };
            pixels[i] = scale_brt(c);
        }
    }
}

/* --- Decay timer --- */

static void heatmap_decay_work_handler(struct k_work *work) {
    for (uint32_t i = 0; i < NUM_MATRIX_POSITIONS; i++) {
        if (key_heat[i] > 0) {
            key_heat[i]--;
        }
    }
}

K_WORK_DEFINE(heatmap_decay_work, heatmap_decay_work_handler);

static void heatmap_decay_tick(struct k_timer *timer) {
    if (rgb_heatmap_is_active()) {
        k_work_submit_to_queue(zmk_workqueue_lowprio_work_q(), &heatmap_decay_work);
    }
}

K_TIMER_DEFINE(heatmap_decay_timer, heatmap_decay_tick, NULL);

void rgb_heatmap_start(void) {
    memset(key_heat, 0, sizeof(key_heat));
    k_timer_start(&heatmap_decay_timer, K_MSEC(CONFIG_CUSTOM_RGB_HEATMAP_DECAY_MS),
                  K_MSEC(CONFIG_CUSTOM_RGB_HEATMAP_DECAY_MS));
}

void rgb_heatmap_stop(void) {
    k_timer_stop(&heatmap_decay_timer);
}

/* --- Neighbor heating (QMK-style heat spread) --- */

static void add_heat(uint32_t pos, uint8_t amount) {
    if (pos >= NUM_MATRIX_POSITIONS) {
        return;
    }
    if (key_heat[pos] <= (255 - amount)) {
        key_heat[pos] += amount;
    } else {
        key_heat[pos] = 255;
    }
}

static void heat_with_neighbors(uint32_t position, uint8_t bump) {
    add_heat(position, bump);

    uint8_t neighbor_bump = bump / 4;
    if (neighbor_bump == 0) {
        return;
    }

    /* Horizontal neighbors: only within the same half (don't cross the middle). */
    uint8_t col = position % KEYS_PER_ROW;
    if (col > 0 && col != 6) {
        add_heat(position - 1, neighbor_bump);
    }
    if (col < KEYS_PER_ROW - 1 && col != 5) {
        add_heat(position + 1, neighbor_bump);
    }

    /* Vertical neighbors (±1 row). */
    if (position >= KEYS_PER_ROW) {
        add_heat(position - KEYS_PER_ROW, neighbor_bump);
    }
    if (position + KEYS_PER_ROW < NUM_MATRIX_POSITIONS) {
        add_heat(position + KEYS_PER_ROW, neighbor_bump);
    }
}

/* --- Event listener: key presses --- */

static int heatmap_event_listener(const zmk_event_t *eh) {
    const struct zmk_position_state_changed *ev = as_zmk_position_state_changed(eh);
    if (ev == NULL || !ev->state || !rgb_heatmap_is_active()) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    /* Only track keys pressed on this half — ignore forwarded remote keys. */
    if (ev->source != ZMK_POSITION_STATE_CHANGE_SOURCE_LOCAL) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    if (ev->position < NUM_MATRIX_POSITIONS) {
        heat_with_neighbors(ev->position, CONFIG_CUSTOM_RGB_HEATMAP_BUMP);
    }

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(custom_rgb_heatmap, heatmap_event_listener);
ZMK_SUBSCRIPTION(custom_rgb_heatmap, zmk_position_state_changed);
