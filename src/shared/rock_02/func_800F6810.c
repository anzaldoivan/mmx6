// rolefeed (3.1 T4): func_800F6810 of src/rock_02/E9860.c

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void animate_object();
void func_800F82C0();

void func_800F6810(void* arg0) {
    func_800F82C0();
    animate_object(arg0);
    {
        u16 temp_v0 = M2C_FIELD(arg0, u16*, 0x7C);
        M2C_FIELD(arg0, u16*, 0x7C) = temp_v0 + 1;
        if ((s16)temp_v0 < 0x5B) {
            return;
        }
    }
    {
        ((void (*)(void*, s32))set_animation)(arg0, 9);
        M2C_FIELD(arg0, u16*, 0x7C) = 0;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}
