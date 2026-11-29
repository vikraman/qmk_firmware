// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

// per-key layer colours, underglow mods

#include QMK_KEYBOARD_H
#include "defs.h"
#include "orbital_mouse.h"

#ifdef RGB_MATRIX_ENABLE

// per-layer fallback colour
static const uint8_t layer_rgb[][3] = {
    [QWERTY] = {0x00, 0x00, 0x00}, [GRAPHITE] = {0xFF, 0x00, 0x88}, [NUM] = {0x00, 0xFF, 0x66}, [SYM] = {0xFF, 0xAA, 0x00}, [NAV] = {0x00, 0xCC, 0x99}, [MOUSE] = {0x00, 0xAA, 0xFF},
};

// keyed off keycode, not position
static bool key_group_rgb(uint16_t kc, uint8_t rgb[3]) {
#    define GROUP(cr, cg, cb) \
        do {                  \
            rgb[0] = cr;      \
            rgb[1] = cg;      \
            rgb[2] = cb;      \
            return true;      \
        } while (0)

    switch (kc) {
        // cursor and pointer motion
        case KC_UP:
        case KC_DOWN:
        case KC_LEFT:
        case KC_RGHT:
        case OM_U:
        case OM_D:
        case OM_L:
        case OM_R:
            GROUP(0x00, 0x88, 0xFF);

        // paging and scrolling
        case KC_PGUP:
        case KC_PGDN:
        case OM_W_U:
        case OM_W_D:
            GROUP(0x00, 0xFF, 0xCC);

        // jump and edit
        case KC_HOME:
        case KC_END:
        case KC_DEL:
        case KC_ENT:
        case ST_MACRO_0:
        case SELW:
        case WD_BACK:
        case WD_FWD:
        case WD_BSPC:
            GROUP(0xFF, 0x99, 0x00);

        // clicks
        case OM_BTNS:
        case OM_BTN1:
        case OM_BTN2:
        case OM_DBLS:
        case OM_HLDS:
        case OM_RELS:
            GROUP(0xFF, 0x00, 0x66);
        case OM_SEL1:
        case OM_SEL2:
        case OM_SEL3:
            GROUP(0x88, 0x00, 0x44);
        case OM_FAST:
        case OM_SLOW:
            GROUP(0x88, 0x44, 0xFF);

        // repeat and leader
        case QK_REP:
        case QK_AREP:
            GROUP(0xFF, 0x55, 0x00);
        case LEADER:
            GROUP(0xFF, 0x00, 0xCC);

        // window management
        case G(KC_GRV):
        case CMD_TAB:
        case G(KC_LBRC):
        case G(KC_RBRC):
            GROUP(0xAA, 0x00, 0xFF);

        // plain mods
        case KC_LSFT:
        case KC_LGUI:
        case KC_LALT:
        case KC_LCTL:
            GROUP(0xCC, 0xCC, 0xCC);

        // media
        case KC_MPRV:
        case KC_MNXT:
        case KC_MPLY:
        case KC_VOLU:
        case KC_VOLD:
        case KC_MUTE:
            GROUP(0x44, 0xFF, 0x44);

        // digits and f-keys
        case KC_1 ... KC_0:
            GROUP(0x00, 0xFF, 0x66);
        case KC_F1 ... KC_F12:
            GROUP(0x44, 0x66, 0xFF);

        // bracket pairs
        case KC_LPRN:
        case KC_RPRN:
        case KC_LCBR:
        case KC_RCBR:
        case KC_LBRC:
        case KC_RBRC:
        case KC_LABK:
        case KC_RABK:
            GROUP(0xFF, 0xFF, 0x00);

        // layer switches
        case TO(GRAPHITE):
            GROUP(0xFF, 0x00, 0x88);
        case TO(QWERTY):
            GROUP(0xFF, 0xFF, 0xFF);

        // rgb controls
        case RM_TOGG:
        case RM_NEXT:
        case LUMINO:
            GROUP(0xCC, 0xCC, 0xCC);

        // typing toggles
        case AC_TOGG:
        case SENTENCE_CASE_TOGGLE:
            GROUP(0xFF, 0xCC, 0x00);

        // destructive
        case QK_BOOT:
        case QK_RBT:
            GROUP(0xFF, 0x00, 0x00);
    }
    return false;
#    undef GROUP
}

// mod colours, as reviung
static bool mods_rgb(uint8_t rgb[3]) {
    uint8_t mods = get_mods() | get_oneshot_mods() | get_weak_mods();
    bool    c = mods & MOD_MASK_CTRL, s = mods & MOD_MASK_SHIFT, a = mods & MOD_MASK_ALT, g = mods & MOD_MASK_GUI;
    if (!(c || s || a || g)) return false;
    // hyper white, meh gold, else mixed
    if (c && s && a) {
        rgb[0] = 0xFF;
        rgb[1] = g ? 0xFF : 0xAA;
        rgb[2] = g ? 0xFF : 0x00;
        return true;
    }
    rgb[0] = (c ? 0xFF : 0) | (g ? 0xFF : 0);
    rgb[1] = (a ? 0xFF : 0) | (g ? 0x80 : 0);
    rgb[2] = s ? 0xFF : 0;
    return true;
}

static void set_scaled(uint8_t led, const uint8_t rgb[3]) {
    uint16_t v = rgb_matrix_get_val();
    rgb_matrix_set_color(led, rgb[0] * v / 255, rgb[1] * v / 255, rgb[2] * v / 255);
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state | default_layer_state);

    // non-base: light only what the layer binds
    if (layer > GRAPHITE) {
        bool locked = is_layer_locked(layer);
        for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
            for (uint8_t col = 0; col < MATRIX_COLS; col++) {
                uint8_t led = g_led_config.matrix_co[row][col];
                if (led == NO_LED || led < led_min || led >= led_max) continue;
                uint16_t kc = keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col});
                uint8_t  rgb[3] = {0, 0, 0};
                if (kc == QK_LLCK) {
                    uint8_t w = locked ? 0xFF : 0x55;
                    rgb[0] = rgb[1] = rgb[2] = w;
                } else if (kc > KC_TRNS && !key_group_rgb(kc, rgb)) {
                    memcpy(rgb, layer_rgb[layer], 3);
                }
                set_scaled(led, rgb);
            }
        }
    }

    // underglow: caps word, mods, else layer
    uint8_t ug[3];
    bool    lit = true;
    if (user_sync.caps_word) {
        ug[0] = ug[1] = ug[2] = 0xFF;
    } else if (!mods_rgb(ug)) {
        if (layer > QWERTY) {
            memcpy(ug, layer_rgb[layer], 3);
        } else {
            lit = false;
        }
    }
    if (lit) {
        for (uint8_t i = led_min; i < led_max; i++) {
            if (HAS_FLAGS(g_led_config.flags[i], LED_FLAG_UNDERGLOW)) set_scaled(i, ug);
        }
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
