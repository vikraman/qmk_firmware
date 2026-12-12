// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

// tap hold, as corne
#define TAPPING_TERM 180
#define TAPPING_TERM_PER_KEY
#define QUICK_TAP_TERM_PER_KEY
#define FLOW_TAP_TERM 150
#define CHORDAL_HOLD
#ifndef PERMISSIVE_HOLD
#    define PERMISSIVE_HOLD
#endif
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY
#define RETRO_TAPPING_PER_KEY

// modules
#define SELECT_WORD_OS_MAC

#define CAPS_WORD_IDLE_TIMEOUT 5000
#define LAYER_LOCK_IDLE_TIMEOUT 300000
// time to read the leader hints
#define SUPER_LEADER_TIMEOUT 2000
#define NO_MUSIC_MODE

// unicode hex input on right opt, emacs keeps left opt as meta
#define UNICODE_SELECTED_MODES UNICODE_MODE_MACOS
#define UNICODE_KEY_MAC KC_RIGHT_ALT

// palettefx behind the mod map, as corne
#define RGB_MATRIX_KEYPRESSES
#define PALETTEFX_ENABLE_ALL_EFFECTS
#define PALETTEFX_ENABLE_ALL_PALETTES
#undef RGB_MATRIX_DEFAULT_MODE
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_COMMUNITY_MODULE_PALETTEFX_REACTIVE

// v chatters at the board's 2 ms; per key, 5 ms
#undef DEBOUNCE
#define DEBOUNCE 5
