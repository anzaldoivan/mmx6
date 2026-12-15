// rolefeed (3.1 T4): func_800F712C of src/rock_02/E9860.c

#include "common.h"
#define M2C_UNK s32

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
void animate_object();
void func_800F82C0();

void func_800F712C(u8* arg0) {
    s32 t;
    func_800F82C0();
    animate_object(arg0);
    t = *(u16*)(arg0 + 0x7C) + 1;
    *(s16*)(arg0 + 0x7C) = t;
    if ((s16)t >= 10) {
        start_pad_vibration(7);
        play_sound(2, 0x1D, arg0);
        arg0[6]++;
    }
}
