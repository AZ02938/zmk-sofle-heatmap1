/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Layer state synced from central to peripheral via BLE.
 * On central, use zmk_keymap_highest_layer_active() / zmk_keymap_layer_name() instead.
 */

#pragma once

#include <stdint.h>

/** Layer index last received from central (0 on boot). */
uint8_t peripheral_layer_index(void);

/** Layer name last received from central ("" on boot). */
const char *peripheral_layer_name(void);
