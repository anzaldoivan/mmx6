// rolefeed (3.1 T4): func_800F5FD4 of src/rock_02/E9860.c

#include "common.h"
#include "mmx6/x4.h"

#define M2C_UNK s32

s32 play_sound();
s32 set_animation();
void animate_object();
void func_800F82C0();

void func_800F5FD4(struct X4_MainObj* arg0) {
    s32 t;

    ((M2C_UNK(*)())animate_object)();
    func_800F82C0(arg0);
    t = *(u16*)&arg0->unk7C + 1;
    arg0->unk7C = t;
    if ((s16)t == 0x79) {
        play_sound(2, 0x24, arg0);
    }
    if (arg0->unk7 == 1) {
        arg0->unk7 = 0;
        arg0->unk7C = 0;
        arg0->action_phase++;
        set_animation(arg0, 9);
    }
}
