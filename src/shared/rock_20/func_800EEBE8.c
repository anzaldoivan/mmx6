#include "common.h"
#define M2C_UNK s32

s32 play_sound();
extern u16 D_800C4570;
extern u8 D_800CCEF8;

void func_800EEBE8(u8* arg0) {
    u8* tbl;
    u8 idx;
    s32 o;
    s32 v;

    if (D_800C4570 & 0x8FF) {
        play_sound(0, 0x22, 0);
        D_800CCEF8 = 0x5F;
        if (*(s16*)(arg0 + 0xD6) == 0 &&
            (idx = arg0[0x38], o = (s8)(idx ^ 1) << 1, tbl = arg0 + 0xD2,
             *(s16*)(tbl + o) == 0) &&
            *(s16*)(tbl + ((s8)idx << 1)) != 0) {
            v = arg0[2] + 1;
        } else {
            v = 6;
        }
        arg0[2] = v;
    }
}
