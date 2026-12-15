#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern struct X4_PlayerObj g_Player;
extern s32 D_800EF6F0;
extern s32 D_800EF6F4;
extern s32 D_800EF6F8;
extern s32 D_800EF9D0;

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

extern struct X4_PlayerObj g_Player;
extern s32 D_80075CDC;
extern s32 D_800EFB54;
extern s32 D_800EFAE0[];
extern s32 D_800EFAE8[];
extern s32 D_800EFAF0[];
s32 set_animation();
s32 random_byte();

#define FLD(p, type, off) (*(type*)((u8*)(p) + (off)))

void func_800EC8B0(void* arg0) {
    s16 v;

    FLD(arg0, u8, 0x5C) = 8;
    FLD(arg0, u8, 0x60) = 8;
    FLD(arg0, u8, 0x61) = 0;
    FLD(arg0, s32*, 0x58) = &D_80075CDC;
    FLD(arg0, u8, 0x14) = g_Player.bg_offset;
    FLD(arg0, s32, 0x18) = FLD(arg0, s32, 0x8);
    FLD(arg0, s32, 0x1C) = FLD(arg0, s32, 0xC);
    FLD(arg0, s32, 0x20) = 0;
    FLD(arg0, s32*, 0x30) = &D_800EFB54;
    FLD(arg0, s32, 0x24) = 0;
    FLD(arg0, s32, 0x28) = 0;
    FLD(arg0, s32, 0x2C) = 0;
    FLD(arg0, u8, 0x67) = 0;
    FLD(arg0, u8, 0x70) = 0;
    FLD(arg0, u8, 0x15) = 0;
    FLD(arg0, u8, 0x16) = 6;
    FLD(arg0, u8, 0x80) = random_byte() & 1;
    FLD(arg0, s32*, 0x68) = &D_800EFAE0[FLD(arg0, u8, 0x80)];
    FLD(arg0, u8, 0x81) = 0;
    FLD(arg0, s32*, 0x54) = &D_800EFAF0[FLD(arg0, u8, 0x80)];
    FLD(arg0, s32*, 0x50) = &D_800EFAE8[FLD(arg0, u8, 0x80)];
    switch (FLD(arg0, s8, 0x2)) {
    case 0:
        v = 0x78;
        FLD(arg0, s16, 0x7C) = v;
        FLD(arg0, s32, 0x54) = 0;
        FLD(arg0, s32, 0x50) = 0;
        FLD(arg0, u8, 0x3) = 0;
        FLD(arg0, u8, 0x5) = 3;
        break;
    case 1:
        v = 0xC;
        FLD(arg0, s16, 0x7C) = v;
        FLD(arg0, s32, 0x54) = 0;
        FLD(arg0, s32, 0x50) = 0;
        FLD(arg0, u8, 0x3) = 0;
        FLD(arg0, u8, 0x5) = 3;
        break;
    case 2:
        FLD(arg0, s32, 0x54) = 0;
        FLD(arg0, s32, 0x50) = 0;
        FLD(arg0, s16, 0x7C) = 0;
        FLD(arg0, u8, 0x5) = 3;
        break;
    case 3:
        FLD(arg0, s32, 0x54) = 0;
        FLD(arg0, s32, 0x50) = 0;
        FLD(arg0, s16, 0x7C) = 0;
        FLD(arg0, s16, 0x7E) = 0;
        FLD(arg0, u8, 0x5) = 3;
        break;
    case 4:
        FLD(arg0, u8, 0x3) = 1;
        FLD(arg0, s32, 0x20) = 0xFFF80000;
        FLD(arg0, s32, 0x24) = 0xFFFC0000;
        FLD(arg0, s32, 0x54) = 0;
        FLD(arg0, s32, 0x50) = 0;
        ((void (*)(void*, s32))set_animation)(arg0, FLD(arg0, u8, 0x80));
        FLD(arg0, u8, 0x5) = 4;
        FLD(arg0, s32, 0x68) = 0;
        FLD(arg0, s16, 0x7C) = 0x32;
        break;
    case 5:
        FLD(arg0, u8, 0x3) = 1;
        FLD(arg0, s32, 0x20) = 0x80000;
        FLD(arg0, s32, 0x24) = 0xFFFC0000;
        ((void (*)(void*, s32))set_animation)(arg0, FLD(arg0, u8, 0x80));
        FLD(arg0, u8, 0x5) = 4;
        FLD(arg0, s32, 0x68) = 0;
        FLD(arg0, s16, 0x7C) = 0x32;
        break;
    case 6:
        FLD(arg0, u8, 0x3) = 1;
        FLD(arg0, s32, 0x24) = 0xFFF70000;
        ((void (*)(void*, s32))set_animation)(arg0, FLD(arg0, u8, 0x80) + 2);
        FLD(arg0, u8, 0x5) = 1;
        break;
    case 7:
        FLD(arg0, u8, 0x3) = 1;
        if (FLD(arg0, s16, 0xA) > g_Player.x_pos.i.hi) {
            FLD(arg0, s32, 0x20) = 0xFFFEE000;
            FLD(arg0, u8, 0x15) = 0;
        } else {
            FLD(arg0, s32, 0x20) = 0x12000;
            FLD(arg0, u8, 0x15) = 0x40;
        }
        FLD(arg0, s32, 0x24) = 0x21000;
        FLD(arg0, s32, 0x2C) = 0x1080;
        ((void (*)(void*, s32))set_animation)(arg0, FLD(arg0, u8, 0x80));
        FLD(arg0, u8, 0x5) = 2;
        FLD(arg0, s16, 0x7C) = 0x14;
        break;
    }
    FLD(arg0, u8, 0x4) = 1;
    FLD(arg0, u8, 0x6) = 0;
    FLD(arg0, u8, 0x7) = 0;
}

// clang-format off
#define func_800EE5C4 func_800ECB40
#define D_800F6CF4 D_800EFB8C
#define D_800F6CE0 D_800EFB78
#include "../shared/rock_04/func_800EE5C4.c"
#undef func_800EE5C4
#undef D_800F6CF4
#undef D_800F6CE0

#define func_800EE78C func_800ECD08
#define D_800F6CE0 D_800EFB78
#define D_800F6C50 D_800EFAE8
#define D_800F6C58 D_800EFAF0
#include "../shared/rock_04/func_800EE78C.c"
#undef func_800EE78C
#undef D_800F6CE0
#undef D_800F6C50
#undef D_800F6C58
// clang-format on

#define func_800EE8D8 func_800ECE54
#include "../shared/rock_04/func_800EE8D8.c"
#undef func_800EE8D8

// clang-format off
#define func_800EED40 func_800ED2BC
#define D_800F6CE8 D_800EFB80
#include "../shared/rock_04/func_800EED40.c"
#undef func_800EED40
#undef D_800F6CE8
// clang-format on

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800ED334(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object(); /* extern */
void move_object();    /* extern */

void func_800ED354(void* arg0) {
    M2C_FIELD(arg0, u8*, 7) = (u8)(M2C_FIELD(arg0, u8*, 7) + 1);
    animate_object();
    move_object(arg0);
}

// clang-format off
#define func_800EEE14 func_800ED390
#define D_800F6C58 D_800EFAF0
#define D_800F6C50 D_800EFAE8
#include "../shared/rock_04/func_800EEE14.c"
#undef func_800EEE14
#undef D_800F6C58
#undef D_800F6C50
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32**)0x1F800020)

s32 play_sound();
s32 set_animation();
s32 func_80027BA0();
s32 func_8002A47C(s32);
s32 ZeroObjectState();
s32 random_byte();
extern s32 D_8007465C;
extern u32* D_80095098;
extern s8 D_80097244;
extern struct X4_EngineObj g_playthrough_state;
extern s32 D_800EFBA0;
extern s32 D_800EFBA8;
extern s32 D_800EFBB0;
extern s32 D_800EFBF0;
extern s32 D_800EFC04[];
extern s32 D_800EFC14;

#include "../shared/rock_26/func_800ED41C.c"

#define func_800EF160 func_800ED6DC
#define g_playthrough_state g_playthrough_state
#include "../shared/rock_04/func_800EF160.c"
#undef func_800EF160
#undef g_playthrough_state

#define func_80041AB8 func_800EDB10
#define D_80075FD8 D_800EFBF4
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#define func_800EF5D0 func_800EDB4C
#define D_800F6D84 D_800EFC1C
#include "../shared/rock_04/func_800EF5D0.c"
#undef func_800EF5D0
#undef D_800F6D84

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EDC14(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState(); /* extern */

void func_800EDC34(void* arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16*, 0x7C);
    M2C_FIELD(arg0, u16*, 0x7C) = (u16)(temp_v0 + 1);
    if ((s16)temp_v0 < 0x3C) {
        M2C_FIELD(arg0, u8*, 3) = (u8)(M2C_FIELD(arg0, u8*, 3) ^ 1);
        return;
    }
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32

void animate_object(); /* extern */
void move_object();    /* extern */

void func_800EDC88(s32 arg0) {
    animate_object();
    move_object(arg0);
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
s32 ZeroObjectState();
s32 random_byte();
extern u32* D_80095098;
extern struct X4_PlayerObj g_Player;
extern s16 D_800970AA;
extern s32 D_800EFC50;

#define START(self)                                                            \
    {                                                                          \
        M2C_FIELD(self, s16*, 0x7C) = (random_byte() % 3 + 1) * 100 + 200;     \
        M2C_FIELD(self, u8*, 5) = 1;                                           \
        M2C_FIELD(self, u8*, 3) = 0;                                           \
        flag = 1;                                                              \
    }

void func_800EDCB4(void* self) {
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
        SPAD20 + ((s32*)SPAD20)[func_8002A47C(M2C_FIELD(self, s8*, 1))];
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
        M2C_FIELD(self, void**, 0x30) = &D_800EFC50;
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

// clang-format off
#define func_800EECCC func_800EDF9C
#include "../shared/rock_09/func_800EECCC.c"
#undef func_800EECCC

#define func_800EFC58 func_800EE1D4
#define D_800F6D94 D_800EFC2C
#define D_800F6DA0 D_800EFC38
#include "../shared/rock_04/func_800EFC58.c"
#undef func_800EFC58
#undef D_800F6D94
#undef D_800F6DA0

#define func_80050DFC func_800EE2D4
#define D_80078DD4 D_800EFC60
#define func_8002CB50 func_8002F288
#include "../shared/main/func_80050DFC.c"
#undef func_80050DFC
#undef D_80078DD4
#undef func_8002CB50
// clang-format on

#define func_800EFDB4 func_800EE330
#define D_800F6DD8 D_800EFC70
#include "../shared/rock_04/func_800EFDB4.c"
#undef func_800EFDB4
#undef D_800F6DD8

#define func_800EFE78 func_800EE3F4
#define D_80097420 D_80097420
#include "../shared/rock_04/func_800EFE78.c"
#undef func_800EFE78
#undef D_80097420

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EE46C(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32

void move_object(); /* extern */

void func_800EE48C(void) {
    ((M2C_UNK(*)())move_object)();
}

#define func_8003744C func_800EE4AC
#define D_80073C1C D_800EFC80
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

// clang-format off
#define func_800EFF6C func_800EE4E8
#define D_800F6D9C D_800EFC34
#define D_800F6D90 D_800EFC28
#include "../shared/rock_04/func_800EFF6C.c"
#undef func_800EFF6C
#undef D_800F6D9C
#undef D_800F6D90
// clang-format on

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EE534(void* arg0) {
    M2C_FIELD(arg0, s8*, 3) = 1;
    M2C_FIELD(arg0, s16*, 0x7C) = 0x32;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

// clang-format off
#define func_800EFFD8 func_800EE554
#define D_800F6E08 D_800EFCA0
#define D_800F6E0C D_800EFCA4
#include "../shared/rock_04/func_800EFFD8.c"
#undef func_800EFFD8
#undef D_800F6E08
#undef D_800F6E0C

#define func_800F049C func_800EEA18
#define D_800F6DF4 D_800EFC8C
#define D_800F6DFC D_800EFC94
#include "../shared/rock_04/func_800F049C.c"
#undef func_800F049C
#undef D_800F6DF4
#undef D_800F6DFC
// clang-format on

#define func_800F058C func_800EEB08
#define g_playthrough_state g_playthrough_state
#include "../shared/rock_04/func_800F058C.c"
#undef func_800F058C
#undef g_playthrough_state

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EEB4C(void) {
    ZeroObjectState();
}

#define func_80041AB8 func_800EEB6C
#define D_80075FD8 D_800EFD18
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#define func_800F062C func_800EEBA8
#define D_80095098 D_80095098
#include "../shared/rock_04/func_800F062C.c"
#undef func_800F062C
#undef D_80095098

#define func_800F0718 func_800EEC94
#include "../shared/rock_04/func_800F0718.c"
#undef func_800F0718

#include "common.h"

#define M2C_UNK s32

s32 despawn_object(); /* extern */

void func_800EECD4(void) {
    despawn_object();
}

// clang-format off
INCLUDE_ASM("rock_26/nonmatchings/EC8B0", func_800EECF4);
// clang-format on
