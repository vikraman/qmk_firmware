// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "defs.h"
#include "magic.h"
#include "g/keymap_combo.h"
#include "keycoach.h"

// corne 3x6+3 inside the 60%; extras transparent
// clang-format off
#define LAYOUT_corne( \
    k00, k01, k02, k03, k04, k05, k06, k07, k08, k09, k0a, k0b, \
    k10, k11, k12, k13, k14, k15, k16, k17, k18, k19, k1a, k1b, \
    k20, k21, k22, k23, k24, k25, k26, k27, k28, k29, k2a, k2b, \
                   t0,  t1,  t2,  t3,  t4,  t5 \
) LAYOUT( \
    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
    k00, k01, k02, k03, k04, k05, k06, k07, k08, k09, k0a, k0b, _______, _______, \
    k10, k11, k12, k13, k14, k15, k16, k17, k18, k19, k1a, k1b, _______, \
    k20, k21, k22, k23, k24, k25, k26, k27, k28, k29, k2a, k2b, _______, _______, \
    _______, t0, t1, t2, t3, t4, t5, _______, _______ \
)
// clang-format on

// clang-format off
const uint32_t PROGMEM unicode_map[] = {
    [U_SUB0] = 0x2080, [U_SUB1] = 0x2081, [U_SUB2] = 0x2082, [U_SUB3] = 0x2083, [U_SUB4] = 0x2084,
    [U_SUB5] = 0x2085, [U_SUB6] = 0x2086, [U_SUB7] = 0x2087, [U_SUB8] = 0x2088, [U_SUB9] = 0x2089,
    [U_SUBMIN] = 0x208B, [U_SUBEQ] = 0x208C,
    [U_SUP0] = 0x2070, [U_SUP1] = 0x00B9, [U_SUP2] = 0x00B2, [U_SUP3] = 0x00B3, [U_SUP4] = 0x2074,
    [U_SUP5] = 0x2075, [U_SUP6] = 0x2076, [U_SUP7] = 0x2077, [U_SUP8] = 0x2078, [U_SUP9] = 0x2079,
    [U_FORALL] = 0x2200, [U_EXISTS] = 0x2203, [U_BULLET] = 0x2219, [U_CDOT] = 0x00B7,
    [U_EQUIV] = 0x2261, [U_NEQUIV] = 0x2262, [U_TO] = 0x2192, [U_IMPL] = 0x21D2,
    [U_VDASH] = 0x22A2, [U_MODELS] = 0x22A8, [U_SIMEQ] = 0x2243, [U_CONG] = 0x2245,
    [U_APPROX] = 0x2248, [U_SIM] = 0x223C, [U_LANGLE] = 0x27E8, [U_LBRACK2] = 0x27E6,
    [U_RANGLE] = 0x27E9, [U_RBRACK2] = 0x27E7, [U_MAPSTO] = 0x21A6, [U_LEADSTO] = 0x21DD,
    [U_OTIMES] = 0x2297, [U_OPLUS] = 0x2295, [U_TIMES] = 0x00D7, [U_UPLUS] = 0x228E,
    [U_MID] = 0x2223, [U_PARALL] = 0x2225, [U_CONS] = 0x2237, [U_RATIO] = 0x2236,
    [U_NEG] = 0x00AC, [U_BOT] = 0x22A5, [U_SUBSETEQ] = 0x2286, [U_SUPSETEQ] = 0x2287,
    [U_IN] = 0x2208, [U_NI] = 0x220B, [U_COMPOSE] = 0x2218, [U_DIAMOND] = 0x22C4,
    [U_ELL] = 0x2113, [U_SHARP] = 0x266F, [U_FSEMI] = 0xFF1B, [U_TOP] = 0x22A4,
    [U_HEX] = 0x2B21, [U_PENT] = 0x2B20, [U_TRIU] = 0x25B3, [U_TRID] = 0x25BD,
    [U_SQUARE] = 0x25A1, [U_DASHBAR] = 0x254E, [U_TRIL] = 0x25C5, [U_TRIR] = 0x25B9,
    [U_BTRIR] = 0x25B8, [U_WTRIR] = 0x22B3,
    [U_ALPHA] = 0x03B1, [U_BETA] = 0x03B2, [U_CHI] = 0x03C7, [U_DELTA] = 0x03B4, [U_DELTA_C] = 0x0394,
    [U_EPS] = 0x03B5, [U_PHI] = 0x03C6, [U_PHI_C] = 0x03A6, [U_GAMMA] = 0x03B3, [U_GAMMA_C] = 0x0393,
    [U_ETA] = 0x03B7, [U_IOTA] = 0x03B9, [U_THETA] = 0x03B8, [U_THETA_C] = 0x0398, [U_KAPPA] = 0x03BA,
    [U_LAMBDA] = 0x03BB, [U_LAMBDA_C] = 0x039B, [U_MU] = 0x03BC, [U_NU] = 0x03BD, [U_OMEGA] = 0x03C9,
    [U_OMEGA_C] = 0x03A9, [U_PI] = 0x03C0, [U_PI_C] = 0x03A0, [U_RHO] = 0x03C1, [U_SIGMA] = 0x03C3,
    [U_SIGMA_C] = 0x03A3, [U_TAU] = 0x03C4, [U_UPS] = 0x03C5, [U_VARPI] = 0x03D6, [U_XI] = 0x03BE,
    [U_XI_C] = 0x039E, [U_PSI] = 0x03C8, [U_PSI_C] = 0x03A8, [U_ZETA] = 0x03B6,
    [U_POUND] = 0x00A3,
};
// clang-format on

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // corne plus 60% extras
    [QWERTY] = LAYOUT(
        KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC,
        ME_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSLS, KC_LBRC, KC_RBRC,
        CS_LCTL, KC_A,    LC_S,    LA_D,    LG_F,    KC_G,    KC_H,    RG_J,    RA_K,    RC_L,    KC_SCLN, KC_QUOT,          KC_ENT,
        CS_LSFT, KC_Z,    KC_X,    KC_C,    LS_V,    KC_B,    KC_N,    RS_M,    KC_COMM, KC_DOT,  KC_SLSH, CS_RGUI, KC_UP,   KC_DEL,
        LEADER,  KC_ESC,  NUM_TAB,                   HY_SPC,                    NAV_BSP, SYM_ENT, CM_MAG,  MO(FN),  KC_RGHT
    ),

    [GRAPHITE] = LAYOUT_corne(
        _______, KC_Q,    KC_L,    KC_D,    KC_W,    KC_B,                         KC_J,    KC_F,    KC_O,    KC_U,    KC_SCLN, _______,
        _______, KC_N,    LC_R,    LA_T,    LG_S,    KC_G,                         KC_Y,    RG_H,    RA_E,    RC_I,    KC_A,    _______,
        _______, KC_Z,    KC_X,    KC_M,    LS_C,    KC_V,                         KC_K,    RS_P,    _______, _______, _______, _______,
                                            _______, _______, _______,    _______, _______, _______
    ),

    [NUM] = LAYOUT_corne(
        _______, KC_PERC, KC_MINS, KC_PLUS, KC_DLR,  KC_AMPR,                      KC_EQL,  KC_7,    KC_8,    KC_9,    KC_CIRC, _______,
        _______, KC_EXLM, KC_COLN, KC_DOT,  KC_COMM, KC_PIPE,                      UM(U_POUND), KC_1,    KC_2,    KC_3,    KC_UNDS, _______,
        _______, KC_CIRC, KC_SLSH, KC_ASTR, KC_HASH, KC_TILD,                      KC_AT,   KC_4,    KC_5,    KC_6,    KC_QUES, _______,
                                            _______, _______, _______,    KC_0,    _______, _______
    ),

    [SYM] = LAYOUT_corne(
        _______, KC_DLR,  KC_EXLM, KC_DQUO, KC_AMPR, KC_HASH,                      KC_EQL,  KC_RCBR, KC_LCBR, KC_CIRC, KC_SCLN, _______,
        KC_GRV,  KC_PIPE, KC_LABK, KC_MINS, KC_RABK, KC_EQL,                       KC_LABK, KC_RPRN, KC_LPRN, KC_TILD, KC_UNDS, _______,
        _______, KC_CIRC, KC_SCLN, KC_DOT,  KC_COMM, KC_TILD,                      KC_RABK, KC_RBRC, KC_LBRC, KC_EXLM, KC_QUES, _______,
                                            _______, _______, KC_BSLS,    _______, _______, _______
    ),

    // right thumb holds; left hand navigates, space and right home have plain mods
    [NAV] = LAYOUT_corne(
        CMD_TAB,   KC_PGUP, G(KC_LBRC), KC_UP,      G(KC_RBRC), QK_LLCK,           LEADER,  SELW,    QK_REP,  QK_AREP, SENTENCE_CASE_TOGGLE, DM_REC1,
        KC_DEL,    KC_PGDN, KC_LEFT,    KC_DOWN,    KC_RGHT,    WD_BSPC,           KC_LSFT, KC_LGUI, KC_LALT, KC_LCTL, DM_PLY1, _______,
        G(KC_GRV), G(KC_UP), C(KC_A),   ST_MACRO_0, C(KC_E),    G(KC_DOWN),           KC_MPRV, KC_VOLD, KC_MUTE, KC_VOLU, KC_MNXT, KC_MPLY,
                                        KC_ESC,     KC_TAB,     KC_LSFT,     _______, _______, _______
    ),

    // num + sym; lock it to free the thumbs for clicks
    [MOUSE] = LAYOUT_corne(
        QK_LLCK, OM_W_U,  OM_BTNS, OM_U,    OM_DBLS, OM_FAST,                      RM_TOGG, KC_F7,   KC_F8,   KC_F9,   KC_F10,  QK_BOOT,
        _______, OM_W_D,  OM_L,    OM_D,    OM_R,    OM_SLOW,                      RM_NEXT, KC_F4,   KC_F5,   KC_F6,   KC_F11,  TO(GRAPHITE),
        _______, OM_RELS, OM_HLDS, OM_SEL1, OM_SEL2, OM_SEL3,                      RM_HUEU, KC_F1,   KC_F2,   KC_F3,   KC_F12,  TO(QWERTY),
                                            OM_BTN2, _______, OM_BTN1,    AC_TOGG, _______, QK_RBT
    ),

    // tab+spc held; subscripts where num has digits, shift for superscripts
    [MATH] = LAYOUT_corne(
        UP(U_SUBSETEQ, U_SUPSETEQ), UP(U_FORALL, U_EXISTS), UP(U_BULLET, U_CDOT), UP(U_EQUIV, U_NEQUIV), UP(U_TO, U_IMPL), UP(U_VDASH, U_MODELS),
                                    UP(U_HEX, U_PENT), UP(U_SUB7, U_SUP7), UP(U_SUB8, U_SUP8), UP(U_SUB9, U_SUP9), UP(U_TRIL, U_TRIR), UP(U_ELL, U_SHARP),
        UP(U_IN, U_NI), UP(U_SIMEQ, U_CONG), UP(U_APPROX, U_SIM), UP(U_LBRACK2, U_LANGLE), UP(U_RBRACK2, U_RANGLE), UP(U_MAPSTO, U_LEADSTO),
                                    UP(U_TRIU, U_TRID), UP(U_SUB1, U_SUP1), UP(U_SUB2, U_SUP2), UP(U_SUB3, U_SUP3), UP(U_BTRIR, U_WTRIR), UP(U_FSEMI, U_TOP),
        _______, UP(U_OTIMES, U_OPLUS), UP(U_TIMES, U_UPLUS), UP(U_MID, U_PARALL), UP(U_CONS, U_RATIO), UP(U_NEG, U_BOT),
                                    UP(U_SQUARE, U_DASHBAR), UP(U_SUB4, U_SUP4), UP(U_SUB5, U_SUP5), UP(U_SUB6, U_SUP6), UP(U_SUBMIN, U_SUBEQ), _______,
                                            _______, _______, _______,    UP(U_SUB0, U_SUP0), UP(U_COMPOSE, U_DIAMOND), _______
    ),

    // bspc+ent held; quail \G letters, shift for capitals
    [GREEK] = LAYOUT_corne(
        _______, _______,    UM(U_VARPI),              UM(U_EPS),                UM(U_RHO),            UM(U_TAU),                  UP(U_PSI, U_PSI_C), UM(U_UPS),          UM(U_IOTA),  UP(U_OMEGA, U_OMEGA_C),   UP(U_PI, U_PI_C), _______,
        _______, UM(U_ALPHA), UP(U_SIGMA, U_SIGMA_C),  UP(U_DELTA, U_DELTA_C),   UP(U_PHI, U_PHI_C),   UP(U_GAMMA, U_GAMMA_C),     UM(U_ETA),          UP(U_THETA, U_THETA_C), UM(U_KAPPA), UP(U_LAMBDA, U_LAMBDA_C), _______,          _______,
        _______, UM(U_ZETA), UP(U_XI, U_XI_C),         UM(U_CHI),                _______,              UM(U_BETA),                 UM(U_NU),           UM(U_MU),           _______,     _______,                  _______,          _______,
                                            _______, _______, _______,    _______, _______, _______
    ),

    // nuphy hardware; ble/rf/battery as stock fn
    [FN] = LAYOUT(
        QK_BOOT, KC_BRID, KC_BRIU, MAC_TASK, MAC_SEARCH, MAC_VOICE, MAC_DND, KC_MPRV, KC_MPLY, KC_MNXT, KC_MUTE, KC_VOLD, KC_VOLU, _______,
        _______, LNK_BLE1, LNK_BLE2, LNK_BLE3, LNK_RF, _______, _______, _______, _______, _______, _______, DEV_RESET, SLEEP_MODE, BAT_SHOW,
        _______, RM_TOGG, RM_NEXT, RM_HUEU, RM_SATU, RM_VALU, RM_SPDU, RM_SPDD, _______, _______, _______, _______,          _______,
        _______, RM_VALD, SENTENCE_CASE_TOGGLE, EE_CLR, QK_RBT, STRICT_TOG, _______, _______, SIDE_SPD, SIDE_SPI, _______, _______, SIDE_VAI, SIDE_VAD,
        _______, _______, _______,                   _______,                   _______, _______, SIDE_MOD, _______, SIDE_HUI
    ),
};

// thumbs neither hand
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT(
    'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R',      'R',
    'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'R',
    '*', '*', '*',           '*',           '*', '*', '*', '*', '*'
);

// keys the corne has
static const uint8_t corne_footprint[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT(
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,    0,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
    0, 1, 1,          1,          1, 1, 1, 1, 0
);
// clang-format on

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

// thumb taps settle as taps mid-typing too; not enter, a stray one sends
bool is_flow_tap_key(uint16_t keycode) {
    if ((get_mods() & (MOD_MASK_CG | MOD_BIT_LALT)) != 0) return false;
    switch (get_tap_keycode(keycode)) {
        case KC_SPC:
        case KC_A ... KC_Z:
        case KC_DOT:
        case KC_COMM:
        case KC_SCLN:
        case KC_SLSH:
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

// hyper/meh held: a settled hrm hold types its letter, so slow hotkeys never pick up cmd
#define FORCED_TAPS_MAX 4
static struct {
    keypos_t pos;
    uint16_t kc;
} forced_taps[FORCED_TAPS_MAX];

// runs after tap-hold settles, so layer-tap keys already carry their layer keycode
static bool process_forced_taps(uint16_t keycode, keyrecord_t *record) {
    keypos_t pos = record->event.key;
    if (!record->event.pressed) {
        for (uint8_t i = 0; i < FORCED_TAPS_MAX; i++) {
            if (forced_taps[i].kc != KC_NO && forced_taps[i].pos.row == pos.row && forced_taps[i].pos.col == pos.col) {
                unregister_code16(forced_taps[i].kc);
                forced_taps[i].kc = KC_NO;
                return false;
            }
        }
        return true;
    }
    if (!IS_QK_MOD_TAP(keycode) || record->tap.count) return true;
    uint16_t tap = QK_MOD_TAP_GET_TAP_KEYCODE(keycode);
    // letters only; space, tab and the magic thumb keep their holds
    if (tap < KC_A || tap > KC_Z) return true;
    uint8_t mods = get_mods() | get_oneshot_mods();
    if (!(mods & MOD_MASK_CTRL) || !(mods & MOD_MASK_SHIFT) || !(mods & MOD_MASK_ALT)) return true;
    for (uint8_t i = 0; i < FORCED_TAPS_MAX; i++) {
        if (forced_taps[i].kc == KC_NO) {
            forced_taps[i].pos = pos;
            forced_taps[i].kc  = tap;
            register_code16(tap);
            return false;
        }
    }
    return true;
}

// cmd stays down until nav is released or another key is used
static bool cmd_tab_active = false;

static void cmd_tab_end(void) {
    if (!cmd_tab_active) return;
    unregister_mods(MOD_BIT(KC_LGUI));
    cmd_tab_active = false;
}

user_state_t user_state;

bool in_footprint(uint8_t row, uint8_t col) {
    return pgm_read_byte(&corne_footprint[row][col]);
}

layer_state_t layer_state_set_user(layer_state_t state) {
    // tri-layer would clear a locked mouse
    if (!is_layer_locked(MOUSE)) state = update_tri_layer_state(state, NUM, SYM, MOUSE);
    if (!layer_state_cmp(state, NAV)) cmd_tab_end();
    return state;
}

// mac/win switch: win is strict; keeps base layer and nkro
bool sys_switch_user(bool win) {
    user_state.strict      = win;
    user_state.strict_time = timer_read() | 1;
    return false;
}

void keyboard_post_init_user(void) {
    // old eeprom effects fall back to solid; start on reactive
    if (rgb_matrix_get_mode() <= RGB_MATRIX_SOLID_COLOR) rgb_matrix_mode(RGB_MATRIX_DEFAULT_MODE);
}

// strict hints: where the corne types this keycode
static bool find_key(uint8_t layer, uint16_t kc, bool tap, keypos_t *out) {
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            if (!in_footprint(row, col)) continue;
            uint16_t k = keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col});
            if (tap) k = get_tap_keycode(k);
            if (k == kc) {
                *out = (keypos_t){.row = row, .col = col};
                return true;
            }
        }
    }
    return false;
}

static bool find_thumb(uint8_t layer, keypos_t *out) {
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            uint16_t k = keymap_key_to_keycode(QWERTY, (keypos_t){.row = row, .col = col});
            if (IS_QK_LAYER_TAP(k) && QK_LAYER_TAP_GET_LAYER(k) == layer) {
                *out = (keypos_t){.row = row, .col = col};
                return true;
            }
        }
    }
    return false;
}

static void strict_hint(keypos_t from, uint16_t kc) {
    // shifted number row: ! @ # live on num/sym
    if ((get_mods() | get_oneshot_mods()) & MOD_MASK_SHIFT && kc <= 0xFF) kc = S(kc);
    user_state.hint_time  = timer_read() | 1;
    user_state.hint_from  = from;
    user_state.hint_to    = (keypos_t){.row = 255, .col = 255};
    user_state.hint_thumb = (keypos_t){.row = 255, .col = 255};
    user_state.hint_layer = QWERTY;
    if (find_key(QWERTY, kc, true, &user_state.hint_to)) return;
    static const uint8_t layers[] = {SYM, NUM, NAV};
    for (uint8_t i = 0; i < sizeof(layers); i++) {
        if (find_key(layers[i], kc, false, &user_state.hint_to)) {
            user_state.hint_layer = layers[i];
            find_thumb(layers[i], &user_state.hint_thumb);
            return;
        }
    }
}

// strict: base extras only hint
// v switch reopens for 20-30 ms; drop a re-press soon after release, and its release
#define CHATTER_ROW 4
#define CHATTER_COL 5
#define CHATTER_MS 40
static bool chatter_drop(keyrecord_t *record) {
    static uint16_t released = 0;
    static bool     dropping = false;
    keypos_t        pos      = record->event.key;
    if (pos.row != CHATTER_ROW || pos.col != CHATTER_COL) return false;
    if (record->event.pressed) {
        dropping = released && timer_elapsed(released) < CHATTER_MS;
        return dropping;
    }
    if (dropping) {
        dropping = false;
        return true;
    }
    released = timer_read() | 1;
    return false;
}

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (IS_KEYEVENT(record->event) && chatter_drop(record)) return false;
    if (!user_state.strict || !record->event.pressed || !IS_KEYEVENT(record->event)) return true;
    keypos_t pos = record->event.key;
    if (in_footprint(pos.row, pos.col) || layer_switch_get_layer(pos) > GRAPHITE) return true;
    strict_hint(pos, keycode);
    keycoach_event(KEYCOACH_EV_STRICT_MISS, keycode, user_state.hint_layer);
    return false;
}

// leader hints: next keys of every sequence that still matches
uint16_t                 super_leader_sequence_count(void);
super_leader_sequence_t *super_leader_sequence_get(uint16_t index);

static void leader_hints(const uint16_t *seq, uint8_t len) {
    memset(user_state.leader_next, 0, sizeof(user_state.leader_next));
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
                if (!in_footprint(row, col)) continue;
                uint16_t kc = keymap_key_to_keycode(alpha, (keypos_t){.row = row, .col = col});
                if (kc == KC_TRNS) kc = keymap_key_to_keycode(QWERTY, (keypos_t){.row = row, .col = col});
                if (get_tap_keycode(kc) == next) user_state.leader_next[row] |= 1ul << col;
            }
        }
    }
}

void super_leader_start_user(void) {
    user_state.leader_active = true;
    leader_hints(NULL, 0);
}

void super_leader_add_user(const uint16_t *seq, uint8_t num_seq, bool *partial) {
    leader_hints(seq, num_seq);
}

void super_leader_end_user(bool successful_match) {
    user_state.leader_active = false;
    memset(user_state.leader_next, 0, sizeof(user_state.leader_next));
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
    user_state.caps_word    = is_caps_word_on();
    user_state.layer_locked = is_layer_locked(get_highest_layer(layer_state));
    user_state.break_due    = break_level();

    // rules scan, throttled
    static uint16_t last_magic = 0;
    if (timer_elapsed(last_magic) > 50) {
        user_state.magic_match = magic_has_match();
        last_magic             = timer_read();
    }
}

// recording cue
// keycoach status flags
uint8_t keycoach_flags_user(void) {
    return (user_state.leader_active ? KEYCOACH_F_LEADER : 0) | (user_state.macro_rec ? KEYCOACH_F_MACRO : 0) | (user_state.break_due ? KEYCOACH_F_BREAK : 0) | (user_state.strict ? KEYCOACH_F_STRICT : 0);
}

bool dynamic_macro_record_start_user(int8_t direction) {
    user_state.macro_rec = true;
    return true;
}

bool dynamic_macro_record_end_user(int8_t direction) {
    user_state.macro_rec = false;
    return true;
}

void sentence_case_primed(bool primed) {
    user_state.sentence_primed = primed;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) track_typing();

    // one-shot shift picks the pair, then must not leak into the hex digits
    if (keycode >= QK_UNICODEMAP) {
        if (record->event.pressed) {
            uint8_t index = unicodemap_index(keycode);
            clear_oneshot_mods();
            register_unicodemap(index);
        }
        return false;
    }

    // switcher ends on the physical nav release (lock too) or any other key
    if (cmd_tab_active) {
        if (keycode == NAV_BSP && !record->event.pressed) {
            cmd_tab_end();
        } else if (record->event.pressed) {
            switch (keycode) {
                case CMD_TAB:
                case KC_LEFT:
                case KC_RGHT:
                case KC_UP:
                case KC_DOWN:
                case KC_LSFT:
                    break;
                default:
                    cmd_tab_end();
            }
        }
    }

    if (!process_forced_taps(keycode, record)) return false;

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
            // caps word sees the first tap and turns off; remember its state from before
            static bool lctl_double_tapped = false;
            static bool caps_was_on        = false;
            if (record->event.pressed) {
                lctl_double_tapped = last_lctl_press && timer_elapsed(last_lctl_press) < 200;
                if (!lctl_double_tapped) caps_was_on = is_caps_word_on();
                last_lctl_press = lctl_double_tapped ? 0 : (timer_read() | 1);
            } else if (lctl_double_tapped) {
                if (caps_was_on) {
                    caps_word_off();
                    clear_oneshot_mods();
                } else {
                    caps_word_on();
                }
                lctl_double_tapped = false;
            }
            break;
        }
        case STRICT_TOG:
            if (record->event.pressed) {
                // until the switch moves
                user_state.strict      = !user_state.strict;
                user_state.strict_time = timer_read() | 1;
            }
            return false;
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
