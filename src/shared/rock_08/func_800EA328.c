#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 func_8002CBFC(void*, M2C_UNK, M2C_UNK);
void func_800EA740(void*);
extern struct X4_PlayerObj g_Player;
extern s16 D_800F4E8C[][3];

void func_800EA328(struct X4_BaseObj* arg0) {
    s32 i;

    if ((u16)(g_Player.x_pos.u.hi - 0x621) < 0x41F && g_Player.y_pos.i.hi > 0 &&
        g_Player.y_pos.i.hi < 0x3C0) {
        if (arg0->unk2 != 1) {
            i = arg0->unk2;
            if (func_8002CBFC(arg0, D_800F4E8C[i][1], D_800F4E8C[i][2]) == 0) {
                func_800EA740(arg0);
            }
        } else {
            func_800EA740(arg0);
        }
    }
}
