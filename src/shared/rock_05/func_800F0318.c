// rolefeed (3.1 T4): func_800F0318 of src/rock_05/E9860.c
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState();
extern struct X4_PlayerObj g_Player;

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void animate_object();
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK);
void move_object();
extern struct X4_BackgroundObj background_objects[3];
extern u16 D_800F447E;
#define D_800F447E_S16 (*(s16*)&D_800F447E)

void func_800F0318(struct X4_MainObj* self) {
    s16 x;

    self->on_screen = 1;
    if (!(D_80097420.frame_counter & 1)) {
        background_objects[0].y_pos.u.hi += 2;
    } else {
        background_objects[0].y_pos.u.hi -= 2;
    }
    move_object(self);
    ((void (*)(void*))animate_object)(self);
    x = self->x_pos.i.hi;
    if (D_800F447E_S16 + 0x1220 < x) {
        self->x_speed = 0xFFF80000;
        self->unk15 = 0;
        self->unk7C = 0x32;
        func_80029478(0x78, 4, 2);
        {
            // !FAKE: depin: dropping it breaks the match (36/60)
            register s32 t asm("$2") = (u8)self->action_phase - 1;
            self->action_phase = t;
        }
    } else if (x < D_800F447E_S16 + 0xF80) {
        self->x_speed = 0x80000;
        self->unk15 = 0x40;
        self->unk7C = 0x32;
        func_80029478(0x78, 4, 2);
        {
            // !FAKE: depin: dropping it breaks the match (36/60)
            register s32 t asm("$2") = (u8)self->action_phase - 1;
            self->action_phase = t;
        }
    }
#undef D_800F447E_S16
}
