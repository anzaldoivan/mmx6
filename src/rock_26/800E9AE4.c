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

void func_800E9AE4(void* self) {
    u8 t;
    s32 v;

    M2C_FIELD(self, void**, 0x30) = &D_800EF9D0;
    t = g_Player.bg_offset;
    M2C_FIELD(self, u8*, 0x16) = 5;
    M2C_FIELD(self, void**, 0x68) = &D_800EF6F0;
    M2C_FIELD(self, void**, 0x50) = &D_800EF6F4;
    M2C_FIELD(self, void**, 0x54) = &D_800EF6F8;
    M2C_FIELD(self, void**, 0x58) = &D_800743DC;
    M2C_FIELD(self, u8*, 0x67) = 0;
    M2C_FIELD(self, s32*, 0x2C) = 0x40000;
    M2C_FIELD(self, u8*, 0x5C) = 12;
    M2C_FIELD(self, u8*, 3) = 0;
    M2C_FIELD(self, u8*, 0x61) = 0;
    M2C_FIELD(self, s32*, 0x20) = 0;
    M2C_FIELD(self, s32*, 0x24) = 0;
    M2C_FIELD(self, s32*, 0x28) = 0;
    M2C_FIELD(self, u8*, 0x60) = 4;
    M2C_FIELD(self, u8*, 0x14) = t;
    switch (M2C_FIELD(self, s8*, 2)) {
    case 0:
        if (g_Player.character == 0) {
            M2C_FIELD(self, u8*, 5) = 6;
        } else {
            M2C_FIELD(self, u8*, 5) = 4;
        }
        break;
    case 1:
        if (g_Player.character == 0) {
            M2C_FIELD(self, u8*, 5) = 7;
        } else {
            M2C_FIELD(self, u8*, 5) = 5;
        }
        break;
    case 2:
        M2C_FIELD(self, u8*, 5) = 2;
        break;
    case 3:
        M2C_FIELD(self, u8*, 5) = 3;
        break;
    case 4:
        v = 2;
        M2C_FIELD(self, u8*, 5) = v;
        M2C_FIELD(self, u8*, 7) = 0;
        M2C_FIELD(self, s32*, 0x68) = 0;
        M2C_FIELD(self, s32*, 0x24) = 0;
        M2C_FIELD(self, s32*, 0x2C) = 0;
        break;
    case 5:
        v = 3;
        M2C_FIELD(self, u8*, 5) = v;
        M2C_FIELD(self, u8*, 7) = 0;
        M2C_FIELD(self, s32*, 0x68) = 0;
        M2C_FIELD(self, s32*, 0x24) = 0;
        M2C_FIELD(self, s32*, 0x2C) = 0;
        break;
    }
    M2C_FIELD(self, u8*, 6) = 0;
    M2C_FIELD(self, u8*, 4)++;
}

// clang-format off
#define func_800E9C84 func_800E9C38
#define D_800F69F8 D_800EF9C8
#define D_800F6A94 D_800EFA64
#include "../shared/rock_04/func_800E9C84.c"
#undef func_800E9C84
#undef D_800F69F8
#undef D_800F6A94
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void* func_8002C458();
extern struct X4_PlayerObj g_Player;
extern s32 D_800EF6F0;

#define E9DB0_U8(s, o) M2C_FIELD(s, u8*, o)
#define E9DB0_S8(s, o) M2C_FIELD(s, s8*, o)
#define E9DB0_S16(s, o) M2C_FIELD(s, s16*, o)
#define E9DB0_ABS(v) ((v) < 0 ? -(v) : (v))

void func_800E9DB0(void* self) {
    void* parent;
    void* p;

    parent = M2C_FIELD(self, void**, 0x80);
    if (E9DB0_S8(self, 2) == 4 && E9DB0_S8(self, 7) == 0) {
        E9DB0_S16(self, 0xE) = E9DB0_S16(parent, 0xE) - 0x27;
        if (E9DB0_S16(self, 0xE) >= 0x521 && E9DB0_S8(parent, 6) == 6) {
            M2C_FIELD(self, void**, 0x68) = &D_800EF6F0;
        }
    }
    if (g_Player.x_pos.i.hi > E9DB0_S16(self, 0xA)) {
        E9DB0_U8(self, 0x15) = 0x40;
    } else {
        E9DB0_U8(self, 0x15) = 0;
    }
    E9DB0_S16(self, 0x7C)++;
    switch (E9DB0_S8(self, 6)) {
    case 1:
        if (E9DB0_ABS(g_Player.x_pos.i.hi - E9DB0_S16(self, 0xA)) <= 0x80) {
            // !FAKE: range test needs per-sign compares jumping to one shared block (C0144); abs() form folds to a negate
            goto spawn;
        }
        if ((s16)(E9DB0_S16(self, 0x7C) % 200) == 0) {
            ((void (*)(void*, s32))set_animation)(self, 1);
            E9DB0_S8(self, 6)++;
        }
        break;
    case 2:
        if (g_Player.x_pos.i.hi - E9DB0_S16(self, 0xA) >= 0) {
            if (g_Player.x_pos.i.hi - E9DB0_S16(self, 0xA) <= 0x80) {
                // !FAKE: range test needs per-sign compares jumping to one shared block (C0144); abs() form folds to a negate
                goto spawn;
            }
        } else if (E9DB0_S16(self, 0xA) - g_Player.x_pos.i.hi <= 0x80) {
        spawn:
            p = func_8002C458();
            if (p != NULL) {
                M2C_FIELD(p, u8*, 0) = E9DB0_U8(self, 0);
                M2C_FIELD(p, u8*, 1) = 5;
                M2C_FIELD(p, u8*, 2) = 0;
                M2C_FIELD(p, void**, 0x7C) = self;
            }
            ((void (*)(void*, s32))set_animation)(self, 2);
            E9DB0_S16(self, 0x7C) = 0;
            E9DB0_U8(self, 6) = 3;
            break;
        }
        if (E9DB0_S8(self, 0x46) == 0) {
            E9DB0_U8(self, 6) = 0;
        }
        break;
    case 3:
        if (E9DB0_S16(self, 0x7C) != 0x5A) {
            break;
        }
    case 0:
        ((void (*)(void*, s32))set_animation)(self, 0);
        E9DB0_S16(self, 0x7C) = 0;
        E9DB0_S8(self, 6)++;
        break;
    case 4:
        if (E9DB0_S16(self, 0x7C) == 0x28) {
            E9DB0_U8(self, 6) = 0;
        }
        break;
    }
}

#undef E9DB0_U8
#undef E9DB0_S8
#undef E9DB0_S16
#undef E9DB0_ABS

// clang-format off
#define func_800EA048 func_800E9FFC
#define D_800F6720 D_800EF6F0
#include "../shared/rock_04/func_800EA048.c"
#undef func_800EA048
#undef D_800F6720
// clang-format on

#define func_800EA2A8 func_800EA25C
#include "../shared/rock_04/func_800EA2A8.c"
#undef func_800EA2A8

#define func_800ED14C func_800EA5C0
#include "../shared/rock_22/func_800ED14C.c"
#undef func_800ED14C

#define func_800EA970 func_800EA924
#include "../shared/rock_04/func_800EA970.c"
#undef func_800EA970

#define func_800EAC6C func_800EAC20
#include "../shared/rock_04/func_800EAC6C.c"
#undef func_800EAC6C

#define func_800EAF68 func_800EAF1C
#define D_800F6AB4 D_800EFA84
#include "../shared/rock_04/func_800EAF68.c"
#undef func_800EAF68
#undef D_800F6AB4

// clang-format off
#define func_800EB110 func_800EB0C4
#define D_800F6ABC D_800EFA8C
#define D_800F6AB8 D_800EFA88
#include "../shared/rock_04/func_800EB110.c"
#undef func_800EB110
#undef D_800F6ABC
#undef D_800F6AB8
// clang-format on

#define func_800EB29C func_800EB250
#include "../shared/rock_04/func_800EB29C.c"
#undef func_800EB29C

// clang-format off
#define func_800EB3C8 func_800EB37C
#define D_800F6AC4 D_800EFA94
#define D_800F6AC0 D_800EFA90
#define D_800F6AC8 D_800EFA98
#include "../shared/rock_04/func_800EB3C8.c"
#undef func_800EB3C8
#undef D_800F6AC4
#undef D_800F6AC0
#undef D_800F6AC8
// clang-format on

#define func_800EB5A0 func_800EB554
#define D_800F6A84 D_800EFA54
#include "../shared/rock_04/func_800EB5A0.c"
#undef func_800EB5A0
#undef D_800F6A84

#include "common.h"

void func_800EB5B4(void) {
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState(); /* extern */
s32 despawn_object();  /* extern */
s32 func_8002CA54();   /* extern */

void func_800EB5BC(void* arg0) {
    if ((u32)(M2C_FIELD(arg0, u8*, 2) - 4) < 2U) {
        ZeroObjectState();
        return;
    }
    if (M2C_FIELD(arg0, s8*, 4) == 2) {
        despawn_object();
        return;
    }
    func_8002CA54();
}

// clang-format off
#define func_800EB670 func_800EB624
#define D_800F6ACC D_800EFA9C
#define D_800F6AD8 D_800EFAA8
#define D_800F6AE4 D_800EFAB4
#include "../shared/rock_04/func_800EB670.c"
#undef func_800EB670
#undef D_800F6ACC
#undef D_800F6AD8
#undef D_800F6AE4
// clang-format on

#define func_800EB750 func_800EB704
#include "../shared/rock_04/func_800EB750.c"
#undef func_800EB750

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EB7D4(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EB7F4(void) {
    ZeroObjectState();
}

#define func_800EB860 func_800EB814
#include "../shared/rock_04/func_800EB860.c"
#undef func_800EB860

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EB900(void) {
    ZeroObjectState();
}
