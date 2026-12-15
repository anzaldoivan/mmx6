#define func_800484D8 func_800EE978
#define D_80077BA4 D_800F6310
#include "../shared/main/func_800484D8.c"
#undef func_800484D8
#undef D_80077BA4

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EE9C4(void) {
    ZeroObjectState();
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_EE9E4 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
s32 ZeroObjectState();
s32 random_byte();
extern u32* D_80095098;
extern struct X4_PlayerObj g_Player;
#define g_Player (*(struct X4_PlayerObj*)&g_Player)
extern s16 D_800970AA;
extern s32 D_800F6350;

#define START(self)                                                            \
    {                                                                          \
        M2C_FIELD(self, s16*, 0x7C) = (random_byte() % 3 + 1) * 100 + 200;     \
        M2C_FIELD(self, u8*, 5) = 1;                                           \
        M2C_FIELD(self, u8*, 3) = 0;                                           \
        flag = 1;                                                              \
    }

void func_800EE9E4(void* self) {
    s32 flag = 0;
    s32 a;
    s32 b;

    if (D_800CD30A != 7) {
        ZeroObjectState(self);
        return;
    }
    M2C_FIELD(self, u8*, 0) = 0x41;
    M2C_FIELD(self, u16*, 0x40) =
        D_80095098[func_8002A47C(M2C_FIELD(self, s8*, 1))] >> 7;
    a = func_8002A47C(M2C_FIELD(self, s8*, 1));
    b = func_8002A47C(M2C_FIELD(self, s8*, 1));
    M2C_FIELD(self, u16*, 0x42) =
        ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
    M2C_FIELD(self, s32*, 0x3C) =
        SPAD20_EE9E4 +
        ((s32*)SPAD20_EE9E4)[func_8002A47C(M2C_FIELD(self, s8*, 1))];
    switch (M2C_FIELD(self, s8*, 2)) {
    case 0:
        if ((u32)((u16)D_800970AA - 0x141) < 0x8BF) {
            START(self);
        }
        break;
    case 1:
        if ((u32)((u16)D_800970AA - 0xC81) < 0x3BF) {
            START(self);
        }
        break;
    case 2:
        if ((u32)((u16)D_800970AA - 0x4E1) < 0x17F) {
            START(self);
        }
        break;
    case 3:
        if ((u32)((u16)D_800970AA - 0x1361) < 0x92F) {
            START(self);
        }
        break;
    case 4:
        if ((u32)((u16)D_800970AA - 1) < 0x41F) {
            START(self);
        }
        break;
    case 5:
        if ((u32)((u16)g_Player.x_pos.i.hi - 0x141) < 0x71F &&
            g_Player.y_pos.i.hi < 0x430) {
            START(self);
        }
        break;
    case 10:
        ((void (*)(void*, s32))set_animation)(self, 0);
        flag = 1;
        M2C_FIELD(self, s16*, 0x7C) = 0x28;
        M2C_FIELD(self, s32*, 0x54) = 0;
        M2C_FIELD(self, s32*, 0x50) = 0;
        M2C_FIELD(self, u8*, 5) = 3;
        M2C_FIELD(self, u8*, 3) = flag;
        break;
    case 11:
        M2C_FIELD(self, s16*, 0x7C) = 0x28;
        ((void (*)(void*, s32))set_animation)(self, 2);
        flag = 1;
        M2C_FIELD(self, s32*, 0x54) = 0;
        M2C_FIELD(self, s32*, 0x50) = 0;
        M2C_FIELD(self, u8*, 5) = 3;
        M2C_FIELD(self, u8*, 3) = flag;
        break;
    }
    if (flag) {
        struct X4_PlayerObj* p = &g_Player;
        M2C_FIELD(self, u8*, 0x5C) = 4;
        M2C_FIELD(self, u8*, 0x61) = 0;
        M2C_FIELD(self, u8*, 0x14) = M2C_FIELD(p, u8*, 0x14);
        M2C_FIELD(self, void**, 0x30) = &D_800F6350;
        M2C_FIELD(self, u8*, 0x16) = 4;
        M2C_FIELD(self, s32*, 0x68) = 0;
        M2C_FIELD(self, u8*, 0x67) = 0;
        M2C_FIELD(self, void**, 0x58) = &D_8007497C;
        M2C_FIELD(self, u8*, 0x60) = 6;
        M2C_FIELD(self, u8*, 0x15) = (M2C_FIELD(self, s32*, 8) <= p->x_pos.val)
                                     << 6;
        M2C_FIELD(self, u8*, 4) = 1;
        M2C_FIELD(self, u8*, 6) = 0;
    }
}
#undef g_Player
#undef SPAD20_EE9E4

#include "../shared/rock_09/func_800EECCC.c"

// clang-format off
#define func_800EFC58 func_800EEF04
#define D_800F6D94 D_800F632C
#define D_800F6DA0 D_800F6338
#include "../shared/rock_04/func_800EFC58.c"
#undef func_800EFC58
#undef D_800F6D94
#undef D_800F6DA0

#define func_80050DFC func_800EF004
#define D_80078DD4 D_800F6360
#define func_8002CB50 func_8002F288
#include "../shared/main/func_80050DFC.c"
#undef func_80050DFC
#undef D_80078DD4
#undef func_8002CB50
// clang-format on

#define func_800EFDB4 func_800EF060
#define D_800F6DD8 D_800F6370
#include "../shared/rock_04/func_800EFDB4.c"
#undef func_800EFDB4
#undef D_800F6DD8

#define func_800EFE78 func_800EF124
#define D_80097420 D_80097420
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 ZeroObjectState();
#include "mmx6/state.h"

void func_800EF124(struct X4_BaseObj* self) {
    s32 a;
    s32 b;
    s32 c;

    a = *(u16*)((u8*)self + 0x80) + 1;
    b = *(u16*)((u8*)self + 0x82) - 1;
    *(u16*)((u8*)self + 0x80) = a;
    *(u16*)((u8*)self + 0x82) = b;
    if (!(D_80097420.frame_counter & 1)) {
        *(u16*)((u8*)self + 0xA) = a;
    } else {
        *(u16*)((u8*)self + 0xA) = b;
    }
    c = *(u16*)((u8*)self + 0x7C) - 1;
    *(u16*)((u8*)self + 0x7C) = c;
    if ((c << 16) == 0) {
        ZeroObjectState();
    }
}
#undef func_800EFE78
#undef D_80097420

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EF19C(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32

void move_object(); /* extern */

void func_800EF1BC(void) {
    ((M2C_UNK(*)())move_object)();
}

#define func_8003744C func_800EF1DC
#define D_80073C1C D_800F6380
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

// clang-format off
#define func_800EFF6C func_800EF218
#define D_800F6D9C D_800F6334
#define D_800F6D90 D_800F6328
#include "../shared/rock_04/func_800EFF6C.c"
#undef func_800EFF6C
#undef D_800F6D9C
#undef D_800F6D90
// clang-format on

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EF264(void* arg0) {
    M2C_FIELD(arg0, s8*, 3) = 1;
    M2C_FIELD(arg0, s16*, 0x7C) = 0x32;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

// clang-format off
#define func_800EE154 func_800EF284
#define D_800F7544 D_800F618C
#define D_800F75C4 D_800F620C
#define D_800F7644 D_800F628C
#define D_800F76C4 D_800F630C
#include "../shared/rock_03/func_800EE154.c"
#undef func_800EE154
#undef D_800F7544
#undef D_800F75C4
#undef D_800F7644
#undef D_800F76C4

#define func_800EE344 func_800EF474
#define D_800F7784 D_800F63CC
#include "../shared/rock_03/func_800EE344.c"
#undef func_800EE344
#undef D_800F7784
// clang-format on

#define func_80046C64 func_800EF69C
#define D_800762A0 D_800F63EC
#include "../shared/d1000/func_80046C64.c"
#undef func_80046C64
#undef D_800762A0

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EF6DC(void) {
    ZeroObjectState();
}

// clang-format off
#define func_800EE5CC func_800EF6FC
#define D_800F77B0 D_800F63F8
#define D_800F77B4 D_800F63FC
#define D_800F77B8 D_800F6400
#define D_800F77EC D_800F6434
#include "../shared/rock_03/func_800EE5CC.c"
#undef func_800EE5CC
#undef D_800F77B0
#undef D_800F77B4
#undef D_800F77B8
#undef D_800F77EC
// clang-format on

#define func_800EE70C func_800EF83C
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

void func_800EF83C(u8* arg0) {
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

#define func_800EE800 func_800EF930
#define D_80097420 D_80097420
#include "common.h"
#include "mmx6/x4.h"

extern struct X4_PlayerObj g_Player;
#define g_Player (*(struct X4_PlayerObj*)&g_Player)
extern struct X4_BackgroundObj background_objects[3];
extern struct X4_EngineObj g_playthrough_state;

#define FU16(p, o) (*(u16*)((u8*)(p) + (o)))

void func_800EF930(u8* arg0) {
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

#define func_800EE8C4 func_800EF9F4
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

void func_800EF9F4(void* arg0) {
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
#define func_800EE9C4 func_800EFAF4
#define D_80097420 D_80097420
#define D_800F782C D_800F6474
#include "../shared/rock_03/func_800EE9C4.c"
#undef func_800EE9C4
#undef D_80097420
#undef D_800F782C

#define func_800EEDB8 func_800EFEE8
#define D_80097420 D_80097420
#define D_800F782C D_800F6474
#include "../shared/rock_03/func_800EEDB8.c"
#undef func_800EEDB8
#undef D_80097420
#undef D_800F782C
// clang-format on

#define func_800EA1D8 func_800EFFF4
#define D_800FAA64 D_800F6440
#include "../shared/d1000/func_800EA1D8.c"
#undef func_800EA1D8
#undef D_800FAA64

// clang-format off
#define func_800EEF10 func_800F0040
#define D_800F7808 D_800F6450
#include "../shared/commander_yammark/func_800EEF10.c"
#undef func_800EEF10
#undef D_800F7808
// clang-format on

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */
s32 func_8002CA54();  /* extern */

void func_800F00BC(struct ObjectHeader* arg0) {
    if (arg0->state == 2) {
        ((M2C_UNK(*)())despawn_object)();
        return;
    }
    ((M2C_UNK(*)())func_8002CA54)();
}

#define func_800EEFCC func_800F00FC
#define g_Player g_Player
#include "common.h"
#include "mmx6/x4.h"

s32 func_8002D654(s8*, u8*);
extern struct X4_PlayerObj g_Player;

#define F8(p, o) (*(s8*)((u8*)(p) + (o)))
#define FU16(p, o) (*(u16*)((u8*)(p) + (o)))

void func_800F00FC(s8* arg0) {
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

void func_800F0174(void* arg0) {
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

void func_800F01C0(void* arg0) {
    if (D_800970AA >= M2C_FIELD(arg0, s16*, 0xA)) {
        M2C_FIELD(arg0, u16*, 0x84) = (u16)D_800970AA;
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, s8*, 5) = 3;
        M2C_FIELD(arg0, s8*, 6) = 0;
    }
}

#define func_8003744C func_800F01FC
#define D_80073C1C D_800F6468
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_8003744C func_800F0238
#define D_80073C1C D_800F6504
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800EF144 func_800F0274
#include "../shared/commander_yammark/func_800EF144.c"
#undef func_800EF144

#define func_800EF1E8 func_800F0318
#include "../shared/commander_yammark/func_800EF1E8.c"
#undef func_800EF1E8

#define func_800EF27C func_800F03AC
#define D_80097420 D_80097420
#include "../shared/commander_yammark/func_800EF27C.c"
#undef func_800EF27C
#undef D_80097420

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F0414(void) {
    ZeroObjectState();
}

#include "../shared/rock_09/func_800F0434.c"

// clang-format off
#define func_800FA2F0 func_800F06B4
#define D_800FA004 D_800E98C0
#define D_800FE830 D_800F6520
#define D_800FE838 D_800F6528
#define D_800FEBAC D_800F689C
#define D_800FEEB0 D_800F6BE4
#define D_800FEEB2 D_800F6BE6
#define D_800FEEB4 D_800F6BE8
#define D_800FEEB6 D_800F6BEA
#define D_800FEEB8 D_800F6BEC
#define D_800FEEBA D_800F6BEE
#define D_800FEEBC D_800F6BF0
#define D_800FEEBE D_800F6BF2
#define D_800FEEC0 D_800F6BF4
#define D_800FEEC4 D_800F6BF8
#define D_800FEEC8 D_800F6BFC
#define D_800FEED0 D_800F6C04
#define D_800FEED4 D_800F6C08
#define D_800FEED8 D_800F6C0C
#include "../shared/rock_38/func_800FA2F0.c"
#undef func_800FA2F0
#undef D_800FA004
#undef D_800FE830
#undef D_800FE838
#undef D_800FEBAC
#undef D_800FEEB0
#undef D_800FEEB2
#undef D_800FEEB4
#undef D_800FEEB6
#undef D_800FEEB8
#undef D_800FEEBA
#undef D_800FEEBC
#undef D_800FEEBE
#undef D_800FEEC0
#undef D_800FEEC4
#undef D_800FEEC8
#undef D_800FEED0
#undef D_800FEED4
#undef D_800FEED8

INCLUDE_ASM("rock_09/nonmatchings/E9860", func_800F0910);
// clang-format on

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
void animate_object();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
void func_800F0434(s8* self, u32 arg1);
extern s32 D_800F651C;
extern s16 D_800F6BEA;
extern s16 D_800F6BF0;

#define F(T, p, o) (*(T*)((u8*)(p) + (o)))

#include "../shared/rock_09/func_800F0C8C.c"

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#include "mmx6/x4.h"

void animate_object();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 random_byte();
extern struct X4_EngineObj g_playthrough_state;
extern u8 D_800F6924[];

#include "../shared/rock_09/func_800F0DB4.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 D_800F6BF2;
extern s16 D_800F6BF4;

#define POS M2C_FIELD(arg0, s16*, 0xA)

#define STEP(D)                                                                \
    {                                                                          \
        p = POS;                                                               \
        lim = D;                                                               \
        q = POS;                                                               \
        raw = D;                                                               \
        if (p < lim) {                                                         \
            POS = q + 3;                                                       \
            if (POS >= lim) {                                                  \
                POS = raw;                                                     \
                M2C_FIELD(arg0, s8*, 7) = 1;                                   \
            }                                                                  \
        } else {                                                               \
            POS = q - 3;                                                       \
            if (lim >= POS) {                                                  \
                POS = raw;                                                     \
                M2C_FIELD(arg0, s8*, 7) = 1;                                   \
            }                                                                  \
        }                                                                      \
    }

#include "../shared/rock_09/func_800F0ED8.c"

#include "../shared/rock_09/func_800F0F9C.c"

#include "common.h"
#include "mmx6/x4.h"

extern struct X4_PlayerObj g_Player;
extern s16 D_800F6BE8;

#include "../shared/rock_09/func_800F1064.c"
#undef g_Player

// clang-format off
INCLUDE_ASM("rock_09/nonmatchings/E9860", func_800F1144);

INCLUDE_ASM("rock_09/nonmatchings/E9860", func_800F1284);
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void* enemy_slot_alloc();
s32 ZeroObjectState();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
extern struct X4_EngineObj g_playthrough_state;
extern u32 D_800F6C0C;

#define SB(p, o) (*(s8*)((u8*)(p) + (o)))
#define UH(p, o) (*(u16*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

#include "../shared/rock_09/func_800F139C.c"

// clang-format off
#include "../shared/rock_09/func_800F14D4.c"

// clang-format on
