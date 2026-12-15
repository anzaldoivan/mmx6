// rolefeed (3.1 T4): func_800F1F64 of src/rock_05/E9860.c
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState();
extern struct X4_PlayerObj g_Player;

#include "common.h"
#define M2C_UNK s32

s32 set_animation();
void animate_object();
void move_object();
extern s16 D_800F4480;

void func_800F1F64(u8* arg0) {
    s32 x;
    s32 d;
    s32 a;
    s32 b;

    if (arg0[0x70] & 1) {
        x = *(s16*)(arg0 + 0xE) - 0x438;
        d = x - D_800F4480;
        if (d >= 0 ? d >= 0x11 : D_800F4480 - x >= 0x11) {
            set_animation(arg0, 3);
        }
        a = D_800F4480 + 0x438;
        b = *(s16*)(arg0 + 0xE);
        *(s32*)(arg0 + 0x20) = 0;
        if (a >= b) {
            *(s32*)(arg0 + 0x24) = 0xFFFB0000;
        } else {
            *(s32*)(arg0 + 0x24) = 0x50000;
        }
        arg0[6]++;
        return;
    }
    move_object(arg0);
    animate_object(arg0);
}
