// rolefeed (3.1 T4): func_800EBBC8 of src/rock_18/E9860.c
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
extern struct X4_EngineObj g_playthrough_state;
extern void* D_800E2F9C;
extern s16 D_800F0B30[];

#include "mmx6/sprite_spawn.h"

void func_800EBBC8(s32 a0, s32 a1, s32 a2) {
    s16 arg0 = a0;
    s16 arg1 = a1;
    s32 t;
    s32 i;
    s32 d0;
    s32 d1;
    s32 d2;
    s32 d3;
    u16* p;

    i = a2 & 1;
    p = (u16*)((u8*)D_800E2F9C + 0xB8);
    i *= 2;
    t = (s16) * (u16*)((u8*)p + i);
    if (t >= 9999) {
        spawn_sprite_2d(0xB7, D_800F0B30[0] + arg0, D_800F0B30[1] + arg1);
        spawn_sprite_2d(0xB7, D_800F0B30[2] + arg0, D_800F0B30[3] + arg1);
        spawn_sprite_2d(0xB7, D_800F0B30[4] + arg0, D_800F0B30[5] + arg1);
        spawn_sprite_2d(0xB7, D_800F0B30[6] + arg0, D_800F0B30[7] + arg1);
    } else if (t <= 0) {
        spawn_sprite_2d(0xAE, D_800F0B30[6] + arg0, D_800F0B30[7] + arg1);
    } else {
        d0 = t / 1000;
        d1 = t % 1000;
        d1 /= 100;
        d2 = t % 1000 - d1 * 100;
        d2 /= 10;
        d3 = t % 10;
        if (d0 != 0) {
            spawn_sprite_2d(d0 - 0x52, D_800F0B30[0] + arg0,
                            D_800F0B30[1] + arg1);
        }
        if (d1 != 0 || d0 != 0) {
            spawn_sprite_2d(d1 - 0x52, D_800F0B30[2] + arg0,
                            D_800F0B30[3] + arg1);
        }
        if (d2 != 0 || d1 != 0 || d0 != 0) {
            spawn_sprite_2d(d2 - 0x52, D_800F0B30[4] + arg0,
                            D_800F0B30[5] + arg1);
        }
        spawn_sprite_2d(d3 - 0x52, D_800F0B30[6] + arg0, D_800F0B30[7] + arg1);
    }
}
