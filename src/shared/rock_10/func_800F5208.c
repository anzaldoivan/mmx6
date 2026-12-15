// rolefeed (3.1 T4): func_800F5208 of src/rock_10/E9860.c

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
s32 set_animation();
s32 random_byte();
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];
extern M2C_UNK D_800FC734;
extern M2C_UNK D_800FC738;
void func_800F5208(struct X4_AnimatedObj* self) {
    s8 mode = ((s8*)self)[0x45];
    s16 x;

    if (mode == 1) {
        if (g_Player.x_pos.i.hi <= background_objects[0].x_pos.i.hi + 0xA0) {
            self->unk15 = 0;
            x = g_Player.x_pos.i.hi - 0x30;
            if (x - background_objects[0].x_pos.i.hi < 0x28) {
                x = background_objects[0].x_pos.i.hi + 0x28;
            }
            self->x_pos.i.hi = background_objects[0].x_pos.i.hi + 0x140 -
                               (x - background_objects[0].x_pos.i.hi);
        } else {
            self->unk15 = 0x40;
            x = g_Player.x_pos.i.hi + 0x30;
            if (x - background_objects[0].x_pos.i.hi > 0x108) {
                x = background_objects[0].x_pos.i.hi + 0x108;
            }
            self->x_pos.i.hi = background_objects[0].x_pos.i.hi + 0x140 -
                               (x - background_objects[0].x_pos.i.hi);
        }
        self->y_pos.i.hi = background_objects[0].y_pos.i.hi + 0x30;
        if (random_byte() & 1) {
            self->y_pos.i.hi = background_objects[0].y_pos.i.hi + 0x30;
        } else {
            self->y_pos.i.hi = background_objects[0].y_pos.i.hi + 0xA0;
        }
        ((void (*)(struct X4_AnimatedObj*, s32))set_animation)(self, 0xE);
        *(s32**)((u8*)self + 0x50) = &D_800FC734;
        *(s32**)((u8*)self + 0x54) = &D_800FC738;
        self->unk7 = 3;
        self->action_phase++;
    } else if (mode == 2) {
        play_sound(2, 0x59, self);
    }
}
