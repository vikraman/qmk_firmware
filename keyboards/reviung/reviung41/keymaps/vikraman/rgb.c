// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

// underglow indicators, corne colours

#include QMK_KEYBOARD_H
#include "defs.h"

#define IND_START (RGBLIGHT_LED_COUNT / 2 - 2)
#define IND_COUNT 4
#define SEG(name, h, s, v) static const rgblight_segment_t PROGMEM name[] = RGBLIGHT_LAYER_SEGMENTS({IND_START, IND_COUNT, h, s, v})

// layers
SEG(l_num, 21, 255, 255);
SEG(l_sym, 225, 255, 255);
SEG(l_nav, 0, 0, 220);
SEG(l_mouse, 128, 255, 255);
SEG(l_math, 64, 255, 255);
SEG(l_greek, 175, 190, 255);
// mods, later wins
SEG(m_sft, 35, 255, 255);
SEG(m_ctl, 0, 255, 255);
SEG(m_opt, 85, 255, 255);
SEG(m_cmd, 160, 255, 255);
SEG(m_hyp, 192, 255, 255);
// caps word, break
SEG(s_caps, 0, 0, 255);
SEG(s_break, 15, 255, 255);

enum { R_NUM, R_SYM, R_NAV, R_MOUSE, R_MATH, R_GREEK, R_SFT, R_CTL, R_OPT, R_CMD, R_HYP, R_CAPS, R_BREAK };

static const rgblight_segment_t *const PROGMEM rgb_layers[] = {
    l_num, l_sym, l_nav, l_mouse, l_math, l_greek, m_sft, m_ctl, m_opt, m_cmd, m_hyp, s_caps, s_break, NULL,
};

void rgb_init(void) {
    rgblight_layers = rgb_layers;
}

void rgb_update(uint8_t break_due) {
    layer_state_t s = layer_state;
    rgblight_set_layer_state(R_NUM, layer_state_cmp(s, NUM));
    rgblight_set_layer_state(R_SYM, layer_state_cmp(s, SYM));
    rgblight_set_layer_state(R_NAV, layer_state_cmp(s, NAV));
    rgblight_set_layer_state(R_MOUSE, layer_state_cmp(s, MOUSE));
    rgblight_set_layer_state(R_MATH, layer_state_cmp(s, MATH));
    rgblight_set_layer_state(R_GREEK, layer_state_cmp(s, GREEK));

    uint8_t m   = get_mods() | get_weak_mods() | get_oneshot_mods();
    bool    hyp = (m & MOD_MASK_CTRL) && (m & MOD_MASK_SHIFT) && (m & MOD_MASK_ALT);
    rgblight_set_layer_state(R_SFT, !hyp && (m & MOD_MASK_SHIFT));
    rgblight_set_layer_state(R_CTL, !hyp && (m & MOD_MASK_CTRL));
    rgblight_set_layer_state(R_OPT, !hyp && (m & MOD_MASK_ALT));
    rgblight_set_layer_state(R_CMD, m & MOD_MASK_GUI);
    rgblight_set_layer_state(R_HYP, hyp);

    rgblight_set_layer_state(R_CAPS, is_caps_word_on());
    // blinks once a break is due
    rgblight_set_layer_state(R_BREAK, break_due && (timer_read() & 0x400));
}

// red before the bootloader
bool shutdown_user(bool jump_to_bootloader) {
    if (jump_to_bootloader) {
        rgblight_layers = NULL;
        rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT);
        rgblight_sethsv_noeeprom(HSV_RED);
    }
    return true;
}
