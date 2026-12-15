// rolefeed (3.1 T4): func_800F6EE0 of src/rock_02/E9860.c

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation(); /* extern */
void func_800F82C0();

void func_800F6EE0(void* arg0) {
    s32 t;

    func_800F82C0(arg0);
    t = M2C_FIELD(arg0, u16*, 0x7C);
    M2C_FIELD(arg0, u16*, 0x7C) = t + 1;
    if ((s16)t < 0x1F) {
        return;
    }
    set_animation(arg0, 0x13);
    t = M2C_FIELD(arg0, u8*, 6);
    M2C_FIELD(arg0, u8*, 6) = t + 1;
}
