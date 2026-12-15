#include "common.h"
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

u8 func_80030234(struct X4_PlayerObj*, s16, s16);
extern struct X4_PlayerObj g_Player;

void func_800ED808(void* self) {
    struct X4_PlayerObj* p = &g_Player;
    s32 t;
    s32 v;

    M2C_FIELD(self, u8*, 0x1F) = 0;
    if (p->state != 1 || !(p->collision_flags & 8) ||
        p->nova_strike_active == 2) {
        return;
    }
    {
        struct X4_Unk_unk68* tb = p->terrain_box;
        s16 y = tb->unk1 + (p->y_pos.u.hi + tb->unk3);
        s16 x = p->x_pos.i.hi;

        if (tb == NULL) {
            t = 0;
        } else {
            t = func_80030234(p, x, y);
        }
    }
    if ((u8)t == 0x38) {
        return;
    }
    {
        s16 x = p->x_pos.i.hi + p->terrain_box->unk2 - 1;
        s16 y = p->terrain_box->unk1 + (p->y_pos.u.hi + p->terrain_box->unk3);

        if (g_Player.terrain_box == NULL) {
            t = 0;
        } else {
            t = func_80030234(p, x, y);
        }
    }
    if ((u8)t == 0x38) {
        return;
    }
    {
        s16 x = p->x_pos.i.hi - p->terrain_box->unk2;
        s16 y = p->terrain_box->unk1 + (p->y_pos.u.hi + p->terrain_box->unk3);

        if (g_Player.terrain_box == NULL) {
            t = 0;
        } else {
            t = func_80030234(p, x, y);
        }
    }
    if ((u8)t == 0x38) {
        return;
    }
    switch (g_Player.action) {
    case 0:
    case 48:
        return;
    case 2:
    case 26:
        M2C_FIELD(self, s32*, 0x14) = g_Player.x_pos.val - g_Player.unk13C;
        if (M2C_FIELD(self, u8*, 0x1C) == 3) {
            if (M2C_FIELD(self, u8*, 0x1E) == 0) {
                M2C_FIELD(self, s32*, 0x14) = -0x8000;
            } else {
                M2C_FIELD(self, s32*, 0x14) = 0x8000;
            }
        }
        if (M2C_FIELD(self, u8*, 0x1C) == 4) {
            if (M2C_FIELD(self, u8*, 0x1E) == 0) {
                M2C_FIELD(self, s32*, 0x14) = -0x20000;
            } else {
                M2C_FIELD(self, s32*, 0x14) = 0x20000;
            }
        }
        if (M2C_FIELD(self, u8*, 0x1C) == 0x4A) {
            if (M2C_FIELD(self, u8*, 0x1E) == 0) {
                M2C_FIELD(self, s32*, 0x14) = -0x20000;
            } else {
                M2C_FIELD(self, s32*, 0x14) = 0x20000;
            }
        }
        // !FAKE: goto shares the dir tail with cases 5 and 8; folding the arms removes it
        goto dir;
    case 5:
    case 8:
        M2C_FIELD(self, s32*, 0x14) = g_Player.x_vel.val;
        if (M2C_FIELD(self, u8*, 0x1C) == 0x23) {
            if (M2C_FIELD(self, u8*, 0x1E) != 0) {
                M2C_FIELD(self, s32*, 0x14) = 0x20000;
            } else {
                M2C_FIELD(self, s32*, 0x14) = -0x20000;
            }
        }
    dir:
        if (M2C_FIELD(self, u8*, 0x1E) != 0) {
            M2C_FIELD(self, s32*, 0x18) = -0x1800;
            M2C_FIELD(self, u8*, 0x1D) = 1;
        } else {
            M2C_FIELD(self, s32*, 0x18) = 0x1800;
            M2C_FIELD(self, u8*, 0x1D) = 0;
        }
        break;
    case 12:
        if (g_Player.action_phase != 2) {
            return;
        }
        M2C_FIELD(self, s32*, 0x14) = 0;
        v = g_Player.x_vel.val;
        M2C_FIELD(self, u8*, 0x1F) = (v < 0 ? -v : v) / 0xC000;
        M2C_FIELD(self, u8*, 0x1E) = g_Player.facing;
        if (M2C_FIELD(self, u8*, 0x1E) != 0) {
            M2C_FIELD(self, s32*, 0x18) = 0x2800;
            M2C_FIELD(self, u8*, 0x1D) = 3;
        } else {
            M2C_FIELD(self, s32*, 0x18) = -0x2800;
            M2C_FIELD(self, u8*, 0x1D) = 2;
        }
        break;
    default:
        return;
    }
    M2C_FIELD(self, s32*, 0x14) = M2C_FIELD(self, s32*, 0x14) * 4 / 3;
    M2C_FIELD(self, u8*, 0x4)++;
}
