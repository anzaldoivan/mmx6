/* mmx6/version_values.h -- values that differ between versions, one name per value (docs/ops/multi-version.md
 * "The difference-form rule" item 2). Each name is defined with the ordered test `#if VERSION > VER_US` (EU) /
 * `#elif VERSION < VER_US` (JP) / `#else` (US), the arms a value needs; a body uses the name and never tests VERSION
 * for a constant. Names say what the value is where that is known, otherwise `<PROG>_<US ADDR8>_<ROLE>` after the first
 * US function that uses it. JP arms: main T5.c1; overlay rows marked `JP: T5` are T6's. */
#ifndef MMX6_VERSION_VALUES_H
#define MMX6_VERSION_VALUES_H

#include "mmx6/version.h"

/* Video frames per second: NTSC 60, PAL 50. The play-time tick (D_8009741A) and the time readouts divide by it. */
#if VERSION > VER_US
#define FRAMES_PER_SECOND 50
#else
#define FRAMES_PER_SECOND 60
#endif

/* Sound sequencer tick mode for SsSetTickMode: SS_TICK60 1 (NTSC), SS_TICK50 4 (PAL). */
#if VERSION > VER_US
#define SOUND_TICK_MODE 4
#else
#define SOUND_TICK_MODE 1
#endif

/* main func_8001CC1C: the countdown it stores at +4 (frames). */
#if VERSION > VER_US
#define MAIN_8001CC1C_TIMER 0x1F4
#else
#define MAIN_8001CC1C_TIMER 0x258
#endif

/* main func_8001CF78: idle frames before the CD audio stops (`unk4 > limit`). JP as US (T5.c1). */
#if VERSION > VER_US
#define MAIN_8001CF78_IDLE_LIMIT 0x3A98
#else
#define MAIN_8001CF78_IDLE_LIMIT 0x4650
#endif

/* main func_8001DCF8: the countdown at +4 below which input is read (`t < limit`). */
#if VERSION > VER_US
#define MAIN_8001DCF8_TIMER_LIMIT 0xFB
#else
#define MAIN_8001DCF8_TIMER_LIMIT 0x12D
#endif

/* main func_800244C0: player +0x148 timer value from which it does not blink (`>= limit`). */
#if VERSION > VER_US
#define MAIN_800244C0_TIMER_BLINK 0x33
#else
#define MAIN_800244C0_TIMER_BLINK 0x3D
#endif

/* main func_80034288: player +0x148 timer set for case 6 (long) and otherwise (short). JP as US (T5.c1). */
#if VERSION > VER_US
#define MAIN_80034288_TIMER_LONG 0x190
#else
#define MAIN_80034288_TIMER_LONG 0x1E0
#endif
#if VERSION > VER_US
#define MAIN_80034288_TIMER_SHORT 0xFA
#else
#define MAIN_80034288_TIMER_SHORT 0x12C
#endif

/* The pad bit that confirms a menu choice: US/EU cross 0x40, JP circle 0x20 (main, 3.5b T5.c1). */
#if VERSION < VER_US
#define BUTTON_CONFIRM 0x20
#else
#define BUTTON_CONFIRM 0x40
#endif

/* The pad bit that leaves the weapon menu (func_80048A8C): US/EU triangle 0x10, JP cross 0x40. */
#if VERSION < VER_US
#define BUTTON_CANCEL 0x40
#else
#define BUTTON_CANCEL 0x10
#endif

/* The options menu's exit item: items 0..6 are the button map, the toggles follow, then exit (JP has one toggle
 * fewer; option_labels one entry shorter). */
#if VERSION < VER_US
#define OPTIONS_EXIT_ITEM 0xA
#else
#define OPTIONS_EXIT_ITEM 0xB
#endif

/* main init_options_menu: the header sprite's +0xE and the cursor sprite's +0xA. */
#if VERSION < VER_US
#define MAIN_8002A588_HEADER_E 0x24
#define MAIN_8002A588_CURSOR_A 0x20
#else
#define MAIN_8002A588_HEADER_E 0x20
#define MAIN_8002A588_CURSOR_A 0x10
#endif

/* main open_text_box, update_text_box: the text box's +6 (y) in the 4:3 and wide modes. JP drops US's +0x30 on
 * stage 0xD (a statement, under its own test). */
#if VERSION < VER_US
#define TEXT_BOX_Y (-0x88)
#define TEXT_BOX_Y_WIDE (-0xC0)
#else
#define TEXT_BOX_Y (-0x80)
#define TEXT_BOX_Y_WIDE (-0xE0)
#endif

/* main func_8002234C: the text arrow sprite's x (s32 word at +8) on stage 0xB. */
#if VERSION < VER_US
#define MAIN_8002234C_X_STAGE_B 0x980000
#else
#define MAIN_8002234C_X_STAGE_B 0xA80000
#endif

/* main func_8002234C: both text arrow sprites' +0x40 in the wide mode (US/EU equal to the 4:3 0x1F00). */
#if VERSION < VER_US
#define MAIN_8002234C_UNK40_WIDE 0x1E00
#else
#define MAIN_8002234C_UNK40_WIDE 0x1F00
#endif

/* main init_loading_screen and func_800146F4: the func_800144DC parts drawn on the loading screen. */
#if VERSION < VER_US
#define MAIN_8001466C_PART_COUNT 5
#else
#define MAIN_8001466C_PART_COUNT 10
#endif

/* main func_8001DA20: the sprite objects it spawns from D_800710E0. */
#if VERSION < VER_US
#define MAIN_8001DA20_OBJ_COUNT 5
#else
#define MAIN_8001DA20_OBJ_COUNT 6
#endif

/* main func_800468DC: the +0xA it sets for v < 7 (v not 0x20). */
#if VERSION < VER_US
#define MAIN_800468DC_LOW_A 0x38
#else
#define MAIN_800468DC_LOW_A 0x20
#endif

/* main fire_charged_shot: the sound play_sound_unless_low_health plays for shot types 0x12..0x14. */
#if VERSION < VER_US
#define MAIN_8003FA8C_SOUND 8
#else
#define MAIN_8003FA8C_SOUND 6
#endif

/* Stage bodies (rock_03 func_800F1904 and the copies of its kind in rock_04/05/07-11/33-40): the frame-count test
 * `t < limit` on the stage-0xC-excluded path: 90 s + 1 frame. */
#define ROCK_03_800F1904_TIME_LIMIT (90 * FRAMES_PER_SECOND + 1)

/* rock_21 func_800EBA18 and its copies: the window `(u32)(t - 0x1E) >= span` that hides background 0. JP: T5. */
#if VERSION > VER_US
#define ROCK_21_800EBA18_SHOW_SPAN 0x2E5U
#else
#define ROCK_21_800EBA18_SHOW_SPAN 0x385U
#endif

/* rock_21: the fade level the palette fades count to (func_8002B410 args, D_800F2240..44). JP: T5. */
#if VERSION > VER_US
#define ROCK_21_800E9864_FADE_LEVEL 0x50
#else
#define ROCK_21_800E9864_FADE_LEVEL 0x60
#endif

/* rock_21 func_800EC5E8 and its copies: the countdown at +4 that ends the step (`t >= limit`). JP: T5. */
#if VERSION > VER_US
#define ROCK_21_800EC5E8_TIMER 0x21
#else
#define ROCK_21_800EC5E8_TIMER 0x28
#endif

/* rock_20 func_800EE878: the byte it stores at buf[2] after copying the 3-byte header from D_800E9860 + 0x18.
 * JP: T5. */
#if VERSION > VER_US
#define ROCK_20_800EE878_HEADER_BYTE2 0x11
#else
#define ROCK_20_800EE878_HEADER_BYTE2 0x13
#endif

/* rock_18 func_800E98B0: the x of text 0x10 and the x, y of text 0x33 (JP draws text 0x34 beside it). JP: T6.c1. */
#if VERSION < VER_US
#define ROCK_18_800E98B0_TEXT_10_X 0x128
#define ROCK_18_800E98B0_TEXT_33_X 0xB4
#define ROCK_18_800E98B0_TEXT_33_Y 0xD8
#else
#define ROCK_18_800E98B0_TEXT_10_X 0x150
#define ROCK_18_800E98B0_TEXT_33_X 0xF0
#define ROCK_18_800E98B0_TEXT_33_Y 0xD3
#endif

/* rock_18 func_800EA9D0 and its kind in rock_18/rock_20 (memory card screens): the sprite's +0xA (x). JP: T6.c1. */
#if VERSION < VER_US
#define ROCK_18_800EA9D0_SPRITE_X 0xC0
#else
#define ROCK_18_800EA9D0_SPRITE_X 0xE0
#endif

/* rock_18 func_800EB15C (rock_20 func_800EC4A4): the offset of the play-time readout's separator (spawn 0xB8) from its
 * table position. JP: T6.c1. */
#if VERSION < VER_US
#define ROCK_18_800EB15C_COLON_DX 0
#define ROCK_18_800EB15C_COLON_DY 0
#else
#define ROCK_18_800EB15C_COLON_DX 5
#define ROCK_18_800EB15C_COLON_DY 2
#endif

/* rock_18 func_800EC114 (rock_20 func_800ED45C), the save summary: the icon offsets from their table x, y; the part
 * marks' offsets (US x - 2, y + 0xFFFC); the y of the two count labels, of the first and second rows, and of the time
 * label. JP: T6.c1. */
#if VERSION < VER_US
#define ROCK_18_800EC114_ICON_DX 0xC
#define ROCK_18_800EC114_ICON_DY 8
#define ROCK_18_800EC114_PART_DX 0
#define ROCK_18_800EC114_PART_DY 0
#define ROCK_18_800EC114_LABEL_Y 0x60
#define ROCK_18_800EC114_ROW_Y 0x95
#define ROCK_18_800EC114_ROW2_Y 0xA5
#define ROCK_18_800EC114_TIME_LABEL_Y 0x91
#else
#define ROCK_18_800EC114_ICON_DX 0xA
#define ROCK_18_800EC114_ICON_DY 4
#define ROCK_18_800EC114_PART_DX 2
#define ROCK_18_800EC114_PART_DY 0xFFFC
#define ROCK_18_800EC114_LABEL_Y 0x5E
#define ROCK_18_800EC114_ROW_Y 0x93
#define ROCK_18_800EC114_ROW2_Y 0xA3
#define ROCK_18_800EC114_TIME_LABEL_Y 0x8F
#endif

/* rock_18 func_800EF548 (rock_20 func_800F22E8): the x offset left of the object for i < 4. JP: T6.c1. */
#if VERSION < VER_US
#define ROCK_18_800EF548_X_SHIFT 10
#else
#define ROCK_18_800EF548_X_SHIFT 4
#endif

/* rock_18 func_800EF9F8 (rock_20 func_800F2798): the +0xE (y) for id 0xBE and otherwise. JP: T6.c1. */
#if VERSION < VER_US
#define ROCK_18_800EF9F8_Y_BE 0x68
#define ROCK_18_800EF9F8_Y 0xD8
#else
#define ROCK_18_800EF9F8_Y_BE 0x64
#define ROCK_18_800EF9F8_Y 0xD4
#endif

/* rock_18 func_800EFDE4 (rock_20 func_800F2B84): the +0x40 of the non-zero kinds (the zero kind's 0x1900 is equal).
 * JP: T6.c1. */
#if VERSION < VER_US
#define ROCK_18_800EFDE4_UNK40 0x1E00
#else
#define ROCK_18_800EFDE4_UNK40 0x1F00
#endif

/* rock_18 func_800F0218 (rock_20 func_800F2FB8): the x offset of the follower from its parent's +0xA. JP: T6.c1. */
#if VERSION < VER_US
#define ROCK_18_800F0218_X_OFFSET 0xF0
#else
#define ROCK_18_800F0218_X_OFFSET 0xF8
#endif

/* rock_18 func_800F03E4, func_800F05C4, func_800F0618 (and rock_20's copies): the cursor's +0xE is its table y minus
 * this. JP: T6.c1. */
#if VERSION < VER_US
#define ROCK_18_800F03E4_Y_SHIFT 0
#else
#define ROCK_18_800F03E4_Y_SHIFT 3
#endif

/* rock_20: the offset from the data run D_800F366C to the variables after it (US D_800F48EC); the code reaches them as
 * D_800F366C + this + n. JP's run is 8 bytes shorter. JP: T6.c1. */
#if VERSION < VER_US
#define ROCK_20_800F366C_VARS 0x1278
#else
#define ROCK_20_800F366C_VARS 0x1280
#endif

/* rock_20 func_800E98E0: the x func_800F02A0 draws text 0xF4 at. JP: T6.c1. */
#if VERSION < VER_US
#define ROCK_20_800E98E0_TEXT_F4_X 0x1B5
#else
#define ROCK_20_800E98E0_TEXT_F4_X 0x1B0
#endif

/* rock_20 func_800E9E34: the y offset of the part texts above their row (D_800F3920 entry minus this). JP: T6.c1. */
#if VERSION < VER_US
#define ROCK_20_800E9E34_TEXT_Y_SHIFT 0
#else
#define ROCK_20_800E9E34_TEXT_Y_SHIFT 4
#endif

/* rock_20 func_800EF748, func_800EF8C4: the y of texts 0x21 and 0x23 (JP has no text 0x29 beside 0x21). JP: T6.c1. */
#if VERSION < VER_US
#define ROCK_20_800EF748_TEXT_21_Y 0x80
#define ROCK_20_800EF748_TEXT_23_Y 0xA8
#else
#define ROCK_20_800EF748_TEXT_21_Y 0x7A
#define ROCK_20_800EF748_TEXT_23_Y 0xAC
#endif

/* rock_20 memcard_write_save_file: the bytes of the save title (Shift-JIS, D_800E9890 at rodata +0x30) it copies to
 * the file header +4. JP: T6.c1. */
#if VERSION < VER_US
#define ROCK_20_800EE4C0_TITLE_SIZE 35
#else
#define ROCK_20_800EE4C0_TITLE_SIZE 19
#endif

/* rock_20 func_800EC1F4, func_800EFA04, func_800F0840: the x func_800F02A0 draws texts 0x94/0x95 at. JP: T6.c1. */
#if VERSION < VER_US
#define ROCK_20_800EC1F4_TEXT_X 0xF4
#else
#define ROCK_20_800EC1F4_TEXT_X 0x11C
#endif

/* rock_01 start_rekkoha: the voice play_sound_unless_low_health plays (retail JP li a1,10 at 801EA72C). JP: T6.c2. */
#if VERSION < VER_US
#define ROCK_01_REKKOHA_VOICE 10
#else
#define ROCK_01_REKKOHA_VOICE 7
#endif

/* rock_38: the bytes JP drops from the data run D_800FE82C (two pointer-table entries at US 0x800FEDA8/AC, the
 * deleted func_800FE1FC/func_800FE234); code reaching past them subtracts it (retail sh 0xEE5A at 800FB434). JP: T6.c2. */
#if VERSION < VER_US
#define ROCK_38_800FE82C_CUT 8
#else
#define ROCK_38_800FE82C_CUT 0
#endif

/* rock_16 func_800EFF60: added to the D_800F16C8 y (retail addiu 183 at 800F15FC). JP: T6.c2. */
#if VERSION < VER_US
#define ROCK_16_800EFF60_Y 0xB7
#else
#define ROCK_16_800EFF60_Y 0xB1
#endif

#endif
