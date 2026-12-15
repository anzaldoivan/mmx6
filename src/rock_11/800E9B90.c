// clang-format off
INCLUDE_ASM("rock_11/nonmatchings/E9860", func_800E9B90);
// clang-format on

#include "../shared/rock_11/func_800E9D68.c"

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void move_object();
void func_800EAB04(void*);

#define AIM(dir, ang)                                                          \
    set_animation(self, (dir));                                                \
    M2C_FIELD(self, s32*, 0x20) = rcos((ang)) << 5;                            \
    M2C_FIELD(self, s32*, 0x24) = rsin((ang)) << 5;                            \
    break;

#include "../shared/rock_11/func_800E9F28.c"

#include "common.h"
#include "mmx6/rock_11.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD (*(u8**)0x1F80004C)

void move_object();
void func_800EAB04(void*);
extern s16 D_800970AA;
extern s16 D_80097202;

#include "../shared/rock_11/func_800EA220.c"

// clang-format off
#define func_800EB064 func_800EA350
#define D_800F679C D_800FBE0C
#define D_800F67A0 D_800FBE10
#include "../shared/rock_24/func_800EB064.c"
#undef func_800EB064
#undef D_800F679C
#undef D_800F67A0
// clang-format on

#define func_80041AB8 func_800EA488
#define D_80075FD8 D_800FBDB8
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#define func_80041AB8 func_800EA4C4
#define D_80075FD8 D_800FBE14
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

// clang-format off
#define func_800EB214 func_800EA500
#define D_800F675C D_800FBDCC
#define D_800F6744 D_800FBDB4
#include "../shared/rock_24/func_800EB214.c"
#undef func_800EB214
#undef D_800F675C
#undef D_800F6744
#undef func_80030ECC
// clang-format on

#include "../shared/rock_11/func_800EA5F0.c"

#include "common.h"

#define M2C_UNK s32

s32 func_8002CA54(); /* extern */

void func_800EA610(void) {
    func_8002CA54();
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EA630(void) {
    ZeroObjectState();
}

#include "common.h"
#include "mmx6/rock_11.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD (*(u8**)0x1F80004C)

void move_object();
void func_800EAB04(void*);
extern s16 D_80097202;

#include "../shared/rock_11/func_800EA650.c"

#include "../shared/rock_11/func_800EA71C.c"

#include "../shared/rock_11/func_800EA750.c"

#include "common.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD (*(u8**)0x1F80004C)

#include "../shared/rock_11/func_800EA758.c"

#include "common.h"

#define M2C_UNK s32

void move_object(); /* extern */

void func_800EA7F0(void) {
    move_object();
}

#define func_8003744C func_800EA810
#define D_80073C1C D_800FBDF8
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD (*(u8**)0x1F80004C)

s32 set_animation();
void move_object();
void func_800EABA4(struct X4_MainObj*);
extern struct X4_PlayerObj g_Player;

#include "../shared/rock_11/func_800EA84C.c"

#include "common.h"

#define M2C_UNK s32

void move_object(); /* extern */

void func_800EA924(void) {
    move_object();
}

#include "../shared/rock_11/func_800EA944.c"

#include "../shared/rock_11/func_800EA980.c"

#include "../shared/rock_11/func_800EA9B4.c"

#include "common.h"

void func_800EAA50(void) {
}

#include "../shared/rock_11/func_800EAA58.c"

#include "../shared/rock_11/func_800EAB04.c"

#define func_80042C18 func_800EABA4
#include "../shared/commander_yammark/func_80042C18.c"
#undef func_80042C18

#include "../shared/rock_11/func_800EABD4.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EAC80(void) {
    ZeroObjectState();
}

#include "common.h"
#include "mmx6/globals.h"
#include "mmx6/rock_11.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD (*(u8**)0x1F80004C)

s32 play_sound();
s32 set_animation();
s32 func_800EC728(s8* arg0);
extern s32 D_800741FC[];
extern u8 D_800FBEF8[];
extern u8 D_800FBF2C[];
extern u8 D_800FBF34[];

#include "../shared/rock_11/func_800EACA0.c"

// clang-format off
#define func_800E9CA8 func_800EADE0
#define D_800ED718 D_800FBF48
#define D_800ED6F8 D_800FBF28
#include "../shared/rock_14/func_800E9CA8.c"
#undef func_800E9CA8
#undef D_800ED718
#undef D_800ED6F8
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD (*(u8**)0x1F80004C)

void move_object();
s32 func_80030CCC(void*, s32, s32, s16);
void func_800EC7A0(void*);

#include "../shared/rock_11/func_800EAF90.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define SPAD (*(u8**)0x1F80004C)

void move_object();
s32 func_80030CCC(void*, s32, s32, s16);
void func_800EC7A0(void*);

#include "../shared/rock_11/func_800EB1B8.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define SPAD (*(u8**)0x1F80004C)

void move_object();
s32 func_80030CCC(void*, s32, s32, s16);
void func_800EC7A0(void*);

#include "../shared/rock_11/func_800EB3D4.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define SPAD (*(u8**)0x1F80004C)

void move_object();
s32 func_80030CCC(void*, s32, s32, s16);
void func_800EC7A0(void*);

#include "../shared/rock_11/func_800EB5E8.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define SPAD (*(u8**)0x1F80004C)

void move_object();
s32 func_80030CCC(void*, s32, s32, s16);
void func_800EC7A0(void*);

#include "../shared/rock_11/func_800EB7FC.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define SPAD (*(u8**)0x1F80004C)

void move_object();
s32 func_80030CCC(void*, s32, s32, s16);
void func_800EC7A0(void*);

#include "../shared/rock_11/func_800EBA10.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD (*(u8**)0x1F80004C)

void move_object();
s32 func_80030CCC(void*, s32, s32, s16);
void func_800EC7A0(void*);

#include "../shared/rock_11/func_800EBC28.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define SPAD (*(u8**)0x1F80004C)

void move_object();
s32 func_80030CCC(void*, s32, s32, s16);
void func_800EC7A0(void*);

#include "../shared/rock_11/func_800EBE50.c"

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define SPAD (*(u8**)0x1F80004C)

s32 set_animation();
void func_800EC830(void*, u8, s32);
extern struct X4_PlayerObj g_Player;

#include "../shared/rock_11/func_800EC068.c"

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
s32 random_byte();

extern u8 D_800FBF9C[];
extern u8 D_800FBFA0[];

#include "../shared/rock_11/func_800EC180.c"

#define func_80041AB8 func_800EC3FC
#define D_80075FD8 D_800FBF38
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#define func_80041AB8 func_800EC438
#define D_80075FD8 D_800FBFA8
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "common.h"

#define M2C_UNK s32

s32 despawn_object(); /* extern */

void func_800EC474(void) {
    despawn_object();
}

#include "common.h"

#define M2C_UNK s32

s32 func_8002CA54(); /* extern */

void func_800EC494(void) {
    func_8002CA54();
}

#include "../shared/rock_11/func_800EC4B4.c"

#define func_8003744C func_800EC53C
#define D_80073C1C D_800FBF8C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32

s32 set_animation();
void func_800EC800();

#include "../shared/rock_11/func_800EC578.c"

// clang-format off
#define func_800EB480 func_800EC5B8
#define D_800ED700 D_800FBF30
#define D_800ED748 D_800FBF78
#define func_800EB6C8 func_800EC800
#include "../shared/rock_14/func_800EB480.c"
#undef func_800EB480
#undef D_800ED700
#undef D_800ED748
#undef func_800EB6C8
// clang-format on

#include "../shared/rock_11/func_800EC6AC.c"

#include "common.h"

void func_800EC720(void) {
}

#include "../shared/rock_11/func_800EC728.c"

#include "../shared/rock_11/func_800EC7A0.c"

#define func_80042C18 func_800EC800
#include "../shared/commander_yammark/func_80042C18.c"
#undef func_80042C18

// clang-format off
#define func_800EC514 func_800EC830
#include "../shared/rock_32/func_800EC514.c"
#undef func_800EC514
// clang-format on

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();                          /* extern */
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK); /* extern */
void move_object();                             /* extern */
M2C_UNK func_8002EE10(void*);                   /* extern */
s32 func_80030ECC();                            /* extern */
M2C_UNK func_80049D90(void*);                   /* extern */

void func_800EC900(void* arg0) {
    animate_object();
    move_object(arg0);
    func_80030ECC(arg0);
    if ((M2C_FIELD(arg0, u8*, 0x70) != 0) ||
        (func_8002EE10(arg0), (M2C_FIELD(arg0, u8*, 0x70) != 0))) {
        func_80049D90(arg0);
        M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
        return;
    }
    if (is_off_screen(arg0, 0x18, 0x18) == 0) {
        func_8002CCB0(arg0, 0x10, 0x10);
        return;
    }
    M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EC9B0(void) {
    ZeroObjectState();
}

// clang-format off
INCLUDE_ASM("rock_11/nonmatchings/E9860", func_800EC9D0);

#define func_800EA750 func_800ECB58
#define D_800F3DB4 D_800FC004
#define D_800F3DCC D_800FC01C
#include "../shared/rock_05/func_800EA750.c"
#undef func_800EA750
#undef D_800F3DB4
#undef D_800F3DCC

#define func_800EA8E8 func_800ECCF0
#define D_800F3DBC D_800FC00C
#include "../shared/rock_05/func_800EA8E8.c"
#undef func_800EA8E8
#undef D_800F3DBC
// clang-format on

#include "common.h"

#define M2C_UNK s32

s32 func_8002CA54(); /* extern */

void func_800ECD6C(void) {
    func_8002CA54();
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object();                                    /* extern */
M2C_UNK func_80049EBC(void*, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

void func_800ECD8C(void* arg0) {
    s32 var_s0;
    u16 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u16*, 0x7C);
    M2C_FIELD(arg0, u16*, 0x42) = (u16)(M2C_FIELD(arg0, u16*, 0x42) & 0x7FFF);
    M2C_FIELD(arg0, u16*, 0x7C) = (u16)(temp_v1 + 1);
    if ((s16)temp_v1 < 0x3C) {
        M2C_FIELD(arg0, u8*, 3) = (u8)(M2C_FIELD(arg0, u8*, 3) ^ 1);
        return;
    }
    M2C_FIELD(arg0, u8*, 3) = 0U;
    var_s0 = 3;
    do {
        func_80049EBC(arg0, 1, 0x10, 0x10);
        var_s0 -= 1;
    } while (var_s0 >= 0);
    despawn_object(arg0);
}

#define func_800EAA18 func_800ECE20
#include "../shared/rock_05/func_800EAA18.c"
#undef func_800EAA18

#define func_800EAAA4 func_800ECEAC
#include "../shared/rock_05/func_800EAAA4.c"
#undef func_800EAAA4

#define func_800EAADC func_800ECEE4
#include "../shared/rock_05/func_800EAADC.c"
#undef func_800EAADC

// clang-format off
#define func_800ED41C func_800ECF30
#define D_800EFBA0 D_800FC028
#define D_800EFBA8 D_800FC030
#define D_800EFBB0 D_800FC038
#define D_800EFBF0 D_800FC078
#define D_800EFC04 D_800FC08C
#define D_800EFC14 D_800FC09C
#include "../shared/rock_26/func_800ED41C.c"
#undef func_800ED41C
#undef D_800EFBA0
#undef D_800EFBA8
#undef D_800EFBB0
#undef D_800EFBF0
#undef D_800EFC04
#undef D_800EFC14
// clang-format on

#define func_800EF160 func_800ED1F0
#define g_playthrough_state g_playthrough_state
#include "../shared/rock_04/func_800EF160.c"
#undef func_800EF160
#undef g_playthrough_state

#define func_80041AB8 func_800ED624
#define D_80075FD8 D_800FC07C
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#define func_800EF5D0 func_800ED660
#define D_800F6D84 D_800FC0A4
#include "../shared/rock_04/func_800EF5D0.c"
#undef func_800EF5D0
#undef D_800F6D84

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800ED728(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState(); /* extern */

void func_800ED748(void* arg0) {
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

void func_800ED79C(s32 arg0) {
    animate_object();
    move_object(arg0);
}

#include "common.h"
#include "mmx6/globals.h"
#include "mmx6/rock_11.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_800ED7C8 (*(s32**)0x1F800020)

s32 play_sound();
s32 set_animation();
s32 func_8002A47C(s32);
s32 random_byte();
extern s32 D_8007483C;
extern u32* D_80095098;
extern s32 D_800FC84C;
extern s16 D_800FD526;

#define F(type, off) M2C_FIELD(self, type*, off)

#define SETUP_GFX()                                                            \
    {                                                                          \
        s32 a;                                                                 \
        s32 b;                                                                 \
        F(u16, 0x40) = D_80095098[func_8002A47C(F(s8, 1)) + 1] >> 7;           \
        a = func_8002A47C(F(s8, 1));                                           \
        b = func_8002A47C(F(s8, 1)) + 1;                                       \
        a = (a + 1) * 4;                                                       \
        F(s16, 0x42) = ((a + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);       \
        F(u8*, 0x3C) = (u8*)SPAD20_800ED7C8 +                                  \
                       SPAD20_800ED7C8[func_8002A47C(F(s8, 1)) + 1];           \
    }

void func_800ED7C8(void* self) {
    s32 type;
    s32 sub;

    F(s16, 0x7C) = 0;
    F(s8, 0x60) = 0;
    F(s8, 0x5C) = 0;
    F(s8, 0x61) = 0;
    F(s8, 0x3) = 0;
    F(u8, 0x14) = D_800970B4;
    F(u8, 0x16) = 5;
    F(void*, 0x30) = &D_800FC84C;
    F(s32, 0x68) = 0;
    F(void*, 0x54) = 0;
    F(s32, 0x50) = 0;
    F(s32, 0x20) = 0;
    F(s32, 0x24) = 0;
    F(s32, 0x28) = 0;
    F(s32, 0x2C) = 0;
    F(u8, 0x15) = 0;
    F(s8, 0x67) = 0;
    F(void*, 0x58) = &D_8007483C;
    type = F(s8, 2) & 0xF0;
    if (type != 0 && D_800FD51D != 0) {
        F(s8, 4) = 3;
        F(s8, 3) = 0;
        return;
    }
    if (type == 0) {
        D_800FD510 = self;
        D_800FD514 = 0;
        D_800FD516 = 0;
        D_800FD518 = 0;
        D_800FD51B = 0;
        D_800FD51D = 0;
        D_800FD51F = 0;
        D_800FD520 = 0;
        D_800FD521 = 0;
        D_800FD51A = 0;
        D_800FD526 = 0;
        F(s8, 0x87) = 0;
        F(s8, 0x85) = random_byte() & 0xF;
        F(s8, 0x84) = 0x78;
        F(s8, 0x86) = 0;
        F(s8, 0x89) = 0;
        F(s8, 0x5C) = 0;
        F(s8, 0x60) = 4;
        F(s8, 0x14) = -1;
        F(s8, 4) = 1;
        F(s8, 5) = 2;
        D_8009721C = 0x800;
    } else {
        if (type == 0x10) {
            F(s8, 0x14) = -1;
            F(s8, 3) = 1;
            F(s16, 0xA) = 0xA0;
            F(s16, 0xE) = 0x48;
            F(s8, 4) = 2;
            F(s16, 0x7E) = random_byte() * 16;
            F(void*, 0x54) = &D_800FB26C[0x1058];
            F(s8, 0x5C) = type;
            if (F(u8, 2) & 0xF) {
                F(u16, 0x40) += 0x400;
                SETUP_GFX();
            }
            sub = F(u8, 2) & 0xF;
            switch (sub) {
            case 0:
                F(u8, 0x16) = 0x30;
                set_animation(self, 0x50);
                F(s32, 0x50) = 0;
                F(void*, 0x54) = 0;
                F(s8, 0x5C) = 0x28;
                F(s8, 5) = 2;
                break;
            case 1:
                ((void (*)(void*, s32))set_animation)(self, 0x21);
                F(s8, 5) = 3;
                break;
            case 2:
                ((void (*)(void*, s32))set_animation)(self, 0x25);
                F(s8, 5) = 3;
                break;
            case 3:
                set_animation(self, 0x25);
                F(s8, 5) = sub;
                break;
            }
        } else if (type == 0x20) {
            F(u8, 0x16) = 2;
            F(s8, 0x14) = -1;
            F(s8, 3) = 0;
            F(s8, 4) = 2;
            F(u16, 0x40) += 0x400;
            SETUP_GFX();
            set_animation(self, 0x35);
            F(s8, 5) = 5;
        } else if (type == 0x30) {
            F(s8, 0x14) = 0;
            F(s8, 3) = 1;
            F(s8, 4) = 2;
            F(u16, 0x40) += 0x400;
            SETUP_GFX();
            ((void (*)(void*, s32))set_animation)(self, 0x37);
            if ((F(s8, 2) & 0xF) < 5) {
                F(u8, 0x15) = 0x40;
            } else {
                F(u8, 0x15) = 0;
            }
            F(s8, 0x5C) = 0x14;
            F(s8, 5) = 6;
        } else if (type == 0x40) {
            play_sound(2, 0x38, self);
            D_800FD520 = 1;
            F(s8, 0x14) = -1;
            F(s8, 4) = 2;
            F(s8, 0x5C) = 1;
            F(s8, 5) = 7;
        }
    }
    F(s8, 6) = 0;
    F(s32, 0x18) = F(s32, 8);
    F(s32, 0x1C) = F(s32, 0xC);
}

#undef F
#undef SETUP_GFX

#include "common.h"
#include "mmx6/globals.h"
#include "mmx6/rock_11.h"
#define M2C_UNK s32
#define SPAD28 (*(s32*)0x1F800028)

M2C_UNK load_palette(M2C_UNK, M2C_UNK*, M2C_UNK);
M2C_UNK func_8002B410(M2C_UNK*, M2C_UNK*, M2C_UNK, s32, s32);
extern u8 D_800E9878[];

void func_800EDD28(u8* arg0) {
    u8 buf[4];

    __builtin_memcpy(buf, D_800E9878, 4);
    D_800CCEEC = 1;
    __builtin_memcpy((u8*)&D_800FD530, (u8*)(SPAD28 + 0x780), 0x200);
    __builtin_memcpy((u8*)&D_800FD930, (u8*)(SPAD28 + 0xC00), 0xA0);
    D_800FDA70 = 0;
    func_8002B410(&D_800FD9D0, &D_800FD930, 0x50, 0, 0x60);
    load_palette(0x60, &D_800FD9D0, 5);
    *(s16*)(arg0 + 0x7C) = 3;
    arg0[7] = 0;
    arg0[6]++;
}

#include "common.h"
#include "mmx6/rock_11.h"
#define M2C_UNK s32

M2C_UNK load_palette(M2C_UNK, M2C_UNK*, M2C_UNK);
M2C_UNK func_8002B410(M2C_UNK*, M2C_UNK*, M2C_UNK, s32, s32);

void func_800EDF24(u8* arg0) {
    func_8002B410(&D_800FD730, &D_800FD530, 0x100, --D_800FDA70, 0x60);
    load_palette(0x3C, &D_800FD730, 0x10);
    func_8002B410(&D_800FD9D0, &D_800FD930, 0x50, D_800FDA70, 0x60);
    load_palette(0x60, &D_800FD9D0, 5);
    if (D_800FDA70 == 0) {
        load_palette(0x3C, &D_800FD530, 0x10);
        load_palette(0x60, &D_800FD930, 5);
        arg0[7] = 4;
        arg0[6]++;
    }
}

#include "common.h"
#include "mmx6/rock_11.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800F1A90(void* self, u8 arg1);
void func_800F3E10(void* arg0, s32 arg1);

#define F(type, off) M2C_FIELD(self, type*, off)

void func_800EE034(void* self) {
    s16 t;

    F(u8, 7) = 0;
    t = --F(s16, 0x7C);
    if (t == 0) {
        if (D_800FD514 == 0) {
            F(s16, 0x7C) = 0x5A;
            func_800F3E10(self, 0x29);
            return;
        }
        if (D_800FD514 == 1) {
            F(s16, 0x7C) = 0x2D;
            func_800F3E10(self, 0x2A);
            return;
        }
        if (--F(s16, 0x7E) == -1) {
            F(u8, 7) = 6;
            func_800F3E10(self, 0x25);
            func_800F3E10(self, 0x26);
            func_800F3E10(self, 0x27);
            func_800F3E10(self, 0x28);
            {
                s32 n = F(u8, 6) + 1;
                F(s16, 0x7C) = 0x3C;
                F(u8, 6) = n;
            }
            return;
        }
        F(s16, 0x7C) = 0x5A;
    block_8:
        func_800F3E10(self, 0x29);
        return;
    }
    if (D_800FD514 == 1) {
        if (t == 0x16) {
            func_800F1A90(self, 0);
        }
    } else if (t == 0x1E) {
        func_800F1A90(self, 0);
    }
}

#undef F

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_800EE178 (*(s32**)0x1F800020)

s32 func_80027BA0();
s32 func_8002A47C(s32);
s32 func_8002B2F8(s32);
s32 random_byte();
void func_800478F0(s32, void*, void*, u16, s32, s32);
void func_800F4664(s16 arg0, s16 arg1);
extern u32* D_80095098;
extern struct X4_BackgroundObj background_objects[3];
extern u8 D_800FC9A4[];
extern u8 D_800FC9D0[];

#define F(type, off) M2C_FIELD(self, type*, off)

// str 0x800FC9A4 sha1=6d053fc8f29c0bf2185d6a1e0f2776be21a6d66d = "printable byte run: a table, not text"
void func_800EE178(void* self) {
    s32 i;
    s32 row;
    s16 x;
    s16 y;

    D_800CCEF4 = 0;
    func_80027BA0(1, 0x8C0, 0x170, D_800FC9D0);
    i = 0;
    do {
        row = i << 5;
        func_800F4664(background_objects[0].x_pos.u.hi + 0xF8 +
                          (random_byte() & 0x1F),
                      (s16)(background_objects[0].y_pos.i.hi - 0x10) +
                          (row + (s16)((random_byte() & 0x1F) + 8)));
        i++;
        func_800F4664(background_objects[0].x_pos.u.hi + 0x118 +
                          (random_byte() & 0x1F),
                      (s16)(background_objects[0].y_pos.i.hi - 0x10) +
                          (row + (s16)((random_byte() & 0x1F) + 8)));
    } while (i < 8);
    x = F(s16, 0xA);
    y = F(s16, 0xE);
    F(s8, 0x3) = 1;
    F(s8, 0x14) = 0;
    F(u16, 0x40) += 0x400;
    F(u16, 0x40) = D_80095098[func_8002A47C(F(s8, 1)) + 1] >> 7;
    F(s16, 0x42) = (((func_8002A47C(F(s8, 1)) + 1) * 4 + 0x20) % 16) |
                   (((func_8002A47C(F(s8, 1)) + 1 + 8) / 4 + 0x1E0) << 6);
    F(u8*, 0x3C) =
        (u8*)SPAD20_800EE178 + SPAD20_800EE178[func_8002A47C(F(s8, 1)) + 1];
    F(s16, 0xA) = background_objects[0].x_pos.i.hi + 0x120;
    F(s16, 0xE) = background_objects[0].y_pos.i.hi + 0x60;
    func_800478F0(5, D_800FC9A4, self, F(u16, 0x42), 0, 0);
    F(s16, 0xA) = background_objects[0].x_pos.i.hi + 0x120;
    F(s16, 0xE) = background_objects[0].y_pos.i.hi + 0x20;
    func_800478F0(4, D_800FC9A4, self, F(u16, 0x42), 0, 0);
    F(s16, 0xA) = background_objects[0].x_pos.i.hi + 0x110;
    F(s16, 0xE) = background_objects[0].y_pos.i.hi + 0xD0;
    func_800478F0(4, D_800FC9A4, self, F(u16, 0x42), 0, 0);
    F(s8, 0x3) = 0;
    F(s8, 0x14) = -1;
    F(s16, 0xA) = x;
    F(s16, 0xE) = y;
    F(u16, 0x40) -= 0x400;
    F(u16, 0x40) = D_80095098[func_8002A47C(F(s8, 1))] >> 7;
    F(s16, 0x42) = (((func_8002A47C(F(s8, 1))) * 4 + 0x20) % 16) |
                   (((func_8002A47C(F(s8, 1)) + 8) / 4 + 0x1E0) << 6);
    F(u8*, 0x3C) =
        (u8*)SPAD20_800EE178 + SPAD20_800EE178[func_8002A47C(F(s8, 1))];
    background_objects[1].unk4C = 1;
    func_8002B2F8(0);
    D_800C4560 |= 1;
    F(u8, 0x6)++;
}

#undef F
#undef SPAD20_800EE178

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
extern s16 D_80090D5C;
#include "mmx6/state.h"
#include "mmx6/globals.h"
extern s16 D_80097430;
extern s16 D_800CF854;

#define F(type, off) M2C_FIELD(self, type*, off)

void func_800EE4F4(void* self) {
    s32 t;

    if (--F(s16, 0x7E) == 0) {
        F(u16, 0x7E) = 0x3C;
    }
    if (--F(s16, 0x7C) == -1) {
        F(u16, 0x7C) = 3;
        t = (u16)D_800CF854 + 1;
        D_800CF854 = t;
        D_80097430 += 0x20;
        D_80090D5C += 0x400;
        D_800C4560 |= 1;
        if ((u16)t >= 0x1F) {
            F(u8, 0x6)++;
        }
    }
    if (!(D_80097420.frame_counter & 3)) {
        func_8002943C(2, 5, 2);
    }
    if (!(D_80097420.frame_counter & 0x1F)) {
        start_pad_vibration(3);
    }
}

#undef F

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_800EE5F8 (*(s32**)0x1F800020)

s32 func_80013AA4(s8 arg0);
s32 func_80027BA0();
s32 func_8002A47C(s32);
s32 func_8002B2F8(s32);
s32 random_byte();
void func_800478F0(s32, void*, void*, u16, s32, s32);
void func_800F4664(s16 arg0, s16 arg1);
extern u32* D_80095098;
extern struct X4_BackgroundObj background_objects[3];
extern u8 D_800FC9A4[];
extern u8 D_800FC9D0[];

#define F(type, off) M2C_FIELD(self, type*, off)

// str 0x800FC9A4 sha1=6d053fc8f29c0bf2185d6a1e0f2776be21a6d66d = "printable byte run: a table, not text"
void func_800EE5F8(void* self) {
    s32 i;
    s32 row;
    s16 x;
    s16 y;

    if (D_800970A5 == 0x14) {
        D_800CCEF4 = 0;
        func_80027BA0(1, 0x1140, 0x2F0, D_800FC9D0);
        i = 0;
        do {
            row = i << 5;
            func_800F4664(background_objects[0].x_pos.u.hi + 0xF8 +
                              (random_byte() & 0x1F),
                          (s16)(background_objects[0].y_pos.i.hi - 0x10) +
                              (row + (s16)((random_byte() & 0x1F) + 8)));
            i++;
            func_800F4664(background_objects[0].x_pos.u.hi + 0x118 +
                              (random_byte() & 0x1F),
                          (s16)(background_objects[0].y_pos.i.hi - 0x10) +
                              (row + (s16)((random_byte() & 0x1F) + 8)));
        } while (i < 8);
        x = F(s16, 0xA);
        y = F(s16, 0xE);
        F(s8, 0x3) = 1;
        F(s8, 0x14) = 0;
        F(u16, 0x40) += 0x400;
        F(u16, 0x40) = D_80095098[func_8002A47C(F(s8, 1)) + 1] >> 7;
        F(s16, 0x42) = (((func_8002A47C(F(s8, 1)) + 1) * 4 + 0x20) % 16) |
                       (((func_8002A47C(F(s8, 1)) + 1 + 8) / 4 + 0x1E0) << 6);
        F(u8*, 0x3C) =
            (u8*)SPAD20_800EE5F8 + SPAD20_800EE5F8[func_8002A47C(F(s8, 1)) + 1];
        F(s16, 0xA) = background_objects[0].x_pos.i.hi + 0x120;
        F(s16, 0xE) = background_objects[0].y_pos.i.hi + 0x60;
        func_800478F0(5, D_800FC9A4, self, F(u16, 0x42), 0, 0);
        F(s16, 0xA) = background_objects[0].x_pos.i.hi + 0x120;
        F(s16, 0xE) = background_objects[0].y_pos.i.hi + 0x20;
        func_800478F0(4, D_800FC9A4, self, F(u16, 0x42), 0, 0);
        F(s16, 0xA) = background_objects[0].x_pos.i.hi + 0x110;
        F(s16, 0xE) = background_objects[0].y_pos.i.hi + 0xD0;
        func_800478F0(4, D_800FC9A4, self, F(u16, 0x42), 0, 0);
        F(s8, 0x3) = 0;
        F(s8, 0x14) = -1;
        F(s16, 0xA) = x;
        F(s16, 0xE) = y;
        F(u16, 0x40) -= 0x400;
        F(u16, 0x40) = D_80095098[func_8002A47C(F(s8, 1))] >> 7;
        F(s16, 0x42) = (((func_8002A47C(F(s8, 1))) * 4 + 0x20) % 16) |
                       (((func_8002A47C(F(s8, 1)) + 8) / 4 + 0x1E0) << 6);
        F(u8*, 0x3C) =
            (u8*)SPAD20_800EE5F8 + SPAD20_800EE5F8[func_8002A47C(F(s8, 1))];
        background_objects[1].unk4C = 1;
        func_8002B2F8(0);
        D_800C4560 |= 1;
        func_80013AA4(0x3C);
        F(u8, 0x6)++;
    }
}

#undef F
#undef SPAD20_800EE5F8

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK start_pad_vibration(M2C_UNK);
s32 random_byte();
void func_800F1FBC();
void func_800F3EC4(void* arg0, u8 arg1, s16 arg2, s16 arg3);
void func_800F4664(s16 arg0, s16 arg1);
extern struct X4_BackgroundObj background_objects[3];

void func_800EE990(u8* self) {
    s32 x;
    s32 y;

    if (D_80097420.frame_counter & 3) {
        x = (s16)(random_byte() % 150);
        y = (s16)(random_byte() % 120);
        if (random_byte() & 1) {
            x = (s16)-x;
        }
        if (random_byte() & 1) {
            y = (s16)-y;
        }
        func_800F4664(x + (background_objects[0].x_pos.u.hi + 0x96),
                      y + (background_objects[0].y_pos.u.hi + 0x78));
    }
    if (D_80097420.frame_counter & 7) {
        x = (s16)(random_byte() % 150);
        if (random_byte() & 1) {
            x = (s16)-x;
        }
        func_800F3EC4(self, 0x60, x + (background_objects[0].x_pos.u.hi + 0x96),
                      background_objects[0].y_pos.u.hi - 0xA);
    }
    if (!(D_80097420.frame_counter & 0x1F)) {
        start_pad_vibration(3);
    }
    if (D_80097420.transition.fade_amount == 0) {
        func_800F1FBC();
        ((s8*)self)[7] = -1;
        *(s16*)(self + 0x7C) = 0x3C;
        self[6]++;
    }
}

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_80027BA0();
s32 random_byte();
extern struct X4_BackgroundObj background_objects[3];
extern u8 D_800FC9D8[];
extern u8 D_800FC9E0[];

#define TB (D_800FB26C + 0xE44)
#define F(type, off) M2C_FIELD(self, type*, off)

void func_800EEBBC(void* self) {
    s32 r;

    F(u8, 0x7) = 0;
    if ((s16)(F(s16, 0x7C) % 12) == 0) {
        func_80027BA0(1, background_objects[0].x_pos.i.hi + 0xC0,
                      background_objects[0].y_pos.i.hi - 0x10,
                      &D_800FC9E0[F(s16, 0x7E) * 8]);
        background_objects[1].unk4C = 1;
        if (++F(s16, 0x7E) == 4) {
            F(s16, 0x7E) = 0;
        }
    }
    if (--F(s16, 0x7C) == 0) {
        func_80027BA0(1, background_objects[0].x_pos.i.hi + 0xC0,
                      background_objects[0].y_pos.i.hi - 0x10, D_800FC9D8);
        background_objects[1].unk4C = 1;
        F(s8, 0x87) = D_800FD514;
        r = random_byte() & 0xF;
        F(s8, 0x85) = r;
        F(s8, 0x86) = 0;
        F(u8, 0x5) = TB[F(s8, 0x87) * 128 + r * 8];
        F(s8, 0x6) = 0;
    }
}

#undef F
#undef TB

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void animate_object();
s32 func_80027BA0();
s32 random_byte();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);
void func_800F4664(s16 arg0, s16 arg1);
extern struct X4_BackgroundObj background_objects[3];
extern s32 D_800FC99C;
extern u8 D_800FC9C0[];
extern void (*D_800FCAF4[])(void*);
extern u8 D_800FD522;

// str 0x800FC99C sha1=0eac54faaac158f6d801fad2ace88d48fcfa11f5 = "printable byte run: a table, not text"
// str 0x800FC9A0 sha1=44c6d6c2ecd801e25abad8013bf897c534962379 = "tail of the same byte run"
void func_800EED14(void* arg0) {
    s32 i;
    s32 y;
    s16 x;
    s16 dy;
    s32 t;
    s32 tx;

    if (D_800FD51D != 0) {
        if ((M2C_FIELD(arg0, s8*, 2) & 0xF0) == 0x40) {
            D_800FD520 = 0;
            D_800FD51C = 0;
            for (i = 0; i < D_800FD51F / 2 + 1; i++) {
                y = i << 5;
                x = 0x10 - (random_byte() & 0x1F);
                dy = 0x10 - (random_byte() & 0x1F);
                t = dy + 8;
                tx = background_objects[0].x_pos.u.hi + 0x10;
                func_800F4664(x + tx,
                              background_objects[0].y_pos.i.hi + (y + t));
                x = 0x10 - (random_byte() & 0x1F);
                dy = 0x10 - (random_byte() & 0x1F);
                t = dy + 8;
                tx = background_objects[0].x_pos.u.hi + 0x130;
                func_800F4664(x + tx,
                              background_objects[0].y_pos.i.hi + (y + t));
            }
            func_80027BA0(0, background_objects[0].x_pos.i.hi,
                          background_objects[0].y_pos.i.hi, D_800FC9C0);
            func_80027BA0(0, background_objects[0].x_pos.i.hi + 0x120,
                          background_objects[0].y_pos.i.hi, &D_800FC9C0[8]);
            D_800FD51F = 0;
            background_objects[0].unk4C = 1;
            D_800FD521 = 0;
        }
        M2C_FIELD(arg0, s8*, 4) = 3;
        M2C_FIELD(arg0, s8*, 3) = 0;
        return;
    }
    switch (M2C_FIELD(arg0, s8*, 2)) {
    case 0x11:
    case 0x12:
    case 0x13:
        if (D_800FD51E == 0) {
            break;
        }
        M2C_FIELD(arg0, u16*, 0xA) =
            background_objects[0].x_pos.u.hi + M2C_FIELD(arg0, u16*, 0xA);
        M2C_FIELD(arg0, u16*, 0xE) =
            background_objects[0].y_pos.u.hi + M2C_FIELD(arg0, u16*, 0xE);
        M2C_FIELD(arg0, s8*, 3) = 0;
        ((void (*)(void*))func_80049E50)(arg0);
        M2C_FIELD(arg0, s32*, 0x54) = 0;
        ((void (*)(s32, void*, void*))func_800477E4)(4, &D_800FC99C, arg0);
        M2C_FIELD(arg0, s8*, 4) = 3;
        M2C_FIELD(arg0, s8*, 3) = 0;
        return;
    case 0x20:
        if (D_800FD51E == 0) {
            break;
        }
        M2C_FIELD(arg0, s8*, 4) = 3;
        M2C_FIELD(arg0, s8*, 3) = 0;
        return;
    }
    ((void (*)(void*))animate_object)(arg0);
    D_800FCAF4[M2C_FIELD(arg0, s8*, 5)](arg0);
    if (check_enemy_hits(arg0) < 0) {
        switch (M2C_FIELD(arg0, s8*, 2) & 0xF0) {
        case 0x10:
            D_800FD522 -= 1;
            M2C_FIELD(arg0, u16*, 0xA) =
                background_objects[0].x_pos.u.hi + M2C_FIELD(arg0, u16*, 0xA);
            M2C_FIELD(arg0, u16*, 0xE) =
                background_objects[0].y_pos.u.hi + M2C_FIELD(arg0, u16*, 0xE);
            M2C_FIELD(arg0, s8*, 3) = 0;
            ((void (*)(void*))func_80049E50)(arg0);
            M2C_FIELD(arg0, s32*, 0x54) = 0;
            ((void (*)(s32, void*, void*))func_800477E4)(4, &D_800FC99C, arg0);
            M2C_FIELD(arg0, s8*, 4) = 3;
            return;
        case 0x30:
            ((void (*)(void*, s32))set_animation)(arg0, 0x41);
            M2C_FIELD(arg0, s32*, 0x54) = 0;
            ((void (*)(void*))func_80049E50)(arg0);
            ((void (*)(s32, void*, void*))func_800477E4)(4, &D_800FC9A0, arg0);
            M2C_FIELD(arg0, s8*, 6) = 4;
            D_800FD521 -= 1;
            return;
        }
    }
    if ((M2C_FIELD(arg0, s8*, 2) & 0xF0) != 0x20) {
        ((void (*)(void*))func_80030ECC)(arg0);
    }
}

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void move_object();
void func_800F4254(void* arg0, u8 arg1);
M2C_UNK func_800F4534(void*, M2C_UNK);

#define F(type, off) M2C_FIELD(arg0, type*, off)

void func_800EF0EC(void* arg0) {
    s32 angle;
    s32 t;
    s32 d;
    s32 x;

    x = 0xA0;
    angle = ratan2(F(s16, 0xE) - 0x20, x - F(s16, 0xA));
    F(s32, 0x20) = rcos(angle) << 5;
    F(s32, 0x24) = rsin(angle) << 5;
    move_object(arg0);
    t = F(s16, 0xA);
    d = x - t;
    if (d >= 0 ? d < 3 : t - 0xA0 < 3) {
        t = F(s16, 0xE);
        d = 0x20 - t;
        if (d >= 0 ? d < 3 : t - 0x20 < 3) {
            func_800F4254(arg0, 0x20);
            func_800F4534(arg0, 0);
            {
                // !FAKE: depin: dropping it breaks the match (62/70)
                register s32 b asm("$4") = F(u8, 0x6);
                F(s16, 0xA) = 0xA0;
                F(s16, 0xE) = 0x20;
                F(s16, 0x8A) = 0x168;
                F(u8, 0x7) = 0;
                F(u8, 0x6) = b + 1;
            }
        }
    }
}

#include "common.h"
#include "psyq/libgte.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern u8 D_800FD522;
#define D_800FD522 (*(s8*)&D_800FD522)
extern s16 D_800FD526;

#define F(type, off) M2C_FIELD(arg0, type*, off)

void func_800EF204(void* arg0) {
    s32 m;

    F(s16, 0xE) = ((-rsin(F(s16, 0x7E)) * 6) >> 12) + 0x20;
    F(s16, 0x7E) += 0x14;
    m = D_800FD514;
    if (m == 3 && (--F(s16, 0x8A) == 0 || (u16)D_800FD526 < 0xB)) {
        D_800FD51B = 0;
        D_800FD51E = 1;
        F(s8, 0x6) = m;
        return;
    }
    if (D_800FD522 == 0) {
        D_800FD51B = 0;
        D_800FD51E = 1;
        F(s8, 0x6) = 3;
        return;
    }
    if (D_800FD51B == -1) {
        F(s16, 0x7C) = 0x3C;
        F(u8, 0x6) += 1;
    }
}

#undef D_800FD522

#include "common.h"
#include "psyq/libgte.h"
#include "mmx6/rock_11.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void move_object();

#define F(type, off) M2C_FIELD(arg0, type*, off)

void func_800EF304(void* arg0) {
    s32 angle;
    s32 t;
    s32 d;
    s32 x;

    x = 0xA0;
    angle = ratan2(F(s16, 0xE) - 0x48, x - F(s16, 0xA));
    F(s32, 0x20) = rcos(angle) << 5;
    F(s32, 0x24) = rsin(angle) << 5;
    move_object(arg0);
    t = F(s16, 0xA);
    d = x - t;
    if (d >= 0) {
        if (d < 3) {
            // !FAKE: goto: matched twin func_800EF0EC block order
            goto L1;
        }
        return;
    }
    if (t - 0xA0 < 3) {
    L1:
        t = F(s16, 0xE);
        d = 0x48 - t;
        if (d >= 0) {
            if (d < 3) {
                // !FAKE: goto: matched twin func_800EF0EC block order
                goto L2;
            }
            return;
        }
        if (t - 0x48 < 3) {
        L2:
            F(s16, 0xA) = 0xA0;
            F(s16, 0xE) = 0x48;
            D_800FD51E = 0;
            D_800FD51B = -3;
            F(u8, 0x4) = 3;
        }
    }
}

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void move_object();
extern u8 D_800E9884[];

#define F(type, off) M2C_FIELD(arg0, type*, off)

// str 0x800E9884 sha1=cc02398329fa039d76fae5aa30b17ad91bc6c29c = "rising byte ramp: a table, not text"
void func_800EF408(void* arg0) {
    s8 a[16];
    s32 angle;
    s32 v;
    s32 t;
    s32 x;
    s32 y;
    s32 d;

    __builtin_memcpy(a, D_800E9884, 16);
    switch (F(u8, 0x2) & 0xF) {
    case 1:
        x = 0x120;
        y = 0x60;
        break;
    case 2:
        x = 0x20;
        y = 0x20;
        break;
    case 3:
        x = 0x50;
        y = 0xB0;
        break;
    }
    angle = ratan2(F(s16, 0xE) - y, x - F(s16, 0xA));
    v = rcos(angle) * 16;
    F(s32, 0x20) = v * 2 + v;
    v = rsin(angle) * 16;
    F(s32, 0x24) = v * 2 + v;
    move_object(arg0);
    t = F(s16, 0xA);
    d = x - t;
    if (d >= 0 ? d < 4 : t - x < 4) {
        t = F(s16, 0xE);
        d = y - t;
        if (d >= 0 ? d < 4 : t - y < 4) {
            F(s16, 0xA) = x;
            F(s16, 0xE) = y;
            F(u8, 0x6)++;
        }
    }
}

#include "common.h"
#include "psyq/libgte.h"
#include "mmx6/rock_11.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
M2C_UNK set_animation_frame(void*, M2C_UNK, s8);
M2C_UNK func_800F1A90(void* self, u8 arg1);
M2C_UNK func_800F4534(void*, M2C_UNK);
extern u8 D_800E9884[];
extern u8 D_800E9894[];

#define F(type, off) M2C_FIELD(arg0, type*, off)

// str 0x800E9884 sha1=cc02398329fa039d76fae5aa30b17ad91bc6c29c = "rising byte ramp: a table, not text"
// str 0x800E9894 sha1=2d16eed36913e36e5b0f303d1c288f5e234839b2 = "tail of the same byte ramp"
void func_800EF5B8(void* arg0) {
    s8 a[16];
    s8 b[16];
    u16 ang;
    s16 y;
    s32 t;
    s16 px;
    s16 py;

    __builtin_memcpy(a, D_800E9884, 16);
    __builtin_memcpy(b, D_800E9894, 16);
    px = D_800FD516;
    py = D_800FD518;
    ang = ratan2(F(s16, 0xE) - py, px - F(s16, 0xA)) & 0xFFF;
    F(s16, 0x88) = ang;
    ((void (*)(void*, s32, s32))set_animation_frame)(
        arg0, a[ang >> 8], D_80097420.frame_counter & 1);
    t = F(u8, 0x2) & 0xF;
    switch (t) {
    case 1:
        y = ((-rsin(F(s16, 0x7E)) * 8) >> 12) + 0x60;
        F(s16, 0xE) = y;
        break;
    case 2:
        y = ((-rsin(F(s16, 0x7E)) * 8) >> 12) + 0x20;
        F(s16, 0xE) = y;
        break;
    case 3:
        y = ((-rsin(F(s16, 0x7E)) * 8) >> 12) + 0xB0;
        F(s16, 0xE) = y;
        break;
    }
    F(s16, 0x7E) += 0x1E;
    if (D_800FD51B == 2) {
        set_animation(arg0, b[F(s16, 0x88) >> 8]);
        func_800F1A90(arg0, 0x10);
        func_800F4534(arg0, 0x10);
        func_800F4534(arg0, 0x11);
        func_800F4534(arg0, 0x12);
        func_800F4534(arg0, 0x13);
        {
            // !FAKE: depin: dropping it breaks the match (140/145)
            register s32 n asm("$2") = F(u8, 0x6);
            F(s16, 0x7C) = 0x32;
            F(u8, 0x6) = n + 1;
        }
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
s32 func_80027BA0();
void func_800F41D0(void* arg0, u8 arg1, s16 arg2, s16 arg3);
extern struct X4_BackgroundObj background_objects[3];
extern u8 D_800FC9B0[];

#define F(type, off) M2C_FIELD(self, type*, off)
#define G(type, off) (*(type*)(p + (off)))

void func_800EF7FC(void* self) {
    s16 v;
    u8* p;

    if (--F(s16, 0x7C) == 0) {
        D_800FD51F++;
        F(s16, 0x7C) = 3;
        func_800F41D0(self, 0x20, background_objects[0].x_pos.u.hi + 0x10,
                      background_objects[0].y_pos.u.hi + 8 + D_800FD51F * 0x10);
        func_800F41D0(self, 0x20, background_objects[0].x_pos.u.hi + 0x130,
                      background_objects[0].y_pos.u.hi + 8 + D_800FD51F * 0x10);
        p = D_800FC9B0;
        v = 0x3B0 - (D_800FD51F - 1) * 0x10;
        G(s16, 0x2) = v;
        G(s16, 0xA) = v;
        G(s16, 0x6) = D_800FD51F;
        G(s16, 0xE) = D_800FD51F;
        func_80027BA0(0, background_objects[0].x_pos.i.hi,
                      background_objects[0].y_pos.i.hi, p);
        func_80027BA0(0, background_objects[0].x_pos.i.hi + 0x120,
                      background_objects[0].y_pos.i.hi, p + 8);
        background_objects[0].unk4C = 1;
        if (D_800FD51F == 0xF) {
            start_pad_vibration(5);
            play_sound(2, 0x35, self);
            D_800FD51C = 1;
            F(s16, 0x7C) = 0;
            F(s16, 0x7E) = 0;
            F(s8, 0x88) = 0;
            D_800FD521 = 0;
            F(u8, 0x6)++;
        }
    }
}

#undef F
#undef G

#include "common.h"
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 random_byte();
void func_800F4328(void* arg0, u8 arg1, s16 arg2, s16 arg3);
extern struct X4_BackgroundObj background_objects[3];
extern u8 D_800E98A4[];

#define F(type, off) M2C_FIELD(arg0, type*, off)

void func_800EF98C(void* arg0) {
    s16 t[8][2];
    s32 i;

    __builtin_memcpy(t, D_800E98A4, 32);
    if (!(F(u16, 0x7C) & 7)) {
        i = F(s16, 0x7C) >> 3;
        func_800F4328(arg0, (i + 0x31) & 0xFF,
                      background_objects[0].x_pos.i.hi + t[i][0],
                      background_objects[0].y_pos.i.hi + t[i][1]);
    }
    if (++F(s16, 0x7C) == 0x39) {
        F(s8, 0x8C) = random_byte() & 3;
        F(u8, 0x8D) = 0;
        F(s16, 0x7C) = 0x5A;
        F(u8, 0x6)++;
    }
}

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_80027BA0();
s32 random_byte();
void func_800F4664(s16 arg0, s16 arg1);
extern struct X4_BackgroundObj background_objects[3];
extern u8 D_800FC9C0[];

#define F(type, off) M2C_FIELD(self, type*, off)

void func_800EFAE4(void* self) {
    s32 i;
    s32 row;
    s16 x;
    s32 y;

    i = 0;
    D_800FD520 = 0;
    D_800FD51C = 0;
    for (; i < D_800FD51F / 2 + 1;) {
        row = i << 5;
        x = 0x10 - (random_byte() & 0x1F);
        y = (s16)(0x10 - (random_byte() & 0x1F)) + 8;
        func_800F4664(x + (s16)(background_objects[0].x_pos.u.hi + 0x10),
                      background_objects[0].y_pos.i.hi + (row + y));
        i++;
        x = 0x10 - (random_byte() & 0x1F);
        y = (s16)(0x10 - (random_byte() & 0x1F)) + 8;
        func_800F4664(x + (s16)(background_objects[0].x_pos.u.hi + 0x130),
                      background_objects[0].y_pos.i.hi + (row + y));
    }
    func_80027BA0(0, background_objects[0].x_pos.i.hi,
                  background_objects[0].y_pos.i.hi, D_800FC9C0);
    func_80027BA0(0, background_objects[0].x_pos.i.hi + 0x120,
                  background_objects[0].y_pos.i.hi, D_800FC9C0 + 8);
    D_800FD51F = 0;
    background_objects[0].unk4C = 1;
    F(s16, 0x7C) = 0x42;
    F(u8, 0x6)++;
}

#undef F

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void move_object();
s32 func_80030234(struct X4_PlayerObj*, s16, s16);
void func_800F402C(void*, s32);
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];

#define F(type, off) M2C_FIELD(self, type*, off)

static inline u8 tile_hit_800EFCC0(s32 c) {
    if (c == 0) {
        return 0;
    }
    if (c >= 0) {
        if (c < 0x30) {
            if (c >= 0x25) {
                return 0;
            }
            return 1;
        }
    }
    return 1;
}

void func_800EFCC0(struct X4_PlayerObj* self) {
    s32 n;
    s32 c;
    u8 hit;
    s32 d;
    s32 x;
    s32 y;
    s16 t;

    n = 0;
    self->bg_offset = 0;
    self->x_pos.u.hi = F(u16, 0x84);
    self->y_pos.u.hi = F(u16, 0x86);
    self->x_pos.u.hi = background_objects[0].x_pos.u.hi + self->x_pos.u.hi;
    self->y_pos.u.hi = background_objects[0].y_pos.u.hi + self->y_pos.u.hi;
    self->x_vel.val = rcos(F(s16, 0x7C)) << 7;
    self->y_vel.val = rsin(F(s16, 0x7C)) << 7;
    do {
        move_object(self);
        c = func_80030234(self, self->x_pos.i.hi, self->y_pos.i.hi) & 0xFF;
        hit = tile_hit_800EFCC0(c);
        if (hit) {
            n = 1000;
        }
        if ((u32)(self->x_pos.i.hi - background_objects[0].x_pos.i.hi + 0x10) >=
                0x161 ||
            (d = self->y_pos.i.hi - background_objects[0].y_pos.i.hi,
             d < -0x10) ||
            d > 0x100) {
            n = 1000;
        }
        n++;
    } while (n < 0x46);
    self->bg_offset = -1;
    x = self->x_pos.u.hi - background_objects[0].x_pos.u.hi;
    self->x_pos.u.hi = x;
    t = F(s16, 0x7E);
    y = self->y_pos.u.hi - background_objects[0].y_pos.u.hi;
    self->y_pos.u.hi = y;
    D_800FD516 = x;
    D_800FD518 = y;
    if (t != 0) {
        F(s16, 0x7C) -= 0x14;
        if (F(s16, 0x7C) < 0xA01) {
            F(s16, 0x7E) = 0;
            return;
        }
    } else {
        F(s16, 0x7C) += 0x14;
        if (F(s16, 0x7C) >= 0xE00) {
            F(s16, 0x7E) = 1;
        }
    }
    if (D_800FD51B == 0) {
        self->on_screen = 1;
        func_800F402C(self, 4);
    } else if (D_800FD51B == 1) {
        u16 v;
        self->bg_offset = -1;
        D_800FD516 = v = g_Player.x_pos.u.hi - background_objects[0].x_pos.u.hi;
        D_800FD518 = g_Player.y_pos.u.hi - background_objects[0].y_pos.u.hi;
        self->x_pos.u.hi = v;
        self->y_pos.u.hi =
            g_Player.y_pos.u.hi - background_objects[0].y_pos.u.hi;
        func_800F402C(self, 4);
        F(s16, 0x7C) = 0x3C;
        self->action_phase++;
    }
    D_800FD51A = self->on_screen;
}
