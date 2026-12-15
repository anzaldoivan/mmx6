// rolefeed (3.1 T4): func_800EC114 of src/rock_18/E9860.c
#include "common.h"
#include "mmx6/version_values.h"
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
#include "mmx6/globals.h"

void* alloc_sprite_slot();
void func_800EB15C(s32, s32);
void func_800EB7B8(s32, s32);
void func_800EBBC8(s32, s32, s32);
extern struct X4_EngineObj g_playthrough_state;
extern void* D_800E2F9C;
extern u8 D_800F0930[];
extern u8 D_800F0990[];
extern u8 D_800F09F0[];
extern u8 D_800F0A10[][0xC];

#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define SB(p, o) (*(s8*)((u8*)(p) + (o)))
#define UB(p, o) (*(u8*)((u8*)(p) + (o)))
#define H(p, o) (*(s16*)((u8*)(p) + (o)))
#define UH(p, o) (*(u16*)((u8*)(p) + (o)))
#define W(p, o) (*(s32*)((u8*)(p) + (o)))
#define T(t, b, i, sz, o) (*(t*)((u8*)(b) + (o) + (i) * (sz)))
#define SAVE ((u8*)D_800E2F90.y_pos.val)

#include "mmx6/sprite_spawn.h"

void func_800EC114(void) {
    u32 i;
    u8 j;
    u8 count;
    u8 id;
    s16 x;
    s16 y;
    u8* e;
    s8* p;
    s32 n;
    s8 z = 0;

    for (i = 0; i < 0x60; i++) {
        e = (u8*)&g_displayed_sprites[i];
        if (SB(e, 1) == 0x2D && SB(e, 0x58) != 0) {
            s8* q = (s8*)e;
            s32 k = 0x60;
            while (k--) {
                *q++ = z;
            }
        }
    }
    g_playthrough_state.unk4 = 2;
    if (UB(SAVE, 0) == 0xFF) {
        {
            u8* obj = alloc_sprite_slot();
            if (obj != NULL) {
                B(obj, 0) = 1;
                B(obj, 1) = 0x2E;
                B(obj, 2) = 0x27;
                H(obj, 0xA) = 0x158;
                H(obj, 0xE) = 0x68;
                B(obj, 0x58) = 1;
                B(obj, 0x59) = g_playthrough_state.unk1;
                B(obj, 0x5A) = D_80097420.transition.selection;
            }
        }
        g_playthrough_state.unk4 = 1;
        return;
    }
    spawn_sprite_2d(0xA8, 0x108, 0x2E);
    for (j = 0; j < 8; j++) {
        if ((UB(SAVE, 0x3A) >> j) & 1) {
            if ((s8)(s32)g_playthrough_state.controlled_player == 0) {
                n = j;
                spawn_sprite_2d(
                    T(u8, D_800F0930, n, 6, 0),
                    T(s16, D_800F0930, n, 6, 2) + ROCK_18_800EC114_ICON_DX,
                    T(s16, D_800F0930, n, 6, 4) + ROCK_18_800EC114_ICON_DY);
            } else {
                n = j + 8;
                spawn_sprite_2d(
                    T(u8, D_800F0930, n, 6, 0),
                    T(s16, D_800F0930, n, 6, 2) + ROCK_18_800EC114_ICON_DX,
                    T(s16, D_800F0930, n, 6, 4) + ROCK_18_800EC114_ICON_DY);
            }
        }
    }
    spawn_sprite_2d(0xA9, 0x172, 0x2E);
    for (j = 0; j < 8; j++) {
        if ((UB(SAVE, 0x3C) >> j) & 1) {
            spawn_sprite_2d(
                T(u8, D_800F0990, j, 6, 0),
                T(s16, D_800F0990, j, 6, 2) + ROCK_18_800EC114_ICON_DX,
                T(s16, D_800F0990, j, 6, 4) + ROCK_18_800EC114_ICON_DY);
        }
    }
    spawn_sprite_2d(0xAA, 0x1DC, 0x2E);
    for (j = 0; j < 4; j++) {
        if (UH(SAVE, 0x14) & T(u16, D_800F09F0, j, 8, 0)) {
            spawn_sprite_2d(
                T(u8, D_800F09F0, j, 8, 2),
                T(s16, D_800F09F0, j, 8, 4) - ROCK_18_800EC114_PART_DX,
                T(u16, D_800F09F0, j, 8, 6) + ROCK_18_800EC114_PART_DY);
        }
    }
    spawn_sprite_2d(0x7A, 0x92, ROCK_18_800EC114_LABEL_Y);
    spawn_sprite_2d(0xAC, 0xAA, 0x60);
    count = 0;
    for (j = 0; j < 0x10; j++) {
        if (*(u32*)((u8*)D_800E2F9C + 0x10) & (1 << j)) {
            count++;
        }
    }
    spawn_sprite_2d(count / 10 + 0xAE, 0xBE, 0x60);
    spawn_sprite_2d(count % 10 + 0xAE, 0xD2, 0x60);
    spawn_sprite_2d(0x7B, 0xFC, ROCK_18_800EC114_LABEL_Y);
    spawn_sprite_2d(0xAC, 0x114, 0x60);
    count = 0;
    for (; j < 0x20; j++) {
        if (*(u32*)((u8*)D_800E2F9C + 0x10) & (1 << j)) {
            count++;
        }
    }
    spawn_sprite_2d(count / 10 + 0xAE, 0x128, 0x60);
    spawn_sprite_2d(count % 10 + 0xAE, 0x13C, 0x60);
    for (j = 0; j < 0x18; j++) {
        if (W(SAVE, 4) & *(s32*)&D_800F0A10[j][0]) {
            u8* r = D_800F0A10[j];
            spawn_sprite_2d(B(r, 4), H(r, 6) + 0xC,
                            H(r, 8) + ROCK_18_800EC114_ICON_DY);
        }
    }
    spawn_sprite_2d(0xAB, 0x108, 0x86);
    spawn_sprite_2d(0x9D, 0x92, ROCK_18_800EC114_ROW_Y);
    id = UB(SAVE, 0x3D) + 0x84;
    spawn_sprite_2d(id, 0xB4, 0x95);
    spawn_sprite_2d(0xAD, 0xD2, 0x95);
    spawn_sprite_2d(0x9A, 0xE5, ROCK_18_800EC114_ROW_Y);
    func_800EBBC8(0xFE, 0x96, 0);
    if (UB(SAVE, 0x3B) & 0x10) {
        g_playthrough_state.unk4 = 0;
        spawn_sprite_2d(0x9E, 0x92, ROCK_18_800EC114_ROW2_Y);
        id = UB(SAVE, 0x3E) + 0x84;
        spawn_sprite_2d(id, 0xB4, 0xA5);
        spawn_sprite_2d(0xAD, 0xD2, 0xA5);
        spawn_sprite_2d(0x9A, 0xE5, ROCK_18_800EC114_ROW2_Y);
        func_800EBBC8(0xFE, 0xA6, 1);
    }
    spawn_sprite_2d(0x9B, 0x168, ROCK_18_800EC114_TIME_LABEL_Y);
    func_800EB7B8(0x180, 0x91);
    spawn_sprite_2d(0x9C, 0x168, ROCK_18_800EC114_ROW2_Y);
    func_800EB15C(0x184, 0xA5);
}
