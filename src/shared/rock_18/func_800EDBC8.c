// rolefeed (3.1 T4): func_800EDBC8 of src/rock_18/E9860.c
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

M2C_UNK func_800139A0(M2C_UNK);
M2C_UNK reset_level();
void func_800EA3F0(s32, s32, s32, s32);
void func_800EA470(s32, s32, s32, s32, s32);
extern struct X4_BackgroundObj background_objects[3];
#include "mmx6/state.h"

// clang-format on

#include "common.h"
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern u16 D_800CCEDC;
extern u8 D_800F0C04[][3];
extern void (*D_800F0BF8[])(s8*);

#define SPAD20 (*(s32**)0x1F800020)
#define F_U8(o) M2C_FIELD(self, u8*, (o))
#define F_S8(o) M2C_FIELD(self, s8*, (o))
#define F_S16(o) M2C_FIELD(self, s16*, (o))
#define F_PTR(o) M2C_FIELD(self, void**, (o))

void func_800EDBC8(struct X4_BaseObj* self) {
    u8* tmp;
    // !FAKE: depin: dropping it breaks the match (116/123)
    register s32 t asm("$4");

    self->on_screen = 0;
    self->unk15 = 0;
    self->active = 1;
    if (*(s8*)&D_800CCEDC == 0xF) {
        F_S16(0x40) = 0x1800;
        F_PTR(0x3C) = (u8*)SPAD20 + SPAD20[0];
    } else {
        F_S16(0x40) = 0x1900;
        F_PTR(0x3C) = (u8*)SPAD20 + SPAD20[1];
    }
    t = self->unk2;
    F_PTR(0x30) = &D_800F0BF8[3];
    self->bg_offset = -1;
    self->unk16 = 4;
    self->state = 1;
    F_U8(0x47) = 0;
    self->action_phase = 0;
    if ((t & 0xF0) == 0xF0) {
        switch ((u8)self->unk2 & 0xF) {
        case 0:
            self->action = 1;
            break;
        case 1:
            self->action = 2;
            break;
        case 2:
            self->action = 3;
            break;
        case 3:
            self->action = 6;
            break;
        case 4:
            self->action = 4;
            break;
        case 5:
            F_U8(0x47) = F_U8(0x55);
            tmp = (u8*)SPAD20 + SPAD20[1];
            self->action = 0;
            F_S16(0x42) = 0x7844;
            F_PTR(0x3C) = tmp;
            break;
        case 7:
            self->action = 8;
            break;
        case 8:
            self->action = 0x12;
            break;
        case 9:
            self->action = 0x13;
            break;
        }
    } else {
        F_S16(0x42) = (D_800F0C04[(u8)self->unk2][1] & 0xF) |
                      (((D_800F0C04[(u8)self->unk2][1] >> 4) + 0x1E0) << 6);
        F_U8(0x47) = D_800F0C04[(u8)self->unk2][2];
        if (F_U8(0x58) == 0) {
            self->action = D_800F0C04[(u8)self->unk2][0];
        } else {
            self->action = 0x10;
        }
    }
}
