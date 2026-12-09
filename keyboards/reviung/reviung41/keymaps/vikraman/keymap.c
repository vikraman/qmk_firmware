/* Copyright 2020 gtips
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#include QMK_KEYBOARD_H

#include <print.h>

#include "defs.h"
#include "magic.h"

#define EMACS TG(_EMACS)
#define GREEK TG(_GREEK)

#define PREV G(KC_LBRC)
#define NEXT G(KC_RBRC)

enum {
    TD_TAB_ESC,
    TD_ESC_GRV,
    TD_SELWORD,
};

#include "unicode.c"

// clang-format off

#define QWERTY DF(_QWERTY)
#define GRAPHITE DF(_GRAPHITE)

// bottom row: magic tab space bksp enter
#define CS_LT2 LT(_NAV,    MAGIC)   // hold: nav
#define CS_LT1 LGUI_T(KC_TAB)       // hold: cmd
#define CS_SPC HYPR_T(KC_SPC)       // hold: hyper
#define CS_RT1 LT(_NUM,    KC_BSPC) // hold: num
#define CS_RT2 LT(_SYMBOL, KC_ENT)  // hold: symbol

#define KC_POUN LALT(KC_3) // Mac+ANSI specific

// QWERTY
#define LC_S LCTL_T(KC_S)
#define LA_D LALT_T(KC_D)
#define LG_F LGUI_T(KC_F)
#define LS_V LSFT_T(KC_V)
#define RS_M RSFT_T(KC_M)
#define RG_J RGUI_T(KC_J)
#define RA_K LALT_T(KC_K)
#define RC_L RCTL_T(KC_L)
#define ME_G MEH_T(KC_G)
#define ME_H MEH_T(KC_H)
#define HY_B HYPR_T(KC_B)
#define HY_N HYPR_T(KC_N)

// GRAPHITE-MOD
#define LC_R LCTL_T(KC_R)
#define LA_T LALT_T(KC_T)
#define LG_S LGUI_T(KC_S)
#define LS_C LSFT_T(KC_C)
#define RS_P RSFT_T(KC_P)
#define RG_H RGUI_T(KC_H)
#define RA_E LALT_T(KC_E)
#define RC_I RCTL_T(KC_I)
#define HY_V HYPR_T(KC_V)

// NUM
#define LC_COLN LCTL_T(KC_COLN)
#define LA_DOT  LALT_T(KC_DOT)
#define LG_COMM LGUI_T(KC_COMM)
#define LS_HASH LSFT_T(KC_HASH)

// SYMBOL
#define LC_LT   LCTL_T(KC_LT)
#define LA_MINS LALT_T(KC_MINS)
#define LG_GT   LGUI_T(KC_GT)
#define LS_COMM LSFT_T(KC_COMM)

// NAV
#define RS_RBRC RSFT_T(KC_RBRC)
#define RG_RPRN RGUI_T(KC_RPRN)
#define RA_LPRN LALT_T(KC_LPRN)
#define RC_TILD RCTL_T(KC_TILD)

#include "g/keymap_combo.h"

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_QWERTY] = LAYOUT(
        TD(TD_TAB_ESC),   KC_Q,   KC_W,   KC_E,  KC_R,   KC_T,            KC_Y,   KC_U,      KC_I,     KC_O,      KC_P,         KC_BSLS,
         OSM(MOD_LCTL),   KC_A,   LC_S,   LA_D,  LG_F,   ME_G,            ME_H,   RG_J,      RA_K,     RC_L,   KC_SCLN,         KC_QUOT,
         OSM(MOD_LSFT),   KC_Z,   KC_X,   KC_C,  LS_V,   HY_B,            HY_N,   RS_M,   KC_COMM,   KC_DOT,   KC_SLSH,  RSFT_T(KC_ENT),
                                            CS_LT2,   CS_LT1,   CS_SPC,   CS_RT1,   CS_RT2
    ),

    [_GRAPHITE] = LAYOUT(
        TD(TD_TAB_ESC),   KC_Q,   KC_L,   KC_D,   KC_W,   KC_B,           KC_J,   KC_F,      KC_O,     KC_U,   KC_SCLN,         KC_BSLS,
         OSM(MOD_LCTL),   KC_N,   LC_R,   LA_T,   LG_S,   ME_G,           KC_Y,   RG_H,      RA_E,     RC_I,      KC_A,         KC_QUOT,
         OSM(MOD_LSFT),   KC_Z,   KC_X,   KC_M,   LS_C,   HY_V,           KC_K,   RS_P,   KC_COMM,   KC_DOT,   KC_SLSH,  RSFT_T(KC_ENT),
                                            CS_LT2,   CS_LT1,   CS_SPC,   CS_RT1,   CS_RT2
    ),

    [_NUM] = LAYOUT(
        _______, KC_PERC, KC_MINS, KC_PLUS,  KC_DLR, KC_AMPR,                   KC_EQL,    KC_7,    KC_8,   KC_9,  KC_CIRC, _______,
        _______, KC_EXLM, LC_COLN,  LA_DOT, LG_COMM, KC_PIPE,                  KC_POUN,    KC_1,    KC_2,   KC_3,     KC_0, _______,
        _______, KC_CIRC, KC_SLSH, KC_ASTR, LS_HASH, KC_TILD,                    KC_AT,    KC_4,    KC_5,   KC_6,  KC_UNDS, _______,
                                            _______,   _______,   _______,   _______,   _______
    ),

    [_SYMBOL] = LAYOUT(
    TD(TD_ESC_GRV), KC_DLR, KC_EXLM, KC_DQUO, KC_AMPR, KC_HASH,               KC_EQL, KC_RCBR, KC_LCBR, KC_CIRC, KC_SCLN, _______,
        _______, KC_PIPE,   LC_LT, LA_MINS,   LG_GT,  KC_EQL,                    KC_LT, RG_RPRN, RA_LPRN, RC_TILD, KC_UNDS, _______,
        _______, KC_CIRC, KC_COLN,  KC_DOT, LS_COMM, KC_TILD,                    KC_GT, RS_RBRC, KC_LBRC, KC_EXLM, KC_QUES, _______,
                                            _______,   _______,   _______,   _______,   _______
    ),

    [_NAV] = LAYOUT(
        ALT_TAB,   KC_PGUP,     PREV,          KC_UP,   NEXT, QK_LLCK,           KC_EQL, KC_RCBR, KC_LCBR, KC_CIRC, KC_SCLN,  LEADER,
         QK_REP,   KC_PGDN,  KC_LEFT,        KC_DOWN, KC_RGHT,  KC_DEL,           KC_LT,  RG_RPRN, RA_LPRN, RC_TILD, KC_UNDS, _______,
     ST_MACRO_0, C(KC_TAB),  KC_HOME, TD(TD_SELWORD),  KC_END,  KC_ENT,           KC_GT,  RS_RBRC, KC_LBRC, KC_EXLM, KC_QUES, _______,
                                                _______,   _______,  _______,  _______,  _______
    ),

    [_MOUSE] = LAYOUT(
        _______, OM_SEL1,  OM_W_L,    OM_U,  OM_W_R, QK_LLCK,                  _______, _______, _______, _______, _______, _______,
        _______, OM_SEL2,    OM_L,    OM_D,    OM_R,  KC_DEL,                  _______, _______, _______, _______, _______, _______,
        _______, OM_SEL3,  OM_W_D, OM_DBLS,  OM_W_U,  KC_ENT,                  _______, _______, _______, _______, _______, _______,
                                                OM_HLDS,  OM_RELS,  OM_BTNS,  OM_FAST,  OM_SLOW
    ),

    [_EMACS] = LAYOUT(
        EMACS,   EM_MX,   EM_FILE, EM_FIND, EM_IBUF,  EM_BUF,              EM_MAGIT, EM_PROJ,  EM_RG,   EM_AGEN,  EM_CAPT, EM_SAVE,
        _______, C(KC_A), A(KC_B), C(KC_B), C(KC_F),  C(KC_E),               A(KC_F),  C(KC_P), C(KC_N), C(KC_K), C(KC_Y), EM_QUIT,
        _______, EM_MARK, C(KC_W), A(KC_W), C(KC_Y),  C(KC_D),              EM_OWIN,  EM_DWIN, EM_SWIN, EM_VWIN, C(KC_SLSH),  KC_ENT,
                                            _______,  _______,  _______,   _______,  _______
    ),

    [_GREEK] = LAYOUT(
        GREEK, UC_MAC, UM(GR_ALPHA), UM(GR_BETA), UM(GR_GAMMA), UM(GR_DELTA),  UM(GR_EPSILON),    UM(GR_ZETA),  UM(GR_ETA),      UM(GR_THETA), UM(GR_IOTA),    UM(GR_KAPPA),
        UM(GR_LAMBDA), UM(GR_MU), UM(GR_NU), UM(GR_XI), UM(GR_OMICRON), UM(GR_PI),    UM(GR_RHO),      UM(GR_SIGMA), UM(GR_TAU),      UM(GR_UPSILON), UM(GR_PHI),     UM(GR_CHI),
        UM(GR_PSI), UM(GR_OMEGA), UM(GR_ALPHA_CAP), UM(GR_GAMMA_CAP), UM(GR_DELTA_CAP), UM(GR_THETA_CAP), UM(GR_LAMBDA_CAP), UM(GR_XI_CAP), UM(GR_PI_CAP), UM(GR_SIGMA_CAP), UM(GR_PHI_CAP), UM(GR_PSI_CAP),
                                            UM(GR_OMEGA_CAP), UM(M_FORALL), UM(M_EXISTS), UM(M_IMPLIES), UM(M_IFF)
    ),

    [_ADJUST] = LAYOUT(
        UG_VALU, UG_SATU, UG_HUEU,              UG_NEXT, UG_SPDU, UG_TOGG,       EE_CLR,   KC_F7,   KC_F8,   KC_F9,  KC_F12,   QWERTY,
        UG_VALD, UG_SATD, UG_HUED,              UG_PREV, UG_SPDD, VK_TOGG,       UC_MAC,   KC_F1,   KC_F2,   KC_F3,  KC_F10, GRAPHITE,
        AC_TOGG, QK_REP,  SENTENCE_CASE_TOGGLE, DB_TOGG, QK_AREP, QK_LLCK,      QK_BOOT,   KC_F4,   KC_F5,   KC_F6,  KC_F11,   QK_RBT,
                                                  EMACS, _______,   GREEK,      _______, _______
    ),
};
// clang-format on

typedef struct {
    bool    is_press_action;
    uint8_t step;
} tap;

enum { SINGLE_TAP = 1, SINGLE_HOLD, DOUBLE_TAP, DOUBLE_HOLD, DOUBLE_SINGLE_TAP, MORE_TAPS };

static tap td_state[3];

static uint8_t td_step(tap_dance_state_t *state) {
    if (state->count == 1) {
        if (state->interrupted || !state->pressed)
            return SINGLE_TAP;
        else
            return SINGLE_HOLD;
    } else if (state->count == 2) {
        if (state->interrupted)
            return DOUBLE_SINGLE_TAP;
        else if (state->pressed)
            return DOUBLE_HOLD;
        else
            return DOUBLE_TAP;
    }
    return MORE_TAPS;
}

static void td_esc_grv_finished(tap_dance_state_t *state, void *user_data) {
    td_state[TD_ESC_GRV].step = td_step(state);
    switch (td_state[TD_ESC_GRV].step) {
        case SINGLE_TAP:
            tap_code16(KC_ESC);
            break;
        case SINGLE_HOLD:
            tap_code16(KC_GRV);
            break;
    }
}

static void td_esc_grv_reset(tap_dance_state_t *state, void *user_data) {
    td_state[TD_ESC_GRV].step = 0;
}

// tap_code16 skips process_record, module keycodes need this
void tap_module_keycode(uint16_t keycode) {
    keyrecord_t record = {
        .event =
            {
                .key     = {.row = 254, .col = 254},
                .time    = (uint16_t)(timer_read() | 1),
                .type    = KEY_EVENT,
                .pressed = true,
            },
        .keycode = keycode,
    };
    process_record(&record);
    record.event.pressed = false;
    record.event.time    = (uint16_t)(timer_read() | 1);
    process_record(&record);
}

static void td_selword_finished(tap_dance_state_t *state, void *user_data) {
    td_state[TD_SELWORD].step = td_step(state);
    switch (td_state[TD_SELWORD].step) {
        case SINGLE_TAP:
            tap_module_keycode(SELWORD); // forward word
            break;
        case SINGLE_HOLD:
            tap_module_keycode(SELLUP); // line up
            break;
        case DOUBLE_TAP:
            tap_module_keycode(SELWBAK); // backward word
            break;
    }
}

static void td_selword_reset(tap_dance_state_t *state, void *user_data) {
    td_state[TD_SELWORD].step = 0;
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_TAB_ESC] = ACTION_TAP_DANCE_DOUBLE(KC_TAB, KC_ESC),
    [TD_ESC_GRV] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, td_esc_grv_finished, td_esc_grv_reset),
    [TD_SELWORD] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, td_selword_finished, td_selword_reset),
};

// Shift + Backspace → Forward Delete
const key_override_t shift_bksp_del = ko_make_basic(MOD_MASK_SHIFT, KC_BSPC, KC_DEL);

const key_override_t *const key_overrides[] = {
    &shift_bksp_del,
};

#include "callbacks.c"
#include "rgb.c"
