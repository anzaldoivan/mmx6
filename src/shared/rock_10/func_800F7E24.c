// rolefeed (3.1 T4): func_800F7E24 of src/rock_10/E9860.c

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
s32 set_animation();
void func_800F9E04(struct X4_AnimatedObj*);
extern s16 D_800970AA;
extern struct X4_BackgroundObj background_objects[3];

void func_800F7E24(struct X4_AnimatedObj* self) {
    struct X4_BackgroundObj* bg;
    s32 x;
    s32 u;
    s32 d;
    s32 lim;
    s8 ev = self->animation_step.fields.event;

    if (ev == 1) {
        play_sound(2, 0x59, self);
        set_animation(self, 0xC);
        d = D_800970AA;
        bg = background_objects;
        lim = bg->x_pos.i.hi + 0xA0;
        x = d < lim;
        u = bg->x_pos.u.hi;
        if (x) {
            x = u + 0x100;
        } else {
            x = u + 0x40;
        }
        self->x_pos.i.hi = x;
        self->y_pos.i.hi = bg->y_pos.i.hi + 0x50;
        do {
            func_800F9E04(self);
        } while (0);
        self->action_phase++;
    } else if (ev == 2) {
        play_sound(2, 0x59, self);
    } else if (ev == 3) {
        play_sound(2, 0x51, self);
    }
}
