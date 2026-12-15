#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_43.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s32 D_8007429C;

#define PARENT M2C_FIELD(&D_800FDE30, u8**, 0x468)

void func_800FB964(struct X4_MainObj* self) {
    u8* p;
    u8* q;
    u8* r;
    s16 d;
    s32 t;

    p = PARENT;
    M2C_FIELD(self, u16*, 0x40) = M2C_FIELD(p, u16*, 0x40);
    M2C_FIELD(self, u16*, 0x42) = M2C_FIELD(p, u16*, 0x42) & 0x7FFF;
    M2C_FIELD(self, s32*, 0x30) = M2C_FIELD(p, s32*, 0x30);
    t = M2C_FIELD(p, s32*, 0x3C);
    M2C_FIELD(self, u8*, 0x14) = 0;
    M2C_FIELD(self, u8*, 0x16) = 4;
    r = PARENT;
    M2C_FIELD(self, s32*, 0x3C) = t;
    d = M2C_FIELD(r, u8*, 0x15);
    M2C_FIELD(self, u8*, 0x15) = d;
    M2C_FIELD(self, u8*, 0x67) = 0;
    M2C_FIELD(self, u8*, 0x3) = 0;
    q = PARENT;
    M2C_FIELD(self, s32*, 0x68) = 0;
    M2C_FIELD(self, s32*, 0x50) = 0;
    M2C_FIELD(self, s32*, 0x54) = 0;
    M2C_FIELD(self, void**, 0x58) = &D_8007429C;
    M2C_FIELD(self, s32*, 0x8C) = M2C_FIELD(q, s8*, 0x7)++;
    d = 0x18;
    if (M2C_FIELD(self, u8*, 0x15) == 0) {
        d = -0x18;
    }
    switch (M2C_FIELD(self, s32*, 0x8C)) {
    case 0:
        M2C_FIELD(self, s16*, 0xA) = (M2C_FIELD(PARENT, s16*, 0xA) + d) + 0x20;
        M2C_FIELD(self, s32*, 0x90) = 2;
        break;
    case 1:
        M2C_FIELD(self, s16*, 0xA) = (M2C_FIELD(PARENT, s16*, 0xA) + d) - 0x20;
        M2C_FIELD(self, s32*, 0x90) = 2;
        break;
    case 2:
        M2C_FIELD(self, s16*, 0xA) = (M2C_FIELD(PARENT, s16*, 0xA) + d) + 0x60;
        M2C_FIELD(self, s32*, 0x90) = 0xA;
        break;
    case 3:
        M2C_FIELD(self, s16*, 0xA) = (M2C_FIELD(PARENT, s16*, 0xA) + d) - 0x60;
        M2C_FIELD(self, s32*, 0x90) = 0xA;
        break;
    case 4:
        M2C_FIELD(self, s16*, 0xA) = (M2C_FIELD(PARENT, s16*, 0xA) + d) + 0xA0;
        M2C_FIELD(self, s32*, 0x90) = 0x12;
        break;
    case 5:
        M2C_FIELD(self, s16*, 0xA) = (M2C_FIELD(PARENT, s16*, 0xA) + d) - 0xA0;
        M2C_FIELD(self, s32*, 0x90) = 0x12;
        break;
    case 6:
        M2C_FIELD(self, s16*, 0xA) = (M2C_FIELD(PARENT, s16*, 0xA) + d) + 0xE0;
        M2C_FIELD(self, s32*, 0x90) = 0x1A;
        break;
    case 7:
        M2C_FIELD(self, s16*, 0xA) = (M2C_FIELD(PARENT, s16*, 0xA) + d) - 0xE0;
        M2C_FIELD(self, s32*, 0x90) = 0x1A;
        break;
    }
    M2C_FIELD(self, u16*, 0xE) = M2C_FIELD(PARENT, u16*, 0xE) + 4;
    M2C_FIELD(self, s32*, 0x20) = 0;
    M2C_FIELD(self, s32*, 0x24) = 0;
    M2C_FIELD(self, s32*, 0x28) = 0;
    M2C_FIELD(self, s32*, 0x2C) = 0;
    M2C_FIELD(self, u8*, 0x5C) = 1;
    M2C_FIELD(self, u8*, 0x60) = 8;
    M2C_FIELD(self, u8*, 0x4)++;
    M2C_FIELD(self, u8*, 0x5) = 0;
}

#undef PARENT
