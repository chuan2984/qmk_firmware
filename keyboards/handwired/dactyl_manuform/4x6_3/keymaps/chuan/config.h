#pragma once

// The serial pin is defined on the root level, can only be set to 5 pins
#define USE_SERIAL
#define EE_HANDS

// two taps to toggle a layer on with TT
#define TAPPING_TOGGLE 2
#define ONESHOT_TAP_TOGGLE 3

#define TAPPING_TERM 180
#define TAPPING_TERM_PER_KEY
#define QUICK_TAP_TERM 0

// Left-hand home row mods
#define GUI_A LGUI_T(KC_A)
#define ALT_S LALT_T(KC_S)
#define SFT_D LSFT_T(KC_D)
#define CTL_F LCTL_T(KC_F)

// Right-hand home row mods
#define CTL_J RCTL_T(KC_J)
#define SFT_K RSFT_T(KC_K)
#define ALT_L LALT_T(KC_L)
#define GUI_SCLN RGUI_T(KC_SCLN)

// Vim related, has to be defined here
#define BETTER_VISUAL_MODE
#define VIM_I_TEXT_OBJECTS
#define VIM_A_TEXT_OBJECTS
#define VIM_G_MOTIONS
#define VIM_COLON_CMDS
#define VIM_PASTE_BEFORE
#define VIM_REPLACE
#define VIM_DOT_REPEAT
#define VIM_W_BEGINNING_OF_WORD
// #define VIM_NUMBERED_JUMPS
#define ONESHOT_VIM
#define VIM_FOR_MAC

#define COMBO_TERM_PER_COMBO

#define RGBLIGHT_MAX_LAYERS 9

// Passive piezo between C6 (Pro Micro pin 5) and GND
#define AUDIO_PIN C6
// Extra length for the last note of "on" style cues, 64 = ~500ms at the default tempo of 120
#define SOUND_TAIL 64
// Mute toggle (leader t a) uses the same on/off cues as everything else
#define AUDIO_ON_SONG SONG(E__NOTE(_C6), MUSICAL_NOTE(_G6, 8 + SOUND_TAIL))
#define AUDIO_OFF_SONG SONG(E__NOTE(_G6), E__NOTE(_C6))
// Saves space, we only use audio for our own sound cues
#define NO_MUSIC_MODE

// No physical locking caps lock switch, saves space
#undef LOCKING_SUPPORT_ENABLE
#undef LOCKING_RESYNC_ENABLE
