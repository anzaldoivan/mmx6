// rolefeed (3.1 T4): func_800F2584 of src/rock_02/E9860.c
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

s32 random_byte();
extern M2C_UNK D_8007433C;
extern struct X4_EngineObj g_playthrough_state;
extern u8 D_800CCF5C;

#define SPAD (*(u8**)0x1F80004C)

void func_800F2584(void* arg0) {
    s8 st;
    u32 r;
    u8* p;

    r = random_byte() & 0xF;
    st = M2C_FIELD(arg0, s8*, 2);
    if (st == 0) {
        if (r < 2) {
            SPAD[0x84] = 0;
        } else if (r < 7) {
            SPAD[0x84] = 2;
        } else {
            SPAD[0x84] = 3;
        }
    } else if (st == 1) {
        u8* e = (u8*)&g_playthrough_state;
        if (M2C_FIELD(arg0, s8*, 0x5C) >= (s8)((s8)e[0x8C] / 3) * 2) {
            if (r < 8) {
                SPAD[0x84] = 4;
            } else {
                SPAD[0x84] = 6;
            }
        } else if (M2C_FIELD(arg0, s8*, 0x5C) < (s8)((s8)e[0x8C] / 3)) {
            M2C_FIELD(arg0, void**, 0x58) = &D_8007433C;
            SPAD[0x8B] = 0x3C;
            M2C_FIELD(arg0, u8*, 5) = 0xC;
            M2C_FIELD(arg0, u8*, 6) = 0;
            return;
        } else {
            if (r < 5) {
                SPAD[0x84] = 4;
            } else if (r < 0xB) {
                SPAD[0x84] = 5;
            } else {
                SPAD[0x84] = 6;
            }
        }
        {
            u8* e2 = (u8*)&g_playthrough_state;
            if (M2C_FIELD(arg0, s8*, 0x5C) < (s8)((s8)e2[0x8C] / 3)) {
                M2C_FIELD(arg0, void**, 0x58) = &D_8007433C;
                SPAD[0x8B] = 0x3C;
                M2C_FIELD(arg0, u8*, 5) = 0xC;
                M2C_FIELD(arg0, u8*, 6) = 0;
                return;
            }
        }
    } else if (st == 2) {
        if (M2C_FIELD(arg0, s8*, 0x5C) >= (s8)((s8)D_800CCF5C / 3) * 2) {
            if (r < 5) {
                SPAD[0x84] = 7;
            } else if (r < 0xA) {
                SPAD[0x84] = 8;
            } else {
                SPAD[0x84] = 9;
            }
        } else if (M2C_FIELD(arg0, s8*, 0x5C) >= (s8)((s8)D_800CCF5C / 3)) {
            if (r < 3) {
                SPAD[0x84] = 8;
            } else if (r < 7) {
                SPAD[0x84] = 0xA;
            } else if (r < 0xC) {
                SPAD[0x84] = 0xB;
            } else {
                SPAD[0x84] = 0xC;
            }
        }
    }
    SPAD[0x85] = 0;
    p = SPAD;
    M2C_FIELD(arg0, u8*, 5) = D_800FB810[(p[0x85] & 3) + p[0x84] * 4];
    M2C_FIELD(arg0, u8*, 6) = 0;
}
