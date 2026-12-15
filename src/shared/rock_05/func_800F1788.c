// rolefeed (3.1 T4): func_800F1788 of src/rock_05/E9860.c
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState();
extern struct X4_PlayerObj g_Player;

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();        /* extern */
void animate_object();   /* extern */
M2C_UNK func_8003D330(); /* extern */
extern s8 D_800CCF5C;
extern s32 D_800F4148;
extern u8 D_800F448C;

void func_800F1788(void* arg0) {
    s8 state;

    animate_object();
    state = M2C_FIELD(arg0, s8*, 0x45);
    if (state != 0) {
        if (state == 2) {
            play_sound(2, 0xA, arg0);
        }
        if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
            play_sound(0, 0xE, 0);
            M2C_FIELD(arg0, s16*, 0x7C) = 2;
        }
        if ((s8)++M2C_FIELD(arg0, u8*, 0x5C) == D_800CCF5C) {
            s32 v = D_800F448C;
            D_80097240 = v;
            do {
                func_8003D330(v);
            } while (0);
            M2C_FIELD(arg0, s32**, 0x68) = &D_800F4148;
            M2C_FIELD(arg0, u8*, 6) = 0;
            M2C_FIELD(arg0, u8*, 5) = 3;
        }
    }
}
