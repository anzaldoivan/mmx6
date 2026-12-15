#include "common.h"
#include "mmx6/x4.h"

// clang-format off
#include "../shared/rock_11/func_800EFF50.c"

#include "../shared/rock_11/func_800F0050.c"
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
M2C_UNK set_animation_frame(void*, M2C_UNK, s8);
extern struct X4_PlayerObj g_Player;
extern s32 D_800FCBA4;
extern s32 D_800FCBA8;

#define F(type, off) M2C_FIELD(arg0, type*, off)

void func_800F013C(void* arg0) {
    s32 t;
    u16 x;

    F(u8, 0x5C) = 0;
    F(u8, 0x3) = 0;
    F(s32, 0x20) = 0;
    F(s32, 0x24) = 0;
    F(s32, 0x28) = 0;
    F(s32, 0x2C) = 0;
    F(u8, 0x16) = 4;
    F(u8, 0x67) = 1;
    F(void*, 0x50) = 0;
    F(s32, 0x54) = 0;
    F(s32, 0x68) = 0;
    if (D_800FD51D != 0) {
        F(u8, 0x3) = 0;
        F(u8, 0x4)++;
        return;
    }
    t = F(s8, 0x2) & 0xF0;
    switch (t) {
    case 0:
        F(u8, 0x60) = 4;
        F(u8, 0x16) = 4;
        ((void (*)(void*, s32, s32))set_animation_frame)(arg0, 0x20, 0xA);
        F(s8, 0x14) = -1;
        F(s16, 0x88) = 0;
        F(s16, 0xA) = 0xA0;
        F(s16, 0xE) = 0x38;
        {
            s32 py;
            struct X4_PlayerObj* pl = &g_Player;
            F(s16, 0x8C) = pl->x_pos.u.hi;
            py = pl->y_pos.u.hi;
            F(u8, 0x5) = 0;
            F(s16, 0x8E) = py;
        }
        ((void (*)(s32, s32, void*))play_sound)(2, 0x30, arg0);
        break;
    case 0x10:
        F(u8, 0x60) = 6;
        F(u8, 0x3) = 0;
        F(s16, 0x88) = 3;
        F(u8, 0x5) = 1;
        break;
    case 0x20:
        F(void*, 0x50) = &D_800FCBA4;
        F(u8, 0x62) = 5;
        F(u8, 0x3) = 0;
        F(u8, 0x60) = 4;
        F(s16, 0x88) = 6;
        F(u8, 0x5) = 2;
        break;
    case 0x30:
        ((void (*)(s32, s32, void*))play_sound)(2, 0x3A, arg0);
        ((void (*)(void*, s32))set_animation)(arg0, 0x3E);
        x = F(u16, 0xA);
        F(u8, 0x16) = 0x22;
        F(u16, 0x8C) = x;
        if (F(u8, 0x15) == 0) {
            F(u16, 0xA) = x + 0x80;
        } else {
            F(u16, 0xA) = x - 0x80;
        }
        F(u8, 0x3) = 1;
        F(u8, 0x60) = 4;
        F(void*, 0x50) = &D_800FCBA8;
        F(s16, 0x88) = 6;
        F(u8, 0x5) = 3;
        break;
    }
    F(u8, 0x4) = 1;
    F(u8, 0x6) = 0;
    F(u8, 0x7) = 0;
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK set_animation_frame(void*, M2C_UNK, s8);
void func_800F40F4(u8* arg0, u8 arg1, s16 arg2, s16 arg3);
extern struct X4_BackgroundObj background_objects[3];
extern s32 D_800FCB9C;

#define F(type, off) M2C_FIELD(arg0, type*, off)

void func_800F0330(void* arg0) {
    s32 x;
    s32 y;
    s16 i;
    s16 j;

    F(u8, 0x3) = 1;
    x = ((s16)(F(u16, 0x8C) - background_objects[0].x_pos.u.hi) - 0xA0) *
            F(s16, 0x88) / 39 +
        0xA0;
    y = ((s16)(F(u16, 0x8E) - background_objects[0].y_pos.u.hi) - 0x38) *
            F(s16, 0x88) / 39 +
        0x38;
    F(s16, 0xA) = x;
    F(s16, 0xE) = y;
    ((void (*)(void*, s32, s16))set_animation_frame)(arg0, 0x20,
                                                     F(s16, 0x88) / 3);
    j = F(s16, 0x88);
    for (i = 0; i < 5; i++) {
        j -= 2;
        if (j >= 0) {
            func_800F40F4(arg0, 3, j, 1);
        }
    }
    if (F(s16, 0x88) == 0x27) {
        F(void*, 0x50) = &D_800FCB9C;
        F(s16, 0x88) = 0;
        F(u8, 0x14) = 0;
        F(s16, 0xA) = F(s16, 0x8C);
        F(s16, 0xE) = F(s16, 0x8E);
        F(u8, 0x6)++;
        return;
    }
    F(s16, 0x88)++;
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 set_animation();
void move_object();

void func_800F04E0(struct X4_BaseObj* self) {
    struct X4_BaseObj* parent;
    s32 v;
    s8 step;

    parent = *(struct X4_BaseObj**)((u8*)self + 0x7C);
    if (parent->on_screen != 0 && *(s32*)((u8*)parent + 0x54) != 0) {
        step = self->action_phase;
        if (step == 0) {
            v = self->unk15;
            if (v != 0) {
                v = 0xC0000;
            } else {
                v = 0xFFF40000;
            }
            *(s32*)((u8*)self + 0x20) = v;
            // !FAKE: goto shares the step-advance tail with step 1; duplicating the tail moved bytes
            goto next;
        } else if (step == 1) {
            if (self->unk15 == 0) {
                if (*(s16*)((u8*)self + 0x8C) - 0x84 >= self->x_pos.i.hi) {
                    self->x_pos.i.hi = *(s16*)((u8*)self + 0x8C) - 0x84;
                } else {
                    move_object(self);
                }
            } else if (self->x_pos.i.hi >= *(s16*)((u8*)self + 0x8C) + 0x84) {
                self->x_pos.i.hi = *(s16*)((u8*)self + 0x8C) + 0x84;
            } else {
                move_object(self);
            }
            if (parent->action_phase == 1) {
                set_animation(self, 0x3F);
            next:
                self->action_phase++;
            }
            return;
        } else if (step == 2) {
            if (*(s8*)((u8*)self + 0x45) == 1) {
                // !FAKE: goto shares the off tail with the parent check; duplicating the tail moved bytes
                goto off;
            }
        }
        return;
    }
off:
    self->on_screen = 0;
    self->state++;
}

// clang-format off
#include "../shared/rock_11/func_800F062C.c"
// clang-format on

#include "common.h"
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_8002A47C(s32);

void func_800F0DE0(void* arg0) {
    void* p;

    p = M2C_FIELD(arg0, void**, 0x50);
    if (M2C_FIELD(p, u8*, 7) & 1) {
        M2C_FIELD(arg0, u8*, 3) = 0;
        M2C_FIELD(arg0, u8*, 4) += 1;
        return;
    }
    M2C_FIELD(arg0, s16*, 0xA) =
        M2C_FIELD(p, s16*, 0xA) + M2C_FIELD(arg0, s16*, 8);
    M2C_FIELD(arg0, s16*, 0xE) =
        M2C_FIELD(p, s16*, 0xE) + M2C_FIELD(arg0, s16*, 0xC);
    switch (M2C_FIELD(arg0, s8*, 0x45)) {
    case 1:
        M2C_FIELD(arg0, s16*, 0x42) =
            (((func_8002A47C(M2C_FIELD(p, s8*, 1)) + 2) * 4 + 0x20) % 16) |
            (((func_8002A47C(M2C_FIELD(p, s8*, 1)) + 10) / 4 + 0x1E0) << 6);
        break;
    case 2:
        M2C_FIELD(arg0, s16*, 0x42) =
            (((func_8002A47C(M2C_FIELD(p, s8*, 1)) + 3) * 4 + 0x20) % 16) |
            (((func_8002A47C(M2C_FIELD(p, s8*, 1)) + 11) / 4 + 0x1E0) << 6);
        break;
    }
}
