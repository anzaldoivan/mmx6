#include "common.h"

s32 func_8002ABA8();
extern s8 D_80090D57;
extern s16 D_80090D5E;
extern s8 D_8009742D;
extern s16 D_80097432;
extern s8 D_800CF851;
extern u16 D_800CF856;

void func_801ED0E0(u8* arg0) {
    func_8002ABA8();
    D_80090D5E = 0;
    D_80097432 = 0;
    D_800CF856 = 0;
    D_80090D57 = 1;
    D_8009742D = 1;
    D_800CF851 = 1;
    arg0[0xE4] |= 1;
    arg0[6]++;
}
