#include "common.h"
#include "mmx6/version_values.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32**)0x1F800020)

M2C_UNK func_800179A4(void*, M2C_UNK);
s32 func_8002A47C(s32);
struct X4_PlayerObj* func_8002BFD0(void*, s32);

extern M2C_UNK D_800743DC;
extern u32* D_80095098;
extern u8 D_800970B4;
extern s8 D_800CCEFF;
extern s32 D_800F5560;
extern s32 D_800F55E4;
extern s32 D_800F55EC;
extern s32 D_800F55F4;
extern s32 D_800F55F8;

void func_800EA820(struct X4_PlayerObj* self) {
    s16 offs[5] = {0x40, 0x20, 0, -0x20, -0x40};
    struct X4_PlayerObj* child;
    s32 i;

#if VERSION > VER_US
    /* EU keeps a frame pointer ($30) here and nothing else differs: a zero-size alloca whose size is not a constant
     * at expand time sets calls_alloca (fp), then folds away. A constant 0 does not (no fp). Original form unknown. */
    {
        s32 n = 0;
        __builtin_alloca(n);
    }
#endif
    if (self->character != 0 && self->character <= D_800CCEFF) {
        self->on_screen = 0;
        self->state = 3;
        return;
    }
    self->state++;
    self->action = 2;
    self->action_timer = 0;
    self->bg_offset = D_800970B4;
    self->active = 0x41;
    self->unk40 = D_80095098[func_8002A47C(0x82)] >> 7;
    self->unk3C = (u8*)SPAD20 + SPAD20[func_8002A47C(0x82)];
    self->unk42 = ((func_8002A47C(0x82) * 4 + 0x20) % 16) |
                  (((func_8002A47C(0x82) + 8) / 4 + 0x1E0) << 6);
    self->unk16 = 5;
    self->unk54 = (const u32*)&D_800F55F8;
    self->unk50 = &D_800F55EC;
    self->terrain_box = 0;
    self->unk60 = 4;
    self->hp = 0x10;
    self->invincibility_timer = 0;
    self->animation_table = (u32**)&D_800F5560;
    self->unk75 = 0;
    self->facing = 0;
    self->unk65 = 0;
    self->unk58 = &D_800743DC;
    self->x_vel.val = 0;
    self->y_vel.val = 0;
    self->x_accel = 0;
    self->gravity = 0;
    self->air_state = 0;
    M2C_FIELD(self, u8*, 0x86) = 0;
    switch (self->character) {
    case 0:
        self->terrain_box = (struct X4_Unk_unk68*)&D_800F55E4;
        for (i = 0; i < 5; i++) {
            child = func_8002BFD0(self, 0);
            if (child != NULL) {
                child->active = 0x41;
                child->id = 3;
                child->unk40 = self->unk40;
                child->animation_table = self->animation_table;
                child->unk3C = self->unk3C;
                child->unk42 = self->unk42;
                child->facing = self->facing;
                child->character = 0xE - i;
                child->x_pos.val = self->x_pos.val;
                child->y_pos.i.hi = self->y_pos.i.hi + offs[i];
                child->x_vel.val = self->x_vel.val;
                child->y_vel.val = 0;
                M2C_FIELD(child, void**, 0x7C) = self;
            }
        }
        self->unk50 = 0;
        self->action_phase = 0;
        self->unk16 = 6;
        self->hp = 5;
        func_800179A4(self, 0x13);
        break;
    case 1:
    case 4:
        self->active |= 0x10;
        self->unk42 = ((func_8002A47C(0x82) * 4 + 0x22) % 16) |
                      (((func_8002A47C(0x82) + 8) / 4 + 0x1E0) << 6);
        self->facing = 0;
        self->unk54 = 0;
        self->action_phase = 2;
        self->unk50 = &D_800F55F4;
        func_800179A4(self, 0x1A);
        break;
    case 2:
    case 3:
        self->active |= 0x10;
        self->unk42 = ((func_8002A47C(0x82) * 4 + 0x22) % 16) |
                      (((func_8002A47C(0x82) + 8) / 4 + 0x1E0) << 6);
        self->facing = 0x40;
        self->unk54 = 0;
        self->action_phase = 2;
        self->unk50 = &D_800F55F4;
        func_800179A4(self, 0x1A);
        break;
    case 10:
    case 11:
        ((void (*)(void*, s32))func_800179A4)(self, 0);
        self->action_phase = 1;
        M2C_FIELD(self, u16*, 0x80) = 0xB4;
        break;
    case 12:
        self->unk16 = 4;
        self->action_phase = 3;
        func_800179A4(self, 6);
        break;
    case 13:
        self->action_phase = 1;
        M2C_FIELD(self, u16*, 0x80) = 0x5A;
        func_800179A4(self, 0);
        break;
    case 14:
        self->action_phase = 1;
        M2C_FIELD(self, u16*, 0x80) = 0x5A;
        func_800179A4(self, 3);
        break;
    }
}
