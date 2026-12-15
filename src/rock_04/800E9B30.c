#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern struct X4_PlayerObj g_Player;
extern s32 D_800F6720;
extern s32 D_800F6724;
extern s32 D_800F6728;
extern s32 D_800F6A00;

void func_800E9B30(void* self) {
    u8 t;
    s32 v;

    M2C_FIELD(self, void**, 0x30) = &D_800F6A00;
    t = g_Player.bg_offset;
    M2C_FIELD(self, u8*, 0x16) = 5;
    M2C_FIELD(self, void**, 0x68) = &D_800F6720;
    M2C_FIELD(self, void**, 0x50) = &D_800F6724;
    M2C_FIELD(self, void**, 0x54) = &D_800F6728;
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

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);
void func_8004E654();
extern M2C_UNK D_800F69F8;
extern M2C_UNK D_800F6A94;

#include "../shared/rock_04/func_800E9C84.c"

// clang-format off
#include "../shared/rock_04/func_800E9DFC.c"
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void* func_8002C458();
extern struct X4_PlayerObj g_Player;
extern s32 D_800F6720;

#define S_ID(s) M2C_FIELD(s, u8*, 0x0)
#define S_2(s) M2C_FIELD(s, s8*, 0x2)
#define S_STATE(s) M2C_FIELD(s, s8*, 0x6)
#define S_7(s) M2C_FIELD(s, s8*, 0x7)
#define S_X(s) M2C_FIELD(s, s16*, 0xA)
#define S_Y(s) M2C_FIELD(s, s16*, 0xE)
#define S_FACE(s) M2C_FIELD(s, u8*, 0x15)
#define S_46(s) M2C_FIELD(s, s8*, 0x46)
#define S_TIMER(s) M2C_FIELD(s, s16*, 0x7C)

#define ABS(v) ((v) < 0 ? -(v) : (v))

#include "../shared/rock_04/func_800EA048.c"

#include "../shared/rock_04/func_800EA2A8.c"

#define func_800ED14C func_800EA60C
#include "../shared/rock_22/func_800ED14C.c"
#undef func_800ED14C

#include "../shared/rock_04/func_800EA970.c"

#include "../shared/rock_04/func_800EAC6C.c"

#include "../shared/rock_04/func_800EAF68.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
extern s32 D_800F6AB8;
extern s32 D_800F6ABC;

#include "../shared/rock_04/func_800EB110.c"

#include "../shared/rock_04/func_800EB29C.c"

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
extern s16 D_800970AA;
extern s32 D_800F6AC0;
extern s32 D_800F6AC4;
extern s32 D_800F6AC8;

#include "../shared/rock_04/func_800EB3C8.c"

#include "../shared/rock_04/func_800EB5A0.c"

#include "common.h"

void func_800EB600(void) {
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState(); /* extern */
s32 despawn_object();  /* extern */
s32 func_8002CA54();   /* extern */

void func_800EB608(void* arg0) {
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

#include "common.h"
#define M2C_UNK s32

M2C_UNK func_8002EE10(void*);

extern void (*D_800F6ACC[])(void*);
extern void (*D_800F6AD8[])(void*);
extern void (*D_800F6AE4[])(void*);

#include "../shared/rock_04/func_800EB670.c"

#include "../shared/rock_04/func_800EB750.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EB820(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EB840(void) {
    ZeroObjectState();
}

#include "../shared/rock_04/func_800EB860.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EB94C(void) {
    ZeroObjectState();
}

#define func_800ECAB8 func_800EB96C
#define g_class4_slots g_class4_slots
#include "../shared/rock_06/func_800ECAB8.c"
#undef func_800ECAB8
#undef g_class4_slots
