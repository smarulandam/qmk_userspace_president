#include QMK_KEYBOARD_H
#include "graphics/display.h"
#include "graphics/image_1.qgf.h"
#include "graphics/image_2.qgf.h"
#include "graphics/image_3.qgf.h"

enum layers {
    _QWERTY,
    _NAVIGATION,
    _NUMPAD,
    _SYMBOLS,
    _ADJUST,
};

/*
 * MO(layer) — activates the layer while held, goes back when released.
 * LT(layer, key) — activates the layer when held, sends the key when tapped.
 */
#define NAV     MO(_NAVIGATION)          // hold = Navigation layer
#define NUMS    MO(_NUMPAD)              // hold = Numpad layer
#define SYMBS   MO(_SYMBOLS)             // hold = Symbols layer
#define FUNCS   MO(_FUNCTIONS)           // hold = Functions layer
#define ADJS    MO(_ADJUST)              // hold = Adjust layer (RGB controls)
#define NUM_TAB LT(_NUMPAD, KC_TAB)      // hold = Numpad layer, tap = Tab
#define QUO_FUN LT(_FUNCTIONS, KC_QUOT)  // hold = Functions layer, tap = '

/*
 * SFT_T(key) — sends Shift when held, sends the key when tapped.
 */
#define LCAPS SFT_T(KC_CAPS)   // hold = Left Shift, tap = Caps Lock
#define RCAPS RSFT_T(KC_CAPS)  // hold = Right Shift, tap = Caps Lock

// List of available key codes https://docs.qmk.fm/keycodes
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /*
     * ,-----------------------------------------.                    ,-----------------------------------------.
     * |  ~   |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  | BSPC |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * | ESC  |   Q  |   W  |   E  |   R  |   T  |                    |   Y  |   U  |   I  |   O  |   P  | BSPC |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |NUMTAB|   A  |   S  |   D  |   F  |   G  |                    |   H  |   J  |   K  |   L  |   ;  |ENTER |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |LCAPS |   Z  |   X  |   C  |   V  |   B  |-------|    |-------|   N  |   M  |   ,  |   .  |   /  |RCAPS |
     * `-----------------------------------------/      /      \      \-----------------------------------------'
     *                          |LCTRL | NAV  | /Space /        \Enter \  |SYMBS | RALT |
     *                          |      |      |/      /          \      \ |      |      |
     *                          `--------------------'            '------''-------------'
     */
    [_QWERTY] = LAYOUT(
        KC_TILD,    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                        KC_6,    KC_7,    KC_8,    KC_9,    KC_0, KC_BSPC,
         KC_ESC,    KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                        KC_Y,    KC_U,    KC_I,    KC_O,    KC_P, KC_BSPC,
        NUM_TAB,    KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                        KC_H,    KC_J,    KC_K,    KC_L, KC_SCLN,KC_ENTER,
          LCAPS,    KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,                        KC_N,    KC_M, KC_COMM,  KC_DOT, KC_SLSH,   RCAPS,
                                            KC_LCTL,     NAV,   KC_SPC,   KC_ENT,   SYMBS, KC_RALT
    ),

    /*
     * ,-----------------------------------------.                    ,-----------------------------------------.
     * |  F1  |  F2  |  F3  |  F4  |  F5  |  F6  |                    |  F7  |  F8  |  F9  |  F10 |  F11 |  F12 |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |      |      |      |      |      |      |                    |      |      |  Up  |      |      |      |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |      |      |LCTRL | LALT |LSHIFT|      |                    |      | Left | Down |Right |      |      |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |      |      |      |      |      |      |-------|    |-------|      |      |      |      |      |      |
     * `-----------------------------------------/      /      \      \-----------------------------------------'
     *                          | ADJ  |      | /Space /        \Enter \  | DEL  |BACKSP|
     *                          |      |      |/      /          \      \ |      |      |
     *                          `--------------------'            '------''-------------'
     */
    [_NAVIGATION] = LAYOUT(
          KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,                       KC_F7,   KC_F8,   KC_F9,  KC_F10,  KC_F11,  KC_F12,
        _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                     XXXXXXX, XXXXXXX,   KC_UP, XXXXXXX, XXXXXXX, _______,
        _______, XXXXXXX, KC_LCTL, KC_LALT, KC_LSFT, XXXXXXX,                     XXXXXXX, KC_LEFT, KC_DOWN, KC_RGHT, XXXXXXX, _______,
        _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                                               ADJS, XXXXXXX, _______,   _______,  KC_DEL, KC_BSPC
    ),

    /*
     * ,-----------------------------------------.                    ,-----------------------------------------.
     * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |      |      |      |    - |    + |    = |                    |      |    7 |    8 |    9 |      |      |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |      |      |      |    * |    / |    % |                    |      |    4 |    5 |    6 |      |      |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |      |      |      |    ^ |    , |    . |-------|    |-------|      |    1 |    2 |    3 |      |      |
     * `-----------------------------------------/      /      \      \-----------------------------------------'
     *                          |      |      | /Space /        \Enter \  |    0 |    . |
     *                          |      |      |/      /          \      \ |      |      |
     *                          `--------------------'            '------''-------------'
     */
    [_NUMPAD] = LAYOUT(
        _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
        _______, XXXXXXX, XXXXXXX, KC_MINS, KC_PLUS,  KC_EQL,                     XXXXXXX,    KC_7,    KC_8,    KC_9, XXXXXXX, _______,
        _______, XXXXXXX, XXXXXXX, KC_ASTR, KC_PSLS, KC_PERC,                     XXXXXXX,    KC_4,    KC_5,    KC_6, XXXXXXX, _______,
        _______, XXXXXXX, XXXXXXX, KC_CIRC, KC_COMM,  KC_DOT,                     XXXXXXX,    KC_1,    KC_2,    KC_3, XXXXXXX, _______,
                                            XXXXXXX, XXXXXXX, _______,   _______,    KC_0,  KC_DOT
    ),


    /*
     * ,-----------------------------------------.                    ,-----------------------------------------.
     * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |      |      |      |    ( |    ) |    # |                    |    ! |    & |    | |    / |    \ |      |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |      |      |      |    { |    } |    @ |                    |    $ |    = |    - |    _ |    ` | DEL  |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |      |      |      |    [ |    ] |      |-------|    |-------|    + |    - |    < |    > |    ~ |    ? |
     * `-----------------------------------------/      /      \      \-----------------------------------------'
     *                          |      |      | /SPACE /        \ENTER \  |      |      |
     *                          |      |      |/      /          \      \ |      |      |
     *                          `--------------------'            '------''-------------'
     */
    [_SYMBOLS] = LAYOUT(
        _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        _______, XXXXXXX, XXXXXXX, KC_LPRN, KC_RPRN, KC_HASH,                     KC_EXLM, KC_AMPR, KC_PIPE, KC_PSLS, KC_BSLS, _______,
        _______, XXXXXXX, XXXXXXX, KC_LCBR, KC_RCBR,   KC_AT,                      KC_DLR,  KC_EQL, KC_PMNS, KC_UNDS,  KC_GRV,  KC_DEL,
        _______, XXXXXXX, XXXXXXX, KC_LBRC, KC_RBRC, XXXXXXX,                     KC_PLUS,KC_MINUS, KC_LABK, KC_RABK, KC_TILD, KC_QUES,
                                            XXXXXXX, XXXXXXX, _______,   _______, XXXXXXX, XXXXXXX
    ),

    /*
     * ,-----------------------------------------.                    ,-----------------------------------------.
     * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |      |      |      |      |      |      |                    |      |      |RGB ON| HUE+ | SAT+ | VAL+ |
     * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
     * |      |      |      |      |      |      |-------|    |-------|      |      | MODE | HUE- | SAT- | VAL- |
     * `-----------------------------------------/      /      \      \-----------------------------------------'
     *                          |      |      | /SPACE /        \ENTER \  |      |      |
     *                          |      |      |/      /          \      \ |      |      |
     *                          `--------------------'            '------''-------------'
     */
    [_ADJUST] = LAYOUT(
        _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                     XXXXXXX, XXXXXXX, UG_TOGG, UG_HUEU, UG_SATU, UG_VALU,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                     XXXXXXX, XXXXXXX, UG_NEXT, UG_HUED, UG_SATD, UG_VALD,
                                            XXXXXXX, XXXXXXX, _______,   _______, XXXXXXX, XXXXXXX
    )
 };


static painter_image_handle_t images[3];      // the 3 photos loaded into memory
static uint8_t                current_image  = 0;    // which photo is showing right now
static uint32_t               last_switch_ms = 0;    // when the current photo appeared
static bool                   slideshow_done = false; // true once all photos have been shown
static bool                   first_task     = true;  // used to skip the kb splash on first tick

/*
 * Forces the correct RGB color on every boot, ignoring whatever was saved
 * before. Change the numbers here to pick a different color — they match
 * the values in config.h (HUE, SAT, VAL).
 */
void keyboard_post_init_user(void) {
    rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
    rgb_matrix_sethsv_noeeprom(148, 210, 120);
}

/*
 * Runs once when the keyboard starts up. Loads the 3 photos into memory
 * and tells the keyboard to also run its own init (needed for the default
 * Reverb UI that appears after the slideshow).
 */
bool display_init_user(void) {
    images[0] = qp_load_image_mem(gfx_image_1);
    images[1] = qp_load_image_mem(gfx_image_2);
    images[2] = qp_load_image_mem(gfx_image_3);
    last_switch_ms = timer_read32(); // record boot time for splash duration tracking
    return true;
}

/*
 * Runs every 100ms. Drives the photo slideshow — shows each photo for
 * 10 seconds, then hands control over to the default Reverb UI
 * (which shows WPM, scan rate, key counter and a clock).
 *
 * To change how long each photo stays on screen, edit the 10000 below
 * (value is in milliseconds, so 10000 = 10 seconds).
 */
bool display_task_user(void) {
    if (slideshow_done) {
        return true; // let the default Reverb UI draw
    }

    /*
     * Keep showing the splash until SPLASH_DURATION_MS has passed, then
     * switch to the first photo. Increase SPLASH_DURATION_MS in config.h
     * to show the splash longer.
     */
    if (first_task) {
        if (timer_elapsed32(last_switch_ms) < SPLASH_DURATION_MS) {
            return false;
        }

        qp_drawimage(reverb_display, 0, 0, images[0]);
        qp_flush(reverb_display);
        last_switch_ms = timer_read32();
        first_task     = false;
        return false;
    }

    if (timer_elapsed32(last_switch_ms) >= 10000) {
        current_image++;
        if (current_image >= 3) {
            // All photos shown. Clear the off-screen buffer so the Reverb UI
            // draws cleanly on its first frame.
            qp_rect(reverb_surface, 0, 0, 239, 239, 0, 0, 0, true);
            slideshow_done = true;
            return true;
        }
        
        qp_drawimage(reverb_display, 0, 0, images[current_image]);
        qp_flush(reverb_display);
        last_switch_ms = timer_read32();
    }

    return false;
}
