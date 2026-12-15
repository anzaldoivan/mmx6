// rolefeed (3.1 T4): func_800EC798 of src/rock_09/E9860.c
#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#undef g_Player
extern struct X4_PlayerObj g_Player;

void func_800E9970(s8* self, s8* parent);
void func_800E9A60(struct X4_VisualObj* arg0, struct X4_PlayerObj* arg1);

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
s32 random_byte();
extern u8 D_800F4BF0[];

void func_800EC798(void* arg0) {
    u16 spread;
    s32 tbl;
    s32 v;

    set_animation(arg0, 3);
    spread = (random_byte() << 8) + random_byte();
    tbl = (s32)(D_800F4BF0 + 0x132C);
    v = *(s32*)((M2C_FIELD(arg0, u8*, 0x15) >> 4 & 4) + tbl);
    M2C_FIELD(arg0, s32*, 0x20) = v;
    if (random_byte() & 1) {
        M2C_FIELD(arg0, s32*, 0x20) += spread;
    } else {
        M2C_FIELD(arg0, s32*, 0x20) -= spread;
    }
    M2C_FIELD(arg0, s32*, 0x28) = -0x1000;
    M2C_FIELD(arg0, s32*, 0x24) = 0x18000;
    M2C_FIELD(arg0, void**, 0x50) = D_800F4BF0 + 0x1314;
    M2C_FIELD(arg0, s32*, 0x88) = 1;
    if (M2C_FIELD(arg0, s8*, 0x2) == 2) {
        M2C_FIELD(arg0, s16*, 0x7C) = random_byte() & 0x3F;
        M2C_FIELD(arg0, u8*, 0x6) += 1;
    } else {
        M2C_FIELD(arg0, u8*, 0x6) += 2;
    }
}
