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

#include "keycodes.h"
#include "keyrecords/custom_keycodes.h"
#include "rgb_record/rgb_record.h"
#include "theRealCarneiro.h"
#include "rgb_record/rgb_record.h"
#include QMK_KEYBOARD_H

#define LAYOUT_wrapper(...) LAYOUT(__VA_ARGS__)

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [_BASE] = LAYOUT(
        KC_ESC,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_DEL,           KC_MUTE,
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC,          KC_HOME,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_BSLS,          KC_PGUP,
        RSE_ESC, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,          KC_ENT,           KC_PGDN,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,                   KC_RSFT, KC_UP,   KC_END,
        KC_LCTL, KC_LALT, KC_LGUI,                     KC_SPC,                  LOWER,   KC_RALT, KC_RCTL,                   KC_LEFT, KC_DOWN, KC_RGHT
    ),

    [_STOCK] = LAYOUT(
        ADJ_ESC, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_DEL,           KC_MUTE,
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC,          KC_HOME,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_BSLS,          KC_PGUP,
        KC_CAPS, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,          KC_ENT,           KC_PGDN,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,                   KC_RSFT, KC_UP,   KC_END,
        KC_LCTL, KC_LALT, KC_LGUI,                   KC_SPC,                    LOWER,   KC_RALT, KC_RCTL,                   KC_LEFT, KC_DOWN, KC_RGHT
    ),


    [_LOWER] = LAYOUT_wrapper(
        _______, __________DESKTOP_KEYS__________, ___________MEDIA_KEYS___________, ____________BLANK_F_____________, _______,           KC_F15,
        _______,       _________________LOWER_L0__________________, _________________LOWER_R0__________________,       _______,          _______,
        _______,       _________________LOWER_L1__________________, _________________LOWER_R1__________________,       _______,          _______,
        KC_CAPS,       _________________LOWER_L2__________________, _________________LOWER_R2__________________,                         _______,
        _______,       _________________LOWER_L3__________________, _________________LOWER_R3__________________,       _______, _______, _______,
        _______, _______, _______,                              RAISE,                _______, _______, _______,       _______, _______, _______
    ),

    [_RAISE] = LAYOUT_wrapper(
        _______, ____________BLANK_F_____________, ____________BLANK_F_____________, ____________BLANK_F_____________, _______,          _______,
        _______,     _________________RAISE_L0__________________, _________________RAISE_R0__________________,         _______,          _______,
        _______,     _________________RAISE_L1__________________, _________________RAISE_R1__________________,                           _______,
        _______,     _________________RAISE_L2__________________, _________________RAISE_R2__________________,         _______,         _______,
        _______,     _________________RAISE_L3__________________, _________________RAISE_R3__________________,         _______, _______, _______,
        _______, _______, _______,                             LOWER,               _______, _______, _______,         _______, _______, _______
    ),

    [_ADJUST] = LAYOUT_wrapper(
        QK_BOOT, ____________BLANK_F_____________, ____________BLANK_F_____________, ____________BLANK_F_____________, _______,           RM_TOGG,
        _______,     _________________ADJUST_L0_________________, _________________ADJUST_R0_________________,         _______,           _______,
        _______,     _________________ADJUST_L1_________________, _________________ADJUST_R1_________________,                            RM_SPDU,
        _______,     _________________ADJUST_L2_________________, _________________ADJUST_R2_________________,         RM_SATD,           RM_SPDD,
        _______,     _________________ADJUST_L3_________________, _________________ADJUST_R3_________________,         _______,  RM_VALU, _______,
        _______, _______, _______,                            _______,              _______, _______, _______,         RM_PREV, RM_VALD, RM_NEXT
    ),
};

	const uint16_t PROGMEM rgbrec_default_effects[RGBREC_CHANNEL_NUM][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
       HS_GREEN, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________,
       ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________,
       ________, ________, HS_GREEN, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________,
       ________, HS_GREEN, HS_GREEN, HS_GREEN, ________, ________, ________, ________, ________, ________, ________, ________,           ________, ________,
       ________,           ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, HS_GREEN, ________,
       ________, ________, ________,                     ________,                               ________, ________, ________, HS_GREEN, HS_GREEN, HS_GREEN),

    [1] = LAYOUT(
       ________, HS_RED,   HS_RED,   HS_RED,   ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________,
       ________, HS_RED,   HS_RED,   HS_RED,   HS_RED,   HS_RED,   ________, ________, ________, ________, ________, ________, ________, ________, ________,
       HS_RED,   HS_RED,   HS_RED,   HS_RED,   HS_RED,   ________, ________, ________, ________, ________, ________, ________, ________, ________, ________,
       ________, HS_RED,   HS_RED,   HS_RED,   ________, HS_RED,   ________, ________, ________, ________, ________, ________,           ________, ________,
       HS_RED,             ________, ________, ________, HS_RED,   ________, ________, ________, ________, ________, ________, ________, ________, ________,
       HS_RED,   ________, HS_RED,                       ________,                               ________, ________, ________, ________, ________, ________),

    [2] = LAYOUT(
       HS_BLUE,  ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________, ________,
       ________, HS_BLUE,  HS_BLUE,  HS_BLUE,  HS_BLUE,  HS_BLUE,  HS_BLUE,  HS_BLUE,  ________, ________, ________, ________, ________, ________, ________,
       ________, HS_BLUE,  HS_BLUE,  HS_BLUE,  HS_BLUE,  HS_BLUE,  ________, ________, ________, ________, ________, ________, ________, ________, ________,
       ________, HS_BLUE,  HS_BLUE,  HS_BLUE,  HS_BLUE,  HS_BLUE,  ________, ________, ________, ________, ________, ________,           ________, ________,
       ________,           ________, HS_BLUE,  HS_BLUE,  ________, ________, ________, ________, ________, ________, ________, ________, ________, ________,
       ________, ________, ________,                     ________,                               ________, ________, ________, ________, ________, ________),
};

// /*
#ifdef TAP_DANCE_ENABLE
// Provide tap_dance_actions definition in the keymap TU so keymap introspection can determine size
tap_dance_action_t tap_dance_actions[] = {
    [TD_QUANTUM] = ACTION_TAP_DANCE_FN(dance_clear_reset),
    [TD_POWER]   = ACTION_TAP_DANCE_FN(dance_power),
};
#endif
// */

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE]     =   { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [_STOCK]    =   { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [_LOWER]    =   { ENCODER_CCW_CW(KC_BRID, KC_BRIU) },
    [_RAISE]    =   { ENCODER_CCW_CW(KC_BRID, KC_BRIU) },
    [_ADJUST]   =   { ENCODER_CCW_CW(RM_VALD, RM_VALU) },
};
#endif // ENCODER_MAP_ENABLE

#ifdef COMBO_ENABLE
const uint16_t PROGMEM bootloader_combo[]     = {KC_F1, KC_F9, KC_F12, COMBO_END};
const uint16_t PROGMEM reset_eeprom_combo[]   = {KC_F2, KC_F9, KC_F12, COMBO_END};
const uint16_t PROGMEM reset_keyboard_combo[] = {KC_F3, KC_F9, KC_F12, COMBO_END};
const uint16_t PROGMEM make_flash_combo[]     = {KC_F4, KC_F9, KC_F12, COMBO_END};

combo_t key_combos[] = {
    COMBO(bootloader_combo, QK_BOOTLOADER),
    COMBO(reset_eeprom_combo, QK_CLEAR_EEPROM),
    COMBO(reset_keyboard_combo, QK_REBOOT),
    COMBO(make_flash_combo, QK_MAKE)
};
#endif // COMBO_ENABLE

// clang-format on

#ifdef DIP_SWITCH_ENABLE
bool dip_switch_update_user(uint8_t index, bool active) {
    if (index != 0) {
        return true;
    }

    layer_move(active * _STOCK);
    set_single_persistent_default_layer(active * _STOCK);
    return false;
}
#endif // DIP_SWITCH_ENABLE

// bool shutdown_keymap(bool jump_to_bootloader) {
//     if (jump_to_bootloader) {
//         writePin(LED_MAC_OS_PIN, 1);
//     }
//     return true;
// }


    // [_RAISE] = LAYOUT_wrapper(
        // _______, ____________BLANK_F_____________,    ____________BLANK_F_____________,    ____________BLANK_F_____________, _______,          _______,
        // _______, _________________RAISE_L0__________________, _________________RAISE_R0__________________, _______, _______, _______,          _______,
        // _______, _________________RAISE_L1__________________, _________________RAISE_R1__________________, _______, _______, _______,          _______,
        // _______, _________________RAISE_L2__________________, _________________RAISE_R2__________________,                   _______,          _______,
        // _______, _________________RAISE_L3__________________, _________________RAISE_R3__________________,                   _______, _______, _______,
        // _______, _______, _______,                   QK_LEAD,                            _______, _______, _______,          _______, _______, _______
    // ),

#ifdef HS_BAT_CABLE_PIN
// The cable-detect pin is high while the USB cable powers the board.
bool rgb_on_battery(void) {
    return !gpio_read_pin(HS_BAT_CABLE_PIN);
}
#endif
