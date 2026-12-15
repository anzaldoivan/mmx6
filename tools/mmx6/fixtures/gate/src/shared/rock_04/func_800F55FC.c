// rolefeed (3.1 T4): func_800F55FC of src/rock_04/E9860.c

#include "common.h"
#define M2C_UNK s32

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK apply_object_motion();
M2C_UNK func_8002EE10(void*);
M2C_UNK func_80049D90(void*);
void func_800F5A94(void* arg0, u8 arg1);

void func_800F55FC(u8* arg0) {
    s32 v;

    ((void (*)(u8*))apply_object_motion)(arg0);
    if ((v = arg0[0x70]) == 0) {
        func_8002EE10(arg0);
        if (arg0[0x70] == 0) {
            return;
        }
    }
    play_sound(2, 0x17, arg0);
    start_pad_vibration(8);
    func_80049D90(arg0);
    func_800F5A94(arg0, 0x10);
    func_800F5A94(arg0, 0x11);
    func_800F5A94(arg0, 0x12);
    arg0[4] = 2;
}
