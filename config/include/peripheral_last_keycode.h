/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Last keycode synced from central to peripheral via BLE.
 */

#pragma once

/** Display name of the last key pressed ("" on boot). */
const char *peripheral_last_keycode(void);
