// rolefeed (3.1 T4): func_800F850C of src/rock_10/E9860.c

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
s32 random_byte();
void func_800F6F44(void* arg0, s32 arg1);
extern M2C_UNK D_80074E7C;

void func_800F850C(void* arg0) {
    s8 st = M2C_FIELD(arg0, s8*, 0x45);

    if (st == 2) {
        if (random_byte() & 1) {
            play_sound(2, 0x22, arg0);
        } else {
            play_sound(2, 0x23, arg0);
        }
        play_sound(2, 0x53, arg0);
        func_800F6F44(arg0, 1);
        M2C_FIELD(arg0, void**, 0x58) = &D_80074E7C;
        M2C_FIELD(arg0, u8*, 0x8E) = 0;
    } else if (st == 1) {
        ((void (*)(void*, s32))set_animation)(arg0, 0xA);
        M2C_FIELD(arg0, u8*, 6)++;
    }
}
