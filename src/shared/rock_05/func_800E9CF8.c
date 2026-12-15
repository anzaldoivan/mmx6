// rolefeed (3.1 T4): func_800E9CF8 of src/rock_05/E9860.c
// clang-format off
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

extern s32 D_800F3CBC;

#define SPADP ((s8**)0x1F80004C)

void func_800E9CF8(struct X4_MainObj* self) {
    u8 a;
    s32 y;
    s8** sp;
    s32 c;

    sp = SPADP;
    c = 0xC;
    self->hp = c;
    a = *(u8*)&self->active;
    c = (s32)&D_800F3CBC;
    self->animation_table = (const u8* const*)c;
    c = self->x_pos.val;
    y = self->y_pos.val;
    self->contact_damage = 0x10;
    do {
        self->invincibility_timer = 0;
    } while (0);
    self->on_screen = 0;
    self->unk18.val = c;
    a |= 0x10;
    self->active = a;
    self->unk1C.val = y;
    y = D_800970B4;
    a = 7;
    self->unk16 = a;
    self->air_state = 0;
    self->unk15 = 0;
    self->collision_data = &D_800743DC;
    self->hurt_box = 0;
    self->attack_box = 0;
    self->terrain_box = 0;
    self->x_speed = 0;
    self->x_accel = 0;
    self->y_speed = 0;
    self->gravity = 0;
    self->bg_offset = y;
    (*sp)[0x84] = 0;
    (*sp)[0x80] = -8;
    (*sp)[0x82] = 0x10;
    self->unk15 = 0;
    self->state = 1;
    self->action = 2;
    self->action_phase = 0;
}
