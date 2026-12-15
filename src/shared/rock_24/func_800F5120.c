#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/version.h"

s32 play_sound();
M2C_UNK func_800179A4(void*, M2C_UNK);
s32 func_8002A47C(s32);
M2C_UNK func_8002B6B0();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
extern struct X4_PlayerObj g_Player;
#define g_Player (*(struct X4_PlayerObj*)&g_Player)
extern s8 D_800CCEE0;
#define SPAD20_800F5120 (*(s32*)0x1F800020)

/* A weak pair moved per version (jp.version-only.tsv): US/EU compile it in 800F4A50.c, JP (0x800F1E64, the same table
 * slot) in 800ED498.c before func_800F0884, rewritten: no nova_strike test, the animation set-up of func_800F0884,
 * func_8002CCB0 last and only while the player lives (T6.c2). */
void func_800F5120(struct X4_MainObj* arg0) {
#if VERSION < VER_US
    s32 a;
    s32 b;

    if (g_Player.hp != 0) {
        ((M2C_UNK(*)())play_sound)(2, 0x20, arg0);
        arg0->unk7C = 0x7F;
        arg0->unk7E = 0x19;
        arg0->invincibility_timer = 0x19;
        arg0->unk40 = 0x140;
        arg0->unk42 &= 0x7FFF;
        a = func_8002A47C(arg0->id);
        b = func_8002A47C(arg0->id);
        arg0->unk42 = ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
        arg0->sprite_frames =
            (const u8*)(SPAD20_800F5120 +
                        *(s32*)(func_8002A47C(arg0->id) * 4 + SPAD20_800F5120));
        ((void (*)(void*, s32))func_800179A4)(arg0, 7);
        arg0->action++;
        D_800CCEE0 = 1;
        func_8002B6B0();
        ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x30, 0x40);
    }
#else
    // !FAKE: keeps 0x19 in the call's argument register for the stores
    register s32 k asm("$4");

    ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x30, 0x40);
    if (g_Player.hp != 0 && g_Player.nova_strike_active == 0) {
        g_Player.spike_immune = 1;
        g_Player.terrain_box = 0;
        ((M2C_UNK(*)())play_sound)(2, 0x20, arg0, &g_Player);
        k = 0x19;
        arg0->unk7C = 0x7F;
        arg0->unk7E = k;
        arg0->invincibility_timer = k;
        arg0->unk42 &= 0x7FFF;
        arg0->action++;
        D_800CCEE0 = 1;
        func_8002B6B0(k);
    }
#endif
}

#undef g_Player
#undef SPAD20_800F5120
