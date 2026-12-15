// rolefeed (3.1 T4): func_800E9B68 of src/rock_17/E9860.c
// clang-format off

#include "common.h"

#ifndef M2C_UNK
#define M2C_UNK s32
#endif

M2C_UNK func_800139A0(M2C_UNK); /* extern */

void func_800E9B68(u8* arg0) {
    s32 temp;

    ((void (*)(s32))func_800139A0)(8);
    temp = arg0[1] + 1;
    arg0[1] = temp;
}
