// Copyright 2025 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

// RGB Underglow
#define RGBLIGHT_LAYERS
#define RGBLIGHT_LAYER_BLINK
#define RGBLIGHT_LAYERS_RETAIN_VAL
#define RGBLIGHT_MAX_LAYERS 23
#define RGBLIGHT_SLEEP
#define RGBLIGHT_DEFAULT_MODE RGBLIGHT_MODE_RAINBOW_SWIRL
#define RGBLIGHT_DEFAULT_VAL 64

// Tap Hold keys
#define TAPPING_TERM 180
#define TAPPING_TERM_PER_KEY
#define QUICK_TAP_TERM 120
#define QUICK_TAP_TERM_PER_KEY
#define CHORDAL_HOLD
// applies ctrl/shift mod-taps on key down; gui/alt/meh/hyper are excluded by
// default so there is no flashing-mods problem
#define SPECULATIVE_HOLD
// chordal + speculative hold supersede it
#undef PERMISSIVE_HOLD
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY
#define FLOW_TAP_TERM 150

// Caps Word
#define DOUBLE_TAP_SHIFT_TURNS_ON_CAPS_WORD
#define CAPS_WORD_IDLE_TIMEOUT 5000

// Misc
#define TAPPING_TOGGLE 2
#define SELECT_WORD_OS_MAC
#define UNICODE_SELECTED_MODES UNICODE_MODE_MACOS

// Combo tuning
#define COMBO_TERM_PER_COMBO
#define COMBO_MUST_HOLD_MODS
#define COMBO_STRICT_TIMER
#define COMBOS_MUST_HOLD_PER_COMBO

