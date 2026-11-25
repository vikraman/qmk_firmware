// Copyright 2025 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

// tap hold, as moonlander
#define TAPPING_TERM 180
#define FLOW_TAP_TERM 150
#define CHORDAL_HOLD
#define PERMISSIVE_HOLD
#define HOLD_ON_OTHER_KEY_PRESS
#define QUICK_TAP_TERM_PER_KEY

// usb half is left; hold its top outer key while plugging in: bootloader
#define BOOTMAGIC_ROW 0
#define BOOTMAGIC_COLUMN 7
#define BOOTMAGIC_ROW_RIGHT 4
#define BOOTMAGIC_COLUMN_RIGHT 7

// oled map sync
#define SPLIT_LAYER_STATE_ENABLE
#define SPLIT_MODS_ENABLE

#define OLED_FONT_H "keyboards/splitkb/kyria/keymaps/vikraman/font.c"
#define OLED_FONT_START 0x18
#define OLED_FONT_END 0x7E

// size
#define LAYER_STATE_8BIT
#undef LOCKING_SUPPORT_ENABLE
#undef LOCKING_RESYNC_ENABLE
#define NO_MUSIC_MODE
