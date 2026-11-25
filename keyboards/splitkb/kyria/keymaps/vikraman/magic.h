// Copyright 2025 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "quantum.h"
#include "defs.h"

// every keystroke
void magic_update_buffer(uint16_t keycode, keyrecord_t *record);

// magic key press
void magic_expand(keyrecord_t *record);
