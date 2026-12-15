// rolefeed (3.1 T4): func_800ED610 of src/rock_08/E9860.c

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
extern struct X4_PlayerObj g_Player;
extern s32 D_800F5888;
extern s32 D_800F588C;
extern s32 D_800F5890;
extern s32 D_800F58D8;

void func_800ED610(struct X4_BaseObj* self) {
    struct X4_PlayerObj* pl = &g_Player;
    void* p;
    s32 c;
    s32 x;
    s32 y;
    u8 b;

    M2C_FIELD(self, u8*, 0x5C) = 0x20;
    M2C_FIELD(self, u8*, 0x60) = 4;
    M2C_FIELD(self, u8*, 0x61) = 0;
    M2C_FIELD(self, void**, 0x58) = &D_800743DC;
    b = M2C_FIELD(pl, u8*, 0x14);
    x = self->x_pos.val;
    y = self->y_pos.val;
    M2C_FIELD(self, u8*, 0x67) = 0;
    M2C_FIELD(self, u8*, 0x70) = 0;
    M2C_FIELD(self, u8*, 0x14) = b;
    M2C_FIELD(self, s32*, 0x18) = x;
    M2C_FIELD(self, s32*, 0x1C) = y;
    if (pl->x_pos.val < x) {
        self->unk15 = 0;
    } else {
        self->unk15 = 0x40;
    }
    p = &D_800F58D8;
    do {
    } while (0);
    c = 6;
    self->unk16 = c;
    c = 0x4200;
    M2C_FIELD(self, void**, 0x30) = p;
    M2C_FIELD(self, s32*, 0x2C) = c;
    M2C_FIELD(self, s32*, 0x20) = 0;
    M2C_FIELD(self, s32*, 0x28) = 0;
    M2C_FIELD(self, s32*, 0x24) = 0;
    M2C_FIELD(self, void**, 0x68) = &D_800F5888;
    M2C_FIELD(self, void**, 0x54) = &D_800F5890;
    M2C_FIELD(self, void**, 0x50) = &D_800F588C;
    ((void (*)(void*, s32))set_animation)(self, 1);
    self->action = 1;
    M2C_FIELD(self, s16*, 0x7C) = 0;
    self->state = 1;
    self->action_phase = 0;
}
