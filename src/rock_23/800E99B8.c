// clang-format off
#define func_800ECD20 func_800E99B8
#define D_800F6084 D_800F8AA4
#define D_800F608C D_800F8AAC
#define D_800F6090 D_800F8AB0
#include "../shared/rock_09/func_800ECD20.c"
#undef func_800ECD20
#undef D_800F6084
#undef D_800F608C
#undef D_800F6090
#undef g_Player
// clang-format on

#define func_80048DC8 func_800E9B8C
#define D_80077BC0 D_800F8AB4
#include "../shared/d1000/func_80048DC8.c"
#undef func_80048DC8
#undef D_80077BC0

// clang-format off
#define func_800ECF40 func_800E9BD8
#define D_800F4BF0 D_800F7610
#include "../shared/rock_09/func_800ECF40.c"
#undef func_800ECF40
#undef D_800F4BF0
// clang-format on

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */

void func_800E9C84(struct ObjectHeader* arg0) {
    arg0->on_screen = 0;
    despawn_object();
}

#include "common.h"

void func_800E9CA4(void) {
}

#define func_800ED014 func_800E9CAC
#include "common.h"
#define M2C_UNK s32

void move_object();

#define F32(p, o) (*(s32*)((u8*)(p) + (o)))
#define F16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F8(p, o) (*(u8*)((u8*)(p) + (o)))

void func_800E9CAC(void* arg0) {
    s32 v;

    v = F32(arg0, 0x20);
    F32(arg0, 0x80) = v;
    if (v > 0) {
        if (F16(arg0, 0xA) >= F16(arg0, 0x7C) + 0x60) {
            F32(arg0, 0x20) = -v;
        }
    } else if (F16(arg0, 0x7C) - 0x60 >= F16(arg0, 0xA)) {
        F32(arg0, 0x20) = -v;
    }
    if (F32(arg0, 0x20) != F32(arg0, 0x80)) {
        F8(arg0, 0x84) = 0x28;
    }
    if (F8(arg0, 0x84) == 0) {
        move_object((s32)arg0);
        return;
    }
    F8(arg0, 0x84)--;
}
#undef func_800ED014

#define func_800ED0B4 func_800E9D4C
#include "common.h"
#define M2C_UNK s32

s32 set_animation();
void move_object();

#define F32(p, o) (*(s32*)((u8*)(p) + (o)))
#define F16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F8(p, o) (*(u8*)((u8*)(p) + (o)))

void func_800E9D4C(void* arg0) {
    s32 v;

    v = F32(arg0, 0x24);
    F32(arg0, 0x20) = 0;
    F32(arg0, 0x28) = 0;
    F32(arg0, 0x80) = v;
    if (v > 0) {
        if (F16(arg0, 0x7E) - 0x50 >= F16(arg0, 0xE)) {
            F32(arg0, 0x24) = -v;
        }
    } else if (F16(arg0, 0xE) >= F16(arg0, 0x7E) + 0x50) {
        F32(arg0, 0x24) = -v;
    }
    if (F32(arg0, 0x24) != F32(arg0, 0x80)) {
        F8(arg0, 0x84) = 0x28;
    }
    if (F8(arg0, 0x84) == 0) {
        move_object((s32)arg0);
        return;
    }
    if (--F8(arg0, 0x84) == 0) {
        if (F32(arg0, 0x24) > 0) {
            set_animation(arg0, 0);
            return;
        }
        set_animation(arg0, 1);
    }
}

#undef F32
#undef F16
#undef F8
#undef func_800ED0B4

// clang-format off
#define func_800EF13C func_800E9E24
#define D_800F5CBC D_800F8B34
#define D_800F5D28 D_800F8BA0
#include "../shared/rock_08/func_800EF13C.c"
#undef func_800EF13C
#undef D_800F5CBC
#undef D_800F5D28

#define func_800EF340 func_800EA028
#define D_800F5D40 D_800F8BB8
#define D_800F5D38 D_800F8BB0
#define D_800F5D3C D_800F8BB4
#define D_800F5D44 D_800F8BBC
#define D_800F5D54 D_800F8BCC
#include "../shared/rock_08/func_800EF340.c"
#undef func_800EF340
#undef D_800F5D40
#undef D_800F5D38
#undef D_800F5D3C
#undef D_800F5D44
#undef D_800F5D54

#include "../shared/rock_23/func_800EA21C.c"
// clang-format on

#define func_80048DC8 func_800EA3A0
#define D_80077BC0 D_800F8BC0
#include "../shared/d1000/func_80048DC8.c"
#undef func_80048DC8
#undef D_80077BC0

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();     /* extern */
s32 despawn_object(); /* extern */

void func_800EA3EC(struct ObjectHeader* arg0) {
    play_sound(2, 0x54, arg0);
    arg0->on_screen = 0;
    despawn_object(arg0);
}

// clang-format off
#define func_800EF740 func_800EA428
#define D_800F5D08 D_800F8B80
#define D_800F5D18 D_800F8B90
#include "../shared/rock_08/func_800EF740.c"
#undef func_800EF740
#undef D_800F5D08
#undef D_800F5D18

#define func_800EF7B4 func_800EA49C
#define D_800F5D38 D_800F8BB0
#define D_800F5D3C D_800F8BB4
#include "../shared/rock_08/func_800EF7B4.c"
#undef func_800EF7B4
#undef D_800F5D38
#undef D_800F5D3C

#define func_800EF85C func_800EA544
#define D_800F5D40 D_800F8BB8
#define D_800F5D44 D_800F8BBC
#include "../shared/rock_08/func_800EF85C.c"
#undef func_800EF85C
#undef D_800F5D40
#undef D_800F5D44
// clang-format on

#define func_800EF960 func_800EA648
#define g_Player g_Player
#include "../shared/rock_08/func_800EF960.c"
#undef func_800EF960
#undef g_Player

// clang-format off
#define func_800EFA10 func_800EA6F8
#define D_800F5D38 D_800F8BB0
#define D_800F5D3C D_800F8BB4
#include "../shared/rock_08/func_800EFA10.c"
#undef func_800EFA10
#undef D_800F5D38
#undef D_800F5D3C

#define func_800EB56C func_800EA778
#define D_800F6060 D_800F8BE4
#define D_800F6064 D_800F8BE8
#define D_800F6068 D_800F8BEC
#define D_800F6154 D_800F8CD8
#include "../shared/rock_15/func_800EB56C.c"
#undef func_800EB56C
#undef D_800F6060
#undef D_800F6064
#undef D_800F6068
#undef D_800F6154

#define func_800EB6E0 func_800EA8EC
#define D_800F61A8 D_800F8D2C
#define D_800F618C D_800F8D10
#define func_800EC428 func_800EB634
#include "../shared/rock_15/func_800EB6E0.c"
#undef func_800EB6E0
#undef D_800F61A8
#undef D_800F618C
#undef func_800EC428

#define func_800F461C func_800EA9F4
#define D_800FC8D0 D_800F8D6C
#define D_800FC8D8 D_800F8D74
#define func_800F55A8 func_800EB980
#include "../shared/rock_22/func_800F461C.c"
#undef func_800F461C
#undef D_800FC8D0
#undef D_800FC8D8
#undef func_800F55A8
// clang-format on

#define func_800EB950 func_800EAB5C
#define D_800F61F8 D_800F8D7C
#include "../shared/rock_15/func_800EB950.c"
#undef func_800EB950
#undef D_800F61F8

// clang-format off
#define func_800EBAAC func_800EACB8
#define D_800F6224 D_800F8DA8
#define D_800F6228 D_800F8DAC
#include "../shared/rock_15/func_800EBAAC.c"
#undef func_800EBAAC
#undef D_800F6224
#undef D_800F6228
// clang-format on

#define func_800EBC08 func_800EAE14
#include "../shared/rock_15/func_800EBC08.c"
#undef func_800EBC08

#define func_800EA1D8 func_800EAF7C
#define D_800FAA64 D_800F8D18
#include "../shared/d1000/func_800EA1D8.c"
#undef func_800EA1D8
#undef D_800FAA64

#define func_800EBDBC func_800EAFC8
#include "../shared/rock_15/func_800EBDBC.c"
#undef func_800EBDBC

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */
s32 func_8002CA54();  /* extern */

void func_800EB054(struct ObjectHeader* arg0) {
    if (arg0->state == 3) {
        ((M2C_UNK(*)())despawn_object)();
        return;
    }
    func_8002CA54();
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EB094(void* arg0) {
    M2C_FIELD(arg0, u8*, 5) = (u8)M2C_FIELD(arg0, u8*, 0x94);
}

#define func_8003744C func_800EB0A0
#define D_80073C1C D_800F8D48
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800EBED0 func_800EB0DC
#include "../shared/rock_15/func_800EBED0.c"
#undef func_800EBED0

#define func_800EBF3C func_800EB148
#include "../shared/rock_15/func_800EBF3C.c"
#undef func_800EBF3C

#define func_8003744C func_800EB1B0
#define D_80073C1C D_800F8D50
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

// clang-format off
#define func_800EBFE0 func_800EB1EC
#define func_800EC478 func_800EB684
#define func_800EC648 func_800EB854
#include "../shared/rock_15/func_800EBFE0.c"
#undef func_800EBFE0
#undef func_800EC478
#undef func_800EC648
// clang-format on

#define func_800EC0E8 func_800EB2F4
#include "../shared/rock_15/func_800EC0E8.c"
#undef func_800EC0E8

#define func_8003744C func_800EB3C8
#define D_80073C1C D_800F8D58
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800EC1F8 func_800EB404
#include "../shared/rock_15/func_800EC1F8.c"
#undef func_800EC1F8

// clang-format off
#define func_800EC254 func_800EB460
#define func_800EC574 func_800EB780
#include "../shared/rock_15/func_800EC254.c"
#undef func_800EC254
#undef func_800EC574
// clang-format on

#define func_800EC2B0 func_800EB4BC
#include "../shared/rock_15/func_800EC2B0.c"
#undef func_800EC2B0

#define func_8003744C func_800EB504
#define D_80073C1C D_800F8D64
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800EC334 func_800EB540
#include "../shared/rock_15/func_800EC334.c"
#undef func_800EC334

#define func_800EC378 func_800EB584
#include "../shared/rock_15/func_800EC378.c"
#undef func_800EC378

#define func_800EC3C8 func_800EB5D4
#include "../shared/rock_15/func_800EC3C8.c"
#undef func_800EC3C8

#define func_800EC428 func_800EB634
#include "../shared/rock_15/func_800EC428.c"
#undef func_800EC428

// clang-format off
#define func_800EC478 func_800EB684
#define D_800F606C D_800F8BF0
#define D_800F6154 D_800F8CD8
#include "../shared/rock_15/func_800EC478.c"
#undef func_800EC478
#undef D_800F606C
#undef D_800F6154
// clang-format on

#define func_800EC574 func_800EB780
#define D_800F6154 D_800F8CD8
#include "../shared/rock_15/func_800EC574.c"
#undef func_800EC574
#undef D_800F6154

#define func_800EC648 func_800EB854
#define D_800F6154 D_800F8CD8
#include "../shared/rock_15/func_800EC648.c"
#undef func_800EC648
#undef D_800F6154

#define func_80041AB8 func_800EB91C
#define D_80075FD8 D_800F8D8C
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EB958(void) {
    ZeroObjectState();
}

#include "common.h"

void func_800EB978(void) {
}

#define func_800EC774 func_800EB980
#include "../shared/rock_15/func_800EC774.c"
#undef func_800EC774

#define func_80041AB8 func_800EBA28
#define D_80075FD8 D_800F8D9C
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#define func_800EC858 func_800EBA64
#include "../shared/rock_15/func_800EC858.c"
#undef func_800EC858

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();                          /* extern */
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK); /* extern */

void func_800EBAB4(void* arg0) {
    void* temp_v1;

    animate_object();
    temp_v1 = M2C_FIELD(arg0, void**, 0x50);
    if ((M2C_FIELD(temp_v1, s8*, 0) == 0) ||
        (M2C_FIELD(temp_v1, s32*, 0x8C) != 0)) {
        M2C_FIELD(arg0, s8*, 4) = 2;
    }
    M2C_FIELD(arg0, u16*, 0xA) = (u16)M2C_FIELD(temp_v1, u16*, 0xA);
    M2C_FIELD(arg0, u16*, 0xE) = (u16)M2C_FIELD(temp_v1, u16*, 0xE);
    func_8002CCB0(arg0, 0x30, 0x30);
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EBB24(void) {
    ZeroObjectState();
}

#define func_80041AB8 func_800EBB44
#define D_80075FD8 D_800F8DC8
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#define func_800EC974 func_800EBB80
#define D_800F6254 D_800F8DD8
#include "../shared/rock_15/func_800EC974.c"
#undef func_800EC974
#undef D_800F6254

// clang-format off
#define func_800ECA98 func_800EBCA4
#define D_800F622C D_800F8DB0
#define D_800F6234 D_800F8DB8
#include "../shared/rock_15/func_800ECA98.c"
#undef func_800ECA98
#undef D_800F622C
#undef D_800F6234
// clang-format on

#define func_800ECB50 func_800EBD5C
#include "../shared/rock_15/func_800ECB50.c"
#undef func_800ECB50

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EBE1C(void) {
    ZeroObjectState();
}

#include "common.h"

void func_800EBE3C(void) {
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EBE84(void*); /* extern */
M2C_UNK func_800EBF34();   /* extern */

void func_800EBE44(struct ObjectHeader* arg0) {
    if (arg0->state == 0) {
        func_800EBE84(arg0);
        return;
    }
    func_800EBF34();
}

#define func_800ECC78 func_800EBE84
#include "../shared/rock_15/func_800ECC78.c"
#undef func_800ECC78

#define func_800ECD28 func_800EBF34
#define D_80097420 D_80097420
#include "common.h"
#define M2C_UNK s32

void animate_object();
s32 ZeroObjectState();
void func_8002CB50();
void move_object();
#include "mmx6/state.h"

M2C_UNK func_800EBF34(u8* arg0) {
    u8 temp_v1;

    move_object(arg0);
    ((void (*)())animate_object)(arg0);
    if (*(s8*)(arg0 + 0x46) == 0) {
        *(s32*)(arg0 + 0x20) = 0;
        *(s32*)(arg0 + 0x24) = 0;
        arg0[0x54] = 0;
        ZeroObjectState(arg0);
        return;
    }
    temp_v1 = arg0[0x54];
    arg0[3] = 0;
    if (!(temp_v1 & 3) || (temp_v1 & 1)) {
        if ((D_80097420.frame_counter & 1) == *(s8*)(arg0 + 7)) {
            func_8002CB50(arg0);
        }
    } else {
        func_8002CB50(arg0);
    }
}
#undef func_800ECD28
#undef D_80097420

// clang-format off
#define func_800EACA0 func_800EBFD8
#define D_800FBEF8 D_800F8EBC
#define D_800FBF2C D_800F8EF0
#define D_800FBF34 D_800F8EF8
#define func_800EC728 func_800EDA60
#include "../shared/rock_11/func_800EACA0.c"
#undef func_800EACA0
#undef D_800FBEF8
#undef D_800FBF2C
#undef D_800FBF34
#undef func_800EC728

#define func_800E9CA8 func_800EC118
#define D_800ED718 D_800F8F0C
#define D_800ED6F8 D_800F8EEC
#include "../shared/rock_14/func_800E9CA8.c"
#undef func_800E9CA8
#undef D_800ED718
#undef D_800ED6F8

#define func_800EAF90 func_800EC2C8
#define D_800FB26C D_800F8230
#define func_800EC7A0 func_800EDAD8
#include "../shared/rock_11/func_800EAF90.c"
#undef func_800EAF90
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EB1B8 func_800EC4F0
#define D_800FB26C D_800F8230
#define func_800EC7A0 func_800EDAD8
#include "../shared/rock_11/func_800EB1B8.c"
#undef func_800EB1B8
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EB3D4 func_800EC70C
#define D_800FB26C D_800F8230
#define func_800EC7A0 func_800EDAD8
#include "../shared/rock_11/func_800EB3D4.c"
#undef func_800EB3D4
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EB5E8 func_800EC920
#define D_800FB26C D_800F8230
#define func_800EC7A0 func_800EDAD8
#include "../shared/rock_11/func_800EB5E8.c"
#undef func_800EB5E8
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EB7FC func_800ECB34
#define D_800FB26C D_800F8230
#define func_800EC7A0 func_800EDAD8
#include "../shared/rock_11/func_800EB7FC.c"
#undef func_800EB7FC
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EBA10 func_800ECD48
#define D_800FB26C D_800F8230
#define func_800EC7A0 func_800EDAD8
#include "../shared/rock_11/func_800EBA10.c"
#undef func_800EBA10
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EBC28 func_800ECF60
#define D_800FB26C D_800F8230
#define func_800EC7A0 func_800EDAD8
#include "../shared/rock_11/func_800EBC28.c"
#undef func_800EBC28
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EBE50 func_800ED188
#define D_800FB26C D_800F8230
#define func_800EC7A0 func_800EDAD8
#include "../shared/rock_11/func_800EBE50.c"
#undef func_800EBE50
#undef D_800FB26C
#undef func_800EC7A0

#define func_800EC068 func_800ED3A0
#define func_800EC830 func_800EDB68
#include "../shared/rock_11/func_800EC068.c"
#undef func_800EC068
#undef func_800EC830

#define func_800EC180 func_800ED4B8
#define D_800FBF9C D_800F8F60
#define D_800FBFA0 D_800F8F64
#include "../shared/rock_11/func_800EC180.c"
#undef func_800EC180
#undef D_800FBF9C
#undef D_800FBFA0
// clang-format on

#define func_80041AB8 func_800ED734
#define D_80075FD8 D_800F8EFC
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#define func_80041AB8 func_800ED770
#define D_80075FD8 D_800F8F6C
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "common.h"

#define M2C_UNK s32

s32 despawn_object(); /* extern */

void func_800ED7AC(void) {
    ((M2C_UNK(*)())despawn_object)();
}

#include "common.h"

#define M2C_UNK s32

s32 func_8002CA54(); /* extern */

void func_800ED7CC(void) {
    func_8002CA54();
}

#define func_800EC4B4 func_800ED7EC
#include "../shared/rock_11/func_800EC4B4.c"
#undef func_800EC4B4

#define func_8003744C func_800ED874
#define D_80073C1C D_800F8F50
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

// clang-format off
#define func_800EC578 func_800ED8B0
#define func_800EC800 func_800EDB38
#include "../shared/rock_11/func_800EC578.c"
#undef func_800EC578
#undef func_800EC800

#define func_800EB480 func_800ED8F0
#define D_800ED700 D_800F8EF4
#define D_800ED748 D_800F8F3C
#define func_800EB6C8 func_800EDB38
#include "../shared/rock_14/func_800EB480.c"
#undef func_800EB480
#undef D_800ED700
#undef D_800ED748
#undef func_800EB6C8
// clang-format on

#define func_800EC6AC func_800ED9E4
#include "../shared/rock_11/func_800EC6AC.c"
#undef func_800EC6AC

#include "common.h"

void func_800EDA58(void) {
}

#define func_800EC728 func_800EDA60
#define g_enemies g_enemies
#include "../shared/rock_11/func_800EC728.c"
#undef func_800EC728
#undef g_enemies

#define func_800EC7A0 func_800EDAD8
#include "../shared/rock_11/func_800EC7A0.c"
#undef func_800EC7A0

#define func_80042C18 func_800EDB38
#include "../shared/commander_yammark/func_80042C18.c"
#undef func_80042C18

#define func_800EC514 func_800EDB68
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

void func_800EDC38(void* arg0) {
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

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EDCE8(void) {
    ZeroObjectState();
}
