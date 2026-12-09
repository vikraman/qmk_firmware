// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

// underglow indicators, corne colours

#include QMK_KEYBOARD_H
#include "defs.h"
#include "magic.h"
#include "keycoach.h"

#define IND_START (RGBLIGHT_LED_COUNT / 2 - 2)
#define IND_COUNT 4
#define SEG(name, h, s, v) static const rgblight_segment_t PROGMEM name[] = RGBLIGHT_LAYER_SEGMENTS({IND_START, IND_COUNT, h, s, v})

// magic preview, the two leds beside the indicator
static const rgblight_segment_t PROGMEM s_magic[] = RGBLIGHT_LAYER_SEGMENTS({IND_START - 1, 1, 0, 0, 120}, {IND_START + IND_COUNT, 1, 0, 0, 120});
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
// caps word, leader, break, recording
SEG(s_caps, 0, 0, 255);
SEG(s_leader, 234, 200, 255);
SEG(s_break, 15, 255, 255);
SEG(s_rec, 0, 255, 255);

enum { R_MAGIC, R_NUM, R_SYM, R_NAV, R_MOUSE, R_MATH, R_GREEK, R_SFT, R_CTL, R_OPT, R_CMD, R_HYP, R_CAPS, R_LEADER, R_BREAK, R_REC };

static const rgblight_segment_t *const PROGMEM rgb_layers[] = {
    s_magic, l_num, l_sym, l_nav, l_mouse, l_math, l_greek, m_sft, m_ctl, m_opt, m_cmd, m_hyp, s_caps, s_leader, s_break, s_rec, NULL,
};

static bool leader_on, primed, rec;

void super_leader_start_user(void) {
    leader_on = true;
}

void super_leader_end_user(bool successful_match) {
    leader_on = false;
}

void sentence_case_primed(bool p) {
    primed = p;
}

bool dynamic_macro_record_start_user(int8_t direction) {
    rec = true;
    return true;
}

bool dynamic_macro_record_end_user(int8_t direction) {
    rec = false;
    return true;
}

void rgb_init(void) {
    rgblight_layers = rgb_layers;
}

static bool break_on;

// keycoach status flags
uint8_t keycoach_flags_user(void) {
    return (leader_on ? KEYCOACH_F_LEADER : 0) | (rec ? KEYCOACH_F_MACRO : 0) | (break_on ? KEYCOACH_F_BREAK : 0);
}

void rgb_update(uint8_t break_due) {
    break_on = break_due;
    // blink phases
    bool fast = timer_read() & 0x100;
    bool slow = timer_read() & 0x400;

    layer_state_t s      = layer_state;
    bool          locked = is_layer_locked(get_highest_layer(s));
    rgblight_set_layer_state(R_NUM, layer_state_cmp(s, NUM) && (!locked || slow));
    rgblight_set_layer_state(R_SYM, layer_state_cmp(s, SYM) && (!locked || slow));
    rgblight_set_layer_state(R_NAV, layer_state_cmp(s, NAV) && (!locked || slow));
    rgblight_set_layer_state(R_MOUSE, layer_state_cmp(s, MOUSE) && (!locked || slow));
    rgblight_set_layer_state(R_MATH, layer_state_cmp(s, MATH));
    rgblight_set_layer_state(R_GREEK, layer_state_cmp(s, GREEK));

    uint8_t held = get_mods() | get_weak_mods();
    uint8_t os   = get_oneshot_mods();
    uint8_t m    = held | (fast ? os : 0);
    bool    hyp  = ((held | os) & MOD_MASK_CTRL) && ((held | os) & MOD_MASK_SHIFT) && ((held | os) & MOD_MASK_ALT);
    rgblight_set_layer_state(R_SFT, !hyp && ((m & MOD_MASK_SHIFT) || (primed && fast)));
    rgblight_set_layer_state(R_CTL, !hyp && (m & MOD_MASK_CTRL));
    rgblight_set_layer_state(R_OPT, !hyp && (m & MOD_MASK_ALT));
    rgblight_set_layer_state(R_CMD, m & MOD_MASK_GUI);
    rgblight_set_layer_state(R_HYP, hyp);

    rgblight_set_layer_state(R_CAPS, is_caps_word_on());
    rgblight_set_layer_state(R_LEADER, leader_on);
    rgblight_set_layer_state(R_BREAK, break_due && slow);
    rgblight_set_layer_state(R_REC, rec && fast);

    // rules scan, throttled
    static uint16_t last_magic = 0;
    if (timer_elapsed(last_magic) > 50) {
        rgblight_set_layer_state(R_MAGIC, magic_has_match());
        last_magic = timer_read();
    }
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
