// rolefeed (3.1 T4): func_800F4A18 of src/rock_07/E9860.c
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

s32 play_sound();
s32 set_animation();
M2C_UNK apply_object_motion();
void func_800F6E78(void*);

void func_800F4A18(struct X4_MainObj* self) {
    if (self->collision_flags & 8) {
        play_sound(2, 0x14, self);
        play_sound(2, 0x5C, self);
        func_800F6E78(self);
        ((void (*)(void*, s32))set_animation)(self, 2);
        {
            s32 t = (u8)self->action_phase + 1;
            self->unk7C = 0x32;
            self->action_phase = t;
        }
        return;
    }
    apply_object_motion(self);
}
