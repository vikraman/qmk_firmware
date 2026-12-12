// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "quantum.h"

// moonlander numbering
enum layers { QWERTY, GRAPHITE, NUM, SYM, NAV, MOUSE, MATH, GREEK, FN };

enum user_keycodes {
    MAGIC = SAFE_RANGE,
    ST_MACRO_0,
    CMD_TAB,
    STRICT_TOG,
};

// unicode_map indices, pairs are lower/shifted
// clang-format off
enum unicode_names {
    // subscripts, superscripts
    U_SUB0, U_SUB1, U_SUB2, U_SUB3, U_SUB4, U_SUB5, U_SUB6, U_SUB7, U_SUB8, U_SUB9, U_SUBMIN, U_SUBEQ,
    U_SUP0, U_SUP1, U_SUP2, U_SUP3, U_SUP4, U_SUP5, U_SUP6, U_SUP7, U_SUP8, U_SUP9,
    // math
    U_FORALL, U_EXISTS, U_BULLET, U_CDOT, U_EQUIV, U_NEQUIV, U_TO, U_IMPL, U_VDASH, U_MODELS,
    U_SIMEQ, U_CONG, U_APPROX, U_SIM, U_LANGLE, U_LBRACK2, U_RANGLE, U_RBRACK2, U_MAPSTO, U_LEADSTO,
    U_OTIMES, U_OPLUS, U_TIMES, U_UPLUS, U_MID, U_PARALL, U_CONS, U_RATIO, U_NEG, U_BOT,
    U_SUBSETEQ, U_SUPSETEQ, U_IN, U_NI, U_COMPOSE, U_DIAMOND, U_ELL, U_SHARP, U_FSEMI, U_TOP,
    // shapes
    U_HEX, U_PENT, U_TRIU, U_TRID, U_SQUARE, U_DASHBAR, U_TRIL, U_TRIR, U_BTRIR, U_WTRIR,
    // greek
    U_ALPHA, U_BETA, U_CHI, U_DELTA, U_DELTA_C, U_EPS, U_PHI, U_PHI_C, U_GAMMA, U_GAMMA_C,
    U_ETA, U_IOTA, U_THETA, U_THETA_C, U_KAPPA, U_LAMBDA, U_LAMBDA_C, U_MU, U_NU, U_OMEGA,
    U_OMEGA_C, U_PI, U_PI_C, U_RHO, U_SIGMA, U_SIGMA_C, U_TAU, U_UPS, U_VARPI, U_XI,
    U_XI_C, U_PSI, U_PSI_C, U_ZETA,
    U_POUND,
};
// clang-format on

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

// thumbs; left outer is plain esc, never held
#define NUM_TAB LT(NUM, KC_TAB)
#define NAV_BSP LT(NAV, KC_BSPC)
#define SYM_ENT LT(SYM, KC_ENT)
// tap: magic
#define CM_MAG RGUI_T(KC_F23)
#define SELW SELWORD

// word delete
#define WD_BSPC A(KC_BSPC)

#define CS_LCTL OSM(MOD_LCTL)
#define CS_LSFT OSM(MOD_LSFT)
#define CS_RGUI OSM(MOD_RGUI)

// state the rgb reads
typedef struct {
    bool caps_word;
    bool sentence_primed;
    bool layer_locked;
    bool magic_match;
    bool leader_active;
    bool macro_rec;
    // corne footprint only
    bool strict;
    // last strict change, for the side bar flash
    uint16_t strict_time;
    // fatigue ramp, 0 until a break is due
    uint8_t break_due;
    // keys that continue the leader sequence, bit per column
    uint32_t leader_next[MATRIX_ROWS];
    // strict miss: pressed, target, layer thumb
    uint16_t hint_time;
    keypos_t hint_from, hint_to, hint_thumb;
    uint8_t  hint_layer;
} user_state_t;

extern user_state_t user_state;

// rgb.c colours, for the side bars
void layer_colour(uint8_t layer, uint8_t out[3]);
void mod_colour(uint8_t mods, uint8_t out[3]);

// corne keys; the rest are 60% extras
bool in_footprint(uint8_t row, uint8_t col);
