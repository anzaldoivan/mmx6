// clang-format off
INCLUDE_ASM("rock_27/nonmatchings/E9860", D_800E9860);
// clang-format on

#define func_800E98C0 func_800E987C
#define D_800F3CF8 D_800EB40C
#include "../shared/rock_05/func_800E98C0.c"
#undef func_800E98C0
#undef D_800F3CF8

// clang-format off
#define func_800E9A04 func_800E99C0
#define D_800F3CD0 D_800EB3E4
#include "../shared/rock_05/func_800E9A04.c"
#undef func_800E9A04
#undef D_800F3CD0

#define func_800E9B6C func_800E9B28
#define D_800F3CD0 D_800EB3E4
#include "../shared/rock_05/func_800E9B6C.c"
#undef func_800E9B6C
#undef D_800F3CD0
// clang-format on

#define func_80041AB8 func_800E9C78
#define D_80075FD8 D_800EB400
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

// clang-format off
#define func_800E9CF8 func_800E9CB4
#define D_800F3CBC D_800EB3D0
#include "../shared/rock_05/func_800E9CF8.c"
#undef func_800E9CF8
#undef D_800F3CBC
// clang-format on

#include "common.h"

#define M2C_UNK s32

s32 func_8002CA54(); /* extern */

void func_800E9D7C(void) {
    func_8002CA54();
}

#include "common.h"

void func_800E9D9C(void) {
}

#define func_8003744C func_800E9DA4
#define D_80073C1C D_800EB42C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800E9E24 func_800E9DE0
#include "../shared/rock_05/func_800E9E24.c"
#undef func_800E9E24

#define func_800E9E80 func_800E9E3C
#include "../shared/rock_05/func_800E9E80.c"
#undef func_800E9E80

#define func_8003744C func_800E9E68
#define D_80073C1C D_800EB41C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800E9EE8 func_800E9EA4
#include "../shared/rock_05/func_800E9EE8.c"
#undef func_800E9EE8

// clang-format off
#define func_800E9FD4 func_800E9F90
#define D_800F3CD0 D_800EB3E4
#include "../shared/rock_05/func_800E9FD4.c"
#undef func_800E9FD4
#undef D_800F3CD0

#define func_800EA07C func_800EA038
#define rock_05_RODATA_START rock_27_RODATA_START
#define D_800F3D24 D_800EB438
#define D_800F3D28 D_800EB43C
#define D_800F3D44 D_800EB458
#include "../shared/rock_05/func_800EA07C.c"
#undef func_800EA07C
#undef rock_05_RODATA_START
#undef D_800F3D24
#undef D_800F3D28
#undef D_800F3D44
// clang-format on

#define func_800EA224 func_800EA1E0
#define g_Player g_Player
#include "../shared/rock_05/func_800EA224.c"
#undef func_800EA224
#undef g_Player

#define func_80048DC8 func_800EA390
#define D_80077BC0 D_800EB45C
#include "../shared/d1000/func_80048DC8.c"
#undef func_80048DC8
#undef D_80077BC0

#define func_800EA420 func_800EA3DC
#define D_800F3D58 D_800EB46C
#include "../shared/rock_05/func_800EA420.c"
#undef func_800EA420
#undef D_800F3D58

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EA4D8(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState(); /* extern */

void func_800EA4F8(void* arg0) {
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
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object(); /* extern */
void move_object();    /* extern */

void func_800EA54C(struct MainObj* arg0) {
    arg0->x_speed = 0;
    arg0->y_speed = 0x50000;
    animate_object();
    move_object(arg0);
}

// clang-format off
INCLUDE_ASM("rock_27/nonmatchings/E9860", func_800EA584);

#define func_800EA750 func_800EA70C
#define D_800F3DB4 D_800EB4C8
#define D_800F3DCC D_800EB4E0
#include "../shared/rock_05/func_800EA750.c"
#undef func_800EA750
#undef D_800F3DB4
#undef D_800F3DCC

#define func_800EA8E8 func_800EA8A4
#define D_800F3DBC D_800EB4D0
#include "../shared/rock_05/func_800EA8E8.c"
#undef func_800EA8E8
#undef D_800F3DBC
// clang-format on

#include "common.h"

#define M2C_UNK s32

s32 func_8002CA54(); /* extern */

void func_800EA920(void) {
    func_8002CA54();
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object();                                    /* extern */
M2C_UNK func_80049EBC(void*, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

void func_800EA940(void* arg0) {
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

#define func_800EAA18 func_800EA9D4
#include "../shared/rock_05/func_800EAA18.c"
#undef func_800EAA18

#define func_800EAAA4 func_800EAA60
#include "../shared/rock_05/func_800EAAA4.c"
#undef func_800EAAA4

#define func_800EAADC func_800EAA98
#include "../shared/rock_05/func_800EAADC.c"
#undef func_800EAADC

// clang-format off
INCLUDE_ASM("rock_27/nonmatchings/E9860", D_800EAAE4);
// clang-format on
