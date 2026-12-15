/* JP compiles this file twice: unit E9860 to func_800EF400, unit E9860_jp_tail (UNIT_E9860_JP_TAIL) from func_800EF820;
   JP's func_800EF590 is asm between them (config/jp/rock_24.manual.txt, T6.c2, C0637). */
#include "mmx6/version.h"
#ifndef UNIT_E9860_JP_TAIL
#define func_800484D8 func_800ED498
#define D_80077BA4 D_800F6B84
#include "../shared/main/func_800484D8.c"
#undef func_800484D8
#undef D_80077BA4

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800ED4E4(void) {
    ZeroObjectState();
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

s32 set_animation(); /* extern */
void animate_object();
s32 func_80027BA0();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);  /* extern */
M2C_UNK apply_object_motion();                   /* extern */
s32 func_80030ECC();                             /* extern */
s32 check_enemy_hits(void*);                     /* extern */
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*); /* extern */
M2C_UNK func_80049E50(void*);                    /* extern */
extern s16 D_800970AA;
extern struct X4_BackgroundObj background_objects[3];
extern s16 D_80097222;
extern struct X4_EngineObj g_playthrough_state;
extern M2C_UNK D_800F6C84;
extern s16 D_800F6D6C[];
extern s16 D_800F6D7C[][2];
extern u8 D_800F6D98[];
extern void (*D_800F6DA8[])(struct X4_MainObj*);
extern u8 D_800F7794;

#include "../shared/rock_24/func_800ED504.c"

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
extern s32 D_800F6BA4;
extern s32 D_800F6BA8;
extern u16 D_800F6CFC[][4][2];
extern u8 D_800F7794;

#define F(type, off) M2C_FIELD(self, type*, off)

#include "../shared/rock_24/func_800ED704.c"

// clang-format off
#define func_800EB5F8 func_800ED828
#define D_800F4BF0 D_800F5ADC
#define func_800EB914 func_800EDB44
#define func_800EBA90 func_800EDCC0
#define func_800EBD14 func_800EDF44
#include "../shared/rock_09/func_800EB5F8.c"
#undef func_800EB5F8
#undef D_800F4BF0
#undef func_800EB914
#undef func_800EBA90
#undef func_800EBD14
// clang-format on

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
extern s32 D_800F6B9C;
extern s32 D_800F6C88;
extern u16 D_800F6CE0[][2];
extern u8 D_800F7794;

#define F(type, off) M2C_FIELD(self, type*, off)

#include "../shared/rock_24/func_800ED8F0.c"

#include "common.h"

void func_800EDA08(void) {
}

// clang-format off
#define func_800EB7E0 func_800EDA10
#define D_800F4BF0 D_800F5ADC
#include "../shared/rock_09/func_800EB7E0.c"
#undef func_800EB7E0
#undef D_800F4BF0
// clang-format on

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK); /* extern */
extern s8 D_800CCEF8;
extern u8 D_800F7794;

void func_800EDACC(void* arg0) {
    if (D_800F7794 == 3) {
        D_800CCEF8 = 1;
    }
    M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
    func_8002CCB0(arg0, 0x28, 0x40);
}

#define func_800EB8F0 func_800EDB20
#include "../shared/rock_09/func_800EB8F0.c"
#undef func_800EB8F0

#define func_800EB5A0 func_800EDB44
#define D_800F6A84 D_800F6DB4
#include "../shared/rock_04/func_800EB5A0.c"
#undef func_800EB5A0
#undef D_800F6A84

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void animate_object();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);  /* extern */
M2C_UNK apply_object_motion();                   /* extern */
s32 func_80030ECC();                             /* extern */
s32 check_enemy_hits(void*);                     /* extern */
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*); /* extern */
M2C_UNK func_80049E50(void*);                    /* extern */
extern M2C_UNK D_800F6C80;
extern void (*D_800F6DC4[])(struct X4_MainObj*);

#include "../shared/rock_24/func_800EDBA4.c"

#include "common.h"

void func_800EDC70(void) {
}

#include "common.h"

void func_800EDC78(void) {
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */
s32 func_8002CA54();  /* extern */

void func_800EDC80(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 4) == 2) {
        despawn_object();
        return;
    }
    func_8002CA54();
}

#define func_800EB5A0 func_800EDCC0
#define D_800F6A84 D_800F6DD0
#include "../shared/rock_04/func_800EB5A0.c"
#undef func_800EB5A0
#undef D_800F6A84

#define func_800EBAF0 func_800EDD20
#include "../shared/rock_09/func_800EBAF0.c"
#undef func_800EBAF0

#define func_800EBBD4 func_800EDE04
#include "../shared/rock_09/func_800EBBD4.c"
#undef func_800EBBD4

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */
s32 func_8002CA54();  /* extern */

void func_800EDF04(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 4) == 2) {
        despawn_object();
        return;
    }
    func_8002CA54();
}

#define func_800EB5A0 func_800EDF44
#define D_800F6A84 D_800F6DE0
#include "../shared/rock_04/func_800EB5A0.c"
#undef func_800EB5A0
#undef D_800F6A84

// clang-format off
#define func_800EBD74 func_800EDFA4
#define D_800F4BF0 D_800F5ADC
#include "../shared/rock_09/func_800EBD74.c"
#undef func_800EBD74
#undef D_800F4BF0
// clang-format on

#define func_800EBE60 func_800EE090
#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void animate_object();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 func_80030ECC();
#define func_80030ECC ((M2C_UNK(*)(void*))func_80030ECC)

void func_800EE090(void* arg0) {
    switch (M2C_FIELD(M2C_FIELD(arg0, void**, 0x80), s8*, 0x7)) {
    case 3:
        if (M2C_FIELD(arg0, u8*, 0x17) != 6) {
            set_animation(arg0, 6);
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, u8*, 0x17) != 7) {
            set_animation(arg0, 7);
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, u8*, 0x17) != 8) {
            set_animation(arg0, 8);
        }
        break;
    case 0:
        M2C_FIELD(arg0, u8*, 0x4) = 2;
        return;
    }
    func_80030ECC(arg0);
    if (is_off_screen(arg0, 0x30, 0x40) == 0) {
        func_8002CCB0(arg0, 0x30, 0x40);
    }
    apply_object_motion(arg0);
    animate_object(arg0);
}
#undef func_80030ECC
#undef func_800EBE60

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */
s32 func_8002CA54();  /* extern */

void func_800EE194(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 4) == 2) {
        despawn_object();
        return;
    }
    func_8002CA54();
}

#define func_800ED3E4 func_800EE1D4
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

s32 play_sound(); /* extern */
extern struct X4_PlayerObj g_Player;

#define PL ((u8*)&g_Player)
#define F_S8(p, o) (*(s8*)((p) + (o)))
#define F_S16(p, o) (*(s16*)((p) + (o)))

void func_800EE1D4(u8* arg0) {
    u8* pl;
    s8 hp;
    s8 v;

    if (D_800CCEF6 == 0) {
        arg0[4]++;
        return;
    }
    pl = PL;
    if (F_S16(pl, 0x14C) != 0) {
        play_sound(5, 4, 0);
    }
    if (F_S8(pl, 0x5C) != 0 && F_S8(pl, 0xE0) == 0) {
        if (++*(u16*)(arg0 + 0x16) >= 0xB4) {
            *(u16*)(arg0 + 0x16) = 0;
            hp = F_S8(pl, 0x5C);
            v = F_S8(pl, 0x5C) & 0x7F;
            F_S8(pl, 0x5C) = v;
            if (D_8008EAFC == 0) {
                if (v < 2) {
                    F_S8(pl, 0x5C) = -0x80;
                } else {
                    F_S8(pl, 0x5C) = v - 1;
                }
            }
            if (hp < 0) {
                u8* q = PL;
                F_S8(q, 0x5C) |= 0x80;
            }
        }
        if (++*(u16*)(arg0 + 0x18) >= 0x33) {
            u8* q = PL;
            *(u16*)(arg0 + 0x18) = 0;
            F_S8(q, 0xE8) = 1;
        }
    }
}
#undef PL
#undef F_S8
#undef F_S16
#undef func_800ED3E4

#include "../shared/rock_24/func_800EE300.c"

#include "common.h"
#define M2C_UNK s32

extern M2C_UNK D_800F7798;

#define SP_30 (*(u8**)0x1F800030)

#include "../shared/rock_24/func_800EE3A0.c"

#undef SP_30

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

s32 play_sound();
M2C_UNK load_palette(M2C_UNK, M2C_UNK*, M2C_UNK);
M2C_UNK func_8002B410(M2C_UNK*, M2C_UNK*, M2C_UNK, s32, s32);
extern struct X4_BackgroundObj background_objects[3];
extern M2C_UNK D_800F7798;
extern M2C_UNK D_800F77B8;

#include "../shared/rock_24/func_800EE478.c"

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

M2C_UNK load_palette(M2C_UNK, M2C_UNK*, M2C_UNK);
M2C_UNK func_8002B410(M2C_UNK*, M2C_UNK*, M2C_UNK, s32, s32);
extern M2C_UNK D_800F7798;
extern M2C_UNK D_800F77B8;

#include "../shared/rock_24/func_800EE538.c"

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();                                             /* extern */
M2C_UNK load_palette(s32, M2C_UNK*, M2C_UNK);                 /* extern */
M2C_UNK func_8002B410(M2C_UNK*, M2C_UNK*, M2C_UNK, s32, s32); /* extern */
extern M2C_UNK D_800F7798;
extern M2C_UNK D_800F77B8;

void func_800EE604(void* arg0) {
    u16 temp_v0;

    if (D_800CCEF6 != 0) {
        M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) - 2);
        return;
    }
    temp_v0 = M2C_FIELD(arg0, u16*, 0x1A);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, u16*, 0x1A) = (u16)(temp_v0 - 1);
    }
    func_8002B410(&D_800F77B8, &D_800F7798, 0x10,
                  0x3C - M2C_FIELD(arg0, u16*, 0x1A), 0x3C);
    load_palette(M2C_FIELD(arg0, u16*, 0x20) + 0x60, &D_800F77B8, 1);
    if (M2C_FIELD(arg0, u16*, 0x1A) == 0) {
        M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) - 3);
        play_sound(5, 3, 0);
    }
}

// clang-format off
#define func_800EE5CC func_800EE6C8
#define D_800F77B0 D_800F6E04
#define D_800F77B4 D_800F6E08
#define D_800F77B8 D_800F6E0C
#define D_800F77EC D_800F6E40
#include "../shared/rock_03/func_800EE5CC.c"
#undef func_800EE5CC
#undef D_800F77B0
#undef D_800F77B4
#undef D_800F77B8
#undef D_800F77EC
INCLUDE_RODATA("rock_24/nonmatchings/E9860", D_800E98B8);
INCLUDE_RODATA("rock_24/nonmatchings/E9860", D_800E98BC);
INCLUDE_RODATA("rock_24/nonmatchings/E9860", D_800E98C0);
// clang-format on

#define func_800EE70C func_800EE808
#define g_Player g_Player
#include "common.h"
#include "mmx6/x4.h"
#define M2C_UNK s32

s32 play_sound(); /* extern */
M2C_UNK func_8002B6B0();
M2C_UNK player_load_weapon_palette(void*);
M2C_UNK func_8003CDF0(void*);
M2C_UNK player_clear_flash(void*);
M2C_UNK refresh_weapon_state(void*);
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];
extern struct X4_EngineObj g_playthrough_state;

#define F8(p, o) (*(s8*)((u8*)(p) + (o)))
#define FU8(p, o) (*(u8*)((u8*)(p) + (o)))
#define FU16(p, o) (*(u16*)((u8*)(p) + (o)))
#define F16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F32(p, o) (*(s32*)((u8*)(p) + (o)))

void func_800EE808(u8* arg0) {
    struct X4_PlayerObj* p = &g_Player;
    u8* q;
    u16 a;
    s32 two;

    if (F8(p, 0x5C) != 0) {
        background_objects[0].unk44 = 0;
        background_objects[1].unk44 = 0;
        background_objects[2].unk44 = 0;
        two = 2;
        q = (u8*)&g_playthrough_state;
        q[0x10] = two;
        q[0x11] = two;
        q[0x12] = two;
        q[0x13] = two;
        q[0x14] = two;
        q[0x15] = two;
        q[0x16] = two;
        q[0x17] = two;
        q[0x19] = two;
        arg0[0] |= 8;
        F32(arg0, 0x88) = F32(p, 0x68);
        F32(p, 0x68) = 0;
        FU8(p, 0x5) = 2;
        refresh_weapon_state(p);
        func_8003CDF0(p);
        player_clear_flash(p);
        player_load_weapon_palette(p);
        func_8002B6B0();
        F16(arg0, 0x7C) = 0;
        a = FU16(p, 0xA);
        FU16(arg0, 0x80) = a;
        FU16(arg0, 0x82) = a;
        arg0[6]++;
        play_sound(1, 1, arg0);
    }
}
#undef func_800EE70C
#undef g_Player

#define func_800EE800 func_800EE8FC
#define D_80097420 D_80097420
#include "common.h"
#include "mmx6/x4.h"

#define M2C_UNK s32
extern struct X4_PlayerObj g_Player;
#define g_Player (*(struct X4_PlayerObj*)&g_Player)
extern struct X4_BackgroundObj background_objects[3];
#include "mmx6/state.h"
extern struct X4_EngineObj g_playthrough_state;

#define FU16(p, o) (*(u16*)((u8*)(p) + (o)))

void func_800EE8FC(u8* arg0) {
    s32 a;
    s32 b;
    void* t;

    a = FU16(arg0, 0x80) + 1;
    b = FU16(arg0, 0x82) - 1;
    FU16(arg0, 0x80) = a;
    FU16(arg0, 0x82) = b;
    if (!(D_80097420.frame_counter & 1)) {
        g_Player.x_pos.i.hi = a;
    } else {
        g_Player.x_pos.i.hi = b;
    }
    if (D_80097420.transition.active == 0) {
        background_objects[0].unk44 = 1;
        background_objects[1].unk44 = 1;
        background_objects[2].unk44 = 1;
        g_Player.x_pos.i.hi = FU16(arg0, 0x84);
        t = *(void**)(arg0 + 0x88);
        g_playthrough_state.unk10 = 0;
        g_playthrough_state.unk11 = 0;
        g_playthrough_state.unk12 = 0;
        g_playthrough_state.unk13 = 0;
        g_playthrough_state.unk14 = 0;
        g_playthrough_state.unk15 = 0;
        g_playthrough_state.unk16 = 0;
        g_playthrough_state.unk17 = 0;
        g_playthrough_state.unk19 = 0;
        g_Player.terrain_box = t;
    }
}
#undef g_Player
#undef func_800EE800
#undef D_80097420

#define func_800EE8C4 func_800EE9C0
#define background_objects background_objects
#include "common.h"
#include "mmx6/x4.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
M2C_UNK func_8002B6B0();
M2C_UNK player_load_weapon_palette();
M2C_UNK func_8003CDF0();
M2C_UNK player_clear_flash(void*);
M2C_UNK refresh_weapon_state(void*);
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];
extern struct X4_EngineObj g_playthrough_state;

void func_800EE9C0(void* arg0) {
    void* p;
    s32 v;

    if (M2C_FIELD(arg0, s16*, 0x7C) != 0) {
        M2C_FIELD(arg0, s16*, 0x7C) =
            (s16)((u16)M2C_FIELD(arg0, s16*, 0x7C) - 1);
        return;
    }
    play_sound(1, 1, arg0);
    p = &g_Player;
    background_objects[0].unk44 = 0;
    background_objects[1].unk44 = 0;
    background_objects[2].unk44 = 0;
    v = 2;
    g_playthrough_state.unk10 = v;
    g_playthrough_state.unk11 = v;
    g_playthrough_state.unk12 = v;
    g_playthrough_state.unk13 = v;
    g_playthrough_state.unk14 = v;
    g_playthrough_state.unk15 = v;
    g_playthrough_state.unk16 = v;
    g_playthrough_state.unk17 = v;
    g_playthrough_state.unk19 = v;
    M2C_FIELD(arg0, u8*, 0) |= 8;
    M2C_FIELD(arg0, s32*, 0x88) = M2C_FIELD(p, s32*, 0x68);
    M2C_FIELD(p, s32*, 0x68) = 0;
    M2C_FIELD(p, s8*, 5) = 2;
    refresh_weapon_state(p);
    func_8003CDF0(p);
    player_clear_flash(p);
    player_load_weapon_palette(p);
    func_8002B6B0();
    M2C_FIELD(arg0, s16*, 0x7C) = 0;
    M2C_FIELD(arg0, s16*, 0x82) = M2C_FIELD(arg0, s16*, 0x80) =
        M2C_FIELD(p, s16*, 0xA);
    M2C_FIELD(arg0, u8*, 6) += 1;
}
#undef func_800EE8C4
#undef background_objects

// clang-format off
#define func_800EE9C4 func_800EEAC0
#define D_800F782C D_800F6E80
#include "../shared/rock_03/func_800EE9C4.c"
#undef func_800EE9C4
#undef D_800F782C

#define func_800EEDB8 func_800EEEB4
#define D_80097420 D_80097420
#define D_800F782C D_800F6E80
#include "../shared/rock_03/func_800EEDB8.c"
#undef func_800EEDB8
#undef D_80097420
#undef D_800F782C
// clang-format on

#define func_800EA1D8 func_800EEFC0
#define D_800FAA64 D_800F6E4C
#include "../shared/d1000/func_800EA1D8.c"
#undef func_800EA1D8
#undef D_800FAA64

// clang-format off
#define func_800EEF10 func_800EF00C
#define D_800F7808 D_800F6E5C
#include "../shared/commander_yammark/func_800EEF10.c"
#undef func_800EEF10
#undef D_800F7808
// clang-format on

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */
s32 func_8002CA54();  /* extern */

void func_800EF088(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 4) == 2) {
        despawn_object();
        return;
    }
    func_8002CA54();
}

#define func_800EEFCC func_800EF0C8
#define g_Player g_Player
#include "common.h"
#include "mmx6/x4.h"

s32 func_8002D654(s8*, u8*);
#define M2C_UNK s32
extern struct X4_PlayerObj g_Player;

#define F8(p, o) (*(s8*)((u8*)(p) + (o)))
#define FU16(p, o) (*(u16*)((u8*)(p) + (o)))

void func_800EF0C8(s8* arg0) {
    u8* p = (u8*)&g_Player;
    u16 v;
    u16 w;

    if (func_8002D654(arg0, p) != 0) {
        if (arg0[2] == 2) {
            v = FU16(p, 0xA);
            FU16(arg0, 0x7C) = 0;
            arg0[5] = 3;
            arg0[6] = 0;
            FU16(arg0, 0x84) = v;
            return;
        }
        w = FU16(p, 0xA);
        arg0[5] = 2;
        arg0[6] = 0;
        FU16(arg0, 0x84) = w;
    }
}
#undef func_800EEFCC
#undef g_Player

#include "common.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 D_800970AA;

void func_800EF140(void* arg0) {
    if ((D_800CCEF6 == 0) && (D_800970AA >= M2C_FIELD(arg0, s16*, 0xA))) {
        M2C_FIELD(arg0, u16*, 0x84) = (u16)D_800970AA;
        M2C_FIELD(arg0, s16*, 0x7C) = 0x5A;
        M2C_FIELD(arg0, s8*, 5) = 3;
        M2C_FIELD(arg0, s8*, 6) = 0;
    }
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 D_800970AA;

void func_800EF18C(void* arg0) {
    if (D_800970AA >= M2C_FIELD(arg0, s16*, 0xA)) {
        M2C_FIELD(arg0, u16*, 0x84) = (u16)D_800970AA;
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, s8*, 5) = 3;
        M2C_FIELD(arg0, s8*, 6) = 0;
    }
}

#define func_8003744C func_800EF1C8
#define D_80073C1C D_800F6E74
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_8003744C func_800EF204
#define D_80073C1C D_800F6F10
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800EF144 func_800EF240
#include "../shared/commander_yammark/func_800EF144.c"
#undef func_800EF144

#define func_800EF1E8 func_800EF2E4
#include "../shared/commander_yammark/func_800EF1E8.c"
#undef func_800EF1E8

#define func_800EF27C func_800EF378
#define D_80097420 D_80097420
#include "../shared/commander_yammark/func_800EF27C.c"
#undef func_800EF27C
#undef D_80097420

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EF3E0(void) {
    ZeroObjectState();
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"
#include "mmx6/rock_24.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define F(type, off) M2C_FIELD(arg0, type*, off)

void set_boss_level();
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
extern s32 D_8007573C[];
extern struct X4_EngineObj g_playthrough_state;
extern u8 D_800E98B8[];
extern s32 D_800F6F2C;
extern s32 D_800F6F30[];
extern s32 D_800F74A0;
extern s32 D_800F77E4;
extern M2C_UNK D_800F77EC;
extern s16 D_800F77F8;
extern s16 D_800F7804;
extern s8 D_800F7806;

void func_800EF400(void* arg0) {
    u8 tbl[4];
    u8 bg;

    __builtin_memcpy(tbl, D_800E98B8, 4);
    F(void*, 0x30) = &D_800F74A0;
    bg = D_800970B4;
    {
        // !FAKE: depin: dropping it breaks the match (64/100)
        register s32 c5 asm("$2") = 5;
        F(u8, 0x16) = c5;
    }
    {
        // !FAKE: depin: dropping it breaks the match (62/100)
        register void* a50 asm("$2") = &D_800F6F2C;
        // !FAKE: depin: dropping it breaks the match (89/100)
        register void* a54 asm("$3") = D_800F6F30;
        F(void*, 0x50) = a50;
        {
            // !FAKE: depin: dropping it breaks the match (85/100)
            register void* a58 asm("$2") = D_8007573C;
            F(void*, 0x58) = a58;
        }
        F(void*, 0x54) = a54;
    }
    {
        // !FAKE: depin: dropping it breaks the match (87/100)
        register s32 cA asm("$2") = 0xD80;
        F(s16, 0xA) = cA;
    }
    F(u8, 0x60) = 6;
    F(u8, 0x15) = 0;
    F(u8, 0x67) = 0;
    F(u8, 0x3) = 0;
    F(s32, 0x68) = 0;
    F(u8, 0x62) = 0;
    F(u8, 0x61) = 0;
    {
        // !FAKE: depin: dropping it breaks the match (81/100)
        register s32 cE asm("$3") = 0x390;
        F(s16, 0xE) = cE;
    }
    F(s32, 0x20) = 0;
    F(s32, 0x24) = 0;
    F(s32, 0x28) = 0;
    F(s32, 0x2C) = 0;
    F(u8, 0x5C) = 0;
    F(u8, 0x14) = bg;
    g_playthrough_state.unk25 = 0;
    M2C_FIELD(&g_playthrough_state, void**, 0x20) = arg0;
    M2C_FIELD(&g_playthrough_state, u8*, 0x8C) = 0x30;
    set_boss_level();
    M2C_FIELD(&g_playthrough_state, u8*, 0x8C) +=
        tbl[M2C_FIELD(&g_playthrough_state, u8*, 0x8F)];
    F(u8, 0x87) = 0;
    F(u8, 0x86) = 0;
    F(u8, 0x84) = 0;
    func_8003D308(0x14, 0x40);
    D_800F77D8 = 0;
    D_800F77DC = 0;
    D_800F7800 = arg0;
    D_800F77E4 = 0;
    D_800F77E8 = 0;
    D_800F77EC = 0;
    D_800F77F0 = 0;
    D_800F77F4 = 0;
    D_800F7804 = 0;
    D_800F7806 = 0;
    D_800F77F8 = 0;
    F(u8, 0x5) = 2;
    F(u8, 0x4)++;
}
#if VERSION < VER_US
/* JP: func_800EF590 is asm via config/jp/rock_24.yaml; tail in src/rock_24/E9860_jp_tail.c (T6.c2, C0637) */
#else

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_800EF590 (*(s32**)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
s32 func_80030ECC();
#define func_80030ECC (*(M2C_UNK(*)(void*)) & func_80030ECC)
s32 check_enemy_hits(void*);
extern s32 D_8007573C[];
extern struct X4_PlayerObj g_Player;
#define g_Player (*(struct X4_PlayerObj*)&g_Player)
extern struct X4_EngineObj g_playthrough_state;
extern void (*D_800F75FC[])(void*);
extern s16 D_800F7804;
extern s8 D_800F7806;
extern u16 D_800F7808;

#define F(type, off) M2C_FIELD(self, type*, off)

void func_800EF590(void* self) {
    s8 hp;
    u8 t;
    s32 r;

    D_800F7804 = 0;
    hp = F(s8, 0x5C);
    r = check_enemy_hits(self);
    D_800F7806 = 0;
    if (r > 0) {
        D_800F7806 = hp - F(u8, 0x5C);
        F(s8, 0x5C) = hp;
    }
    if (D_800F77DC != 0) {
        if (F(s8, 0x5) != 8) {
            if ((F(s8, 0x5C) -= 4) <= 0) {
                F(u16, 0x40) = 0x140;
                F(s16, 0x42) =
                    ((func_8002A47C(F(s8, 1)) * 4 + 0x20) % 16) |
                    (((func_8002A47C(F(s8, 1)) + 8) / 4 + 0x1E0) << 6);
                F(u8*, 0x3C) = (u8*)SPAD20_800EF590 +
                               SPAD20_800EF590[func_8002A47C(F(s8, 1))];
                set_animation(self, 7);
                F(s8, 0x4) = 2;
                F(s8, 0x5C) = 0;
                F(s32, 0x20) = 0;
                F(s32, 0x24) = 0;
                F(s32, 0x28) = 0;
                F(s32, 0x2C) = 0;
                F(s8, 0x5) = 0;
                F(s8, 0x6) = 0;
                F(u16, 0x42) &= 0x7FFF;
                {
                    // !FAKE: depin: dropping it breaks the match (159/164)
                    register s32 one asm("$3") = 1;
                    D_800F77D8 = one;
                    g_Player.spike_immune = one;
                }
                g_Player.terrain_box = 0;
                func_8002CCB0(self, 0x30, 0x40);
                return;
            }
            F(s8, 0x5) = 8;
            F(s8, 0x6) = 0;
        }
    } else if (F(s8, 0x5) != 8) {
        func_80030ECC(self);
    }
    t = F(u8, 0x84);
    if (t != 0) {
        F(u8, 0x84) = t + 0xFF;
        if (t & 2) {
            F(u16, 0x42) |= 0x8000;
        } else {
            F(u16, 0x42) &= 0x7FFF;
        }
        if (F(u8, 0x84) == 0) {
            F(s32*, 0x58) = D_8007573C;
            F(u16, 0x42) &= 0x7FFF;
        }
    }
    if (D_800F77E8 & (s16)D_800F7808++ & 1) {
        g_playthrough_state.unk10 = 1;
        g_playthrough_state.unk11 = 1;
        g_playthrough_state.unk13 = 1;
    } else {
        g_playthrough_state.unk10 = 0;
        g_playthrough_state.unk11 = 0;
        g_playthrough_state.unk13 = 0;
    }
    D_800F75FC[F(s8, 0x5)](self);
}

#undef F
#undef g_Player
#undef func_80030ECC
#undef SPAD20_800EF590
#endif
#endif
#if !(VERSION < VER_US) || defined(UNIT_E9860_JP_TAIL)

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define S8(o) M2C_FIELD(arg0, s8*, o)
#define U8(o) M2C_FIELD(arg0, u8*, o)
#define U16(o) M2C_FIELD(arg0, u16*, o)
#define S16(o) M2C_FIELD(arg0, s16*, o)
#define S32(o) M2C_FIELD(arg0, s32*, o)
#define PTR(o) M2C_FIELD(arg0, void**, o)
#define SCRATCH_PTR (*(u8**)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
extern s16 D_800970AA;

void func_800EF820(void* arg0) {
    s32 x;
    s32 y;
    s32 t;
    u8* p;

    if (D_800CCEDF == 0) {
        if (--S16(0x7C) == 0) {
            func_8003D308(0x14, 0x40);
        }
        if (*(s8*)PTR(0x80) == 0) {
            S32(0x24) = 0xFFFF0000;
            {
                s32 g = D_800970AA;
                if (S16(0xA) < g) {
                    U8(0x15) = 0x40;
                } else {
                    U8(0x15) = 0;
                }
            }
            S16(0x40) = 0x140;
            x = func_8002A47C(S8(1));
            y = func_8002A47C(S8(1));
            x *= 4;
            S16(0x42) = ((x + 0x20) % 16) | (((y + 8) / 4 + 0x1E0) << 6);
            t = func_8002A47C(S8(1));
            p = SCRATCH_PTR;
            t = *(s32*)(p + t * 4);
            PTR(0x3C) = p + t;
            ((void (*)(void*, s32, s32))set_animation)(arg0, 0, t);
            U8(6)++;
        }
    }
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define S8(o) M2C_FIELD(arg0, s8*, o)
#define U8(o) M2C_FIELD(arg0, u8*, o)
#define U16(o) M2C_FIELD(arg0, u16*, o)
#define S16(o) M2C_FIELD(arg0, s16*, o)
#define S32(o) M2C_FIELD(arg0, s32*, o)
#define PTR(o) M2C_FIELD(arg0, void**, o)
#define SCRATCH_PTR (*(u8**)0x1F800020)

s32 set_animation();
void animate_object();
s32 func_8002A47C(s32);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();

void func_800EF95C(void* arg0) {
    s32 x;
    s32 y;
    s32 t;
    u8* p;

    if (S16(0xE) >= 0x458) {
        S32(0x68) = 0;
        S16(0x40) = 0x140;
        x = func_8002A47C(S8(1));
        y = func_8002A47C(S8(1));
        x *= 4;
        S16(0x42) = ((x + 0x20) % 16) | (((y + 8) / 4 + 0x1E0) << 6);
        t = func_8002A47C(S8(1));
        p = SCRATCH_PTR;
        {
            // !FAKE: depin: dropping it breaks the match (42/63)
            register s32 u asm("$6") = *(s32*)(p + t * 4);
            PTR(0x3C) = p + u;
            ((void (*)(void*, s32, s32))set_animation)(arg0, 1, u);
        }
        S32(0x24) = 0;
        U8(6)++;
    }
    animate_object(arg0);
    apply_object_motion(arg0);
    func_8002CCB0(arg0, 0x30, 0x40);
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_800EFA58 (*(s32**)0x1F800020)

s32 set_animation();
void animate_object();
s32 func_8002A47C(s32);
s32 func_8002B2F8(s32);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
extern s16 D_80090D5C;
extern s16 D_80097430;
extern s16 D_800CF854;

void func_800EFA58(void* arg0) {
    s32 c;

    if ((s16)--M2C_FIELD(arg0, u16*, 0x7C) == -1) {
        M2C_FIELD(arg0, u16*, 0x7C) = 2;
        c = (u16)D_800CF854 - 1;
        D_800CF854 = c;
        D_80097430 -= 0x20;
        D_80090D5C -= 0x400;
        D_800C4560 |= 1;
        if ((u16)c == 0) {
            func_8002B2F8(0);
            M2C_FIELD(arg0, s16*, 0x40) = 0x140;
            M2C_FIELD(arg0, s16*, 0x42) =
                ((func_8002A47C(M2C_FIELD(arg0, s8*, 1)) * 4 + 0x20) % 16) |
                (((func_8002A47C(M2C_FIELD(arg0, s8*, 1)) + 8) / 4 + 0x1E0)
                 << 6);
            M2C_FIELD(arg0, u8**, 0x3C) =
                (u8*)SPAD20_800EFA58 +
                SPAD20_800EFA58[func_8002A47C(M2C_FIELD(arg0, s8*, 1))];
            set_animation(arg0, 2);
            {
                // !FAKE: depin: dropping it breaks the match (84/87)
                register s32 n asm("$2") = M2C_FIELD(arg0, u8*, 6) + 1;
                M2C_FIELD(arg0, u8*, 6) = n;
            }
        }
    }
    animate_object(arg0);
    apply_object_motion(arg0);
    func_8002CCB0(arg0, 0x30, 0x40);
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_800EFBB4 (*(s32**)0x1F800020)

s32 play_sound();
s32 set_animation();
void animate_object();
s32 func_8002A47C(s32);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
M2C_UNK func_80040488(M2C_UNK);

void func_800EFBB4(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        play_sound(2, 0x89, (s32)arg0);
    }
    if (M2C_FIELD(arg0, s8*, 0x46) == 0) {
        M2C_FIELD(arg0, s16*, 0x40) = 0x140;
        M2C_FIELD(arg0, s16*, 0x42) =
            ((func_8002A47C(M2C_FIELD(arg0, s8*, 1)) * 4 + 0x20) % 16) |
            (((func_8002A47C(M2C_FIELD(arg0, s8*, 1)) + 8) / 4 + 0x1E0) << 6);
        M2C_FIELD(arg0, u8**, 0x3C) =
            (u8*)SPAD20_800EFBB4 +
            SPAD20_800EFBB4[func_8002A47C(M2C_FIELD(arg0, s8*, 1))];
        set_animation(arg0, 3);
        func_80040488(0);
        D_800CCEF4 = 1;
        {
            s32 n = M2C_FIELD(arg0, u8*, 6) + 1;
            M2C_FIELD(arg0, u8*, 6) = n;
        }
    }
    animate_object(arg0);
    apply_object_motion(arg0);
    func_8002CCB0(arg0, 0x30, 0x40);
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_8002A47C(s32);
s32 set_animation();
extern s16 D_800970AA;

#define SPAD20 (*(s32**)0x1F800020)
#define F_S8(o) M2C_FIELD(self, s8*, (o))
#define F_U8(o) M2C_FIELD(self, u8*, (o))
#define F_S16(o) M2C_FIELD(self, s16*, (o))
#define F_PTR(o) M2C_FIELD(self, void**, (o))

void func_800EFCDC(void* self) {
    s32 a;
    s32 b;
    s32 g;

    g = D_800970AA;
    if (F_S16(0xA) < g) {
        F_U8(0x15) = 0x40;
    } else {
        F_U8(0x15) = 0;
    }
    F_S16(0x40) = 0x140;
    a = func_8002A47C(F_S8(0x1));
    b = func_8002A47C(F_S8(0x1));
    F_S16(0x42) = ((a * 4 + 0x20) % 16) | ((((b + 8) / 4) + 0x1E0) << 6);
    F_PTR(0x3C) = (u8*)SPAD20 + SPAD20[func_8002A47C(F_S8(0x1))];
    ((void (*)(void*, s32))set_animation)(self, 3);
    F_S16(0x7C) = 0;
    F_U8(0x6)++;
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"

void animate_object();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 random_byte();
extern struct X4_EngineObj g_playthrough_state;
extern u8 D_800E98BC[];
extern s32 D_800F77E4;
extern M2C_UNK D_800F77EC;

#define ENG ((u8*)&g_playthrough_state)

void func_800EFDCC(u8* arg0) {
    u8 sp10[4];
    u32 r;
    u8 idx;
    s32 t;
    u8* eng;
    u8* eng2;

    __builtin_memcpy(sp10, D_800E98BC, 4);
    r = random_byte() & 0xF;
    eng = (u8*)&g_playthrough_state;
    arg0[0x87] = 0;
    if (D_800F77EC < sp10[eng[0x8F]] && D_800F77F0 == 0 && D_800F77F4 == 0) {
        if (((s8)eng[0x8C] / 2) < (s8)arg0[0x5C]) {
            if (r < 8) {
                // !FAKE: goto keeps retail block order of the shared state arms (C0173); nested if/else reorders blocks
                goto zero;
            }
            arg0[0x86] = 1;
        } else if (r < 5) {
        zero:
            arg0[0x86] = 0;
        } else {
            if (r >= 10) {
                arg0[0x86] = 2;
            } else {
                arg0[0x86] = 1;
            }
        }
        D_800F77E4 = 0;
    } else if (eng2 = (u8*)&g_playthrough_state,
               ((s8)eng2[0x8C] / 2) < (s8)arg0[0x5C]) {
        if (D_800F77E4 < 4) {
            // !FAKE: goto keeps retail block order of the shared state arms (C0173); nested if/else reorders blocks
            goto three;
        }
        // !FAKE: goto keeps retail block order of the shared state arms (C0173); nested if/else reorders blocks
        goto four;
    } else if (D_800F77E4 < 3) {
    three:
        arg0[0x86] = 3;
    } else {
    four:
        arg0[0x86] = 4;
        D_800F77E4 = 0;
    }
    idx = arg0[0x87]++;
    t = D_800F7528[idx + arg0[0x86] * 6];
    arg0[6] = 0;
    arg0[5] = t;
    animate_object(arg0);
    apply_object_motion(arg0);
    func_8002CCB0(arg0, 0x30, 0x40);
}

#undef ENG

#include "common.h"
#define M2C_UNK s32

#define F(expr, type, offset) (*(type*)((u8*)(expr) + (offset)))
#define SPAD_20 (*(u8**)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
extern s16 D_800970AA;

void func_800EFFA4(void* self) {
    // !FAKE: first result scaled in place in its callee-saved register
    register s32 a asm("$16");
    s32 b;
    u8* base;
    s32 g;
    s32 c;

    g = D_800970AA;
    if (F(self, s16, 0xA) < g) {
        F(self, u8, 0x15) = 0x40;
    } else {
        F(self, u8, 0x15) = 0;
    }
    F(self, s16, 0x40) = 0x140;
    a = func_8002A47C(F(self, s8, 0x1));
    b = func_8002A47C(F(self, s8, 0x1));
    c = a * 4;
    F(self, s16, 0x42) = ((c + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
    a = func_8002A47C(F(self, s8, 0x1));
    base = SPAD_20;
    F(self, u8*, 0x3C) = base + *(s32*)(base + a * 4);
    set_animation(self, 3);
    {
        // !FAKE: byte counter read into the first return register
        register s32 t asm("$2") = F(self, u8, 0x6);
        F(self, s16, 0x7C) = 0x5A;
        F(self, u8, 0x6) = t + 1;
    }
}

#undef SPAD_20
#undef F

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32*)0x1F800020)

s32 play_sound();
s32 set_animation();
s32 func_8002A47C(s32);
s32 random_byte();
extern struct X4_PlayerObj g_Player;
#define g_Player (*(struct X4_PlayerObj*)&g_Player)
extern struct X4_EngineObj g_playthrough_state;
extern u8 D_800E98C0[];

// str 0x800E98C0 sha1=1319e42db8e4d96764593c2726f8a8f863f48283 = "printable byte run: data, not text"
void func_800F0098(void* arg0) {
    u8 tbl[4];
    s32 r;
    s32 a;
    s32 b;
    s16 angle;
    u16 px;
    u16 py;

    __builtin_memcpy(tbl, D_800E98C0, 4);
    if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        r = random_byte() & 0xF;
        if (r < 3) {
            ((void (*)(s32, s32, s32))play_sound)(2, 0x22, (s32)arg0);
        } else if (r < 6) {
            ((void (*)(s32, s32, s32))play_sound)(2, 0x23, (s32)arg0);
        }
        if (g_Player.x_pos.i.hi > M2C_FIELD(arg0, s16*, 0xA)) {
            M2C_FIELD(arg0, u8*, 0x15) = 0x40;
        } else {
            M2C_FIELD(arg0, u8*, 0x15) = 0;
        }
        M2C_FIELD(arg0, u16*, 0x40) = 0x140;
        a = func_8002A47C(M2C_FIELD(arg0, s8*, 1));
        b = func_8002A47C(M2C_FIELD(arg0, s8*, 1));
        M2C_FIELD(arg0, u16*, 0x42) =
            ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
        M2C_FIELD(arg0, s32*, 0x3C) =
            SPAD20 +
            *(s32*)(func_8002A47C(M2C_FIELD(arg0, s8*, 1)) * 4 + SPAD20);
        ((void (*)(void*, s32))set_animation)(arg0, 3);
        M2C_FIELD(arg0, u16*, 0x88) = px = g_Player.x_pos.i.hi;
        M2C_FIELD(arg0, u16*, 0x8A) = py = g_Player.y_pos.i.hi;
        angle = ratan2((s16)py - M2C_FIELD(arg0, s16*, 0xE),
                       (s16)px - M2C_FIELD(arg0, s16*, 0xA));
        {
            u8* e;
            s32 c;
            c = rcos(angle);
            e = (u8*)&g_playthrough_state;
            M2C_FIELD(arg0, s32*, 0x20) = c * tbl[e[0x8F]];
            M2C_FIELD(arg0, s32*, 0x24) = -rsin(angle) * tbl[e[0x8F]];
        }
        M2C_FIELD(arg0, u8*, 6)++;
    }
}
#undef g_Player

#include "common.h"
#include "mmx6/rock_24.h"

extern s32 D_800F77E4;

void func_800F02AC(void* arg0) {
    s32 v;
    s32 c;
    u8 i;
    s32 t;
    s32 m;

    v = *(s32*)((u8*)arg0 + 0x20);
    if (v < 0) {
        {
            // !FAKE: depin: dropping it breaks the match (61/68)
            register s32 x asm("$2") = *(s16*)((u8*)arg0 + 0xA);
            c = x < *(s16*)((u8*)arg0 + 0x88);
        }
        // !FAKE: goto shares the clamp tail between the sign arms; a copied tail moved bytes
        goto block_4;
    }
    if (v > 0) {
        c = *(s16*)((u8*)arg0 + 0xA) > *(s16*)((u8*)arg0 + 0x88);
    block_4:
        m = *(u16*)((u8*)arg0 + 0x88);
        if (c != 0) {
            *(s16*)((u8*)arg0 + 0xA) = m;
            *(s32*)((u8*)arg0 + 0x20) = 0;
        }
    }
    v = *(s32*)((u8*)arg0 + 0x24);
    if (v < 0) {
        c = *(s16*)((u8*)arg0 + 0xE) > *(s16*)((u8*)arg0 + 0x8A);
        // !FAKE: goto shares the clamp tail between the sign arms; a copied tail moved bytes
        goto block_10;
    }
    if (v > 0) {
        {
            // !FAKE: depin: dropping it breaks the match (61/68)
            register s32 x asm("$2") = *(s16*)((u8*)arg0 + 0xE);
            c = x < *(s16*)((u8*)arg0 + 0x8A);
        }
    block_10:
        m = *(u16*)((u8*)arg0 + 0x8A);
        if (c != 0) {
            *(s16*)((u8*)arg0 + 0xE) = m;
            *(s32*)((u8*)arg0 + 0x24) = 0;
        }
    }
    if (*(s32*)((u8*)arg0 + 0x20) == 0 && *(s32*)((u8*)arg0 + 0x24) == 0) {
        D_800F77E4 += 1;
        i = (*((u8*)arg0 + 0x87))++;
        t = D_800F7528[i + *((u8*)arg0 + 0x86) * 6];
        *((u8*)arg0 + 6) = 0;
        *((u8*)arg0 + 5) = t;
    }
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_800F03BC (*(s32**)0x1F800020)

s32 play_sound();
s32 set_animation();
s32 func_8002A47C(s32);
s32 random_byte();
extern s16 D_800970AA;

#define F(type, off) M2C_FIELD(self, type*, off)

void func_800F03BC(void* self) {
    s32 t = D_800970AA;

    {
        // !FAKE: depin: dropping it breaks the match (63/68)
        register s32 f asm("$3") = F(s16, 0xA);
        if (f < t) {
            F(u8, 0x15) = 0x40;
        } else {
            F(u8, 0x15) = 0;
        }
    }
    if (!(random_byte(t) & 3)) {
        play_sound(2, 0x24, self);
    }
    F(u16, 0x40) = 0x140;
    F(s16, 0x42) = ((func_8002A47C(F(s8, 1)) * 4 + 0x20) % 16) |
                   (((func_8002A47C(F(s8, 1)) + 8) / 4 + 0x1E0) << 6);
    F(u8*, 0x3C) =
        (u8*)SPAD20_800F03BC + SPAD20_800F03BC[func_8002A47C(F(s8, 1))];
    ((void (*)(void*, s32))set_animation)(self, 6);
    F(s16, 0x7C) = 0;
    F(u8, 0x6)++;
}

#undef F
#undef SPAD20_800F03BC
#undef M2C_FIELD

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
void* func_8002C458();
s32 random_byte();
extern M2C_UNK D_800F77EC;

void func_800F04CC(void* arg0) {
    void* child;
    s16 t;

    if (M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        M2C_FIELD(arg0, s8*, 7) = random_byte() % 5;
        if ((M2C_FIELD(arg0, s8*, 7) == 3) && (D_800F77EC != 0)) {
            M2C_FIELD(arg0, s8*, 7) -= 1;
        }
        if ((M2C_FIELD(arg0, s8*, 7) == 4) && (D_800F77EC != 0)) {
            M2C_FIELD(arg0, s8*, 7) -= 3;
        }
        child = func_8002C458();
        if (child != 0) {
            u8 b0 = M2C_FIELD(arg0, u8*, 0);
            M2C_FIELD(child, u8*, 1) = 0x1A;
            M2C_FIELD(child, u8*, 0) = b0;
            b0 = M2C_FIELD(arg0, u8*, 7);
            M2C_FIELD(child, void**, 0x7C) = arg0;
            M2C_FIELD(child, u8*, 2) = b0 + 0x1E;
        }
    }
    t = ++M2C_FIELD(arg0, s16*, 0x7C);
    if (t == 22) {
        child = func_8002C458();
        if (child != 0) {
            u8 b0 = M2C_FIELD(arg0, u8*, 0);
            M2C_FIELD(child, u8*, 1) = 0x1A;
            M2C_FIELD(child, u8*, 0) = b0;
            b0 = M2C_FIELD(arg0, u8*, 7);
            M2C_FIELD(child, void**, 0x7C) = arg0;
            M2C_FIELD(child, u8*, 2) = b0;
            play_sound(2, 0x8A, (s32)arg0);
        }
    } else if (t == 50) {
        u8 i = M2C_FIELD(arg0, u8*, 0x87)++;
        u8 v = D_800F7528[i + M2C_FIELD(arg0, u8*, 0x86) * 6];
        M2C_FIELD(arg0, u8*, 6) = 0;
        M2C_FIELD(arg0, u8*, 5) = v;
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32*)0x1F800020)

s32 play_sound();
s32 set_animation();
s32 func_8002A47C(s32);
s32 random_byte();
extern s16 D_800970AA;

void func_800F0654(void* arg0) {
    s32 a;
    s32 b;

    if (D_800970AA > M2C_FIELD(arg0, s16*, 0xA)) {
        M2C_FIELD(arg0, u8*, 0x15) = 0x40;
    } else {
        M2C_FIELD(arg0, u8*, 0x15) = 0;
    }
    if (random_byte() & 1) {
        play_sound(2, 0x25, arg0);
    } else {
        play_sound(2, 0x26, arg0);
    }
    M2C_FIELD(arg0, u16*, 0x40) = 0x140;
    a = func_8002A47C(M2C_FIELD(arg0, s8*, 1));
    b = func_8002A47C(M2C_FIELD(arg0, s8*, 1));
    M2C_FIELD(arg0, u16*, 0x42) =
        ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
    M2C_FIELD(arg0, s32*, 0x3C) =
        SPAD20 + *(s32*)(func_8002A47C(M2C_FIELD(arg0, s8*, 1)) * 4 + SPAD20);
    ((void (*)(void*, s32))set_animation)(arg0, 4);
    M2C_FIELD(arg0, s16*, 0x7C) = 0;
    M2C_FIELD(arg0, u8*, 6)++;
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_800F0778 (*(s32**)0x1F800020)

s32 play_sound();
s32 set_animation();
s32 func_8002A47C(s32);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
extern M2C_UNK D_8007433C;

#define F(type, off) M2C_FIELD(self, type*, off)

void func_800F0778(void* self) {
    play_sound(2, 0x21, self);
    F(s16, 0x40) = 0x140;
    F(s16, 0x42) = ((func_8002A47C(F(s8, 1)) * 4 + 0x20) % 16) |
                   (((func_8002A47C(F(s8, 1)) + 8) / 4 + 0x1E0) << 6);
    F(u8*, 0x3C) =
        (u8*)SPAD20_800F0778 + SPAD20_800F0778[func_8002A47C(F(s8, 1))];
    set_animation(self, 7);
    F(void*, 0x58) = &D_8007433C;
    F(s32, 0x20) = 0;
    F(s32, 0x24) = 0;
    F(s32, 0x28) = 0;
    F(s32, 0x2C) = 0;
    F(s16, 0x7C) = 0;
    F(u8, 6)++;
    func_8002CCB0(self, 0x30, 0x40);
    apply_object_motion(self);
}

#undef F

// clang-format off
#if VERSION < VER_US
#include "../shared/rock_24/func_800F5120.c"
#endif
#include "../shared/rock_24/func_800F0884.c"
// clang-format on
#endif
