// rolefeed (3.1 T4): func_800F50A0 of src/rock_10/E9860.c

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void move_object();
extern M2C_UNK D_8007433C;
extern struct X4_PlayerObj g_Player;
extern s32 D_800FD004;

void func_800F50A0(void* arg0) {
    s32 ang;
    s32 d;

    {
        s32 px = g_Player.x_pos.i.hi;
        s32 py = g_Player.y_pos.i.hi;
        ang = ratan2(M2C_FIELD(arg0, s16*, 0xE) - py,
                     px - M2C_FIELD(arg0, s16*, 0xA));
    }
    M2C_FIELD(arg0, s32*, 0x20) = rcos(ang) << 4;
    M2C_FIELD(arg0, s32*, 0x24) = rsin(ang) << 4;
    d = g_Player.x_pos.i.hi - M2C_FIELD(arg0, s16*, 0xA);
    if (d >= 0) {
        d = d < 7;
    } else {
        d = M2C_FIELD(arg0, s16*, 0xA) - g_Player.x_pos.i.hi < 7;
    }
    if (d == 0 ||
        ((d = g_Player.y_pos.i.hi - M2C_FIELD(arg0, s16*, 0xE)) >= 0
             ? d >= 7
             : M2C_FIELD(arg0, s16*, 0xE) - g_Player.y_pos.i.hi >= 7)) {
        if (M2C_FIELD(arg0, s32*, 0x20) >= 0) {
            M2C_FIELD(arg0, u8*, 0x15) = 0x40;
        } else {
            M2C_FIELD(arg0, u8*, 0x15) = 0;
        }
        if (D_800FD004 != 0) {
            D_800FD004--;
        } else {
            move_object(arg0);
        }
    }
    if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        ((void (*)(void*, s32))set_animation)(arg0, 6);
        M2C_FIELD(arg0, void**, 0x58) = &D_8007433C;
        M2C_FIELD(arg0, u8*, 0x8E) = 1;
        M2C_FIELD(arg0, u8*, 7) = 0;
        M2C_FIELD(arg0, u8*, 6)++;
    }
}
