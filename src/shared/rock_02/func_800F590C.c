// rolefeed (3.1 T4): func_800F590C of src/rock_02/E9860.c

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void func_800F82C0();

void func_800F590C(struct X4_MainObj* arg0) {
    s32 temp_v0;

    func_800F82C0();
    temp_v0 = (u16)arg0->unk7C - 1;
    arg0->unk7C = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        arg0->action_phase = 4;
    }
}
