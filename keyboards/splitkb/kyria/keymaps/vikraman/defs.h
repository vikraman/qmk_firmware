// Copyright 2025 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "quantum.h"

// moonlander numbering
enum layers { QWERTY, GRAPHITE, NUM, SYM, NAV, MOUSE };

enum custom_keycodes {
    MAGIC = SAFE_RANGE,
    ST_MACRO_0,
};

// backspace % of recent presses
uint8_t bspc_rate(void);

enum tap_dance_codes {
    TD_BSPC,
};
