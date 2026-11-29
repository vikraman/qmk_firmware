// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "quantum.h"

// moonlander numbering
enum layers { QWERTY, GRAPHITE, NUM, SYM, NAV, MOUSE };

enum custom_keycodes {
    MAGIC = SAFE_RANGE,
    ST_MACRO_0,
};

enum tap_dance_codes {
    TD_BSPC,
    TD_SELWORD,
};

// qwerty
#define LC_S LCTL_T(KC_S)
#define LA_D LALT_T(KC_D)
#define LG_F LGUI_T(KC_F)
#define LS_V LSFT_T(KC_V)
#define RS_M RSFT_T(KC_M)
#define RG_J RGUI_T(KC_J)
#define RA_K LALT_T(KC_K)
#define RC_L RCTL_T(KC_L)

// graphite
#define LC_R LCTL_T(KC_R)
#define LA_T LALT_T(KC_T)
#define LG_S LGUI_T(KC_S)
#define LS_C LSFT_T(KC_C)
#define RS_P RSFT_T(KC_P)
#define RG_H RGUI_T(KC_H)
#define RA_E LALT_T(KC_E)
#define RC_I RCTL_T(KC_I)

// macbook karabiner habit
#define ME_TAB MEH_T(KC_TAB)
#define HY_SPC HYPR_T(KC_SPC)

// thumbs
#define NAV_ESC LT(NAV, KC_ESC)
#define NUM_TAB LT(NUM, KC_TAB)
#define SYM_ENT LT(SYM, KC_ENT)
// tap: magic
#define MS_MAG LT(MOUSE, KC_F23)
#define BSPC TD(TD_BSPC)
#define SELW TD(TD_SELWORD)

#define CS_LCTL OSM(MOD_LCTL)
#define CS_LSFT OSM(MOD_LSFT)
#define CS_RSFT OSM(MOD_RSFT)

// master state for the other half
typedef struct {
    bool caps_word;
    bool sentence_primed;
    bool autocorrect;
    bool sentence_case;
} user_sync_t;

extern user_sync_t user_sync;
