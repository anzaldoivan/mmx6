#include "common.h"
#define M2C_UNK s32

s32 set_animation();

void func_800EDC6C(void* arg0) {
    ((void (*)(void*, s32))set_animation)(arg0, 3);
    ((s16*)arg0)[0x7C / 2] = 0;
    ((u8*)arg0)[6] = ((u8*)arg0)[6] + 1;
}
