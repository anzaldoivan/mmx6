// rolefeed (3.1 T4): func_800EB23C of src/rock_02/E9860.c
#include "common.h"
#include "mmx6/x4.h"

extern s16 D_800970AA;
extern struct X4_BackgroundObj background_objects[3];

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
extern s32 D_800741FC[];
extern M2C_UNK D_8007433C;
extern M2C_UNK D_800FAB68;
extern M2C_UNK D_800FAB6C;

void func_800EB23C(void* arg0) {
    s32 vx;
    u8 dir;
    s32 x;

    vx = 0xFFFE0000;
    dir = M2C_FIELD(arg0, u8*, 0x15);
    M2C_FIELD(arg0, u8*, 3) = 1;
    if (dir != 0) {
        vx = 0x20000;
    }
    x = M2C_FIELD(arg0, s16*, 0xA);
    M2C_FIELD(arg0, s32*, 0x20) = vx;
    M2C_FIELD(arg0, s32*, 0x28) = 0;
    M2C_FIELD(arg0, s32*, 0x24) = 0;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    if (dir != 0) {
        x += 0x10;
    } else {
        x -= 0x10;
    }
    M2C_FIELD(arg0, s16*, 0xA) = x;
    M2C_FIELD(arg0, u8*, 0x5C) = 1;
    M2C_FIELD(arg0, u8*, 0x16) = 4;
    M2C_FIELD(arg0, void**, 0x68) = &D_800FAB6C;
    M2C_FIELD(arg0, void**, 0x54) = &D_800FAB68;
    M2C_FIELD(arg0, void**, 0x50) = &D_800FAB68;
    M2C_FIELD(arg0, u8*, 0x60) = 1;
    M2C_FIELD(arg0, u8*, 0x61) = 0;
    M2C_FIELD(arg0, s16*, 0xE) -= 0xC;
    M2C_FIELD(arg0, s16*, 0x42) &= 0x7FFF;
    if (D_800CCF38 >= 2) {
        M2C_FIELD(arg0, void**, 0x58) = &D_8007433C;
        ((void (*)(void*, s32))set_animation)(arg0, 7);
    } else {
        M2C_FIELD(arg0, void**, 0x58) = D_800741FC;
        ((void (*)(void*, s32))set_animation)(arg0, 6);
    }
    M2C_FIELD(arg0, u8*, 4) += 1;
}
