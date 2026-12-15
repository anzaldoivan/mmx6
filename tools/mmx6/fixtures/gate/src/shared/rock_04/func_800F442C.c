#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
s32 set_animation();
void func_800F5488(struct X4_MainObj* self);

void func_800F442C(struct X4_MainObj* self) {
    play_sound(2, 0x27, self);
    func_800F5488(self);
    ((void (*)(void*, s32))set_animation)(self, 0xF);
    self->action_phase++;
}
