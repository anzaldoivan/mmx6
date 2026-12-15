#include "common.h"
#define M2C_UNK s32

s32 set_animation();
void animate_object();
void func_800F2B4C();

void func_800F1CE8(u8* arg0) {
    ((void (*)())animate_object)();
    if (--*(s16*)(arg0 + 0x7C) == 0) {
        func_800F2B4C(arg0);
        ((void (*)(void*, s32))set_animation)(arg0, 6);
        arg0[6]++;
    }
}
