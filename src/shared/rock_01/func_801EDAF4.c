#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 set_animation();
void animate_object();
s32 ZeroObjectState();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
extern s32 D_8007798C;
extern struct X4_PlayerObj g_Player;
extern s32 D_801EE6F4[];

#define SCR1C (*(u8**)0x1F80001C)
#define F(T, o) (*(T*)((u8*)arg0 + (o)))

void func_801EDAF4(void* arg0) {
    struct X4_PlayerObj* pl = &g_Player;
    s32 skip;
    u8* t;
    s32 off;
    s8 idx;

    skip = pl->hp == 0;
    if (pl->move_lock != 0) {
        skip = 1;
    }
    if (pl->unkCF != 0) {
        skip = 1;
    }
    if (pl->action != 0x37) {
        skip = 1;
    }
    if (skip != 0) {
        ZeroObjectState(arg0);
        return;
    }
    if (pl->facing != 0) {
        F(u16, 0xA) = pl->x_pos.u.hi + 8;
    } else {
        F(u16, 0xA) = pl->x_pos.u.hi - 8;
    }
    F(u16, 0xE) = pl->y_pos.u.hi - 8;
    if (F(s8, 0x4) == 0) {
        F(u8, 0x0) = 0x21;
        t = SCR1C;
        off = *(s32*)(t + 0x38);
        F(s32*, 0x30) = &D_8007798C;
        F(u16, 0x40) = 0;
        F(u16, 0x42) = 0x7804;
        F(u8, 0x16) = 0;
        F(u8*, 0x3C) = t + off;
        ((void (*)(void*, s32))set_animation)(arg0, 0xA);
        F(s8, 0x4) = (s8)(F(u8, 0x4) + 1);
        F(s32*, 0x50) = &D_801EE6F4[F(s8, 0x45)];
    } else {
        animate_object(arg0);
        idx = F(s8, 0x45);
        if (idx == 0) {
            F(s32*, 0x50) = 0;
        } else {
            F(s32*, 0x50) = &D_801EE6F4[idx];
        }
        if (F(s8, 0x46) == 0) {
            ZeroObjectState(arg0);
            return;
        }
        if (F(s32, 0x90) != 0) {
            F(s32, 0x90) = F(s32, 0x90) - 1;
            F(s32*, 0x50) = 0;
        }
        if (F(s8, 0x98) != 0) {
            F(s8, 0x98) = 0;
            F(s32, 0x90) = 4;
            F(s32*, 0x50) = 0;
            F(u32, 0x8C) = F(u32, 0x8C) + 1;
        }
        if (F(u32, 0x8C) >= 8) {
            F(s32*, 0x50) = 0;
        }
    }
    func_8002CCB0(arg0, 0x80, 0x80);
    return;
}
#undef SCR1C
#undef F
