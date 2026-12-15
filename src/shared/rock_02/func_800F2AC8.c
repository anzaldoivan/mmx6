// rolefeed (3.1 T4): func_800F2AC8 of src/rock_02/E9860.c
#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
M2C_UNK stop_sound(M2C_UNK, M2C_UNK);
s32 set_animation();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
extern M2C_UNK D_8007433C;
extern M2C_UNK D_8007523C;
extern struct X4_PlayerObj g_Player;
extern void (*D_800FB850[])(void*);

#define SPAD (*(u8**)0x1F80004C)

#include "common.h"
extern u8 D_800FB810[];
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD4C (*(u8**)0x1F80004C)

void move_object();
extern u16 D_8009721A;

void func_800F2AC8(void* arg0) {
    u8 t;

    t = SPAD4C[0x8B];
    if (t != 0) {
        SPAD4C[0x8B] = t - 1;
        if (!(SPAD4C[0x8B] & 3)) {
            M2C_FIELD(arg0, u16*, 0x42) = M2C_FIELD(arg0, u16*, 0x42) | 0x8000;
        } else {
            M2C_FIELD(arg0, u16*, 0x42) = M2C_FIELD(arg0, u16*, 0x42) & 0x7FFF;
        }
        if (SPAD4C[0x8B] == 0) {
            SPAD4C[0x8B] = 0x78;
        }
    }
    ((void (*)(s32))move_object)((s32)arg0);
    {
        s32 lim = (s16)D_8009721A + 0x40;
        s32 c = M2C_FIELD(arg0, s16*, 0xE) < lim;
        if (!c) {
            M2C_FIELD(arg0, s16*, 0xE) = D_8009721A + 0x40;
            SPAD4C[0x89] = 0x3C;
            t = ++SPAD4C[0x85];
            M2C_FIELD(arg0, u8*, 5) = D_800FB810[(t & 3) + SPAD4C[0x84] * 4];
            M2C_FIELD(arg0, u8*, 6) = 0;
        }
    }
}
