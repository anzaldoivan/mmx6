// rolefeed (3.1 T4): func_800F5C78 of src/rock_03/E9860.c

#include "common.h"
extern s32 D_800F7DE4;
extern s32 D_800F7DE8;
extern s32 D_800F7E30;
#define M2C_UNK s32

s32 play_sound();
void animate_object();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();

void func_800F5C78(u8* arg0) {
    if (*(s8*)(arg0 + 0x46) == 0) {
        arg0[4] = 2;
        return;
    }
    if (D_800F7DE4 != 0 || D_800F7DE8 != 0 || D_800F7E30 != 0) {
        arg0[4] = 2;
        return;
    }
    if ((s8)++arg0[6] == 0x16) {
        play_sound(2, 0x31, arg0);
    }
    animate_object(arg0);
    apply_object_motion(arg0);
    func_8002CCB0(arg0, 0x60, 0x60);
}
