// rolefeed (3.1 T4): func_800EA3C8 of src/rock_30/E9860.c
// clang-format off

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
extern struct X4_PlayerObj g_Player;
extern s32 D_800EF998;
extern s32 D_800EF99C;
extern s32 D_800EF9A0;

void func_800EA3C8(void* arg0) {
    M2C_FIELD(arg0, u8*, 0x60) = 4;
    M2C_FIELD(arg0, u8*, 0x5C) = 1;
    M2C_FIELD(arg0, s32**, 0x58) = &D_8007429C;
    M2C_FIELD(arg0, u8*, 0x16) = 5;
    M2C_FIELD(arg0, u8*, 0x67) = 1;
    ((void (*)(void*, s32))set_animation)(arg0, 2);
    {
        s32* a = &D_800EF998;
        s32* b = &D_800EF99C;
        M2C_FIELD(arg0, s32**, 0x68) = a;
        M2C_FIELD(arg0, s32**, 0x50) = b;
    }
    M2C_FIELD(arg0, s32**, 0x54) = &D_800EF9A0;
    M2C_FIELD(arg0, u8*, 4) = 1;
    M2C_FIELD(arg0, u8*, 5) = 0;
    M2C_FIELD(arg0, u8*, 6) = 0;
    M2C_FIELD(arg0, u8*, 7) = 0;
    if (M2C_FIELD(arg0, u8*, 0x15) == 0) {
        M2C_FIELD(arg0, s16*, 0xA) += 6;
        M2C_FIELD(arg0, s16*, 0xE) -= 0x14;
    } else {
        M2C_FIELD(arg0, s16*, 0xA) -= 6;
        M2C_FIELD(arg0, s16*, 0xE) -= 0x14;
    }
    {
        struct X4_PlayerObj* p = &g_Player;
        s32 px = p->x_pos.i.hi;
        s32 py = p->y_pos.i.hi;
        ratan2(M2C_FIELD(arg0, s16*, 0xE) - py,
               px - M2C_FIELD(arg0, s16*, 0xA));
    }
    M2C_FIELD(arg0, s32*, 0x28) = 0;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    M2C_FIELD(arg0, s32*, 0x20) = 0;
    M2C_FIELD(arg0, s32*, 0x24) = 0x40000;
    if (is_off_screen(arg0, 0x20, 0x20) == 0) {
        func_8002CCB0(arg0, 0x10, 0x10);
        return;
    }
    M2C_FIELD(arg0, u8*, 4) += 1;
}
