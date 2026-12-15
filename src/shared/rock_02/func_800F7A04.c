// rolefeed (3.1 T4): func_800F7A04 of src/rock_02/E9860.c

#include "common.h"
#define M2C_UNK s32

#define SPAD4C (*(u8**)0x1F80004C)

void animate_object();
void func_800F82C0();

void func_800F7A04(u8* arg0) {
    ((M2C_UNK(*)())animate_object)();
    func_800F82C0(arg0);
    {
        u8* sp = SPAD4C;
        s32 b = sp[0x8A];
        s32 k = 0x11;

        if (b == k) {
            return;
        }
    }
    {
        *(s16*)(arg0 + 0x7C) = 0x3C;
        arg0[6] = arg0[6] + 1;
    }
}
