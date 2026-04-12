/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Converts HID keycode to a short display name (max ~8 chars).
 * Used on the central half to generate the string sent to peripherals.
 */

#pragma once

#include <stdint.h>

/**
 * Return a short human-readable name for the given HID keycode.
 * The returned pointer is valid until the next call (static buffer).
 */
const char *keycode_display_name(uint16_t usage_page, uint32_t keycode);
