// rolefeed (3.1 T4): func_800EB490 of src/rock_03/E9860.c
// clang-format off

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void animate_object();
s32 is_off_screen(s32, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_80049E50(void*);
void func_8004E654();
void func_800EBC20(struct X4_MainObj* self);
extern void (*D_800F7264[])(struct X4_MainObj*);

void func_800EB490(struct X4_MainObj* self) {
    s8 st;

    self->unk18.val = self->x_pos.val;
    self->unk1C.val = self->y_pos.val;
    if (self->action != 5) {
        func_800EBC20(self);
    }
    animate_object(self);
    {
        void** tbl = (void**)D_800F7264;
        void* fn = tbl[self->action];
        ((void (*)(struct X4_MainObj*))fn)(self);
    }
    if (check_enemy_hits(self) < 0) {
        func_80049E50(self);
        func_8004E654((struct X4_BaseObj*)self, 0x12);
        st = 2;
    } else {
        func_80030ECC(self);
        if (is_off_screen((s32)self, 0x50, 0xA0) == 0) {
            if (self->action != 5) {
                func_8002CCB0(self, 0x30, 0x40);
            }
            return;
        }
        st = 3;
    }
    self->state = st;
}
