// rolefeed (3.1 T4): func_800F0408 of src/rock_05/E9860.c
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState();
extern struct X4_PlayerObj g_Player;

#include "common.h"

#define M2C_UNK s32

void animate_object();
void move_object();
extern u16 D_800F447E;
extern s16 D_800970AA;

void func_800F0408(u8* arg0) {
    s16 x;
    // !FAKE: depin: dropping it breaks the match (44/49)
    register s32 t asm("$3");

    animate_object();
    move_object(arg0);
    x = *(s16*)(arg0 + 0xA);
    if (x < (s16)D_800F447E + 0x1030) {
        *(u16*)(arg0 + 0xA) = D_800F447E + 0x1030;
    } else if ((s16)D_800F447E + 0x1150 < x) {
        *(u16*)(arg0 + 0xA) = D_800F447E + 0x1150;
    }
    if (--*(s16*)(arg0 + 0x7C) == 0) {
        arg0[6] = 5;
        return;
    }
    if (arg0[0x15] == 0) {
        t = *(s16*)(arg0 + 0xA);
        t = t < D_800970AA;
    } else {
        t = *(s16*)(arg0 + 0xA) > D_800970AA;
    }
    if (t) {
        *(s32*)(arg0 + 0x28) = -0x4000;
        arg0[6]++;
    }
}
