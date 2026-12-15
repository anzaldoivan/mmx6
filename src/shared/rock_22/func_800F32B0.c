#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define SPAD (*(u8**)0x1F80004C)

void func_8002F418(struct X4_PlayerObj* arg0);
void func_800F40E0(struct X4_MainObj* self);
extern M2C_UNK D_8007433C;
extern u8 D_800FC58C[];

void func_800F32B0(struct X4_MainObj* self) {
    s32 vx;
    s32 vy;

    self->action = 2;
    self->state = 1;
    self->action_phase = 0;
    self->hp = 0x1F;
    self->contact_damage = 3;
    self->animation_table = (void*)D_800FC58C;
    self->unk7C = 0;
    self->on_screen = 1;
    self->invincibility_timer = 0;
    self->air_state = 0;
    self->unk42++;
    self->unk18.val = self->x_pos.val;
    self->unk1C.val = self->y_pos.val;
    self->unk16 = 6;
    SPAD[0x82] = 0x38;
    SPAD[0x81] = (self->unk2 - 3) & 1;
    SPAD[0x83] = 1;
    vy = 0;
    vx = 0;
    self->x_speed = 0;
    self->y_speed = 0;
    self->x_accel = 0;
    self->gravity = 0;
    switch ((s8)(self->unk2 - 3)) {
    case 0:
    case 1:
        vy = -0x80000;
        SPAD[0x80] = 0;
        break;
    case 2:
    case 3:
        vx = 0x80000;
        SPAD[0x80] = 1;
        break;
    case 4:
    case 5:
        vx = -0x80000;
        SPAD[0x80] = 3;
        break;
    }
    func_800F40E0(self);
    self->x_speed = vx;
    self->y_speed = vy;
    self->hurt_box = 0;
    self->collision_data = &D_8007433C;
    func_8002F418((struct X4_PlayerObj*)self);
    if (self->collision_flags & 8) {
        self->action = 2;
    } else {
        self->action = 5;
    }
}
