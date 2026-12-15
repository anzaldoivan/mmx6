// rolefeed (3.1 T4): func_800F2468 of src/rock_07/E9860.c
#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

#include "mmx6/x4.h"

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK);
extern struct X4_BackgroundObj background_objects[3];

// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
void move_object();
void func_800F6880(void* arg0, u8 arg1, s16 arg2, s16 arg3);
extern s16 D_800970AA;
extern M2C_UNK D_800F907C;
extern s32 D_800F986C;
extern s32 D_800F9870;

void func_800F2468(void* arg0) {
    struct X4_PlayerObj* self = arg0;
    s32 m;
    u16 x;

    move_object(arg0);
    {
        s32 f = self->facing;
        if (f == 0) {
            x = self->x_pos.u.hi;
            if (D_800970AA >= self->x_pos.i.hi ||
                (self->collision_flags & 2) != 0) {
                ((void (*)(void*, s32, u16))set_animation)(arg0, 0x27, x);
                self->input.buttons.held = 0x5A;
                self->attacking = 0;
                self->terrain_box = (void*)&D_800F907C;
                self->x_vel.val = 0;
                self->x_accel = 0;
                self->y_pos.u.hi -= 0x1C;
                self->y_vel.val = D_800F986C;
                self->gravity = D_800F9870;
                self->action_phase += 1;
                return;
            }
        } else {
            x = self->x_pos.u.hi;
            if (D_800970AA <= self->x_pos.i.hi ||
                (self->collision_flags & 1) != 0) {
                ((void (*)(void*, s32, u16))set_animation)(arg0, 0x27, x);
                self->input.buttons.held = 0x5A;
                self->attacking = 0;
                self->terrain_box = (void*)&D_800F907C;
                self->x_vel.val = 0;
                self->x_accel = 0;
                self->y_pos.u.hi -= 0x1C;
                self->y_vel.val = D_800F986C;
                self->gravity = D_800F9870;
                self->action_phase += 1;
                return;
            }
        }
    }
    if (!(D_80097420.frame_counter & 7)) {
        if (self->facing == 0) {
            func_800F6880(arg0, 0x15, x - 0x1E, self->y_pos.u.hi + 0xC);
        } else {
            func_800F6880(arg0, 0x14, x + 0x1E, self->y_pos.u.hi + 0xC);
        }
    }
    if (--M2C_FIELD(self, s16*, 0x7C) == 0) {
        self->input.buttons.held = 0x32;
        play_sound(2, 0x5F, arg0);
    }
}
