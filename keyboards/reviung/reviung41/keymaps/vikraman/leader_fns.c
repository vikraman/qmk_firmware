// Copyright 2026 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "leader_fns.h"

void leader_snip(void *data) {
    const char *s = (const char *)data;
    char        buf[24];
    uint8_t     i = 0;
    char        c;

    while ((c = pgm_read_byte(s + i)) != '\0' && c != '@' && i < sizeof(buf) - 1) {
        buf[i++] = c;
    }
    buf[i] = '\0';
    send_string(buf);

    if (c != '@') return;

    const char *tail = s + i + 1;
    uint8_t     n    = 0;
    while ((c = pgm_read_byte(tail + n)) != '\0' && n < sizeof(buf) - 1) {
        buf[n++] = c;
    }
    buf[n] = '\0';
    send_string(buf);

    for (uint8_t k = 0; k < n; k++) {
        tap_code(KC_LEFT);
    }
}

static void tex_env(const char *name, const char *body) {
    send_string("\\begin{");
    send_string_P(name);
    send_string("}\n");
    send_string(body);
    send_string("\n\\end{");
    send_string_P(name);
    send_string("}");
    tap_code(KC_UP);
    tap_code(KC_END);
}

void leader_tex_env(void *data) {
    tex_env((const char *)data, "  ");
}

void leader_tex_list(void *data) {
    tex_env((const char *)data, "  \\item ");
}
