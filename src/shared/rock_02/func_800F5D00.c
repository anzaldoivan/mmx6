#include "common.h"
#define M2C_UNK s32

s32 play_sound();
s32 set_animation();

void func_800F5D00(u8* arg0) {
    set_animation(arg0, 6);
    play_sound(2, 0x22, arg0);
    arg0[6]++;
}
