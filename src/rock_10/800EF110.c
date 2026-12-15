#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

// clang-format off
#define func_800EE5CC func_800EF110
#define D_800F77B0 D_800FC178
#define D_800F77B4 D_800FC17C
#define D_800F77B8 D_800FC180
#define D_800F77EC D_800FC1B4
#include "../shared/rock_03/func_800EE5CC.c"
#undef func_800EE5CC
#undef D_800F77B0
#undef D_800F77B4
#undef D_800F77B8
#undef D_800F77EC
// clang-format on

#define func_800EE70C func_800EF250
#define g_Player g_Player
#include "../shared/commander_yammark/func_800EE70C.c"
#undef func_800EE70C
#undef g_Player

#define func_800EE800 func_800EF344
#define D_80097420 D_80097420
#include "../shared/commander_yammark/func_800EE800.c"
#undef func_800EE800
#undef D_80097420

#define func_800EE8C4 func_800EF408
#define background_objects background_objects
#include "../shared/commander_yammark/func_800EE8C4.c"
#undef func_800EE8C4
#undef background_objects

// clang-format off
#define func_800EE9C4 func_800EF508
#define D_80097420 D_80097420
#define D_800F782C D_800FC1F4
#include "../shared/rock_03/func_800EE9C4.c"
#undef func_800EE9C4
#undef D_80097420
#undef D_800F782C

#define func_800EEDB8 func_800EF8FC
#define D_80097420 D_80097420
#define D_800F782C D_800FC1F4
#include "../shared/rock_03/func_800EEDB8.c"
#undef func_800EEDB8
#undef D_80097420
#undef D_800F782C
// clang-format on

#define func_800EA1D8 func_800EFA08
#define D_800FAA64 D_800FC1C0
#include "../shared/d1000/func_800EA1D8.c"
#undef func_800EA1D8
#undef D_800FAA64

// clang-format off
#define func_800EEF10 func_800EFA54
#define D_800F7808 D_800FC1D0
#include "../shared/commander_yammark/func_800EEF10.c"
#undef func_800EEF10
#undef D_800F7808
// clang-format on

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */
s32 func_8002CA54();  /* extern */

void func_800EFAD0(struct ObjectHeader* arg0) {
    if (arg0->state == 2) {
        despawn_object();
        return;
    }
    func_8002CA54();
}

#define func_800EEFCC func_800EFB10
#define g_Player g_Player
#include "../shared/commander_yammark/func_800EEFCC.c"
#undef func_800EEFCC
#undef g_Player

#include "common.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 D_800970AA;

void func_800EFB88(void* arg0) {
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

void func_800EFBD4(void* arg0) {
    if (D_800970AA >= M2C_FIELD(arg0, s16*, 0xA)) {
        M2C_FIELD(arg0, u16*, 0x84) = (u16)D_800970AA;
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, s8*, 5) = 3;
        M2C_FIELD(arg0, s8*, 6) = 0;
    }
}

#define func_8003744C func_800EFC10
#define D_80073C1C D_800FC1E8
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_8003744C func_800EFC4C
#define D_80073C1C D_800FC284
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800EF144 func_800EFC88
#include "../shared/commander_yammark/func_800EF144.c"
#undef func_800EF144

#define func_800EF1E8 func_800EFD2C
#include "../shared/commander_yammark/func_800EF1E8.c"
#undef func_800EF1E8

#define func_800EF27C func_800EFDC0
#define D_80097420 D_80097420
#include "../shared/commander_yammark/func_800EF27C.c"
#undef func_800EF27C
#undef D_80097420

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EFE28(void) {
    ZeroObjectState();
}

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_800EFE48 (*(s32**)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
extern u32* D_80095098;
extern s32 D_800FC29C;
extern s32 D_800FC2A0;
extern s32 D_800FC2A4;
extern s32 D_800FC2A8;
extern s32 D_800FC2AC;
extern s32 D_800FC2B0;
extern s32 D_800FC2B4;
extern s32 D_800FC2B8;
extern s32 D_800FC2BC;
extern s32 D_800FC2C0;
extern s32 D_800FC428;
extern void* D_800FCFF0;
extern void* D_800FCFF4;
extern void* D_800FCFF8;
extern void* D_800FCFFC;

#define F(type, off) M2C_FIELD(self, type*, off)

#include "../shared/rock_10/func_800EFE48.c"

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
void func_8002F288();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);
void func_8004E654();
extern M2C_UNK D_8007433C;
extern s32 D_800FC2AC;
extern s32 D_800FC2C4;
extern s32 D_800FC2C8;
extern s32 D_800FC2CC;
extern M2C_UNK D_800FC45C;
extern void (*D_800FC474[])(void*);
extern void* D_800FCFF0;
extern void* D_800FCFF4;
extern void* D_800FCFF8;
extern void* D_800FCFFC;

#define F(type, off) M2C_FIELD(self, type*, off)

#include "../shared/rock_10/func_800F006C.c"

#include "../shared/rock_10/func_800F0258.c"

#define func_80041AB8 func_800F03F8
#define D_80075FD8 D_800FC460
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "../shared/rock_10/func_800F0434.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */
s32 func_8002CA54();  /* extern */

void func_800F04A0(void* arg0) {
    M2C_FIELD(arg0, s32*, 0x80) = 0;
    M2C_FIELD(arg0, s32*, 0x84) = 0;
    M2C_FIELD(arg0, s32*, 0x88) = 0;
    M2C_FIELD(arg0, s32*, 0x8C) = 0;
    M2C_FIELD(arg0, s32*, 0x94) = 0;
    if (M2C_FIELD(arg0, s8*, 4) == 4) {
        func_8002CA54();
        return;
    }
    despawn_object();
}

#include "common.h"

void func_800F04F0(void) {
}

#define func_8003744C func_800F04F8
#define D_80073C1C D_800FC494
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800F33C4 func_800F0534
#include "../shared/rock_04/func_800F33C4.c"
#undef func_800F33C4

#include "common.h"

s32 func_800F09A0();

#define UB(p, o) (*(u8*)((u8*)(p) + (o)))
#define H(p, o) (*(s16*)((u8*)(p) + (o)))
#define UH(p, o) (*(u16*)((u8*)(p) + (o)))

#include "../shared/rock_10/func_800F0570.c"

#include "../shared/rock_10/func_800F05EC.c"

#define func_8003744C func_800F0648
#define D_80073C1C D_800FC4A0
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_10/func_800F0684.c"

#include "../shared/rock_10/func_800F06B8.c"

#define func_800EA6FC func_800F0710
#include "../shared/commander_yammark/func_800EA6FC.c"
#undef func_800EA6FC

#define func_8003744C func_800F073C
#define D_80073C1C D_800FC4AC
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_10/func_800F0778.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F07AC(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 0x45) == 2) {
        M2C_FIELD(arg0, s8*, 0x8B) = 1;
    }
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        M2C_FIELD(arg0, s16*, 0x7C) = 4;
        M2C_FIELD(arg0, s16*, 0x7E) = 0x1E;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"
#include "mmx6/x4.h"

s32 func_8002D380(void*, void*);
extern struct X4_PlayerObj g_Player;

#define F(type, off) (*(type*)((u8*)arg0 + (off)))

void func_800F07F4(void* arg0) {
    if (--F(s16, 0x7E) == 0) {
        if (F(u8, 0x15) == 0) {
            F(s16, 0xA) -= 6;
        } else {
            F(s16, 0xA) += 6;
        }
        F(u8, 0x81) = func_8002D380(arg0, &g_Player);
        if (F(u8, 0x15) == 0) {
            F(s16, 0xA) += 6;
        } else {
            F(s16, 0xA) -= 6;
        }
        F(u8, 0x6)++;
    }
}
#undef F

#include "../shared/rock_10/func_800F08A8.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F08FC(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 0x45) == 2) {
        M2C_FIELD(arg0, s8*, 0x8B) = 0;
    }
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        M2C_FIELD(arg0, s8*, 5) = 3;
        M2C_FIELD(arg0, s8*, 6) = 0;
    }
}

#include "common.h"

void func_800F0930(void) {
}

#define func_8003744C func_800F0938
#define D_80073C1C D_800FC4C4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

void func_800F0974(void) {
}

#include "common.h"

void func_800F097C(void) {
}

#include "common.h"

void func_800F0984(void) {
}

#include "common.h"

void func_800F098C(void) {
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F0994(void* arg0) {
    M2C_FIELD(arg0, u8*, 5) = (u8)M2C_FIELD(arg0, u8*, 0x94);
}

#define func_800EF764 func_800F09A0
#include "../shared/rock_31/func_800EF764.c"
#undef func_800EF764

#define func_80041AB8 func_800F09C4
#define D_80075FD8 D_800FC4DC
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "common.h"
#include "mmx6/globals.h"

s32 play_sound();
s32 set_animation();
extern s32 D_800FC4D4;
extern s32 D_800FC4D8;

#include "../shared/rock_10/func_800F0A00.c"

#include "../shared/rock_10/func_800F0AB4.c"
