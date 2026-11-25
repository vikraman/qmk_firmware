// Copyright 2025 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "quantum.h"

// matches moonlander numbering
enum layers { QWERTY, GRAPHITE, NUM, SYM, NAV, MOUSE };

enum custom_keycodes {
    MAGIC = SAFE_RANGE,
    ST_MACRO_0,
};

enum tap_dance_codes {
    TD_BSPC,
    TD_ESC_GRV,
};
