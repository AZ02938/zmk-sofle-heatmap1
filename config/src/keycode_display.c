/*
 * Copyright (c) 2026 Jan Lienemann
 * SPDX-License-Identifier: MIT
 *
 * Maps HID keycodes to short display names suitable for e-paper.
 * Compiled only on the central half (gated by CMakeLists.txt).
 */

#include <stdio.h>
#include "keycode_display.h"

/* HID Usage Pages — avoid pulling in the full dt-bindings header. */
#define USAGE_PAGE_KEY      0x07
#define USAGE_PAGE_CONSUMER 0x0C

static const char *keyboard_special_name(uint32_t kc) {
    switch (kc) {
    case 0x28: return "ENTER";
    case 0x29: return "ESC";
    case 0x2A: return "BKSP";
    case 0x2B: return "TAB";
    case 0x2C: return "SPACE";
    case 0x2D: return "-";
    case 0x2E: return "=";
    case 0x2F: return "[";
    case 0x30: return "]";
    case 0x31: return "\\";
    case 0x32: return "#";
    case 0x33: return ";";
    case 0x34: return "'";
    case 0x35: return "`";
    case 0x36: return ",";
    case 0x37: return ".";
    case 0x38: return "/";
    case 0x39: return "CAPS";
    case 0x46: return "PRTSC";
    case 0x47: return "SCRLCK";
    case 0x48: return "PAUSE";
    case 0x49: return "INS";
    case 0x4A: return "HOME";
    case 0x4B: return "PGUP";
    case 0x4C: return "DEL";
    case 0x4D: return "END";
    case 0x4E: return "PGDN";
    case 0x4F: return "RIGHT";
    case 0x50: return "LEFT";
    case 0x51: return "DOWN";
    case 0x52: return "UP";
    case 0x53: return "NUMLCK";
    /* Modifiers */
    case 0xE0: return "LCTRL";
    case 0xE1: return "LSHFT";
    case 0xE2: return "LALT";
    case 0xE3: return "LGUI";
    case 0xE4: return "RCTRL";
    case 0xE5: return "RSHFT";
    case 0xE6: return "RALT";
    case 0xE7: return "RGUI";
    default:   return NULL;
    }
}

static const char *consumer_key_name(uint32_t kc) {
    switch (kc) {
    case 0xE2: return "MUTE";
    case 0xE9: return "VOL+";
    case 0xEA: return "VOL-";
    case 0xCD: return "PLAY";
    case 0xB5: return "NEXT";
    case 0xB6: return "PREV";
    case 0xB7: return "STOP";
    case 0x30: return "POWER";
    case 0x83: return "RECALL";
    case 0x9C: return "CH+";
    case 0x9D: return "CH-";
    default:   return NULL;
    }
}

const char *keycode_display_name(uint16_t usage_page, uint32_t keycode) {
    if (usage_page == USAGE_PAGE_KEY) {
        /* Letters A-Z (HID 0x04 .. 0x1D) */
        if (keycode >= 0x04 && keycode <= 0x1D) {
            static char letter[2];
            letter[0] = 'A' + (char)(keycode - 0x04);
            letter[1] = '\0';
            return letter;
        }
        /* Digits 1-9 (HID 0x1E .. 0x26), 0 (0x27) */
        if (keycode >= 0x1E && keycode <= 0x27) {
            static char digit[2];
            digit[0] = (keycode == 0x27) ? '0' : (char)('1' + (keycode - 0x1E));
            digit[1] = '\0';
            return digit;
        }
        /* F1-F12 (HID 0x3A .. 0x45) */
        if (keycode >= 0x3A && keycode <= 0x45) {
            static char fkey[4];
            int n = (int)(keycode - 0x3A) + 1;
            snprintf(fkey, sizeof(fkey), "F%d", n);
            return fkey;
        }
        /* Named special keys */
        const char *name = keyboard_special_name(keycode);
        if (name) {
            return name;
        }
    }

    if (usage_page == USAGE_PAGE_CONSUMER) {
        const char *name = consumer_key_name(keycode);
        if (name) {
            return name;
        }
    }

    /* Fallback: hex representation */
    static char hex[8];
    snprintf(hex, sizeof(hex), "0x%02X", (unsigned)(keycode & 0xFFu));
    return hex;
}
