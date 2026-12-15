#include "common.h"
#include "mmx6/x4.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32**)0x1F800020)

M2C_UNK func_80016C48(M2C_UNK, M2C_UNK, void*); /* extern */
M2C_UNK func_800179A4(void*, M2C_UNK);          /* extern */
void func_80017A04();                           /* extern */
s32 func_8002A47C(s32);                         /* extern */
void* func_8002C458();                          /* extern */
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8002D230(void*);                   /* extern */
s32 func_80030ECC();                            /* extern */
s32 func_80031474(void*);                       /* extern */
M2C_UNK func_80049E50(void*);                   /* extern */
s32 func_80065944(s32);                         /* extern */
s32 func_80065A14(s32);                         /* extern */
s32 func_80065B74(s32, s32);                    /* extern */
extern s32 D_8007573C[];
extern struct X4_PlayerObj D_800970A0;
extern s16 D_800970AA;
extern s16 D_800970AE;
extern s32 D_800F76A4[];
extern s32 D_800F76A8[];
extern s32 D_800F77D8;
extern s32 D_800F77DC;
extern void* D_800F7800;
extern s8 D_800F7806;

void func_800F1C7C(void* arg0) {
    struct X4_PlayerObj* s = arg0;
    struct X4_PlayerObj* p;
    s32 i;
    u32 lo;
    u32 hi;
    s16 angle;
    s32 a;
    s32 b;
    s32 px;
    s32 py;

    ((void (*)(void*))func_8002D230)(arg0);
    if ((D_800F77D8 != 0) || (D_800F77DC != 0)) {
        s->x_vel.val = 0;
        s->y_vel.val = 0;
        s->x_accel = 0;
        s->gravity = 0;
        M2C_FIELD(arg0, s32*, 0x8C) = 0;
        ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x20, 0x20);
        s->state += 1;
        return;
    }
    if ((s->action_timer = func_80031474(arg0)) < 0) {
        s->x_vel.val = 0;
        s->y_vel.val = 0;
        s->x_accel = 0;
        s->gravity = 0;
        M2C_FIELD(arg0, s32*, 0x8C) = 1;
        s->action = 10;
    } else {
        M2C_FIELD(arg0, u32*, 0x98) += D_800F7806;
        if ((M2C_FIELD(arg0, u32*, 0x98) >= 0x10) && (s->action < 11)) {
            s->x_vel.val = 0;
            s->y_vel.val = 0;
            s->x_accel = 0;
            s->gravity = 0;
            M2C_FIELD(arg0, s32*, 0x8C) = 0;
            s->unk50 = 0;
            s->unk54 = 0;
            M2C_FIELD(arg0, s16*, 0x88) = 60;
            s->action = 20;
        }
    }
    ((void (*)(void*))func_80030ECC)(arg0);
    switch (s->action) {
    case 0:
        if (++M2C_FIELD(arg0, s32*, 0x8C) == 12) {
            s->unk50 = D_800F76A4;
            s->unk54 = (const u32*)D_800F76A8;
            if (((struct X4_PlayerObj*)&D_800970A0)->x_pos.i.hi >
                s->x_pos.i.hi) {
                s->facing = 0x40;
            } else {
                s->facing = 0;
            }
            px = ((struct X4_PlayerObj*)&D_800970A0)->x_pos.i.hi;
            M2C_FIELD(arg0, u32*, 0x90) = px;
            py = ((struct X4_PlayerObj*)&D_800970A0)->y_pos.i.hi;
            M2C_FIELD(arg0, u32*, 0x94) = py;
            angle = func_80065B74(py - s->y_pos.i.hi, px - s->x_pos.i.hi);
            s->x_vel.val = func_80065A14(angle) * 48;
            s->y_vel.val = -func_80065944(angle) * 48;
            s->action += 1;
        }
        break;
    case 1:
        if (s->x_vel.val < 0) {
            lo = s->x_pos.i.hi;
            hi = M2C_FIELD(arg0, u32*, 0x90);
            if (lo < hi) {
                s->x_vel.val = 0;
                s->x_pos.i.hi = M2C_FIELD(arg0, u32*, 0x90);
            }
        } else if (s->x_vel.val > 0) {
            hi = s->x_pos.i.hi;
            lo = M2C_FIELD(arg0, u32*, 0x90);
            if (lo < hi) {
                s->x_vel.val = 0;
                s->x_pos.i.hi = M2C_FIELD(arg0, u32*, 0x90);
            }
        }
        if (s->y_vel.val < 0) {
            hi = s->y_pos.i.hi;
            lo = M2C_FIELD(arg0, u32*, 0x94);
            if (lo < hi) {
                s->y_vel.val = 0;
                s->y_pos.i.hi = M2C_FIELD(arg0, u32*, 0x94);
            }
        } else if (s->y_vel.val > 0) {
            lo = s->y_pos.i.hi;
            hi = M2C_FIELD(arg0, u32*, 0x94);
            if (lo < hi) {
                s->y_vel.val = 0;
                s->y_pos.i.hi = M2C_FIELD(arg0, u32*, 0x94);
            }
        }
        if ((s->x_vel.val == 0) && (s->y_vel.val == 0)) {
            p = func_8002C458();
            if (p != 0) {
                p->active = s->active;
                p->id = 0x1A;
                p->character = 0xB;
                M2C_FIELD(p, void**, 0x7C) = arg0;
            }
            s->unk58 = D_8007573C;
            M2C_FIELD(arg0, s32*, 0x8C) = 0;
            M2C_FIELD(arg0, s32*, 0x90) = 0;
            s->action += 1;
        }
        break;
    case 2:
        if (D_800970AA > s->x_pos.i.hi) {
            s->facing = 0x40;
        } else {
            s->facing = 0;
        }
        if (++M2C_FIELD(arg0, s32*, 0x8C) == 60) {
            s->unk40 = 0x140;
            a = func_8002A47C(M2C_FIELD(D_800F7800, s8*, 1));
            b = func_8002A47C(M2C_FIELD(D_800F7800, s8*, 1));
            s->unk42 = ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
            i = func_8002A47C(M2C_FIELD(D_800F7800, s8*, 1));
            s->unk3C = (s8*)SPAD20 + SPAD20[i];
            ((void (*)(void*, s32))func_800179A4)(arg0, 0x13);
            M2C_FIELD(arg0, s32*, 0x8C) = 0;
            s->action_phase = 0;
            s->action += 1;
        }
        break;
    case 3:
        if (s->action_phase < 3) {
            if ((u8)s->action_timer - 0x19U < 3) {
                if (D_800970AA > s->x_pos.i.hi) {
                    s->facing = 0x40;
                    s->x_vel.val = -0x10000;
                } else {
                    s->facing = 0;
                    s->x_vel.val = 0x10000;
                }
                M2C_FIELD(arg0, s32*, 0x8C) = 0;
                s->action_phase = 3;
            } else if (s->y_pos.i.hi < D_800970AE) {
                s->y_pos.i.hi += 1;
            } else if (D_800970AE < s->y_pos.i.hi) {
                s->y_pos.i.hi -= 1;
            }
        }
        switch (s->action_phase) {
        case 0:
            if (s->x_pos.i.hi < D_800970AA) {
                s->facing = 0x40;
                s->x_vel.val = 0x8000;
            } else {
                s->facing = 0;
                s->x_vel.val = -0x8000;
            }
            s->action_phase += 1;
            break;
        case 1:
            if (s->x_vel.val < 0) {
                if (s->x_pos.i.hi < D_800970AA) {
                    M2C_FIELD(arg0, s32*, 0x8C) = 0;
                    s->action_phase += 1;
                }
            } else if (s->x_pos.i.hi > D_800970AA) {
                M2C_FIELD(arg0, s32*, 0x8C) = 0;
                s->action_phase += 1;
            }
            break;
        case 2:
            if (++M2C_FIELD(arg0, s32*, 0x8C) == 30) {
                if (s->facing != 0) {
                    s->facing = 0;
                } else {
                    s->facing = 0x40;
                }
                s->x_vel.val = -s->x_vel.val;
                s->action_phase -= 1;
            }
            break;
        case 3:
            if (++M2C_FIELD(arg0, s32*, 0x8C) == 32) {
                s->x_vel.val = 0;
                M2C_FIELD(arg0, s32*, 0x8C) = 0;
                s->action_phase += 1;
            }
            break;
        case 4:
            if (++M2C_FIELD(arg0, s32*, 0x8C) == 60) {
                s->action_phase = 0;
            }
            break;
        }
        break;
    case 10:
        if (--M2C_FIELD(arg0, s32*, 0x8C) == 0) {
            func_80016C48(2, 0x8B, arg0);
            func_80049E50(arg0);
            for (i = 0; i < 6; i++) {
                p = func_8002C458();
                if (p != 0) {
                    p->active = s->active;
                    p->id = 0x1A;
                    p->character = i + 5;
                    p->action_timer = s->character;
                    p->x_pos.i.hi = s->x_pos.i.hi;
                    p->y_pos.i.hi = s->y_pos.i.hi;
                    M2C_FIELD(p, void**, 0x7C) = arg0;
                }
            }
            s->state += 1;
        }
        break;
    case 20:
        if (--M2C_FIELD(arg0, s16*, 0x88) == 0) {
            s->on_screen = 0;
            s->state += 1;
        } else if (M2C_FIELD(arg0, s16*, 0x88) & 1) {
            ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x20, 0x20);
        } else {
            s->on_screen = 0;
        }
        break;
    }
    if ((s->action != 10) || (M2C_FIELD(arg0, s32*, 0x8C) & 1)) {
        ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x20, 0x20);
    }
    func_80017A04(arg0);
}
