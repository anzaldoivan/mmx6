// rolefeed (3.1 T4): func_800E9B58 of src/rock_20/E9860.c
// clang-format off
// clang-format on

#include "common.h"
#include "mmx6/x4.h"
extern s16 D_800F48EE;
extern s16 D_800F48F0;

void func_800F02A0(s32, s32, s32, s32);
void func_800F0784(s32);

#define ENG ((u8*)g_playthrough_state)
#define S_2 (((u8*)arg0)[0x2])
#define S_3 (((u8*)arg0)[0x3])
#define S_60 (((u8*)arg0)[0x60])

#undef ENG
#undef S_2
#undef S_3
#undef S_60

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"
extern s16 D_800F48EE;
extern s16 D_800F48F0;
#define M2C_UNK s32

s32 play_sound(); /* extern */
extern u16 D_800C4570;
extern u8 D_800CCEF8;
extern u16 D_800F36B0[];
extern u16 D_800F48EC;

void func_800E9B58(struct X4_EngineObj* arg0) {
#define D_800F48EC (*(s16*)&D_800F48EC)
    extern u8 g_playthrough_state[];
    u8* e;

    if (D_800C4570 & 0x8FF) {
        play_sound(0, 0x22, 0);
        D_800CCEF8 = D_800F48F0;
        arg0->unk2++;
        return;
    }
    if (--D_800F48EC == 0) {
        e = (u8*)&g_playthrough_state;
        e[0x28]++;
        if ((s8)e[0x28] >= D_800F48F0) {
            arg0->unk2++;
            e[0x28] = D_800F48F0;
            return;
        }
        D_800F48EE++;
        D_800F48EC = D_800F36B0[D_800F48EE];
    }
#undef D_800F48EC
}
