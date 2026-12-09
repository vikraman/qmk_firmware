// Copyright 2020 gtips
// SPDX-License-Identifier: GPL-2.0-or-later

static inline bool is_hrm(uint16_t keycode) {
    switch (keycode) {
        // QWERTY:
        case LC_S:
        case LA_D:
        case LG_F:
        case LS_V:
        case ME_G:
        case ME_H:
        case HY_B:
        case HY_N:
        case RS_M:
        case RG_J:
        case RA_K:
        case RC_L:

        // GRAPHITE-MOD:
        case LC_R:
        case LA_T:
        case LG_S:
        case LS_C:
        case HY_V:

        case RS_P:
        case RG_H:
        case RA_E:
        case RC_I:

        // NUM:
        case LC_COLN:
        case LA_DOT:
        case LG_COMM:
        case LS_HASH:

        // SYMBOL:
        case LC_LT:
        case LA_MINS:
        case LG_GT:
        case LS_COMM:

        // NAV:
        case RS_RBRC:
        case RG_RPRN:
        case RA_LPRN:
        case RC_TILD:

            return true;
    }
    return false;
}

// Combos
uint16_t get_combo_term(uint16_t combo_index, combo_t *combo) {
    (void)combo_index;
    // Give 3-key combos a little extra time to register
    uint8_t key_count = 0;
    for (const uint16_t *key = combo->keys; *key != COMBO_END; key++) {
        key_count++;
    }
    return key_count >= 3 ? COMBO_TERM + 10 : COMBO_TERM;
}

bool get_combo_must_hold(uint16_t combo_index, combo_t *combo) {
    if (combo_index == CM_MOUSE || combo_index == BN_EMACS) {
        return true;
    }
    return false;
}

/*
static bool is_home_row_mod(uint16_t keycode) {
    if (!IS_QK_MOD_TAP(keycode)) {
        return false;
    }

    switch (QK_MOD_TAP_GET_TAP_KEYCODE(keycode)) {
        case KC_A:
        case KC_S:
        case KC_D:
        case KC_F:
        case KC_J:
        case KC_K:
        case KC_L:
        case KC_SCLN:
        case KC_QUOT:
        case KC_N:
        case KC_R:
        case KC_T:
        case KC_E:
        case KC_I:
        case KC_H:
            return true;
        default:
            return false;
    }
}
 */
// qmk's flow tap guard only sees real mods; count one-shot mods too
bool is_flow_tap_key(uint16_t keycode) {
    if (((get_mods() | get_oneshot_mods()) & (MOD_MASK_CG | MOD_BIT_LALT)) != 0) {
        return false;
    }
    switch (get_tap_keycode(keycode)) {
        case KC_SPC:
        case KC_A ... KC_Z:
        case KC_DOT:
        case KC_COMM:
        case KC_SCLN:
        case KC_SLSH:
            return true;
    }
    return false;
}

uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    if (get_tap_keycode(prev_keycode) == KC_BSPC) {
        return 0;
    }

    if (is_flow_tap_key(keycode) && is_flow_tap_key(prev_keycode)) {
        uint8_t mod = mod_config(QK_MOD_TAP_GET_MODS(keycode));

        if (mod & MOD_LSFT || mod & MOD_RSFT) {
            return 20;
        }
        if (mod & MOD_LCTL || mod & MOD_RCTL) {
            return 20;
        }
        if (mod & MOD_LALT || mod & MOD_RALT) {
            return 20;
        }
        if (mod & MOD_LGUI || mod & MOD_RGUI) {
            return 20;
        }
    }
    return 0;
}

uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    if (keycode == CS_SPC) return 150; // double space
    if (IS_QK_MOD_TAP(keycode)) return 100;
    return 0;
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case CS_SPC:
            return 150; // thumb, strongest
        case LC_S:
        case RC_L:
        case LC_R:
        case RC_I:
            return 200; // ring
        default:
            return TAPPING_TERM;
    }
}

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case LGUI_T(KC_D):
            return true;
        default:
            return false;
    }
}

bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    // uint8_t mod = mod_config(QK_MOD_TAP_GET_MODS(keycode));

    return true;
}

// matrix is 6 cols x 7 rows: rows 0-2 are the left half, 3-5 the right
static inline bool is_outer_column(keypos_t pos) {
    if (pos.row <= 2) return pos.col == 0;
    if (pos.row <= 5) return pos.col == 5;
    return false; // thumb row
}

bool get_chordal_hold(uint16_t tap_hold_keycode, keyrecord_t *tap_hold_record, uint16_t other_keycode,
                      keyrecord_t *other_record) {
    // same mod both hands is a roll
    if (IS_QK_MOD_TAP(tap_hold_keycode) && IS_QK_MOD_TAP(other_keycode)) {
        // mask off the left/right flag
        uint8_t mods_a = QK_MOD_TAP_GET_MODS(tap_hold_keycode) & 0x0F;
        uint8_t mods_b = QK_MOD_TAP_GET_MODS(other_keycode) & 0x0F;
        if (mods_a == mods_b) {
            return false;
        }
    }

    // layer taps always hold; the tri-layer is two thumbs
    if (IS_QK_LAYER_TAP(tap_hold_keycode) || IS_QK_LAYER_TAP_TOGGLE(tap_hold_keycode)) return true;

    // outer columns are pinky reaches, never a roll
    if (is_hrm(tap_hold_keycode) && is_outer_column(other_record->event.key)) {
        return true;
    }

    return get_chordal_hold_default(tap_hold_record, other_record);
}

// mods held means hotkey, not chord; bypass tap-hold so hrms type their letter
#define FORCED_TAPS_MAX 4
static struct {
    uint8_t  row, col;
    uint16_t kc;
} forced_taps[FORCED_TAPS_MAX];

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!IS_QK_MOD_TAP(keycode)) {
        return true; // layer taps still hold
    }

    if (record->event.pressed) {
        if (((get_mods() | get_oneshot_mods()) & MOD_MASK_CSAG) == 0) {
            return true;
        }
        uint16_t tap_kc = QK_MOD_TAP_GET_TAP_KEYCODE(keycode);
        for (uint8_t i = 0; i < FORCED_TAPS_MAX; i++) {
            if (forced_taps[i].kc == KC_NO) {
                forced_taps[i].row = record->event.key.row;
                forced_taps[i].col = record->event.key.col;
                forced_taps[i].kc  = tap_kc;
                register_code16(tap_kc);
                return false;
            }
        }
        return true; // table full, normal tap-hold
    }

    for (uint8_t i = 0; i < FORCED_TAPS_MAX; i++) {
        if (forced_taps[i].kc != KC_NO && forced_taps[i].row == record->event.key.row && forced_taps[i].col == record->event.key.col) {
            unregister_code16(forced_taps[i].kc);
            forced_taps[i].kc = KC_NO;
            return false;
        }
    }
    return true;
}

bool process_mouse_combo(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case MOUSE_L:
            if (record->event.pressed) {
                layer_on(_MOUSE);
            } else if (!is_layer_locked(_MOUSE)) {
                layer_off(_MOUSE);
            }
            return false;
        case EMACS_L:
            if (record->event.pressed) {
                layer_on(_EMACS);
            } else if (!is_layer_locked(_EMACS)) {
                layer_off(_EMACS);
            }
            return false;
    }
    return true;
}

static bool alt_on = false;

bool process_alt_tab(uint16_t keycode, keyrecord_t *record) {
    if (keycode == ALT_TAB) {
        if (record->event.pressed) {
            if (!alt_on) {
                alt_on = true;
                register_mods(MOD_BIT(KC_LALT));
            }
            tap_code(KC_TAB);
        }
        return false;
    }
    if (keycode == CS_LT2) {
        if (!record->event.pressed) {
            if (alt_on) {
                alt_on = false;
                unregister_mods(MOD_BIT(KC_LALT));
            }
        }
    }
    return true;
}

bool process_home_row_mods(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case RG_RPRN:
            if (record->event.pressed && record->tap.count) {
                tap_code16(KC_RPRN);
                return false;
            } else {
                return true;
            }
        case RA_LPRN:
            if (record->event.pressed && record->tap.count) {
                tap_code16(KC_LPRN);
                return false;
            } else {
                return true;
            }
        case LC_LT:
            if (record->event.pressed && record->tap.count) {
                tap_code16(KC_LT);
                return false;
            } else {
                return true;
            }
        case LG_GT:
            if (record->event.pressed && record->tap.count) {
                tap_code16(KC_GT);
                return false;
            } else {
                return true;
            }
            /* case LC_TILDE:
                if (record->event.pressed && record->tap.count) {
                    tap_code16(KC_TILDE);
                    return false;
                } else {
                    return true;
                } */
    }
    return true;
}

// LT() truncates its tap keycode, so dispatch on the layer-tap itself
bool process_magic(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case CS_LT2:
            if (record->tap.count) {
                magic_expand(record);
                return false;
            }
            return true;
    }
    return true;
}

bool process_st_macro(uint16_t keycode, keyrecord_t *record) {
    if (keycode == ST_MACRO_0) {
        if (record->event.pressed) {
            SEND_STRING(SS_LCTL(SS_TAP(X_RIGHT)) SS_DELAY(100) SS_LCTL(SS_TAP(X_LEFT)) SS_DELAY(100) SS_LCTL(SS_LSFT(SS_TAP(X_RIGHT))));
        }
        return false;
    }
    return true;
}

#include "emacs.c"

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    magic_update_buffer(keycode, record);

    if (!process_mouse_combo(keycode, record)) return false;
    if (!process_alt_tab(keycode, record)) return false;
    if (!process_home_row_mods(keycode, record)) return false;
    if (!process_st_macro(keycode, record)) return false;
    if (!process_magic(keycode, record)) return false;
    if (!process_emacs(keycode, record)) return false;

    return true;
}
