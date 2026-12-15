// rolefeed (3.1 T4): func_800F53D0 of src/rock_02/E9860.c

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32

M2C_UNK func_80040488(M2C_UNK);
void func_800F82C0();

void func_800F53D0(void* arg0) {
    ((void (*)())func_800F82C0)();
    if (D_8008EAFC == 0) {
        ((void (*)(s32))func_80040488)(0);
        ((u8*)arg0)[6] = ((u8*)arg0)[6] + 1;
    }
}
