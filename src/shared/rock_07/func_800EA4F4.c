#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_80017A04();
M2C_UNK func_80030ECC();
s32 func_80031474(void*);
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);
extern M2C_UNK D_8007433C;
extern M2C_UNK D_800743DC;
extern s16 D_800970AA;
extern u8 D_800F79D0[];
extern void (*D_800F8774[])(void*);

void func_800EA4F4(void* arg0) {
    void* parent;
    s8 hp;
    s8 d;
    s32 r;
    u16 t;

    parent = M2C_FIELD(arg0, void**, 0x80);
    if (M2C_FIELD(parent, s8*, 5) == 2) {
        return;
    }
    switch (M2C_FIELD(arg0, s8*, 2)) {
    case 0x10:
        M2C_FIELD(arg0, u16*, 0xA) = M2C_FIELD(parent, u16*, 0xA) - 0x10;
        M2C_FIELD(arg0, u16*, 0xE) = M2C_FIELD(parent, u16*, 0xE) - 0x20;
        break;
    case 0x11:
        M2C_FIELD(arg0, u16*, 0xA) = M2C_FIELD(parent, u16*, 0xA) + 0x10;
        M2C_FIELD(arg0, u16*, 0xE) = M2C_FIELD(parent, u16*, 0xE);
        break;
    case 0x12:
        M2C_FIELD(arg0, u16*, 0xA) = M2C_FIELD(parent, u16*, 0xA) - 0x10;
        M2C_FIELD(arg0, u16*, 0xE) = M2C_FIELD(parent, u16*, 0xE) + 0x20;
        break;
    case 0x20:
        M2C_FIELD(arg0, u16*, 0xA) = M2C_FIELD(parent, u16*, 0xA) + 0x10;
        M2C_FIELD(arg0, u16*, 0xE) = M2C_FIELD(parent, u16*, 0xE) - 0x20;
        break;
    case 0x21:
        M2C_FIELD(arg0, u16*, 0xA) = M2C_FIELD(parent, u16*, 0xA) - 0x10;
        M2C_FIELD(arg0, u16*, 0xE) = M2C_FIELD(parent, u16*, 0xE);
        break;
    case 0x22:
        M2C_FIELD(arg0, u16*, 0xA) = M2C_FIELD(parent, u16*, 0xA) + 0x10;
        M2C_FIELD(arg0, u16*, 0xE) = M2C_FIELD(parent, u16*, 0xE) + 0x20;
        break;
    }
    M2C_FIELD(arg0, s32*, 0x18) = M2C_FIELD(arg0, s32*, 8);
    M2C_FIELD(arg0, s32*, 0x1C) = M2C_FIELD(arg0, s32*, 0xC);
    if (M2C_FIELD(parent, s8*, 4) != 1) {
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s8*, 3) = 0;
        ((void (*)(void*))func_80049E50)(arg0);
        if ((M2C_FIELD(arg0, s8*, 2) & 0xF0) == 0x10) {
            ((void (*)(s32, void*, void*))func_800477E4)(
                4, (M2C_UNK*)(D_800F79D0 + 0xCB0), arg0);
        } else {
            ((void (*)(s32, void*, void*))func_800477E4)(
                4, (M2C_UNK*)(D_800F79D0 + 0xCAC), arg0);
        }
        M2C_FIELD(arg0, s8*, 4) = 5;
        return;
    }
    if (M2C_FIELD(parent, s8*, 0x8F) == 0) {
        M2C_FIELD(arg0, s8*, 3) = 0;
        return;
    }
    if (M2C_FIELD(parent, s8*, 0x8F) == 1) {
        M2C_FIELD(arg0, u8*, 3) = M2C_FIELD(parent, u8*, 3);
        return;
    }
    M2C_FIELD(arg0, u8*, 3) = M2C_FIELD(parent, u8*, 3);
    func_80017A04(arg0);
    D_800F8774[M2C_FIELD(arg0, s8*, 5)](arg0);
    hp = M2C_FIELD(arg0, s8*, 0x5C);
    if ((M2C_FIELD(arg0, s8*, 2) & 0xF0) == 0x10 &&
        M2C_FIELD(arg0, s16*, 0x84) == 0) {
        if (M2C_FIELD(parent, s16*, 0xA) <= D_800970AA) {
            if (M2C_FIELD(arg0, s8*, 2) != 0x11) {
                M2C_FIELD(arg0, void**, 0x58) = &D_8007433C;
            } else {
                M2C_FIELD(arg0, void**, 0x58) = &D_800743DC;
            }
        } else {
            if (M2C_FIELD(arg0, s8*, 2) == 0x11) {
                M2C_FIELD(arg0, void**, 0x58) = &D_8007433C;
            } else {
                M2C_FIELD(arg0, void**, 0x58) = &D_800743DC;
            }
        }
    }
    r = func_80031474(arg0);
    if (r != 0) {
        d = hp - M2C_FIELD(arg0, s8*, 0x5C);
        M2C_FIELD(parent, s8*, 0x5C) -= d;
        if (r < 0) {
            ((void (*)(void*))func_80049E50)(arg0);
            M2C_FIELD(arg0, s32*, 0x20) = 0;
            ((void (*)(s32, void*, void*))func_800477E4)(
                4, (M2C_UNK*)(D_800F79D0 + 0xCB0), arg0);
            M2C_FIELD(arg0, s8*, 4) = 4;
            M2C_FIELD(arg0, s8*, 5) = 0;
            M2C_FIELD(arg0, s8*, 6) = 0;
            return;
        }
    }
    if ((M2C_FIELD(arg0, s8*, 2) & 0xF0) == 0x10) {
        if (r > 0 && r != 0x7F) {
            M2C_FIELD(arg0, void**, 0x58) = &D_8007433C;
            if (r == 0x19 || r == 0x1A) {
                M2C_FIELD(arg0, s16*, 0x84) = 2;
            } else {
                M2C_FIELD(arg0, s16*, 0x84) = 0x1E;
            }
        }
        t = M2C_FIELD(arg0, u16*, 0x84);
        if (M2C_FIELD(arg0, s16*, 0x84) != 0) {
            M2C_FIELD(arg0, u16*, 0x84) = t - 1;
            if (t & 2) {
                M2C_FIELD(arg0, u16*, 0x42) |= 0x8000;
            } else {
                M2C_FIELD(arg0, u16*, 0x42) &= 0x7FFF;
            }
            if (M2C_FIELD(arg0, s16*, 0x84) == 0) {
                M2C_FIELD(arg0, void**, 0x58) = &D_800743DC;
                M2C_FIELD(arg0, u16*, 0x42) &= 0x7FFF;
            }
        }
    }
    func_80030ECC(arg0);
}
