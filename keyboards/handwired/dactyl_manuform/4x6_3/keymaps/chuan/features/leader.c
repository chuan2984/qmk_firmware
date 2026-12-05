#include "features/leader.h"
#include "quantum.h"
#include "layers.h"
#include "sounds.h"

// https://github.com/andrewjrae/kyria-keymap#userspace-leader-sequences
void *leader_toggles_func(uint16_t keycode) {
    switch (keycode) {
        case KC_N:
            layer_invert(_NUMBER);
            play_sound(layer_state_is(_NUMBER) ? SND_NUMBER_ON : SND_NUMBER_OFF);
            return NULL;
        case KC_S:
            layer_invert(_SYMBOL);
            play_sound(layer_state_is(_SYMBOL) ? SND_SYMBOL_ON : SND_SYMBOL_OFF);
            return NULL;
#ifdef AUDIO_ENABLE
        case KC_A:
            // plays its own on/off sound
            audio_toggle();
            return NULL;
#endif
        case KC_G:
            // sound comes from layer_state_set_user
            layer_invert(_GAMING);
            return NULL;
        default:
            play_sound(SND_LEADER_FAIL);
            return NULL;
    }
}

void *leader_start_func(uint16_t keycode) {
    switch (keycode) {
        case KC_T:
            return leader_toggles_func;
        default:
            play_sound(SND_LEADER_FAIL);
            return NULL;
    }
}
