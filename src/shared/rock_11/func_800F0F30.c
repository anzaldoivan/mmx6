#include "common.h"

#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_80016C48(M2C_UNK, M2C_UNK, void*, u8);

void func_800F0F30(void* arg0) {
    void* parent;
    s8 a1;
    u8 a3;
    s8 idx;

    parent = M2C_FIELD(arg0, void**, 0x50);
    if ((M2C_FIELD(parent, u8*, 7) & 2) ||
        (a1 = M2C_FIELD(arg0, s8*, 0x45), a3 = M2C_FIELD(arg0, u8*, 0x45),
         a1 == 1)) {
        M2C_FIELD(arg0, u8*, 3) = 0;
        M2C_FIELD(arg0, u8*, 4) = M2C_FIELD(arg0, u8*, 4) + 1;
        return;
    }
    M2C_FIELD(arg0, s16*, 0xA) =
        M2C_FIELD(parent, s16*, 0xA) + M2C_FIELD(arg0, s16*, 8);
    M2C_FIELD(arg0, s16*, 0xE) =
        M2C_FIELD(parent, s16*, 0xE) + M2C_FIELD(arg0, s16*, 0xC);
    if (a1 != 0) {
        idx = a3 - 5;
        switch (idx) {
        case 0:
            func_80016C48(2, 0x31, arg0, a3);
            return;
        case 1:
            func_80016C48(2, 0x34, arg0, a3);
            return;
        case 2:
            func_80016C48(2, 0x33, arg0, a3);
            return;
        case 3:
            func_80016C48(2, 0x35, arg0, a3);
            return;
        case 4:
            func_80016C48(2, 0x36, arg0, a3);
            break;
        }
    }
}
