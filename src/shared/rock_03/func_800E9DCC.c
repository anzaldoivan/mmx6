// rolefeed (3.1 T4): func_800E9DCC of src/rock_03/E9860.c
// clang-format off

#undef SPAD4C

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

s32 set_animation();
s32 is_off_screen(s32, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
extern struct X4_PlayerObj g_Player;
extern s32 D_800F7154;
extern s32 D_800F7158;
extern s32 D_800F715C;

void func_800E9DCC(struct X4_MainObj* self) {
    s32 a;

    self->contact_damage = 4;
    self->hp = 1;
    self->collision_data = &D_8007429C;
    self->unk16 = 5;
    self->air_state = 1;
    ((void (*)(void*, s32))set_animation)(self, 0xA);
    {
        void* r = &D_800F7154;
        void* q = &D_800F7158;
        self->terrain_box = r;
        self->attack_box = q;
        self->state = 1;
        self->hurt_box = &D_800F715C;
    }
    self->action = 0;
    self->action_phase = 0;
    self->unk7 = 0;
    {
        s32 px = g_Player.x_pos.i.hi;
        s32 py = g_Player.y_pos.i.hi;
        a = ratan2(self->y_pos.i.hi - py, px - self->x_pos.i.hi);
    }
    self->x_accel = 0;
    self->gravity = 0;
    {
        s32 t = rcos(a);
        s32 u = t << 4;
        self->x_speed = (t << 6) + u;
    }
    {
        s32 t = rsin(a);
        s32 u = t << 4;
        self->y_speed = (t << 6) + u;
    }
    if (is_off_screen(self, 0x20, 0x20) == 0) {
        func_8002CCB0(self, 0x10, 0x10);
        return;
    }
    self->state++;
}
