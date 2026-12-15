// rolefeed (3.1 T4): func_800F9BA4 of src/rock_10/E9860.c

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
extern M2C_UNK D_800FC748;
extern M2C_UNK D_800FC74C;
extern M2C_UNK D_800FC750;
extern M2C_UNK D_800FC754;

void func_800F9BA4(void* arg0) {
    if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        switch (M2C_FIELD(arg0, s8*, 0x2)) {
        case 0x10:
            ((void (*)(void*, s32))set_animation)(arg0, 0x18);
            M2C_FIELD(arg0, s32**, 0x50) = &D_800FC748;
            M2C_FIELD(arg0, s32**, 0x54) = &D_800FC74C;
            break;
        case 0x12:
            ((void (*)(void*, s32))set_animation)(arg0, 0x18);
            M2C_FIELD(arg0, s32**, 0x50) = &D_800FC748;
            M2C_FIELD(arg0, s32**, 0x54) = &D_800FC74C;
            break;
        case 0x11:
        case 0x13:
            ((void (*)(void*, s32))set_animation)(arg0, 0x19);
            M2C_FIELD(arg0, s32**, 0x50) = &D_800FC750;
            M2C_FIELD(arg0, s32**, 0x54) = &D_800FC754;
            break;
        }
        M2C_FIELD(arg0, u8*, 0x5) = 2;
    }
}
