#include "common.h"
#define M2C_UNK s32

s32 set_animation(); /* extern */

void func_800ED984(void* arg0) {
    ((void (*)(void*, s32))set_animation)(arg0, 1);
    ((u8*)arg0)[6]++;
}
