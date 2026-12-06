#include "quantum.h"
#include "sounds.h"

#ifdef AUDIO_ENABLE

// Songs live in RAM (8 bytes per note), keep them short.
// Small shared vocabulary, the lights tell which mode:
//   rise = on, fall = off, item get = waiting, low = error, blip = word mode, zelda = gaming / full vim
static float on_song[][2]         = SONG(E__NOTE(_C6), MUSICAL_NOTE(_G6, 8 + SOUND_TAIL));
static float off_song[][2]        = SONG(E__NOTE(_G6), E__NOTE(_C6));
// Zelda "item get" style rise, waiting for the next key
static float waiting_song[][2]    = SONG(S__NOTE(_A5), S__NOTE(_AS5), S__NOTE(_B5), E__NOTE(_C6));
static float error_song[][2]      = SONG(E__NOTE(_C4), Q__NOTE(_B3));
static float word_blip_song[][2]  = SONG(E__NOTE(_E6));
// Opening of Zelda's lullaby
static float lullaby_song[][2]    = SONG(Q__NOTE(_B5), E__NOTE(_D6), MUSICAL_NOTE(_A5, 16 + SOUND_TAIL));
// Zelda "puzzle solved"
static float gaming_on_song[][2]  = SONG(S__NOTE(_G6), S__NOTE(_FS6), S__NOTE(_DS6), S__NOTE(_A5),
                                         S__NOTE(_GS5), S__NOTE(_E6), S__NOTE(_GS6), MUSICAL_NOTE(_C7, 16 + SOUND_TAIL));
static float gaming_off_song[][2] = SONG(S__NOTE(_C7), S__NOTE(_GS6), S__NOTE(_E6), Q__NOTE(_GS5));

void play_sound(enum sound sound) {
    switch (sound) {
        case SND_GAMING_ON:
            PLAY_SONG(gaming_on_song);
            break;
        case SND_GAMING_OFF:
            PLAY_SONG(gaming_off_song);
            break;
        case SND_VIM_ON:
            PLAY_SONG(lullaby_song);
            break;
        case SND_LEADER_START:
        case SND_ONESHOT_VIM_ON:
            PLAY_SONG(waiting_song);
            break;
        case SND_LEADER_FAIL:
            PLAY_SONG(error_song);
            break;
        case SND_NUM_WORD_ON:
        case SND_CAPS_WORD_ON:
            PLAY_SONG(word_blip_song);
            break;
        case SND_GAMING_FN_ON:
        case SND_NUMBER_ON:
        case SND_SYMBOL_ON:
            PLAY_SONG(on_song);
            break;
        case SND_GAMING_FN_OFF:
        case SND_NUMBER_OFF:
        case SND_SYMBOL_OFF:
        case SND_ONESHOT_VIM_OFF:
        case SND_VIM_OFF:
        case SND_NUM_WORD_OFF:
        case SND_CAPS_WORD_OFF:
            PLAY_SONG(off_song);
            break;
    }
}

#else

void play_sound(enum sound sound) {}

#endif
