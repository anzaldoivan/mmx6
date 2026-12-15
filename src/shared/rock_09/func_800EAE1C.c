// rolefeed (3.1 T4): func_800EAE1C of src/rock_09/E9860.c
#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#undef g_Player
extern struct X4_PlayerObj g_Player;

void func_800E9970(s8* self, s8* parent);
void func_800E9A60(struct X4_VisualObj* arg0, struct X4_PlayerObj* arg1);

#include "common.h"
#define M2C_UNK s32

s32 set_animation();
void func_800EB284();
extern s16 D_800970AA;

#define H(p, o) (*(s16*)((u8*)(p) + (o)))
#define UB(p, o) (*(u8*)((u8*)(p) + (o)))

void func_800EAE1C(void* arg0) {
    s32 d;

    d = D_800970AA - H(arg0, 0xA);
    if (d >= 0 ? d < 0x61 : H(arg0, 0xA) - D_800970AA < 0x61) {
        func_800EB284(arg0);
        UB(arg0, 6)++;
        set_animation(arg0, 1);
    }
}
