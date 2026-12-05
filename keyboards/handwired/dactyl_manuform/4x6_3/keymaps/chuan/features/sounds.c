#include "quantum.h"
#include "sounds.h"

#ifdef AUDIO_ENABLE

// Songs live in RAM (8 bytes per note), keep them short

// Zelda "puzzle solved"
static float gaming_on_song[][2]       = SONG(S__NOTE(_G6), S__NOTE(_FS6), S__NOTE(_DS6), S__NOTE(_A5),
                                         S__NOTE(_GS5), S__NOTE(_E6), S__NOTE(_GS6), Q__NOTE(_C7));
static float gaming_off_song[][2]      = SONG(S__NOTE(_C7), S__NOTE(_GS6), S__NOTE(_E6), Q__NOTE(_GS5));
static float gaming_fn_on_song[][2]    = SONG(S__NOTE(_E6), E__NOTE(_A6));
static float gaming_fn_off_song[][2]   = SONG(S__NOTE(_A6), E__NOTE(_E6));
static float number_on_song[][2]       = SONG(S__NOTE(_D6), E__NOTE(_A6));
static float number_off_song[][2]      = SONG(S__NOTE(_A6), E__NOTE(_D6));
static float symbol_on_song[][2]       = SONG(S__NOTE(_F6), E__NOTE(_C7));
static float symbol_off_song[][2]      = SONG(S__NOTE(_C7), E__NOTE(_F6));
// Zelda "item get" style rise, waiting for the rest of the sequence
static float leader_start_song[][2]    = SONG(S__NOTE(_A5), S__NOTE(_AS5), S__NOTE(_B5), E__NOTE(_C6));
static float leader_fail_song[][2]     = SONG(E__NOTE(_C4), Q__NOTE(_B3));
static float oneshot_vim_on_song[][2]  = SONG(S__NOTE(_E6), S__NOTE(_F6), S__NOTE(_E6), S__NOTE(_F6));
static float oneshot_vim_off_song[][2] = SONG(E__NOTE(_C5));
// Opening of Zelda's lullaby
static float vim_on_song[][2]          = SONG(Q__NOTE(_B5), E__NOTE(_D6), Q__NOTE(_A5));
static float vim_off_song[][2]         = SONG(Q__NOTE(_A5), E__NOTE(_D6), Q__NOTE(_B5));
static float num_word_on_song[][2]     = SONG(S__NOTE(_C6), S__NOTE(_D6), S__NOTE(_E6));
static float num_word_off_song[][2]    = SONG(E__NOTE(_G5));
static float caps_word_on_song[][2]    = SONG(S__NOTE(_C6), E__NOTE(_C7));
static float caps_word_off_song[][2]   = SONG(S__NOTE(_C7), E__NOTE(_C6));

void play_sound(enum sound sound) {
    switch (sound) {
        case SND_GAMING_ON:       PLAY_SONG(gaming_on_song); break;
        case SND_GAMING_OFF:      PLAY_SONG(gaming_off_song); break;
        case SND_GAMING_FN_ON:    PLAY_SONG(gaming_fn_on_song); break;
        case SND_GAMING_FN_OFF:   PLAY_SONG(gaming_fn_off_song); break;
        case SND_NUMBER_ON:       PLAY_SONG(number_on_song); break;
        case SND_NUMBER_OFF:      PLAY_SONG(number_off_song); break;
        case SND_SYMBOL_ON:       PLAY_SONG(symbol_on_song); break;
        case SND_SYMBOL_OFF:      PLAY_SONG(symbol_off_song); break;
        case SND_LEADER_START:    PLAY_SONG(leader_start_song); break;
        case SND_LEADER_FAIL:     PLAY_SONG(leader_fail_song); break;
        case SND_ONESHOT_VIM_ON:  PLAY_SONG(oneshot_vim_on_song); break;
        case SND_ONESHOT_VIM_OFF: PLAY_SONG(oneshot_vim_off_song); break;
        case SND_VIM_ON:          PLAY_SONG(vim_on_song); break;
        case SND_VIM_OFF:         PLAY_SONG(vim_off_song); break;
        case SND_NUM_WORD_ON:     PLAY_SONG(num_word_on_song); break;
        case SND_NUM_WORD_OFF:    PLAY_SONG(num_word_off_song); break;
        case SND_CAPS_WORD_ON:    PLAY_SONG(caps_word_on_song); break;
        case SND_CAPS_WORD_OFF:   PLAY_SONG(caps_word_off_song); break;
    }
}

#else

void play_sound(enum sound sound) {}

#endif
