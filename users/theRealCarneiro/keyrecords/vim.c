/* Copyright 2026 Gabriel Carneiro @theRealCarneiro
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "vim.h"
#include "theRealCarneiro.h"

static uint16_t vim_op = KC_NO; // pending operator: VIM_DELETE/CHANGE/YANK

// Keys that move the cursor; with an operator pending they are sent with
// Shift to select the text the operator acts on.
static bool is_motion(uint16_t keycode) {
    switch (keycode) {
        case KC_LEFT:
        case KC_RGHT:
        case KC_UP:
        case KC_DOWN:
        case KC_HOME:
        case KC_END:
        case KC_PGUP:
        case KC_PGDN:
        case C(KC_LEFT):
        case C(KC_RGHT):
        case VIM_GOTO:
            return true;
        default:
            return false;
    }
}

// Send a key ignoring the Shift/Ctrl the user is holding (used where the
// held modifier only picks the variant, e.g. Shift+x = X).
static void tap_clean(uint16_t keycode) {
    uint8_t mods = get_mods();
    del_mods(MOD_MASK_SHIFT | MOD_MASK_CTRL);
    send_keyboard_report();
    tap_code16(keycode);
    set_mods(mods);
    send_keyboard_report();
}

static void apply_op(uint16_t op) {
    switch (op) {
        case VIM_DELETE:
        case VIM_CHANGE:
            tap_clean(C(KC_X));
            break;
        case VIM_YANK:
            tap_clean(C(KC_C));
            tap_clean(KC_LEFT); // drop the selection, cursor at its start
            break;
    }
}

static void select_line(bool with_newline) {
    tap_clean(KC_HOME);
    tap_clean(with_newline ? S(KC_DOWN) : S(KC_END));
}

bool process_record_vim(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        return true;
    }

    bool shift = get_mods() & MOD_MASK_SHIFT;
    bool ctrl  = get_mods() & MOD_MASK_CTRL;

    // An operator is waiting for its motion.
    if (vim_op != KC_NO) {
        uint16_t op = vim_op;
        vim_op      = KC_NO;

        if (keycode == op) { // dd / cc / yy: whole line
            select_line(op != VIM_CHANGE);
            apply_op(op);
            return false;
        }
        if (is_motion(keycode)) {
            uint16_t motion = keycode == VIM_GOTO ? C(KC_HOME) : keycode;
            tap_clean(S(motion));
            apply_op(op);
            return false;
        }
        // Anything else cancels the operator and is handled normally.
    }

    switch (keycode) {
        case VIM_DELETE:
            if (ctrl) {
                tap_clean(KC_PGDN); // Ctrl-d
            } else {
                vim_op = keycode;
            }
            return false;
        case VIM_CHANGE:
        case VIM_YANK:
            vim_op = keycode;
            return false;

        case VIM_UNDO:
            tap_clean(ctrl ? KC_PGUP : C(KC_Z)); // Ctrl-u / u
            return false;
        case VIM_REDO:
            tap_clean(C(S(KC_Z)));
            return false;
        case VIM_PASTE:
            tap_clean(C(KC_V));
            return false;

        case VIM_OPEN:
            if (shift) { // O
                tap_clean(KC_HOME);
                tap_clean(KC_ENT);
                tap_clean(KC_UP);
            } else { // o
                tap_clean(KC_END);
                tap_clean(KC_ENT);
            }
            return false;
        case VIM_X:
            tap_clean(shift ? KC_BSPC : KC_DEL);
            return false;
        case VIM_GOTO:
            tap_clean(shift ? C(KC_END) : C(KC_HOME)); // G / gg
            return false;
        case VIM_VISUAL:
            if (shift) { // V: line
                select_line(false);
            } else { // v: word under the cursor
                tap_clean(C(KC_RGHT));
                tap_clean(C(S(KC_LEFT)));
            }
            return false;
        case VIM_NEXT:
            tap_clean(shift ? S(KC_F3) : KC_F3);
            return false;
    }

    return true;
}

// Releasing RAISE drops a pending operator, so it never fires later.
void vim_layer_state(layer_state_t state) {
    if (!layer_state_cmp(state, _RAISE)) {
        vim_op = KC_NO;
    }
}
