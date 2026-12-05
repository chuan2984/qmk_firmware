#include "quantum.h"
#include "layers.h"
#include "num_word.h"
#include "keycodes.h"
#include "sounds.h"

static uint16_t num_word_timer;
static bool     _num_word_enabled = false;
// Set when another key is pressed while NUM_WORD is held, so the hold is not mistaken for a tap
static bool     other_key_pressed = false;
// Set when a press turned NUM_WORD off, so the matching release does nothing
static bool     ignore_release = false;

bool num_word_enabled(void) {
    return _num_word_enabled;
}

void enable_num_word(void) {
    _num_word_enabled = true;
    layer_on(_NUMBER);
}

void disable_num_word(void) {
    _num_word_enabled = false;
    play_sound(SND_NUM_WORD_OFF);
    layer_off(_NUMBER);
}

void process_num_word_activation(const keyrecord_t *record) {
    if (record->event.pressed) {
        if (_num_word_enabled) {
            // Tapping again turns NUMWORD off
            disable_num_word();
            ignore_release = true;
            return;
        }
        layer_on(_NUMBER);
        num_word_timer    = timer_read();
        other_key_pressed = false;
    } else {
        if (ignore_release) {
            ignore_release = false;
            return;
        }
        if (!other_key_pressed &&
            timer_elapsed(num_word_timer) < get_tapping_term(NUM_WORD, (keyrecord_t *)record)) {
            // Tapping enables NUMWORD
            _num_word_enabled = true;
            play_sound(SND_NUM_WORD_ON);
        } else {
            // Holding turns off NUM when released
            layer_off(_NUMBER);
        }
    }
}

bool process_num_word(uint16_t keycode, const keyrecord_t *record) {
    if (keycode == NUM_WORD) return true;
    if (record->event.pressed) other_key_pressed = true;

    if (!_num_word_enabled) return true;

    // Something else (e.g. releasing LT(_NUMBER, ...)) turned the layer off, resync
    if (!layer_state_is(_NUMBER)) {
        _num_word_enabled = false;
        play_sound(SND_NUM_WORD_OFF);
        return true;
    }

    switch (keycode) {
        case QK_MOD_TAP ... QK_MOD_TAP_MAX:
        case QK_LAYER_TAP ... QK_LAYER_TAP_MAX:
        case QK_TAP_DANCE ... QK_TAP_DANCE_MAX:
            // ignore holding behavior
            if (record->tap.count == 0) return true;
            // skip the mods, and applies the content
            keycode = keycode & 0xFF;
    }
    switch (keycode) {
        case KC_0:
        case KC_1:
        case KC_2:
        case KC_3:
        case KC_4:
        case KC_5:
        case KC_6:
        case KC_7:
        case KC_8:
        case KC_9:
        case KC_PERC:
        case KC_COMM:
        case KC_DOT:
        case KC_SLSH:
        case KC_MINS:
        case KC_ASTR:
        case KC_PLUS:
        case KC_COLN:
        case KC_EQL:
        case KC_UNDS:
        case KC_BSPC:
        case KC_X:
        case QK_REP:
        case QK_AREP:
        case KC_ENT:
            // Don't disable for above keycodes
            break;
        default:
            if (record->event.pressed) {
                disable_num_word();
            }
    }
    return true;
}
