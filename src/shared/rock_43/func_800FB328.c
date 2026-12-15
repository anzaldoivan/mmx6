#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
extern s32 D_8007429C;
extern s32 D_800FDE30;

#define PARENT (*(struct X4_MainObj**)((u8*)&D_800FDE30 + 0x468))

void func_800FB328(struct X4_MainObj* self) {
    s32 t3c;
    struct X4_MainObj* p = PARENT;

    self->unk40 = p->unk40;
    self->unk42 = p->unk42 & 0x7FFF;
    M2C_FIELD(self, s32*, 0x30) = M2C_FIELD(p, s32*, 0x30);
    t3c = M2C_FIELD(p, s32*, 0x3C);
    self->bg_offset = 0;
    self->unk16 = 4;
    {
        struct X4_MainObj* q = PARENT;
        M2C_FIELD(self, s32*, 0x3C) = t3c;
        self->unk15 = q->unk15;
    }
    self->air_state = 0;
    self->on_screen = 0;
    self->terrain_box = 0;
    self->attack_box = 0;
    self->hurt_box = 0;
    self->collision_data = &D_8007429C;
    if (self->unk15 == 0) {
        M2C_FIELD(self, u16*, 0xA) = M2C_FIELD(PARENT, u16*, 0xA) - 0x1E;
    } else {
        M2C_FIELD(self, u16*, 0xA) = M2C_FIELD(PARENT, u16*, 0xA) + 0x1E;
    }
    {
        s32 e = M2C_FIELD(PARENT, u16*, 0xE);
        self->x_speed = 0;
        self->y_speed = 0;
        self->x_accel = 0;
        self->gravity = 0;
        self->hp = 1;
        self->contact_damage = 4;
        e -= 0xA;
        M2C_FIELD(self, u16*, 0xE) = e;
    }
    play_sound(2, 0x8B, self);
    M2C_FIELD(self, s32*, 0x8C) = 0;
    self->action = 0;
    self->state++;
}
#undef PARENT
