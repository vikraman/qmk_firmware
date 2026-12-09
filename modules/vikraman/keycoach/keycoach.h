// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <stdint.h>

// raw hid reports for the keycoach host daemon
#define KEYCOACH_MAGIC 0xC0
#define KEYCOACH_PROTO 1

enum keycoach_msg {
    KEYCOACH_HELLO = 0x01,
    KEYCOACH_STATE = 0x82,
    KEYCOACH_KEY   = 0x83,
    KEYCOACH_EVENT = 0x84,
};

// keymap events, host decides what they mean
enum keycoach_event {
    KEYCOACH_EV_STRICT_MISS = 1,
};

// keymap flags byte in state reports
#define KEYCOACH_F_LEADER 0x01
#define KEYCOACH_F_MACRO 0x02
#define KEYCOACH_F_BREAK 0x04
#define KEYCOACH_F_STRICT 0x08

uint8_t keycoach_flags_user(void);

// send a keymap event while the host listens
void keycoach_event(uint8_t code, uint16_t a, uint16_t b);
