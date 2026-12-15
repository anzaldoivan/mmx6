#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

extern s32 D_800970A0;
#define D_800970A0 (*(struct X4_PlayerObj*)&D_800970A0)
u8 func_80030234(struct X4_PlayerObj*, s16, s16);
extern void (*D_800F8DF0[])(void*);
extern void (*D_800F8DF8)(void*);

#define F530_FLD(p, type, off) (*(type*)((u8*)(p) + (off)))
static inline u8 f530_tile(struct X4_PlayerObj* p, s16 x, s16 y) {
    if (p->terrain_box == 0) {
        return 0;
    }
    return func_80030234(p, x, y);
}
#define F530_TILE(dy)                                                          \
    f530_tile(&D_800970A0, D_800970A0.x_pos.i.hi,                              \
              D_800970A0.terrain_box->unk1 +                                   \
                  (D_800970A0.y_pos.i.hi + D_800970A0.terrain_box->unk3) +     \
                  (dy))
#define F530_MAX(a, b) ((a) > (b) ? (a) : (b))
#define F530_MIN(a, b) ((a) < (b) ? (a) : (b))
#define F530_ABS(x) ((x) >= 0 ? (x) : -(x))
#define F530_NEG()                                                             \
    {                                                                          \
        D_800970A0.x_pos.val =                                                 \
            F530_FLD(&D_800970A0, s32, 0x13C) +                                \
            F530_MAX(dx - 0x38000, -F530_FLD(&D_800970A0, s32, 0x104));        \
        D_800970A0.y_pos.val += F530_ABS(                                      \
            F530_MAX(dx - 0x38000, -F530_FLD(&D_800970A0, s32, 0x104)));       \
    }
#define F530_POS()                                                             \
    {                                                                          \
        D_800970A0.x_pos.val =                                                 \
            F530_FLD(&D_800970A0, s32, 0x13C) +                                \
            F530_MIN(dx + 0x38000, F530_FLD(&D_800970A0, s32, 0x104));         \
        D_800970A0.y_pos.val += F530_ABS(                                      \
            F530_MIN(dx + 0x38000, F530_FLD(&D_800970A0, s32, 0x104)));        \
    }

#define F530_CALL()                                                            \
    {                                                                          \
        D_800F8DF0[(s8)arg0[4]](arg0);                                         \
        arg0[0x1C] = D_800970A0.action;                                        \
    }

// one tile-class dispatch; tile 16 re-reads the tile one row up and dispatches again
static inline s32 f530_dispatch(u8* arg0, s32 dx) {
    switch (arg0[0x20]) {
    case 17:
    case 18:
    case 19:
    case 20:
        arg0[4] = 1;
        if (arg0[0x21] == 0x3C && D_800970A0.facing != 0 &&
            D_800970A0.action != 0xC) {
            D_800970A0.x_pos.val = F530_FLD(&D_800970A0, s32, 0x13C);
        } else {
            F530_NEG();
        }
        if (0) {
        case 21:
        case 22:
        case 23:
        case 24:
            arg0[4] = 1;
            if (arg0[0x21] == 0x3C && D_800970A0.facing == 0 &&
                D_800970A0.action != 0xC) {
                D_800970A0.x_pos.val = F530_FLD(&D_800970A0, s32, 0x13C);
            } else {
                F530_POS();
            }
        }
        if (0) {
        case 25:
        case 26:
            arg0[4] = 1;
            if (arg0[0x21] == 0x3C && D_800970A0.facing != 0 &&
                D_800970A0.action != 0xC) {
                D_800970A0.x_pos.val = F530_FLD(&D_800970A0, s32, 0x13C);
            } else {
                F530_NEG();
            }
        }
        if (0) {
        case 27:
        case 28:
            arg0[4] = 1;
            if (arg0[0x21] == 0x3C && D_800970A0.facing == 0 &&
                D_800970A0.action != 0xC) {
                D_800970A0.x_pos.val = F530_FLD(&D_800970A0, s32, 0x13C);
            } else {
                F530_POS();
            }
        }
        if (0) {
        case 16:
            arg0[0x20] = F530_TILE(-0x10);
            return f530_dispatch(arg0, dx);
        case 0:
            if (!(D_800970A0.latched_collision_flags & 8)) {
                if ((s8)arg0[4] == 2) {
                    D_800F8DF8(arg0);
                }
                arg0[0x1C] = D_800970A0.action;
                break;
            }
        case 60:
            F530_CALL();
            break;
        default:
            arg0[4] = 1;
            arg0[0x1C] = D_800970A0.action;
            break;
        }
        switch (arg0[0x20] = F530_TILE(0)) {
        case 0:
            if ((s8)arg0[4] != 2) {
                D_800F8DF0[(s8)arg0[4]](arg0);
            }
            arg0[0x1C] = D_800970A0.action;
            break;
        case 0x10 ... 0x1C:
        case 0x38:
            break;
        default:
            F530_CALL();
            break;
        }
        break;
    }
    return 0;
}

void func_800F0530(u8* arg0) {
    s32 dx;

    arg0[0x21] = arg0[0x20];
    arg0[0x20] = F530_TILE(0);
    dx = D_800970A0.x_pos.val - F530_FLD(&D_800970A0, s32, 0x13C);
    if (D_800970A0.state == 1) {
        f530_dispatch(arg0, dx);
    }
    if (D_800970A0.x_pos.val != F530_FLD(&D_800970A0, s32, 0x13C)) {
        arg0[0x1E] =
            D_800970A0.x_pos.val < F530_FLD(&D_800970A0, s32, 0x13C) ? 0 : 0x40;
    }
}

#undef D_800970A0
