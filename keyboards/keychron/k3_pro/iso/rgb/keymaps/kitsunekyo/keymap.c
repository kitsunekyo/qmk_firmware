/* Copyright 2023 @ Keychron (https://www.keychron.com)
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
// @see https://docs.qmk.fm/newbs

#include QMK_KEYBOARD_H

/**
 * use DE keycode and sendstring aliases
 * {@see keymap} https://github.com/qmk/qmk_firmware/blob/master/quantum/keymap_extras/keymap_german.h
 * https://github.com/qmk/qmk_firmware/blob/master/quantum/keymap_extras/sendstring_german.h
 */
#include "sendstring_german.h"

/**
 * MAC_BASE and WIN_BASE must stay at index 0 and 2, the keychron OS switch relies on it.
 * The DEV layers sit below the FN layers, so that FN keeps working on the home row.
 */
enum layers {
    MAC_BASE,
    MAC_DEV,
    WIN_BASE,
    WIN_DEV,
    MAC_FN,
    WIN_FN,
    MAC_L3,
    WIN_L3,
};

/**
 * DE MAC SYMBOLS
 * map keymap_german.h to keymap_german_osx.h
 * so that we have the same keys when switching from osx to win
 *                                    WIN                         MAC
 * [              DE_LBRC             ALGR(DE_8)                  A(DE_5)
 * ]              DE_RBRC             ALGR(DE_9)                  A(DE_6)
 * {              DE_LCBR             ALGR(DE_7)                  A(DE_8)
 * }              DE_RCBR             ALGR(DE_0)                  A(DE_9)
 * (backslash)    DE_BSLS             ALGR(DE_SS))                S(A(DE_7))
 * ~ (deadkey)    DE_TILD             ALGR(DE_PLUS)               A(DE_N)
 * |              DE_PIPE             ALGR(DE_LABK)               A(DE_7)
 * @              DE_AT               ALGR(DE_Q)                  A(DE_L)
 * €              DE_EURO             ALGR(DE_E)                  A(DE_E)
 */
#define MAC_LBRC    A(KC_5)      // [
#define MAC_RBRC    A(KC_6)      // ]
#define MAC_LCBR    A(KC_8)      // {
#define MAC_RCBR    A(KC_9)      // }
#define MAC_BSL     S(A(KC_7))   // (backslash)
#define MAC_PIPE    A(KC_7)      // |
#define MAC_AT      A(KC_L)      // @

// HOME ROW MODS
#define HOME_A LGUI_T(KC_A)
#define HOME_S LALT_T(KC_S)
#define HOME_D LSFT_T(KC_D)
#define HOME_F LCTL_T(KC_F)

#define HOME_J RCTL_T(KC_J)
#define HOME_K LSFT_T(KC_K)
#define HOME_L LALT_T(KC_L)
#define HOME_O LGUI_T(KC_SCLN)

enum custom_keycodes {
    C_GRV = SAFE_RANGE,            // `
    C_CIRC,                        // ^
    C_TILDE,                       // ~
};

// immediately send deadkey characters
bool process_record_user(uint16_t keycode, keyrecord_t* record) {
    switch (keycode) {
        case C_GRV:
            if (record->event.pressed) {
                SEND_STRING("`");
            }
            return false;
        case C_CIRC:
            if (record->event.pressed) {
                SEND_STRING("^");
            }
            return false;
        case C_TILDE:
            if (record->event.pressed) {
                SEND_STRING(SS_LOPT("n") SS_TAP(X_SPC));
            }
            return false;
        default:
            return true;
    }
};

bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        // Keycodes that continue Caps Word, with shift applied.
        case KC_A ... KC_Z:
        case KC_SLSH:
            add_weak_mods(MOD_BIT(KC_LSFT));  // Apply shift to next key.
            return true;
        // Keycodes that continue Caps Word, without shifting.
        case KC_1 ... KC_0:
        case KC_BSPC:
        case KC_DEL:
        case KC_UNDS:
            return true;
        default:
            return false;  // end CAPS_WORD mode
    }
}

// switch DEV layers off when the OS switch changes, so they don't carry over to the other OS
layer_state_t default_layer_state_set_user(layer_state_t state) {
    layer_clear();
    return state;
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    for (uint8_t i = led_min; i < led_max; i++) {
        switch(get_highest_layer(layer_state|default_layer_state)) {
            case WIN_BASE:
                rgb_matrix_set_color(i, RGB_BLUE);
                break;
            case MAC_BASE:
                rgb_matrix_set_color(i, RGB_SPRINGGREEN);
                break;
            case MAC_DEV:
            case WIN_DEV:
                rgb_matrix_set_color(i, RGB_ORANGE);
                break;
            case MAC_FN:
            case WIN_FN:
                rgb_matrix_set_color(i, RGB_WHITE);
                break;
            default:
                rgb_matrix_set_color(i, RGB_ORANGE);
                break;
        }
    }
    return false;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
//    ┌────────────┬────────┬────────┬────────┬────────┬─────────┬─────────┬────────┬────────┬────────┬────────┬────────────┬───────────────┬────────────┬──────┬─────────┐
//    │    esc     │  bRID  │  bRIU  │  mCTL  │  lPAD  │ RGB_VAD │ RGB_VAI │  mprv  │  mply  │  mnxt  │  mute  │    vold    │     volu      │ TG(*_DEV)  │ del  │ RGB_MOD │
//    ├────────────┼────────┼────────┼────────┼────────┼─────────┼─────────┼────────┼────────┼────────┼────────┼────────────┼───────────────┼────────────┴──────┼─────────┤
//    │     `      │   1    │   2    │   3    │   4    │    5    │    6    │   7    │   8    │   9    │   0    │     -      │       =       │       bspc        │  pgup   │
//    ├────────────┼────────┼────────┼────────┼────────┼─────────┼─────────┼────────┼────────┼────────┼────────┼────────────┼───────────────┼───────────────────┼─────────┤
//    │    tab     │   q    │   w    │   e    │   r    │    t    │    y    │   u    │   i    │   o    │   p    │     [      │       ]       │        ent        │  pgdn   │
//    ├────────────┼────────┼────────┼────────┼────────┼─────────┼─────────┼────────┼────────┼────────┼────────┼────────────┼───────────────┼───────────────────┼─────────┤
//    │    caps    │   a    │   s    │   d    │   f    │    g    │    h    │   j    │   k    │   l    │   ;    │     '      │       \       │                   │  home   │
//    ├────────────┼────────┼────────┼────────┼────────┼─────────┼─────────┼────────┼────────┼────────┼────────┼────────────┼───────────────┴────────────┬──────┼─────────┤
//    │    lsft    │  iso\  │   z    │   x    │   c    │    v    │    b    │   n    │   m    │   ,    │   .    │     /      │            rsft            │  up  │   end   │
//    ├────────────┼────────┼────────┼────────┼────────┴─────────┴─────────┴────────┴────────┼────────┼────────┼────────────┼───────────────┬────────────┼──────┼─────────┤
//    │    lctl    │  lalt  │  lgui  │        │                     spc                      │        │  rgui  │ MO(MAC_FN) │     rctl      │    left    │ down │  rght   │
//    └────────────┴────────┴────────┘        └──────────────────────────────────────────────┘        └────────┴────────────┴───────────────┴────────────┴──────┴─────────┘
[MAC_BASE] = LAYOUT_iso_85(
  KC_ESC     , KC_BRID , KC_BRIU , KC_MCTL , KC_LPAD , RGB_VAD , RGB_VAI , KC_MPRV , KC_MPLY , KC_MNXT , KC_MUTE , KC_VOLD    , KC_VOLU             , TG(MAC_DEV) , KC_DEL  , RGB_MOD,
  KC_GRV     , KC_1    , KC_2    , KC_3    , KC_4    , KC_5    , KC_6    , KC_7    , KC_8    , KC_9    , KC_0    , KC_MINS    , KC_EQL              ,              KC_BSPC , KC_PGUP,
  KC_TAB     , KC_Q    , KC_W    , KC_E    , KC_R    , KC_T    , KC_Y    , KC_U    , KC_I    , KC_O    , KC_P    , KC_LBRC    , KC_RBRC             ,               KC_ENT , KC_PGDN,
  KC_CAPS    , KC_A    , KC_S    , KC_D    , KC_F    , KC_G    , KC_H    , KC_J    , KC_K    , KC_L    , KC_SCLN   , KC_QUOT    , KC_BSLS             ,                        KC_HOME,
  KC_LSFT    , KC_NUBS , KC_Z    , KC_X    , KC_C    , KC_V    , KC_B    , KC_N    , KC_M    , KC_COMM , KC_DOT  , KC_SLSH    ,                          KC_RSFT , KC_UP   , KC_END ,
  KC_LCTL    , KC_LALT , KC_LGUI ,                         KC_SPC                            ,           KC_RGUI , MO(MAC_FN) , KC_RCTL             , KC_LEFT    , KC_DOWN , KC_RGHT
),

// toggled with PrtSc: home row mods, and L3 on caps and #
[MAC_DEV] = LAYOUT_iso_85(
  _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______,
  _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______,
  _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______,
  MO(MAC_L3) , HOME_A  , HOME_S  , HOME_D  , HOME_F  , _______ , _______ , HOME_J  , HOME_K  , HOME_L  , HOME_O  , _______ , LT(MAC_L3, KC_BSLS) , _______,
  _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______,
  _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______
),

//    ┌─────────┬──────────┬─────────┬─────────┬─────────┬─────────┬─────────┬─────────┬─────┬─────┬─────┬─────┬─────┬─────┬─────┬─────────┐
//    │         │    f1    │   f2    │   f3    │   f4    │   f5    │   f6    │   f7    │ f8  │ f9  │ f10 │ f11 │ f12 │     │     │ RGB_TOG │
//    ├─────────┼──────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────┼─────┼─────┼─────┼─────┼─────┴─────┼─────────┤
//    │         │ BT_HST1  │ BT_HST2 │ BT_HST3 │         │         │         │         │     │     │     │     │     │           │         │
//    ├─────────┼──────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────┼─────┼─────┼─────┼─────┼───────────┼─────────┤
//    │ BAT_LVL │ RGB_MOD  │ RGB_VAI │ RGB_HUI │ RGB_SAI │ RGB_SPI │         │         │     │     │     │     │     │           │         │
//    ├─────────┼──────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────┼─────┼─────┼─────┼─────┼───────────┼─────────┤
//    │         │ RGB_RMOD │ RGB_VAD │ RGB_HUD │ RGB_SAD │ RGB_SPD │         │         │     │     │     │     │     │           │         │
//    ├─────────┼──────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────┼─────┼─────┼─────┼─────┴─────┬─────┼─────────┤
//    │         │          │         │         │         │         │ BAT_LVL │ NK_TOGG │     │     │     │     │           │     │         │
//    ├─────────┼──────────┼─────────┼─────────┼─────────┴─────────┴─────────┴─────────┴─────┼─────┼─────┼─────┼─────┬─────┼─────┼─────────┤
//    │         │          │         │         │                                             │     │     │     │     │     │     │         │
//    └─────────┴──────────┴─────────┘         └─────────────────────────────────────────────┘     └─────┴─────┴─────┴─────┴─────┴─────────┘
[MAC_FN] = LAYOUT_iso_85(
  _______ , KC_F1    , KC_F2   , KC_F3   , KC_F4   , KC_F5   , KC_F6   , KC_F7   , KC_F8   , KC_F9   , KC_F10  , KC_F11  , KC_F12  , _______ , _______ , RGB_TOG,
  _______ , BT_HST1  , BT_HST2 , BT_HST3 , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ ,           _______ , _______,
  BAT_LVL , RGB_MOD  , RGB_VAI , RGB_HUI , RGB_SAI , RGB_SPI , _______ , _______ , _______ , _______ , _______ , _______ , _______ ,           _______ , _______,
  _______ , RGB_RMOD , RGB_VAD , RGB_HUD , RGB_SAD , RGB_SPD , _______ , _______ , _______ , _______ , _______ , _______ , _______ ,                     _______,
  _______ , _______  , _______ , _______ , _______ , _______ , BAT_LVL , NK_TOGG , _______ , _______ , _______ , _______ ,           _______ , _______ , _______,
  _______ , _______  , _______ ,                               _______                     ,           _______ , _______ , _______ , _______ , _______ , _______
),

//    ┌─────┬─────────┬─────────┬──────────┬──────────┬─────────┬─────────┬─────────┬─────────┬─────────┬─────────┬────────┬─────┬─────┬─────┬─────┐
//    │     │         │         │          │          │         │         │         │         │         │         │        │     │     │     │     │
//    ├─────┼─────────┼─────────┼──────────┼──────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼────────┼─────┼─────┴─────┼─────┤
//    │     │         │         │          │          │         │         │         │         │         │         │        │     │           │     │
//    ├─────┼─────────┼─────────┼──────────┼──────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼────────┼─────┼───────────┼─────┤
//    │     │         │ DE_UNDS │ MAC_LBRC │ MAC_RBRC │ C_CIRC  │ DE_EXLM │ DE_LABK │ DE_RABK │ DE_EQL  │ DE_AMPR │        │     │           │     │
//    ├─────┼─────────┼─────────┼──────────┼──────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼────────┼─────┼───────────┼─────┤
//    │     │ MAC_BSL │ DE_SLSH │ MAC_LCBR │ MAC_RCBR │ DE_ASTR │ DE_QUES │ DE_LPRN │ DE_RPRN │ DE_SCLN │ DE_COLN │ MAC_AT │     │           │     │
//    ├─────┼─────────┼─────────┼──────────┼──────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼────────┼─────┴─────┬─────┼─────┤
//    │     │         │ DE_HASH │  DE_DLR  │ MAC_PIPE │ C_TILDE │  C_GRV  │ DE_PLUS │ DE_PERC │ DE_DQUO │ DE_QUOT │        │           │     │     │
//    ├─────┼─────────┼─────────┼──────────┼──────────┴─────────┴─────────┴─────────┴─────────┼─────────┼─────────┼────────┼─────┬─────┼─────┼─────┤
//    │     │         │         │          │                                                  │         │         │        │     │     │     │     │
//    └─────┴─────────┴─────────┘          └──────────────────────────────────────────────────┘         └─────────┴────────┴─────┴─────┴─────┴─────┘
[MAC_L3] = LAYOUT_iso_85(
  _______ , _______ , _______ , _______  , _______  , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______,
  _______ , _______ , _______ , _______  , _______  , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ ,           _______ , _______,
  _______ , _______ , DE_UNDS , MAC_LBRC , MAC_RBRC , C_CIRC  , DE_EXLM , DE_LABK , DE_RABK , DE_EQL  , DE_AMPR , _______ , _______ ,           _______ , _______,
  _______ , MAC_BSL , DE_SLSH , MAC_LCBR , MAC_RCBR , DE_ASTR , DE_QUES , DE_LPRN , DE_RPRN , DE_SCLN , DE_COLN , MAC_AT  , _______ ,                     _______,
  _______ , _______ , DE_HASH , DE_DLR   , MAC_PIPE , C_TILDE , C_GRV   , DE_PLUS , DE_PERC , DE_DQUO , DE_QUOT , _______ ,           _______ , _______ , _______,
  _______ , _______ , _______ ,                                _______                      ,           _______ , _______ , _______ , _______ , _______ , _______
),

//    ┌────────────┬────────┬────────┬────────┬────────┬────┬────┬────────┬────────┬────────┬────────┬────────────┬───────────────┬────────────┬──────┬─────────┐
//    │    esc     │   f1   │   f2   │   f3   │   f4   │ f5 │ f6 │   f7   │   f8   │   f9   │  f10   │    f11     │      f12      │ TG(*_DEV)  │ del  │ RGB_MOD │
//    ├────────────┼────────┼────────┼────────┼────────┼────┼────┼────────┼────────┼────────┼────────┼────────────┼───────────────┼────────────┴──────┼─────────┤
//    │     `      │   1    │   2    │   3    │   4    │ 5  │ 6  │   7    │   8    │   9    │   0    │     -      │       =       │       bspc        │  pgup   │
//    ├────────────┼────────┼────────┼────────┼────────┼────┼────┼────────┼────────┼────────┼────────┼────────────┼───────────────┼───────────────────┼─────────┤
//    │    tab     │   q    │   w    │   e    │   r    │ t  │ y  │   u    │   i    │   o    │   p    │     [      │       ]       │        ent        │  pgdn   │
//    ├────────────┼────────┼────────┼────────┼────────┼────┼────┼────────┼────────┼────────┼────────┼────────────┼───────────────┼───────────────────┼─────────┤
//    │    caps    │   a    │   s    │   d    │   f    │ g  │ h  │   j    │   k    │   l    │   ;    │     '      │       \       │                   │  home   │
//    ├────────────┼────────┼────────┼────────┼────────┼────┼────┼────────┼────────┼────────┼────────┼────────────┼───────────────┴────────────┬──────┼─────────┤
//    │    lsft    │  iso\  │   z    │   x    │   c    │ v  │ b  │   n    │   m    │   ,    │   .    │     /      │            rsft            │  up  │   end   │
//    ├────────────┼────────┼────────┼────────┼────────┴────┴────┴────────┴────────┼────────┼────────┼────────────┼───────────────┬────────────┼──────┼─────────┤
//    │    lctl    │  lgui  │  lalt  │        │                spc                 │        │  ralt  │ MO(WIN_FN) │     rctl      │    left    │ down │  rght   │
//    └────────────┴────────┴────────┘        └────────────────────────────────────┘        └────────┴────────────┴───────────────┴────────────┴──────┴─────────┘
[WIN_BASE] = LAYOUT_iso_85(
  KC_ESC     , KC_F1   , KC_F2   , KC_F3  , KC_F4  , KC_F5 , KC_F6 , KC_F7  , KC_F8  , KC_F9   , KC_F10  , KC_F11     , KC_F12              , TG(WIN_DEV) , KC_DEL  , RGB_MOD,
  KC_GRV     , KC_1    , KC_2    , KC_3   , KC_4   , KC_5  , KC_6  , KC_7   , KC_8   , KC_9    , KC_0    , KC_MINS    , KC_EQL              ,              KC_BSPC , KC_PGUP,
  KC_TAB     , KC_Q    , KC_W    , KC_E   , KC_R   , KC_T  , KC_Y  , KC_U   , KC_I   , KC_O    , KC_P    , KC_LBRC    , KC_RBRC             ,               KC_ENT , KC_PGDN,
  KC_CAPS    , KC_A    , KC_S    , KC_D   , KC_F   , KC_G  , KC_H  , KC_J   , KC_K   , KC_L    , KC_SCLN   , KC_QUOT    , KC_BSLS             ,                        KC_HOME,
  KC_LSFT    , KC_NUBS , KC_Z    , KC_X   , KC_C   , KC_V  , KC_B  , KC_N   , KC_M   , KC_COMM , KC_DOT  , KC_SLSH    ,                          KC_RSFT , KC_UP   , KC_END ,
  KC_LCTL    , KC_LGUI , KC_LALT ,                    KC_SPC                         ,           KC_RALT , MO(WIN_FN) , KC_RCTL             , KC_LEFT    , KC_DOWN , KC_RGHT
),

// toggled with PrtSc: home row mods, and L3 on caps and #
[WIN_DEV] = LAYOUT_iso_85(
  _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______,
  _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______,
  _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______,
  MO(WIN_L3) , HOME_A  , HOME_S  , HOME_D  , HOME_F  , _______ , _______ , HOME_J  , HOME_K  , HOME_L  , HOME_O  , _______ , LT(WIN_L3, KC_BSLS) , _______,
  _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______,
  _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______
),

//    ┌─────────┬──────────┬─────────┬─────────┬─────────┬─────────┬─────────┬─────────┬──────┬──────┬──────┬──────┬──────┬─────┬─────┬─────────┐
//    │         │   bRID   │  bRIU   │  tASK   │  fILE   │ RGB_VAD │ RGB_VAI │  mprv   │ mply │ mnxt │ mute │ vold │ volu │     │     │ RGB_TOG │
//    ├─────────┼──────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼──────┼──────┼──────┼──────┼──────┼─────┴─────┼─────────┤
//    │         │ BT_HST1  │ BT_HST2 │ BT_HST3 │         │         │         │         │      │      │      │      │      │           │         │
//    ├─────────┼──────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼──────┼──────┼──────┼──────┼──────┼───────────┼─────────┤
//    │ RGB_TOG │ RGB_MOD  │ RGB_VAI │ RGB_HUI │ RGB_SAI │ RGB_SPI │         │         │      │      │      │      │      │           │         │
//    ├─────────┼──────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼──────┼──────┼──────┼──────┼──────┼───────────┼─────────┤
//    │         │ RGB_RMOD │ RGB_VAD │ RGB_HUD │ RGB_SAD │ RGB_SPD │         │         │      │      │      │      │      │           │         │
//    ├─────────┼──────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼──────┼──────┼──────┼──────┼──────┴─────┬─────┼─────────┤
//    │         │          │         │         │         │         │ BAT_LVL │ NK_TOGG │      │      │      │      │            │     │         │
//    ├─────────┼──────────┼─────────┼─────────┼─────────┴─────────┴─────────┴─────────┴──────┼──────┼──────┼──────┼──────┬─────┼─────┼─────────┤
//    │         │          │         │         │                                              │      │      │      │      │     │     │         │
//    └─────────┴──────────┴─────────┘         └──────────────────────────────────────────────┘      └──────┴──────┴──────┴─────┴─────┴─────────┘
[WIN_FN] = LAYOUT_iso_85(
  _______ , KC_BRID  , KC_BRIU , KC_TASK , KC_FILE , RGB_VAD , RGB_VAI , KC_MPRV , KC_MPLY , KC_MNXT , KC_MUTE , KC_VOLD , KC_VOLU , _______ , _______ , RGB_TOG,
  _______ , BT_HST1  , BT_HST2 , BT_HST3 , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ ,           _______ , _______,
  RGB_TOG , RGB_MOD  , RGB_VAI , RGB_HUI , RGB_SAI , RGB_SPI , _______ , _______ , _______ , _______ , _______ , _______ , _______ ,           _______ , _______,
  _______ , RGB_RMOD , RGB_VAD , RGB_HUD , RGB_SAD , RGB_SPD , _______ , _______ , _______ , _______ , _______ , _______ , _______ ,                     _______,
  _______ , _______  , _______ , _______ , _______ , _______ , BAT_LVL , NK_TOGG , _______ , _______ , _______ , _______ ,           _______ , _______ , _______,
  _______ , _______  , _______ ,                               _______                     ,           _______ , _______ , _______ , _______ , _______ , _______
),

//    ┌─────┬─────────┬─────────┬─────────┬─────────┬─────────┬─────────┬─────────┬─────────┬─────────┬─────────┬───────┬─────┬─────┬─────┬─────┐
//    │     │         │         │         │         │         │         │         │         │         │         │       │     │     │     │     │
//    ├─────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼───────┼─────┼─────┴─────┼─────┤
//    │     │         │         │         │         │         │         │         │         │         │         │       │     │           │     │
//    ├─────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼───────┼─────┼───────────┼─────┤
//    │     │         │ DE_UNDS │ DE_LBRC │ DE_RBRC │ C_CIRC  │ DE_EXLM │ DE_LABK │ DE_RABK │ DE_EQL  │ DE_AMPR │       │     │           │     │
//    ├─────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼───────┼─────┼───────────┼─────┤
//    │     │ DE_BSLS │ DE_SLSH │ DE_LCBR │ DE_RCBR │ DE_ASTR │ DE_QUES │ DE_LPRN │ DE_RPRN │ DE_SCLN │ DE_COLN │ DE_AT │     │           │     │
//    ├─────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼───────┼─────┴─────┬─────┼─────┤
//    │     │         │ DE_HASH │ DE_DLR  │ DE_PIPE │ DE_TILD │  C_GRV  │ DE_PLUS │ DE_PERC │ DE_DQUO │ DE_QUOT │       │           │     │     │
//    ├─────┼─────────┼─────────┼─────────┼─────────┴─────────┴─────────┴─────────┴─────────┼─────────┼─────────┼───────┼─────┬─────┼─────┼─────┤
//    │     │         │         │         │                                                 │         │         │       │     │     │     │     │
//    └─────┴─────────┴─────────┘         └─────────────────────────────────────────────────┘         └─────────┴───────┴─────┴─────┴─────┴─────┘
[WIN_L3] = LAYOUT_iso_85(
  _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______,
  _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ , _______ ,           _______ , _______,
  _______ , _______ , DE_UNDS , DE_LBRC , DE_RBRC , C_CIRC  , DE_EXLM , DE_LABK , DE_RABK , DE_EQL  , DE_AMPR , _______ , _______ ,           _______ , _______,
  _______ , DE_BSLS , DE_SLSH , DE_LCBR , DE_RCBR , DE_ASTR , DE_QUES , DE_LPRN , DE_RPRN , DE_SCLN , DE_COLN , DE_AT   , _______ ,                     _______,
  _______ , _______ , DE_HASH , DE_DLR  , DE_PIPE , DE_TILD , C_GRV   , DE_PLUS , DE_PERC , DE_DQUO , DE_QUOT , _______ ,           _______ , _______ , _______,
  _______ , _______ , _______ ,                               _______                     ,           _______ , _______ , _______ , _______ , _______ , _______
)
};

