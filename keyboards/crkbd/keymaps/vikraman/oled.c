// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

// per-half layer map, 64x128 portrait

#include QMK_KEYBOARD_H
#include "defs.h"
#include "orbital_mouse.h"

#ifdef OLED_ENABLE

#    include OLED_FONT_H

// glyphs in font.c
enum {
    G_CMD = 0x10, G_OPT, G_CTL, G_SFT, G_HYP, G_MEH, G_ENT, G_BSP,
    G_UP, G_DN, G_RT, G_LT, G_ESC, G_TAB, G_SPC, G_LCK,
    G_DEL = 0x7F, G_HOM, G_END, G_PGU, G_PGD, G_MAG, G_REP, G_ARP,
    G_LDR, G_CLK, G_PTR, G_VOD, G_VOU, G_MUT, G_PLY, G_NXT,
    G_PRV, G_BOT, G_WIN, G_RGB, G_SEL, G_SNT, G_ACR, G_RBT, G_GBP,
};

// fixed width
static const char layer_names[][11] PROGMEM = {
    [QWERTY] = "  QWERTY  ", [GRAPHITE] = " GRAPHITE ", [NUM] = "   NUM    ", [SYM] = "   SYM    ", [NAV] = "   NAV    ", [MOUSE] = "  MOUSE   ",
    [MATH] = "   MATH   ", [GREEK] = "  GREEK   ",
};

// two hint lines per layer and half
static const char hints[][2][2][11] PROGMEM = {
    [QWERTY]   = {{"", "\x12\x12 = CAPS"}, {"", "Num+Sym=Ms"}},
    [GRAPHITE] = {{"", "\x12\x12 = CAPS"}, {"", "Num+Sym=Ms"}},
    [NUM]      = {{"+Sym=Mouse", ""}, {"0 on Bspc", "\x97 = pound"}},
    [SYM]      = {{"` outer", "\\ on Spc"}, {"", ""}},
    [NAV]      = {{"\x91" "=Cmd-Tab", "\x13 on Spc"}, {"\x87Ldr \x93Sel", "\x85Rep \x86" "ARp"}},
    [MOUSE]    = {{"\x88=btn sel", "\x1f=lock"}, {"\x95" "AC \x96Rbt", "\x90 = boot"}},
    [MATH]     = {{"Tab+Spc", "\x13 = alt"}, {"_n subscr", "\x13 = super"}},
    [GREEK]    = {{"\x13 = caps", ""}, {"Bspc+Ent", "\x13 = caps"}},
};

// kc_enter..kc_slash
static const char basic_chars[] PROGMEM = "\x16\x1c\x17\x1d\x1e-=[]\\#;'`,./";
static const char shift_chars[] PROGMEM = "\x16\x1c\x17\x1d\x1e_+{}|~:\"~<>?";
static const char digit_shift[] PROGMEM = "!@#$%^&*()";

typedef struct {
    uint16_t kc;
    char     s[2];
} label_t;

// clang-format off
static const label_t labels[] PROGMEM = {
    {KC_DEL, {G_DEL}}, {C(KC_A), {G_HOM}}, {C(KC_E), {G_END}}, {G(KC_UP), {G_CMD, G_UP}}, {G(KC_DOWN), {G_CMD, G_DN}}, {KC_PGUP, {G_PGU}}, {KC_PGDN, {G_PGD}},
    {KC_UP, {G_UP}}, {KC_DOWN, {G_DN}}, {KC_LEFT, {G_LT}}, {KC_RGHT, {G_RT}},
    {KC_MUTE, {G_MUT}}, {KC_VOLU, {G_VOU}}, {KC_VOLD, {G_VOD}},
    {KC_MPLY, {G_PLY}}, {KC_MNXT, {G_NXT}}, {KC_MPRV, {G_PRV}},
    {KC_LSFT, {G_SFT}}, {KC_LGUI, {G_CMD}}, {KC_LALT, {G_OPT}}, {KC_LCTL, {G_CTL}},
    {CMD_TAB, {G_WIN}}, {G(KC_LBRC), "<"}, {G(KC_RBRC), ">"}, {G(KC_GRV), "w"},
    {WD_BSPC, {G_BSP, 'w'}},
    {UM(U_POUND), {G_GBP}},
    {CM_MAG, {G_MAG}}, {ST_MACRO_0, {G_SEL, 'w'}}, {SELW, {G_SEL, '+'}},
    {QK_REP, {G_REP}}, {QK_AREP, {G_ARP}}, {QK_LLCK, {G_LCK}}, {LEADER, {G_LDR}}, {DM_REC1, "Rc"}, {DM_PLY1, "Pl"},
    {SENTENCE_CASE_TOGGLE, {G_SNT}}, {AC_TOGG, {G_ACR}},
    {QK_BOOT, {G_BOT}}, {QK_RBT, {G_RBT}},
    {RM_TOGG, {G_RGB}}, {RM_NEXT, {G_RGB, '>'}}, {RM_HUEU, {G_RGB, 'p'}},
    {OM_U, {G_UP}}, {OM_D, {G_DN}}, {OM_L, {G_LT}}, {OM_R, {G_RT}},
    {OM_W_U, {G_PGU}}, {OM_W_D, {G_PGD}},
    {OM_BTNS, {G_CLK}}, {OM_BTN1, {G_CLK}}, {OM_BTN2, {G_CLK}},
    {OM_DBLS, {G_CLK, '2'}}, {OM_HLDS, "h"}, {OM_RELS, "r"},
    {OM_FAST, "+"}, {OM_SLOW, "-"},
    {OM_SEL1, {G_CLK, '1'}}, {OM_SEL2, {G_CLK, '2'}}, {OM_SEL3, {G_CLK, '3'}},
};

// unicode keys, unshifted symbol as ascii
static const char uni_labels[][2] PROGMEM = {
    [U_SUB0] = "_0", [U_SUB1] = "_1", [U_SUB2] = "_2", [U_SUB3] = "_3", [U_SUB4] = "_4",
    [U_SUB5] = "_5", [U_SUB6] = "_6", [U_SUB7] = "_7", [U_SUB8] = "_8", [U_SUB9] = "_9",
    [U_SUBMIN] = "_-", [U_FORALL] = "A!", [U_BULLET] = ".", [U_EQUIV] = "==", [U_TO] = "->",
    [U_VDASH] = "|-", [U_SIMEQ] = "~-", [U_APPROX] = "~~", [U_LBRACK2] = "[[", [U_RBRACK2] = "]]",
    [U_MAPSTO] = "|>", [U_OTIMES] = "ox", [U_TIMES] = "x", [U_MID] = "|", [U_CONS] = "::",
    [U_NEG] = "!", [U_SUBSETEQ] = "(=", [U_IN] = "e", [U_COMPOSE] = "o", [U_ELL] = "l",
    [U_FSEMI] = ";", [U_HEX] = "hx", [U_TRIU] = "tu", [U_SQUARE] = "[]", [U_TRIL] = "<|",
    [U_BTRIR] = "b>",
    [U_ALPHA] = "a", [U_BETA] = "b", [U_CHI] = "c", [U_DELTA] = "d", [U_EPS] = "e",
    [U_PHI] = "f", [U_GAMMA] = "g", [U_ETA] = "h", [U_IOTA] = "i", [U_THETA] = "th",
    [U_KAPPA] = "k", [U_LAMBDA] = "l", [U_MU] = "m", [U_NU] = "n", [U_OMEGA] = "o",
    [U_PI] = "p", [U_RHO] = "r", [U_SIGMA] = "s", [U_TAU] = "t", [U_UPS] = "u",
    [U_VARPI] = "vp", [U_XI] = "x", [U_PSI] = "y", [U_ZETA] = "z",
};

// thumb words, under the glyph
static const label_t words[] PROGMEM = {
    {OM_BTN1, "L"}, {OM_BTN2, "R"},
};
// clang-format on

static const char layer_short[][4] PROGMEM = {"Qwe", "Gra", "Num", "Sym", "Nav", "Mse", "Mth", "Grk"};

// tap output, up to 3 glyphs
static void label_for(uint16_t kc, char out[3]) {
    out[0] = out[1] = out[2] = ' ';

    for (uint8_t i = 0; i < ARRAY_SIZE(labels); i++) {
        if (pgm_read_word(&labels[i].kc) == kc) {
            out[0] = pgm_read_byte(&labels[i].s[0]);
            out[1] = pgm_read_byte(&labels[i].s[1]);
            if (!out[1]) out[1] = ' ';
            return;
        }
    }

    switch (kc) {
        case KC_A ... KC_Z:
            out[0] = 'A' + (kc - KC_A);
            return;
        case KC_1 ... KC_0:
            out[0] = kc == KC_0 ? '0' : '1' + (kc - KC_1);
            return;
        case KC_ENT ... KC_SLSH:
            out[0] = pgm_read_byte(&basic_chars[kc - KC_ENT]);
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
                    out[0] = pgm_read_byte(&digit_shift[basic - KC_1]);
                } else if (basic >= KC_ENT && basic <= KC_SLSH) {
                    out[0] = pgm_read_byte(&shift_chars[basic - KC_ENT]);
                }
            }
            return;
        }
        case QK_MOD_TAP ... QK_MOD_TAP_MAX:
            label_for(QK_MOD_TAP_GET_TAP_KEYCODE(kc), out);
            return;
        case QK_LAYER_TAP ... QK_LAYER_TAP_MAX:
            label_for(QK_LAYER_TAP_GET_TAP_KEYCODE(kc), out);
            return;
        case QK_ONE_SHOT_MOD ... QK_ONE_SHOT_MOD_MAX:
            out[0] = (QK_ONE_SHOT_MOD_GET_MODS(kc) & MOD_LCTL) ? G_CTL : (QK_ONE_SHOT_MOD_GET_MODS(kc) & MOD_LGUI) ? G_CMD : G_SFT;
            return;
        case QK_UNICODEMAP ... QK_UNICODEMAP_PAIR_MAX: {
            uint8_t i = kc >= QK_UNICODEMAP_PAIR ? QK_UNICODEMAP_PAIR_GET_UNSHIFTED_INDEX(kc) : QK_UNICODEMAP_GET_INDEX(kc);
            if (i >= ARRAY_SIZE(uni_labels)) return;
            char a = pgm_read_byte(&uni_labels[i][0]), b = pgm_read_byte(&uni_labels[i][1]);
            if (a) out[0] = a;
            if (b) out[1] = b;
            return;
        }
        case QK_TO ... QK_TO_MAX:
            out[0] = G_RT;
            out[1] = pgm_read_byte(&layer_short[QK_TO_GET_LAYER(kc)][0]);
            return;
    }
}

// hold glyph for mod-taps, 0 for none
static char hold_glyph(uint16_t kc) {
    if (!IS_QK_MOD_TAP(kc)) return 0;
    uint8_t m = QK_MOD_TAP_GET_MODS(kc) & 0x0F;
    if (m == 0x0F) return G_HYP;
    if (m == 0x07) return G_MEH;
    if (m & MOD_LGUI) return G_CMD;
    if (m & MOD_LALT) return G_OPT;
    if (m & MOD_LCTL) return G_CTL;
    return G_SFT;
}

// 3-char thumb word: hold on base, else from words
static void word_for(uint16_t kc, char out[3]) {
    out[0] = out[1] = out[2] = ' ';
    if (IS_QK_LAYER_TAP(kc)) {
        memcpy_P(out, layer_short[QK_LAYER_TAP_GET_LAYER(kc)], 3);
        return;
    }
    if (IS_QK_MOD_TAP(kc)) {
        uint8_t m = QK_MOD_TAP_GET_MODS(kc) & 0x0F;
        memcpy_P(out, m == 0x0F ? PSTR("Hyp") : m == 0x07 ? PSTR("Meh") : (m & MOD_LGUI) ? PSTR("Cmd") : PSTR("Mod"), 3);
        return;
    }
    for (uint8_t i = 0; i < ARRAY_SIZE(words); i++) {
        if (pgm_read_word(&words[i].kc) == kc) {
            out[1] = pgm_read_byte(&words[i].s[0]);
            return;
        }
    }
}

static uint8_t display_layer(void) {
    uint8_t layer = get_highest_layer(layer_state | default_layer_state);
    return layer > GREEK ? GREEK : layer;
}

// graphite falls through to qwerty
static uint16_t key_at(uint8_t layer, uint8_t row, uint8_t col) {
    uint16_t kc = keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col});
    if (kc == KC_TRNS && layer == GRAPHITE) {
        kc = keymap_key_to_keycode(QWERTY, (keypos_t){.row = row, .col = col});
    }
    return kc;
}

static void fill(uint8_t x, uint8_t y, uint8_t w, uint8_t h, bool on) {
    for (uint8_t i = 0; i < w; i++) {
        for (uint8_t j = 0; j < h; j++) {
            oled_write_pixel(x + i, y + j, on);
        }
    }
}

// one font glyph at any pixel offset, 5 columns
static void glyph(uint8_t x, uint8_t y, char c, bool inv) {
    uint8_t g = (uint8_t)c;
    if (g < OLED_FONT_START || g > OLED_FONT_END) g = ' ';
    const unsigned char *p = &font[(g - OLED_FONT_START) * OLED_FONT_WIDTH];
    for (uint8_t i = 0; i < 5; i++) {
        uint8_t b = pgm_read_byte(p + i);
        for (uint8_t j = 0; j < 8; j++) {
            oled_write_pixel(x + i, y + j, ((b >> j) & 1) ^ inv);
        }
    }
}

// 1-2 glyphs centred in a w-wide cell
static void wide_cell(uint8_t x, uint8_t y, uint8_t w, const char s[3], bool inv) {
    fill(x, y, w, 9, inv);
    if (s[1] == ' ') {
        glyph(x + (w - 5) / 2, y + 1, s[0], inv);
    } else {
        glyph(x + (w - 11) / 2, y + 1, s[0], inv);
        glyph(x + (w - 11) / 2 + 6, y + 1, s[1], inv);
    }
}

// 3x5, 1 is narrow
static bool    is_tiny(char c) { return c >= 0x20 && c <= 0x7E; }
static uint8_t tiny_w(char c) { return c == '1' ? 1 : 3; }

static void tiny_glyph(uint8_t x, uint8_t y, char c, bool inv) {
    const unsigned char *p = &tiny[(c - 0x20) * 3];
    for (uint8_t i = 0; i < tiny_w(c); i++) {
        uint8_t b = pgm_read_byte(p + i);
        for (uint8_t j = 0; j < 5; j++) {
            oled_write_pixel(x + i, y + j, ((b >> j) & 1) ^ inv);
        }
    }
}

static void minimod_glyph(uint8_t x, uint8_t y, char m, bool inv) {
    const unsigned char *p = &minimod[(m - G_CMD) * 5];
    for (uint8_t i = 0; i < 5; i++) {
        uint8_t b = pgm_read_byte(p + i);
        for (uint8_t j = 0; j < 5; j++) {
            oled_write_pixel(x + i, y + j, ((b >> j) & 1) ^ inv);
        }
    }
}

#    define GRID_X 2
#    define GRID_Y 18
#    define CELL_W 10
#    define CELL_H 14
#    define THUMB_Y 62
#    define THUMB_W 21

// grid key: 9px wide, top-aligned with a hold mark or centred
static void key_cell(uint8_t x, uint8_t y, const char s[3], char hold, bool top, bool inv) {
    fill(x, y, CELL_W - 1, CELL_H, inv);
    uint8_t ty = top ? y + 1 : y + 3;
    uint8_t n  = s[2] != ' ' ? 3 : s[1] != ' ' ? 2 : 1;
    if (n == 1) {
        glyph(x + 2, ty, s[0], inv);
    } else {
        // ascii goes tiny, glyphs stay full
        uint8_t w = n - 1;
        for (uint8_t k = 0; k < n; k++) w += is_tiny(s[k]) ? tiny_w(s[k]) : 5;
        uint8_t cx = x + (CELL_W - w) / 2;
        for (uint8_t k = 0; k < n; k++) {
            if (is_tiny(s[k])) {
                tiny_glyph(cx, ty + 2, s[k], inv);
                cx += tiny_w(s[k]) + 1;
            } else {
                glyph(cx, ty, s[k], inv);
                cx += 6;
            }
        }
    }
    if (hold) minimod_glyph(x + 2, y + 9, hold, inv);
}

// dotted column guides
static void draw_guides(void) {
    for (uint8_t i = 1; i < 6; i++) {
        for (uint8_t y = GRID_Y; y < GRID_Y + 3 * CELL_H; y++) {
            oled_write_pixel(GRID_X + i * CELL_W - 1, y, !(y & 1));
        }
    }
}

static void draw_grid(uint8_t layer, bool left) {
    uint8_t base  = left ? 0 : 4;
    bool    alpha = layer <= GRAPHITE;
    draw_guides();
    for (uint8_t r = 0; r < 3; r++) {
        for (uint8_t i = 0; i < 6; i++) {
            uint8_t  col = left ? i : 5 - i;
            uint8_t  row = base + r;
            uint16_t kc  = key_at(layer, row, col);
            char     s[3];
            label_for(kc <= KC_TRNS ? KC_NO : kc, s);
            // base: letter on top, hold mark under it
            char h = alpha ? hold_glyph(kc) : 0;
            key_cell(GRID_X + i * CELL_W, GRID_Y + r * CELL_H, s, h, alpha, matrix_is_on(row, col));
        }
    }
}

static void draw_thumbs(uint8_t layer, bool left) {
    uint8_t row = left ? 3 : 7;
    for (uint8_t i = 0; i < 3; i++) {
        // left: outer..inner, right: inner..outer
        uint8_t  col = left ? 3 + i : 5 - i;
        uint16_t kc  = key_at(layer, row, col);
        // transparent: the base key holds this layer
        bool     trns = kc <= KC_TRNS;
        if (trns) kc = keymap_key_to_keycode(QWERTY, (keypos_t){.row = row, .col = col});
        char s[3];
        label_for(trns ? KC_NO : kc, s);
        bool    held = matrix_is_on(row, col);
        uint8_t x    = 1 + i * THUMB_W;
        wide_cell(x, THUMB_Y, THUMB_W - 1, s, held);
        char w[3];
        word_for(kc, w);
        if (trns && !held) w[0] = w[1] = w[2] = ' ';
        fill(x, THUMB_Y + 9, THUMB_W - 1, 9, false);
        for (uint8_t k = 0; k < 3; k++) {
            glyph(x + 1 + k * 6, THUMB_Y + 10, w[k], false);
        }
    }
}

static void draw_header(uint8_t layer) {
    oled_set_cursor(0, 0);
    oled_write_P(layer_names[layer], true);
    uint8_t mods = get_mods() | get_oneshot_mods() | get_weak_mods();
    oled_set_cursor(0, 1);
    static const uint8_t masks[] = {MOD_MASK_CTRL, MOD_MASK_ALT, MOD_MASK_GUI, MOD_MASK_SHIFT};
    static const char    gl[]    = {G_CTL, G_OPT, G_CMD, G_SFT};
    for (uint8_t i = 0; i < 4; i++) {
        oled_write_char(' ', false);
        oled_write_char(gl[i], mods & masks[i]);
    }
    bool hyp = (mods & MOD_MASK_CSAG) && (mods & MOD_MASK_CTRL) && (mods & MOD_MASK_SHIFT) && (mods & MOD_MASK_ALT);
    oled_write_char(' ', false);
    oled_write_char(hyp ? ((mods & MOD_MASK_GUI) ? G_HYP : G_MEH) : ' ', hyp);
}

// flags only while on
static void draw_status(uint8_t layer, bool left) {
    oled_set_cursor(0, 11);
    if (left) {
        oled_write_P(user_sync.caps_word ? PSTR("CAPS") : PSTR("    "), user_sync.caps_word);
        oled_write_P(PSTR("  "), false);
        oled_write_P(is_layer_locked(layer) ? PSTR("\x1fLCK") : PSTR("    "), false);
    } else {
        char s[11];
        snprintf(s, sizeof(s), "WPM %3u", get_current_wpm());
        oled_write(s, false);
        oled_write_P(user_sync.macro_rec ? PSTR("REC") : PSTR("   "), user_sync.macro_rec);
    }
    oled_set_cursor(0, 12);
    if (left) {
        oled_write_P(user_sync.autocorrect ? PSTR("\x95" "AC ") : PSTR("    "), false);
        oled_write_P(user_sync.sentence_case ? PSTR("\x94Sc") : PSTR("   "), false);
        oled_write_P(user_sync.sentence_primed ? PSTR("^  ") : PSTR("   "), false);
    } else {
        oled_write_P(user_sync.break_due ? PSTR("TAKE BREAK") : PSTR("          "), user_sync.break_due);
    }
    for (uint8_t i = 0; i < 2; i++) {
        oled_set_cursor(0, 14 + i);
        char line[11] = {0};
        memcpy_P(line, hints[layer][left ? 0 : 1][i], 10);
        // pad, no stale glyphs
        for (uint8_t k = strlen(line); k < 10; k++) line[k] = ' ';
        oled_write(line, false);
    }
}

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_0;
}

// usb suspends during enumeration and turns the oled off, nothing redraws to wake it
void suspend_wakeup_init_user(void) {
    oled_on();
}

bool oled_task_user(void) {
    // wipe pixels the old firmware left at the edges
    static bool cleared = false;
    if (!cleared) {
        oled_clear();
        cleared = true;
    }
    uint8_t layer = display_layer();
    bool    left  = is_keyboard_left();
    draw_header(layer);
    draw_grid(layer, left);
    draw_thumbs(layer, left);
    draw_status(layer, left);
    return false;
}

#endif
