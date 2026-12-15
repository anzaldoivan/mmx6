// clang-format off
#define func_800E98F4 func_800E99D4
#define D_800EF330 D_800F6CBC
#define D_800EF334 D_800F6CC0
#define D_800EF6D8 D_800F7064
#define func_800EAA5C func_800EAB3C
#define func_800EABD0 func_800EACB0
#include "../shared/rock_25/func_800E98F4.c"
#undef func_800E98F4
#undef D_800EF330
#undef D_800EF334
#undef D_800EF6D8
#undef func_800EAA5C
#undef func_800EABD0
// clang-format on

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
s32 set_animation();
void func_800EAB3C(u8* arg0, u8 arg1);
extern u8 D_800F70C4[];
#define SPAD4C (*(u8**)0x1F80004C)

#include "../shared/rock_03/func_800E9B80.c"

#undef SPAD4C

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

s32 set_animation();
extern u8 D_800F6CBC[];
extern u8 D_800F6CC0[];
extern u8 D_800F70C4[];
#define SPAD4C (*(u8**)0x1F80004C)

#include "../shared/rock_03/func_800E9C98.c"

#undef SPAD4C

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

s32 set_animation();
s32 is_off_screen(s32, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
extern struct X4_PlayerObj g_Player;
extern s32 D_800F7154;
extern s32 D_800F7158;
extern s32 D_800F715C;

#include "../shared/rock_03/func_800E9DCC.c"

#include "../shared/commander_yammark/func_800E9EF4.c"

#include "../shared/commander_yammark/func_800EA0B0.c"

#define func_80041AB8 func_800EA264
#define D_80075FD8 D_800F70E0
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#define func_80041AB8 func_800EA2A0
#define D_80075FD8 D_800F7160
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#define func_80041AB8 func_800EA2DC
#define D_80075FD8 D_800F716C
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "../shared/commander_yammark/func_800EA318.c"

#include "common.h"

#define M2C_UNK s32

s32 despawn_object(); /* extern */

void func_800EA404(void) {
    despawn_object();
}

#include "common.h"

#define M2C_UNK s32

s32 func_8002CA54(); /* extern */

void func_800EA424(void) {
    func_8002CA54();
}

#define func_8003744C func_800EA444
#define D_80073C1C D_800F7110
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/commander_yammark/func_800EA480.c"

#include "../shared/commander_yammark/func_800EA4DC.c"

#define func_8003744C func_800EA564
#define D_80073C1C D_800F7118
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/commander_yammark/func_800EA5A0.c"

#define func_8003744C func_800EA5CC
#define D_80073C1C D_800F7124
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/commander_yammark/func_800EA608.c"

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
void func_800EAB3C(u8* arg0, u8 arg1);

#include "../shared/rock_03/func_800EA66C.c"

#include "../shared/commander_yammark/func_800EA6FC.c"

#define func_8003744C func_800EA728
#define D_80073C1C D_800F7130
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/commander_yammark/func_800EA764.c"

#include "../shared/commander_yammark/func_800EA7E4.c"

#define func_8003744C func_800EA834
#define D_80073C1C D_800F7138
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();    /* extern */
s32 set_animation(); /* extern */

void func_800EA870(void* arg0) {
    s8 temp_v1;

    play_sound(2, 6, arg0);
    temp_v1 = M2C_FIELD(arg0, s8*, 2);
    M2C_FIELD(arg0, s32*, 0x68) = 0;
    M2C_FIELD(arg0, s32*, 0x50) = 0;
    M2C_FIELD(arg0, s32*, 0x54) = 0;
    if (temp_v1 == 0) {
        set_animation(arg0, 0x16);
    } else if (temp_v1 == 1) {
        set_animation(arg0, 0x17);
    }
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EA8E8(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        M2C_FIELD(arg0, s16*, 0x7C) = 0x78;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "../shared/commander_yammark/func_800EA910.c"

#define func_8003744C func_800EA93C
#define D_80073C1C D_800F7144
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32

#define SPAD (*(u8**)0x1F80004C)

s32 set_animation();
M2C_UNK apply_object_motion();
void func_800EABF0(u8* arg0, s16 arg1, u8 arg2);

#include "../shared/rock_03/func_800EA978.c"

#include "../shared/commander_yammark/func_800EAA04.c"

#include "common.h"
#define M2C_UNK s32

#define SPAD (*(u8**)0x1F80004C)

s32 set_animation();
M2C_UNK apply_object_motion();
void func_800EABF0(u8* arg0, s16 arg1, u8 arg2);
extern s16 D_800970AA;

#include "../shared/rock_03/func_800EAA78.c"

#include "common.h"

#define M2C_UNK s32

M2C_UNK apply_object_motion(); /* extern */

void func_800EAB14(void) {
    apply_object_motion();
}

#include "common.h"

void func_800EAB34(void) {
}

#include "common.h"

void* alloc_sprite_slot();

#include "../shared/rock_03/func_800EAB3C.c"

#include "../shared/commander_yammark/func_800EABF0.c"

#define func_80042C18 func_800EACB0
#include "../shared/commander_yammark/func_80042C18.c"
#undef func_80042C18

#include "../shared/commander_yammark/func_800EACE0.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EADCC(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EADEC(void) {
    ZeroObjectState();
}

#include "../shared/commander_yammark/func_800EAE0C.c"

#include "../shared/commander_yammark/func_800EAE94.c"

#include "common.h"
#include "mmx6/x4.h"

s32 random_byte();
extern struct X4_BackgroundObj background_objects[3];
extern u16 D_800F729C[];

#define H(p, o) (*(s16*)((u8*)(p) + (o)))
#define UB(p, o) (*(u8*)((u8*)(p) + (o)))
#define UH(p, o) (*(u16*)((u8*)(p) + (o)))

#include "../shared/rock_03/func_800EB0A0.c"

#include "../shared/commander_yammark/func_800EB170.c"

#define func_80041AB8 func_800EB2C8
#define D_80075FD8 D_800F7254
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#define func_80041AB8 func_800EB304
#define D_80075FD8 D_800F7300
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#define func_80041AB8 func_800EB340
#define D_80075FD8 D_800F730C
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define SPAD (*(u8**)0x1F80004C)

s32 set_animation();
void func_800EBABC(u8* arg0, u8 arg1);
extern s32 D_800F7180;
extern s32 D_800F7184;
extern s32 D_800F7234;

#include "../shared/rock_03/func_800EB37C.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void animate_object();
s32 is_off_screen(s32, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_80049E50(void*);
void func_8004E654();
void func_800EBC20(struct X4_MainObj* self);
extern void (*D_800F7264[])(struct X4_MainObj*);

#include "../shared/rock_03/func_800EB490.c"

#include "common.h"

#define M2C_UNK s32

s32 despawn_object(); /* extern */

void func_800EB57C(void) {
    despawn_object();
}

#include "common.h"

#define M2C_UNK s32

s32 func_8002CA54(); /* extern */

void func_800EB59C(void) {
    func_8002CA54();
}

#define func_8003744C func_800EB5BC
#define D_80073C1C D_800F727C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/commander_yammark/func_800EB5F8.c"

#include "../shared/commander_yammark/func_800EB644.c"

#include "../shared/commander_yammark/func_800EB6C4.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EB708(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        M2C_FIELD(arg0, s8*, 5) = 3;
        M2C_FIELD(arg0, s8*, 6) = 0;
    }
}

#define func_8003744C func_800EB728
#define D_80073C1C D_800F728C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/commander_yammark/func_800EB764.c"

#define func_8003744C func_800EB7A8
#define D_80073C1C D_800F7294
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/commander_yammark/func_800EB7E4.c"

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32

#define SPAD (*(u8**)0x1F80004C)
#define F16(p, o) (*(s16*)((u8*)(p) + (o)))
#define FU16(p, o) (*(u16*)((u8*)(p) + (o)))
#define F32(p, o) (*(s32*)((u8*)(p) + (o)))
#define FU8(p, o) (*(u8*)((u8*)(p) + (o)))

s32 play_sound();
void func_800EBB70(u8* arg0, u8 arg1);

#include "../shared/rock_03/func_800EB870.c"

#include "common.h"

void func_800EB984(void) {
}

#define func_8003744C func_800EB98C
#define D_80073C1C D_800F72EC
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define SPAD (*(u8**)0x1F80004C)

s32 set_animation();
s32 random_byte();
void func_800EBC20(struct X4_MainObj* self);
extern struct X4_BackgroundObj background_objects[3];
extern s32 D_800F7180;
extern s32 D_800F7184;
extern u16 D_800F72AC[];

#include "../shared/rock_03/func_800EB9C8.c"

#include "../shared/commander_yammark/func_800EBABC.c"

#include "../shared/commander_yammark/func_800EBB70.c"

#define func_80042C18 func_800EBC20
#include "../shared/commander_yammark/func_80042C18.c"
#undef func_80042C18

#include "common.h"
#define M2C_UNK s32

s32 set_animation();
extern s32 D_800F72F8;
extern s32 D_800F72FC;

#include "../shared/rock_03/func_800EBC50.c"

#include "../shared/commander_yammark/func_800EBCEC.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EBD80(void) {
    ZeroObjectState();
}

#include "../shared/commander_yammark/func_800EBDA0.c"

#include "../shared/commander_yammark/func_800EBE14.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EBF4C(void) {
    ZeroObjectState();
}

#include "../shared/commander_yammark/func_800EBF6C.c"

#include "../shared/commander_yammark/func_800EC144.c"

#include "../shared/commander_yammark/func_800EC25C.c"

#include "../shared/commander_yammark/func_800EC300.c"

// clang-format off
INCLUDE_ASM("rock_03/nonmatchings/E9860", func_800EC368);
// clang-format on

#include "common.h"

#define M2C_UNK s32

s32 func_8002CA54(); /* extern */

void func_800EC434(void) {
    func_8002CA54();
}

#include "common.h"

#define M2C_UNK s32

s32 despawn_object(); /* extern */

void func_800EC454(void) {
    despawn_object();
}

#define func_800EC394 func_800EC474
#define D_800EFA9C D_800F7428
#include "../shared/commander_yammark/func_800EC394.c"
#undef func_800EC394
#undef D_800EFA9C

#include "../shared/commander_yammark/func_800EC4BC.c"

#include "../shared/commander_yammark/func_800EC520.c"

#include "../shared/commander_yammark/func_800EC564.c"

#include "../shared/commander_yammark/func_800EC5F4.c"

#include "../shared/commander_yammark/func_800EC66C.c"

#define func_80041AB8 func_800EC6FC
#define D_80075FD8 D_800F7434
#define FAMILY_FIELD 7
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8
#undef FAMILY_FIELD

#include "../shared/commander_yammark/func_800EC738.c"

#include "../shared/commander_yammark/func_800EC7A4.c"

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
void animate_object();
M2C_UNK apply_object_motion();

extern M2C_UNK D_800F73EC;
extern M2C_UNK D_800F73F4;
extern M2C_UNK D_800F73FC;

#define F(type, off) M2C_FIELD(arg0, type*, off)

#include "../shared/rock_03/func_800EC800.c"

#undef F

#include "../shared/commander_yammark/func_800EC8A0.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

s32 set_animation();
s32 is_off_screen(s32, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);
void func_8004E654();
extern M2C_UNK D_800F7690;
extern void (*D_800F76A8[])(void*);

#define G(type, off) (*(type*)((u8*)self + (off)))

#include "../shared/rock_03/func_800EC8F0.c"
#undef G

#include "../shared/commander_yammark/func_800ECA2C.c"

#include "../shared/commander_yammark/func_800ECC38.c"

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
extern s32 D_800741FC[];
extern M2C_UNK D_8007433C;
extern struct X4_PlayerObj g_Player;
extern M2C_UNK D_800F76EC;
extern M2C_UNK D_800F76F0;
extern M2C_UNK D_800F76F4;
extern M2C_UNK D_800F76F8;
extern M2C_UNK D_800F76FC;

#include "../shared/rock_03/func_800ECDD4.c"

#include "../shared/commander_yammark/func_800ED020.c"

#include "../shared/commander_yammark/func_800ED0F4.c"

#include "../shared/commander_yammark/func_800ED220.c"

#include "../shared/commander_yammark/func_800ED2F4.c"

#include "../shared/commander_yammark/func_800ED428.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 ZeroObjectState();
void func_8002CB50();
s32 is_off_screen(s32, M2C_UNK, M2C_UNK);
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);
extern struct X4_BackgroundObj background_objects[3];
extern s32 D_800F7694;
extern void (*D_800F7738[])(void*);

#define F8(p, o) (*(s8*)((u8*)(p) + (o)))
#define FU8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F32(p, o) (*(s32*)((u8*)(p) + (o)))

#include "../shared/rock_03/func_800ED584.c"

// clang-format off
#define func_80050DFC func_800ED704
#define D_80078DD4 D_800F7698
#define func_8002CB50 func_8002F288
#include "../shared/main/func_80050DFC.c"
#undef func_80050DFC
#undef D_80078DD4
#undef func_8002CB50
// clang-format on

#include "common.h"
#include "mmx6/x4.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation(); /* extern */
extern M2C_UNK D_8007479C;
extern struct X4_PlayerObj g_Player;
extern M2C_UNK D_800F7448;
extern M2C_UNK D_800F744C;
extern M2C_UNK D_800F7650;

#include "../shared/rock_03/func_800ED760.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */
s32 func_8002CA54();  /* extern */

void func_800ED830(struct ObjectHeader* arg0) {
    if (arg0->state == 2) {
        despawn_object();
        return;
    }
    func_8002CA54();
}

#define func_8003744C func_800ED870
#define D_80073C1C D_800F76C0
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_8003744C func_800ED8AC
#define D_80073C1C D_800F76CC
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_8003744C func_800ED8E8
#define D_80073C1C D_800F76DC
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/commander_yammark/func_800ED924.c"

#include "../shared/commander_yammark/func_800ED984.c"

#include "../shared/commander_yammark/func_800ED9B8.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();   /* extern */
void animate_object(); /* extern */

void func_800EDA84(void* arg0) {
    animate_object();
    if (M2C_FIELD(arg0, s8*, 0x45) == 2) {
        set_animation(arg0, 0);
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, s8*, 5) = 1;
    }
}

#include "../shared/commander_yammark/func_800EDACC.c"

#include "../shared/commander_yammark/func_800EDB00.c"

#include "../shared/commander_yammark/func_800EDBD4.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();   /* extern */
void animate_object(); /* extern */

void func_800EDC24(void* arg0) {
    animate_object();
    if (M2C_FIELD(arg0, s8*, 0x45) == 2) {
        set_animation(arg0, 0);
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, s8*, 5) = 1;
    }
}

#include "../shared/commander_yammark/func_800EDC6C.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();   /* extern */
void animate_object(); /* extern */

void func_800EDCA4(void* arg0) {
    animate_object();
    if (M2C_FIELD(arg0, s8*, 0x45) == 2) {
        set_animation(arg0, 0);
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, s8*, 5) = 1;
    }
}

#include "common.h"

#define M2C_UNK s32

void animate_object(); /* extern */

void func_800EDCEC(void) {
    animate_object();
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EDD0C(void) {
    ZeroObjectState();
}

// clang-format off
#define func_80050DFC func_800EDD2C
#define D_80078DD4 D_800F7704
#define func_8002CB50 func_8002F288
#include "../shared/main/func_80050DFC.c"
#undef func_80050DFC
#undef D_80078DD4
#undef func_8002CB50
// clang-format on

#include "../shared/commander_yammark/func_800EDD88.c"

#include "../shared/commander_yammark/func_800EDE78.c"

#include "common.h"

#define M2C_UNK s32

void animate_object();                    /* extern */
s32 ZeroObjectState();                    /* extern */
s32 is_off_screen(s32, M2C_UNK, M2C_UNK); /* extern */
void move_object();                       /* extern */

void func_800EDF30(s32 arg0) {
    animate_object();
    move_object(arg0);
    if (is_off_screen(arg0, 0x40, 0x40) == 1) {
        ZeroObjectState(arg0);
    }
}

#define func_8003744C func_800EDF80
#define D_80073C1C D_800F7710
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_8003744C func_800EDFBC
#define D_80073C1C D_800F7724
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/commander_yammark/func_800EDFF8.c"

#include "common.h"
#define M2C_UNK s32

M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);
extern s32 D_800F7694;
extern s32 D_800F7700;

#define F8(p, o) (*(s8*)((u8*)(p) + (o)))
#define FU16(p, o) (*(u16*)((u8*)(p) + (o)))
#define F16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F32(p, o) (*(s32*)((u8*)(p) + (o)))

#include "../shared/rock_03/func_800EE080.c"

#define func_8003744C func_800EE118
#define D_80073C1C D_800F772C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

struct X4_QuadObj* alloc_class6_slot(void);
s32 ZeroObjectState();
extern u8 D_800F7544[][8];
extern u8 D_800F75C4[][8];
extern u8 D_800F7644[][8];
extern u8 D_800F76C4[][8];

#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define SB(p, o) (*(s8*)((u8*)(p) + (o)))
#define H(p, o) (*(s16*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

#define SPAWN(add)                                                             \
    q = alloc_class6_slot();                                                   \
    if (q != NULL) {                                                           \
        u8 a_ = B(self, 0);                                                    \
        q->id = 5;                                                             \
        q->active = a_;                                                        \
        q->unk2 = B(self, 2) + (add);                                          \
    }

#include "../shared/rock_03/func_800EE154.c"

#include "common.h"
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define F16(n) M2C_FIELD(self, s16*, (n))

extern struct X4_PlayerObj g_Player;
extern u16 D_800F7784[];

#include "../shared/rock_03/func_800EE344.c"

#define func_80046C64 func_800EE56C
#define D_800762A0 D_800F77A4
#include "../shared/d1000/func_80046C64.c"
#undef func_80046C64
#undef D_800762A0

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EE5AC(void) {
    ((M2C_UNK(*)())ZeroObjectState)();
}

#include "common.h"
#include "mmx6/x4.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation(); /* extern */
extern struct X4_PlayerObj g_Player;
extern M2C_UNK D_800F77B0;
extern M2C_UNK D_800F77B4;
extern M2C_UNK D_800F77B8;
extern M2C_UNK D_800F77EC;

#include "../shared/rock_03/func_800EE5CC.c"

#include "../shared/commander_yammark/func_800EE70C.c"

#include "../shared/commander_yammark/func_800EE800.c"

#include "../shared/commander_yammark/func_800EE8C4.c"

#include "common.h"
#include "mmx6/x4.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800139A0(M2C_UNK); /* extern */
s32 play_sound();               /* extern */
void func_80029F38();           /* extern */
M2C_UNK func_8002B36C(M2C_UNK); /* extern */
M2C_UNK func_8002B6B0();        /* extern */
extern s8 D_8008EAB0;
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];
#include "mmx6/state.h"
#include "mmx6/globals.h"
extern struct X4_EngineObj g_playthrough_state;
extern s16 D_800F782C[][16];

#include "../shared/rock_03/func_800EE9C4.c"

#include "common.h"
#include "mmx6/x4.h"
#define M2C_UNK s32

void func_8003AD18(void* arg0);
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];
extern struct X4_EngineObj g_playthrough_state;
extern s16 D_800F782C[][16];
#define EEDB8_TBL ((u16*)D_800F782C)

#define F16(p, o) (*(s16*)((u8*)(p) + (o)))
#define FU16(p, o) (*(u16*)((u8*)(p) + (o)))

#include "../shared/rock_03/func_800EEDB8.c"

#define func_800EA1D8 func_800EEEC4
#define D_800FAA64 D_800F77F8
#include "../shared/d1000/func_800EA1D8.c"
#undef func_800EA1D8
#undef D_800FAA64

#include "../shared/commander_yammark/func_800EEF10.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */
s32 func_8002CA54();  /* extern */

void func_800EEF8C(struct ObjectHeader* arg0) {
    if (arg0->state == 2) {
        despawn_object();
        return;
    }
    func_8002CA54();
}

#include "../shared/commander_yammark/func_800EEFCC.c"

#include "common.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 D_800970AA;

void func_800EF044(void* arg0) {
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

void func_800EF090(void* arg0) {
    if (D_800970AA >= M2C_FIELD(arg0, s16*, 0xA)) {
        M2C_FIELD(arg0, u16*, 0x84) = (u16)D_800970AA;
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, s8*, 5) = 3;
        M2C_FIELD(arg0, s8*, 6) = 0;
    }
}

#define func_8003744C func_800EF0CC
#define D_80073C1C D_800F7820
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_8003744C func_800EF108
#define D_80073C1C D_800F78BC
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/commander_yammark/func_800EF144.c"

#include "../shared/commander_yammark/func_800EF1E8.c"

#include "../shared/commander_yammark/func_800EF27C.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EF2E4(void) {
    ((M2C_UNK(*)())ZeroObjectState)();
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32**)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
s32 ZeroObjectState();
s32 random_byte();
extern u32* D_80095098;
extern struct X4_BackgroundObj background_objects[3];
extern s32 D_800F78E8;

#include "../shared/rock_03/func_800EF304.c"

#include "common.h"
#include "mmx6/x4.h"

#define F(p, t, o) (*(t*)((u8*)(p) + (o)))

extern struct X4_PlayerObj g_Player;
extern s8 D_800CCEDC;
extern u8 D_800F7900[];

#include "../shared/rock_03/func_800EF4D4.c"

#define func_80048DC8 func_800EF578
#define D_80077BC0 D_800F78EC
#include "../shared/d1000/func_80048DC8.c"
#undef func_80048DC8
#undef D_80077BC0

#define func_80041AB8 func_800EF5C4
#define D_80075FD8 D_800F78F8
#define FAMILY_FIELD 5
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8
#undef FAMILY_FIELD

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EF600(void) {
    ((M2C_UNK(*)())ZeroObjectState)();
}

#include "common.h"
#include "mmx6/x4.h"

#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#endif

extern struct X4_PlayerObj g_Player;
s32 func_800EF4D4(u32);
void func_800EF76C(void*, s32);

#include "../shared/rock_03/func_800EF620.c"

#include "../shared/commander_yammark/func_800EF6D4.c"

#define func_800EFEF8 func_800EF76C
#include "../shared/commander_yammark/func_800EFEF8.c"
#undef func_800EFEF8

// clang-format off
INCLUDE_ASM("rock_03/nonmatchings/E9860", func_800EF810);
// clang-format on

#include "common.h"
#include "mmx6/globals.h"
#include "mmx6/rock_03.h"
#define M2C_UNK s32

M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
s32 func_80030ECC();
s32 check_enemy_hits(void*);
extern M2C_UNK D_8007433C;
extern void (*D_800F7BE8[])(void*);
extern u32 D_800F7DE0;

#define G(type, off) (*(type*)((u8*)self + (off)))

#include "../shared/rock_03/func_800EFB9C.c"

#undef G

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 random_byte();
extern struct X4_EngineObj g_playthrough_state;
extern u8 D_800F7BA0[][6];
extern u16* D_800F7DF0;
extern s32 D_800F7E04;
extern s32 D_800F7E08;

#include "../shared/rock_03/func_800EFD38.c"

#include "../shared/commander_yammark/func_800EFF18.c"

#include "../shared/commander_yammark/func_800F008C.c"

#define func_800EFF18 func_800F0360
#include "../shared/commander_yammark/func_800EFF18.c"
#undef func_800EFF18

#define func_800F008C func_800F04D4
#include "../shared/commander_yammark/func_800F008C.c"
#undef func_800F008C

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"
#include "mmx6/rock_03.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
extern M2C_UNK D_8007433C;
extern M2C_UNK D_800F7954;
extern u8 D_800F7BA0[][6];

#include "../shared/rock_03/func_800F07A8.c"

#include "../shared/commander_yammark/func_800F09C8.c"

#define func_800F008C func_800F0B0C
#include "../shared/commander_yammark/func_800F008C.c"
#undef func_800F008C

#include "../shared/commander_yammark/func_800F0DE0.c"

#define func_800F09C8 func_800F0F1C
#include "../shared/commander_yammark/func_800F09C8.c"
#undef func_800F09C8

#define func_800F008C func_800F1060
#include "../shared/commander_yammark/func_800F008C.c"
#undef func_800F008C

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32

s32 set_animation();
extern s16 D_800F7DC0;
extern s16 D_800F7DC2;
extern s16 D_800F7DCA;
extern s16 D_800F7DCC;
extern s16 D_800F7DCE;
extern s16 D_800F7DD0;

#define UB(p, o) (*(u8*)((u8*)(p) + (o)))
#define H(p, o) (*(s16*)((u8*)(p) + (o)))
#define W(p, o) (*(s32*)((u8*)(p) + (o)))

#include "../shared/rock_03/func_800F1334.c"

#define func_800F008C func_800F1478
#include "../shared/commander_yammark/func_800F008C.c"
#undef func_800F008C

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_03.h"

s32 play_sound();
s32 set_animation();
extern struct X4_PlayerObj g_Player;
extern u8 D_800F7BA0[][6];
extern s16 D_800F7E40[][4];

#define UB(p, o) (*(u8*)((u8*)(p) + (o)))
#define H(p, o) (*(s16*)((u8*)(p) + (o)))
#define W(p, o) (*(s32*)((u8*)(p) + (o)))

#include "../shared/rock_03/func_800F174C.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void* enemy_slot_alloc();
s32 ZeroObjectState();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
extern struct X4_EngineObj g_playthrough_state;
extern u32 D_800F7DE0;

#define SB(p, o) (*(s8*)((u8*)(p) + (o)))
#define UB(p, o) (*(u8*)((u8*)(p) + (o)))
#define UH(p, o) (*(u16*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

#include "../shared/rock_03/func_800F1904.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"
#include "mmx6/rock_03.h"

extern struct X4_MainObj* D_800F7DEC;
extern u16* D_800F7DF0;
extern s16 D_800F7E20[];

#include "../shared/rock_03/func_800F1A3C.c"

// clang-format off
INCLUDE_ASM("rock_03/nonmatchings/E9860", func_800F1B54);

// clang-format on
