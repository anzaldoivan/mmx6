// rolefeed (3.1 T4): func_800EBD74 of src/rock_09/E9860.c
#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#undef g_Player
extern struct X4_PlayerObj g_Player;

void func_800E9970(s8* self, s8* parent);
void func_800E9A60(struct X4_VisualObj* arg0, struct X4_PlayerObj* arg1);

#undef func_800EB5A0
#undef D_800F6A84

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
extern u8 D_800F4BF0[];

void func_800EBD74(void* arg0) {
    void* p;
    s32 b;
    s32 h;

    p = M2C_FIELD(arg0, void**, 0x80);
    M2C_FIELD(arg0, u16*, 0x40) = M2C_FIELD(p, u16*, 0x40);
    M2C_FIELD(arg0, s32*, 0x30) = M2C_FIELD(p, s32*, 0x30);
    M2C_FIELD(arg0, s32*, 0x3C) = M2C_FIELD(p, s32*, 0x3C);
    M2C_FIELD(arg0, u16*, 0x42) = M2C_FIELD(p, u16*, 0x42);
    h = (s32)(D_800F4BF0 + 0x10D0);
    b = D_800970B4;
    {
        s32 five = 5;
        M2C_FIELD(arg0, u8*, 0x16) = five;
    }
    M2C_FIELD(arg0, u8*, 0x67) = 0;
    M2C_FIELD(arg0, u8*, 0x3) = 0;
    M2C_FIELD(arg0, s32*, 0x68) = 0;
    M2C_FIELD(arg0, s32*, 0x54) = 0;
    M2C_FIELD(arg0, s32*, 0x58) = 0;
    M2C_FIELD(arg0, u8*, 0x61) = 0;
    M2C_FIELD(arg0, u8*, 0x15) = 0;
    M2C_FIELD(arg0, void**, 0x50) = (void*)h;
    M2C_FIELD(arg0, u8*, 0x14) = b;
    M2C_FIELD(arg0, u16*, 0xA) += M2C_FIELD(p, u16*, 0xA);
    M2C_FIELD(arg0, u16*, 0xE) += M2C_FIELD(p, u16*, 0xE);
    M2C_FIELD(arg0, s32*, 0x20) = 0;
    M2C_FIELD(arg0, s32*, 0x24) = 0;
    M2C_FIELD(arg0, s32*, 0x28) = 0;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    M2C_FIELD(arg0, u8*, 0x5C) = 0;
    M2C_FIELD(arg0, u8*, 0x60) = 0;
    ((void (*)(void*, s32))set_animation)(arg0, 5);
    M2C_FIELD(arg0, u8*, 0x5) = 0;
    M2C_FIELD(arg0, u8*, 0x6) = 0;
    M2C_FIELD(arg0, u8*, 0x4) += 1;
}
