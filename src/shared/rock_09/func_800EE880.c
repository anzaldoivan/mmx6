#include "common.h"
#define M2C_UNK s32

s32 set_animation();
void animate_object();

#define UB(p, o) (*(u8*)((u8*)(p) + (o)))
#define SB(p, o) (*(s8*)((u8*)(p) + (o)))

void func_800EE880(void* arg0) {
    ((void (*)())animate_object)();
    if (SB(arg0, 0x46) == 0) {
        ((void (*)(void*, s32))set_animation)(arg0, 5);
        UB(arg0, 0x0) |= 0x10;
        UB(arg0, 0x5) += 1;
    }
}
