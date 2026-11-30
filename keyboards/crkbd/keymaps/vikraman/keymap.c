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
        CS_LSFT, KC_Z,    KC_X,    KC_C,    LS_V,    KC_B,                         KC_N,    RS_M,    KC_COMM, KC_DOT,  KC_SLSH, CS_RGUI,
                                            KC_ESC,  NUM_TAB, HY_SPC,     NAV_BSP, SYM_ENT, CM_MAG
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
                                            _______, _______, _______,    KC_0,    _______, _______
    ),

    [SYM] = LAYOUT_split_3x6_3(
        _______, KC_DLR,  KC_EXLM, KC_DQUO, KC_AMPR, KC_HASH,                      KC_EQL,  KC_RCBR, KC_LCBR, KC_CIRC, KC_SCLN, _______,
        KC_GRV,  KC_PIPE, KC_LABK, KC_MINS, KC_RABK, KC_EQL,                       KC_LABK, KC_RPRN, KC_LPRN, KC_TILD, KC_UNDS, _______,
        _______, KC_CIRC, KC_SCLN, KC_DOT,  KC_COMM, KC_TILD,                      KC_RABK, KC_RBRC, KC_LBRC, KC_EXLM, KC_QUES, _______,
                                            _______, KC_SLSH, KC_BSLS,    _______, _______, _______
    ),

    // right thumb holds; left hand navigates, right home has plain mods
    [NAV] = LAYOUT_split_3x6_3(
        CMD_TAB,   KC_PGUP, G(KC_LBRC), KC_UP,      G(KC_RBRC), QK_LLCK,           LEADER,  SELW,    QK_REP,  QK_AREP, SENTENCE_CASE_TOGGLE, _______,
        KC_DEL,    KC_PGDN, KC_LEFT,    KC_DOWN,    KC_RGHT,    WD_BSPC,           KC_LSFT, KC_LGUI, KC_LALT, KC_LCTL, _______, _______,
        G(KC_GRV), WD_BACK, KC_HOME,    ST_MACRO_0, KC_END,     WD_FWD,            KC_MPRV, KC_VOLD, KC_MUTE, KC_VOLU, KC_MNXT, KC_MPLY,
                                        KC_ESC,     KC_TAB,     _______,     _______, _______, _______
    ),

    // num + sym; lock it to free the thumbs for clicks
    [MOUSE] = LAYOUT_split_3x6_3(
        QK_LLCK, OM_W_U,  OM_BTNS, OM_U,    OM_DBLS, OM_FAST,                      RM_TOGG, KC_F7,   KC_F8,   KC_F9,   KC_F10,  QK_BOOT,
        _______, OM_W_D,  OM_L,    OM_D,    OM_R,    OM_SLOW,                      RM_NEXT, KC_F4,   KC_F5,   KC_F6,   KC_F11,  TO(GRAPHITE),
        _______, OM_RELS, OM_HLDS, OM_SEL1, OM_SEL2, OM_SEL3,                      RM_HUEU, KC_F1,   KC_F2,   KC_F3,   KC_F12,  TO(QWERTY),
                                            OM_BTN2, _______, OM_BTN1,    AC_TOGG, _______, QK_RBT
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
    switch (tap_hold_keycode) {
        // pinky meh, any hand
        case ME_TAB:
            return true;
        // thumb cmd, permissive
        case CM_MAG:
            return get_chordal_hold_default(tap_hold_record, other_record);
    }
    // hrms and space only hold past the term
    if (IS_QK_MOD_TAP(tap_hold_keycode)) return false;
    return get_chordal_hold_default(tap_hold_record, other_record);
}

// only meh switches early; layer taps rely on permissive hold
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return keycode == ME_TAB;
}

// resting the thumb on space still types it
bool get_retro_tapping(uint16_t keycode, keyrecord_t *record) {
    return keycode == HY_SPC;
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
        // tap then hold repeats
        case NAV_BSP:
            return 120;
        default:
            if (IS_QK_MOD_TAP(keycode)) return 100;
            return 0;
    }
}

// thumb taps settle as taps mid-typing too
bool is_flow_tap_key(uint16_t keycode) {
    if ((get_mods() & (MOD_MASK_CG | MOD_BIT_LALT)) != 0) return false;
    switch (get_tap_keycode(keycode)) {
        case KC_SPC:
        case KC_A ... KC_Z:
        case KC_DOT:
        case KC_COMM:
        case KC_SCLN:
        case KC_SLSH:
        case KC_ENT:
        case KC_BSPC:
        case KC_F23:
            return true;
    }
    return false;
}

uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    // fast deletes then a hold
    if (get_tap_keycode(prev_keycode) == KC_BSPC) return 0;
    if (is_flow_tap_key(keycode) && is_flow_tap_key(prev_keycode)) return FLOW_TAP_TERM;
    return 0;
}

// magic falls back to repeat, so never remember it
bool remember_last_key_user(uint16_t keycode, keyrecord_t *record, uint8_t *remembered_mods) {
    return keycode != MAGIC && keycode != CM_MAG;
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

enum { SINGLE_TAP = 1, SINGLE_HOLD, DOUBLE_TAP, DOUBLE_HOLD, DOUBLE_SINGLE_TAP, MORE_TAPS };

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
    switch (td_step(state)) {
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

tap_dance_action_t tap_dance_actions[] = {
    [TD_SELWORD] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, td_selword_finished, NULL),
};

// cmd stays down until nav is released
static bool cmd_tab_active = false;

layer_state_t layer_state_set_user(layer_state_t state) {
    // tri-layer would clear a locked mouse
    if (!is_layer_locked(MOUSE)) state = update_tri_layer_state(state, NUM, SYM, MOUSE);
    if (cmd_tab_active && !layer_state_cmp(state, NAV)) {
        unregister_mods(MOD_BIT(KC_LGUI));
        cmd_tab_active = false;
    }
    return state;
}

// slave copy of master-only state
static void user_sync_slave(uint8_t in_len, const void *in, uint8_t out_len, void *out) {
    if (in_len == sizeof(user_sync)) memcpy(&user_sync, in, sizeof(user_sync));
}

void keyboard_post_init_user(void) {
    transaction_register_rpc(USER_SYNC, user_sync_slave);
    // old eeprom effects fall back to solid; start on palettefx
    if (rgb_matrix_get_mode() <= RGB_MATRIX_SOLID_COLOR) rgb_matrix_mode(RGB_MATRIX_DEFAULT_MODE);
}

// leader hints: next keys of every sequence that still matches
uint16_t                 super_leader_sequence_count(void);
super_leader_sequence_t *super_leader_sequence_get(uint16_t index);

static void leader_hints(const uint16_t *seq, uint8_t len) {
    memset(user_sync.leader_next, 0, sizeof(user_sync.leader_next));
    uint8_t alpha = layer_state_cmp(layer_state, GRAPHITE) ? GRAPHITE : QWERTY;
    for (uint16_t i = 0; i < super_leader_sequence_count(); i++) {
        const uint16_t *keys = super_leader_sequence_get(i)->keys;
        uint8_t         n    = 0;
        while (n < len && pgm_read_word(&keys[n]) == seq[n]) n++;
        if (n < len) continue;
        uint16_t next = pgm_read_word(&keys[len]);
        if (!next) continue;
        for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
            for (uint8_t col = 0; col < MATRIX_COLS; col++) {
                uint16_t kc = keymap_key_to_keycode(alpha, (keypos_t){.row = row, .col = col});
                if (kc == KC_TRNS) kc = keymap_key_to_keycode(QWERTY, (keypos_t){.row = row, .col = col});
                if (get_tap_keycode(kc) == next) user_sync.leader_next[row] |= 1 << col;
            }
        }
    }
}

void super_leader_start_user(void) {
    user_sync.leader_active = true;
    leader_hints(NULL, 0);
}

void super_leader_add_user(const uint16_t *seq, uint8_t num_seq, bool *partial) {
    leader_hints(seq, num_seq);
}

void super_leader_end_user(bool successful_match) {
    user_sync.leader_active = false;
    memset(user_sync.leader_next, 0, sizeof(user_sync.leader_next));
}

// break reminder: continuous typing, reset by an idle gap
#define BREAK_AFTER (25 * 60000UL)
#define BREAK_RAMP (10 * 60000UL)
#define BREAK_IDLE (2 * 60000UL)
static uint32_t typing_since = 0;
static uint32_t last_press   = 0;

static void track_typing(void) {
    uint32_t now = timer_read32();
    if (!last_press || TIMER_DIFF_32(now, last_press) > BREAK_IDLE) typing_since = now;
    last_press = now;
}

static uint8_t break_level(void) {
    if (!last_press || timer_elapsed32(last_press) > BREAK_IDLE) return 0;
    uint32_t t = TIMER_DIFF_32(last_press, typing_since);
    if (t < BREAK_AFTER) return 0;
    t -= BREAK_AFTER;
    return t >= BREAK_RAMP ? 255 : 1 + t * 254 / BREAK_RAMP;
}

void housekeeping_task_user(void) {
    if (!is_keyboard_master()) return;
    user_sync.caps_word     = is_caps_word_on();
    user_sync.autocorrect   = autocorrect_is_enabled();
    user_sync.sentence_case = is_sentence_case_on();
    user_sync.layer_locked  = is_layer_locked(get_highest_layer(layer_state));
    user_sync.break_due     = break_level();

    // rules scan, throttled
    static uint16_t last_magic = 0;
    if (timer_elapsed(last_magic) > 50) {
        user_sync.magic_match = magic_has_match();
        last_magic            = timer_read();
    }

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
    if (record->event.pressed) track_typing();

    // magic keeps its cycle
    if (keycode == CM_MAG) {
        if (record->tap.count) magic_update_buffer(MAGIC, record);
    } else {
        magic_update_buffer(keycode, record);
    }

    // double tap ctrl: caps word, only with nothing between (emacs C-c C-c)
    static uint16_t last_lctl_press = 0;
    if (record->event.pressed && keycode != CS_LCTL) last_lctl_press = 0;

    switch (keycode) {
        case CM_MAG:
            if (record->tap.count) {
                magic_expand(record);
                return false;
            }
            break;
        case CS_LCTL: {
            static bool lctl_double_tapped = false;
            if (record->event.pressed) {
                lctl_double_tapped = last_lctl_press && timer_elapsed(last_lctl_press) < 200;
                last_lctl_press    = lctl_double_tapped ? 0 : (timer_read() | 1);
            } else if (lctl_double_tapped) {
                caps_word_toggle();
                lctl_double_tapped = false;
            }
            break;
        }
        case CMD_TAB:
            if (record->event.pressed) {
                if (!cmd_tab_active) {
                    cmd_tab_active = true;
                    register_mods(MOD_BIT(KC_LGUI));
                }
                tap_code(KC_TAB);
            }
            return false;
        case ST_MACRO_0:
            // macos word select
            if (record->event.pressed) {
                SEND_STRING(SS_LALT(SS_TAP(X_RIGHT)) SS_DELAY(50) SS_LALT(SS_TAP(X_LEFT)) SS_DELAY(50) SS_LALT(SS_LSFT(SS_TAP(X_RIGHT))));
            }
            return false;
    }
    return true;
}
