// rolefeed (3.1 T4): func_800EE5A8 of src/rock_09/E9860.c
#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#undef g_Player
extern struct X4_PlayerObj g_Player;

void func_800E9970(s8* self, s8* parent);
void func_800E9A60(struct X4_VisualObj* arg0, struct X4_PlayerObj* arg1);

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
s32 func_800EE330();
extern struct X4_PlayerObj g_Player;
#define g_Player (*(struct X4_PlayerObj*)&g_Player)

void func_800EE5A8(struct X4_MainObj* self) {
    if (func_800EE330(self, (M2C_UNK*)&g_Player) != 0) {
        D_800CCEF7 = 1;
        g_Player.x_pos.i.hi = self->x_pos.i.hi;
        g_Player.y_pos.i.hi = self->y_pos.i.hi - g_Player.terrain_box->unk3;
        func_8003D308(0x14, g_Player.facing);
        self->action_phase++;
    }
}
