#include "vim_mode.h"
#include "qmk-vim/src/vim.h"
#include "layers.h"
#include "keycodes.h"
#include "quantum.h"
#include "sounds.h"

static uint8_t current_vim_layer = _NULL;

static void set_rgb_layer(uint8_t layer) {
    if (layer == current_vim_layer) return;

    rgblight_set_layer_state(_VIM_INSERT, false);
    rgblight_set_layer_state(_VIM_NORM, false);
    rgblight_set_layer_state(_VIM_VISUAL, false);
    rgblight_set_layer_state(_VIM_VISUAL_LINE, false);

    if (layer != _NULL) {
        rgblight_set_layer_state(layer, true);
    }
    current_vim_layer = layer;
}

// TODO: fix while vim-mode is on, the other layer lights dont come thru
void set_vim_rgb_layer(uint8_t layer) {
    if (!vim_mode_enabled()) {
        set_rgb_layer(layer);
    }
}

static bool vim_was_on = false;
static bool vim_is_oneshot = false;

// qmk-vim can turn itself off without telling us, so clear the lights and play the off sound when it does
void sync_vim_state(void) {
    bool on = vim_mode_enabled();
    if (!on) {
        set_rgb_layer(_NULL);
    }
    if (vim_was_on && !on) {
        play_sound(vim_is_oneshot ? SND_ONESHOT_VIM_OFF : SND_VIM_OFF);
    }
    vim_was_on = on;
}

static uint16_t vim_timer;

// Tap: oneshot vim, hold: full vim, either one turns vim off if it is already on
void process_vim_activation(const keyrecord_t *record) {
    if (record->event.pressed) {
        vim_timer = timer_read();
        return;
    }

    if (vim_mode_enabled()) {
        // also clears the oneshot flag, so a later full vim isn't ended like a oneshot
        stop_oneshot_vim();
    } else if (timer_elapsed(vim_timer) < get_tapping_term(VIM, (keyrecord_t *)record)) {
        vim_is_oneshot = true;
        start_oneshot_vim();
        play_sound(SND_ONESHOT_VIM_ON);
    } else {
        vim_is_oneshot = false;
        enable_vim_mode();
        play_sound(SND_VIM_ON);
    }
    sync_vim_state();
}

void insert_mode_user(void) {
    set_rgb_layer(_VIM_INSERT);
}

void normal_mode_user(void) {
    set_rgb_layer(_VIM_NORM);
}

void visual_mode_user(void) {
    set_rgb_layer(_VIM_VISUAL);
}

void visual_line_mode_user(void) {
    set_rgb_layer(_VIM_VISUAL_LINE);
}
