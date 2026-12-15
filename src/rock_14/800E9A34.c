#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

s32 func_80027BA0();
extern struct X4_PlayerObj g_Player;

void func_800E9A34(u8* arg0) {
    s16* p;
    s16 y;

    if (D_800CCEED == 1) {
        p = *(s16**)(arg0 + 0x18);
    } else {
        p = *(s16**)(arg0 + 0x18);
        y = p[7];
        if (D_80097206 < y) {
            return;
        }
        if (g_Player.x_pos.i.hi < p[6]) {
            return;
        }
        if (g_Player.y_pos.i.hi < y + 0x24) {
            return;
        }
    }
    ((void (*)(s32, s32, s32, u8*))func_80027BA0)(0, p[0], p[1], (u8*)(p + 2));
    arg0[4]++;
}

#define func_80041AB8 func_800E9AE0
#define D_80075FD8 D_800ED0A8
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "common.h"

extern u8 D_800ED098[];

void func_800E9B1C(u8* arg0) {
    arg0[0x14] = 0;
    *(u8**)(arg0 + 0x18) = (((s8*)arg0)[2] << 4) + D_800ED098;
    arg0[4] = arg0[4] + 1;
}

#include "common.h"

#define M2C_UNK s32

s32 func_8002C9D4(); /* extern */

void func_800E9B48(void) {
    func_8002C9D4();
}

// clang-format off
#define func_800EACA0 func_800E9B68
#define D_800FBEF8 D_800ED6C8
#define D_800FBF2C D_800ED6FC
#define D_800FBF34 D_800ED704
#define func_800EC728 func_800EB5F0
#include "../shared/rock_11/func_800EACA0.c"
#undef func_800EACA0
#undef D_800FBEF8
#undef D_800FBF2C
#undef D_800FBF34
#undef func_800EC728
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD (*(u8**)0x1F80004C)

void animate_object();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
void func_8002F288();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);
void func_8004E654();
extern u8 D_800ED718[];
extern M2C_UNK D_800ED6F8;

#include "../shared/rock_14/func_800E9CA8.c"

// clang-format off
#define func_800EAF90 func_800E9E58
#define D_800FB26C D_800ECA3C
#define func_800EC7A0 func_800EB668
#include "../shared/rock_11/func_800EAF90.c"
#undef func_800EAF90
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EB1B8 func_800EA080
#define D_800FB26C D_800ECA3C
#define func_800EC7A0 func_800EB668
#include "../shared/rock_11/func_800EB1B8.c"
#undef func_800EB1B8
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EB3D4 func_800EA29C
#define D_800FB26C D_800ECA3C
#define func_800EC7A0 func_800EB668
#include "../shared/rock_11/func_800EB3D4.c"
#undef func_800EB3D4
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EB5E8 func_800EA4B0
#define D_800FB26C D_800ECA3C
#define func_800EC7A0 func_800EB668
#include "../shared/rock_11/func_800EB5E8.c"
#undef func_800EB5E8
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EB7FC func_800EA6C4
#define D_800FB26C D_800ECA3C
#define func_800EC7A0 func_800EB668
#include "../shared/rock_11/func_800EB7FC.c"
#undef func_800EB7FC
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EBA10 func_800EA8D8
#define D_800FB26C D_800ECA3C
#define func_800EC7A0 func_800EB668
#include "../shared/rock_11/func_800EBA10.c"
#undef func_800EBA10
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EBC28 func_800EAAF0
#define D_800FB26C D_800ECA3C
#define func_800EC7A0 func_800EB668
#include "../shared/rock_11/func_800EBC28.c"
#undef func_800EBC28
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EBE50 func_800EAD18
#define D_800FB26C D_800ECA3C
#define func_800EC7A0 func_800EB668
#include "../shared/rock_11/func_800EBE50.c"
#undef func_800EBE50
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EC068 func_800EAF30
#define func_800EC830 func_800EB6F8
#include "../shared/rock_11/func_800EC068.c"
#undef func_800EC068
#undef func_800EC830

#define func_800EC180 func_800EB048
#define D_800FBF9C D_800ED76C
#define D_800FBFA0 D_800ED770
#include "../shared/rock_11/func_800EC180.c"
#undef func_800EC180
#undef D_800FBF9C
#undef D_800FBFA0
// clang-format on

#define func_80041AB8 func_800EB2C4
#define D_80075FD8 D_800ED708
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#define func_80041AB8 func_800EB300
#define D_80075FD8 D_800ED778
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "common.h"

#define M2C_UNK s32

s32 despawn_object(); /* extern */

void func_800EB33C(void) {
    despawn_object();
}

#include "common.h"

#define M2C_UNK s32

s32 func_8002CA54(); /* extern */

void func_800EB35C(void) {
    func_8002CA54();
}

#define func_800EC4B4 func_800EB37C
#include "../shared/rock_11/func_800EC4B4.c"
#undef func_800EC4B4

#define func_8003744C func_800EB404
#define D_80073C1C D_800ED75C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

// clang-format off
#define func_800EC578 func_800EB440
#define func_800EC800 func_800EB6C8
#include "../shared/rock_11/func_800EC578.c"
#undef func_800EC578
#undef func_800EC800
// clang-format on

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define SPAD (*(u8**)0x1F80004C)

s32 set_animation();
void func_800EB6C8(struct X4_MainObj*);
extern struct X4_PlayerObj g_Player;
extern u8 D_800ED700[];
extern u8 D_800ED748[];

#include "../shared/rock_14/func_800EB480.c"

#define func_800EC6AC func_800EB574
#include "../shared/rock_11/func_800EC6AC.c"
#undef func_800EC6AC

#include "common.h"

void func_800EB5E8(void) {
}

#define func_800EC728 func_800EB5F0
#define g_enemies g_enemies
#include "../shared/rock_11/func_800EC728.c"
#undef func_800EC728
#undef g_enemies

#define func_800EC7A0 func_800EB668
#include "../shared/rock_11/func_800EC7A0.c"
#undef func_800EC7A0

#define func_80042C18 func_800EB6C8
#include "../shared/commander_yammark/func_80042C18.c"
#undef func_80042C18

#define func_800EC514 func_800EB6F8
#include "../shared/rock_32/func_800EC514.c"
#undef func_800EC514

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

void func_800EB7C8(void* arg0) {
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
