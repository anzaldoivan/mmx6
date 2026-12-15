#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800179A4(void*, M2C_UNK);
s32 func_8002A47C(s32);
s32 func_80065944(s32);
s32 func_80065A14(s32);
extern s32 D_8007573C[];
extern s32 D_800F76AC[];
extern s32 D_800F76B0[];
extern s16 D_800F775C[];
extern void* D_800F7800;
#define D_1F800020 (*(u8**)SP(0x20))

#define ARM(flip, angle)                                                       \
    M2C_FIELD(arg0, u8*, 0x15) = flip;                                         \
    M2C_FIELD(arg0, s32*, 0x20) = func_80065A14(angle) * 48;                   \
    M2C_FIELD(arg0, s32*, 0x24) = -func_80065944(angle) * 48;                  \
    break;

void func_800F3348(void* arg0) {
    void* q;
    s32 a;
    s32 b;
    s32 c;
    u8* base;
    void* q2;
    s32 a2;
    s32 b2;
    s32 c2;
    u8* base2;
    void* p;

    p = D_800F7800;
    M2C_FIELD(arg0, s32*, 0x30) = M2C_FIELD(p, s32*, 0x30);
    M2C_FIELD(arg0, u8*, 0x14) = M2C_FIELD(p, u8*, 0x14);
    M2C_FIELD(arg0, u8*, 0x16) = 3;
    M2C_FIELD(arg0, u8*, 0x67) = 0;
    M2C_FIELD(arg0, u8*, 3) = 0;
    M2C_FIELD(arg0, s32*, 0x68) = 0;
    M2C_FIELD(arg0, s32**, 0x50) = D_800F76AC;
    M2C_FIELD(arg0, s32**, 0x54) = D_800F76B0;
    M2C_FIELD(arg0, s32**, 0x58) = D_8007573C;
    if (D_800F775C[M2C_FIELD(arg0, s8*, 7)] < 0x1F) {
        {
            void* r = D_800F7800;
            M2C_FIELD(arg0, u16*, 0x40) = 0x140;
            a = func_8002A47C(M2C_FIELD(r, s8*, 1));
        }
        b = func_8002A47C(M2C_FIELD(D_800F7800, s8*, 1));
        c = ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
        q = D_800F7800;
        M2C_FIELD(arg0, u16*, 0x42) = c;
        b = func_8002A47C(M2C_FIELD(q, s8*, 1));
        base = D_1F800020;
        M2C_FIELD(arg0, u8**, 0x3C) = base + ((s32*)base)[b];
    } else {
        {
            void* r = D_800F7800;
            M2C_FIELD(arg0, u16*, 0x40) = 0x540;
            a2 = func_8002A47C(M2C_FIELD(r, s8*, 1));
        }
        b2 = func_8002A47C(M2C_FIELD(D_800F7800, s8*, 1));
        c2 = (((a2 + 1) * 4 + 0x20) % 16) | (((b2 + 9) / 4 + 0x1E0) << 6);
        q2 = D_800F7800;
        M2C_FIELD(arg0, u16*, 0x42) = c2;
        b2 = func_8002A47C(M2C_FIELD(q2, s8*, 1));
        base2 = D_1F800020;
        M2C_FIELD(arg0, u8**, 0x3C) = base2 + ((s32*)base2)[b2 + 1];
    }
    ((void (*)(void*, s32))func_800179A4)(arg0,
                                          D_800F775C[M2C_FIELD(arg0, s8*, 7)]);
    switch ((s8)M2C_FIELD(arg0, u8*, 2)) {
    case 5:
        ARM(0, 0x700)
    case 6:
        ARM(0, 0x800)
    case 7:
        ARM(0, 0x900)
    case 8:
        ARM(0x40, 0x100)
    case 9:
        ARM(0x40, 0)
    case 10:
        ARM(0x40, 0xF00)
    }
    M2C_FIELD(arg0, s32*, 0x28) = 0;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    M2C_FIELD(arg0, u8*, 0x5C) = 4;
    M2C_FIELD(arg0, u8*, 0x60) = 4;
    M2C_FIELD(arg0, s32*, 0x8C) = 0;
    M2C_FIELD(arg0, u8*, 5) = 0;
    M2C_FIELD(arg0, u8*, 4)++;
}
