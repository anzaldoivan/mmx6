#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_80016C48(M2C_UNK, M2C_UNK, void*);
M2C_UNK func_800179A4(void*, M2C_UNK);
M2C_UNK func_800179D0(void*, M2C_UNK, s8);
s32 func_8002A47C(s32);
s32 func_8002D2D4();
void func_800F1048(void*);
extern u8 D_800FC9AC[];
extern s32 D_800FCBD8[];
extern s8 D_800FD51D;

#define SETANIM ((void (*)(void*, M2C_UNK))func_800179A4)

#define SET_C(n, s)                                                            \
    SETANIM(self, (n));                                                        \
    M2C_FIELD(self, u8*, 0x16) = (s);                                          \
    break

#define SET_D(n, s)                                                            \
    SETANIM(self, (n));                                                        \
    M2C_FIELD(self, u8*, 0x16) = (s);                                          \
    M2C_FIELD(self, u8*, 0x15) = 0;                                            \
    break

#define SET_A(n, s)                                                            \
    SETANIM(self, (n));                                                        \
    M2C_FIELD(self, u8*, 0x16) = (s);                                          \
    M2C_FIELD(self, u16*, 0x8) = -0x20;                                        \
    M2C_FIELD(self, u8*, 0x15) = 0;                                            \
    break

#define SET_B(n, s)                                                            \
    SETANIM(self, (n));                                                        \
    M2C_FIELD(self, u8*, 0x16) = (s);                                          \
    M2C_FIELD(self, u16*, 0x8) = 0x20;                                         \
    M2C_FIELD(self, u8*, 0x15) = 0x40;                                         \
    break

#define TAIL(k)                                                                \
    M2C_FIELD(self, u8*, 3) = 1;                                               \
    M2C_FIELD(self, u16*, 0xA) =                                               \
        M2C_FIELD(p, u16*, 0xA) + M2C_FIELD(self, u16*, 0x8);                  \
    M2C_FIELD(self, u16*, 0xE) =                                               \
        M2C_FIELD(p, u16*, 0xE) + M2C_FIELD(self, u16*, 0xC);                  \
    M2C_FIELD(self, u8*, 5) = (k)

void func_800F062C(void* self) {
    void* p;

    p = M2C_FIELD(self, void**, 0x50);
    M2C_FIELD(self, u8*, 3) = 0;
    M2C_FIELD(self, u8*, 6) = 0;
    M2C_FIELD(self, u8*, 4)++;
    switch (M2C_FIELD(self, s8*, 2) & 0xF0) {
    case 0x00:
        switch (M2C_FIELD(self, s8*, 2) & 0xF) {
        case 0:
            SETANIM(self, 1);
            M2C_FIELD(self, u8*, 0x16) = 0x37;
            M2C_FIELD(self, s16*, 0x42) =
                (((func_8002A47C(M2C_FIELD(p, s8*, 1)) + 2) * 4 + 0x20) % 16) |
                (((func_8002A47C(M2C_FIELD(p, s8*, 1)) + 10) / 4 + 0x1E0) << 6);
            M2C_FIELD(self, u8*, 3) = 1;
            M2C_FIELD(self, u16*, 0xC) = -0x10;
            M2C_FIELD(self, u16*, 0xA) =
                M2C_FIELD(p, u16*, 0xA) + M2C_FIELD(self, u16*, 0x8);
            M2C_FIELD(self, u16*, 0xE) =
                M2C_FIELD(p, u16*, 0xE) + M2C_FIELD(self, u16*, 0xC);
            M2C_FIELD(self, u8*, 5) = 0;
            break;
        case 1:
            func_80016C48(2, 0x2F, self);
        case 2:
            M2C_FIELD(self, u8*, 0x16) = 0x30;
            SETANIM(self, 0);
            TAIL(2);
            break;
        case 3:
            M2C_FIELD(self, u8*, 0x16) = 5;
            M2C_FIELD(self, s8*, 0x14) = -1;
            M2C_FIELD(self, u8*, 5) = 3;
            func_800F1048(self);
            break;
        case 4:
            M2C_FIELD(self, u8*, 0x16) = 2;
            M2C_FIELD(self, s8*, 0x14) = -1;
            M2C_FIELD(self, u8*, 5) = 4;
            break;
        }
        break;
    case 0x10:
        switch (M2C_FIELD(self, s8*, 2) & 0xF) {
        case 0:
            SET_A(2, 0x34);
        case 1:
            SET_B(2, 0x34);
        case 2:
            SET_C(3, 0x35);
        case 3:
            SET_C(4, 0x36);
        }
        TAIL(1);
        break;
    case 0x20:
        switch (M2C_FIELD(self, s8*, 2) & 0xF) {
        case 0:
            SET_C(5, 0x33);
        case 1:
            SET_A(6, 0x34);
        case 2:
            SET_B(6, 0x34);
        case 3:
            SET_C(7, 0x35);
        case 4:
            SET_C(8, 0x36);
        case 5:
            SET_A(9, 0x34);
        case 6:
            SET_B(9, 0x34);
        case 7:
            SET_C(0xA, 0x35);
        case 8:
            SET_C(0xB, 0x36);
        case 9:
            ((void (*)(void*, M2C_UNK, s8))func_800179D0)(self, 5, 1);
            M2C_FIELD(self, u8*, 0x16) = 0x33;
            break;
        case 10:
            SET_C(0x51, 0x33);
        }
        TAIL(1);
        break;
    case 0x30:
        switch (M2C_FIELD(self, s8*, 2) & 0xF) {
        case 0:
            SET_C(0xC, 0x32);
        case 1:
            SET_A(0xD, 0x33);
        case 2:
            SET_B(0xD, 0x33);
        case 3:
            SET_C(0xE, 0x34);
        case 4:
            SET_C(0xF, 0x35);
        case 5:
            SET_C(0x10, 0x36);
        case 6:
            SET_C(0x4B, 0x32);
        case 7:
            SET_A(0x4C, 0x33);
        case 8:
            SET_B(0x4C, 0x33);
        case 9:
            SET_C(0x4D, 0x34);
        case 10:
            SET_C(0x4E, 0x35);
        case 11:
            SET_C(0x4F, 0x36);
        }
        TAIL(1);
        break;
    case 0x40:
        switch (M2C_FIELD(self, s8*, 2) & 0xF) {
        case 0:
            SET_D(0x11, 0x33);
        case 1:
            SET_A(0x12, 0x33);
        case 2:
            SET_B(0x12, 0x33);
        case 3:
            SET_C(0x13, 0x34);
        case 4:
            SET_C(0x14, 0x35);
        case 5:
            SET_D(0x15, 0x33);
        case 6:
            SET_A(0x16, 0x33);
        case 7:
            SET_B(0x16, 0x33);
        case 8:
            SET_C(0x17, 0x34);
        case 9:
            SET_C(0x18, 0x35);
        }
        TAIL(1);
        break;
    case 0x50:
        switch (M2C_FIELD(self, s8*, 2) & 0xF) {
        case 0:
            SET_D(0x19, 0x33);
        case 1:
            SET_A(0x1A, 0x33);
        case 2:
            SET_B(0x1A, 0x33);
        case 3:
            SET_C(0x1B, 0x34);
        case 4:
            SET_C(0x1C, 0x35);
        }
        TAIL(1);
        break;
    case 0x60:
        M2C_FIELD(self, u8*, 0x16) = 4;
        M2C_FIELD(self, u8*, 3) = 1;
        SETANIM(self, D_800FC9AC[func_8002D2D4() & 3]);
        M2C_FIELD(self, s32*, 0x20) = 0;
        M2C_FIELD(self, s32*, 0x28) = 0;
        M2C_FIELD(self, s32*, 0x24) = 0;
        M2C_FIELD(self, s32*, 0x2C) = D_800FCBD8[func_8002D2D4() & 3];
        M2C_FIELD(self, u8*, 5) = 5;
        break;
    case 0x70:
        switch (M2C_FIELD(self, s8*, 2) & 0xF) {
        case 0:
            SET_D(0x1D, 0x34);
        case 1:
            SET_A(0x1E, 0x35);
        case 2:
            SET_B(0x1E, 0x35);
        case 3:
            SET_C(0x1F, 0x35);
        }
        TAIL(1);
        break;
    }
    if (D_800FD51D != 0 && M2C_FIELD(self, s8*, 2) < 5 &&
        M2C_FIELD(self, s8*, 2) >= 3) {
        M2C_FIELD(self, u8*, 3) = 0;
        M2C_FIELD(self, u8*, 4)++;
    }
}
