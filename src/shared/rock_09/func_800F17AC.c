#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8002EE10(void*);
extern s32 D_800F6C00;
#define D_800F6C02 (*(u16*)((u8*)&D_800F6C00 + 2))
extern void (*D_800F6B58[])(void*);
extern void (*D_800F6B64[])(void*);
extern void (*D_800F6B70[])(void*);
extern void (*D_800F6B7C[])(void*);
extern void (*D_800F6B88[])(void*);
extern void (*D_800F6B94[])(void*);

void func_800F17AC(void* arg0) {
    if (M2C_FIELD(arg0, s32*, 0x84) == 0 && M2C_FIELD(arg0, u8*, 0x70) == 0) {
        func_8002EE10(arg0);
    }
    M2C_FIELD(arg0, u8*, 3) = 0;
    D_800F6C02 = M2C_FIELD(arg0, u16*, 0x42) & 0x8000;
    switch (M2C_FIELD(arg0, s8*, 2)) {
    case 0:
    case 1:
        D_800F6B58[M2C_FIELD(arg0, s8*, 4)](arg0);
        break;
    case 2:
    case 3:
        D_800F6B64[M2C_FIELD(arg0, s8*, 4)](arg0);
        break;
    case 4:
    case 5:
        D_800F6B70[M2C_FIELD(arg0, s8*, 4)](arg0);
        break;
    case 6:
    case 7:
        D_800F6B7C[M2C_FIELD(arg0, s8*, 4)](arg0);
        break;
    case 8:
    case 9:
        D_800F6B88[M2C_FIELD(arg0, s8*, 4)](arg0);
        break;
    case 10:
    case 11:
        D_800F6B94[M2C_FIELD(arg0, s8*, 4)](arg0);
        break;
    }
    if (D_800F6C02 != 0) {
        M2C_FIELD(arg0, u16*, 0x42) |= D_800F6C02;
    } else {
        M2C_FIELD(arg0, u16*, 0x42) &= 0x7FFF;
    }
}
