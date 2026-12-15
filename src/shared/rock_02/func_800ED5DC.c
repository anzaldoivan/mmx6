// rolefeed (3.1 T4): func_800ED5DC of src/rock_02/E9860.c
#include "common.h"
#include "mmx6/x4.h"

extern s16 D_800970AA;
extern struct X4_BackgroundObj background_objects[3];

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD4C (*(u8**)0x1F80004C)

s32 set_animation();
s32 func_8002D380(void*, void*);
void func_800EC848(void*);
extern struct X4_PlayerObj g_Player;

void func_800ED5DC(void* arg0) {
    void* g;

    M2C_FIELD(arg0, s32*, 0x20) = 0;
    M2C_FIELD(arg0, s32*, 0x28) = 0;
    M2C_FIELD(arg0, s32*, 0x24) = 0;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    M2C_FIELD(arg0, u8*, 6)++;
    ((void (*)(void*, s32))set_animation)(arg0, 1);
    g = &g_Player;
    {
        u8** b = &SPAD4C;
        s32 k = 0x14;
        u8* p = *b;
        u8* q;
        p[0x80] = k;
        q = *b;
        k = 0;
        q[0x82] = k;
    }
    if (M2C_FIELD(g, s16*, 0xA) - M2C_FIELD(arg0, s16*, 0xA) > 0) {
        M2C_FIELD(arg0, u8*, 0x15) = 0x40;
    }
    SPAD4C[0x85] = func_8002D380(arg0, g);
    func_800EC848(arg0);
}
