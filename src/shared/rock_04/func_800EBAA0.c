#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32**)0x1F800020)

M2C_UNK func_800179A4(void*, M2C_UNK);
s32 func_8002A47C(s32);
void* func_8002BBF4();
void* func_8002BFD0(void*, s32);
s32 func_8002D2D4();
s32 func_80030CCC(void*, s32, s32, s16);
extern s32 D_80075B9C;
extern u32* D_80095098;
extern u8 D_800970B4;
extern u32* D_800F6B6C[];
extern s32 D_800F6B90;
extern s32 D_800F6B94;
extern struct X4_Unk_unk68 D_800F6B98;
extern u16 D_800F6BB0[][4];

void func_800EBAA0(struct X4_PlayerObj* self) {
    struct X4_PlayerObj* obj;
    struct X4_PlayerObj* child;
    s32 i;
    struct X4_Unk_unk68* q;

    self->state = 1;
    self->action = 2;
    self->active = 0x51;
    self->facing = 0;
    self->bg_offset = D_800970B4;
    self->unk40 = D_80095098[func_8002A47C(0x86)] >> 7;
    self->unk3C = (u8*)SPAD20 + SPAD20[func_8002A47C(0x86)];
    self->unk42 = ((func_8002A47C(0x86) * 4 + 0x20) % 16) |
                  (((func_8002A47C(0x86) + 8) / 4 + 0x1E0) << 6);
    self->unk16 = 6;
    self->invincibility_timer = 0;
    self->hp = 0x20;
    self->unk58 = &D_80075B9C;
    self->animation_table = D_800F6B6C;
    self->unk54 = (u32*)&D_800F6B94;
    self->unk50 = 0;
    self->terrain_box = (struct X4_Unk_unk68*)((s8*)self + 0x80);
    M2C_FIELD(self, struct X4_Unk_unk68*, 0x80) =
        *(struct X4_Unk_unk68*)&D_800F6B90;
    self->invincibility_timer = 0;
    self->unk75 = 0;
    self->unk60 = 6;
    self->unk65 = 0;
    func_800179A4(self, 0);
    M2C_FIELD(self, u8*, 0xA2) = 1;
    M2C_FIELD(self, s32*, 0x20) = 0;
    M2C_FIELD(self, s32*, 0x24) = 0xFFFF0000;
    M2C_FIELD(self, u8*, 0x85) = 0;
    M2C_FIELD(self, u8*, 0x84) = 0;
    for (i = 0; i < 6; i++) {
        ((s8*)self)[0x86 + i] = 0;
    }
    q = (struct X4_Unk_unk68*)((s8*)self + 0x80);
    switch (self->character) {
    case 0:
        self->action_timer = 0;
        self->action_phase = 8;
        self->terrain_box = 0;
        break;
    case 10:
        self->unk60 = 0x10;
        self->action_timer = 0;
        self->action_phase = 1;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        for (i = 0; i < 4; i++) {
            child = func_8002BFD0(self, 0);
            if (child != 0) {
                child->active = 0x41;
                child->id = 7;
                child->character = 0xA;
                child->unk40 = self->unk40;
                child->animation_table = self->animation_table;
                child->unk3C = self->unk3C;
                child->unk42 = self->unk42;
                child->x_pos.i.hi =
                    self->x_pos.i.hi - D_800F6BB0[self->character - 1][i];
                child->y_pos.i.hi = self->y_pos.i.hi;
                M2C_FIELD(child, void**, 0x7C) = self;
            }
        }
        M2C_FIELD(self, s32*, 0x24) = 0xFFFF0000;
        self->action_timer = 0;
        self->terrain_box = q;
        M2C_FIELD(self, struct X4_Unk_unk68*, 0x80) = D_800F6B98;
        self->unk54 = 0;
        self->state = 3;
        self->on_screen = 0;
        break;
    case 11:
        self->unk60 = 0x7F;
        self->action_phase = 4;
        self->terrain_box = 0;
        self->unk54 = 0;
        self->on_screen = 0;
        self->action_timer = 0;
        if (!((((s32(*)())func_80030CCC)(self, self->x_pos.i.hi,
                                         self->y_pos.i.hi - 0x1A)) &
              0xFF)) {
            func_800179A4(self, 0);
        } else {
            func_800179A4(self, 1);
        }
        break;
    case 12:
        obj = func_8002BBF4();
        if (obj != 0 && !(func_8002D2D4() & 1)) {
            obj->active = 0x41;
            obj->id = 6;
            obj->character = (func_8002D2D4() & 1) + 4;
            obj->x_pos.i.hi = self->x_pos.i.hi;
            obj->y_pos.i.hi = self->y_pos.i.hi;
            obj->unk40 = D_80095098[func_8002A47C(obj->id)] >> 7;
            obj->unk3C = (u8*)SPAD20 + SPAD20[func_8002A47C(obj->id)];
            obj->unk42 = ((func_8002A47C(obj->id) * 4 + 0x20) % 16) |
                         (((func_8002A47C(obj->id) + 8) / 4 + 0x1E0) << 6);
            M2C_FIELD(obj, void**, 0x80) = self;
        }
        self->action_phase = 6;
        M2C_FIELD(self, s32*, 0x24) *= 2;
        break;
    }
}
