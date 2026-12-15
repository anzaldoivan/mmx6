// rolefeed (3.1 T4): func_800F2708 of src/rock_08/E9860.c

#include "common.h"
extern s16 D_800F6AF8;
#define M2C_UNK s32

void animate_object();
void move_object();

void func_800F2708(u8* arg0) {
    animate_object();
    move_object(arg0);
    if (*(s32*)(arg0 + 0x20) > 0) {
        if (D_800F6AF8 + 0x880 < *(s16*)(arg0 + 0xA)) {
            arg0[0x15] = 0;
            if (*(s8*)(arg0 + 0x87) < 10) {
                arg0[0x87]++;
            }
            arg0[5] = 3;
            arg0[6] = 0;
        }
    } else if (*(s16*)(arg0 + 0xA) < D_800F6AF8 + 0x590) {
        arg0[0x15] = 0x40;
        if (*(s8*)(arg0 + 0x87) < 10) {
            arg0[0x87]++;
        }
        arg0[5] = 3;
        arg0[6] = 0;
    }
}
