#include "common.h"
#include "mmx6/x4.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_80016C48(M2C_UNK, M2C_UNK, void*); /* extern */
M2C_UNK func_800179A4(void*, M2C_UNK);          /* extern */
M2C_UNK func_80017A04();                        /* extern */
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8002D230(void*);                   /* extern */
s32 func_8002D2D4();                            /* extern */
M2C_UNK func_80030ECC(void*);                   /* extern */
s32 func_80031474(void*);                       /* extern */
s32 func_80065944(s32);                         /* extern */
s32 func_80065A14(s32);                         /* extern */
s32 func_80065B74(s32, s32);                    /* extern */
extern struct X4_PlayerObj g_Player;
extern s16 D_800FCE4C;
extern s16 D_800FCE4E;
extern s16 D_800FCE52;
extern s16 D_800FCE54;
extern s32 D_800FCE58;
extern s32 D_800FCE5C;
extern void* D_800FCE60;

#define SELF_X M2C_FIELD(arg0, s16*, 0xA)
#define SELF_Y M2C_FIELD(arg0, s16*, 0xE)

void func_800FABC0(void* arg0) {
    s32 ret;
    s32 temp_s0;
    s32 dx;
    s32 pad[2];

    if (D_800FCE5C != 0 || D_800FCE58 != 0) {
        M2C_FIELD(arg0, u8*, 4) = 2;
        return;
    }
    M2C_FIELD(arg0, u8*, 0x5C) = 0x64;
    ret = func_80031474(arg0);
    func_80030ECC(arg0);
    if (ret > 0 && ret != 0x7F) {
        M2C_FIELD(arg0, u8*, 5) = 4;
        M2C_FIELD(arg0, u8*, 6) = 0;
    }
    switch (M2C_FIELD(arg0, s8*, 5)) {
    case 0:
    case 1:
        switch (M2C_FIELD(arg0, s8*, 6)) {
        case 0:
            if (SELF_X < D_800FCE4C - 0x10 || D_800FCE4E + 0x10 < SELF_X ||
                SELF_Y < D_800FCE52 || D_800FCE54 < SELF_Y) {
                M2C_FIELD(arg0, s32*, 0x20) = 0;
                M2C_FIELD(arg0, s32*, 0x24) = 0;
                M2C_FIELD(arg0, s32*, 0x8C) = 0;
                M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
            }
            break;
        case 1:
            if (++M2C_FIELD(arg0, s32*, 0x8C) == 0xB4) {
                func_80016C48(2, 0x43, arg0);
                temp_s0 = (s16)func_80065B74(
                    M2C_FIELD(D_800FCE60, s16*, 0xE) - SELF_Y,
                    M2C_FIELD(D_800FCE60, s16*, 0xA) - SELF_X);
                M2C_FIELD(arg0, s32*, 0x20) = func_80065A14(temp_s0) * 0x30;
                M2C_FIELD(arg0, s32*, 0x24) = -func_80065944(temp_s0) * 0x30;
                M2C_FIELD(arg0, s32*, 0x24) =
                    (M2C_FIELD(arg0, s32*, 0x24) * 3) >> 1;
                M2C_FIELD(arg0, s32*, 0x20) =
                    (M2C_FIELD(arg0, s32*, 0x20) * 3) / 2;
                if (M2C_FIELD(arg0, s32*, 0x20) < 0) {
                    M2C_FIELD(arg0, u8*, 0x15) = 0;
                } else {
                    M2C_FIELD(arg0, u8*, 0x15) = 0x40;
                }
                M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
            }
            break;
        case 2:
            dx = (M2C_FIELD(D_800FCE60, s16*, 0xA) - SELF_X) < 0
                     ? SELF_X - M2C_FIELD(D_800FCE60, s16*, 0xA)
                     : M2C_FIELD(D_800FCE60, s16*, 0xA) - SELF_X;
            if (dx + ((M2C_FIELD(D_800FCE60, s16*, 0xE) - SELF_Y) < 0
                          ? SELF_Y - M2C_FIELD(D_800FCE60, s16*, 0xE)
                          : M2C_FIELD(D_800FCE60, s16*, 0xE) - SELF_Y) <
                0x40) {
                if (SELF_X < M2C_FIELD(D_800FCE60, s16*, 0xA)) {
                    M2C_FIELD(D_800FCE60, u8*, 0x15) = 0;
                } else {
                    M2C_FIELD(D_800FCE60, u8*, 0x15) = 0x40;
                }
                ((void (*)(void*, s32))func_800179A4)(D_800FCE60, 3);
                M2C_FIELD(arg0, s32*, 0x8C) = 0;
                M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
            }
            break;
        case 3:
            if (++M2C_FIELD(arg0, s32*, 0x8C) == 0xA) {
                M2C_FIELD(arg0, u8*, 4) = 2;
            }
            break;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s8*, 6) == 0) {
            if (SELF_X < D_800FCE4C - 0x50 || D_800FCE4E + 0x50 < SELF_X ||
                SELF_Y < D_800FCE52 - 0x28 || D_800FCE54 + 0x28 < SELF_Y) {
                M2C_FIELD(arg0, u8*, 4) = 2;
            }
        }
        break;
    case 3:
        switch (M2C_FIELD(arg0, s8*, 6)) {
        case 0:
            if (SELF_X < D_800FCE4C || D_800FCE4E < SELF_X ||
                SELF_Y < D_800FCE52 || D_800FCE54 < SELF_Y) {
                M2C_FIELD(arg0, s32*, 0x20) = 0;
                M2C_FIELD(arg0, s32*, 0x24) = 0;
                M2C_FIELD(arg0, s32*, 0x8C) = 0;
                M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
            }
            break;
        case 1:
            if (++M2C_FIELD(arg0, s32*, 0x8C) == 0x78) {
                func_80016C48(2, 0x43, arg0);
                temp_s0 = (s16)func_80065B74(g_Player.y_pos.i.hi - SELF_Y,
                                             g_Player.x_pos.i.hi - SELF_X);
                M2C_FIELD(arg0, s32*, 0x20) = func_80065A14(temp_s0) * 0x30;
                M2C_FIELD(arg0, s32*, 0x24) = -func_80065944(temp_s0) * 0x30;
                M2C_FIELD(arg0, s32*, 0x24) =
                    (M2C_FIELD(arg0, s32*, 0x24) * 3) >> 1;
                M2C_FIELD(arg0, s32*, 0x20) =
                    (M2C_FIELD(arg0, s32*, 0x20) * 3) / 2;
                if (M2C_FIELD(arg0, s32*, 0x20) < 0) {
                    M2C_FIELD(arg0, u8*, 0x15) = 0;
                } else {
                    M2C_FIELD(arg0, u8*, 0x15) = 0x40;
                }
                M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
            }
            break;
        case 2:
            if (SELF_X < D_800FCE4C - 0x50 || D_800FCE4E + 0x50 < SELF_X ||
                SELF_Y < D_800FCE52 - 0x28 || D_800FCE54 + 0x28 < SELF_Y) {
                M2C_FIELD(arg0, u8*, 4) = 2;
            }
            break;
        }
        break;
    case 4:
        switch (M2C_FIELD(arg0, s8*, 6)) {
        case 0:
            M2C_FIELD(arg0, s32*, 0x50) = 0;
            M2C_FIELD(arg0, s32*, 0x54) = 0;
            if (M2C_FIELD(arg0, s32*, 0x20) < 0 ||
                (M2C_FIELD(arg0, s32*, 0x20) <= 0 && (func_8002D2D4() & 1))) {
                M2C_FIELD(arg0, s32*, 0x20) = 0x50000;
                M2C_FIELD(arg0, u8*, 0x15) = 0x40;
            } else {
                M2C_FIELD(arg0, s32*, 0x20) = -0x50000;
                M2C_FIELD(arg0, u8*, 0x15) = 0;
            }
            if (func_8002D2D4() & 1) {
                M2C_FIELD(arg0, s32*, 0x24) = 0x50000;
            } else {
                M2C_FIELD(arg0, s32*, 0x24) = -0x50000;
            }
            M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
            break;
        case 1:
            if (SELF_X < D_800FCE4C - 0x50 || D_800FCE4E + 0x50 < SELF_X ||
                SELF_Y < D_800FCE52 - 0x28 || D_800FCE54 + 0x28 < SELF_Y) {
                M2C_FIELD(arg0, u8*, 4) = 2;
            }
            break;
        }
        if (++M2C_FIELD(arg0, s32*, 0x8C) & 1) {
            func_8002CCB0(arg0, 0x20, 0x10);
        }
        func_80017A04(arg0);
        func_8002D230(arg0);
        return;
    }
    func_8002CCB0(arg0, 0x20, 0x10);
    func_80017A04(arg0);
    func_8002D230(arg0);
}

#undef SELF_X
#undef SELF_Y
