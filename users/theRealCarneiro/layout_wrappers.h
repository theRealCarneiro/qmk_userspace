// Copyright 2020 Christopher Courtney, aka Drashna Jael're  (@drashna) <drashna@live.com>
// Copyright 2020 @jola5
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
#include "theRealCarneiro.h"

// Wireless device keycodes only exist on boards using linker/wireless (5075b).
// Map them to KC_NO elsewhere so these shared wrappers build on wired boards.
#ifndef WIRELESS_ENABLE
#    define KC_BT1 KC_NO
#    define KC_BT2 KC_NO
#    define KC_BT3 KC_NO
#    define KC_2G4 KC_NO
#    define KC_USB KC_NO
#    define HS_BATQ KC_NO
#endif

// clang-format off
#define       _____________FUNC_1_____________          KC_F1,   KC_F2,   KC_F3,   KC_F4
#define       _____________FUNC_2_____________          KC_F5,   KC_F6,   KC_F7,   KC_F8
#define       _____________FUNC_3_____________          KC_F9,   KC_F10,  KC_F11,  KC_F12

#define       ___________MEDIA_KEYS___________          KC_MPLY, KC_MSTP, KC_MNXT, KC_MPRV
#define       __________DESKTOP_KEYS__________          KC_MAIL, KC_CALC, KC_MYCM, KC_MSEL
#define       ____________BLANK_F_____________          KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS

#define ___________________BLANK___________________     _______, _______, _______, _______, _______
#define __________________BLANK_R0_________________     _______, _______, _______, _______, _______, _______, _______
#define __________________BLANK_R1_________________     _______, _______, _______, _______, _______, _______, _______, _______
#define __________________BLANK_R2_________________     _______, _______, _______, _______, _______, _______

#define ________________NUMBER_LEFT________________     KC_1,    KC_2,    KC_3,    KC_4,    KC_5
#define ________________NUMBER_RIGHT_______________     KC_6,    KC_7,    KC_8,    KC_9,    KC_0
#define _________________FUNC_LEFT_________________     KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5
#define _________________FUNC_RIGHT________________     KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10


// KC_BT1,   KC_BT2,   KC_BT3,   KC_2G4,   KC_USB,

#define _________________LOWER_L0__________________     ___________________BLANK___________________
#define _________________LOWER_L1__________________     KC_SLSH, KC_QUES, KC_BT1,  KC_BT2,  KC_BT3
#define _________________LOWER_L2__________________     _______, _______, _______, _______, _______
#define _________________LOWER_L3__________________     _______, _______, KC_CALC, _______, HS_BATQ

#define _________________LOWER_R0__________________     __________________BLANK_R0_________________
#define _________________LOWER_R1__________________     KC_2G4,  KC_USB,  _______, _______, _______, _______, _______, _______
#define _________________LOWER_R2__________________     _______, _______, _______, _______, _______, _______
#define _________________LOWER_R3__________________     _______, KC_MAIL, _______, _______, _______


// RAISE = vim-like editing while held (keyrecords/vim.c). Shift + motion
// selects (visual); d/c/y take a motion or themselves (dd, cc, yy).
//   1 2 3 4($) 5           6(^) 7 8 9 0 - =
//   q w e r t              y u i o p [ ] \           .
//   a s d f g              h j k l ; '
//   z x c v b              n m , . /
#define _________________RAISE_L0__________________     _______, _______, _______, KC_END,  _______
#define _________________RAISE_L1__________________     _______, C(KC_RGHT), C(KC_RGHT), VIM_REDO, _______
#define _________________RAISE_L2__________________     _______, _______, VIM_DELETE, _______, VIM_GOTO
#define _________________RAISE_L3__________________     _______, VIM_X,   VIM_CHANGE, VIM_VISUAL, C(KC_LEFT)

#define _________________RAISE_R0__________________     KC_HOME, _______, _______, _______, KC_HOME, _______, _______
#define _________________RAISE_R1__________________     VIM_YANK, VIM_UNDO, _______, VIM_OPEN, VIM_PASTE, _______, _______, _______
#define _________________RAISE_R2__________________     KC_LEFT, KC_DOWN, KC_UP,   KC_RIGHT,_______, _______
#define _________________RAISE_R3__________________     VIM_NEXT, _______, _______, _______, C(KC_F)


#define _________________ADJUST_L0_________________     ___________________BLANK___________________
#define _________________ADJUST_L1_________________     _______, _______, _______, _______, RGB_IDT
#define _________________ADJUST_L2_________________     _______, RGB_ISA, _______, _______, _______
#define _________________ADJUST_L3_________________     RM_SATD, RM_SATU, RGB_CIN, _______, _______

#define _________________ADJUST_R0_________________     __________________BLANK_R0_________________
#define _________________ADJUST_R1_________________     _______, _______,  RGB_ITG, _______, _______, _______, _______, _______
#define _________________ADJUST_R2_________________     RM_SPDD, RM_PREV, RM_NEXT, RM_SPDU, _______, _______
#define _________________ADJUST_R3_________________     RGB_LIN, _______,  RM_HUED, RM_HUEU, _______

// clang-format on
