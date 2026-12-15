// rolefeed (3.1 T4): func_800F3684 of src/rock_04/E9860.c

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 set_animation();
void func_800F5488(struct X4_MainObj* self);

void func_800F3684(struct X4_MainObj* arg0) {
    u8 v;

    func_800F5488(arg0);
    ((void (*)(struct X4_MainObj*, s32))set_animation)(arg0, 4);
    v = arg0->action_phase;
    arg0->unk7C = 0x3C;
    arg0->action_phase = v + 1;
}
