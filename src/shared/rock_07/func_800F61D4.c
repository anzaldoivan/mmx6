// rolefeed (3.1 T4): func_800F61D4 of src/rock_07/E9860.c
#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

#include "mmx6/x4.h"

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK);
extern struct X4_BackgroundObj background_objects[3];

#include "common.h"
#define M2C_UNK s32

s32 set_animation();
extern s32 D_800F90C0;
extern s32 D_800F90C4;

#define F(T, p, o) (*(T*)((u8*)(p) + (o)))

void func_800F61D4(void* arg0) {
    ((void (*)())set_animation)(arg0, 0x13);
    F(s32*, arg0, 0x50) = &D_800F90C0;
    F(s32*, arg0, 0x54) = &D_800F90C4;
    F(u8, arg0, 6)++;
}
