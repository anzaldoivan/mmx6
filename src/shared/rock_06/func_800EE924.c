// rolefeed (3.1 T4): func_800EE924 of src/rock_06/E9860.c
// clang-format off
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define F(expr, type, offset) (*(type*)((u8*)(expr) + (offset)))

s32 set_animation();

extern s32 D_800F35A0;
extern s32 D_800F35A8[];
extern s32 D_800F35D0;
extern s32 D_800F35D4[];
extern struct X4_Unk_unk68 D_800F4018;
extern struct X4_Unk_unk68 D_800F401C;

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
s32 func_8002DCF4(void*, void*);

extern struct X4_PlayerObj g_Player;
#define PLAYER (*(struct X4_PlayerObj*)&g_Player)
extern struct X4_EngineObj g_playthrough_state;
extern s32 D_800F3A44;
extern s32 D_800F3A48;

void func_800EE924(struct X4_BaseObj* self) {
    struct X4_PlayerObj* pl;
    struct X4_EngineObj* en;
    void* saved;
    s8 v;

    if (M2C_FIELD(self, s8*, 0x6) == 0) {
        M2C_FIELD(self, s8*, 0x6) = 1;
        M2C_FIELD(self, void**, 0x68) = &D_800F3A44;
        M2C_FIELD(self, u8*, 0x8C) = 0;
        set_animation(self, 0x11);
        return;
    }
    if (!(M2C_FIELD(self, u8*, 0xA8) & 8)) {
        M2C_FIELD(self, u8*, 0x5) = 0xC;
        M2C_FIELD(self, u8*, 0x6) = 0;
        return;
    }
    pl = &PLAYER;
    if (M2C_FIELD(pl, s8*, 0xD0) != 0) {
        return;
    }
    do {
        en = &g_playthrough_state;
    } while (0);
    if (M2C_FIELD(en, s8*, 0xF) == 0 &&
        (M2C_FIELD(pl, s8*, 0x2) == 0 || pl->attacking == 0) &&
        pl->spike_immune == 0 && pl->nova_strike_active == 0 &&
        !(M2C_FIELD(self, u16*, 0x96) & 0x8200)) {
        saved = M2C_FIELD(self, void**, 0x68);
        M2C_FIELD(self, void**, 0x68) = &D_800F3A48;
        if (func_8002DCF4(pl, self) != 0 && M2C_FIELD(en, s8*, 0xF) == 0 &&
            pl->hp > 0 && pl->hurt_phase == 0 && pl->touching_spikes == 0) {
            M2C_FIELD(self, u8*, 0x5) = 0xA;
            M2C_FIELD(self, u8*, 0x6) = 0;
            set_animation(self, 0x12);
            {
                struct X4_BaseObj* r;
                do {
                    r = (struct X4_BaseObj*)&D_800CD340;
                    M2C_FIELD(self, u8*, 0x97) |= 0x40;
                } while (0);
                v = 2;
                if (self == r) {
                    v = 1;
                }
            }
            M2C_FIELD(pl, s8*, 0xD5) = v;
        }
        M2C_FIELD(self, void**, 0x68) = saved;
    }
}
