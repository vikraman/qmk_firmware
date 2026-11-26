// Copyright 2025 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "defs.h"
#include "magic.h"

// qwerty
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

// graphite
#define LC_R LCTL_T(KC_R)
#define LA_T LALT_T(KC_T)
#define LG_S LGUI_T(KC_S)
#define LS_C LSFT_T(KC_C)
#define RS_P RSFT_T(KC_P)
#define RG_H RGUI_T(KC_H)
#define RA_E LALT_T(KC_E)
#define RC_I RCTL_T(KC_I)
#define HY_V HYPR_T(KC_V)

// thumbs
#define GU_SPC LGUI_T(KC_SPC)
#define NUM_TAB LT(NUM, KC_TAB)
#define SYM_ENT LT(SYM, KC_ENT)
#define SYM_TAB LT(SYM, KC_TAB)
#define NAV_ESC LT(NAV, KC_ESC)
// tap: alt repeat
#define MS_AREP LT(MOUSE, KC_F24)
#define SELW LSA(KC_RGHT)
#define BSPC TD(TD_BSPC)

// encoder clicks, outer thumb slot
#define ENC_L OM_BTNS
// btn2 is the macos two-finger click
#define ENC_R OM_BTN2

#define CS_LCTL OSM(MOD_LCTL)
#define CS_LSFT OSM(MOD_LSFT)
#define CS_RSFT OSM(MOD_RSFT)

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // inner row fused with 2u thumbs, same keycode
    [QWERTY] = LAYOUT(
        SYM_TAB, KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                                            KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSLS,
        CS_LCTL, KC_A,    LC_S,    LA_D,    LG_F,    ME_G,                                            ME_H,    RG_J,    RA_K,    RC_L,    KC_SCLN, KC_QUOT,
        CS_LSFT, KC_Z,    KC_X,    KC_C,    LS_V,    HY_B,    NUM_TAB, MAGIC,       SELW,    BSPC,    HY_N,    RS_M,    KC_COMM, KC_DOT,  KC_SLSH, CS_RSFT,
                                   ENC_L,   NAV_ESC, GU_SPC,  NUM_TAB, MAGIC,       SELW,    BSPC,    SYM_ENT, MS_AREP, ENC_R
    ),

    [GRAPHITE] = LAYOUT(
        _______, KC_Q,    KC_L,    KC_D,    KC_W,    KC_B,                                            KC_J,    KC_F,    KC_O,    KC_U,    KC_SCLN, _______,
        _______, KC_N,    LC_R,    LA_T,    LG_S,    ME_G,                                            KC_Y,    RG_H,    RA_E,    RC_I,    KC_A,    _______,
        _______, KC_Z,    KC_X,    KC_M,    LS_C,    HY_V,    _______, _______,     _______, _______, KC_K,    RS_P,    _______, _______, _______, _______,
                                   _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______
    ),

    [NUM] = LAYOUT(
        _______, KC_PERC, KC_MINS, KC_PLUS, KC_DLR,  KC_AMPR,                                         KC_EQL,  KC_7,    KC_8,    KC_9,    KC_CIRC, _______,
        _______, KC_EXLM, KC_COLN, KC_DOT,  KC_COMM, KC_PIPE,                                         A(KC_3), KC_1,    KC_2,    KC_3,    KC_UNDS, _______,
        _______, KC_CIRC, KC_SLSH, KC_ASTR, KC_HASH, KC_TILD, _______, _______,     _______, KC_0,    KC_AT,   KC_4,    KC_5,    KC_6,    KC_QUES, _______,
                                   _______, _______, KC_BSLS, _______, _______,     _______, KC_0,    KC_1,    _______, _______
    ),

    [SYM] = LAYOUT(
        _______, KC_DLR,  KC_EXLM, KC_DQUO, KC_AMPR, KC_HASH,                                         KC_EQL,  KC_RCBR, KC_LCBR, KC_CIRC, KC_SCLN, _______,
        KC_GRV,  KC_PIPE, KC_LABK, KC_MINS, KC_RABK, KC_EQL,                                          KC_LABK, KC_RPRN, KC_LPRN, KC_TILD, KC_UNDS, _______,
        _______, KC_CIRC, KC_SCLN, KC_DOT,  KC_COMM, KC_TILD, KC_SLSH, _______,     _______, _______, KC_RABK, KC_RBRC, KC_LBRC, KC_EXLM, KC_QUES, _______,
                                   _______, _______, KC_BSLS, KC_SLSH, _______,     _______, _______, _______, _______, _______
    ),

    [NAV] = LAYOUT(
        G(KC_TAB),  KC_PGUP, G(KC_LBRC), KC_UP,      G(KC_RBRC), QK_LLCK,                                         _______, _______, _______, _______, _______, _______,
        C(KC_LALT), KC_PGDN, KC_LEFT,    KC_DOWN,    KC_RGHT,    KC_DEL,                                          _______, _______, _______, _______, _______, _______,
        G(KC_GRV),  _______, KC_HOME,    ST_MACRO_0, KC_END,     KC_ENT,  _______, _______,     _______, KC_0,    _______, _______, _______, _______, _______, _______,
                                         KC_MUTE,    _______,    _______, _______, _______,     _______, KC_0,    KC_1,    _______, KC_MPLY
    ),

    [MOUSE] = LAYOUT(
        QK_LLCK, OM_W_U,  OM_BTNS, OM_U,    OM_DBLS, OM_FAST,                                         KC_MPRV, KC_F7,   KC_F8,   KC_F9,   KC_F10,  QK_BOOT,
        _______, OM_W_D,  OM_L,    OM_D,    OM_R,    OM_SLOW,                                         KC_MPLY, KC_F4,   KC_F5,   KC_F6,   KC_F11,  TO(GRAPHITE),
        _______, OM_RELS, OM_HLDS, OM_SEL1, OM_SEL2, OM_SEL3, _______, _______,     _______, _______, KC_MNXT, KC_F1,   KC_F2,   KC_F3,   KC_F12,  TO(QWERTY),
                                   _______, EE_CLR,  QK_RBT,  _______, _______,     _______, _______, _______, _______, _______
    ),
};

// thumbs neither hand
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT(
    'L', 'L', 'L', 'L', 'L', 'L',                     'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L',                     'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L', '*', '*', '*', '*', 'R', 'R', 'R', 'R', 'R', 'R',
                   '*', '*', '*', '*', '*', '*', '*', '*', '*', '*'
);
// clang-format on

// chordal hold exceptions
bool get_chordal_hold(uint16_t tap_hold_keycode, keyrecord_t *tap_hold_record, uint16_t other_keycode, keyrecord_t *other_record) {
    // hrms never chord
    if (IS_QK_MOD_TAP(tap_hold_keycode)) return false;
    return get_chordal_hold_default(tap_hold_record, other_record);
}

// magic falls back to repeat, so never remember it
bool remember_last_key_user(uint16_t keycode, keyrecord_t *record, uint8_t *remembered_mods) {
    return keycode != MAGIC && keycode != MS_AREP;
}

uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    if (keycode == GU_SPC) return 150;
    if (IS_QK_MOD_TAP(keycode)) return 100;
    return 0;
}

typedef struct {
    uint8_t step;
} tap;

enum { SINGLE_TAP = 1, SINGLE_HOLD, DOUBLE_TAP, DOUBLE_HOLD, DOUBLE_SINGLE_TAP, MORE_TAPS };

static tap td_state[1];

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

static void on_td_bspc(tap_dance_state_t *state, void *user_data) {
    if (state->count == 3) {
        tap_code16(KC_BSPC);
        tap_code16(KC_BSPC);
        tap_code16(KC_BSPC);
    }
    if (state->count > 3) {
        tap_code16(KC_BSPC);
    }
}

static void td_bspc_finished(tap_dance_state_t *state, void *user_data) {
    td_state[TD_BSPC].step = td_step(state);
    switch (td_state[TD_BSPC].step) {
        case SINGLE_TAP:
        case SINGLE_HOLD:
            register_code16(KC_BSPC);
            break;
        case DOUBLE_TAP:
            register_code16(LALT(KC_BSPC));
            break;
        case DOUBLE_SINGLE_TAP:
            tap_code16(KC_BSPC);
            register_code16(KC_BSPC);
    }
}

static void td_bspc_reset(tap_dance_state_t *state, void *user_data) {
    wait_ms(10);
    switch (td_state[TD_BSPC].step) {
        case SINGLE_TAP:
        case SINGLE_HOLD:
        case DOUBLE_SINGLE_TAP:
            unregister_code16(KC_BSPC);
            break;
        case DOUBLE_TAP:
            unregister_code16(LALT(KC_BSPC));
            break;
    }
    td_state[TD_BSPC].step = 0;
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_BSPC]    = ACTION_TAP_DANCE_FN_ADVANCED(on_td_bspc, td_bspc_finished, td_bspc_reset),
};

// orbital button mirror for wheel reports
static uint8_t om_buttons  = 0;
static uint8_t om_selected = 0;
static uint16_t om_dbls_time = 0;

// rolling backspace share of presses
static uint16_t presses = 0;
static uint16_t bspcs   = 0;

// subtraction, avr division costs flash
uint8_t bspc_rate(void) {
    uint16_t a   = bspcs * 100;
    uint8_t  pct = 0;
    while (presses && a >= presses && pct < 99) {
        a -= presses;
        pct++;
    }
    return pct;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    magic_update_buffer(keycode, record);

    if (record->event.pressed) {
        if (++presses > 500) {
            presses /= 2;
            bspcs /= 2;
        }
        if (keycode == BSPC) bspcs++;
    }

    switch (keycode) {
        case MS_AREP:
            if (record->tap.count) {
                alt_repeat_key_invoke(&record->event);
                return false;
            }
            break;
        case OM_BTN1 ... OM_BTN8:
            if (record->event.pressed) {
                om_buttons |= 1 << (keycode - OM_BTN1);
            } else {
                om_buttons &= ~(1 << (keycode - OM_BTN1));
            }
            break;
        case OM_BTNS:
            if (record->event.pressed) {
                om_buttons |= 1 << om_selected;
            } else {
                om_buttons &= ~(1 << om_selected);
            }
            break;
        case OM_HLDS:
            if (record->event.pressed) om_buttons |= 1 << om_selected;
            break;
        case OM_RELS:
            if (record->event.pressed) om_buttons &= ~(1 << om_selected);
            break;
        case OM_DBLS:
            if (record->event.pressed) om_dbls_time = timer_read();
            break;
        case OM_SEL1 ... OM_SEL8:
            if (record->event.pressed) {
                om_selected = keycode - OM_SEL1;
                om_buttons  = 0;
            }
            break;
        case CS_LCTL: {
            // double tap, caps word
            static uint16_t last_lctl_press    = 0;
            static bool     lctl_double_tapped = false;
            if (record->event.pressed) {
                lctl_double_tapped = timer_elapsed(last_lctl_press) < 200;
                last_lctl_press    = timer_read();
            } else if (lctl_double_tapped) {
                caps_word_toggle();
                lctl_double_tapped = false;
            }
            break;
        }
        case ST_MACRO_0:
            if (record->event.pressed) {
                SEND_STRING(SS_LCTL(SS_TAP(X_RIGHT)) SS_DELAY(100) SS_LCTL(SS_TAP(X_LEFT)) SS_DELAY(100) SS_LCTL(SS_LSFT(SS_TAP(X_RIGHT))));
            }
            return false;
        case MAGIC:
            magic_expand(record);
            return false;
    }
    return true;
}

#ifdef ENCODER_ENABLE
// cursor x/y, mouse: scroll, nav: volume/paging
bool encoder_update_user(uint8_t index, bool clockwise) {
    static uint16_t last  = 0;
    static uint8_t  accel = 0;
    if (IS_LAYER_ON(NAV)) {
        if (index == 0) {
            tap_code(clockwise ? KC_VOLU : KC_VOLD);
        } else {
            tap_code(clockwise ? KC_PGDN : KC_PGUP);
        }
        return false;
    }
    // skip while a double click is in flight
    if (timer_elapsed(om_dbls_time) < 150) return false;
    report_mouse_t report = {.buttons = om_buttons};
    if (IS_LAYER_ON(MOUSE)) {
        if (index == 0) {
            report.v = clockwise ? -1 : 1;
        } else {
            report.h = clockwise ? 1 : -1;
        }
    } else {
        // fast spins ramp 2..64 px per detent
        if (timer_elapsed(last) < 80) {
            if (accel < 5) accel++;
        } else {
            accel = 0;
        }
        last         = timer_read();
        int8_t step = (int8_t)(2 << accel);
        if (!clockwise) step = -step;
        if (index == 0) {
            report.x = step;
        } else {
            report.y = step;
        }
    }
    host_mouse_send(&report);
    return false;
}
#endif
