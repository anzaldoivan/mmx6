#include "common.h"
#include "mmx6/globals.h"

s32 func_80027BA0();
extern u8 D_800F0BC4[][6][8];
extern s16 D_800F0DA4[][3];
extern s8 D_800F1CA0[];
extern s8 D_800F1CB8[];

void func_800EC96C(s32 arg0, s32 arg1) {
    s16 idx = D_800F0DA4[arg0][0];

    func_80027BA0(idx, D_800F0DA4[arg0][1], D_800F0DA4[arg0][2],
                  D_800F0BC4[D_800F1CA0[arg0]][D_800F1CB8[arg0] + arg1]);
    background_objects[idx].unk4C = 1;
}
