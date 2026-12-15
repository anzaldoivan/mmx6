// rolefeed (3.1 T4): func_800ED87C of src/rock_18/E9860.c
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
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK reset_level();
void* alloc_sprite_slot();
struct X4_QuadObj* alloc_class6_slot(void);
void func_800ED50C(u8 arg0, s8 arg1, s16 arg2, s16 arg3);

#define AB_B(p, o) (*(u8*)((u8*)(p) + (o)))
#define AB_H(p, o) (*(s16*)((u8*)(p) + (o)))
#define AB_SB(p, o) (*(s8*)((u8*)(p) + (o)))

void func_800ED87C(void* arg0) {
    struct X4_QuadObj* q;
    void* obj;
    s32 k;

    reset_level();
    func_800ED50C(0x25, 0, 0x130, 0x30);
    k = 0x10;
    q = alloc_class6_slot();
    if (q != 0) {
        q->active = 1;
        q->id = k;
        q->unk2 = k;
    }
    obj = alloc_sprite_slot();
    if (obj != 0) {
        AB_B(obj, 0) = 1;
        AB_H(obj, 0xA) = ROCK_18_800EA9D0_SPRITE_X;
        AB_H(obj, 0xE) = 0x58;
        AB_B(obj, 1) = 0x2E;
        AB_SB(obj, 2) = -0x10;
    }
    AB_B(arg0, 1)++;
}
