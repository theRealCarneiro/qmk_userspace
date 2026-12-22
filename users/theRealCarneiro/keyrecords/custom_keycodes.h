/* Copyright 2024 Gabriel Carneiro @theRealCarneiro
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

//#include "quantum.h"
#include QMK_KEYBOARD_H
#include "action.h"
#include "version.h"

//#ifdef TAP_DANCE_ENABLE
//#include "tap_dance.h"
//#endif

enum userspace_custom_keycodes {

    // Macros
    SELECT_WORD = SAFE_RANGE,
    SELECT_LINE,
    WORD_FORWARD,
    WORD_BACKWARDS,

    // RGB
    RGB_IDLE_TOGGLE,
    RGB_IDLE_SET_ANIMATION,
    RGB_INDICATOR_TOGGLE,
    RGB_LAYER_INDICATOR_NEXT,
    RGB_LAYER_INDICATOR_PREV,
    RGB_CAPS_INDICATOR_NEXT,
    RGB_CAPS_INDICATOR_PREV,

    // Vim-like editing on the RAISE layer (keyrecords/vim.c)
    VIM_DELETE,     // d: operator, Ctrl: PgDn
    VIM_CHANGE,     // c: operator
    VIM_YANK,       // y: operator
    VIM_UNDO,       // u: undo, Ctrl: PgUp
    VIM_REDO,       // r
    VIM_PASTE,      // p
    VIM_OPEN,       // o / Shift: O
    VIM_X,          // x / Shift: X
    VIM_GOTO,       // g / Shift: G
    VIM_VISUAL,     // v (word) / Shift: V (line)
    VIM_NEXT,       // n / Shift: N


    //  Aliases
    SELWORD = SELECT_WORD,
    SELLINE = SELECT_LINE,
    WORDFOR = WORD_FORWARD,
    WORDBAC = WORD_BACKWARDS,

    RGB_IDT = RGB_IDLE_TOGGLE,
    RGB_ISA = RGB_IDLE_SET_ANIMATION,
    RGB_ITG = RGB_INDICATOR_TOGGLE,
    RGB_LIN = RGB_LAYER_INDICATOR_NEXT,
    RGB_LIP = RGB_LAYER_INDICATOR_PREV,
    RGB_CIN = RGB_CAPS_INDICATOR_NEXT,
    RGB_CIP = RGB_CAPS_INDICATOR_PREV,

};

#ifdef TAP_DANCE_ENABLE

enum tap_dance_index {
    TD_QUANTUM,
    TD_POWER,
    TAP_DANCE_MAX
};

#    define TD_QT   TD(TD_QUANTUM)
#    define TD_PWR  TD(TD_POWER)

#endif // TAP_DANCE_ENABLE

// clang-format off

// Layer
#define LOWER       MO(_LOWER)
#define RAISE       MO(_RAISE)
#define ADJUST      MO(_ADJUST)
#define GAME        MO(_GAME)
#define TG_GAME     TG(_GAME)

// Layer tap
#define LOWER_ESC   LT(_LOWER, KC_ESC)
#define RAISE_ESC   LT(_RAISE, KC_ESC)
#define ADJUST_ESC  LT(_ADJUST, KC_ESC)

// Aliases
#define LWR_ESC     LOWER_ESC
#define RSE_ESC     RAISE_ESC
#define ADJ_ESC     ADJUST_ESC

#define LWR_RET     LOWER_RET
#define RSE_RET     RAISE_RET
#define ADJ_RET     ADJUST_RET

// clang-format on
