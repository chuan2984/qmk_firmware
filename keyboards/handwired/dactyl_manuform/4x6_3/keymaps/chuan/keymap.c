#include "keycodes.h"
#include "plugins/leader.h"
#include "quantum.h"
#include "features/rgb_layers.h"
#include "features/layers.h"
#include "features/keycodes.h"
#include "features/combos.h"
#include "features/vim_mode.h"
#include "features/num_word.h"
#include "features/leader.h"
#include "features/sounds.h"
#include QMK_KEYBOARD_H

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!process_leader(keycode, record)) {
        return false;
    }
    bool vim_passthrough = process_vim_mode(keycode, record);
    sync_vim_state();
    if (!vim_passthrough) {
        return false;
    }
    if (!process_num_word(keycode, record)) {
        return false;
    }

    switch (keycode) {
        case NUM_WORD:
            process_num_word_activation(record);
            return false;
        case VIM:
            process_vim_activation(record);
            return false;
        case LEADER:
            start_leading();
            play_sound(SND_LEADER_START);
            return false;
        default:
            return true;
    }
}

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
//    ┌─────────┬───────┬───────┬───────┬───────────────────┬────────┐                    ┌─────┬──────────────────┬───────┬───────┬──────────┬───┐
//    │   tab   │   q   │   w   │   e   │         r         │   t    │                    │  y  │        u         │   i   │   o   │    p     │ _ │
//    ├─────────┼───────┼───────┼───────┼───────────────────┼────────┤                    ├─────┼──────────────────┼───────┼───────┼──────────┼───┤
//    │   esc   │ GUI_A │ ALT_S │ SFT_D │       CTL_F       │   g    │                    │  h  │      CTL_J       │ SFT_K │ ALT_L │ GUI_SCLN │ ' │
//    ├─────────┼───────┼───────┼───────┼───────────────────┼────────┤                    ├─────┼──────────────────┼───────┼───────┼──────────┼───┤
//    │ QK_AREP │   z   │   x   │   c   │         v         │   b    │                    │  n  │        m         │   ,   │   .   │    /     │ : │
//    └─────────┴───────┼───────┼───────┼───────────────────┼────────┼──────────┐   ┌─────┼─────┼──────────────────┼───────┼───────┼──────────┴───┘
//                      │ left  │ rght  │ LT(_NUMBER, bspc) │ QK_REP │ NUM_WORD │   │ VIM │ ent │ LT(_SYMBOL, spc) │  up   │ down  │
//                      └───────┴───────┴───────────────────┴────────┴──────────┘   └─────┴─────┴──────────────────┴───────┴───────┘
[_CHUAN] = LAYOUT_4x6_3(
  KC_TAB  , KC_Q  , KC_W    , KC_E    , KC_R                 , KC_T   ,                      KC_Y   , KC_U                , KC_I    , KC_O    , KC_P     , KC_UNDS,
  KC_ESC  , GUI_A , ALT_S   , SFT_D   , CTL_F                , KC_G   ,                      KC_H   , CTL_J               , SFT_K   , ALT_L   , GUI_SCLN , KC_QUOT,
  QK_AREP , KC_Z  , KC_X    , KC_C    , KC_V                 , KC_B   ,                      KC_N   , KC_M                , KC_COMM , KC_DOT  , KC_SLSH  , KC_COLN,
                    KC_LEFT , KC_RGHT , LT(_NUMBER, KC_BSPC) , QK_REP , NUM_WORD ,     VIM , KC_ENT , LT(_SYMBOL, KC_SPC) , KC_UP   , KC_DOWN
),

//    ┌─────┬──────┬──────┬─────────┬──────┬──────┐               ┌─────┬──────┬──────┬──────┬──────┬─────┐
//    │     │      │      │         │      │      │               │     │  j   │  k   │      │      │     │
//    ├─────┼──────┼──────┼─────────┼──────┼──────┤               ├─────┼──────┼──────┼──────┼──────┼─────┤
//    │     │  6   │  4   │    0    │  2   │ bspc │               │ del │  3   │  1   │  5   │  7   │     │
//    ├─────┼──────┼──────┼─────────┼──────┼──────┤               ├─────┼──────┼──────┼──────┼──────┼─────┤
//    │     │      │      │ LSFT(g) │  8   │      │               │     │  9   │      │      │      │     │
//    └─────┴──────┼──────┼─────────┼──────┼──────┼─────┐   ┌─────┼─────┼──────┼──────┼──────┼──────┴─────┘
//                 │      │         │      │      │     │   │     │     │      │      │      │
//                 └──────┴─────────┴──────┴──────┴─────┘   └─────┴─────┴──────┴──────┴──────┘
[_NUMBER] = LAYOUT_4x6_3(
  KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS    , KC_TRNS , KC_TRNS ,                         KC_TRNS , KC_J    , KC_K    , KC_TRNS , KC_TRNS , KC_TRNS,
  KC_TRNS , KC_6    , KC_4    , KC_0       , KC_2    , KC_BSPC ,                         KC_DEL  , KC_3    , KC_1    , KC_5    , KC_7    , KC_TRNS,
  KC_TRNS , KC_TRNS , KC_TRNS , LSFT(KC_G) , KC_8    , KC_TRNS ,                         KC_TRNS , KC_9    , KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS,
                      KC_TRNS , KC_TRNS    , KC_TRNS , KC_TRNS , KC_TRNS ,     KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS
),

//    ┌──────┬─────┬─────┬──────┬──────┬─────┐                ┌──────┬─────┬─────┬─────┬─────┬─────┐
//    │      │     │     │      │      │     │                │      │     │     │     │     │     │
//    ├──────┼─────┼─────┼──────┼──────┼─────┤                ├──────┼─────┼─────┼─────┼─────┼─────┤
//    │      │  a  │  s  │  d   │  f   │     │                │      │  j  │  k  │  l  │  ;  │     │
//    ├──────┼─────┼─────┼──────┼──────┼─────┤                ├──────┼─────┼─────┼─────┼─────┼─────┤
//    │ lsft │     │     │      │      │     │                │      │     │     │     │     │     │
//    └──────┴─────┼─────┼──────┼──────┼─────┼──────┐   ┌─────┼──────┼─────┼─────┼─────┼─────┴─────┘
//                 │     │      │ bspc │ lctl│  FN  │   │lalt │ ent  │ spc │     │     │
//                 └─────┴──────┴──────┴─────┴──────┘   └─────┴──────┴─────┴─────┴─────┘
//    FN = TG(_GAMING_FN)
[_GAMING] = LAYOUT_4x6_3(
  KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS ,                         KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS,
  KC_TRNS , KC_A    , KC_S    , KC_D    , KC_F    , KC_TRNS ,                         KC_TRNS , KC_J    , KC_K    , KC_L    , KC_SCLN , KC_TRNS,
  KC_LSFT , KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS ,                         KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS,
                      KC_TRNS , KC_TRNS , KC_BSPC , KC_LCTL , TG(_GAMING_FN) ,     KC_LALT , KC_ENT  , KC_SPC  , KC_TRNS , KC_TRNS
),

//    ┌─────┬─────┬─────┬─────┬─────┬─────┐               ┌─────┬─────┬─────┬─────┬─────┬─────────────┐
//    │  `  │  1  │  2  │  3  │  4  │  5  │               │  6  │  7  │  8  │  9  │  0  │ TG(_GAMING) │
//    ├─────┼─────┼─────┼─────┼─────┼─────┤               ├─────┼─────┼─────┼─────┼─────┼─────────────┤
//    │     │ f1  │ f2  │ f3  │ f4  │ f5  │               │ f6  │ f7  │ f8  │ f9  │ f10 │      -      │
//    ├─────┼─────┼─────┼─────┼─────┼─────┤               ├─────┼─────┼─────┼─────┼─────┼─────────────┤
//    │     │ f11 │ f12 │     │     │     │               │     │     │     │     │  =  │             │
//    └─────┴─────┼─────┼─────┼─────┼─────┼─────┐   ┌─────┼─────┼─────┼─────┼─────┼─────┴─────────────┘
//                │     │     │     │     │     │   │     │     │     │     │     │
//                └─────┴─────┴─────┴─────┴─────┘   └─────┴─────┴─────┴─────┴─────┘
[_GAMING_FN] = LAYOUT_4x6_3(
  KC_GRV  , KC_1    , KC_2    , KC_3    , KC_4    , KC_5    ,                         KC_6    , KC_7    , KC_8    , KC_9    , KC_0    , TG(_GAMING),
  KC_TRNS , KC_F1   , KC_F2   , KC_F3   , KC_F4   , KC_F5   ,                         KC_F6   , KC_F7   , KC_F8   , KC_F9   , KC_F10  , KC_MINS,
  KC_TRNS , KC_F11  , KC_F12  , KC_TRNS , KC_TRNS , KC_TRNS ,                         KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS , KC_EQL  , KC_TRNS,
                      KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS ,     KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS
),

//    ┌─────┬───┬─────┬─────┬─────┬─────┐               ┌─────┬─────┬─────┬─────┬───┬─────┐
//    │     │ ' │  <  │  >  │  "  │  #  │               │  &  │     │  [  │  ]  │ % │     │
//    ├─────┼───┼─────┼─────┼─────┼─────┤               ├─────┼─────┼─────┼─────┼───┼─────┤
//    │     │ ! │  -  │  +  │  =  │  `  │               │  |  │  :  │  (  │  )  │ ? │     │
//    ├─────┼───┼─────┼─────┼─────┼─────┤               ├─────┼─────┼─────┼─────┼───┼─────┤
//    │     │ ^ │  /  │  *  │  \  │ no  │               │  ~  │  $  │  {  │  }  │ @ │     │
//    └─────┴───┼─────┼─────┼─────┼─────┼─────┐   ┌─────┼─────┼─────┼─────┼─────┼───┴─────┘
//              │     │     │     │     │     │   │     │     │     │     │     │
//              └─────┴─────┴─────┴─────┴─────┘   └─────┴─────┴─────┴─────┴─────┘
[_SYMBOL] = LAYOUT_4x6_3(
  KC_TRNS , KC_QUOT , KC_LT   , KC_GT   , KC_DQUO , KC_HASH ,                         KC_AMPR , KC_TRNS , KC_LBRC , KC_RBRC , KC_PERC , KC_TRNS,
  KC_TRNS , KC_EXLM , KC_MINS , KC_PLUS , KC_EQL  , KC_GRV  ,                         KC_PIPE , KC_COLN , KC_LPRN , KC_RPRN , KC_QUES , KC_TRNS,
  KC_TRNS , KC_CIRC , KC_SLSH , KC_ASTR , KC_BSLS , KC_NO   ,                         KC_TILD , KC_DLR  , KC_LCBR , KC_RCBR , KC_AT   , KC_TRNS,
                      KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS ,     KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS , KC_TRNS
)
};
// clang-format on

// Combos, the definition besides the enum MUST live here unless using combo dictionary
// not worth to invest into learning how to use the dictionary as of now
const uint16_t PROGMEM qw_combo[]      = {KC_Q, KC_W, COMBO_END};
const uint16_t PROGMEM hj_combo[]      = {KC_H, CTL_J, COMBO_END};
const uint16_t PROGMEM ui_combo[]      = {KC_U, KC_I, COMBO_END};
const uint16_t PROGMEM oi_combo[]      = {KC_O, KC_I, COMBO_END};
const uint16_t PROGMEM jk_combo[]      = {CTL_J, SFT_K, COMBO_END};
const uint16_t PROGMEM kl_combo[]      = {SFT_K, ALT_L, COMBO_END};
const uint16_t PROGMEM mcomm_combo[]   = {KC_M, KC_COMM, COMBO_END};
const uint16_t PROGMEM commdot_combo[] = {KC_COMM, KC_DOT, COMBO_END};
const uint16_t PROGMEM nm_combo[]      = {KC_N, KC_M, COMBO_END};
const uint16_t PROGMEM dotslsh_combo[] = {KC_DOT, KC_SLSH, COMBO_END};
const uint16_t PROGMEM we_lt[]         = {KC_W, KC_E, COMBO_END};
const uint16_t PROGMEM er_gt[]         = {KC_E, KC_R, COMBO_END};
const uint16_t PROGMEM zx_leader[]     = {KC_Z, KC_X, COMBO_END};

combo_t key_combos[] = {[QW_CAPWORD]   = COMBO(qw_combo, CW_TOGG),
                        [HJ_EQL]       = COMBO(hj_combo, KC_EQL),
                        [UI_LBRC]      = COMBO(ui_combo, KC_LBRC),
                        [OI_RBRC]      = COMBO(oi_combo, KC_RBRC),
                        [JK_LPRN]      = COMBO_ACTION(jk_combo),
                        [KL_RPRN]      = COMBO_ACTION(kl_combo),
                        [MCOMM_LCBR]   = COMBO(mcomm_combo, KC_LCBR),
                        [COMMDOT_RCBR] = COMBO(commdot_combo, KC_RCBR),
                        [NM_DLR]       = COMBO(nm_combo, KC_DLR),
                        [DOTSLSH_DEL]  = COMBO(dotslsh_combo, KC_DEL),
                        [WE_LT]        = COMBO(we_lt, KC_LT),
                        [ER_GT]        = COMBO(er_gt, KC_GT),
                        [ZX_LEADER]    = COMBO(zx_leader, LEADER)};

void keyboard_post_init_user(void) {
    rgb_layers_init();
}

layer_state_t layer_state_set_user(layer_state_t state) {
    // The gaming fn layer only makes sense on top of gaming
    if (!layer_state_cmp(state, _GAMING)) {
        state &= ~((layer_state_t)1 << _GAMING_FN);
    }

    // Gaming off takes fn with it, so only play the gaming sound in that case
    static layer_state_t prev_state = 0;
    layer_state_t        changed    = state ^ prev_state;
    if (changed & ((layer_state_t)1 << _GAMING)) {
        play_sound(layer_state_cmp(state, _GAMING) ? SND_GAMING_ON : SND_GAMING_OFF);
    } else if (changed & ((layer_state_t)1 << _GAMING_FN)) {
        play_sound(layer_state_cmp(state, _GAMING_FN) ? SND_GAMING_FN_ON : SND_GAMING_FN_OFF);
    }
    prev_state = state;

    return rgb_layers_update(state);
}

void caps_word_set_user(bool active) {
    play_sound(active ? SND_CAPS_WORD_ON : SND_CAPS_WORD_OFF);
}

#ifndef MAGIC_ENABLE
// Magic keycodes are off, skip the keycode/mod swap lookups to save space
uint16_t keycode_config(uint16_t keycode) {
    return keycode;
}

uint8_t mod_config(uint8_t mod) {
    return mod;
}
#endif
