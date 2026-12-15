// rolefeed (3.1 T4): func_800F7E68 of src/rock_02/E9860.c

#include "common.h"
#define M2C_UNK s32

void animate_object();
void func_800F82C0();

void func_800F7E68(u8* arg0) {
    ((M2C_UNK(*)())animate_object)();
    func_800F82C0(arg0);
    {
        s32 t = *(u16*)(arg0 + 0x7C);

        *(u16*)(arg0 + 0x7C) = t + 1;
        if ((s16)t < 0x79) {
            return;
        }
    }
    {
        arg0[5] = 0xB;
        arg0[6] = 0;
    }
}
