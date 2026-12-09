// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

// tap hold, as corne
#define TAPPING_TERM 180
#define TAPPING_TERM_PER_KEY
#define QUICK_TAP_TERM_PER_KEY
#define FLOW_TAP_TERM 150
#define CHORDAL_HOLD
#define PERMISSIVE_HOLD
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY
#define RETRO_TAPPING_PER_KEY

// modules
#define SELECT_WORD_OS_MAC

#define CAPS_WORD_IDLE_TIMEOUT 5000
#define LAYER_LOCK_IDLE_TIMEOUT 300000
#define SUPER_LEADER_TIMEOUT 2000

// unicode hex input on right opt, emacs keeps left opt as meta
#define UNICODE_SELECTED_MODES UNICODE_MODE_MACOS
#define UNICODE_KEY_MAC KC_RIGHT_ALT

// underglow, middle leds are indicators
#define RGBLIGHT_LAYERS
#define RGBLIGHT_LAYERS_RETAIN_VAL
#define RGBLIGHT_MAX_LAYERS 16
#define RGBLIGHT_SLEEP
#define RGBLIGHT_DEFAULT_MODE RGBLIGHT_MODE_RAINBOW_SWIRL
#define RGBLIGHT_DEFAULT_VAL 64
