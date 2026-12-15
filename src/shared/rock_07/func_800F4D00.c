// rolefeed (3.1 T4): func_800F4D00 of src/rock_07/E9860.c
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
#include "mmx6/x4.h"

s32 set_animation();
M2C_UNK apply_object_motion();
s32 random_byte();
void func_800F6E48(struct X4_MainObj*);

void func_800F4D00(struct X4_MainObj* arg0) {
    s32 v;
    s32 g;

    set_animation(arg0, 0xD);
    func_800F6E48(arg0);
    v = (u8)((u32)random_byte() % 15) + 0xA;
    g = 0x460000 / ((v * v) >> 1);
    arg0->gravity = g;
    arg0->x_speed = 0;
    arg0->x_accel = 0;
    arg0->y_speed = g * v;
    ((void (*)(void*))apply_object_motion)(arg0);
    {
        s32 t = (u8)arg0->action_phase + 1;
        arg0->action_phase = t;
    }
}
