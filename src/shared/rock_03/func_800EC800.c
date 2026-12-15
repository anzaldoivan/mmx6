// rolefeed (3.1 T4): func_800EC800 of src/rock_03/E9860.c
// clang-format off

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
void animate_object();
M2C_UNK apply_object_motion();

extern M2C_UNK D_800F73EC;
extern M2C_UNK D_800F73F4;
extern M2C_UNK D_800F73FC;

#define F(type, off) M2C_FIELD(arg0, type*, off)

void func_800EC800(void* arg0) {
    apply_object_motion(arg0);
    animate_object(arg0);
    if (F(u8, 0x47) == 0x17 || F(u8, 0x47) == 0x10) {
        play_sound(2, 9, arg0);
        F(void*, 0x68) = &D_800F73EC;
        F(void*, 0x54) = &D_800F73FC;
        F(void*, 0x50) = &D_800F73F4;
        F(void*, 0x58) = &D_800743DC;
        ((void (*)(void*, s32))set_animation)(arg0, 4);
        {
            s32 v = F(u8, 0x7) + 1;
            F(u8, 0x7) = v;
        }
    }
}
