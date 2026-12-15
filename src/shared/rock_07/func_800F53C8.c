#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound(); /* extern */

void func_800F53C8(void* arg0) {
    if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        play_sound(2, 0x25, arg0);
        M2C_FIELD(arg0, u8*, 0x60) = 8;
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0xFFFB0000;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}
