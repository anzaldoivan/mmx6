// rolefeed (3.1 T4): func_800F205C of src/rock_02/E9860.c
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
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD4C (*(u8**)0x1F80004C)

void* alloc_class3_slot();
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];
extern s32 D_800FBC7C;

void func_800F205C(void* arg0) {
#define g_Player (*(struct X4_PlayerObj*)&g_Player)
    void* child;
    s8 prev;

    if (g_Player.action == 0x14) {
        child = alloc_class3_slot();
        if (child != 0) {
            M2C_FIELD(child, u8*, 0) = 1;
            M2C_FIELD(child, u8*, 1) = 0x18;
            M2C_FIELD(SPAD4C, void**, 0x80) = child;
        }
        prev = background_objects[0].unk48;
        background_objects[0].unk48 = 1;
        D_800FBC7C = prev;
        if (M2C_FIELD(arg0, s8*, 2) == 0) {
            background_objects[0].unk24 = 0x17B0;
            background_objects[0].unk26 = 0x17B0;
            background_objects[0].unk4C = 1;
        }
        M2C_FIELD(arg0, s16*, 0xA) = background_objects[0].unk26 + 0xF0;
        M2C_FIELD(arg0, s16*, 0xE) = background_objects[0].unk2A - 0x40;
        if (g_Player.x_pos.i.hi <= background_objects[0].unk26 + 0x40 &&
            g_Player.x_pos.i.hi >= background_objects[0].unk26 + 0x20) {
            M2C_FIELD(arg0, s16*, 0x7C) = 0;
        } else {
            M2C_FIELD(arg0, s16*, 0x7C) = 1;
            if (g_Player.x_pos.i.hi > background_objects[0].unk26 + 0x30) {
                func_8003D308(0x1D, 0);
            } else {
                func_8003D308(0x1D, 0x40);
            }
        }
        M2C_FIELD(arg0, u8*, 6) += 1;
    }
#undef g_Player
}
