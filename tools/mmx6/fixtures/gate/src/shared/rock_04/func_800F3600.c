#include "common.h"
#define M2C_UNK s32

void move_object();
M2C_UNK func_800F25A0();

void func_800F3600(u8* arg0) {
    s32 t;

    move_object(arg0);
    t = *(u16*)(arg0 + 0x7C) - 1;
    *(u16*)(arg0 + 0x7C) = t;
    if ((t << 16) == 0) {
        func_800F25A0(arg0);
    }
}
