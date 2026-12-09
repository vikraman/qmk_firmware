// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "raw_hid.h"
#include "usb_descriptor.h"
#include "keycoach.h"

ASSERT_COMMUNITY_MODULES_MIN_API_VERSION(1, 1, 0);

// host pings every 2s
#ifndef KEYCOACH_HOST_TIMEOUT
#    define KEYCOACH_HOST_TIMEOUT 5000
#endif

static uint32_t host_seen;
static bool     host_alive;
static uint8_t  last_state[9];

__attribute__((weak)) uint8_t keycoach_flags_user(void) {
    return 0;
}

static void send(uint8_t *buf) {
    buf[0] = KEYCOACH_MAGIC;
    raw_hid_send(buf, RAW_EPSIZE);
}

static void fill_state(uint8_t *s) {
    layer_state_t ls = layer_state;
    s[0]             = ls;
    s[1]             = ls >> 8;
    s[2]             = ls >> 16;
    s[3]             = ls >> 24;
    s[4]             = get_highest_layer(default_layer_state);
    s[5]             = get_mods();
    s[6]             = get_oneshot_mods();
    uint8_t f        = 0;
#ifdef CAPS_WORD_ENABLE
    if (is_caps_word_on()) f |= 1;
#endif
#ifdef LAYER_LOCK_ENABLE
    if (is_layer_locked(get_highest_layer(layer_state))) f |= 2;
#endif
    s[7] = f;
    s[8] = keycoach_flags_user();
}

static void send_state(void) {
    uint8_t buf[RAW_EPSIZE] = {0};
    buf[1]                  = KEYCOACH_STATE;
    memcpy(buf + 2, last_state, sizeof(last_state));
    send(buf);
}

void keycoach_event(uint8_t code, uint16_t a, uint16_t b) {
    if (!host_alive) return;
    uint8_t buf[RAW_EPSIZE] = {0};
    buf[1]                  = KEYCOACH_EVENT;
    buf[2]                  = code;
    buf[3]                  = a;
    buf[4]                  = a >> 8;
    buf[5]                  = b;
    buf[6]                  = b >> 8;
    send(buf);
}

void raw_hid_receive(uint8_t *data, uint8_t length) {
    if (data[0] != KEYCOACH_MAGIC || data[1] != KEYCOACH_HELLO) return;
    host_seen  = timer_read32();
    host_alive = true;
    // full state on every ping
    fill_state(last_state);
    send_state();
}

void housekeeping_task_keycoach(void) {
    if (host_alive) {
        if (timer_elapsed32(host_seen) > KEYCOACH_HOST_TIMEOUT) {
            host_alive = false;
        } else {
            uint8_t s[sizeof(last_state)];
            fill_state(s);
            if (memcmp(s, last_state, sizeof(s))) {
                memcpy(last_state, s, sizeof(s));
                send_state();
            }
        }
    }
    housekeeping_task_keycoach_kb();
}

bool process_record_keycoach(uint16_t keycode, keyrecord_t *record) {
    if (host_alive) {
        uint8_t buf[RAW_EPSIZE] = {0};
        buf[1]                  = KEYCOACH_KEY;
        buf[2]                  = record->event.key.row;
        buf[3]                  = record->event.key.col;
        buf[4]                  = record->event.pressed;
        buf[5]                  = keycode;
        buf[6]                  = keycode >> 8;
#ifndef NO_ACTION_TAPPING
        buf[7] = record->tap.count | (record->tap.interrupted << 7);
#endif
        buf[8]      = get_highest_layer(layer_state);
        uint16_t t  = record->event.time;
        buf[9]      = t;
        buf[10]     = t >> 8;
        send(buf);
    }
    return process_record_keycoach_kb(keycode, record);
}
