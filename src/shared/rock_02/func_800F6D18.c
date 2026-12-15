// rolefeed (3.1 T4): func_800F6D18 of src/rock_02/E9860.c

#include "common.h"

#define SPAD (*(u8**)0x1F80004C)

void animate_object();
void func_800F82C0();

void func_800F6D18(u8* arg0) {
    u8* p;
    u16 t;

    p = SPAD;
    if (*(s8*)(p + 0x89) == 0) {
        *(s8*)(p + 0x89) = 0x78;
    }
    animate_object(arg0);
    func_800F82C0(arg0);
    t = *(u16*)(arg0 + 0x7C);
    *(u16*)(arg0 + 0x7C) = t + 1;
    if ((s16)t >= 0x3C) {
        *(u16*)(arg0 + 0x7C) = 0;
        *(s32*)(arg0 + 0x20) = 0;
        *(s32*)(arg0 + 0x28) = 0;
        *(s32*)(arg0 + 0x24) = 0xFFFC0000;
        arg0[6]++;
    }
}
