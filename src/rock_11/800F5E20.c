#include "common.h"
#include "mmx6/rock_11.h"

// clang-format off
#include "../shared/rock_11/func_800F5E20.c"

#include "../shared/rock_11/func_800F610C.c"
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
void func_800FA72C(s32, void*);
extern struct X4_EngineObj g_playthrough_state;
extern s8* D_800FDA74;
extern u32 D_800FDA84;

#include "../shared/rock_11/func_800F6298.c"

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void move_object();
s32 func_800FA4F8(void* arg0, s16 arg1, s32 arg2);
extern u16 D_80097222;

#include "../shared/rock_11/func_800F63CC.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 set_animation();
void func_800FA4C8(struct X4_MainObj* self);
s32 func_800FA4F8(void* arg0, s16 arg1, s32 arg2);
extern struct X4_PlayerObj g_Player;

#define F8(p, o) (*(s8*)((u8*)(p) + (o)))

#include "../shared/rock_11/func_800F64F0.c"

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void move_object();
extern struct X4_PlayerObj g_Player;

#include "../shared/rock_11/func_800F65D8.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
void set_boss_level();
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
extern struct X4_BackgroundObj background_objects[3];
extern struct X4_EngineObj g_playthrough_state;
extern s8* D_800FDA74;
extern s16 D_800FDA80;
extern u8 func_800E9B90[];

#define F(type, off) M2C_FIELD(arg0, type*, off)
#define E(type, off) M2C_FIELD(e, type*, off)
#define B(type, off) M2C_FIELD(b, type*, off)

#include "../shared/rock_11/func_800F66D8.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
M2C_UNK open_text_box(M2C_UNK, M2C_UNK, M2C_UNK);
void func_800F9F7C(void* arg0, M2C_UNK arg1, M2C_UNK arg2);
extern struct X4_EngineObj g_playthrough_state;

#include "../shared/rock_11/func_800F67E8.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
s32 random_byte();
void func_800FA150(void*, u8);
void func_800FA234(void*, s32);
extern struct X4_PlayerObj g_Player;
extern struct X4_EngineObj g_playthrough_state;
extern s8 D_800FD2EC[];
extern u8 D_800FDA78[];
extern u16 D_800FDA7C;
#define D_800FDA7C_S16 (*(s16*)&D_800FDA7C)

#include "../shared/rock_11/func_800F6998.c"
#undef D_800FDA7C_S16

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void move_object();
s32 random_byte();
extern struct X4_PlayerObj g_Player;

#include "../shared/rock_11/func_800F6B5C.c"

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_80027BA0();
void func_800FA31C(void* arg0);
s32 func_800FA584(s16* arg0, s16 arg1, s16 arg2, s16 arg3);
extern u8 D_800FD45C[];

#include "../shared/rock_11/func_800F6CB0.c"

// clang-format off
#define func_800FB378 func_800F6E4C
#define D_800FF668 D_800FCD58
#include "../shared/rock_40/func_800FB378.c"
#undef func_800FB378
#undef D_800FF668
// clang-format on

#include "../shared/rock_11/func_800F70B8.c"

#include "../shared/rock_11/func_800F7284.c"

#include "common.h"
#define M2C_UNK s32

s32 set_animation();
void move_object();
s32 func_800FA630(void*, s16, s16);
extern s16 D_800970AA;

#define F_U8(o) (*(u8*)((u8*)self + (o)))
#define F_S16(o) (*(s16*)((u8*)self + (o)))
#define F_S32(o) (*(s32*)((u8*)self + (o)))

#include "../shared/rock_11/func_800F73B0.c"

#include "common.h"
#define M2C_UNK s32

s32 set_animation();
void move_object();
s32 func_800FA630(void*, s16, s16);

#define F_S8(o) (*(s8*)((u8*)self + (o)))
#define F_U8(o) (*(u8*)((u8*)self + (o)))
#define F_S16(o) (*(s16*)((u8*)self + (o)))
#define F_S32(o) (*(s32*)((u8*)self + (o)))

#include "../shared/rock_11/func_800F754C.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
void func_800F7BE4(void* arg0);

#include "../shared/rock_11/func_800F7670.c"

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void move_object();
s32 random_byte();

#include "../shared/rock_11/func_800F77A8.c"

#include "../shared/rock_11/func_800F79D0.c"

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
void func_800FA418(void*);

#define ABS(x) ((x) < 0 ? -(x) : (x))

#include "../shared/rock_11/func_800F7BE4.c"

#include "../shared/rock_11/func_800F7E38.c"

#define func_80041AB8 func_800F7EA8
#define D_80075FD8 D_800FD358
#define FAMILY_FIELD 5
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8
#undef FAMILY_FIELD

#include "../shared/rock_11/func_800F7EE4.c"

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void* alloc_class3_slot();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
extern s8* D_800FDA74;

#include "../shared/rock_11/func_800F7F70.c"

#include "../shared/rock_11/func_800F8064.c"

#include "../shared/rock_11/func_800F8130.c"

// clang-format off
#define func_800FC724 func_800F81F8
#define D_800FF804 D_800FCEF4
#define D_800FF808 D_800FCEF8
#include "../shared/rock_40/func_800FC724.c"
#undef func_800FC724
#undef D_800FF804
#undef D_800FF808
// clang-format on

#include "../shared/rock_11/func_800F82AC.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F8370(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        M2C_FIELD(arg0, s8*, 3) = 0;
        M2C_FIELD(arg0, s8*, 4) = 6;
    }
}

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
s32 check_enemy_hits(void*);
s32 func_800FA664(u8* arg0);
extern s32 D_800FD44C;

#include "../shared/rock_11/func_800F8390.c"

#include "../shared/rock_11/func_800F8454.c"

#include "common.h"

s32 func_800FA4F8(void* arg0, s16 arg1, s32 arg2);
extern u16 D_80097222;
#define CALL func_800FA4F8

#include "../shared/rock_11/func_800F84A8.c"

#include "common.h"
#include "mmx6/x4.h"

s32 func_80027BA0();
void func_800FA31C(void* arg0);
extern struct X4_BackgroundObj background_objects[3];
extern u8 D_800FD464[];
extern u8 D_800FDA78[];

#define F856C(o, type, off) (*(type*)((u8*)(o) + (off)))

#include "../shared/rock_11/func_800F856C.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState(); /* extern */
extern u16 D_800FDA7C;
extern u16 D_800FDA7E;

void func_800F8638(void* arg0) {
    s32 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8*, 2) & 0xF0;
    if (temp_v1 == 0) {
        D_800FDA7C -= 1;
    } else if (temp_v1 == 0x10) {
        D_800FDA7E -= 1;
    }
    ((M2C_UNK(*)())ZeroObjectState)();
}

#define func_8003744C func_800F869C
#define D_80073C1C D_800FD364
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_11/func_800F86D8.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_800F6E4C(s32 arg0); /* extern */

void func_800F8778(void* arg0) {
    M2C_FIELD(arg0, s8*, 7) = 0;
    ((M2C_UNK(*)())func_800F6E4C)();
}

#define func_8003744C func_800F8798
#define D_80073C1C D_800FD370
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
s32 random_byte();
void func_800FA4C8(struct X4_MainObj* self);
extern u8 D_800E9B80[];

#include "../shared/rock_11/func_800F87D4.c"

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
s32 set_animation();
s32 random_byte();
void func_800F9E00(u8* arg0, u8 arg1);
extern s8 D_800CCF5C;

#include "../shared/rock_11/func_800F8894.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F899C(void* arg0) {
    M2C_FIELD(arg0, s8*, 5) = 4;
    M2C_FIELD(arg0, s8*, 6) = 0;
}

#define func_8003744C func_800F89AC
#define D_80073C1C D_800FD380
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_11/func_800F89E8.c"

#include "../shared/rock_11/func_800F8A28.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
s32 set_animation();
void func_800FA4C8(struct X4_MainObj* self);
extern struct X4_BackgroundObj background_objects[3];

#include "../shared/rock_11/func_800F8A7C.c"

#include "../shared/rock_11/func_800F8AF0.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
s32 set_animation();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
void move_object();
void func_800FA4C8(struct X4_MainObj* self);

#include "../shared/rock_11/func_800F8B44.c"

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
s32 random_byte();
void func_800F9E00(u8* arg0, u8 arg1);

#include "../shared/rock_11/func_800F8BC0.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F8C84(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 7) == 0) {
        M2C_FIELD(arg0, s8*, 5) = 4;
        M2C_FIELD(arg0, s8*, 6) = 0;
    }
}

#include "../shared/rock_11/func_800F8CA4.c"

#define func_8003744C func_800F8CD8
#define D_80073C1C D_800FD39C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_11/func_800F8D14.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F8D80(void* arg0) {
    M2C_FIELD(arg0, s8*, 5) = 4;
    M2C_FIELD(arg0, s8*, 6) = 0;
}

#define func_8003744C func_800F8D90
#define D_80073C1C D_800FD3A4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_11/func_800F8DCC.c"

// clang-format off
#define func_800F3478 func_800F8E14
#define func_800F5488 func_800FA4C8
#include "../shared/rock_04/func_800F3478.c"
#undef func_800F3478
#undef func_800F5488
// clang-format on

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
void func_800F9EB4(u8* arg0, u8 arg1, s16 arg2);

#include "../shared/rock_11/func_800F8E50.c"

#define func_8003744C func_800F8F78
#define D_80073C1C D_800FD3B4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_11/func_800F8FB4.c"

#include "../shared/rock_11/func_800F900C.c"

#include "common.h"
#include "mmx6/x4.h"

void func_800FA4C8(struct X4_MainObj* self);
extern s8 D_800CCF5C;

#include "../shared/rock_11/func_800F90A0.c"

// clang-format off
#define func_800F3478 func_800F9148
#define func_800F5488 func_800FA4C8
#include "../shared/rock_04/func_800F3478.c"
#undef func_800F3478
#undef func_800F5488
// clang-format on

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
void func_800F9EB4(u8* arg0, u8 arg1, s16 arg2);

#include "../shared/rock_11/func_800F9184.c"

#define func_8003744C func_800F92A0
#define D_80073C1C D_800FD3C8
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_11/func_800F92DC.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 random_byte();
s32 play_sound();
void func_800FA06C(void* arg0, u8 arg1);
extern struct X4_EngineObj g_playthrough_state;
extern u8 D_800E9B88[];
extern u16 D_800FDA7E;
#define D_800FDA7E_S16 (*(s16*)&D_800FDA7E)

#include "../shared/rock_11/func_800F9340.c"
#undef D_800FDA7E_S16

#include "../shared/rock_11/func_800F948C.c"

#define func_8003744C func_800F94A0
#define D_80073C1C D_800FD3FC
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_11/func_800F94DC.c"

#include "../shared/rock_11/func_800F9524.c"

#define func_8003744C func_800F9588
#define D_80073C1C D_800FD3D4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 set_animation();
s32 random_byte();
void func_800FA150(void*, u8);
extern s16 D_800970AA;
extern struct X4_EngineObj g_playthrough_state;
extern u8 D_800E9B8C[];
extern s8 D_800FD2EC[];
extern u16 D_800FDA7C;
#define D_800FDA7C_S16 (*(s16*)&D_800FDA7C)

#include "../shared/rock_11/func_800F95C4.c"
#undef D_800FDA7C_S16

#include "../shared/rock_11/func_800F96E0.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_800F6E4C(s32 arg0); /* extern */

#include "../shared/rock_11/func_800F9780.c"

#include "common.h"
#define M2C_UNK s32

s32 set_animation();
void func_800FA150(void*, u8);
extern s16 D_800970AA;
extern u8 D_800E9B8C[];

#include "../shared/rock_11/func_800F97BC.c"

#define func_8003744C func_800F9864
#define D_80073C1C D_800FD3E4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_11/func_800F98A0.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_800F6E4C(s32 arg0); /* extern */

void func_800F98E0(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        M2C_FIELD(arg0, s8*, 0x8A) = 0;
        ((M2C_UNK(*)())func_800F6E4C)();
    }
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F9910(void* arg0) {
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F9924(void* arg0) {
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F9938(void* arg0) {
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) - 1);
}

#include "common.h"

#define M2C_UNK s32

s32 func_800F6E4C(s32 arg0); /* extern */

void func_800F994C(void) {
    ((M2C_UNK(*)())func_800F6E4C)();
}

#define func_8003744C func_800F996C
#define D_80073C1C D_800FD404
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8003D308(M2C_UNK, M2C_UNK); /* extern */

void func_800F99A8(void* arg0) {
    func_8003D308(0x14, 0x40);
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

void* alloc_class3_slot();
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
extern struct X4_EngineObj g_playthrough_state;
extern s8* D_800FDA74;

#include "../shared/rock_11/func_800F99E0.c"

#include "common.h"
#define M2C_UNK s32

s32 random_byte();
void func_800F9F7C(void* arg0, M2C_UNK arg1, M2C_UNK arg2);
extern s16 D_800FDA80;

#include "../shared/rock_11/func_800F9A80.c"

#include "../shared/rock_11/func_800F9B24.c"

#define func_800F4BA8 func_800F9B80
#include "../shared/rock_04/func_800F4BA8.c"
#undef func_800F4BA8

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_80040498(); /* extern */

void func_800F9BC4(void* arg0) {
    if (func_80040498() == 0) {
        M2C_FIELD(arg0, s16*, 0x7E) = 3;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#define func_800F4D48 func_800F9C00
#include "../shared/rock_04/func_800F4D48.c"
#undef func_800F4D48

#include "common.h"

#define M2C_UNK s32

M2C_UNK func_8003D330();     /* extern */
s32 func_800F6E4C(s32 arg0); /* extern */

void func_800F9C84(s32 arg0) {
    func_8003D330();
    ((M2C_UNK(*)())func_800F6E4C)(arg0);
}

#define func_8003744C func_800F9CB0
#define D_80073C1C D_800FD42C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_11/func_800F9CEC.c"

// clang-format off
#define func_800F9780 func_800F9D8C
#include "../shared/rock_11/func_800F9780.c"
#undef func_800F9780
// clang-format on

#include "common.h"

void func_800F9DC8(void) {
}

#include "common.h"

#define NULL ((void*)0)
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern M2C_UNK D_800FCEDC;
extern M2C_UNK D_800FCEE0;

#include "../shared/rock_11/func_800F9DD0.c"

#include "../shared/rock_11/func_800F9E00.c"

#include "../shared/rock_11/func_800F9EB4.c"

#include "../shared/rock_11/func_800F9F7C.c"

#include "common.h"

void* enemy_slot_alloc();
extern u16 D_800FDA7E;

#define SB(p, o) (*(s8*)((u8*)(p) + (o)))
#define UB(p, o) (*(u8*)((u8*)(p) + (o)))
#define H(p, o) (*(s16*)((u8*)(p) + (o)))
#define UH(p, o) (*(u16*)((u8*)(p) + (o)))
#define W(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

#include "../shared/rock_11/func_800FA06C.c"

// clang-format off
#define func_800FA06C func_800FA150
#define D_800FDA7E D_800FDA7C
#include "../shared/rock_11/func_800FA06C.c"
#undef func_800FA06C
#undef D_800FDA7E
// clang-format on

#include "../shared/rock_11/func_800FA234.c"

#include "../shared/rock_11/func_800FA31C.c"

#include "../shared/rock_11/func_800FA418.c"

#define func_80042C18 func_800FA4C8
#include "../shared/commander_yammark/func_80042C18.c"
#undef func_80042C18

#include "../shared/rock_11/func_800FA4F8.c"

#include "../shared/rock_11/func_800FA584.c"

#include "../shared/rock_11/func_800FA630.c"

#include "../shared/rock_11/func_800FA664.c"

// clang-format off
#define func_800F54B8 func_800FA72C
#include "../shared/rock_04/func_800F54B8.c"
#undef func_800F54B8
// clang-format on

#include "../shared/rock_11/func_800FA76C.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState(); /* extern */

void func_800FA7E0(void* arg0) {
    void* temp_v1;

    if ((M2C_FIELD(arg0, s8*, 2) & 0xF0) == 0x20) {
        temp_v1 = M2C_FIELD(arg0, void**, 0x7C);
        M2C_FIELD(temp_v1, u8*, 7) = (u8)(M2C_FIELD(temp_v1, u8*, 7) - 1);
    }
    ((M2C_UNK(*)())ZeroObjectState)();
}

#define func_8003744C func_800FA82C
#define D_80073C1C D_800FD4AC
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s32 D_800FD46C[];
extern s32 D_800FD478[];

#define F(type, off) M2C_FIELD(arg0, type*, off)

#include "../shared/rock_11/func_800FA868.c"

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
extern u8 D_800FD470[];
extern u8 D_800FD474[];
extern u8 D_800FD47C[];
extern u8 D_800FD480[];

#include "../shared/rock_11/func_800FA8DC.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800FA9C4(void* arg0) {
    M2C_FIELD(arg0, s32*, 0x50) = 0;
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        M2C_FIELD(arg0, s8*, 4) = 2;
    }
}

#define func_8003744C func_800FA9E4
#define D_80073C1C D_800FD4C0
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern u16 D_80097222;
extern s32 D_800FD484;
extern s32 D_800FD488;

#include "../shared/rock_11/func_800FAA20.c"

#include "../shared/rock_11/func_800FAA98.c"

#define func_8003744C func_800FAAFC
#define D_80073C1C D_800FD4C8
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_11/func_800FAB38.c"

#include "../shared/rock_11/func_800FABA0.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800FABF8(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        M2C_FIELD(arg0, s8*, 4) = 2;
    }
}

#define func_8003744C func_800FAC14
#define D_80073C1C D_800FD4D4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#include "psyq/libgte.h"

extern s32 D_800FD484;
extern s32 D_800FD488;

#include "../shared/rock_11/func_800FAC50.c"

#include "common.h"

#define M2C_UNK s32

void move_object(); /* extern */

void func_800FACD8(void) {
    ((M2C_UNK(*)())move_object)();
}

#include "../shared/rock_11/func_800FACF8.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800FAD90(void) {
    ((M2C_UNK(*)())ZeroObjectState)();
}

#include "../shared/rock_11/func_800FADB0.c"

#include "../shared/rock_11/func_800FAE34.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800FAF0C(void* arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void**, 0x50), s8*, 3) == 1) {
        M2C_FIELD(arg0, s8*, 3) = 0;
        M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
    }
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800FAF40(void* arg0) {
    void* temp_a0;

    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        M2C_FIELD(arg0, u8*, 3) = 0U;
        M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
        return;
    }
    temp_a0 = M2C_FIELD(arg0, void**, 0x50);
    M2C_FIELD(arg0, u16*, 0xA) = (u16)M2C_FIELD(temp_a0, u16*, 0xA);
    M2C_FIELD(arg0, u16*, 0xE) = (u16)M2C_FIELD(temp_a0, u16*, 0xE);
    M2C_FIELD(arg0, u8*, 3) = (u8)M2C_FIELD(temp_a0, u8*, 3);
}

#define func_8003744C func_800FAF94
#define D_80073C1C D_800FD500
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 is_off_screen(void*, M2C_UNK, M2C_UNK); /* extern */
void move_object();                         /* extern */

void func_800FAFD0(void* arg0) {
    ((M2C_UNK(*)())move_object)();
    if (is_off_screen(arg0, 0x20, 0x20) == 1) {
        M2C_FIELD(arg0, s8*, 3) = 0;
        M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
    }
}

// clang-format off
#define func_800EC970 func_800FB020
#define D_800FA900 D_800FBE2C
#include "../shared/rock_10/func_800EC970.c"
#undef func_800EC970
#undef D_800FA900
// clang-format on

#include "../shared/rock_11/func_800FB068.c"

#define func_80041AB8 func_800FB13C
#define D_80075FD8 D_800FD508
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800FB1B4(u8* arg0); /* extern */

void func_800FB178(void* arg0) {
    M2C_FIELD(arg0, s8*, 0x15) = 0;
    M2C_FIELD(arg0, s8*, 0x14) = 0;
    M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
    D_800972A4 = 5;
    ((void (*)())func_800FB1B4)();
}

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

extern struct X4_BackgroundObj background_objects[3];

#include "../shared/rock_11/func_800FB1B4.c"

// clang-format off
INCLUDE_ASM("rock_11/nonmatchings/F5E20", D_800FB26C);
// clang-format on
