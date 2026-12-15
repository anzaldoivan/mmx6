#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

extern struct X4_PlayerObj g_Player;
s32 ZeroObjectState();

void func_801F0F5C(void* a0) {
    u8* p = (u8*)&g_Player;

    p[0x98]--;
    p[0x99]--;
    ZeroObjectState(a0);
}
