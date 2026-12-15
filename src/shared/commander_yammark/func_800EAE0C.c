#include "common.h"
#define M2C_UNK s32

#define SP64 (*(u8**)(0x1F800064))

void animate_object();
s32 ZeroObjectState();

void func_800EAE0C(u8* arg0) {
    animate_object();
    if (--*(s16*)(SP64 + 0x54) == 0) {
        ZeroObjectState(arg0);
        return;
    }
    if (!(*(u16*)(SP64 + 0x54) & 1)) {
        arg0[3] = 0;
        return;
    }
    arg0[3] = 1;
}
