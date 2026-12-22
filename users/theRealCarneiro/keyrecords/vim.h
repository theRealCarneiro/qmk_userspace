/* Copyright 2026 Gabriel Carneiro @theRealCarneiro
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once
#include QMK_KEYBOARD_H

// Vim-like editing while RAISE is held. Motions are plain keycodes in the
// layer (arrows, Ctrl+arrows, Home/End), so Shift + motion selects like a
// visual mode. d/c/y wait for a motion (or the same key again for the line).
bool process_record_vim(uint16_t keycode, keyrecord_t *record);
void vim_layer_state(layer_state_t state);
