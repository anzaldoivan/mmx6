// rolefeed (3.1 T4): func_800F7970 of src/rock_02/E9860.c

#include "common.h"
#define M2C_UNK s32

s32 set_animation();
void animate_object();
void func_800F82C0();
#define SPAD4C (*(u8**)0x1F80004C)

void func_800F7970(u8* arg0) {
    ((M2C_UNK(*)())animate_object)();
    func_800F82C0(arg0);
    {
        s32 t = *(u16*)(arg0 + 0x7C);
        s32 n = t + 1;
        *(u16*)(arg0 + 0x7C) = n;
        if ((s16)t >= 0x3C) {
            *(u16*)(arg0 + 0x7C) = 0;
            ((void (*)(void*, s32))set_animation)(arg0, 9);
            arg0[6] = arg0[6] + 1;
            return;
        }
    }
    if (SPAD4C[0x8A] != 0x11) {
        ((void (*)(void*, s32))set_animation)(arg0, 9);
        arg0[6] = 5;
    }
}
