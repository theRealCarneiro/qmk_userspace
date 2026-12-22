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

#undef PRODUCT
#define PRODUCT "Carneiro's Hacked 5075"

// Add delay to key release so that games can register LT
#define TAP_CODE_DELAY 20

// The knob must not wait between steps: the firmware does not read the knob
// while it waits, and on this board that dropped most steps of fast turns
// (measured: 5 ms still lost about half). The host-side volume script
// serialises the steps instead.
#define ENCODER_MAP_KEY_DELAY 0

// Shorter wait per matrix column (QMK default 30 us x 15 columns): the main
// loop runs about twice as often, so keys are scanned faster. Same power use:
// the loop never sleeps anyway, it just busy-waits less.
#define MATRIX_IO_DELAY 5

// Battery colours, for the middle LED (on battery) and the HS_BATQ bar:
// yellow below 20 %, red below 15 %, blinking red below 10 %.
#undef HS_BAT_LED_YELLOW_BELOW
#define HS_BAT_LED_YELLOW_BELOW 20
#undef HS_BAT_LED_RED_BELOW
#define HS_BAT_LED_RED_BELOW 15
#undef HS_BAT_LED_BLINK_BELOW
#define HS_BAT_LED_BLINK_BELOW 10

// Mode colours (middle LED and device keys): 2.4G in the userspace orange,
// BT white; USB keeps the board's green.
// 255, 39, 2 = hsv_to_rgb(RGB_MATRIX_DEFAULT_HUE 6, RGB_MATRIX_DEFAULT_SAT 252, 255).
#define CARNEIRO_ORANGE 255, 39, 2
#undef HS_LBACK_COLOR_2G4
#define HS_LBACK_COLOR_2G4 CARNEIRO_ORANGE
#undef HS_PAIR_COLOR_2G4
#define HS_PAIR_COLOR_2G4 CARNEIRO_ORANGE
#undef HS_LBACK_COLOR_BT1
#define HS_LBACK_COLOR_BT1 RGB_WHITE
#undef HS_LBACK_COLOR_BT2
#define HS_LBACK_COLOR_BT2 RGB_WHITE
#undef HS_LBACK_COLOR_BT3
#define HS_LBACK_COLOR_BT3 RGB_WHITE
#undef HS_PAIR_COLOR_BT1
#define HS_PAIR_COLOR_BT1 RGB_WHITE
#undef HS_PAIR_COLOR_BT2
#define HS_PAIR_COLOR_BT2 RGB_WHITE
#undef HS_PAIR_COLOR_BT3
#define HS_PAIR_COLOR_BT3 RGB_WHITE

#define TAPPING_TERM 130
#define BOTH_SHIFTS_TURNS_ON_CAPS_WORD


#ifdef RGB_MATRIX_ENABLE

// #   define ENABLE_RGB_MATRIX_RGBR_PLAY

#    define CUSTOM_RGB_MATRIX
#    define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_CUSTOM_SOLID_OFF
#    define RGB_MATRIX_DEFAULT_HUE 6
#    define RGB_MATRIX_DEFAULT_SAT 252
#    define RGB_MATRIX_DEFAULT_VAL RGB_MATRIX_MAXIMUM_BRIGHTNESS
// #    define RGB_MATRIX_DEFAULT_IDLE_ANIMATION RGB_MATRIX_PIXEL_FRACTAL
// #    define RGB_MATRIX_IDLE_TIMEOUT 10000

#    define LAYER_INDICATOR_MIN_LAYER 2
#    define LEFT_CAPS_WORD_RGB_INDEX 59
#    define RIGHT_CAPS_WORD_RGB_INDEX 71
#    define CAPS_LOCK_RGB_INDEX 44

#endif
