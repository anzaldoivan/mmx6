// rolefeed (3.1 T4): func_800EB56C of src/rock_15/E9860.c
// clang-format off

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();

extern struct X4_PlayerObj g_Player;
extern M2C_UNK D_800F6060;
extern M2C_UNK D_800F6064;
extern M2C_UNK D_800F6068;
extern M2C_UNK D_800F6154;

#define U8(o) M2C_FIELD(self, u8*, o)
#define S8(o) M2C_FIELD(self, s8*, o)
#define U16(o) M2C_FIELD(self, u16*, o)
#define S16(o) M2C_FIELD(self, s16*, o)
#define S32(o) M2C_FIELD(self, s32*, o)
#define PTR(o) M2C_FIELD(self, void**, o)

void func_800EB56C(void* self) {
    struct X4_PlayerObj* p = &g_Player;
    s32 x;
    s32 t;
    void* a;
    s32 v;
    s32 h;

    U8(0x0) = 0x41;
    U8(0x5C) = 0x1E;
    U8(0x61) = 0;
    U8(0x60) = 4;
    t = M2C_FIELD(p, u8*, 0x14);
    a = &D_800743DC;
    PTR(0x58) = a;
    a = &D_800F6154;
    PTR(0x30) = a;
    U8(0x16) = 5;
    x = S32(0x8);
    PTR(0x68) = &D_800F6068;
    PTR(0x54) = &D_800F6060;
    PTR(0x50) = &D_800F6064;
    S32(0x20) = 0;
    S32(0x24) = 0;
    S32(0x28) = 0;
    S32(0x2C) = 0;
    U8(0x67) = 0;
    U8(0x14) = t;
    S32(0x18) = x;
    S32(0x1C) = S32(0xC);
    switch (U8(0x2) >> 4) {
    case 0:
        U8(0x15) = (p->x_pos.val >= x) << 6;
        break;
    case 1:
        U8(0x15) = 0;
        break;
    case 2:
        U8(0x15) = 0x40;
        break;
    }
    set_animation(self, 0);
    v = 2;
    U8(0x5) = v;
    v = U8(0x4);
    h = 0x28;
    U16(0x7C) = h;
    S32(0x80) = 0;
    S32(0x84) = 0;
    S32(0x88) = 0;
    S32(0x8C) = 0;
    S32(0x90) = 0;
    S32(0x94) = 0;
    U8(0x6) = 0;
    v = v + 1;
    U8(0x4) = v;
    h = S8(0x2);
    if (h == 2) {
        U16(0x7C) = 0xA;
    }
}
