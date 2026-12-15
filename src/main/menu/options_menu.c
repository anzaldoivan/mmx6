#include "common.h"
#include "mmx6/version_values.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

M2C_UNK func_800139A0(s8);
void func_8001FE74(void);
s8* func_8002C590(void);

extern u8 option_labels[];
extern u8 option_cursors[];
#include "mmx6/state.h"
extern struct X4_EngineObj g_playthrough_state;

// 0x8002A588 init_options_menu: options list display and toggles.
// basis: community tweaks-index.tsv:292
// callers: none known
void init_options_menu(void) {
    s8* p;
    u8* t;
    u8 v;

    p = func_8002C590();
    if (p != 0) {
        p[0] = 1;
        p[1] = 0;
        p[2] = 0x20;
        p[0x47] = 0;
        *(s16*)(p + 0xE) = MAIN_8002A588_HEADER_E;
    }
    p = func_8002C590();
    if (p != 0) {
        p[0] = 1;
        p[1] = 0;
        p[2] = -1;
        *(s16*)(p + 0xA) = MAIN_8002A588_CURSOR_A;
        *(u8**)(p + 0x50) = option_cursors;
    }
    t = option_labels;
    if (*t != 0xFF) {
        do {
            p = func_8002C590();
            if (p != 0) {
                p[0] = 1;
                p[1] = 0;
                p[2] = 0x10;
                p[0x47] = t[0];
                *(s16*)(p + 0xE) = t[1];
                p[7] = t[2];
            }
            t += 3;
        } while (*t != 0xFF);
    }
    t = option_cursors;
    while (t[0] != 0xFF) {
        p = func_8002C590();
        if (p != 0) {
            p[0] = 1;
            p[1] = 0;
            p[2] = t[1];
            *(s16*)(p + 0xE) = t[0];
        }
        v = t[1];
        t += 2;
        if (v == OPTIONS_EXIT_ITEM - 1) {
            break;
        }
    }
    p = func_8002C590();
    if (p != 0) {
        p[0] = 1;
        p[1] = 0;
        p[2] = -2;
    }
    func_8001FE74();
    {
        u8* e = (u8*)&g_playthrough_state;
        D_80097420.transition.selection = 0;
        g_temp_options = e[0xC9];
    }
    ((void (*)(s8))func_800139A0)(0x20);
    D_800E4188++;
}
