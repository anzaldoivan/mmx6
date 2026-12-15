#include "common.h"
#define M2C_UNK s32

M2C_UNK func_800179D0(void*, M2C_UNK, s8);
extern s16 D_800FD524;

void func_800EFF50(u8* arg0) {
    switch (arg0[2] & 0xF) {
    case 1: {
        s32 v = D_800FD524 & 1;
        if (v != 0) {
            ((void (*)(void*, s32, s32))func_800179D0)(arg0, 0x37, 8);
            {
                s32 t = arg0[6] + 1;
                s32 k = 0x28;
                *(s16*)(arg0 + 0x7C) = k;
                arg0[6] = t;
            }
        }
        break;
    }
    case 2: {
        s32 v = D_800FD524 & 2;
        if (v != 0) {
            ((void (*)(void*, s32, s32))func_800179D0)(arg0, 0x37, 8);
            {
                s32 t = arg0[6] + 1;
                s32 k = 0x28;
                *(s16*)(arg0 + 0x7C) = k;
                arg0[6] = t;
            }
        }
        break;
    }
    case 3: {
        s32 v = D_800FD524 & 4;
        if (v != 0) {
            ((void (*)(void*, s32, s32))func_800179D0)(arg0, 0x37, 8);
            {
                s32 t = arg0[6] + 1;
                s32 k = 0x28;
                *(s16*)(arg0 + 0x7C) = k;
                arg0[6] = t;
            }
        }
        break;
    }
    case 4: {
        s32 v = D_800FD524 & 8;
        if (v != 0) {
            ((void (*)(void*, s32, s32))func_800179D0)(arg0, 0x37, 8);
            {
                s32 t = arg0[6] + 1;
                s32 k = 0x28;
                *(s16*)(arg0 + 0x7C) = k;
                arg0[6] = t;
            }
        }
        break;
    }
    case 5: {
        s32 v = D_800FD524 & 0x10;
        if (v != 0) {
            ((void (*)(void*, s32, s32))func_800179D0)(arg0, 0x37, 8);
            {
                s32 t = arg0[6] + 1;
                s32 k = 0x28;
                *(s16*)(arg0 + 0x7C) = k;
                arg0[6] = t;
            }
        }
        break;
    }
    case 6: {
        s32 v = D_800FD524 & 0x20;
        if (v != 0) {
            ((void (*)(void*, s32, s32))func_800179D0)(arg0, 0x37, 8);
            {
                s32 t = arg0[6] + 1;
                s32 k = 0x28;
                *(s16*)(arg0 + 0x7C) = k;
                arg0[6] = t;
            }
        }
        break;
    }
    case 7: {
        s32 v = D_800FD524 & 0x40;
        if (v != 0) {
            ((void (*)(void*, s32, s32))func_800179D0)(arg0, 0x37, 8);
            {
                s32 t = arg0[6] + 1;
                s32 k = 0x28;
                *(s16*)(arg0 + 0x7C) = k;
                arg0[6] = t;
            }
        }
        break;
    }
    case 8: {
        s32 v = D_800FD524 & 0x80;
        if (v != 0) {
            ((void (*)(void*, s32, s32))func_800179D0)(arg0, 0x37, 8);
            {
                s32 t = arg0[6] + 1;
                s32 k = 0x28;
                *(s16*)(arg0 + 0x7C) = k;
                arg0[6] = t;
            }
        }
        break;
    }
    default:
        return;
    }
}
