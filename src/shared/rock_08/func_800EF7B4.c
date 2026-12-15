// rolefeed (3.1 T4): func_800EF7B4 of src/rock_08/E9860.c

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
M2C_UNK apply_object_motion();
s32 random_byte();
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);

extern M2C_UNK D_800F5D38;
extern M2C_UNK D_800F5D3C;

void func_800EF7B4(struct X4_MainObj* self) {
    ((void (*)(struct X4_MainObj*))apply_object_motion)(self);
    if (self->y_speed < -0x20000) {
        self->y_speed = -0x20000;
    }
    if (self->collision_flags & 8) {
        play_sound(2, 0x52, self);
        func_80049E50(self);
        if (random_byte() & 1) {
            func_800477E4(2, &D_800F5D38, self);
        } else {
            func_800477E4(2, &D_800F5D3C, self);
        }
        self->state = 2;
    }
}
