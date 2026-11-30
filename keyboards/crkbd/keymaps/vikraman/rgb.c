// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

// palettefx with the mod map on top on base, one colour per layer

#include QMK_KEYBOARD_H
#include "defs.h"

#ifdef RGB_MATRIX_ENABLE

typedef struct {
    uint8_t r, g, b;
} rgb8_t;

// mods
static const rgb8_t C_CTL = {0xFF, 0x10, 0x00};
static const rgb8_t C_OPT = {0x00, 0xFF, 0x30};
static const rgb8_t C_CMD = {0x00, 0x50, 0xFF};
static const rgb8_t C_SFT = {0xFF, 0xB0, 0x00};
static const rgb8_t C_HYP = {0xA0, 0x00, 0xFF};

// layers, apart from mod colours
static const rgb8_t layer_rgb[] = {
    [QWERTY] = {0x00, 0x00, 0x00}, [GRAPHITE] = {0x00, 0x00, 0x00}, [NUM] = {0xFF, 0x50, 0x00}, [SYM] = {0xFF, 0x00, 0x90}, [NAV] = {0x00, 0xD0, 0xFF}, [MOUSE] = {0xC0, 0xC0, 0xC0},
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

// what a base key holds; mods 0 for none
static bool base_role(uint16_t kc, rgb8_t *c, uint8_t *mods) {
    *mods = 0;
    if (IS_QK_MOD_TAP(kc)) {
        *mods = QK_MOD_TAP_GET_MODS(kc);
    } else if (IS_QK_ONE_SHOT_MOD(kc)) {
        *mods = QK_ONE_SHOT_MOD_GET_MODS(kc);
    } else if (IS_QK_LAYER_TAP(kc)) {
        *c = layer_rgb[QK_LAYER_TAP_GET_LAYER(kc)];
        return true;
    } else {
        return false;
    }
    *c = mod_rgb(*mods);
    return true;
}

static void set(uint8_t led, rgb8_t c, uint8_t pct) {
    uint16_t v = (uint16_t)rgb_matrix_get_val() * pct / 100;
    rgb_matrix_set_color(led, c.r * v / 255, c.g * v / 255, c.b * v / 255);
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer  = get_highest_layer(layer_state | default_layer_state);
    uint8_t active = (get_mods() | get_oneshot_mods() | get_weak_mods());
    // left/right folded together
    active = (active & 0x0F) | (active >> 4);

    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            uint8_t led = g_led_config.matrix_co[row][col];
            if (led == NO_LED || led < led_min || led >= led_max) continue;

            if (layer <= GRAPHITE) {
                // graphite falls through to qwerty
                uint16_t kc = keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col});
                if (kc == KC_TRNS) kc = keymap_key_to_keycode(QWERTY, (keypos_t){.row = row, .col = col});
                rgb8_t  c;
                uint8_t m;
                // plain keys show the effect
                if (base_role(kc, &c, &m)) {
                    // full while that mod is on
                    bool on = m && ((m & 0x0F) & active) == (m & 0x0F);
                    set(led, c, on ? 100 : 40);
                }
                continue;
            }

            uint16_t kc = keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col});
            if (kc <= KC_TRNS) {
                set(led, C_OFF, 100);
            } else if (kc == QK_BOOT || kc == QK_RBT) {
                set(led, C_RED, 100);
            } else if (kc == QK_LLCK) {
                set(led, is_layer_locked(layer) ? C_WHT : C_GREY, 100);
            } else {
                set(led, layer_rgb[layer], 100);
            }
        }
    }

    // underglow: caps word, else layer, effect on base
    if (!user_sync.caps_word && layer <= GRAPHITE) return false;
    rgb8_t ug = user_sync.caps_word ? C_WHT : layer_rgb[layer];
    for (uint8_t i = led_min; i < led_max; i++) {
        if (HAS_FLAGS(g_led_config.flags[i], LED_FLAG_UNDERGLOW)) set(i, ug, 100);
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
