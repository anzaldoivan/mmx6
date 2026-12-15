// rolefeed (3.1 T4): func_800F461C of src/rock_22/E9860.c
// clang-format off
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void func_800F55A8(struct X4_VisualObj*);

extern M2C_UNK D_8007433C;
extern u8 D_800FC8D0[];
extern u8 D_800FC8D8[];

void func_800F461C(struct X4_PlayerObj* self) {
    struct X4_PlayerObj* parent;
    s8 kind;

    self->state++;
    self->on_screen = 1;
    self->hp = 1;
    self->unk60 = 6;
    self->unk50 = D_800FC8D0;
    self->unk58 = &D_8007433C;
    self->terrain_box = (void*)D_800FC8D8;
    self->unk54 = D_800FC8D0;
    kind = self->character;
    self->x_vel.val = 0;
    self->x_accel = 0;
    self->y_vel.val = 0;
    self->gravity = 0;
    self->unk42 &= 0x7FFF;
    parent = M2C_FIELD(self, struct X4_PlayerObj**, 0x7C);
    if (kind == 0) {
        if (self->facing == 0) {
            self->x_pos.i.hi = parent->x_pos.i.hi - 0x20;
        } else {
            self->x_pos.i.hi = parent->x_pos.i.hi + 0x20;
        }
        self->y_pos.i.hi = parent->y_pos.i.hi - 8;
    } else if (kind == 1) {
        if (self->facing == 0) {
            self->x_pos.i.hi = parent->x_pos.i.hi - 0x1D;
        } else {
            self->x_pos.i.hi = parent->x_pos.i.hi + 0x1D;
        }
        self->y_pos.i.hi = parent->y_pos.i.hi + 0xE;
    } else {
        if (self->facing == 0) {
            self->x_pos.i.hi = parent->x_pos.i.hi - 0xC;
        } else {
            self->x_pos.i.hi = parent->x_pos.i.hi + 0xC;
        }
        self->y_pos.i.hi = parent->y_pos.i.hi + 0x12;
    }
    set_animation(self, 3);
    func_800F55A8((struct X4_VisualObj*)self);
    M2C_FIELD(self, s32*, 0x84) = 0x10;
    M2C_FIELD(self, s32*, 0x8C) = 0;
}
