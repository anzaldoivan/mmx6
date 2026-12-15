#include "common.h"
#include "mmx6/x4.h"

// clang-format off
#include "../shared/rock_08/func_800EF534.c"
// clang-format on

#define func_80048DC8 func_800EF6B8
#define D_80077BC0 D_800F5D48
#include "../shared/d1000/func_80048DC8.c"
#undef func_80048DC8
#undef D_80077BC0

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();     /* extern */
s32 despawn_object(); /* extern */

void func_800EF704(struct ObjectHeader* arg0) {
    play_sound(2, 0x54, arg0);
    arg0->on_screen = 0;
    despawn_object(arg0);
}

#include "common.h"

extern s32 D_800F5D08;
extern s32 D_800F5D18;

#include "../shared/rock_08/func_800EF740.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
M2C_UNK apply_object_motion();
s32 random_byte();
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);

extern M2C_UNK D_800F5D38;
extern M2C_UNK D_800F5D3C;

#include "../shared/rock_08/func_800EF7B4.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
M2C_UNK apply_object_motion();
s32 random_byte();
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);

extern M2C_UNK D_800F5D40;
extern M2C_UNK D_800F5D44;

#include "../shared/rock_08/func_800EF85C.c"

#include "../shared/rock_08/func_800EF960.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK apply_object_motion();
s32 random_byte();
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);

extern M2C_UNK D_800F5D38;
extern M2C_UNK D_800F5D3C;

#include "../shared/rock_08/func_800EFA10.c"

// clang-format off
#define func_800EF304 func_800EFA90
#define D_800F78E8 D_800F5D80
#include "../shared/rock_03/func_800EF304.c"
#undef func_800EF304
#undef D_800F78E8

#define func_800EF4D4 func_800EFC60
#define D_800F7900 D_800F5D98
#include "../shared/rock_03/func_800EF4D4.c"
#undef func_800EF4D4
#undef D_800F7900
// clang-format on

#define func_80048DC8 func_800EFD04
#define D_80077BC0 D_800F5D84
#include "../shared/d1000/func_80048DC8.c"
#undef func_80048DC8
#undef D_80077BC0

#define func_80041AB8 func_800EFD50
#define D_80075FD8 D_800F5D90
#define FAMILY_FIELD 5
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8
#undef FAMILY_FIELD

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EFD8C(void) {
    ZeroObjectState();
}

// clang-format off
#define func_800EF620 func_800EFDAC
#define func_800EF4D4 func_800EFC60
#define func_800EF76C func_800EFEF8
#include "../shared/rock_03/func_800EF620.c"
#undef func_800EF620
#undef func_800EF4D4
#undef func_800EF76C
// clang-format on

#define func_800EF6D4 func_800EFE60
#define background_objects background_objects
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
s32 func_8002CCB0();
void move_object();
extern struct X4_BackgroundObj background_objects[3];

void func_800EFE60(void* arg0) {
    animate_object();
    ((void (*)(s32))move_object)((s32)arg0);
    if (M2C_FIELD(arg0, s16*, 0xA) >= background_objects[0].x_pos.i.hi - 0x10 &&
        background_objects[0].y_pos.i.hi + 0x100 >=
            M2C_FIELD(arg0, s16*, 0xE) &&
        is_off_screen(arg0, 0x150, 0x30) == 0) {
        func_8002CCB0(arg0, 0x20, 0x20);
        return;
    }
    M2C_FIELD(arg0, s8*, 4) = 2;
}
#undef func_800EF6D4
#undef background_objects

#include "../shared/commander_yammark/func_800EFEF8.c"

// clang-format off
INCLUDE_ASM("rock_08/nonmatchings/EF534", func_800EFF9C);
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"
#include "mmx6/rock_08.h"

#define FLD(p, type, off) (*(type*)((u8*)(p) + (off)))

s32 play_sound();
s32 func_8002CCB0();
s32 random_byte();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
extern M2C_UNK D_8007433C;
extern void (*D_800F5F40[])(void*);
extern s32 D_800F6AF4;

#include "../shared/rock_08/func_800F0200.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define FLD(p, type, off) (*(type*)((u8*)(p) + (off)))

void* enemy_slot_alloc();
s32 ZeroObjectState();
s32 func_8002CCB0();
extern struct X4_EngineObj g_playthrough_state;
extern s32 D_800F6AF4;

#include "../shared/rock_08/func_800F063C.c"

#include "../shared/rock_08/func_800F0794.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_08.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
void animate_object();
M2C_UNK open_text_box(M2C_UNK, M2C_UNK, M2C_UNK);
void move_object();
s32 random_byte();
extern struct X4_EngineObj g_playthrough_state;

#include "../shared/rock_08/func_800F09B4.c"

#include "common.h"
#include "mmx6/globals.h"
#include "mmx6/rock_08.h"
#define M2C_UNK s32

#define OUB(p, o) (*(u8*)((u8*)(p) + (o)))
#define OH(p, o) (*(s16*)((u8*)(p) + (o)))
#define OW(p, o) (*(s32*)((u8*)(p) + (o)))

s32 play_sound();
s32 set_animation();
void animate_object();
void move_object();
s32 random_byte();

#include "../shared/rock_08/func_800F0AB0.c"

// clang-format off
#include "../shared/rock_08/func_800F0BD4.c"
// clang-format on

#include "common.h"
#define M2C_UNK s32

#define FLD(p, type, off) (*(type*)((u8*)(p) + (off)))

void animate_object();
s32 random_byte();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
extern u8 D_800F6288[][4];

void func_800F12D4(void* arg0) {
    void* parent;
    s8 t;
    s32 r;

    parent = FLD(arg0, void*, 0x7C);
    FLD(arg0, s32, 0x8C) = check_enemy_hits(arg0);
    if (FLD(arg0, s32, 0x8C) < 0) {
        FLD(arg0, u8, 0x5) = 2;
        FLD(arg0, s16, 0x90) = 0x3C;
        FLD(parent, u8, 0x7) = 1;
        return;
    }
    func_80030ECC(arg0);
    if (FLD(parent, s8, 0x5) != 8) {
        if (FLD(parent, u8, 0x15) != 0) {
            FLD(arg0, s16, 0xA) = FLD(parent, s16, 0xA) +
                                  (s8)((u8*)D_800F6288)[FLD(arg0, s8, 0x2) * 4];
        } else {
            FLD(arg0, s16, 0xA) = FLD(parent, s16, 0xA) -
                                  (s8)((u8*)D_800F6288)[FLD(arg0, s8, 0x2) * 4];
        }
    }
    if (FLD(parent, s8, 0x5) != 0xA && FLD(parent, s8, 0x4) != 2) {
        {
            u8* p = (u8*)D_800F6288;
            p -= -(FLD(arg0, s8, 0x2) * 4);
            FLD(arg0, s16, 0xE) = FLD(parent, s16, 0xE) - (s8)p[3];
        }
    }
    FLD(arg0, u8, 0x15) = FLD(parent, u8, 0x15);
    if (FLD(parent, s8, 0x5) == 3) {
        FLD(arg0, u8, 0x4) = 2;
        return;
    }
    t = FLD(parent, s8, 0x45);
    if (t == 1) {
        animate_object(arg0);
    } else if (t == 2) {
        r = random_byte();
        FLD(arg0, u8, 0x6) = 0;
        FLD(arg0, u8, 0x5) = (u32)r % 3 + 3;
    }
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049EBC(void*, M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK D_800F629C;
extern M2C_UNK D_800F62A4;

#include "../shared/rock_08/func_800F1470.c"

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
extern s16 D_800970AA;
extern s16 D_800F6AFA;

#include "../shared/rock_08/func_800F15E8.c"

#include "common.h"
#include "mmx6/rock_08.h"
#define M2C_UNK s32

#define FLD(p, type, off) (*(type*)((u8*)(p) + (off)))

void animate_object();
void move_object();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
extern s16 D_800F6AFA;

#include "../shared/rock_08/func_800F1728.c"

#include "common.h"
#include "mmx6/rock_08.h"
#define M2C_UNK s32

#define FLD(p, type, off) (*(type*)((u8*)(p) + (off)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
void animate_object();
M2C_UNK apply_object_motion();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
extern s16 D_800F6AFA;

#include "../shared/rock_08/func_800F180C.c"

#include "common.h"
#include "mmx6/rock_08.h"
#define M2C_UNK s32

#define FLD(p, type, off) (*(type*)((u8*)(p) + (off)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
void animate_object();
M2C_UNK apply_object_motion();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
extern s16 D_800F6AFA;

#include "../shared/rock_08/func_800F19BC.c"

#include "../shared/rock_08/func_800F1AEC.c"
