// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "quantum.h"

// MAGIC lives in the keymap's custom_keycodes enum
#include "defs.h"

// call for every keystroke, updates context buffer
void magic_update_buffer(uint16_t keycode, keyrecord_t *record);

// call when Magic key is pressed
void magic_expand(keyrecord_t *record);

// a rule matches the buffer, so magic won't just repeat
bool magic_has_match(void);
