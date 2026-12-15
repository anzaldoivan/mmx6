#include "common.h"
#define M2C_UNK s32

s32 set_animation();
M2C_UNK apply_object_motion();

void func_800F4DFC(u8* arg0) {
    ((void (*)(void*))apply_object_motion)(arg0);
    if (arg0[0x70] & 8) {
        ((void (*)(void*, s32))set_animation)(arg0, 0x26);
        arg0[6] = arg0[6] + 1;
    }
}
