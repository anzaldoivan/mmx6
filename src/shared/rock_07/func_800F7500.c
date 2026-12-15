#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation(); /* extern */

void func_800F7500(void* arg0) {
    if (--M2C_FIELD(arg0, s16*, 0x88) == 0) {
        ((void (*)(void*, s32))set_animation)(arg0, 0x18);
        M2C_FIELD(arg0, u8*, 0x6)++;
    }
}
