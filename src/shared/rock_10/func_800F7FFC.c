// rolefeed (3.1 T4): func_800F7FFC of src/rock_10/E9860.c

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
s32 set_animation();
void func_800F9E04(struct X4_AnimatedObj*);
extern struct X4_BackgroundObj background_objects[3];

void func_800F7FFC(struct X4_AnimatedObj* self) {
    s8 mode = ((s8*)self)[0x45];
    struct X4_BackgroundObj* bg;
    s32 x;
    s32 c;

    if (mode == 1) {
        play_sound(2, 0x59, self);
        ((void (*)(void*, s32))set_animation)(self, 0xC);
        bg = background_objects;
        x = bg->x_pos.i.hi + 0xA0;
        c = self->x_pos.i.hi < x;
        x = bg->x_pos.u.hi;
        if (!c) {
            x += 0x40;
        } else {
            x += 0x100;
        }
        self->x_pos.i.hi = x;
        self->y_pos.i.hi = bg->y_pos.i.hi + 0x50;
        do {
            func_800F9E04(self);
        } while (0);
        self->action_phase = 2;
    } else if (mode == 2) {
        play_sound(2, 0x59, self);
    } else if (mode == 3) {
        play_sound(2, 0x51, self);
    }
}
