// rolefeed (3.1 T4): func_800ECDD4 of src/rock_03/E9860.c
// clang-format off

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
extern s32 D_800741FC[];
extern M2C_UNK D_8007433C;
extern struct X4_PlayerObj g_Player;
extern M2C_UNK D_800F76EC;
extern M2C_UNK D_800F76F0;
extern M2C_UNK D_800F76F4;
extern M2C_UNK D_800F76F8;
extern M2C_UNK D_800F76FC;

void func_800ECDD4(void* arg0) {
    s32 angle;
    s32 vel;
    s32 t;
    struct X4_PlayerObj* pl;
    s32 sel;

    M2C_FIELD(arg0, u8*, 0x16) = 5;
    sel = M2C_FIELD(arg0, s8*, 0x2);
    M2C_FIELD(arg0, u8*, 0x6) = 0;
    M2C_FIELD(arg0, s16*, 0x8C) = 0;
    M2C_FIELD(arg0, u8*, 0x4) += 1;
    if (sel == 0) {
        u8 dir0;
        s32 x0;
        set_animation(arg0, 7);
        play_sound(2, 0x3E, arg0);
        dir0 = M2C_FIELD(arg0, u8*, 0x15);
        x0 = 0xFFFD0000;
        if (dir0 != 0) {
            x0 = 0x30000;
        }
        M2C_FIELD(arg0, s32*, 0x20) = x0;
        x0 = M2C_FIELD(arg0, s16*, 0xA);
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        if (dir0 != 0) {
            x0 += 0x10;
        } else {
            x0 -= 0x10;
        }
        M2C_FIELD(arg0, s16*, 0xA) = x0;
        x0 = 6;
        M2C_FIELD(arg0, u8*, 0x60) = x0;
        M2C_FIELD(arg0, void**, 0x68) = 0;
        M2C_FIELD(arg0, void**, 0x50) = &D_800F76EC;
        M2C_FIELD(arg0, void**, 0x54) = &D_800F76F0;
        M2C_FIELD(arg0, void**, 0x58) = &D_8007433C;
        M2C_FIELD(arg0, u8*, 0x5) = 0;
    } else if (sel == 1) {
        u8 dir1;
        s32 x1;
        s32 nx1;
        s32 px;
        s32 m;
        set_animation(arg0, 7);
        play_sound(2, 0x3E, arg0);
        pl = &g_Player;
        px = M2C_FIELD(pl, s16*, 0xA);
        angle = ratan2(M2C_FIELD(pl, s16*, 0xE) - M2C_FIELD(arg0, s16*, 0xE),
                       px - M2C_FIELD(arg0, s16*, 0xA));
        t = rcos(angle);
        nx1 = t * 16;
        M2C_FIELD(arg0, s32*, 0x20) = (t << 6) + nx1;
        t = -rsin(angle);
        nx1 = t << 4;
        t = (t << 6) + nx1;
        M2C_FIELD(arg0, s32*, 0x24) = t;
        {
            t = M2C_FIELD(arg0, u8*, 0x15);
            x1 = M2C_FIELD(arg0, s16*, 0xA);
            if (t == 0) {
                t = x1 - 0x10;
            } else {
                t = x1 + 0x10;
            }
            M2C_FIELD(arg0, s16*, 0xA) = t;
            t = 6;
            M2C_FIELD(arg0, u8*, 0x60) = t;
        }
        M2C_FIELD(arg0, void**, 0x50) = &D_800F76EC;
        M2C_FIELD(arg0, void**, 0x54) = &D_800F76F0;
        M2C_FIELD(arg0, void**, 0x68) = 0;
        M2C_FIELD(arg0, void**, 0x58) = &D_8007433C;
        {
            s32 st = 1;
            M2C_FIELD(arg0, u8*, 0x5) = st;
        }
    } else if (sel == 2) {
        u8 dir2;
        s32 x2;
        s32 nx2;
        set_animation(arg0, 6);
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        nx2 = 0xFFFE8000;
        M2C_FIELD(arg0, s32*, 0x24) = nx2;
        if (D_800CCF38 >= 2) {
            M2C_FIELD(arg0, s32*, 0x24) = 0xFFFD0000;
        }
        nx2 = M2C_FIELD(arg0, u8*, 0x15);
        x2 = M2C_FIELD(arg0, s16*, 0xA);
        if (nx2 == 0) {
            nx2 = x2 - 0x20;
        } else {
            nx2 = x2 + 0x20;
        }
        M2C_FIELD(arg0, s16*, 0xA) = nx2;
        M2C_FIELD(arg0, u8*, 0x5C) = 3;
        M2C_FIELD(arg0, u8*, 0x60) = 3;
        M2C_FIELD(arg0, void**, 0x68) = &D_800F76FC;
        M2C_FIELD(arg0, void**, 0x54) = &D_800F76F8;
        M2C_FIELD(arg0, void**, 0x50) = &D_800F76F4;
        M2C_FIELD(arg0, void**, 0x58) = D_800741FC;
        M2C_FIELD(arg0, u8*, 0x5) = 2;
        M2C_FIELD(arg0, s16*, 0xE) -= 0x10;
    }
}
