// clang-format off
#include "../shared/rock_10/func_800F4B9C.c"

INCLUDE_RODATA("rock_10/nonmatchings/F4B9C", D_800E9E28);

#define func_800FA924 func_800F4D7C
#define func_800FBAAC func_800F5F04
#define func_800FF9AC func_800F9E04
#include "../shared/rock_39/func_800FA924.c"
#undef func_800FA924
#undef func_800FBAAC
#undef func_800FF9AC
// clang-format on

#include "../shared/rock_10/func_800F4F9C.c"

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void move_object();
extern M2C_UNK D_8007433C;
extern struct X4_PlayerObj g_Player;
extern s32 D_800FD004;

#include "../shared/rock_10/func_800F50A0.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
s32 set_animation();
s32 random_byte();
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];
extern M2C_UNK D_800FC734;
extern M2C_UNK D_800FC738;
#include "../shared/rock_10/func_800F5208.c"

#include "../shared/rock_10/func_800F5378.c"

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
void move_object();
extern M2C_UNK D_8007433C;
extern struct X4_BackgroundObj background_objects[3];

#define OFS_X M2C_FIELD(arg0, s16*, 0x84)
#define OFS_Y M2C_FIELD(arg0, s16*, 0x86)
#define ABS(x) ((x) < 0 ? -(x) : (x))

#include "../shared/rock_10/func_800F55A0.c"

#undef OFS_X
#undef OFS_Y
#undef ABS

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void set_boss_level();
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
void func_800F74D8(void* arg0, s16 arg1, s16 arg2, u8 arg3);
extern struct X4_BackgroundObj background_objects[3];
extern struct X4_EngineObj g_playthrough_state;
extern u8 D_800E9E28[];

#include "../shared/rock_10/func_800F5880.c"

#include "../shared/rock_10/func_800F5990.c"

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 set_animation();
void move_object();
extern struct X4_BackgroundObj background_objects[3];

#define ABS_LT7(d) (((d) < 0 ? -(d) : (d)) < 7)

#include "../shared/rock_10/func_800F5AF0.c"

// clang-format off
#include "../shared/rock_10/func_800F5D58.c"

#include "../shared/rock_10/func_800F5F04.c"
// clang-format on

#include "common.h"
#include "psyq/libgte.h"
#include "mmx6/globals.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
extern M2C_UNK D_8007433C;
extern struct X4_PlayerObj g_Player;
extern s16 D_80097202;
extern s32 D_800FCF28;
extern s32 D_800FCF2C;
extern s32 D_800FCF30;
extern s32 D_800FCF34;
extern s32 D_800FCF38;
extern s32 D_800FCF3C;

#include "../shared/rock_10/func_800F60AC.c"

#include "../shared/rock_10/func_800F6484.c"

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void move_object();
extern struct X4_BackgroundObj background_objects[3];

#define ABS_LT5(d) (((d) < 0 ? -(d) : (d)) < 5)

#include "../shared/rock_10/func_800F65DC.c"

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void move_object();
extern struct X4_BackgroundObj background_objects[3];

#define ABS_LT5(d) (((d) < 0 ? -(d) : (d)) < 5)

#include "../shared/rock_10/func_800F6794.c"

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void move_object();
extern struct X4_BackgroundObj background_objects[3];

#define ABS_LT5(d) (((d) < 0 ? -(d) : (d)) < 5)

void func_800F6978(struct X4_AnimatedObj* arg0) {
    s32 angle;

    if (arg0->unk15 == 0) {
        s32 dy = arg0->y_pos.i.hi - 0x90;
        s32 dx = arg0->x_pos.i.hi - 0x30;
        angle = ratan2(dy - background_objects[0].y_pos.i.hi,
                       background_objects[0].x_pos.i.hi - dx);
    } else {
        s32 dy = arg0->y_pos.i.hi - 0x90;
        s32 dx = arg0->x_pos.i.hi - 0x110;
        angle = ratan2(dy - background_objects[0].y_pos.i.hi,
                       background_objects[0].x_pos.i.hi - dx);
    }
    arg0->x_vel.val = rcos(angle) << 6;
    arg0->y_vel.val = rsin(angle) << 6;
    do {
        ((void (*)(struct X4_AnimatedObj*))move_object)(arg0);
    } while (0);
    if (arg0->unk15 == 0) {
        s32 dx = arg0->x_pos.i.hi - 0x30;
        if (ABS_LT5(background_objects[0].x_pos.i.hi - dx)) {
            s32 dy = arg0->y_pos.i.hi - 0x90;
            if (ABS_LT5(background_objects[0].y_pos.i.hi - dy)) {
                arg0->x_pos.i.hi = background_objects[0].x_pos.i.hi + 0x30;
                arg0->y_pos.i.hi = background_objects[0].y_pos.i.hi + 0x90;
                arg0->action_phase++;
            }
        }
    } else {
        s32 dx = arg0->x_pos.i.hi - 0x110;
        if (ABS_LT5(background_objects[0].x_pos.i.hi - dx)) {
            s32 dy = arg0->y_pos.i.hi - 0x90;
            if (ABS_LT5(background_objects[0].y_pos.i.hi - dy)) {
                arg0->x_pos.i.hi = background_objects[0].x_pos.i.hi + 0x110;
                arg0->y_pos.i.hi = background_objects[0].y_pos.i.hi + 0x90;
                arg0->action_phase++;
            }
        }
    }
}

// clang-format off
#define func_800FC704 func_800F6B5C
#define D_80100D18 D_800FCFA4
#define D_80100D28 D_800FCFB4
#include "../shared/rock_39/func_800FC704.c"
#undef func_800FC704
#undef D_80100D18
#undef D_80100D28
// clang-format on

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
void move_object();
extern struct X4_BackgroundObj background_objects[3];

#define OFS_X(p) (((s16*)(p))[0x48])
#define OFS_Y(p) (((s16*)(p))[0x49])

#include "../shared/rock_10/func_800F6D58.c"

#undef OFS_X
#undef OFS_Y

#include "../shared/rock_10/func_800F6F44.c"

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SCR_9C (*(s32**)0x1F80009C)
#define SCR_20 (*(s32**)0x1F800020)

s32 func_8002A47C(s32);
void* func_8002C458();
s8* func_800F77A0(s8*, s32);
extern s16 D_80097202;
#define D_80097202_S16 (*(u16*)&D_80097202)
extern s8 D_800CCEDC;

#include "../shared/rock_10/func_800F71F4.c"
#undef D_80097202_S16
#undef SCR_9C
#undef SCR_20

#include "../shared/rock_10/func_800F74D8.c"

#include "../shared/rock_10/func_800F765C.c"

// clang-format off
#define func_8002BEC4 func_800F77A0
#define D_800950A0 D_80093C98
#define D_80096400 D_800959F8
#define D_800964A0 D_80095A98
#include "../shared/main/func_8002BEC4.c"
#undef func_8002BEC4
#undef D_800950A0
#undef D_80096400
#undef D_800964A0
// clang-format on

#include "../shared/rock_10/func_800F78AC.c"

#define func_80041AB8 func_800F792C
#define D_80075FD8 D_800FCCA8
#define FAMILY_FIELD 5
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8
#undef FAMILY_FIELD

#include "../shared/rock_10/func_800F7968.c"

#define func_800F2FB0 func_800F79F4
#include "../shared/rock_04/func_800F2FB0.c"
#undef func_800F2FB0

#include "../shared/rock_10/func_800F7AE8.c"

#include "../shared/rock_10/func_800F7BF0.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 is_off_screen(void*, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK apply_object_motion();              /* extern */

void func_800F7CD4(void* arg0) {
    u16 temp_v0;

    if (M2C_FIELD(arg0, s8*, 5) == 0) {
        M2C_FIELD(arg0, s8*, 5) = (s8)((u8)M2C_FIELD(arg0, s8*, 5) + 1);
        M2C_FIELD(arg0, u16*, 0x7C) = 0U;
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x28) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0x4200;
    }
    apply_object_motion(arg0);
    if (is_off_screen(arg0, 0x40, 0x40) == 0) {
        temp_v0 = M2C_FIELD(arg0, u16*, 0x7C);
        M2C_FIELD(arg0, u16*, 0x7C) = (u16)(temp_v0 + 1);
        if (temp_v0 & 1) {
            M2C_FIELD(arg0, s8*, 3) = 1;
            return;
        }
        M2C_FIELD(arg0, s8*, 3) = 0;
        return;
    }
    M2C_FIELD(arg0, s8*, 4) = 7;
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F7D70(void) {
    ZeroObjectState();
}

#define func_8003744C func_800F7D90
#define D_80073C1C D_800FCCB4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_10/func_800F7DCC.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
s32 set_animation();
void func_800F9E04(struct X4_AnimatedObj*);
extern s16 D_800970AA;
extern struct X4_BackgroundObj background_objects[3];

#include "../shared/rock_10/func_800F7E24.c"

#include "../shared/rock_10/func_800F7F00.c"

#include "common.h"
#define M2C_UNK s32

s32 set_animation();
M2C_UNK func_800F5D58();
extern M2C_UNK D_8007433C;

#include "../shared/rock_10/func_800F7F70.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
s32 set_animation();
void func_800F9E04(struct X4_AnimatedObj*);
extern struct X4_BackgroundObj background_objects[3];

#include "../shared/rock_10/func_800F7FFC.c"

#define func_8003744C func_800F80D4
#define D_80073C1C D_800FCCC8
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_10/func_800F8110.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
s32 set_animation();
void func_800F9E04(struct X4_AnimatedObj*);
extern struct X4_BackgroundObj background_objects[3];

#include "../shared/rock_10/func_800F815C.c"

#include "../shared/rock_10/func_800F821C.c"

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
s32 set_animation();
s32 random_byte();
void func_800F5F04();
extern s16 D_800970AA;
extern s16 D_80097202;

#include "../shared/rock_10/func_800F8278.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800F5D58(); /* extern */

void func_800F835C(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        func_800F5D58(arg0);
    }
}

#define func_8003744C func_800F838C
#define D_80073C1C D_800FCD14
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_10/func_800F83C8.c"

#include "../shared/rock_10/func_800F8404.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
s32 random_byte();
void func_800F6F44(void* arg0, s32 arg1);

#include "../shared/rock_10/func_800F8464.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
s32 random_byte();
void func_800F6F44(void* arg0, s32 arg1);
extern M2C_UNK D_80074E7C;

#include "../shared/rock_10/func_800F850C.c"

#include "../shared/rock_10/func_800F85C0.c"

#include "../shared/rock_10/func_800F862C.c"

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
s32 set_animation();
extern M2C_UNK D_8007433C;
extern M2C_UNK D_800FC734;
extern M2C_UNK D_800FC738;

#include "../shared/rock_10/func_800F86F8.c"

#include "../shared/rock_10/func_800F8794.c"

// clang-format off
#define func_80042214 func_800F8848
#define func_800429D4 func_800F5D58
#include "../shared/main/func_80042214.c"
#undef func_80042214
#undef func_800429D4
// clang-format on

#define func_8003744C func_800F8884
#define D_80073C1C D_800FCD3C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800F83C8 func_800F88C0
#include "../shared/rock_10/func_800F83C8.c"
#undef func_800F83C8

#define func_800F8BB4 func_800F88FC
#define background_objects background_objects
#include "../shared/rock_10/func_800F8BB4.c"
#undef func_800F8BB4
#undef background_objects

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
void func_800F9E04(struct X4_AnimatedObj*);
extern M2C_UNK D_800FC734;
extern M2C_UNK D_800FC738;

#include "../shared/rock_10/func_800F89BC.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
s32 random_byte();
void func_800F9E3C(void*, s32);
extern M2C_UNK D_80074E7C;
extern s32 D_800FD004;

#include "../shared/rock_10/func_800F8A30.c"

#include "common.h"

#define M2C_UNK s32

M2C_UNK func_800F5D58(); /* extern */

void func_800F8B1C(void) {
    ((M2C_UNK(*)())func_800F5D58)();
}

#define func_8003744C func_800F8B3C
#define D_80073C1C D_800FCD54
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800F83C8 func_800F8B78
#include "../shared/rock_10/func_800F83C8.c"
#undef func_800F83C8

#include "../shared/rock_10/func_800F8BB4.c"

#include "../shared/rock_10/func_800F8C74.c"

#include "../shared/rock_10/func_800F8CE0.c"

#include "../shared/rock_10/func_800F8D4C.c"

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
s32 random_byte();
extern M2C_UNK D_80074E7C;
extern M2C_UNK D_800FC740;
extern M2C_UNK D_800FC744;

#include "../shared/rock_10/func_800F8DAC.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
s32 random_byte();
void func_800F71F4(void* arg0);
extern M2C_UNK D_80074E7C;

#include "../shared/rock_10/func_800F8EB0.c"

#include "../shared/rock_10/func_800F8F60.c"

#include "../shared/rock_10/func_800F8FD0.c"

// clang-format off
#define func_80042214 func_800F903C
#define func_800429D4 func_800F5D58
#include "../shared/main/func_80042214.c"
#undef func_80042214
#undef func_800429D4
// clang-format on

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern M2C_UNK D_8007433C;
extern M2C_UNK D_800FC734;
extern M2C_UNK D_800FC738;

void func_800F9078(void* arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8*, 0x45);
    if (temp_v1 == 1) {
        M2C_FIELD(arg0, s8*, 0x8E) = temp_v1;
        M2C_FIELD(arg0, M2C_UNK**, 0x58) = &D_8007433C;
        M2C_FIELD(arg0, s8*, 0x60) = 0xA;
        M2C_FIELD(arg0, M2C_UNK**, 0x50) = &D_800FC734;
        M2C_FIELD(arg0, M2C_UNK**, 0x54) = &D_800FC738;
        M2C_FIELD(arg0, s16*, 0x7C) = 0x1E;
        M2C_FIELD(arg0, s8*, 6) = 9;
    }
}

#define func_8003744C func_800F90CC
#define D_80073C1C D_800FCD84
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800F83C8 func_800F9108
#include "../shared/rock_10/func_800F83C8.c"
#undef func_800F83C8

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
void func_800F9E04(struct X4_AnimatedObj*);
extern struct X4_BackgroundObj background_objects[3];

#include "../shared/rock_10/func_800F9144.c"

#include "../shared/rock_10/func_800F9204.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
s32 random_byte();
void func_800F74D8(void* arg0, s16 arg1, s16 arg2, u8 arg3);
void func_800F765C(void* arg0, u8 arg1);
extern M2C_UNK D_80074E7C;

#include "../shared/rock_10/func_800F9274.c"

#include "../shared/rock_10/func_800F9370.c"

#include "../shared/rock_10/func_800F93C4.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800F5D58(); /* extern */

void func_800F942C(void* arg0) {
    M2C_FIELD(arg0, s8*, 0x16) = 5;
    func_800F5D58(arg0);
}

#define func_8003744C func_800F9450
#define D_80073C1C D_800FCDA8
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8003D308(M2C_UNK, M2C_UNK); /* extern */

void func_800F948C(void* arg0) {
    func_8003D308(0x14, 0x40);
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "../shared/rock_10/func_800F94C4.c"

#include "../shared/rock_10/func_800F955C.c"

#include "../shared/rock_10/func_800F95CC.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void func_800F5F04();

#include "../shared/rock_10/func_800F9614.c"

#include "../shared/rock_10/func_800F9668.c"

#define func_800F4BA8 func_800F96DC
#include "../shared/rock_04/func_800F4BA8.c"
#undef func_800F4BA8

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_80040498(); /* extern */

void func_800F9720(void* arg0) {
    if (func_80040498() == 0) {
        M2C_FIELD(arg0, s16*, 0x7E) = 3;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#define func_800F4D48 func_800F975C
#include "../shared/rock_04/func_800F4D48.c"
#undef func_800F4D48

#include "common.h"

#define M2C_UNK s32

M2C_UNK func_8003D330();       /* extern */
s32 func_800F5D58(void* arg0); /* extern */

void func_800F97E0(s32 arg0) {
    func_8003D330();
    func_800F5D58(arg0);
}

#define func_8003744C func_800F980C
#define D_80073C1C D_800FCDD4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
extern s16 D_800970AA;
extern M2C_UNK D_800FC734;
extern M2C_UNK D_800FC738;
extern M2C_UNK D_800FC73C;

#include "../shared/rock_10/func_800F9848.c"

#include "../shared/rock_10/func_800F990C.c"

#define func_80041FB0 func_800F99C8
#include "../shared/main/func_80041FB0.c"
#undef func_80041FB0

#include "common.h"

#define M2C_UNK s32

M2C_UNK func_800F5D58(); /* extern */

void func_800F99FC(void) {
    ((M2C_UNK(*)())func_800F5D58)();
}

#include "../shared/rock_10/func_800F9A1C.c"

#include "../shared/rock_10/func_800F9A80.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F6F44(void* arg0, s32 arg1); /* extern */

void func_800F9ADC(void* arg0) {
    s8 temp_v1;

    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        temp_v1 = M2C_FIELD(arg0, s8*, 2);
        switch (temp_v1) { /* irregular */
        case 16:
            func_800F6F44(arg0, 0x10);
            break;
        case 17:
            func_800F6F44(arg0, 0x11);
            break;
        case 18:
            func_800F6F44(arg0, 0x12);
            break;
        case 19:
            func_800F6F44(arg0, 0x13);
            break;
        }
        M2C_FIELD(arg0, s16*, 0x7C) = 0x1E;
        M2C_FIELD(arg0, u8*, 5) = (u8)(M2C_FIELD(arg0, u8*, 5) + 1);
    }
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
extern M2C_UNK D_800FC748;
extern M2C_UNK D_800FC74C;
extern M2C_UNK D_800FC750;
extern M2C_UNK D_800FC754;

#include "../shared/rock_10/func_800F9BA4.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F9C90(void* arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void**, 0x80), s8*, 7) == 2) {
        M2C_FIELD(arg0, u8*, 5) = (u8)(M2C_FIELD(arg0, u8*, 5) + 1);
    }
}

#include "../shared/rock_10/func_800F9CC4.c"

#include "common.h"

extern s16 D_80097202;
#define D_80097202 (*(u16*)&D_80097202)

void func_800F9D18(u8* arg0) {
    u8* p = *(u8**)(arg0 + 0x80);
    u16 g = D_80097202;
    s32 t = *(u16*)(p + 0xA) - g;

    t -= 0x140;
    *(s16*)(arg0 + 0xA) = g - t;
    *(u16*)(arg0 + 0xE) = *(u16*)(p + 0xE);
}
#undef D_80097202

#include "../shared/rock_10/func_800F9D48.c"

#include "../shared/rock_10/func_800F9DA8.c"

#define func_800F32A8 func_800F9E04
#include "../shared/rock_08/func_800F32A8.c"
#undef func_800F32A8

#include "common.h"

void func_800F9E34(void) {
}

#include "../shared/rock_10/func_800F9E3C.c"

#include "../shared/rock_10/func_800F9EE4.c"

#define func_800F54B8 func_800F9FA4
#include "../shared/rock_04/func_800F54B8.c"
#undef func_800F54B8

#define func_80048DC8 func_800F9FE4
#define D_80077BC0 D_800FCF40
#include "../shared/d1000/func_80048DC8.c"
#undef func_80048DC8
#undef D_80077BC0

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 is_off_screen(void*, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK apply_object_motion();              /* extern */

void func_800FA030(void* arg0) {
    u16 temp_v0;

    if (M2C_FIELD(arg0, s8*, 5) == 0) {
        M2C_FIELD(arg0, s8*, 5) = (s8)((u8)M2C_FIELD(arg0, s8*, 5) + 1);
        M2C_FIELD(arg0, u16*, 0x88) = 0U;
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x28) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0x4200;
    }
    apply_object_motion(arg0);
    if (is_off_screen(arg0, 0x40, 0x40) == 0) {
        temp_v0 = M2C_FIELD(arg0, u16*, 0x88);
        M2C_FIELD(arg0, u16*, 0x88) = (u16)(temp_v0 + 1);
        if (temp_v0 & 1) {
            M2C_FIELD(arg0, s8*, 3) = 1;
            return;
        }
        M2C_FIELD(arg0, s8*, 3) = 0;
        return;
    }
    M2C_FIELD(arg0, s8*, 4) = 3;
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800FA0CC(void) {
    ZeroObjectState();
}

#define func_8003744C func_800FA0EC
#define D_80073C1C D_800FCF6C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32

void move_object();
extern s16 D_80097202;

#include "../shared/rock_10/func_800FA128.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void move_object();
extern s16 D_80097202;

#include "../shared/rock_10/func_800FA1B4.c"

#include "common.h"

s32 random_byte();

#define M2C_UNK s32
void move_object();
#include "../shared/rock_10/func_800FA230.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void move_object();
extern s16 D_80097202;

#include "../shared/rock_10/func_800FA2B0.c"

#define func_8003744C func_800FA340
#define D_80073C1C D_800FCF80
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_10/func_800FA37C.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800FA3D4(void* arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), s8*, 6) == 8) {
        M2C_FIELD(arg0, s32*, 0x50) = 0;
        M2C_FIELD(arg0, s32*, 0x54) = 0;
        M2C_FIELD(arg0, s8*, 3) = 0;
        M2C_FIELD(arg0, s8*, 4) = 3;
    }
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800FA408(void* arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), s8*, 7) = 4;
    M2C_FIELD(arg0, s32*, 0x50) = 0;
    M2C_FIELD(arg0, s32*, 0x54) = 0;
    M2C_FIELD(arg0, s8*, 3) = 0;
    M2C_FIELD(arg0, s8*, 4) = 3;
}

#define func_8003744C func_800FA42C
#define D_80073C1C D_800FCF94
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

s32 random_byte();
extern s16 D_80097202;
#define D_80097202 (*(u16*)&D_80097202)

void func_800FA468(u8* arg0) {
    u16 temp_a0;

    if (arg0[0x15] == 0) {
        arg0[0x94] = 0;
    } else {
        arg0[0x94] = 1;
    }
    {
        s32 a = *(u16*)(arg0 + 0xA);
        s32 g = D_80097202;
        s32 d;
        temp_a0 = *(u16*)(arg0 + 0xE);
        *(s32*)(arg0 + 0x84) = 0;
        d = (a - g) - 0x140;
        *(s16*)(arg0 + 0x88) = g - d;
    }
    *(u16*)(arg0 + 0x8A) = temp_a0;
    if (random_byte(temp_a0) & 1) {
        *(s32*)(arg0 + 0x84) = 0;
    } else {
        *(s32*)(arg0 + 0x84) = 0xF;
    }
    if (!(random_byte() & 1)) {
        *(s32*)(arg0 + 0x84) |= 0xF0;
    }
    arg0[7] = 0;
    arg0[6]++;
}
#undef D_80097202

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800FA51C(struct ObjectHeader* arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), s8*, 7) = 4;
    arg0->on_screen = 0;
    arg0->state = 3;
}

#include "common.h"
#include "mmx6/x4.h"

extern s16 D_80097202;
#define D_80097202 (*(u16*)&D_80097202)

void func_800FA538(struct X4_MainObj* self) {
    struct X4_MainObj* p;

    p = *(struct X4_MainObj**)((u8*)self + 0x8C);
    {
        s32 d = (p->x_pos.u.hi - D_80097202) - 0x140;
        self->x_pos.i.hi = D_80097202 - d;
    }
    self->y_pos.i.hi = p->y_pos.i.hi;
    self->animation_step.fields.frame_index =
        p->animation_step.fields.frame_index;
    self->on_screen = p->on_screen;
    if (p->unk15 == 0) {
        self->unk15 = 0x40;
    } else {
        self->unk15 = 0;
    }
    if (p->state != 1) {
        self->state = 3;
    }
}
#undef D_80097202

#include "../shared/rock_10/func_800FA5BC.c"

#include "common.h"

#define M2C_UNK s32

void move_object(); /* extern */

void func_800FA61C(void) {
    ((M2C_UNK(*)())move_object)();
}

#include "common.h"

void func_800FA63C(void) {
}

#include "../shared/rock_10/func_800FA644.c"

#include "../shared/rock_10/func_800FA710.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800FA798(void) {
    ZeroObjectState();
}

#include "../shared/rock_10/func_800FA7B8.c"

#include "../shared/rock_10/func_800FA81C.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800FA89C(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        M2C_FIELD(arg0, s8*, 3) = 0;
        M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
    }
}

#define func_80041AB8 func_800FA8C4
#define D_80075FD8 D_800FCFD4
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

// clang-format off
INCLUDE_ASM("rock_10/nonmatchings/F4B9C", D_800FA900);
// clang-format on
