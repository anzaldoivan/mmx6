// rolefeed (3.1 T4): func_800E9B80 of src/rock_03/E9860.c
// clang-format off
// clang-format on

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
s32 set_animation();
void func_800EAB3C(u8* arg0, u8 arg1);
extern u8 D_800F70C4[];
#define SPAD4C (*(u8**)0x1F80004C)

void func_800E9B80(u8* arg0) {
    s8 t;

    play_sound(2, 6, arg0);
    *(u8**)(arg0 + 0x50) = SPAD4C + 0x80;
    t = arg0[2];
    *(u8**)(arg0 + 0x54) = SPAD4C + 0x80;
    if (t == 0) {
        set_animation(arg0, 2);
        SPAD4C[0x81] = 0x1A - D_800F70C4[(s8)arg0[0x45] - 1];
        SPAD4C[0x83] = D_800F70C4[(s8)arg0[0x45] - 1];
        func_800EAB3C(arg0, 0);
    } else if (t == 1) {
        set_animation(arg0, 0x10);
        ((s8*)SPAD4C)[0x81] = -0x1E;
        SPAD4C[0x83] = D_800F70C4[(s8)arg0[0x45] - 1];
        func_800EAB3C(arg0, 1);
    }
    arg0[6]++;
}
