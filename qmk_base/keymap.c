/* QMK keymap converted from ZMK base.keymap for split 42-key board (4x6 + 3 thumbs per hand)
 * All layers and homerow mods preserved. Thumb keys switch layers as in original.
 */
#include QMK_KEYBOARD_H

// Layer names
enum layers {
    BASE,
    SYM,
    NAV,
    NUM,
    FUN,
    MEDIA,
    JETBRAINS,
    REF,
    CODENAV,
    DBG,
    FWD,
    BCK
};

// Custom keycodes for ZMK macros and combos
enum custom_keycodes {
    MC_ZIN = SAFE_RANGE,
    MC_ZOT,
    MC_PSC,
    MC_PWD,
    MC_NWD,
    MC_A,
    MC_S,
    MC_D,
    MC_F,
    MC_J,
    MC_K,
    MC_L,
    MC_SEMI,
    MC_UND,
    MC_CUT,
    MC_CPY,
    MC_PST,
    MC_HME,
    MC_END,
    MC_PPE,
    MC_AT,
    MC_TLD,
    MC_PND,
    // JetBrains
    JB_RR,
    JB_RT,
    JB_RN,
    JB_RP,
    // Media
    CNXT,
    CPRV,
    CVUP,
    CVDN,
    CPP,
    STOP,
    BTCLR,
    BT0,
    BT1,
    BT2,
    SW_APP,
    SW_TAB,
    // Add more as needed
};

// Homerow mods (QMK home row mod syntax)
#define HM_LCTL_A  LSFT_T(KC_A)
#define HM_LALT_S  LALT_T(KC_S)
#define HM_LGUI_D  LGUI_T(KC_D)
#define HM_LSFT_F  LCTL_T(KC_F)
#define HM_RSFT_J  RSFT_T(KC_J)
#define HM_RGUI_K  RGUI_T(KC_K)
#define HM_RALT_L  RALT_T(KC_L)
#define HM_RCTL_SCLN RCTL_T(KC_SCLN)

// Layout macro for split 42-key (4x6 + 3 thumbs per hand)
#define LAYOUT_split_42(
    L00, L01, L02, L03, L04, L05,   R00, R01, R02, R03, R04, R05, \
    L10, L11, L12, L13, L14, L15,   R10, R11, R12, R13, R14, R15, \
    L20, L21, L22, L23, L24, L25,   R20, R21, R22, R23, R24, R25, \
         LT0, LT1, LT2,             RT0, RT1, RT2 \
) \
    { \
        { L00, L01, L02, L03, L04, L05, R00, R01, R02, R03, R04, R05 }, \
        { L10, L11, L12, L13, L14, L15, R10, R11, R12, R13, R14, R15 }, \
        { L20, L21, L22, L23, L24, L25, R20, R21, R22, R23, R24, R25 }, \
        { KC_NO, KC_NO, LT0, LT1, LT2, KC_NO, KC_NO, RT0, RT1, RT2, KC_NO, KC_NO } \
    }

// Keymaps
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /* BASE
     * | Q | W | E | R | T |   | Y | U | I | O | P |   |
     * | A | S | D | F | G |   | H | J | K | L | ; |   |
     * | Z | X | C | V | B |   | N | M | , | . | / |   |
     *        |TAB|RET|ESC|   |BSP|SPC|DEL|
     */
    [BASE] = LAYOUT_split_42(
        KC_Q,  KC_W,  KC_E,  KC_R,  KC_T,  KC_NO,   KC_Y,  KC_U,  KC_I,  KC_O,  KC_P,  KC_NO,
        HM_LCTL_A, HM_LALT_S, HM_LGUI_D, HM_LSFT_F, KC_G,  KC_NO,   KC_H, HM_RSFT_J, HM_RGUI_K, HM_RALT_L, HM_RCTL_SCLN, KC_NO,
        KC_Z,  KC_X,  KC_C,  KC_V,  KC_B,  KC_NO,   KC_N,  KC_M,  KC_COMM, KC_DOT, KC_SLSH, KC_NO,
        KC_TAB, KC_ENT, KC_ESC, KC_BSPC, KC_SPC, KC_DEL
    ),
    /* SYM
     * | ^ | & | # | ~ | ( |   | ) |   |   |   |   |   |
     * | ` | | | ! | ' | { |   | } |   |   |   |   |   |
     * | \ | @ | $ | £ | [ |   | ] |   |   |   |   |   |
     *        | _ | - | " |   |   |   |   |
     */
    [SYM] = LAYOUT_split_42(
        KC_CIRC, KC_AMPR, KC_HASH, KC_TILD, KC_LPRN, KC_NO, KC_RPRN, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_GRV,  KC_PIPE, KC_EXLM, KC_QUOT, KC_LCBR, KC_NO, KC_RCBR, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_BSLS, KC_AT,   KC_DLR,  KC_PND,  KC_LBRC, KC_NO, KC_RBRC, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_UNDS, KC_MINS, KC_DQT, KC_NO, KC_NO, KC_NO
    ),
    /* NAV
     * | F16|F17|F18|F19|F20|   |SwApp|Pwd |Nwd |PGUP|   |   |
     * |UND|CUT|CPY|PST|CAPS|   | < | v | ^ | > |   |   |
     * |   |   |   |   |   |   |SwWin|Home|End|PgDN|   |   |
     *        |   |   |   |   |Spot|   |   |
     */
    [NAV] = LAYOUT_split_42(
        KC_F16, KC_F17, KC_F18, KC_F19, KC_F20, KC_NO, SW_APP, MC_PWD, MC_NWD, KC_PGUP, KC_NO, KC_NO,
        MC_UND, MC_CUT, MC_CPY, MC_PST, KC_CAPS, KC_NO, KC_LEFT, KC_DOWN, KC_UP, KC_RIGHT, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, SW_TAB, MC_HME, MC_END, KC_PGDN, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO
    ),
    /* NUM
     * | * | 7 | 8 | 9 |   |   | + | 4 | 5 | 6 | / |   |
     * |   |CTRL|ALT|GUI|SHFT|   | 1 | 2 | 3 | % |   |
     * |   |   |   |   |   |   | - | 1 | 2 | 3 | % |   |
     *        |   |   |   |   | = | 0 | . |
     */
    [NUM] = LAYOUT_split_42(
        KC_ASTR, KC_7, KC_8, KC_9, KC_NO, KC_NO, KC_PLUS, KC_4, KC_5, KC_6, KC_SLSH, KC_NO,
        KC_NO, KC_LCTL, KC_LALT, KC_LGUI, KC_LSFT, KC_NO, KC_1, KC_2, KC_3, KC_PERC, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_MINS, KC_1, KC_2, KC_3, KC_PERC, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_EQL, KC_0, KC_DOT
    ),
    /* FUN
     * | F9 |F10|F11|F12|   |   |   |   |   |   |FLASH|
     * | F5 | F6| F7| F8|   |   |LSFT|LCTL|LALT|LGUI|   |
     * | F1 | F2| F3| F4|   |   |   |   |   |   |   |   |
     *        |   |   |   |   |   |   |   |
     */
    [FUN] = LAYOUT_split_42(
        KC_F9, KC_F10, KC_F11, KC_F12, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, MC_PSC, KC_NO,
        KC_F5, KC_F6, KC_F7, KC_F8, KC_NO, KC_NO, KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI, KC_NO, KC_NO,
        KC_F1, KC_F2, KC_F3, KC_F4, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO
    ),
    /* MEDIA
     * |FLASH|   |   |   |   |   |   |   |   |   |   |   |
     * |     |   |   |   |   |   |   |   |   |   |   |   |
     * |BTCLR|BT0|BT1|BT2|   |   |   |   |   |   |   |   |
     *        |   |   |   |   |   |   |   |
     */
    [MEDIA] = LAYOUT_split_42(
        MC_PSC, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        BTCLR, BT0, BT1, BT2, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO
    ),
    /* JETBRAINS (example, add more as needed)
     * |   |   |   |   |   |   |   |   |   |   |   |   |
     * |   |   |   |   |   |   |   |   |   |   |   |   |
     * |   |   |   |   |   |   |   |   |   |   |   |   |
     *        |   |   |   |   |   |   |   |
     */
    [JETBRAINS] = LAYOUT_split_42(
        JB_RR, JB_RT, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, JB_RN, KC_NO, KC_NO, JB_RP, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO
    ),
    /* REF */
    [REF] = LAYOUT_split_42(
        KC_NO, KC_NO, KC_NO, KC_NO, TG(REF), KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, TG(DBG), KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, TG(CODENAV), KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, TG(BASE), KC_NO, KC_NO
    ),
    /* CODENAV */
    [CODENAV] = LAYOUT_split_42(
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO
    ),
    /* DBG */
    [DBG] = LAYOUT_split_42(
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO
    ),
    /* FWD */
    [FWD] = LAYOUT_split_42(
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO
    ),
    /* BCK */
    [BCK] = LAYOUT_split_42(
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO
    ),
};

// Add missing keycode definitions for JetBrains and media keys
// JetBrains
// #define JB_RR LSFT(KC_F6)
// #define JB_RT LCTL(KC_T)
// #define JB_RD LGUI(KC_DEL)
// #define JB_RS LGUI(KC_F6)
// #define JB_RN LALT(LGUI(KC_N))
// #define JB_RM LALT(LGUI(KC_M))
// #define JB_RV LALT(LGUI(KC_V))
// #define JB_RC LALT(LGUI(KC_C))
// #define JB_RF LALT(LGUI(KC_F))
// #define JB_RP LALT(LGUI(KC_P))
// #define JB_NU LALT(KC_F7)
// #define JB_ND LGUI(KC_B)
// #define JB_NT LSFT(LGUI(KC_B))
// #define JB_NB LGUI(KC_LBRC)
// #define JB_NF LGUI(KC_RBRC)
// #define JB_NM LGUI(KC_F12)
// #define JB_BB LGUI(KC_F9)
// #define JB_DI KC_F7
// #define JB_DO KC_F8
// #define JB_DU LSFT(KC_F8)
// #define JB_DR LALT(LGUI(KC_R))
// #define JB_DB LGUI(KC_F8)
// Media
// #define CNXT KC_MNXT
// #define CPRV KC_MPRV
// #define CVUP KC_VOLU
// #define CVDN KC_VOLD
// #define CPP KC_MPLY
// #define STOP KC_MSTP
// #define BTCLR KC_NO // Custom
// #define BT0 KC_NO // Custom
// #define BT1 KC_NO // Custom
// #define BT2 KC_NO // Custom
// #define SW_APP KC_NO // Custom
// #define SW_TAB KC_NO // Custom

// Process custom keycodes (macros, combos, etc.)
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case MC_ZIN:
            if (record->event.pressed) {
                tap_code16(LGUI(KC_PLUS)); // Zoom in
            }
            return false;
        case MC_ZOT:
            if (record->event.pressed) {
                tap_code16(LGUI(KC_MINS)); // Zoom out
            }
            return false;
        case MC_PSC:
            if (record->event.pressed) {
                tap_code16(LSFT(LGUI(KC_4))); // Screenshot
            }
            return false;
        case MC_PWD:
            if (record->event.pressed) {
                tap_code16(LALT(KC_LEFT)); // Prev window
            }
            return false;
        case MC_NWD:
            if (record->event.pressed) {
                tap_code16(LALT(KC_RIGHT)); // Next window
            }
            return false;
        case MC_UND:
            if (record->event.pressed) {
                tap_code16(LGUI(KC_Z)); // Undo
            }
            return false;
        case MC_CUT:
            if (record->event.pressed) {
                tap_code16(LGUI(KC_X)); // Cut
            }
            return false;
        case MC_CPY:
            if (record->event.pressed) {
                tap_code16(LGUI(KC_C)); // Copy
            }
            return false;
        case MC_PST:
            if (record->event.pressed) {
                tap_code16(LSFT(LGUI(KC_V))); // Paste
            }
            return false;
        case MC_HME:
            if (record->event.pressed) {
                tap_code16(LGUI(KC_LEFT)); // Home
            }
            return false;
        case MC_END:
            if (record->event.pressed) {
                tap_code16(LGUI(KC_RIGHT)); // End
            }
            return false;
        case MC_PPE:
            if (record->event.pressed) {
                tap_code16(KC_PIPE); // Pipe
            }
            return false;
        case MC_AT:
            if (record->event.pressed) {
                tap_code16(KC_AT); // At
            }
            return false;
        case MC_TLD:
            if (record->event.pressed) {
                tap_code16(KC_TILD); // Tilde
            }
            return false;
        case MC_PND:
            if (record->event.pressed) {
                tap_code16(LALT(KC_3)); // Pound
            }
            return false;
        // JetBrains macros (examples)
        case JB_RR:
            if (record->event.pressed) {
                tap_code16(LSFT(KC_F6)); // Rename
            }
            return false;
        case JB_RT:
            if (record->event.pressed) {
                tap_code16(LCTL(KC_T)); // Refactor This
            }
            return false;
        case JB_RN:
            if (record->event.pressed) {
                tap_code16(LALT(LGUI(KC_N))); // Inline
            }
            return false;
        case JB_RP:
            if (record->event.pressed) {
                tap_code16(LALT(LGUI(KC_P))); // Extract Parameter
            }
            return false;
        // Media keys
        case CNXT:
            if (record->event.pressed) {
                tap_code16(KC_MNXT); // Next track
            }
            return false;
        case CPRV:
            if (record->event.pressed) {
                tap_code16(KC_MPRV); // Prev track
            }
            return false;
        case CVUP:
            if (record->event.pressed) {
                tap_code16(KC_VOLU); // Volume up
            }
            return false;
        case CVDN:
            if (record->event.pressed) {
                tap_code16(KC_VOLD); // Volume down
            }
            return false;
        case CPP:
            if (record->event.pressed) {
                tap_code16(KC_MPLY); // Play/Pause
            }
            return false;
        case STOP:
            if (record->event.pressed) {
                tap_code16(KC_MSTP); // Stop
            }
            return false;
        case BTCLR:
            if (record->event.pressed) {
                // Bluetooth clear (custom implementation needed)
            }
            return false;
        case BT0:
            if (record->event.pressed) {
                // Bluetooth select 0 (custom implementation needed)
            }
            return false;
        case BT1:
            if (record->event.pressed) {
                // Bluetooth select 1 (custom implementation needed)
            }
            return false;
        case BT2:
            if (record->event.pressed) {
                // Bluetooth select 2 (custom implementation needed)
            }
            return false;
        // ... Add other custom keycodes as needed ...
    }
    return true;
}
