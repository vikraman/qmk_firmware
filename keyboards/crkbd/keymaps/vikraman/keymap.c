// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "defs.h"
#include "magic.h"
#include "transactions.h"

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [QWERTY] = LAYOUT_split_3x6_3(
        ME_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                         KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSLS,
        CS_LCTL, KC_A,    LC_S,    LA_D,    LG_F,    KC_G,                         KC_H,    RG_J,    RA_K,    RC_L,    KC_SCLN, KC_QUOT,
        CS_LSFT, KC_Z,    KC_X,    KC_C,    LS_V,    KC_B,                         KC_N,    RS_M,    KC_COMM, KC_DOT,  KC_SLSH, CS_RSFT,
                                            NAV_ESC, NUM_TAB, HY_SPC,     BSPC,    SYM_ENT, MS_MAG
    ),

    [GRAPHITE] = LAYOUT_split_3x6_3(
        _______, KC_Q,    KC_L,    KC_D,    KC_W,    KC_B,                         KC_J,    KC_F,    KC_O,    KC_U,    KC_SCLN, _______,
        _______, KC_N,    LC_R,    LA_T,    LG_S,    KC_G,                         KC_Y,    RG_H,    RA_E,    RC_I,    KC_A,    _______,
        _______, KC_Z,    KC_X,    KC_M,    LS_C,    KC_V,                         KC_K,    RS_P,    _______, _______, _______, _______,
                                            _______, _______, _______,    _______, _______, _______
    ),

    [NUM] = LAYOUT_split_3x6_3(
        _______, KC_PERC, KC_MINS, KC_PLUS, KC_DLR,  KC_AMPR,                      KC_EQL,  KC_7,    KC_8,    KC_9,    KC_CIRC, _______,
        _______, KC_EXLM, KC_COLN, KC_DOT,  KC_COMM, KC_PIPE,                      A(KC_3), KC_1,    KC_2,    KC_3,    KC_UNDS, _______,
        _______, KC_CIRC, KC_SLSH, KC_ASTR, KC_HASH, KC_TILD,                      KC_AT,   KC_4,    KC_5,    KC_6,    KC_QUES, _______,
                                            _______, _______, KC_BSLS,    KC_0,    KC_1,    _______
    ),

    [SYM] = LAYOUT_split_3x6_3(
        _______, KC_DLR,  KC_EXLM, KC_DQUO, KC_AMPR, KC_HASH,                      KC_EQL,  KC_RCBR, KC_LCBR, KC_CIRC, KC_SCLN, _______,
        KC_GRV,  KC_PIPE, KC_LABK, KC_MINS, KC_RABK, KC_EQL,                       KC_LABK, KC_RPRN, KC_LPRN, KC_TILD, KC_UNDS, _______,
        _______, KC_CIRC, KC_SCLN, KC_DOT,  KC_COMM, KC_TILD,                      KC_RABK, KC_RBRC, KC_LBRC, KC_EXLM, KC_QUES, _______,
                                            _______, KC_SLSH, KC_BSLS,    _______, _______, _______
    ),

    // right home: plain mods for left arrows
    [NAV] = LAYOUT_split_3x6_3(
        G(KC_TAB),  KC_PGUP, G(KC_LBRC), KC_UP,      G(KC_RBRC), QK_LLCK,          LEADER,  SELW,    QK_REP,  QK_AREP, SENTENCE_CASE_TOGGLE, _______,
        C(KC_LALT), KC_PGDN, KC_LEFT,    KC_DOWN,    KC_RGHT,    KC_DEL,           KC_LSFT, KC_LGUI, KC_LALT, KC_LCTL, _______, _______,
        G(KC_GRV),  _______, KC_HOME,    ST_MACRO_0, KC_END,     KC_ENT,           KC_MPRV, KC_VOLD, KC_MUTE, KC_VOLU, KC_MNXT, KC_MPLY,
                                         _______,    _______,    _______,    KC_0,    KC_1,    _______
    ),

    // thumbs click while the right thumb holds
    [MOUSE] = LAYOUT_split_3x6_3(
        QK_LLCK, OM_W_U,  OM_BTNS, OM_U,    OM_DBLS, OM_FAST,                      RM_TOGG, KC_F7,   KC_F8,   KC_F9,   KC_F10,  QK_BOOT,
        _______, OM_W_D,  OM_L,    OM_D,    OM_R,    OM_SLOW,                      RM_NEXT, KC_F4,   KC_F5,   KC_F6,   KC_F11,  TO(GRAPHITE),
        _______, OM_RELS, OM_HLDS, OM_SEL1, OM_SEL2, OM_SEL3,                      LUMINO,  KC_F1,   KC_F2,   KC_F3,   KC_F12,  TO(QWERTY),
                                            OM_BTN3, OM_BTN2, OM_BTN1,    AC_TOGG, QK_RBT,  _______
    ),
};

// thumbs neither hand
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT_split_3x6_3(
    'L', 'L', 'L', 'L', 'L', 'L',           'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L',           'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L',           'R', 'R', 'R', 'R', 'R', 'R',
                   '*', '*', '*',           '*', '*', '*'
);
// clang-format on

user_sync_t user_sync;

// chordal hold exceptions
bool get_chordal_hold(uint16_t tap_hold_keycode, keyrecord_t *tap_hold_record, uint16_t other_keycode, keyrecord_t *other_record) {
    // pinky meh: opposite hand holds
    if (tap_hold_keycode == ME_TAB) return get_chordal_hold_default(tap_hold_record, other_record);
    // hrms and space only hold past the term
    if (IS_QK_MOD_TAP(tap_hold_keycode)) return false;
    return get_chordal_hold_default(tap_hold_record, other_record);
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case HY_SPC:
        case ME_TAB:
            return 150;
        default:
            return TAPPING_TERM;
    }
}

uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case HY_SPC:
        case ME_TAB:
            return 150;
        default:
            if (IS_QK_MOD_TAP(keycode)) return 100;
            return 0;
    }
}

uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    // fast deletes then a hold
    if (prev_keycode == BSPC) return 0;
    if (is_flow_tap_key(keycode) && is_flow_tap_key(prev_keycode)) return FLOW_TAP_TERM;
    return 0;
}

// magic falls back to repeat, so never remember it
bool remember_last_key_user(uint16_t keycode, keyrecord_t *record, uint8_t *remembered_mods) {
    return keycode != MAGIC && keycode != MS_MAG;
}

// hyper/meh held: hrms type their letter, so slow hotkeys never pick up cmd
#define FORCED_TAPS_MAX 4
static struct {
    keypos_t pos;
    uint16_t kc;
} forced_taps[FORCED_TAPS_MAX];

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!IS_QK_MOD_TAP(keycode)) return true;
    keypos_t pos = record->event.key;
    if (record->event.pressed) {
        uint8_t mods = get_mods() | get_oneshot_mods();
        if (!(mods & MOD_MASK_CTRL) || !(mods & MOD_MASK_SHIFT) || !(mods & MOD_MASK_ALT)) return true;
        for (uint8_t i = 0; i < FORCED_TAPS_MAX; i++) {
            if (forced_taps[i].kc == KC_NO) {
                forced_taps[i].pos = pos;
                forced_taps[i].kc  = QK_MOD_TAP_GET_TAP_KEYCODE(keycode);
                register_code16(forced_taps[i].kc);
                return false;
            }
        }
        return true;
    }
    for (uint8_t i = 0; i < FORCED_TAPS_MAX; i++) {
        if (forced_taps[i].kc != KC_NO && forced_taps[i].pos.row == pos.row && forced_taps[i].pos.col == pos.col) {
            unregister_code16(forced_taps[i].kc);
            forced_taps[i].kc = KC_NO;
            return false;
        }
    }
    return true;
}

typedef struct {
    uint8_t step;
} tap;

enum { SINGLE_TAP = 1, SINGLE_HOLD, DOUBLE_TAP, DOUBLE_HOLD, DOUBLE_SINGLE_TAP, MORE_TAPS };

static tap td_state[2];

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

// tap_code16 bypasses process_record, so module keycodes need this instead
static void tap_module_keycode(uint16_t keycode) {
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
            tap_module_keycode(SELWORD);
            break;
        case SINGLE_HOLD:
            tap_module_keycode(SELLUP);
            break;
        case DOUBLE_TAP:
            tap_module_keycode(SELWBAK);
            break;
    }
}

static void td_selword_reset(tap_dance_state_t *state, void *user_data) {
    td_state[TD_SELWORD].step = 0;
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_BSPC]    = ACTION_TAP_DANCE_FN_ADVANCED(on_td_bspc, td_bspc_finished, td_bspc_reset),
    [TD_SELWORD] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, td_selword_finished, td_selword_reset),
};

// slave copy of master-only state
static void user_sync_slave(uint8_t in_len, const void *in, uint8_t out_len, void *out) {
    if (in_len == sizeof(user_sync)) memcpy(&user_sync, in, sizeof(user_sync));
}

void keyboard_post_init_user(void) {
    transaction_register_rpc(USER_SYNC, user_sync_slave);
    rgb_matrix_enable_noeeprom();
    rgb_matrix_mode_noeeprom(RGB_MATRIX_COMMUNITY_MODULE_PALETTEFX_REACTIVE);
}

void housekeeping_task_user(void) {
    if (!is_keyboard_master()) return;
    user_sync.caps_word     = is_caps_word_on();
    user_sync.autocorrect   = autocorrect_is_enabled();
    user_sync.sentence_case = is_sentence_case_on();

    static user_sync_t last;
    static uint32_t    last_sync = 0;
    if (memcmp(&user_sync, &last, sizeof(user_sync)) || timer_elapsed32(last_sync) > 500) {
        if (transaction_rpc_send(USER_SYNC, sizeof(user_sync), &user_sync)) {
            last      = user_sync;
            last_sync = timer_read32();
        }
    }
}

void sentence_case_primed(bool primed) {
    user_sync.sentence_primed = primed;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // magic keeps its cycle, bspc pops the buffer
    switch (keycode) {
        case MS_MAG:
            if (record->tap.count) magic_update_buffer(MAGIC, record);
            break;
        case BSPC:
            magic_update_buffer(KC_BSPC, record);
            break;
        default:
            magic_update_buffer(keycode, record);
    }

    switch (keycode) {
        case MS_MAG:
            if (record->tap.count) {
                magic_expand(record);
                return false;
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
    }
    return true;
}
