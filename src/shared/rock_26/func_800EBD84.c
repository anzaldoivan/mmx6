#include "common.h"
#include "mmx6/x4.h"

extern struct X4_PlayerObj D_800970A0;
u8 func_80030234(struct X4_PlayerObj*, s16, s16);

#define EBD84_FLD(p, type, off) (*(type*)((u8*)(p) + (off)))

static inline u8 ebd84_tile(struct X4_PlayerObj* p, s16 x, s16 y) {
    if (D_800970A0.terrain_box == 0) {
        return 0;
    }
    return func_80030234(p, x, y);
}

#define EBD84_Y()                                                              \
    (p->terrain_box->unk1 + (p->y_pos.i.hi + p->terrain_box->unk3))

void func_800EBD84(u8* arg0) {
    struct X4_PlayerObj* p = &D_800970A0;

    arg0[0x1F] = 0;
    if (p->state != 1) {
        return;
    }
    if (!(p->collision_flags & 8)) {
        return;
    }
    if (p->nova_strike_active == 2) {
        return;
    }
    if (ebd84_tile(p, p->x_pos.i.hi, EBD84_Y()) == 0x38) {
        return;
    }
    if (ebd84_tile(p, p->x_pos.i.hi + p->terrain_box->unk2 - 1, EBD84_Y()) ==
        0x38) {
        return;
    }
    if (ebd84_tile(p, p->x_pos.i.hi - p->terrain_box->unk2, EBD84_Y()) ==
        0x38) {
        return;
    }
    switch (D_800970A0.action) {
    case 0:
    case 48:
        return;
    case 2:
    case 26:
        EBD84_FLD(arg0, s32, 0x14) = D_800970A0.x_pos.val - D_800970A0.unk13C;
        if (arg0[0x1C] == 3) {
            if (arg0[0x1E] == 0) {
                EBD84_FLD(arg0, s32, 0x14) = -0x8000;
            } else {
                EBD84_FLD(arg0, s32, 0x14) = 0x8000;
            }
        }
        if (arg0[0x1C] == 4) {
            if (arg0[0x1E] == 0) {
                EBD84_FLD(arg0, s32, 0x14) = -0x20000;
            } else {
                EBD84_FLD(arg0, s32, 0x14) = 0x20000;
            }
        }
        if (arg0[0x1C] == 0x4A) {
            if (arg0[0x1E] != 0) {
                EBD84_FLD(arg0, s32, 0x14) = 0x20000;
            } else {
                EBD84_FLD(arg0, s32, 0x14) = -0x20000;
            }
        }
        // !FAKE: goto shares the common tail with cases 5 and 8; folding the arms removes it
        goto common;
    case 5:
    case 8:
        EBD84_FLD(arg0, s32, 0x14) = D_800970A0.x_vel.val;
        if (arg0[0x1C] == 0x23) {
            if (arg0[0x1E] != 0) {
                EBD84_FLD(arg0, s32, 0x14) = 0x20000;
            } else {
                EBD84_FLD(arg0, s32, 0x14) = -0x20000;
            }
        }
    common:
        if (arg0[0x1E] != 0) {
            EBD84_FLD(arg0, s32, 0x18) = -0x1800;
            arg0[0x1D] = 1;
        } else {
            EBD84_FLD(arg0, s32, 0x18) = 0x1800;
            arg0[0x1D] = 0;
        }
        break;
    case 12:
        if (D_800970A0.action_phase != 2) {
            return;
        }
        EBD84_FLD(arg0, s32, 0x14) = 0;
        arg0[0x1F] = (D_800970A0.x_vel.val >= 0 ? D_800970A0.x_vel.val
                                                : -D_800970A0.x_vel.val) /
                     0xC000;
        arg0[0x1E] = D_800970A0.facing;
        if (arg0[0x1E] != 0) {
            EBD84_FLD(arg0, s32, 0x18) = 0x2800;
            arg0[0x1D] = 3;
        } else {
            EBD84_FLD(arg0, s32, 0x18) = -0x2800;
            arg0[0x1D] = 2;
        }
        break;
    default:
        return;
    }
    arg0[4]++;
    EBD84_FLD(arg0, s32, 0x14) = EBD84_FLD(arg0, s32, 0x14) * 4 / 3;
}
