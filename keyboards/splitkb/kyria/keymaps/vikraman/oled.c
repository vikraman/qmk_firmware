// Copyright 2025 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

// per-half layer map

#include QMK_KEYBOARD_H
#include "defs.h"
#include "orbital_mouse.h"

#ifdef OLED_ENABLE

#    define UP_ "\x18"
#    define DN_ "\x19"
#    define RT_ "\x1a"
#    define LT_ "\x1b"

// fixed width, no dirty redraws
static const char layer_names[][9] PROGMEM = {
    [QWERTY] = " QWERTY ", [GRAPHITE] = "GRAPHITE", [NUM] = "  NUM   ", [SYM] = "  SYM   ", [NAV] = "  NAV   ", [MOUSE] = " MOUSE  ",
};

// short layer and mod names
static const char layer_short[] PROGMEM = "QweGraNumSymNavMse";
static const char mod_names[] PROGMEM   = "HypMehCmdAltCtlSft";

// kc_enter..kc_slash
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
    {KC_GRV, " ` "},
    {G(KC_TAB), "App"}, {G(KC_LBRC), "Bck"}, {G(KC_RBRC), "Fwd"}, {G(KC_GRV), "Win"}, {C(KC_LALT), "C+A"},
    {A(KC_3), "GBP"},
    {MAGIC, "Mag"}, {ST_MACRO_0, "Wrd"},
    {KC_F24, "ARp"}, {QK_LLCK, "Lck"},
    {QK_BOOT, "Bt!"}, {QK_RBT, "Rb!"}, {EE_CLR, "EE!"},
    {TD(TD_BSPC), "Bsp"}, {LSA(KC_RGHT), "Sel"},
    {OM_U, "M" UP_ " "}, {OM_D, "M" DN_ " "}, {OM_L, "M" LT_ " "}, {OM_R, "M" RT_ " "},
    {OM_W_U, "W" UP_ " "}, {OM_W_D, "W" DN_ " "},
    {OM_BTNS, "Clk"}, {OM_BTN2, "RCk"}, {OM_DBLS, "Dbl"}, {OM_HLDS, "Hld"}, {OM_RELS, "Rel"},
    {OM_FAST, "Fst"}, {OM_SLOW, "Slw"},
    {OM_SEL1, "Bt1"}, {OM_SEL2, "Bt2"}, {OM_SEL3, "Bt3"},
};
// clang-format on

// index into mod_names
static uint8_t mod_idx(uint8_t mods) {
    if ((mods & 0x0F) == 0x0F) return 0;
    if ((mods & 0x0F) == 0x07) return 1;
    if (mods & MOD_LGUI) return 2;
    if (mods & MOD_LALT) return 3;
    if (mods & MOD_LCTL) return 4;
    return 5;
}

// 3-char label; with hold set, tap-hold keys put their hold name there
static void label_for(uint16_t kc, char out[3], char *hold) {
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
            // other chords are in labels
            return;
        }
        case QK_MOD_TAP ... QK_MOD_TAP_MAX:
        case QK_LAYER_TAP ... QK_LAYER_TAP_MAX: {
            const char *name = IS_QK_MOD_TAP(kc) ? &mod_names[mod_idx(QK_MOD_TAP_GET_MODS(kc)) * 3] : &layer_short[QK_LAYER_TAP_GET_LAYER(kc) * 3];
            if (hold) {
                // tap here, hold on its own line
                label_for(kc & 0xFF, out, NULL);
                memcpy_P(hold, name, 3);
                return;
            }
            // tap + lowercase hold initial
            char tap[3];
            label_for(kc & 0xFF, tap, NULL);
            if (tap[0] == ' ') {
                out[1] = tap[1];
            } else {
                out[0] = tap[0];
                out[1] = tap[1];
            }
            out[2] = pgm_read_byte(name) | 0x20;
            return;
        }
        case QK_ONE_SHOT_MOD ... QK_ONE_SHOT_MOD_MAX:
            memcpy_P(out, (QK_ONE_SHOT_MOD_GET_MODS(kc) & MOD_LCTL) ? PSTR("Ctl") : PSTR("Sft"), 3);
            return;
        case QK_TO ... QK_TO_MAX:
            // switch to, e.g. ->Gr
            out[0] = RT_[0];
            memcpy_P(&out[1], &layer_short[QK_TO_GET_LAYER(kc) * 3], 2);
            return;
    }
}

static uint8_t display_layer(void) {
    uint8_t layer = get_highest_layer(layer_state | default_layer_state);
    return layer > MOUSE ? MOUSE : layer;
}

// graphite falls through to qwerty
static uint16_t key_at(uint8_t layer, uint8_t row, uint8_t col) {
    uint16_t kc = keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col});
    if (kc == KC_TRNS && layer == GRAPHITE) {
        kc = keymap_key_to_keycode(QWERTY, (keypos_t){.row = row, .col = col});
    }
    return kc;
}

// left coords, right mirrored; hy is the hold line, 0 for none
static void draw_key(uint8_t layer, bool left, uint8_t row, uint8_t col, uint8_t x, uint8_t y, uint8_t hy) {
    char s[4], h[4] = "   ";
    if (!left) {
        row += 4;
        x = 18 - x;
    }
    uint16_t kc = key_at(layer, row, col);
    if (layer == QWERTY && !hy && IS_QK_MOD_TAP(kc)) {
        // qwerty caps carry the letters, show the hold
        label_for(kc, h, s);
    } else {
        label_for(kc, s, hy ? h : NULL);
    }
    if (layer == QWERTY && kc <= 0xFF && (row & 3) != 3) {
        s[0] = s[1] = s[2] = ' ';
    }
    s[3] = '\0';
    // held keys flip, 2u switch may sit in the row above
    bool held  = matrix_is_on(row, col) || ((row & 3) == 3 && col < 2 && matrix_is_on(row - 1, col));
    bool blank = s[0] == ' ' && s[1] == ' ' && s[2] == ' ';
    // checkerboard only on keys that do something
    bool inv = (!blank && (((x / 3) + y) & 1)) ^ held;
    oled_set_cursor(x, y);
    oled_write(s, inv);
    if (hy && h[0] != ' ') {
        oled_set_cursor(x, hy);
        oled_write(h, inv);
    }
}

static const char    mod_words[] PROGMEM = "CtlAltCmdSft";
static const uint8_t mod_masks[] PROGMEM = {MOD_MASK_CTRL, MOD_MASK_ALT, MOD_MASK_GUI, MOD_MASK_SHIFT};

// left: layer name, right: mods, inverted while held
static void draw_header(uint8_t layer, bool left) {
    oled_set_cursor(0, 0);
    if (left) {
        oled_write_P(layer_names[layer], true);
        return;
    }
    uint8_t mods = get_mods() | get_oneshot_mods();
    for (uint8_t i = 0; i < 4; i++) {
        char w[4] = {0};
        memcpy_P(w, &mod_words[i * 3], 3);
        oled_write(w, mods & pgm_read_byte(&mod_masks[i]));
        oled_write_char(' ', false);
    }
}

static void draw_status(uint8_t layer, bool left) {
    // right half on base layers: how to reach each layer
    if (!left) {
        if (layer <= GRAPHITE) {
            oled_set_cursor(0, 1);
            oled_write_P(PSTR("Nav=Esc  Num=Tab"), false);
            oled_set_cursor(0, 5);
            oled_write_P(PSTR("Sym=Ent  Mse=ARp"), false);
        }
        return;
    }
    // master only
    if (!is_keyboard_master()) return;
    oled_set_cursor(0, 5);
    oled_write_P(is_caps_word_on() ? PSTR("CAPS ") : PSTR("     "), false);
    oled_write_P(is_layer_locked(layer) ? PSTR("LOCK") : PSTR("    "), false);
    uint8_t p = bspc_rate();
    char    s[] = "bsp   %";
    while (p >= 10) {
        p -= 10;
        s[4] = s[4] == ' ' ? '1' : s[4] + 1;
    }
    s[5] = '0' + p;
    oled_set_cursor(14, 5);
    oled_write(s, false);
}

// usb suspends during enumeration and turns the oled off, nothing redraws to wake it
void suspend_wakeup_init_user(void) {
    oled_on();
}

bool oled_task_user(void) {
    static uint8_t last_layer = 0xFF;
    uint8_t        layer      = display_layer();
    bool           left       = is_keyboard_left();

    // redraw on layer change
    if (layer != last_layer) {
        oled_clear();
        last_layer = layer;
    }

    draw_header(layer, left);

    // main 3x6, top row holds above
    for (uint8_t r = 0; r < 3; r++) {
        for (uint8_t i = 0; i < 6; i++) {
            draw_key(layer, left, r, 7 - i, i * 3, 2 + r, r ? 0 : 1);
        }
    }

    // thumbs, holds below; inner row is fused into the 2u pair
    for (uint8_t i = 0; i < 5; i++) {
        draw_key(layer, left, 3, 4 - i, 6 + i * 3, 6, 7);
    }

    draw_status(layer, left);
    return false;
}

#endif
