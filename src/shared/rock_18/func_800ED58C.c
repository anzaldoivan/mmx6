// rolefeed (3.1 T4): func_800ED58C of src/rock_18/E9860.c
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

void* alloc_sprite_slot();

void func_800ED58C(u8 arg0, s8 arg1, s16 arg2, s16 arg3, u8 arg4) {
    u8* obj;

    obj = alloc_sprite_slot();
    if (obj != 0) {
        obj[0] = 1;
        obj[1] = 0x2E;
        obj[2] = arg0;
        obj[0x54] = arg1;
        obj[0x57] = arg4 + 1;
        *(s16*)(obj + 0xA) = arg2;
        *(s16*)(obj + 0xE) = arg3;
    }
}
