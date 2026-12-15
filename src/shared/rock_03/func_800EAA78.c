// rolefeed (3.1 T4): func_800EAA78 of src/rock_03/E9860.c
// clang-format off

#include "common.h"
#define M2C_UNK s32

#define SPAD (*(u8**)0x1F80004C)

s32 set_animation();
M2C_UNK apply_object_motion();
void func_800EABF0(u8* arg0, s16 arg1, u8 arg2);
extern s16 D_800970AA;

void func_800EAA78(u8* arg0) {
    s16 x;
    s32 d;

    set_animation(arg0, 7);
    *(u16*)(arg0 + 0xE) = *(u16*)(SPAD + 0x84) - 0x1A;
    func_800EABF0(arg0, *(s16*)(SPAD + 0x84), 0x11);
    d = D_800970AA;
    x = *(s16*)(arg0 + 0xA);
    *(s32*)(arg0 + 0x20) = (d - x) << 11;
    *(s32*)(arg0 + 0x28) = 0;
    *(s32*)(arg0 + 0x24) = 0x80000;
    *(s32*)(arg0 + 0x2C) = 0x8000;
    ((void (*)(u8*))apply_object_motion)(arg0);
    {
        s32 t = arg0[6] + 1;
        arg0[6] = t;
    }
}
