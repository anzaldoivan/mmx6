#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32**)0x1F800020)

void func_800179A4(void*, M2C_UNK);
s32 func_8002A47C(s32);
extern M2C_UNK D_800757DC;
extern s32 D_8007587C;
extern u8 D_800970B4;
extern s16 D_80097220;
extern u8 D_800CCF5F;
extern s32 D_800FC948;
extern s32 D_800FC950;
extern s32 D_800FC958;
extern s32 D_800FC980;
extern s32 D_800FCE98;
extern u16 D_800FD59A;
extern u8 D_800FD59C;
#define D_800FD59C (*(s16*)&D_800FD59C)
extern s32 D_800FD5A0;
extern u16 D_800FD5A4;
#define D_800FD5A4 (*(s32*)&D_800FD5A4)

#define F(type, off) M2C_FIELD(self, type*, off)

void func_800F5C00(void* self) {
    s32 a;
    s32 b;

    D_80097220 = 0x90;
    if (D_800CCF5F == 0) {
        D_800FD5A4 = 0x1E0;
        D_800FD5A0 = 0x30000;
        D_800FD59A = 0x78;
        D_800FD59C = 2;
    } else if (D_800CCF5F == 1) {
        D_800FD5A4 = 0x1A4;
        D_800FD5A0 = 0x30000;
        D_800FD59A = 0x78;
        D_800FD59C = 3;
    } else if (D_800CCF5F == 2) {
        D_800FD5A4 = 0x12C;
        D_800FD5A0 = 0x40000;
        D_800FD59A = 0x3C;
        D_800FD59C = 3;
    } else {
        D_800FD5A4 = 0xF0;
        D_800FD5A0 = 0x40000;
        D_800FD59A = 0x28;
        D_800FD59C = 4;
    }
    F(s16, 0x40) = 0xA0;
    a = func_8002A47C(F(s8, 1));
    b = func_8002A47C(F(s8, 1));
    a = a * 4;
    F(s16, 0x42) = ((a + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
    F(u8*, 0x3C) = (u8*)SPAD20 + SPAD20[func_8002A47C(F(s8, 1))];
    F(void*, 0x30) = &D_800FCE98;
    F(u8, 0x14) = D_800970B4;
    F(u8, 0x15) = 0;
    F(u8, 0x62) = 0;
    F(u8, 0x61) = 0;
    F(u8, 3) = 0;
    F(s32, 0x20) = 0;
    F(s32, 0x24) = 0;
    F(s32, 0x28) = 0;
    F(s32, 0x2C) = 0;
    F(u8, 4) = 1;
    F(u8, 6) = 0;
    F(u8, 7) = 0;
    F(u8, 0x8E) = 0;
    F(u8, 0x93) = 0;
    F(u8, 0x8D) = 0;
    switch (F(s8, 2)) {
    case 0:
        F(u8, 0x60) = 6;
        F(u8, 5) = 2;
        F(u8, 0x5C) = 0;
        F(s16, 0xA) = 0x2008;
        F(s16, 0xE) = 0xC0;
        F(u8, 0x47) = 0xB7;
        F(u8, 0x9A) = 0;
        break;
    case 1:
        F(u8, 0x16) = 7;
        F(u8, 0x60) = 6;
        F(void*, 0x58) = &D_8007587C;
        F(void*, 0x54) = &D_800FC950;
        F(void*, 0x50) = &D_800FC958;
        F(void*, 0x68) = &D_800FC948;
        F(u8, 5) = 3;
        func_800179A4(self, 8);
        F(u8, 0) |= 0x10;
        break;
    case 2:
        F(u8, 0x16) = 5;
        F(u8, 0x60) = 6;
        F(void*, 0x58) = &D_8007587C;
        F(void*, 0x54) = &D_800FC950;
        F(void*, 0x50) = &D_800FC958;
        F(void*, 0x68) = &D_800FC948;
        F(u8, 5) = 3;
        func_800179A4(self, 8);
        F(u8, 0) |= 0x10;
        break;
    case 3:
        F(u8, 0x60) = 4;
        F(void*, 0x58) = &D_800757DC;
        F(void*, 0x50) = &D_800FC980;
        F(s32, 0x54) = 0;
        F(s32, 0x68) = 0;
        F(u8, 0x16) = 6;
        F(u8, 3) = 1;
        F(u8, 5) = 4;
        func_800179A4(self, 9);
        break;
    case 4:
        F(u8, 0x60) = 4;
        F(void*, 0x58) = &D_800757DC;
        F(s32, 0x54) = 0;
        F(void*, 0x50) = &D_800FC980;
        F(s32, 0x68) = 0;
        F(u8, 0x16) = 4;
        F(u8, 3) = 1;
        F(u8, 5) = 4;
        func_800179A4(self, 9);
        break;
    }
}
#undef D_800FD59C
#undef D_800FD5A4
