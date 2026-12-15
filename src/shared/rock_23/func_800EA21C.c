#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define FLD(p, type, off) (*(type*)((u8*)(p) + (off)))

M2C_UNK func_80016C48(M2C_UNK, M2C_UNK, void*);
M2C_UNK func_8002D230(void*);
s32 func_8002D2D4();
s32 func_80030CCC(void*, s32, s32, s16);
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);
extern struct X4_PlayerObj D_800970A0;
extern M2C_UNK D_800F8BB8;
extern M2C_UNK D_800F8BBC;

void func_800EA21C(void* arg0) {
    ((void (*)(void*))func_8002D230)(arg0);
    if (FLD(arg0, s32, 0x24) < -0x20000) {
        FLD(arg0, s32, 0x24) = -0x20000;
    }
    if (!(FLD(arg0, u8, 0x70) & 8)) {
        return;
    }
    func_80016C48(2, 0x52, arg0);
    FLD(arg0, s32, 0x24) = 0;
    FLD(arg0, s16, 0x80) = 0;
    FLD(arg0, u8, 0x89)++;
    switch (((s32(*)(void*, s32, s32))func_80030CCC)(
        arg0, FLD(arg0, s16, 0xA), FLD(arg0, s16, 0xE) + 0x18)) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 17:
    case 18:
    case 19:
    case 20:
    case 25:
    case 26:
        FLD(arg0, s32, 0x20) = -0x18000;
        FLD(arg0, u8, 0x15) = 0x40;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 11:
    case 12:
    case 21:
    case 22:
    case 23:
    case 24:
    case 27:
    case 28:
        FLD(arg0, s32, 0x20) = 0x18000;
        FLD(arg0, u8, 0x15) = 0;
        break;
    default: {
        struct X4_PlayerObj* p = &D_800970A0;
        s32 x = FLD(arg0, s32, 0x8);
        s32 v = 0x18000;
        if (p->x_pos.val < x) {
            v = -0x18000;
        }
        FLD(arg0, s32, 0x20) = v;
        FLD(arg0, u8, 0x15) = (p->x_pos.val >= x) << 6;
        break;
    }
    }
    FLD(arg0, u8, 0x6) = 3;
    if (FLD(arg0, u8, 0x89) >= 3) {
        func_80049E50(arg0);
        if (func_8002D2D4() & 1) {
            func_800477E4(2, &D_800F8BB8, arg0);
        } else {
            func_800477E4(2, &D_800F8BBC, arg0);
        }
        FLD(arg0, u8, 0x4) = 2;
    }
}
