// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

// tap hold, as moonlander
#define TAPPING_TERM 180
#define TAPPING_TERM_PER_KEY
#define QUICK_TAP_TERM_PER_KEY
#define FLOW_TAP_TERM 150
#define CHORDAL_HOLD
#define PERMISSIVE_HOLD
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY
#define RETRO_TAPPING_PER_KEY

// usb half is left; hold its top outer key while plugging in: bootloader
#define SPLIT_USB_DETECT
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET_TIMEOUT 500U
#undef BOOTMAGIC_ROW
#define BOOTMAGIC_ROW 0
#undef BOOTMAGIC_COLUMN
#define BOOTMAGIC_COLUMN 0
#undef BOOTMAGIC_ROW_RIGHT
#define BOOTMAGIC_ROW_RIGHT 4
#undef BOOTMAGIC_COLUMN_RIGHT
#define BOOTMAGIC_COLUMN_RIGHT 0

// oled map and rgb on both halves
#define SPLIT_LAYER_STATE_ENABLE
#define SPLIT_MODS_ENABLE
#define SPLIT_OLED_ENABLE
#define SPLIT_WPM_ENABLE
#define SPLIT_ACTIVITY_ENABLE
#define SPLIT_TRANSACTION_IDS_USER USER_SYNC

// 64x128 sh1107, portrait
#define OLED_DISPLAY_64X128
#define OLED_TIMEOUT 300000
#define OLED_FONT_H "keyboards/crkbd/keymaps/vikraman/font.c"
#define OLED_FONT_START 0x10
#define OLED_FONT_END 0x97

#define WPM_SAMPLE_SECONDS 10
#define WPM_SAMPLE_PERIODS 50

// modules
#define SELECT_WORD_OS_MAC

// palettefx behind the mod map; rm_next effect, rm_hueu palette
#define RGB_MATRIX_KEYPRESSES
#define PALETTEFX_ENABLE_ALL_EFFECTS
#define PALETTEFX_ENABLE_ALL_PALETTES
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_COMMUNITY_MODULE_PALETTEFX_REACTIVE

#define RGB_MATRIX_SLEEP
#define RGB_MATRIX_TIMEOUT 900000

#define CAPS_WORD_IDLE_TIMEOUT 5000
#define LAYER_LOCK_IDLE_TIMEOUT 300000
// time to read the leader hints
#define SUPER_LEADER_TIMEOUT 2000
#define NO_MUSIC_MODE

// unicode hex input on right opt, emacs keeps left opt as meta
#define UNICODE_SELECTED_MODES UNICODE_MODE_MACOS
#define UNICODE_KEY_MAC KC_RIGHT_ALT
