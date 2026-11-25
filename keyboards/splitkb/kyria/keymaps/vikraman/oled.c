// Copyright 2025 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

// each half draws its own side of the active layer, for learning layouts

#include QMK_KEYBOARD_H
#include "defs.h"
#include "orbital_mouse.h"

#ifdef OLED_ENABLE

#    define UP_ "\x18"
#    define DN_ "\x19"
#    define RT_ "\x1a"
#    define LT_ "\x1b"

// fixed width, so redraws never dirty the line
static const char layer_names[][9] PROGMEM = {
    [QWERTY] = " QWERTY ", [GRAPHITE] = "GRAPHITE", [NUM] = "  NUM   ", [SYM] = "  SYM   ", [NAV] = "  NAV   ", [MOUSE] = " MOUSE  ",
};

// layer key suffixes
static const char layer_chars[] PROGMEM = "QGNSVM";

// kc_enter .. kc_slash, unshifted then shifted
static const char basic_chars[] PROGMEM = "\0\0\0\0 -=[]\\#;'`,./";
static const char shift_chars[] PROGMEM = "\0\0\0\0 _+{}|~:\"~<>?";
static const char digit_shift[] PROGMEM = "!@#$%^&*()";

typedef struct {
    uint16_t kc;
    char     s[3];
} label_t;

// clang-format off
static const label_t labels[] PROGMEM = {
    {KC_ENT, "Ent"}, {KC_ESC, "Esc"}, {KC_BSPC, "Bsp"}, {KC_TAB, "Tab"}, {KC_SPC, "Spc"},
    {KC_DEL, "Del"}, {KC_HOME, "Hom"}, {KC_END, "End"}, {KC_PGUP, "PgU"}, {KC_PGDN, "PgD"},
    {KC_UP, " " UP_ " "}, {KC_DOWN, " " DN_ " "}, {KC_LEFT, " " LT_ " "}, {KC_RGHT, " " RT_ " "},
    {KC_MUTE, "Mut"}, {KC_VOLU, "Vo+"}, {KC_VOLD, "Vo-"},
    {KC_MPLY, "Ply"}, {KC_MNXT, "Nxt"}, {KC_MPRV, "Prv"},
    {KC_LALT, "Alt"}, {KC_GRV, " ` "},
    {A(KC_3), "GBP"},
    {MAGIC, "Mag"}, {ST_MACRO_0, "Wrd"},
    {QK_REP, "Rep"}, {QK_AREP, "ARp"}, {QK_LLCK, "Lck"}, {CW_TOGG, "Cap"},
    {QK_BOOT, "Bt!"}, {QK_RBT, "Rb!"}, {EE_CLR, "EE!"},
    {TD(TD_ESC_GRV), "Esc"}, {TD(TD_BSPC), "Bsp"}, {LSA(KC_RGHT), "Sel"},
    {OM_U, "M" UP_ " "}, {OM_D, "M" DN_ " "}, {OM_L, "M" LT_ " "}, {OM_R, "M" RT_ " "},
    {OM_W_U, "W" UP_ " "}, {OM_W_D, "W" DN_ " "},
    {OM_BTNS, "Clk"}, {OM_DBLS, "Dbl"}, {OM_HLDS, "Hld"}, {OM_RELS, "Rel"},
    {OM_FAST, "Fst"}, {OM_SLOW, "Slw"},
    {OM_SEL1, "Bt1"}, {OM_SEL2, "Bt2"}, {OM_SEL3, "Bt3"},
};
// clang-format on

static char mod_char(uint8_t mods) {
    if ((mods & 0x0F) == 0x0F) return 'h';
    if ((mods & 0x0F) == 0x07) return 'm';
    if (mods & MOD_LGUI) return 'g';
    if (mods & MOD_LALT) return 'a';
    if (mods & MOD_LCTL) return 'c';
    return 's';
}

// 3-char label, centered single chars
static void label_for(uint16_t kc, char out[3]) {
    out[0] = out[1] = out[2] = ' ';

    for (uint8_t i = 0; i < ARRAY_SIZE(labels); i++) {
        if (pgm_read_word(&labels[i].kc) == kc) {
            memcpy_P(out, labels[i].s, 3);
            return;
        }
    }

    switch (kc) {
        case KC_A ... KC_Z:
            out[1] = 'A' + (kc - KC_A);
            return;
        case KC_1 ... KC_0:
            out[1] = kc == KC_0 ? '0' : '1' + (kc - KC_1);
            return;
        case KC_ENT ... KC_SLSH:
            out[1] = pgm_read_byte(&basic_chars[kc - KC_ENT]);
            return;
        case KC_F1 ... KC_F12: {
            uint8_t n = kc - KC_F1 + 1;
            out[0]    = 'F';
            if (n < 10) {
                out[1] = '0' + n;
            } else {
                out[1] = '1';
                out[2] = '0' + n - 10;
            }
            return;
        }
        case QK_MODS ... QK_MODS_MAX: {
            uint8_t basic = QK_MODS_GET_BASIC_KEYCODE(kc);
            if (QK_MODS_GET_MODS(kc) == MOD_LSFT) {
                if (basic >= KC_1 && basic <= KC_0) {
                    out[1] = pgm_read_byte(&digit_shift[basic - KC_1]);
                    return;
                }
                if (basic >= KC_ENT && basic <= KC_SLSH) {
                    out[1] = pgm_read_byte(&shift_chars[basic - KC_ENT]);
                    return;
                }
            }
            // gui/ctrl chord, e.g. G[
            char base[3];
            label_for(basic, base);
            out[0] = mod_char(QK_MODS_GET_MODS(kc)) - 32;
            out[1] = base[0] == ' ' ? base[1] : base[0];
            out[2] = base[0] == ' ' ? base[2] : base[1];
            return;
        }
        case QK_MOD_TAP ... QK_MOD_TAP_MAX:
        case QK_LAYER_TAP ... QK_LAYER_TAP_MAX: {
            // tap label, hold marker last
            char tap[3];
            label_for(kc & 0xFF, tap);
            if (tap[0] == ' ') {
                out[1] = tap[1];
            } else {
                out[0] = tap[0];
                out[1] = tap[1];
            }
            out[2] = IS_QK_MOD_TAP(kc) ? mod_char(QK_MOD_TAP_GET_MODS(kc)) : pgm_read_byte(&layer_chars[QK_LAYER_TAP_GET_LAYER(kc)]);
            return;
        }
        case QK_ONE_SHOT_MOD ... QK_ONE_SHOT_MOD_MAX:
            memcpy_P(out, (QK_ONE_SHOT_MOD_GET_MODS(kc) & MOD_LCTL) ? PSTR("Ctl") : PSTR("Sft"), 3);
            return;
        case QK_MOMENTARY ... QK_MOMENTARY_MAX:
            out[0] = 'm';
            out[1] = pgm_read_byte(&layer_chars[QK_MOMENTARY_GET_LAYER(kc)]);
            return;
        case QK_TOGGLE_LAYER ... QK_TOGGLE_LAYER_MAX:
            out[0] = 't';
            out[1] = pgm_read_byte(&layer_chars[QK_TOGGLE_LAYER_GET_LAYER(kc)]);
            return;
        case QK_TO ... QK_TO_MAX:
            out[0] = RT_[0];
            out[1] = pgm_read_byte(&layer_chars[QK_TO_GET_LAYER(kc)]);
            return;
    }
}

static uint8_t display_layer(void) {
    return get_highest_layer(layer_state | default_layer_state);
}

// alpha layers fall through to qwerty, others show only their own keys
static uint16_t key_at(uint8_t layer, uint8_t row, uint8_t col) {
    uint16_t kc = keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col});
    if (kc == KC_TRNS && layer == GRAPHITE) {
        kc = keymap_key_to_keycode(QWERTY, (keypos_t){.row = row, .col = col});
    }
    return kc;
}

// left half coords, right half is mirrored; checkerboard inversion separates cells
static void draw_key(uint8_t layer, bool left, uint8_t row, uint8_t col, uint8_t x, uint8_t y) {
    char s[4];
    if (!left) {
        row += 4;
        x = 18 - x;
    }
    label_for(key_at(layer, row, col), s);
    s[3] = '\0';
    oled_set_cursor(x, y);
    oled_write(s, ((x / 3) + y) & 1);
}

static void draw_header(uint8_t layer) {
    oled_set_cursor(0, 0);
    char name[9];
    strcpy_P(name, layer_names[layer]);
    oled_write(name, true);

    // live mods, right aligned
    uint8_t mods = get_mods() | get_oneshot_mods();
    oled_set_cursor(17, 0);
    oled_write_char((mods & MOD_MASK_CTRL) ? 'C' : '.', false);
    oled_write_char((mods & MOD_MASK_ALT) ? 'A' : '.', false);
    oled_write_char((mods & MOD_MASK_GUI) ? 'G' : '.', false);
    oled_write_char((mods & MOD_MASK_SHIFT) ? 'S' : '.', false);
}

static void draw_status(uint8_t layer) {
    // master only, the other half doesn't know
    if (!is_keyboard_master()) return;
    oled_set_cursor(0, 7);
    oled_write_P(is_caps_word_on() ? PSTR("CAPS ") : PSTR("     "), false);
    oled_write_P(is_layer_locked(layer) ? PSTR("LOCK") : PSTR("    "), false);
}

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_180;
}

bool oled_task_user(void) {
    static uint8_t last_layer = 0xFF;
    uint8_t        layer      = display_layer();
    bool           left       = is_keyboard_left();

    // full redraw only on layer change
    if (layer != last_layer) {
        oled_clear();
        last_layer = layer;
    }

    draw_header(layer);

    // main 3x6, physical order
    for (uint8_t r = 0; r < 3; r++) {
        for (uint8_t i = 0; i < 6; i++) {
            draw_key(layer, left, r, 7 - i, i * 3, 2 + r);
        }
    }

    // inner pair steps down toward the middle
    draw_key(layer, left, 2, 1, 18, 4);
    draw_key(layer, left, 2, 0, 18, 5);

    // thumbs
    for (uint8_t i = 0; i < 5; i++) {
        draw_key(layer, left, 3, 4 - i, 6 + i * 3, 6);
    }

    draw_status(layer);
    return false;
}

#endif
