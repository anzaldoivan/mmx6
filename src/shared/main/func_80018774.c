#include "common.h"

extern s8 D_800CD40C;
extern s8 D_80097418;
extern s32 D_800E2E1C;

void func_80018774(s32 arg0) {
    if ((*(u8*)&D_800CD40C) != 0) {
        D_800E2E1C = arg0;
        D_80097418 = 1;
    }
}
