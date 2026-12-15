// rolefeed (3.1 T4): func_800F341C of src/rock_08/E9860.c

#include "common.h"
extern s16 D_800F6AF2;
#define M2C_UNK s32

s32 play_sound();
extern s16 D_800970AA;

void func_800F341C(u8* arg0) {
    s32 temp_a1;
    s32 y;

    y = *(s16*)(arg0 + 0xA) + 0x10;
    temp_a1 = ((D_800970AA - y) << 0x10) / 40;
    *(s32*)(arg0 + 0x28) = 0;
    *(s32*)(arg0 + 0x24) = 0x28000;
    *(s32*)(arg0 + 0x2C) = 0x1400;
    *(s32*)(arg0 + 0x20) = temp_a1;
    if (temp_a1 > 0) {
        arg0[0x15] = 0x40;
    } else {
        arg0[0x15] = 0;
    }
    play_sound(2, 0x35, arg0);
    D_800F6AF2 = 0;
    arg0[6] = arg0[6] + 1;
}
