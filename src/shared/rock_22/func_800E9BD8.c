#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

extern struct X4_PlayerObj D_800970A0;
u8 func_80030234(struct X4_PlayerObj*, s16, s16);
extern void (*D_800FB6EC[])(void*);
extern void (*D_800FB6F4)(void*);

#define E9BD8_MAX(a, b) ((a) > (b) ? (a) : (b))
#define E9BD8_MIN(a, b) ((a) < (b) ? (a) : (b))
#define E9BD8_ABS(x) ((x) >= 0 ? (x) : -(x))

static inline u8 e9bd8_tile(struct X4_PlayerObj* p, s16 x, s16 y) {
    if (p->terrain_box == 0) {
        return 0;
    }
    return func_80030234(p, x, y);
}

#define E9BD8_TILE(dy)                                                         \
    e9bd8_tile(&D_800970A0, D_800970A0.x_pos.i.hi,                             \
               D_800970A0.terrain_box->unk1 +                                  \
                   (D_800970A0.y_pos.i.hi + D_800970A0.terrain_box->unk3) +    \
                   (dy))

#define E9BD8_NEG()                                                            \
    {                                                                          \
        D_800970A0.x_pos.val =                                                 \
            D_800970A0.unk13C +                                                \
            E9BD8_MAX(dx - 0x38000, -D_800970A0.dash_speed);                   \
        D_800970A0.y_pos.val +=                                                \
            E9BD8_ABS(E9BD8_MAX(dx - 0x38000, -D_800970A0.dash_speed));        \
    }
#define E9BD8_POS()                                                            \
    {                                                                          \
        D_800970A0.x_pos.val = D_800970A0.unk13C +                             \
                               E9BD8_MIN(dx + 0x38000, D_800970A0.dash_speed); \
        D_800970A0.y_pos.val +=                                                \
            E9BD8_ABS(E9BD8_MIN(dx + 0x38000, D_800970A0.dash_speed));         \
    }

#define E9BD8_CALL()                                                           \
    {                                                                          \
        D_800FB6EC[(s8)arg0[4]](arg0);                                         \
        arg0[0x1C] = D_800970A0.action;                                        \
    }

/* one tile-class dispatch; tile 16 re-reads the tile one row up and dispatches again */
static inline s32 e9bd8_dispatch(u8* arg0, s32 dx) {
    switch (arg0[0x20]) {
    case 17:
    case 18:
    case 19:
    case 20:
        arg0[4] = 1;
        if (arg0[0x21] == 0x3C && D_800970A0.facing != 0 &&
            D_800970A0.action != 0xC) {
            D_800970A0.x_pos.val = D_800970A0.unk13C;
        } else {
            E9BD8_NEG();
        }
        if (0) {
        case 21:
        case 22:
        case 23:
        case 24:
            arg0[4] = 1;
            if (arg0[0x21] == 0x3C && D_800970A0.facing == 0 &&
                D_800970A0.action != 0xC) {
                D_800970A0.x_pos.val = D_800970A0.unk13C;
            } else {
                E9BD8_POS();
            }
        }
        if (0) {
        case 25:
        case 26:
            arg0[4] = 1;
            if (arg0[0x21] == 0x3C && D_800970A0.facing != 0 &&
                D_800970A0.action != 0xC) {
                D_800970A0.x_pos.val = D_800970A0.unk13C;
            } else {
                E9BD8_NEG();
            }
        }
        if (0) {
        case 27:
        case 28:
            arg0[4] = 1;
            if (arg0[0x21] == 0x3C && D_800970A0.facing == 0 &&
                D_800970A0.action != 0xC) {
                D_800970A0.x_pos.val = D_800970A0.unk13C;
            } else {
                E9BD8_POS();
            }
        }
        if (0) {
        case 16:
            arg0[0x20] = E9BD8_TILE(-0x10);
            return e9bd8_dispatch(arg0, dx);
        case 0:
            if (!(D_800970A0.latched_collision_flags & 8)) {
                if ((s8)arg0[4] == 2) {
                    D_800FB6F4(arg0);
                }
                arg0[0x1C] = D_800970A0.action;
                break;
            }
        case 60:
            E9BD8_CALL();
            break;
        default:
            arg0[4] = 1;
            arg0[0x1C] = D_800970A0.action;
            break;
        }
        switch (arg0[0x20] = E9BD8_TILE(0)) {
        case 0:
            if ((s8)arg0[4] != 2) {
                D_800FB6EC[(s8)arg0[4]](arg0);
            }
            arg0[0x1C] = D_800970A0.action;
            break;
        case 0x10 ... 0x1C:
        case 0x38:
            break;
        default:
            E9BD8_CALL();
            break;
        }
        break;
    }
    return 0;
}

void func_800E9BD8(u8* arg0) {
    s32 dx;

    arg0[0x21] = arg0[0x20];
    arg0[0x20] = E9BD8_TILE(0);
    dx = D_800970A0.x_pos.val - D_800970A0.unk13C;
    if (D_800970A0.state == 1) {
        e9bd8_dispatch(arg0, dx);
    }
    if (D_800970A0.x_pos.val != D_800970A0.unk13C) {
        arg0[0x1E] = D_800970A0.x_pos.val < D_800970A0.unk13C ? 0 : 0x40;
    }
}
