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

#include <stdint.h>
#include "config.h"
#include "theRealCarneiro.h"
#include "rgb_matrix_stuff.h"
#include "keyrecords/custom_keycodes.h"
#include "rgb_matrix.h"

// Idle animation, only used while on cable.
#ifndef RGB_MATRIX_IDLE_TIMEOUT
#    define RGB_MATRIX_IDLE_TIMEOUT 10000
#endif
#ifndef RGB_MATRIX_DEFAULT_IDLE_ANIMATION
#    define RGB_MATRIX_DEFAULT_IDLE_ANIMATION RGB_MATRIX_PIXEL_FRACTAL
#endif

#define IS_IDLE_TIMEOUT(idle_time) (timer_elapsed32(idle_time) >= RGB_MATRIX_IDLE_TIMEOUT)

// Power source. Keyboards with a battery override this in their keymap;
// everything else is always treated as running on cable.
__attribute__((weak)) bool rgb_on_battery(void) {
    return false;
}

static bool    theme_on_battery = false;
static bool    idle_anim_active = false;
static uint8_t idle_prev_mode;

static void idle_anim_stop(void) {
    if (idle_anim_active) {
        idle_anim_active = false;
        rgb_matrix_mode_noeeprom(idle_prev_mode);
    }
}

// Per power source themes, applied at boot and whenever the source changes.
// Nothing is written to EEPROM, so manual changes (RM_* keys) last until the
// next change of power source.
//   cable:   solid colour, default hue/sat, full brightness, idle animation
//   battery: all keys off (only indicators), no idle animation
static void rgb_theme_apply(bool on_battery) {
    idle_anim_active = false;
    if (on_battery) {
#ifdef RGB_MATRIX_CUSTOM_USER
        rgb_matrix_mode_noeeprom(RGB_MATRIX_CUSTOM_SOLID_OFF);
#else
        rgb_matrix_sethsv_noeeprom(rgb_matrix_get_hue(), rgb_matrix_get_sat(), 0);
#endif
    } else {
        rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
        rgb_matrix_sethsv_noeeprom(RGB_MATRIX_DEFAULT_HUE, RGB_MATRIX_DEFAULT_SAT, RGB_MATRIX_MAXIMUM_BRIGHTNESS);
    }
    idle_time = timer_read32();
}

void keyboard_post_init_rgb_matrix(void) {
    user_config.rgb_matrix_idle           = true;
    user_config.rgb_matrix_idle_animation = RGB_MATRIX_DEFAULT_IDLE_ANIMATION;

    theme_on_battery = rgb_on_battery();
    rgb_theme_apply(theme_on_battery);
}

// void shutdown_rgb_matrix(bool jump_to_bootloader) {
//     if (jump_to_bootloader) {
//         void rgb_matrix_update_pwm_buffers(void);
//         rgb_matrix_set_color_all(0, 0, 0);
//         rgb_matrix_update_pwm_buffers();
//     }
// }

void housekeeping_task_rgb_matrix(void) {
    static uint32_t last_time   = 0;
    static uint32_t change_time = 0;
    static bool     changing    = false;

    // only check every 100ms
    if (timer_elapsed32(last_time) < 100) {
        return;
    }
    last_time = timer_read32();

    // Switch theme once the new power source has been stable for 500 ms,
    // so a glitch on the cable-detect pin does not flip it.
    bool on_battery = rgb_on_battery();
    if (on_battery != theme_on_battery) {
        if (!changing) {
            changing    = true;
            change_time = timer_read32();
        } else if (timer_elapsed32(change_time) >= 500) {
            changing         = false;
            theme_on_battery = on_battery;
            rgb_theme_apply(on_battery);
        }
    } else {
        changing = false;
    }

    if (!theme_on_battery && user_config.rgb_matrix_idle) {
        handle_idle_anim();
    } else {
        idle_anim_stop();
    }
}

bool process_record_rgb_matrix(uint16_t keycode, keyrecord_t *record) {
    // Leave the idle animation before the key is handled, so RM_* keys act
    // on the real mode instead of the idle one.
    if (record->event.pressed) {
        idle_anim_stop();
    }

    switch (keycode) {
        case RGB_IDLE_TOGGLE:           // RGB_IDT
            if (record->event.pressed) {
                user_config.rgb_matrix_idle = !user_config.rgb_matrix_idle;
            }
            break;

        case RGB_IDLE_SET_ANIMATION:    // RGB_ISA
            if (record->event.pressed) {
                user_config.rgb_matrix_idle_animation = rgb_matrix_get_mode();
            }
            break;

        case RGB_INDICATOR_TOGGLE:      // RGB_ITG
            if (record->event.pressed) {
                user_config.rgb_matrix_custom_indicator = !user_config.rgb_matrix_custom_indicator;
            }
            break;

        case RGB_LAYER_INDICATOR_NEXT: // RGB_LIN
            if (record->event.pressed) {
                user_config.layer_indicator_mode += 1;
                if (user_config.layer_indicator_mode > 4) {
                    user_config.layer_indicator_mode = 0;
                }
            }

            break;
        case RGB_LAYER_INDICATOR_PREV: // RGB_LIP
            if (record->event.pressed) {
                user_config.layer_indicator_mode -= 1;
                if (user_config.layer_indicator_mode < 0) {
                    user_config.layer_indicator_mode = 4;
                }
            }
            break;

        case RGB_CAPS_INDICATOR_NEXT: // RGB_CIN
            if (record->event.pressed) {
                user_config.caps_indicator_mode += 1;
                if (user_config.caps_indicator_mode > 3) {
                    user_config.caps_indicator_mode = 0;
                }
            }
            break;

        case RGB_CAPS_INDICATOR_PREV: // RGB_CIP
            if (record->event.pressed) {
                user_config.caps_indicator_mode -= 1;
                if (user_config.caps_indicator_mode < 0) {
                    user_config.caps_indicator_mode = 3;
                }
            }
            break;

        default:
            return true;
    }

    // eeconfig_update_user(user_config.raw);
    return true;
}

void handle_idle_anim(void) {
    if (IS_IDLE_TIMEOUT(idle_time)) {
        if (!idle_anim_active) {
            idle_anim_active = true;
            idle_prev_mode   = rgb_matrix_get_mode();
            rgb_matrix_mode_noeeprom(user_config.rgb_matrix_idle_animation);
        }
    } else {
        idle_anim_stop();
    }
}
