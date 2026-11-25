// Copyright 2025 vikraman
// SPDX-License-Identifier: GPL-2.0-or-later

// Magic key: a trigger string is expanded into a completion.
// Longest match wins, candidates are cycled by repeated presses.
// rules live in flash as one packed string, ram is tight on the 32u4

#include "magic.h"
#include <string.h>

#define MAGIC_BUF_SIZE 24
static char magic_buf[MAGIC_BUF_SIZE + 1] = {0};

static void magic_buf_push(char c) {
    size_t len = strlen(magic_buf);
    if (len >= MAGIC_BUF_SIZE) {
        memmove(magic_buf, magic_buf + 1, MAGIC_BUF_SIZE - 1);
        len = MAGIC_BUF_SIZE - 1;
    }
    magic_buf[len]     = c;
    magic_buf[len + 1] = '\0';
}

static void magic_buf_pop(void) {
    size_t len = strlen(magic_buf);
    if (len > 0) {
        magic_buf[len - 1] = '\0';
    }
}

static void magic_buf_clear(void) {
    magic_buf[0] = '\0';
}

// record: trigger \0 cand \0 ... cand \0 \0, list ends at an empty trigger
#define RULE1(t, a) t "\0" a "\0\0"
#define RULE2(t, a, b) t "\0" a "\0" b "\0\0"
#define RULE3(t, a, b, c) t "\0" a "\0" b "\0" c "\0\0"
#define RULE4(t, a, b, c, d) t "\0" a "\0" b "\0" c "\0" d "\0\0"
#define RULE5(t, a, b, c, d, e) t "\0" a "\0" b "\0" c "\0" d "\0" e "\0\0"

// clang-format off
static const char magic_rules[] PROGMEM =
    // latex / math
    RULE1("\\al", "pha")
    RULE1("\\be", "ta")
    RULE1("\\ga", "mma")
    RULE1("\\de", "lta")
    RULE1("\\ep", "silon")
    RULE1("\\ze", "ta")
    RULE1("\\et", "a")
    RULE1("\\th", "eta")
    RULE1("\\io", "ta")
    RULE1("\\ka", "ppa")
    RULE1("\\la", "mbda")
    RULE1("\\si", "gma")
    RULE1("\\ta", "u")
    RULE1("\\up", "silon")
    RULE1("\\ph", "i")
    RULE1("\\ch", "i")
    RULE1("\\ps", "i")
    RULE1("\\om", "ega")
    RULE1("\\rh", "o")
    RULE1("\\fo", "rall")
    RULE1("\\ex", "ists")

    // programming
    RULE2("fun", "ction", "ctor")
    RULE1("ins", "tance")
    RULE2("rec", "ursive", "ursion")
    RULE2("mon", "ad", "oid")
    RULE2("app", "licative", "end")
    RULE1("typ", "eclass")

    // proofs
    RULE2("ind", "uction", "uctive")
    RULE1("rew", "rite")
    RULE2("the", "orem", "refore")
    RULE2("con", "structor", "tinuation")
    RULE1("hyp", "othesis")
    RULE2("ref", "lexivity", "erence")
    RULE1("tra", "nsitivity")
    RULE2("com", "mutativity", "pleteness")

    // shell
    RULE1("exp", "ort")
    RULE1("gre", "p")
    RULE1("ali", "as")
    RULE1("env", "ironment")

    // punctuation
    RULE2("-", ">", "-")
    RULE2("=", "=", "> ")
    RULE2(":", ":", "=")
    RULE1("!", "=")
    RULE1("<", "=")
    RULE1(">", "=")
    RULE1("+", "+")
    RULE1("*", "*")
    RULE1("_", "_")
    RULE1("/", "/")
    RULE1("`", "``")
    RULE1(".", ".")
    RULE1("|", "|")
    RULE1("&", "&")
    RULE1("q", "u")

    // prose
    RULE3(" ", "the ", "then ", "their ")
    RULE5("wh", "ich ", "at ", "en ", "ere ", "o ")
    RULE5("th", "e ", "is ", "at ", "ese ", "ose ")
    RULE3("an", "d ", "y ", "other ")
    RULE4("be", "cause ", "fore ", "tween ", "ing ")
    RULE3("wi", "th ", "ll ", "thout ")
    RULE3("yo", "u ", "ur ", "urself ")
    RULE3("sh", "ould ", "e ", "all ")
    RULE3("co", "uld ", "nsider ", "me ")
    RULE2("pl", "ease ", "an ")
    RULE3("ab", "out ", "ove ", "le ")
    RULE3("wo", "uld ", "rk ", "rld ");
// clang-format on

// cycling state, broken by any other key
static const char *cycle_rule   = NULL;
static uint8_t     cycle_index  = 0;
static uint8_t     last_out_len = 0;
static bool        cycle_active = false;

static char keycode_to_char(uint16_t keycode) {
    switch (keycode) {
        case KC_A ... KC_Z:
            return 'a' + (keycode - KC_A);
        case KC_1 ... KC_9:
            return '1' + (keycode - KC_1);
        case KC_0:
            return '0';
        case KC_BSLS:
            return '\\';
        case KC_MINUS:
            return '-';
        case KC_EQUAL:
            return '=';
        case KC_DOT:
            return '.';
        case KC_COMMA:
            return ',';
        case KC_SLASH:
            return '/';
        case KC_SCLN:
            return ';';
        case KC_QUOTE:
            return '\'';
        case KC_GRAVE:
            return '`';
        case KC_EXLM:
            return '!';
        case KC_LABK:
            return '<';
        case KC_RABK:
            return '>';
        case KC_PLUS:
            return '+';
        case KC_ASTR:
            return '*';
        case KC_UNDS:
            return '_';
        case KC_COLN:
            return ':';
        case KC_PIPE:
            return '|';
        case KC_AMPR:
            return '&';
        case KC_SPACE:
        case KC_TAB:
        case KC_ENTER:
            return ' ';
        default:
            return 0;
    }
}

void magic_update_buffer(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        return;
    }
    if (keycode == MAGIC) {
        return; // cycle state kept
    }
    cycle_active = false;
    if (keycode == KC_BSPC) {
        magic_buf_pop();
        return;
    }

    // unwrap mod-tap / layer-tap to the tapped key
    switch (keycode) {
        case QK_MOD_TAP ... QK_MOD_TAP_MAX:
            if (record->tap.count == 0) {
                magic_buf_clear();
                return;
            }
            keycode = QK_MOD_TAP_GET_TAP_KEYCODE(keycode);
            break;
        case QK_LAYER_TAP ... QK_LAYER_TAP_MAX:
            if (record->tap.count == 0) {
                magic_buf_clear();
                return;
            }
            keycode = QK_LAYER_TAP_GET_TAP_KEYCODE(keycode);
            break;
    }

    char c = keycode_to_char(keycode);
    if (c) {
        magic_buf_push(c);
    } else {
        magic_buf_clear();
    }
}

// next string in a packed list
static const char *next_str(const char *p) {
    return p + strlen_P(p) + 1;
}

// nth candidate of a rule, NULL past the end
static const char *rule_candidate(const char *rule, uint8_t n) {
    const char *p = next_str(rule);
    for (uint8_t i = 0; i < n && pgm_read_byte(p); i++) {
        p = next_str(p);
    }
    return pgm_read_byte(p) ? p : NULL;
}

static const char *rule_end(const char *rule) {
    const char *p = next_str(rule);
    while (pgm_read_byte(p)) {
        p = next_str(p);
    }
    return p + 1;
}

static void backspace_n(uint8_t n) {
    for (uint8_t i = 0; i < n; i++) {
        tap_code16(KC_BSPC);
        magic_buf_pop();
    }
}

static void type_and_track(const char *text) {
    send_string_P(text);
    uint8_t n = 0;
    char    c;
    while ((c = pgm_read_byte(text + n))) {
        magic_buf_push(c);
        n++;
    }
    last_out_len = n;
}

void magic_expand(keyrecord_t *record) {
    if (!record->event.pressed) {
        return;
    }

    if (cycle_active) {
        cycle_index++;
        const char *cand = rule_candidate(cycle_rule, cycle_index);
        if (!cand) {
            cycle_index = 0;
            cand        = rule_candidate(cycle_rule, 0);
        }
        backspace_n(last_out_len);
        type_and_track(cand);
        return;
    }

    size_t      buf_len  = strlen(magic_buf);
    const char *best     = NULL;
    size_t      best_len = 0;
    for (const char *r = magic_rules; pgm_read_byte(r); r = rule_end(r)) {
        size_t trig_len = strlen_P(r);
        if (trig_len > best_len && trig_len <= buf_len && strcmp_P(magic_buf + buf_len - trig_len, r) == 0) {
            best     = r;
            best_len = trig_len;
        }
    }

    if (best) {
        type_and_track(rule_candidate(best, 0));
        if (rule_candidate(best, 1)) {
            cycle_rule   = best;
            cycle_index  = 0;
            cycle_active = true;
        }
    } else {
        tap_code16(get_last_keycode()); // repeat key fallback
    }
}
