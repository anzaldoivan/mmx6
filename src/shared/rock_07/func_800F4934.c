// rolefeed (3.1 T4): func_800F4934 of src/rock_07/E9860.c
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

s32 play_sound();
M2C_UNK stop_sound(M2C_UNK, M2C_UNK);
s32 set_animation();
void func_800F4144(void* arg0);
extern M2C_UNK D_800F907C;

void func_800F4934(u8* arg0) {
    s32 t;
    s32 v;

    stop_sound(2, 0x14);
    play_sound(2, 0x21, arg0);
    play_sound(2, 0x77, arg0);
    func_800F4144(arg0);
    ((void (*)(void*, s32))set_animation)(arg0, 0x25);
    t = *(s8*)(arg0 + 0x8E);
    arg0[0x60] = 4;
    v = 1;
    if (t == v) {
        arg0[0x8E] = 0;
        *(s32**)(arg0 + 0x68) = &D_800F907C;
        *(u16*)(arg0 + 0xE) -= 0x1C;
    }
    *(s16*)(arg0 + 0x7C) = 0x5A;
    arg0[6]++;
}
