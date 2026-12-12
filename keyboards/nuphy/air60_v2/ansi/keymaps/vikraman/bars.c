// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

// side bars: left status, right wpm; idle leaves nuphy's effect

#include QMK_KEYBOARD_H
#include "defs.h"
#include "lib/lib8tion/lib8tion.h"

// right bar fills one led per step
#define WPM_STEP 20
// strict change flash
#define STRICT_FLASH_MS 1000

// wpm ramp, first led to last
static const uint8_t wpm_rgb[SIDE_BAR_LEDS][3] = {
    {0x00, 0x40, 0xFF}, {0x00, 0xC0, 0xFF}, {0x00, 0xFF, 0x40}, {0xFF, 0xC0, 0x00}, {0xFF, 0x20, 0x00},
};

static uint8_t pulse(void) {
    return 25 + scale8(sin8(timer_read() >> 2), 230);
}

static uint8_t breathe(void) {
    return 30 + scale8(sin8(timer_read() >> 4), 225);
}

// side brightness keys still apply; never fully dark
static void fill(uint8_t bar, uint8_t n, const uint8_t c[3], uint8_t v) {
    uint8_t lvl = scale8(MAX(side_brightness(), 48), v);
    for (uint8_t i = 0; i < SIDE_BAR_LEDS; i++) {
        if (i < n) {
            side_set(bar, i, scale8(c[0], lvl), scale8(c[1], lvl), scale8(c[2], lvl));
        } else {
            side_set(bar, i, 0, 0, 0);
        }
    }
}

static void left_status(void) {
    static const uint8_t white[3] = {0xFF, 0xFF, 0xFF};
    static const uint8_t red[3]   = {0xFF, 0x00, 0x00};
    static const uint8_t green[3] = {0x00, 0xFF, 0x00};
    uint8_t c[3];
    uint8_t layer = get_highest_layer(layer_state | default_layer_state);

    if (user_state.leader_active) {
        fill(0, SIDE_BAR_LEDS, white, 255);
    } else if (user_state.macro_rec) {
        fill(0, SIDE_BAR_LEDS, red, pulse());
    } else if (user_state.strict_time && timer_elapsed(user_state.strict_time) < STRICT_FLASH_MS) {
        fill(0, SIDE_BAR_LEDS, user_state.strict ? red : green, 255);
    } else if (layer > GRAPHITE) {
        layer_colour(layer, c);
        fill(0, SIDE_BAR_LEDS, c, user_state.layer_locked ? breathe() : 255);
    } else if (user_state.caps_word) {
        fill(0, SIDE_BAR_LEDS, white, 200);
    } else if (get_oneshot_mods()) {
        mod_colour(get_oneshot_mods() | (get_oneshot_mods() >> 4), c);
        fill(0, SIDE_BAR_LEDS, c, pulse());
    } else if (user_state.break_due) {
        c[0] = 0xFF, c[1] = 0x90 - scale8(0x90, user_state.break_due), c[2] = 0x00;
        fill(0, SIDE_BAR_LEDS, c, breathe());
    }
}

static void right_wpm(void) {
    uint8_t wpm = get_current_wpm();
    if (!wpm) return;
    uint8_t n   = MIN((wpm + WPM_STEP - 1) / WPM_STEP, SIDE_BAR_LEDS);
    uint8_t lvl = scale8(MAX(side_brightness(), 48), 255);
    for (uint8_t i = 0; i < SIDE_BAR_LEDS; i++) {
        if (i < n) {
            side_set(1, i, scale8(wpm_rgb[i][0], lvl), scale8(wpm_rgb[i][1], lvl), scale8(wpm_rgb[i][2], lvl));
        } else {
            side_set(1, i, 0, 0, 0);
        }
    }
}

void side_led_user(void) {
    left_status();
    right_wpm();
}
