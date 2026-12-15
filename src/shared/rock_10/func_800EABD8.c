#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern void func_80016C48(s32, s32, void*);
extern void* func_8002C458();
extern u16 D_800FCFEC;

#define SPAD20 (*(s32**)0x1F800020)

M2C_UNK func_800EABD8(void* arg0, M2C_UNK arg1) {
    void* p;
    u8 dir;
    s8 narrow;
    u16 n;

    narrow = arg1;
    p = func_8002C458();
    if (p != 0) {
        func_80016C48(2, 0x13, p);
        n = 0x41;
        M2C_FIELD(p, u8*, 0) = n;
        M2C_FIELD(p, u8*, 1) = 0xB;
        M2C_FIELD(p, u8*, 2) = narrow;
        M2C_FIELD(p, void**, 0x7C) = arg0;
        dir = M2C_FIELD(arg0, u8*, 0x88);
        M2C_FIELD(p, s32*, 0x84) = dir;
        M2C_FIELD(p, u8*, 0x15) = M2C_FIELD(arg0, u8*, 0x15);
        M2C_FIELD(p, u16*, 0xA) = M2C_FIELD(arg0, u16*, 0xA);
        M2C_FIELD(p, s16*, 0x8) = 0;
        M2C_FIELD(p, u16*, 0xE) = M2C_FIELD(arg0, u16*, 0xE);
        M2C_FIELD(p, s16*, 0xC) = 0;
        M2C_FIELD(p, u16*, 0x42) = M2C_FIELD(arg0, u16*, 0x42) & 0x7FFF;
        M2C_FIELD(p, s32*, 0x30) = M2C_FIELD(arg0, s32*, 0x30);
        M2C_FIELD(p, s32*, 0x3C) = (s32)SPAD20 + SPAD20[0x10];
        M2C_FIELD(p, u16*, 0x40) = M2C_FIELD(arg0, u16*, 0x40);
        M2C_FIELD(p, u8*, 0x14) = M2C_FIELD(arg0, u8*, 0x14);
        switch (dir) {
        case 0:
            M2C_FIELD(p, u16*, 0xA) += 0x10;
            break;
        case 1:
            M2C_FIELD(p, u16*, 0xA) += 0xC;
            M2C_FIELD(p, u16*, 0xE) -= 0xC;
            break;
        case 2:
            M2C_FIELD(p, u16*, 0xE) -= 0x10;
            break;
        case 3:
            M2C_FIELD(p, u16*, 0xA) -= 0xC;
            M2C_FIELD(p, u16*, 0xE) -= 0xC;
            break;
        case 4:
            M2C_FIELD(p, u16*, 0xA) -= 0x10;
            break;
        case 5:
            M2C_FIELD(p, u16*, 0xA) -= 0xC;
            M2C_FIELD(p, u16*, 0xE) += 0xC;
            break;
        case 6:
            M2C_FIELD(p, u16*, 0xE) += 0x10;
            break;
        case 7:
            M2C_FIELD(p, u16*, 0xA) += 0xC;
            M2C_FIELD(p, u16*, 0xE) += 0xC;
            break;
        }
        n = D_800FCFEC;
        M2C_FIELD(p, u16*, 0x90) = n;
        M2C_FIELD(arg0, u16*, 0x84) = n;
        D_800FCFEC = n + 1;
        M2C_FIELD(arg0, u8*, 0x89) = 1;
    }
}
