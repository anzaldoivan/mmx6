#include "common.h"
#include "mmx6/x4.h"

// clang-format off
#include "../shared/rock_09/func_800F17AC.c"

#include "../shared/rock_09/func_800F1900.c"
// clang-format on

#include "common.h"
#include "psyq/libgte.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

s32 random_byte();
void func_800F14D4(void*, s32);
extern s32 D_800F6ABC;
extern s32 D_800F6AC0;
extern s32 D_800F6AC4;
extern void* D_800F6C08;

#include "../shared/rock_09/func_800F217C.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
void animate_object();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_80049E50(void*);
extern struct X4_PlayerObj g_Player;
extern s16 D_800970AA;
extern s8 D_800CCF5C;
extern s32 D_800F6BF8;
extern s32 D_800F6BFC;
extern void* D_800F6C08;

#include "../shared/rock_09/func_800F2348.c"

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

s32 random_byte();
void func_800F14D4(void*, s32);
extern s32 D_800F6AC8;
extern s32 D_800F6ACC;
extern s16 D_800F6AD8[];
extern s16 D_800F6B18[];
extern void* D_800F6C08;

#include "../shared/rock_09/func_800F257C.c"

#include "common.h"
#include "mmx6/x4.h"

void func_800F14D4(void*, s32);
extern s16 D_800F6AD8[];
extern s16 D_800F6B18[];
extern void* D_800F6C08;

#include "../shared/rock_09/func_800F279C.c"

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

void func_800F14D4(void*, s32);
extern s16 D_800F6AD8[];
extern s16 D_800F6B18[];
extern void* D_800F6C08;

#define OWNER ((struct X4_MainObj*)D_800F6C08)

#include "../shared/rock_09/func_800F2968.c"

#undef OWNER

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
void animate_object();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
void func_800F14D4(void*, s32);
extern s32 D_800F6AD0;
extern s32 D_800F6AD4;
extern s16 D_800F6BEA;
extern s16 D_800F6BF0;
extern s32 D_800F6BF8;
extern s32 D_800F6BFC;

#include "../shared/rock_09/func_800F2B1C.c"

#include "common.h"
#include "mmx6/x4.h"

void func_800F14D4(void*, s32);
extern s16 D_800F6AD8[];
extern s16 D_800F6B18[];
extern void* D_800F6C08;

#define OWNER ((struct X4_MainObj*)D_800F6C08)

#include "../shared/rock_09/func_800F2C7C.c"

#undef OWNER

#define func_800EB5A0 func_800F2E20
#define D_800F6A84 D_800F69A4
#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_8002F288();
extern void (*D_800F69A4[])(void*);

void func_800F2E20(void* arg0) {
    M2C_FIELD(arg0, s32*, 0x18) = M2C_FIELD(arg0, s32*, 0x8);
    M2C_FIELD(arg0, u8*, 0x3) = 0;
    M2C_FIELD(arg0, s32*, 0x1C) = M2C_FIELD(arg0, s32*, 0xC);
    D_800F69A4[M2C_FIELD(arg0, s8*, 0x4)](arg0);
    func_8002F288(arg0);
}
#undef func_800EB5A0
#undef D_800F6A84

#include "common.h"

void func_800F2E80(void) {
}

#define func_8003744C func_800F2E88
#define D_80073C1C D_800F69D8
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#include "mmx6/globals.h"

#define NULL ((void*)0)
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void* alloc_class3_slot();               /* extern */
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK); /* extern */

void func_800F2EC4(void* arg0) {
    void* temp_v0;

    if (D_800970A5 == 0x14) {
        D_8009723F = 2;
        func_8003D308(0x1D, 0x40);
        M2C_FIELD(arg0, s16*, 0x7C) = 0x28;
        temp_v0 = alloc_class3_slot();
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, s8*, 0) = 1;
            M2C_FIELD(temp_v0, s8*, 1) = 0x18;
            M2C_FIELD(temp_v0, u16*, 0xA) = (u16)M2C_FIELD(arg0, u16*, 0xA);
            M2C_FIELD(temp_v0, u16*, 0xE) = (u16)M2C_FIELD(arg0, u16*, 0xE);
            M2C_FIELD(arg0, void**, 0x80) = temp_v0;
        }
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
void func_800F0434(s8* self, u32 arg1);
extern s16 D_800970AA;

#include "../shared/rock_09/func_800F2F5C.c"

#include "../shared/rock_09/func_800F3014.c"

#include "../shared/rock_09/func_800F30F8.c"

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
void animate_object();
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
M2C_UNK func_80040488(M2C_UNK);
void func_800F0434(s8* self, u32 arg1);

#include "../shared/rock_09/func_800F315C.c"

#include "../shared/rock_09/func_800F3220.c"

#include "../shared/rock_09/func_800F32B0.c"

#include "../shared/rock_09/func_800F3380.c"

#include "common.h"

void func_800F33E4(void) {
}

#define func_800F3380 func_800F33EC
#define D_800F69F8 D_800F69FC
#include "../shared/rock_09/func_800F3380.c"
#undef func_800F3380
#undef D_800F69F8

#include "../shared/rock_09/func_800F3450.c"

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 random_byte();
void func_800F0434(s8* self, u32 arg1);
extern u8 D_800E98C4[];

#include "../shared/rock_09/func_800F3498.c"

#include "../shared/rock_09/func_800F3578.c"

#define func_800F3380 func_800F35DC
#define D_800F69F8 D_800F6A0C
#include "../shared/rock_09/func_800F3380.c"
#undef func_800F3380
#undef D_800F69F8

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
void func_800F0434(s8* self, u32 arg1);
extern s16 D_800970AA;

#include "../shared/rock_09/func_800F3640.c"

#include "../shared/rock_09/func_800F36AC.c"

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

s32 play_sound();
void func_800F0434(s8* self, u32 arg1);
extern s16 D_800970AA;

#define F(T, p, o) (*(T*)((u8*)(p) + (o)))

#include "../shared/rock_09/func_800F371C.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);             /* extern */
s32 play_sound();                                 /* extern */
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

void func_800F37CC(void* arg0) {
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = M2C_FIELD(arg0, s32*, 0x20);
    if (temp_v0 > 0) {
        var_v0 = M2C_FIELD(arg0, u8*, 0x70) & 1;
        if (var_v0 != 0) {
            play_sound(2, 0x3F, arg0);
            start_pad_vibration(3);
            M2C_FIELD(arg0, s32*, 0x20) = 0;
        }
    } else if (temp_v0 < 0) {
        var_v0 = M2C_FIELD(arg0, u8*, 0x70) & 2;
        if (var_v0 != 0) {
            play_sound(2, 0x3F, arg0);
            start_pad_vibration(3);
            M2C_FIELD(arg0, s32*, 0x20) = 0;
        }
    }
    if (M2C_FIELD(arg0, s32*, 0x20) == 0) {
        func_80029478(0x5A, 2, 3);
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, s8*, 6) = 5;
        M2C_FIELD(arg0, u16*, 0x7E) = (u16)(M2C_FIELD(arg0, u16*, 0x7E) + 1);
    }
}

#include "../shared/rock_09/func_800F3870.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);             /* extern */
s32 play_sound();                                 /* extern */
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

void func_800F389C(void* arg0) {
    if (M2C_FIELD(arg0, u8*, 0x70) & 4) {
        play_sound(2, 0x3F, arg0);
        start_pad_vibration(3);
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        func_80029478(0x5A, 2, 3);
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, s8*, 6) = 7;
        M2C_FIELD(arg0, u16*, 0x7E) = (u16)(M2C_FIELD(arg0, u16*, 0x7E) + 1);
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);             /* extern */
s32 play_sound();                                 /* extern */
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

void func_800F3910(void* arg0) {
    if (M2C_FIELD(arg0, u8*, 0x70) & 8) {
        play_sound(2, 0x3F, arg0);
        start_pad_vibration(3);
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0;
        func_80029478(0x5A, 2, 3);
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, s8*, 6) = 5;
        M2C_FIELD(arg0, u16*, 0x7E) = (u16)(M2C_FIELD(arg0, u16*, 0x7E) + 1);
    }
}

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
void func_800F0434(s8* self, u32 arg1);
extern s16 D_800970AA;

#include "../shared/rock_09/func_800F398C.c"

#include "common.h"

void func_800F0434(s8* self, u32 arg1);

#define F(T, p, o) (*(T*)((u8*)(p) + (o)))

#include "../shared/rock_09/func_800F3A14.c"

#include "../shared/rock_09/func_800F3A58.c"

#include "../shared/rock_09/func_800F3AE8.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);             /* extern */
s32 play_sound();                                 /* extern */
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

void func_800F3B50(void* arg0) {
    if (M2C_FIELD(arg0, u8*, 0x70) & 8) {
        play_sound(2, 0x3F, arg0);
        start_pad_vibration(3);
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0;
        func_80029478(0x5A, 2, 3);
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, s8*, 6) = 0xE;
    }
}

#include "../shared/rock_09/func_800F3BC0.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK); /* extern */
s32 play_sound();                     /* extern */

void func_800F3C44(void* arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8*, 0x70);
    if ((temp_v1 & 2) || (temp_v1 & 1)) {
        play_sound(2, 0x3F, arg0);
        start_pad_vibration(3);
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s8*, 6) = 0xC;
        M2C_FIELD(arg0, u16*, 0x7E) = (u16)(M2C_FIELD(arg0, u16*, 0x7E) + 1);
    }
}

#define func_800F3380 func_800F3CB0
#define D_800F69F8 D_800F6A4C
#include "../shared/rock_09/func_800F3380.c"
#undef func_800F3380
#undef D_800F69F8

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
void func_800F0434(s8* self, u32 arg1);
extern s16 D_800970AA;

#define F(T, p, o) (*(T*)((u8*)(p) + (o)))

#include "../shared/rock_09/func_800F3D14.c"

#define func_800F36AC func_800F3D80
#include "../shared/rock_09/func_800F36AC.c"
#undef func_800F36AC

#include "../shared/rock_09/func_800F3DF0.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 D_800F6BE8;

void func_800F3E8C(void* arg0) {
    if (M2C_FIELD(arg0, s16*, 0x7E) >= 4) {
        M2C_FIELD(arg0, s8*, 6) = 6;
        return;
    }
    if (M2C_FIELD(arg0, s16*, 0xA) < D_800F6BE8) {
        M2C_FIELD(arg0, s8*, 0x15) = 0x40;
    } else {
        M2C_FIELD(arg0, s8*, 0x15) = 0;
    }
    M2C_FIELD(arg0, s8*, 6) = 4;
}

#include "../shared/rock_09/func_800F3EE0.c"

#include "../shared/rock_09/func_800F3F5C.c"

#include "../shared/rock_09/func_800F3FE4.c"

#define func_800F3A58 func_800F4028
#define D_800F6924 D_800F6924
#include "../shared/rock_09/func_800F3A58.c"
#undef func_800F3A58
#undef D_800F6924

#define func_800F3380 func_800F40B8
#define D_800F69F8 D_800F6A70
#include "../shared/rock_09/func_800F3380.c"
#undef func_800F3380
#undef D_800F69F8

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
void func_800F0434(s8* self, u32 arg1);
extern s16 D_800970AA;

#define F(T, p, o) (*(T*)((u8*)(p) + (o)))

#include "../shared/rock_09/func_800F411C.c"

#define func_800F36AC func_800F4188
#include "../shared/rock_09/func_800F36AC.c"
#undef func_800F36AC

#define func_800F3DF0 func_800F41F8
#include "../shared/rock_09/func_800F3DF0.c"
#undef func_800F3DF0

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 D_800F6BE8;

void func_800F4294(void* arg0) {
    if (M2C_FIELD(arg0, s16*, 0x7E) >= 4) {
        M2C_FIELD(arg0, s8*, 6) = 6;
        return;
    }
    if (M2C_FIELD(arg0, s16*, 0xA) < D_800F6BE8) {
        M2C_FIELD(arg0, s8*, 0x15) = 0x40;
    } else {
        M2C_FIELD(arg0, s8*, 0x15) = 0;
    }
    M2C_FIELD(arg0, s8*, 6) = 4;
}

#define func_800F3EE0 func_800F42E8
#define D_800F698C D_800F698C
#include "../shared/rock_09/func_800F3EE0.c"
#undef func_800F3EE0
#undef D_800F698C

#define func_800F3F5C func_800F4364
#include "../shared/rock_09/func_800F3F5C.c"
#undef func_800F3F5C

#define func_800F3FE4 func_800F43EC
#include "../shared/rock_09/func_800F3FE4.c"
#undef func_800F3FE4

#define func_800F3A58 func_800F4430
#define D_800F6924 D_800F6924
#include "../shared/rock_09/func_800F3A58.c"
#undef func_800F3A58
#undef D_800F6924

#define func_800F3380 func_800F44C0
#define D_800F69F8 D_800F6A94
#include "../shared/rock_09/func_800F3380.c"
#undef func_800F3380
#undef D_800F69F8

// clang-format off
#define func_800FE160 func_800F4524
#define D_800FEC9C D_800F698C
#define D_800FE82C D_800F651C
#define func_800FA070 func_800F0434
#include "../shared/rock_38/func_800FE160.c"
#undef func_800FE160
#undef D_800FEC9C
#undef D_800FE82C
#undef func_800FA070
// clang-format on

#include "mmx6/version.h"

/* JP deletes func_800F45C0 and func_800F45F8 (jp.version-only.tsv absent rows; the JP table drops both entries). */
#if !(VERSION < VER_US)
#include "../shared/rock_09/func_800F45C0.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F45F8(void* arg0) {
    if (M2C_FIELD(arg0, u8*, 0x70) & 8) {
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}
#endif

#include "../shared/rock_09/func_800F462C.c"

#include "../shared/rock_09/func_800F468C.c"

#define func_80041AB8 func_800F46F0
#define D_80075FD8 D_800F6AA8
#define FAMILY_FIELD 5
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8
#undef FAMILY_FIELD

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
void func_800F0434(s8* self, u32 arg1);

#include "../shared/rock_09/func_800F472C.c"

#include "../shared/rock_09/func_800F47A0.c"

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

void func_800F14D4(void*, s32);
extern s32 D_800F6AB4;
extern s32 D_800F6AB8;
extern void* D_800F6C08;

#include "../shared/rock_09/func_800F48A0.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F4988(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F49A8(void) {
    ZeroObjectState();
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void animate_object();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
extern s16 D_800F6BEA;
extern s32 D_800F6BF8;
extern s32 D_800F6BFC;
#include "../shared/rock_09/func_800F49C8.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F4A70(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();                          /* extern */
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK apply_object_motion();                  /* extern */
extern s32 D_800F6BF8;
extern s32 D_800F6BFC;

#include "../shared/rock_09/func_800F4A90.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F4B10(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F4B30(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();                          /* extern */
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK apply_object_motion();                  /* extern */
extern s32 D_800F6BF8;
extern s32 D_800F6BFC;

void func_800F4B50(void* arg0) {
    if ((D_800F6BF8 != 0) || (D_800F6BFC != 0) ||
        (M2C_FIELD(arg0, s8*, 0x46) == 0)) {
        M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
        return;
    }
    func_8002CCB0(arg0, 0x20, 0x20);
    animate_object(arg0);
    apply_object_motion(arg0);
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F4BD0(void) {
    ZeroObjectState();
}

// clang-format off
INCLUDE_ASM("rock_09/nonmatchings/F17AC", D_800F4BF0);
// clang-format on
