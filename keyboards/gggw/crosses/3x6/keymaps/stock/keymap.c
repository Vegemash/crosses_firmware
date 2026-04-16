// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include "action_layer.h"
#include QMK_KEYBOARD_H

enum CROSSES_LAYERS {
    BASE_L,
    QWERTY_L,
    NUM_L,
    SYM_L,
    MOVE_L,
};

// Symbol shorthands
#define LSQG LSFT(KC_LBRC)// {
#define RSQG LSFT(KC_RBRC)// }
#define PLUS LSFT(KC_EQL) // =
#define PERC LSFT(KC_5)   // %
#define POWR LSFT(KC_6)   // ^
#define LBRK LSFT(KC_9)   // (
#define RBRK LSFT(KC_0)   // )
#define AMPS LSFT(KC_7)   // &

// Util
#define _____ KC_TRNS

// Layer shorthands
#define MOV_ENT LT(MOVE_L, KC_ENT)
#define NUM_QT LT(NUM_L, KC_QUOT)
#define SYM_BSP LT(SYM_L, KC_BSPC)

// Top row mods
//    left
#define CTL_COM CTL_T(KC_COMMA)
#define ALT_DOT ALT_T(KC_DOT)
#define GUI_P GUI_T(KC_P)
//    right
#define GUI_G GUI_T(KC_G)
#define ALT_C ALT_T(KC_C)
#define CTL_R CTL_T(KC_R)

// **********************************-Custom Keycodes-***********************************************
enum my_keycodes {
    VIMS = SAFE_RANGE,
    LARR,
    FARR,
    EPIP,
    LVBC,
    RVBC,
    BARR,
    MSE_INC,
    MSE_DEC,
    DRG_SCL,
    SS_HOME,
};

// **********************************-Custom Shifted-************************************************
const custom_shift_key_t custom_shift_keys[] = {
  {KC_COLN, KC_SCLN},
};
// **************************************-Combos-****************************************************
enum combos {
    DOT_E_TAB,
    P_U_ESC,
    D_B_DEL,
    F_D_BSPC,
    C_T_QUES,
    R_N_EXCL,
    QU_COM_F1,
    COM_DOT_F2,
    DOT_P_F5,
    QU_A_SLSH,
    SLSH_BSLS_PIPE,
    RSQG_MINS_LARR,
    MINS_EQL_FARR,
};

const uint16_t PROGMEM dot_e_combo[]     = {ALT_DOT, KC_E, COMBO_END};
const uint16_t PROGMEM p_u_combo[]     = {GUI_P, KC_U, COMBO_END};
const uint16_t PROGMEM d_b_combo[]     = {KC_D, KC_B, COMBO_END};
const uint16_t PROGMEM f_d_combo[]     = {KC_F, KC_D, COMBO_END};
const uint16_t PROGMEM c_t_combo[]     = {ALT_C, KC_T, COMBO_END};
const uint16_t PROGMEM r_n_combo[]     = {CTL_R, KC_N, COMBO_END};
const uint16_t PROGMEM qu_com_combo[]     = {NUM_QT, CTL_COM, COMBO_END};
const uint16_t PROGMEM com_dot_combo[]     = { CTL_COM, ALT_DOT, COMBO_END};
const uint16_t PROGMEM dot_p_combo[]     = {ALT_DOT, GUI_P, COMBO_END};
const uint16_t PROGMEM qu_a_combo[]     = {NUM_QT, KC_A, COMBO_END};
const uint16_t PROGMEM slsh_bsls_combo[]     = {KC_SLSH, KC_BSLS, COMBO_END};
const uint16_t PROGMEM rsqg_mins_combo[]     = {RSQG, KC_MINS, COMBO_END};
const uint16_t PROGMEM mins_eql_combo[]     = { KC_MINS, KC_EQL, COMBO_END};

// clang-format off
//
combo_t key_combos[] = {
    [DOT_E_TAB] = COMBO(dot_e_combo, KC_TAB),
    [P_U_ESC] = COMBO(p_u_combo, KC_ESC),
    [D_B_DEL] = COMBO(d_b_combo, KC_DEL),
    [F_D_BSPC] = COMBO(f_d_combo, KC_BSPC),
    [C_T_QUES] = COMBO(c_t_combo, LSFT(KC_SLSH)),
    [R_N_EXCL] = COMBO(r_n_combo, LSFT(KC_1)),
    [QU_COM_F1] = COMBO(qu_com_combo, KC_F1),
    [COM_DOT_F2] = COMBO(com_dot_combo, KC_F2),
    [DOT_P_F5] = COMBO(dot_p_combo, KC_F5),
    [QU_A_SLSH] = COMBO(qu_a_combo, KC_SLSH),
    [SLSH_BSLS_PIPE] = COMBO(slsh_bsls_combo, LSFT(KC_BSLS)),
    [RSQG_MINS_LARR] = COMBO(rsqg_mins_combo, LARR),
    [MINS_EQL_FARR] = COMBO(mins_eql_combo, FARR),
};

// **************************************-Keymaps-***************************************************
/* Template
// ┌───────┬───────┬───────┬───────┬───────┬───────┐┌───────┬───────┬───────┬───────┬───────┬───────┐
// │ _____ │ _____ │ _____ │ _____ │ _____ │ _____ ││ _____ │ _____ │ _____ │ _____ │ _____ │ _____ │
// ├───────┼───────┼───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┼───────┼───────┤
// │ _____ │ _____ │ _____ │ _____ │ _____ │ _____ ││ _____ │ _____ │ _____ │ _____ │ _____ │ _____ │
// ├───────┼───────┼───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┼───────┼───────┤
// │ _____ │ _____ │ _____ │ _____ │ _____ │ _____ ││ _____ │ _____ │ _____ │ _____ │ _____ │ _____ │
// └───────┴───────┴───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┴───────┴───────┘
//                         │ _____ │ _____ │ _____ ││ _____ │ _____ │ _____ │
//                         └───────┴───────┴───────┘└───────┴───────┴───────┘
[BASE_L] = LAYOUT_3x6(
    _____  ,_____  ,_____  ,_____  ,_____  ,_____  , _____  ,_____  ,_____  ,_____  ,_____  ,_____  ,
    _____  ,_____  ,_____  ,_____  ,_____  ,_____  , _____  ,_____  ,_____  ,_____  ,_____  ,_____  ,
    _____  ,_____  ,_____  ,_____  ,_____  ,_____  , _____  ,_____  ,_____  ,_____  ,_____  ,_____  ,
                            _____  ,_____  ,_____  , _____  ,_____  ,_____
),
*/

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
// =============================================-Dvorak-=============================================
// ┌───────┬───────F───────F───────F───────┬───────┐┌───────┬───────┬───────┬───────┬───────┬───────┐
// │  esc  │ NUM ' 1 CTL , 2 ALT . 5 GUI p │   y   ││   f   │ GUI g │ ALT c │ CTL r │   l   │  bsp  │
// ├───────┼───/───┼───────┼──tab──┼──esc──┼───────┤├──bsp──┼───────┼───?───┼───!───┼───────┼───────┤
// │  tab  │   a   │   o   │   e   │   u   │   i   ││   d   │   h   │   t   │   n   │   s   │  ent  │
// ├───────┼───────┼───────┼───────┼───────┼───────┤├──del──┼───────┼───────┼───────┼───────┼───────┤
// │ shift │   :   │   q   │   j   │   k   │   x   ││   b   │   m   │   w   │   v   │   z   │  sft  │
// └───────┴───────┴───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┴───────┴───────┘
//                         │ _____ │  sft  │  SYM  ││MOV ent│  spc  │ _____ │
//                         └───────┴───────┴───────┘└───────┴───────┴───────┘
[BASE_L] = LAYOUT_3x6(
    KC_ESC , NUM_QT,CTL_COM,ALT_DOT, GUI_P , KC_Y  , KC_F   , GUI_G , ALT_C , CTL_R , KC_L  ,KC_BSPC,
    KC_TAB , KC_A  , KC_O  ,KC_E   , KC_U  , KC_I  , KC_D   , KC_H  , KC_T  , KC_N  , KC_S  ,KC_ENT ,
    KC_LSFT,KC_COLN, KC_Q  ,KC_J   , KC_K  , KC_X  , KC_B   , KC_M  , KC_W  , KC_V  , KC_Z  ,KC_RSFT,
                            _____  ,KC_LSFT,SYM_BSP, MOV_ENT, KC_SPC, _____
),

// =============================================-Qwerty-=============================================
// ┌───────┬───────┬───────┬───────┬───────┬───────┐┌───────┬───────┬───────┬───────┬───────┬───────┐
// │ _____ │   q   │   w   │   e   │   r   │   t   ││   y   │   u   │   i   │   o   │   p   │ _____ │
// ├───────┼───────┼───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┼───────┼───────┤
// │ _____ │   a   │   s   │   d   │   f   │   g   ││   h   │   j   │   k   │   l   │   ;   │ _____ │
// ├───────┼───────┼───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┼───────┼───────┤
// │ _____ │   z   │   x   │   c   │   v   │   b   ││   n   │   m   │   ,   │   .   │   /   │ _____ │
// └───────┴───────┴───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┴───────┴───────┘
//                         │ _____ │ _____ │ _____ ││ _____ │ _____ │ _____ │
//                         └───────┴───────┴───────┘└───────┴───────┴───────┘
[QWERTY_L] = LAYOUT_3x6(
    _____  , KC_Q  , KC_W  , KC_E  , KC_R  , KC_T  ,  KC_Y  , KC_U  , KC_I  , KC_O  , KC_P  ,_____  ,
    _____  , KC_A  , KC_S  , KC_D  , KC_F  , KC_G  ,  KC_H  , KC_J  , KC_K  , KC_L  ,KC_SCLN,_____  ,
    _____  , KC_Z  , KC_X  , KC_C  , KC_V  , KC_B  ,  KC_N  , KC_M  ,KC_COMM, KC_DOT,KC_SLSH,_____  ,
                            _____  ,_____  ,_____  , _____  ,_____  ,_____
),

// =============================================-Numbers-============================================
// ┌───────┬───────┬───────┬───────┬───────┬───────┐┌───────┬───────┬───────┬───────┬───────┬───────┐
// │ _____ │ _____ │  f1   │  f2   │  f3   │  f4   ││ _____ │   7   │   8   │   9   │ _____ │ _____ │
// ├───────┼───────┼───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┼───────┼───────┤
// │ _____ │ _____ │  f5   │  f6   │  f7   │  f8   ││ _____ │   4   │   5   │   6   │   0   │ _____ │
// ├───────┼───────┼───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┼───────┼───────┤
// │ _____ │numlock│  f9   │  f10  │  f11  │  f12  ││ _____ │   1   │   2   │   3   │ _____ │ _____ │
// └───────┴───────┴───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┴───────┴───────┘
//                         │ _____ │ _____ │ _____ ││ _____ │ _____ │ _____ │
//                         └───────┴───────┴───────┘└───────┴───────┴───────┘
[NUM_L] = LAYOUT_3x6(
    _____  , _____ , KC_F1 , KC_F2 , KC_F3 , KC_F4 ,  _____ , KC_P7 , KC_P8 , KC_P9 , _____ , _____ ,
    _____  , _____ , KC_F5 , KC_F6 , KC_F7 , KC_F8 ,  _____ , KC_P4 , KC_P5 , KC_P6 , KC_P0 , _____ ,
    _____  , KC_NUM, KC_F9 , KC_F10, KC_F11, KC_F12,  _____ , KC_P1 , KC_P2 , KC_P3 , _____ , _____ ,
                            _____  ,_____  ,_____  ,  _____ , _____ , _____
),
// =============================================-Symbols-============================================
// ┌───────┬───────┬───────┬───────┬───────┬───────┐┌───────┬───────┬───────┬───────┬───────┬───────┐
// │ _____ │ _____ │   @   │   #   │   $   │   ~/  ││ _____ │   [   │   ]   │   %   │ _____ │ _____ │
// ├───────┼───────┴───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┼───────┼───────┤
// │ _____ │   /   |   \   │   _   │   *   │   `   ││   +   │   {   │   }  ->   -  =>   =   │ _____ │
// ├───────┼───────┬───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┼───────┼───────┤
// │ _____ │   ;   │ _____ │ _____ │   ^   │ _____ ││   x   │   (   │   )   │   &   │ _____ │ _____ │
// └───────┴───────┴───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┴───────┴───────┘
//                         │ _____ │ _____ │ _____ ││ _____ │ _____ │ _____ │
//                         └───────┴───────┴───────┘└───────┴───────┴───────┘
[SYM_L] = LAYOUT_3x6(
    _____  ,_____  , KC_AT ,KC_HASH,KC_DLR ,SS_HOME, _____  ,KC_LBRC,KC_RBRC, PERC  ,_____  ,_____  ,
    _____  ,KC_SLSH,KC_BSLS,KC_UNDS,KC_ASTR, KC_GRV, PLUS   , LSQG  , RSQG  ,KC_MINS, KC_EQL,_____  ,
    _____  ,KC_SCLN,_____  , POWR  ,_____  ,_____  , _____  , LBRK  , RBRK  , AMPS  ,_____  ,_____  ,
                            _____  ,_____  ,_____  , _____  ,_____  ,_____
),
// ============================================-Movement-============================================
// ┌───────┬───────┬───────┬───────┬───────┬───────┐┌───────┬───────┬───────┬───────┬───────┬───────┐
// │bootLdr│ _____ │ _____ │ _____ │ _____ │ _____ ││page up│ home  │  up   │  end  │ _____ │ _____ │
// ├───────┼───────┼───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┼───────┼───────┤
// │ _____ │ menu  │ btn 1 │ btn 2 │ btn 3 │ vol up││pg down│ left  │ down  │ right │ _____ │ _____ │
// ├───────┼───────┼───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┼───────┼───────┤
// │ _____ │ stop  │ prev  │ play  │ next  │ vol dn││ btn 1 │ btn 2 │ btn 3 │ _____ │ _____ │ _____ │
// └───────┴───────┴───────┼───────┼───────┼───────┤├───────┼───────┼───────┼───────┴───────┴───────┘
//                         │cpi inc│drg scl│cpi dec││ _____ │ _____ │ _____ │
//                         └───────┴───────┴───────┘└───────┴───────┴───────┘
[MOVE_L] = LAYOUT_3x6(
    QK_BOOT,_____  ,_____  ,_____  ,_____  ,_____  , KC_PGUP,KC_HOME, KC_UP ,KC_END ,_____  ,_____  ,
    _____  , KC_APP,MS_BTN1,MS_BTN2,MS_BTN3,KC_VOLU, KC_PGDN,KC_LEFT,KC_DOWN,KC_RGHT,_____  ,_____  ,
    _____  ,KC_MSTP,KC_MPRV,KC_MPLY,KC_MNXT,KC_VOLD, MS_BTN1,MS_BTN2,MS_BTN3,_____  ,_____  ,_____  ,
                            MSE_INC,DRG_SCL,MSE_DEC, _____  ,MSE_INC,MSE_DEC
)
};

// clang-format on

bool process_record_user(uint16_t keycode, keyrecord_t* record) {
    switch (keycode) {
        case SS_HOME:
            if (record->event.pressed){
                SEND_STRING("~/");
                return false;
            }
            break;

        case RSFT_T(KC_LBRC):
            if (record->tap.count && record->event.pressed) {
                tap_code16(S(KC_LBRC));
                return false;
            }
            break;

        case RCTL_T(KC_RBRC):
            if (record->tap.count && record->event.pressed) {
                tap_code16(S(KC_RBRC));
                return false;
            }
            break;

        case VIMS:
            if (record->event.pressed) {
                tap_code16(KC_ESC);
                SEND_STRING(":w\n");

                return false;
            }
            break;

        case EPIP:
            if (record->event.pressed) {
                SEND_STRING("|> ");

                return false;
            }
            break;

        case LARR:
            if (record->event.pressed) {
                SEND_STRING("->");

                return false;
            }
            break;

        case FARR:
            if (record->event.pressed) {
                SEND_STRING("=>");

                return false;
            }
            break;

        case BARR:
            if (record->event.pressed) {
                SEND_STRING("<- ");

                return false;
            }
            break;
        case MSE_INC:
            if (record->event.pressed) {
                change_pointer_dpi(&global_user_config, true);
                debug_config_to_console(&global_user_config);

                return false;
            }
            break;
        case MSE_DEC:
            if (record->event.pressed) {
                change_pointer_dpi(&global_user_config, false);
                debug_config_to_console(&global_user_config);

                return false;
            }
            break;
        case DRG_SCL:
            set_scrolling = record->event.pressed;
            break;
    }

    return true;
}
