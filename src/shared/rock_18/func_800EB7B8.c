// rolefeed (3.1 T4): func_800EB7B8 of src/rock_18/E9860.c
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

M2C_UNK func_800139A0(M2C_UNK);
M2C_UNK reset_level();
void func_800EA3F0(s32, s32, s32, s32);
void func_800EA470(s32, s32, s32, s32, s32);
extern struct X4_BackgroundObj background_objects[3];
#include "mmx6/state.h"

#include "common.h"
#include "mmx6/x4.h"

void* alloc_sprite_slot();
s32 func_800ED69C(u8 arg0);
extern struct X4_EngineObj g_playthrough_state;
extern s16 D_800F0B30[];

#include "mmx6/sprite_spawn.h"

void func_800EB7B8(s32 a0, s32 a1) {
    s16 arg0 = a0;
    s16 arg1 = a1;
    s32 t;
    s32 i;
    s32 d0;
    s32 d1;
    s32 d2;

    t = 0;
    i = 0;
    do {
        if (func_800ED69C(i & 0xFF) != 0) {
            t++;
        }
        i++;
    } while (i < 0x80);
    if (t >= 999) {
        spawn_sprite_2d(0xB7, D_800F0B30[0] + arg0, D_800F0B30[1] + arg1);
        spawn_sprite_2d(0xB7, D_800F0B30[2] + arg0, D_800F0B30[3] + arg1);
        spawn_sprite_2d(0xB7, D_800F0B30[4] + arg0, D_800F0B30[5] + arg1);
    } else if (t <= 0) {
        spawn_sprite_2d(0xAE, D_800F0B30[4] + arg0, D_800F0B30[5] + arg1);
    } else {
        d0 = t / 100;
        d1 = t - d0 * 100;
        d2 = t % 10;
        d1 /= 10;
        if (d0 != 0) {
            spawn_sprite_2d(d0 - 0x52, D_800F0B30[0] + arg0,
                            D_800F0B30[1] + arg1);
        }
        if (d1 != 0 || d0 != 0) {
            spawn_sprite_2d(d1 - 0x52, D_800F0B30[2] + arg0,
                            D_800F0B30[3] + arg1);
        }
        spawn_sprite_2d(d2 - 0x52, D_800F0B30[4] + arg0, D_800F0B30[5] + arg1);
    }
}
