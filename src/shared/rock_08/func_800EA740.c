#include "common.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_80027BA0();
extern u8 D_800F4CA8[][12][8];

void func_800EA740(void* arg0) {
    u8* p;

    if (--M2C_FIELD(arg0, s8*, 0x18) == 0) {
        p = M2C_FIELD(arg0, u8**, 0x1C) + M2C_FIELD(arg0, s8*, 0x1A) * 4;
        M2C_FIELD(arg0, u8**, 0x1C) = p;
        M2C_FIELD(arg0, u8*, 0x18) = p[0];
        M2C_FIELD(arg0, u8*, 0x19) = p[1];
        M2C_FIELD(arg0, u8*, 0x1A) = p[2];
        M2C_FIELD(arg0, u8*, 0x1B) = p[3];
        func_80027BA0(
            M2C_FIELD(arg0, s8*, 0x14), M2C_FIELD(arg0, s16*, 0xA),
            M2C_FIELD(arg0, s16*, 0xE),
            D_800F4CA8[M2C_FIELD(arg0, s8*, 2)][M2C_FIELD(arg0, u8*, 0x1B)]);
        background_objects[M2C_FIELD(arg0, s8*, 0x14)].unk4C = 1;
    }
}
