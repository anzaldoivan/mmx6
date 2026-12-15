// rolefeed (3.1 T4): func_800F86F8 of src/rock_10/F4B9C.c
// clang-format off

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
s32 set_animation();
extern M2C_UNK D_8007433C;
extern M2C_UNK D_800FC734;
extern M2C_UNK D_800FC738;

void func_800F86F8(u8* arg0) {
    s8 temp_s1;
    void* a;
    void* b;

    temp_s1 = *(s8*)(arg0 + 0x45);
    if (temp_s1 == 1) {
        play_sound(2, 0x52, arg0);
        ((void (*)(void*, s32))set_animation)(arg0, 8);
        a = &D_8007433C;
        *(void**)(arg0 + 0x58) = a;
        do {
        } while (0);
        a = &D_800FC734;
        b = &D_800FC738;
        do {
        } while (0);
        *(void**)(arg0 + 0x50) = a;
        arg0[0x8E] = temp_s1;
        *(void**)(arg0 + 0x54) = b;
        arg0[6] = 8;
    } else if (temp_s1 == 2) {
        play_sound(2, 0x59, arg0);
    }
}
