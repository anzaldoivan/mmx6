// rolefeed (3.1 T4): func_800EC6C4 of src/rock_09/E9860.c
#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#undef g_Player
extern struct X4_PlayerObj g_Player;

void func_800E9970(s8* self, s8* parent);
void func_800E9A60(struct X4_VisualObj* arg0, struct X4_PlayerObj* arg1);

#include "common.h"
#include "mmx6/x4.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
extern u8 D_800F4BF0[];
extern struct X4_Unk_unk68 D_800F5F04;

void func_800EC6C4(void* arg0) {
    s32 tbl;
    s32 v;
    s32 b;

    ((void (*)(void*, M2C_UNK))set_animation)(arg0, 3);
    tbl = (s32)(D_800F4BF0 + 0x1324);
    v = *(s32*)((M2C_FIELD(arg0, u8*, 0x15) >> 4 & 4) + tbl);
    M2C_FIELD(arg0, s32*, 0x24) = 0;
    M2C_FIELD(arg0, void**, 0x50) = (void*)&D_800F5F04;
    M2C_FIELD(arg0, s32*, 0x88) = 1;
    b = M2C_FIELD(arg0, u8*, 0x6);
    M2C_FIELD(arg0, u8*, 0x6) = b + 1;
    M2C_FIELD(arg0, s32*, 0x20) = v;
}
