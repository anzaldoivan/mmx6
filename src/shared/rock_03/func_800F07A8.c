// rolefeed (3.1 T4): func_800F07A8 of src/rock_03/E9860.c
// clang-format off

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"
extern s32 D_800F7DE4;
extern s32 D_800F7E30;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
extern M2C_UNK D_8007433C;
extern M2C_UNK D_800F7954;
extern u8 D_800F7BA0[][6];

void func_800F07A8(void* arg0) {
    u8 frame;

    if (M2C_FIELD(arg0, s16*, 0x7C) == 0x78) {
        play_sound(2, 0x23, arg0);
    }
    if (M2C_FIELD(arg0, s16*, 0x8E) == 0) {
        if ((s8)(M2C_FIELD(arg0, u8*, 0x7) += 2) >= 0x1E) {
            M2C_FIELD(arg0, s16*, 0x8E) = 1;
        }
    } else {
        if ((s8)(M2C_FIELD(arg0, u8*, 0x7) -= 2) < -0x1D) {
            M2C_FIELD(arg0, s16*, 0x8E) = 0;
        }
    }
    if (D_800F7E30 == 30) {
        if ((s8)(M2C_FIELD(arg0, u8*, 0x5C) -= 3) <= 0) {
            M2C_FIELD(arg0, u8*, 0x4) = 2;
            M2C_FIELD(arg0, u8*, 0x5C) = 0;
            M2C_FIELD(arg0, u8*, 0x5) = 0;
            M2C_FIELD(arg0, u8*, 0x6) = 0;
            M2C_FIELD(arg0, u16*, 0x42) &= 0x7FFF;
            D_800F7DE4 = 1;
            D_8009711A = 1;
            func_8002CCB0(arg0, 0x40, 0x40);
            return;
        }
        play_sound(2, 0x21, arg0);
        ((void (*)(void*, s32))set_animation)(arg0, 8);
        M2C_FIELD(arg0, void**, 0x50) = 0;
        M2C_FIELD(arg0, void**, 0x58) = &D_8007433C;
    } else if (D_800F7E30 == 1) {
        ((void (*)(void*, s32))set_animation)(arg0, 0);
        M2C_FIELD(arg0, void**, 0x50) = &D_800F7954;
        M2C_FIELD(arg0, void**, 0x58) = &D_80074BFC;
    }
    if (D_800F7E30 != 0) {
        D_800F7E30--;
    }
    M2C_FIELD(arg0, s16*, 0x7E)++;
    if (++M2C_FIELD(arg0, s16*, 0x7C) == 0x258) {
        ((void (*)(void*, s32))set_animation)(arg0, 0);
        M2C_FIELD(arg0, void**, 0x50) = &D_800F7954;
        M2C_FIELD(arg0, void**, 0x58) = &D_80074BFC;
        D_800F7E30 = 0;
        frame = D_800F7BA0[M2C_FIELD(arg0, u8*, 0x86)]
                          [M2C_FIELD(arg0, u8*, 0x87)++];
        M2C_FIELD(arg0, u8*, 0x6) = 0;
        M2C_FIELD(arg0, u8*, 0x5) = frame;
    }
}
