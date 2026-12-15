#include "common.h"
#define M2C_UNK s32

s32 set_animation();
M2C_UNK apply_object_motion();

void func_800F36C8(void* arg0) {
    if (--*(s16*)((u8*)arg0 + 0x7C) == 0) {
        ((void (*)(void*, s32))set_animation)(arg0, 6);
        *(u16*)((u8*)arg0 + 0x7C) = 0xB;
        ((u8*)arg0)[6]++;
        return;
    }
    apply_object_motion(arg0);
}
