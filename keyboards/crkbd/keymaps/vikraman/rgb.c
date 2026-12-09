// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

// palettefx with the mod map on top on base, one colour per layer

#include QMK_KEYBOARD_H
#include "defs.h"
#include "lib/lib8tion/lib8tion.h"

#ifdef RGB_MATRIX_ENABLE

typedef struct {
    uint8_t r, g, b;
} rgb8_t;

// mods
static const rgb8_t C_CTL = {0xFF, 0x00, 0x00};
static const rgb8_t C_OPT = {0x00, 0xFF, 0x00};
static const rgb8_t C_CMD = {0x00, 0x30, 0xFF};
static const rgb8_t C_SFT = {0xFF, 0xD0, 0x00};
static const rgb8_t C_HYP = {0x90, 0x00, 0xFF};

// layers, apart from mod colours
static const rgb8_t layer_rgb[] = {
    [QWERTY] = {0x00, 0x00, 0x00}, [GRAPHITE] = {0x00, 0x00, 0x00}, [NUM] = {0xFF, 0x60, 0x00}, [SYM] = {0xFF, 0x00, 0xA0}, [NAV] = {0xE0, 0xE0, 0xE0}, [MOUSE] = {0x00, 0xFF, 0xFF},
    [MATH] = {0x40, 0xFF, 0x00}, [GREEK] = {0x60, 0x40, 0xFF},
};

static const rgb8_t C_OFF  = {0x00, 0x00, 0x00};
static const rgb8_t C_RED  = {0xFF, 0x00, 0x00};
static const rgb8_t C_WHT  = {0xFF, 0xFF, 0xFF};
static const rgb8_t C_GREY = {0x50, 0x50, 0x50};

static rgb8_t mod_rgb(uint8_t mods) {
    mods &= 0x0F;
    if ((mods & MOD_LCTL) && (mods & MOD_LSFT) && (mods & MOD_LALT)) return C_HYP;
    if (mods & MOD_LGUI) return C_CMD;
    if (mods & MOD_LALT) return C_OPT;
    if (mods & MOD_LCTL) return C_CTL;
    return C_SFT;
}

// 8-bit mods, left/right folded together
static uint8_t fold(uint8_t mods) {
    return (mods & 0x0F) | (mods >> 4);
}

// fast pulse for armed state, slow breathe for locks
static uint8_t pulse(void) {
    return 25 + scale8(sin8(timer_read() >> 2), 75);
}

static uint8_t breathe(void) {
    return 30 + scale8(sin8(timer_read() >> 4), 70);
}

static void set(uint8_t led, rgb8_t c, uint8_t pct) {
    uint16_t v = (uint16_t)rgb_matrix_get_val() * pct / 100;
    rgb_matrix_set_color(led, c.r * v / 255, c.g * v / 255, c.b * v / 255);
}

static uint16_t base_key(uint8_t layer, uint8_t row, uint8_t col) {
    uint16_t kc = keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col});
    // graphite falls through to qwerty
    if (kc == KC_TRNS) kc = keymap_key_to_keycode(QWERTY, (keypos_t){.row = row, .col = col});
    return kc;
}

// one base key; false leaves the effect showing
static bool paint_base(uint8_t led, uint16_t kc, bool held, uint8_t active, uint8_t oneshot) {
    // magic preview beats its cmd colour
    if (kc == CM_MAG && user_sync.magic_match && !held) {
        set(led, C_WHT, 100);
        return true;
    }
    uint16_t tap = get_tap_keycode(kc);
    bool     sft = false;
    uint8_t  m   = 0;
    if (IS_QK_MOD_TAP(kc)) {
        // 5-bit mods: 0x10 is the right-hand flag, not a mod
        m = QK_MOD_TAP_GET_MODS(kc) & 0x0F;
    } else if (IS_QK_ONE_SHOT_MOD(kc)) {
        m = QK_ONE_SHOT_MOD_GET_MODS(kc) & 0x0F;
    } else if (IS_QK_LAYER_TAP(kc)) {
        set(led, layer_rgb[QK_LAYER_TAP_GET_LAYER(kc)], held ? 100 : 40);
        return true;
    }
    sft = m == MOD_LSFT;

    if (m) {
        rgb8_t c = mod_rgb(m);
        // one-shot armed: pulse until used
        if (IS_QK_ONE_SHOT_MOD(kc) && (oneshot & m) == m) {
            set(led, c, pulse());
            return true;
        }
        // sentence case about to capitalise
        if (sft && user_sync.sentence_primed) {
            set(led, c, pulse());
            return true;
        }
        // held past the term: this key is the mod now
        if ((active & m) == m) {
            set(led, c, held ? 100 : 60);
            return true;
        }
        set(led, c, 40);
        return true;
    }

    // caps word: letters white
    if (user_sync.caps_word && tap >= KC_A && tap <= KC_Z) {
        set(led, C_WHT, 70);
        return true;
    }
    return false;
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer   = get_highest_layer(layer_state | default_layer_state);
    uint8_t active  = fold(get_mods() | get_weak_mods());
    uint8_t oneshot = fold(get_oneshot_mods());

    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            uint8_t led = g_led_config.matrix_co[row][col];
            if (led == NO_LED || led < led_min || led >= led_max) continue;
            bool held = matrix_is_on(row, col);

            // leader: only the keys that continue a sequence
            if (user_sync.leader_active) {
                set(led, (user_sync.leader_next[row] >> col) & 1 ? C_WHT : C_OFF, 100);
                continue;
            }

            if (layer <= GRAPHITE) {
                paint_base(led, base_key(layer, row, col), held, active | oneshot, oneshot);
                continue;
            }

            uint16_t kc = keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col});
            if (kc <= KC_TRNS) {
                set(led, C_OFF, 100);
            } else if (kc == DM_REC1 && user_sync.macro_rec) {
                set(led, C_RED, pulse());
            } else if (kc == QK_BOOT || kc == QK_RBT) {
                set(led, C_RED, 100);
            } else if (kc == QK_LLCK) {
                if (user_sync.layer_locked) {
                    set(led, C_WHT, pulse());
                } else {
                    set(led, C_GREY, 100);
                }
            } else if (kc >= KC_LCTL && kc <= KC_RGUI) {
                set(led, mod_rgb(MOD_BIT(kc) | (MOD_BIT(kc) >> 4)), 100);
            } else {
                set(led, layer_rgb[layer], 100);
            }
        }
    }

    // underglow: recording, break due, caps word, layer (breathing when locked), effect on base
    rgb8_t  ug;
    uint8_t pct = 100;
    if (user_sync.macro_rec) {
        ug  = C_RED;
        pct = pulse();
    } else if (user_sync.break_due) {
        // amber to red as the break gets overdue
        ug  = (rgb8_t){0xFF, 0x90 - scale8(0x90, user_sync.break_due), 0x00};
        pct = breathe();
    } else if (user_sync.caps_word) {
        ug = C_WHT;
    } else if (layer > GRAPHITE) {
        ug = layer_rgb[layer];
        if (user_sync.layer_locked) pct = breathe();
    } else {
        return false;
    }
    for (uint8_t i = led_min; i < led_max; i++) {
        if (HAS_FLAGS(g_led_config.flags[i], LED_FLAG_UNDERGLOW)) set(i, ug, pct);
    }
    return false;
}

// red flash before the bootloader
bool shutdown_user(bool jump_to_bootloader) {
    if (jump_to_bootloader) {
        rgb_matrix_set_color_all(RGB_RED);
        rgb_matrix_update_pwm_buffers();
    }
    return true;
}

#endif
