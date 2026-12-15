#include "common.h"
#include "mmx6/rock_11.h"

// clang-format off
#define func_800EE5CC func_800F4EFC
#define D_800F77B0 D_800FCC34
#define D_800F77B4 D_800FCC38
#define D_800F77B8 D_800FCC3C
#define D_800F77EC D_800FCC70
#include "../shared/rock_03/func_800EE5CC.c"
#undef func_800EE5CC
#undef D_800F77B0
#undef D_800F77B4
#undef D_800F77B8
#undef D_800F77EC
// clang-format on

#define func_800EE70C func_800F503C
#define g_Player g_Player
#include "../shared/commander_yammark/func_800EE70C.c"
#undef func_800EE70C
#undef g_Player

#define func_800EE800 func_800F5130
#define D_80097420 D_80097420
#include "common.h"
#include "mmx6/x4.h"

extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];
extern struct X4_EngineObj g_playthrough_state;

#define FU16(p, o) (*(u16*)((u8*)(p) + (o)))

void func_800F5130(u8* arg0) {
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
#undef func_800EE800
#undef D_80097420

#define func_800EE8C4 func_800F51F4
#define background_objects background_objects
#include "../shared/commander_yammark/func_800EE8C4.c"
#undef func_800EE8C4
#undef background_objects

// clang-format off
#define func_800EE9C4 func_800F52F4
#define D_80097420 D_80097420
#define D_800F782C D_800FCCB0
#include "../shared/rock_03/func_800EE9C4.c"
#undef func_800EE9C4
#undef D_80097420
#undef D_800F782C

#define func_800EEDB8 func_800F56E8
#define D_80097420 D_80097420
#define D_800F782C D_800FCCB0
#include "../shared/rock_03/func_800EEDB8.c"
#undef func_800EEDB8
#undef D_80097420
#undef D_800F782C
// clang-format on

#define func_800EA1D8 func_800F57F4
#define D_800FAA64 D_800FCC7C
#include "../shared/d1000/func_800EA1D8.c"
#undef func_800EA1D8
#undef D_800FAA64

#define func_800EEF10 func_800F5840
#define D_800F7808 D_800FCC8C
#include "../shared/commander_yammark/func_800EEF10.c"
#undef func_800EEF10
#undef D_800F7808

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */
s32 func_8002CA54();  /* extern */

void func_800F58BC(struct ObjectHeader* arg0) {
    if (arg0->state == 2) {
        ((M2C_UNK(*)())despawn_object)();
        return;
    }
    func_8002CA54();
}

#define func_800EEFCC func_800F58FC
#define g_Player g_Player
#include "../shared/commander_yammark/func_800EEFCC.c"
#undef func_800EEFCC
#undef g_Player

#include "common.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 D_800970AA;

void func_800F5974(void* arg0) {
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

void func_800F59C0(void* arg0) {
    if (D_800970AA >= M2C_FIELD(arg0, s16*, 0xA)) {
        M2C_FIELD(arg0, u16*, 0x84) = (u16)D_800970AA;
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, s8*, 5) = 3;
        M2C_FIELD(arg0, s8*, 6) = 0;
    }
}

#define func_8003744C func_800F59FC
#define D_80073C1C D_800FCCA4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_8003744C func_800F5A38
#define D_80073C1C D_800FCD40
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800EF144 func_800F5A74
#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800139F4(M2C_UNK);
extern s16 D_800970AA;

void func_800F5A74(void* arg0) {
    s32 temp_a0;
    s32 temp_a1;

    M2C_FIELD(arg0, u16*, 0x7C) = M2C_FIELD(arg0, u16*, 0x7C) + 1;
    temp_a1 = M2C_FIELD(arg0, u16*, 0x80) + 1;
    M2C_FIELD(arg0, u16*, 0x80) = temp_a1;
    temp_a0 = M2C_FIELD(arg0, u16*, 0x82) - 1;
    M2C_FIELD(arg0, u16*, 0x82) = temp_a0;
    if (!(D_80097420.frame_counter & 1)) {
        D_800970AA = temp_a1;
    } else {
        D_800970AA = temp_a0;
    }
    if (M2C_FIELD(arg0, s16*, 0x7C) >= 0x1D) {
        func_800139F4(8);
        D_800CCEDF = M2C_FIELD(arg0, u8*, 2) | 0x40;
        M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
    }
}
#undef func_800EF144

#define func_800EF1E8 func_800F5B18
#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800139F4(M2C_UNK);
extern s16 D_800970AA;

void func_800F5B18(void* arg0) {
    s32 temp_a0;
    s32 temp_a1;

    M2C_FIELD(arg0, u16*, 0x7C) = M2C_FIELD(arg0, u16*, 0x7C) + 1;
    temp_a1 = M2C_FIELD(arg0, u16*, 0x80) + 1;
    M2C_FIELD(arg0, u16*, 0x80) = temp_a1;
    temp_a0 = M2C_FIELD(arg0, u16*, 0x82) - 1;
    M2C_FIELD(arg0, u16*, 0x82) = temp_a0;
    if (!(D_80097420.frame_counter & 1)) {
        D_800970AA = temp_a1;
    } else {
        D_800970AA = temp_a0;
    }
    if (M2C_FIELD(arg0, s16*, 0x7C) >= 0x1D) {
        func_800139F4(8);
        M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
    }
}
#undef func_800EF1E8

#define func_800EF27C func_800F5BAC
#define D_80097420 D_80097420
#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#include "mmx6/x4.h"

extern s16 D_800970AA;

void func_800F5BAC(void* arg0) {
    s32 temp_a1;
    s32 temp_a2;

    temp_a2 = M2C_FIELD(arg0, u16*, 0x80) - 1;
    temp_a1 = M2C_FIELD(arg0, u16*, 0x82) + 1;
    M2C_FIELD(arg0, u16*, 0x80) = temp_a2;
    M2C_FIELD(arg0, u16*, 0x82) = temp_a1;
    if (!(D_80097420.frame_counter & 1)) {
        D_800970AA = temp_a2;
    } else {
        D_800970AA = temp_a1;
    }
    if (D_80097420.transition.active == 0) {
        M2C_FIELD(arg0, u16*, 0x7C) = 0;
        M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
    }
}
#undef func_800EF27C
#undef D_80097420

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F5C14(void) {
    ((M2C_UNK(*)())ZeroObjectState)();
}

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD9C_800F5C34 (*(s32**)0x1F80009C)

s32 set_animation();
extern u16 D_800CCEDC;
#define D_800CCEDC (*(s8*)&D_800CCEDC)
extern s32 D_800FCED8;
extern s32 D_800FD278;
extern u8 D_800FDA78[];
extern u16 D_800FDA7C;
extern u16 D_800FDA7E;
extern u32 D_800FDA84;

#define P(type, off) M2C_FIELD(arg0, type*, off)

void func_800F5C34(void* arg0) {
    s32 t;
    s32 b;

    if (D_800CCEDC == 0xC) {
        s32* sp = SPAD9C_800F5C34;
        s32 n = *sp;
        P(u16, 0x42) = 0x7948;
        P(u8*, 0x3C) = (u8*)sp + n;
    }
    P(u8, 0x5C) = 0;
    P(u8, 0x60) = 6;
    P(void*, 0x58) = &D_8007569C;
    P(u8, 0x61) = 0;
    P(u8, 0x3) = 0;
    b = D_800970B4;
    P(s32, 0x20) = 0;
    P(s32, 0x24) = 0;
    P(s32, 0x28) = 0;
    P(s32, 0x2C) = 0;
    P(u8, 0x67) = 0;
    P(void*, 0x30) = &D_800FD278;
    P(u8, 0x16) = 5;
    P(s32, 0x50) = 0;
    P(s32, 0x54) = 0;
    P(s32, 0x68) = 0;
    t = P(s8, 0x2) & 0xF0;
    P(u8, 0x14) = b;
    if (t == 0) {
        P(u16, 0x40) = 0x140;
        ((void (*)(void*, s32))set_animation)(arg0, 0);
        P(s8, 0x86) = -1;
        P(u8, 0x87) = 0;
        P(u8, 0x88) = 0;
        P(u8, 0x8A) = 0;
        P(u8, 0x8B) = 0;
        P(u8, 0x8C) = 0;
        P(u8, 0x8D) = 0;
        P(u8, 0x8E) = 0;
        P(void*, 0x68) = &D_800FCED8;
        if (!(P(u8, 0x2) & 0xF)) {
            P(u8, 0x15) = 0;
            D_800FDA78[0] = 0;
            D_800FDA78[1] = 0;
            D_800FDA78[2] = 0;
            D_800FDA7C = 0;
            D_800FDA7E = 0;
            D_800FDA84 = 0;
            P(u8, 0x4) = 1;
            P(u8, 0x5) = 2;
        } else {
            P(u8, 0x5C) = 0x10;
            P(u8, 0x4) = 2;
            P(u8, 0x5) = 3;
        }
    } else if (t == 0x10) {
        P(u8, 0x60) = 4;
        P(u8, 0x5C) = 5;
        P(u8, 0x16) = 5;
        P(u8, 0x4) = 4;
        P(u8, 0x5) = 0;
        P(u8, 0x0) |= 0x10;
    } else if (t == 0x20) {
        set_animation(arg0, 0x15);
        P(u8, 0x8A) = 0;
        P(u16, 0x88) = 0;
        P(u16, 0x86) = 0;
        P(u16, 0x84) = 0;
        P(u8, 0x5C) = 0x32;
        P(u8, 0x16) = 6;
        P(u8, 0x4) = 5;
        P(u8, 0x5) = 0;
    }
    P(u8, 0x6) = 0;
    P(u8, 0x7) = 0;
}
#undef D_800CCEDC
