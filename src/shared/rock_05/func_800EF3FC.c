// rolefeed (3.1 T4): func_800EF3FC of src/rock_05/E9860.c
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState();
extern struct X4_PlayerObj g_Player;

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define SCRATCH_9C (*(s32**)0x1F80009C)
#define SCRATCH_20 (*(s32**)0x1F800020)

s32 play_sound();
s32 set_animation();
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK);
s32 func_8002A47C(s32);
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
extern struct X4_PlayerObj g_Player;
extern struct X4_EngineObj g_playthrough_state;
extern s32 D_800F4330;

void func_800EF3FC(struct X4_MainObj* self) {
    s32 a;
    s32 b;

    func_8003D308(0x14, g_Player.facing);
    func_80029478(0, 0, 0);
    play_sound(2, 3, self);
    self->unk40 = 0x440;
    self->unk42 &= 0x7FFF;
    if (g_playthrough_state.stage == 0xC) {
        s32* p = SCRATCH_9C;
        s32 o = p[1];
        self->unk42 = 0x794C;
        self->sprite_frames = (u8*)p + o;
    } else {
        a = func_8002A47C(self->id);
        b = func_8002A47C(self->id);
        a = (a + 1) * 4;
        self->unk42 = (a + 0x20) % 16 | (((b + 9) / 4 + 0x1E0) << 6);
        self->sprite_frames =
            (u8*)SCRATCH_20 + SCRATCH_20[func_8002A47C(self->id) + 1];
    }
    self->animation_table = &D_800F4330;
    ((void (*)(void*, s32))set_animation)(self, 0);
    {
        s32 c7f = 0x7F;
        self->unk7C = c7f;
    }
    {
        s32 c19 = 0x19;
        self->unk7E = c19;
        self->invincibility_timer = c19;
    }
    self->on_screen = 1;
    self->action = 1;
}
