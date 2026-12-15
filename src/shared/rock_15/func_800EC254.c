// rolefeed (3.1 T4): func_800EC254 of src/rock_15/E9860.c
// clang-format off

#include "common.h"
#define M2C_UNK s32

void animate_object();
void func_800EC574(void* arg0);

void func_800EC254(u8* arg0) {
    animate_object();
    {
        s32 d = *(u16*)(arg0 + 0x7C) - 1;
        *(s16*)(arg0 + 0x7C) = d;
        if ((d << 16) == 0) {
            func_800EC574(arg0);
            {
                s32 t = arg0[6];
                *(s16*)(arg0 + 0x7C) = 0x3C;
                arg0[6] = t + 1;
            }
        }
    }
}
