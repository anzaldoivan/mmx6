#define func_80041AB8 func_800E9E4C
#define D_80075FD8 D_800FB350
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

extern struct X4_BackgroundObj background_objects[3];

void func_800E9E88(struct X4_AnimatedObj* arg0) {
    if (D_800CCEED != 0) {
        background_objects[1].unk42 = 0x140;
        background_objects[1].unk4C = 1;
        background_objects[2].unk4 = 5;
        background_objects[2].x_pos.i.hi = background_objects[1].x_pos.i.hi / 4;
        background_objects[2].y_pos.i.hi = 0x1C0;
        background_objects[2].unk4C = 1;
        arg0->state++;
    }
}

#include "common.h"
#include "mmx6/x4.h"

extern struct X4_BackgroundObj background_objects[3];

void func_800E9EF0(void) {
    background_objects[2].x_pos.i.hi = background_objects[1].x_pos.i.hi / 4;
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 set_animation();
s32 func_8002A47C(s32);
extern u32* D_80095098;
extern u8 D_800FA900[];

#define SCRATCH_20 (*(u8**)0x1F800020)

void func_800E9F18(void* arg0) {
    struct X4_VisualObj* obj = arg0;
    u8* tbl;
    s32 a;
    s8 t;

    obj->state = 1;
    obj->unk6 = 0;
    obj->bg_offset = 0;
    obj->animation_table = (u32**)(D_800FA900 + 0xAFC);
    obj->unk40 = D_80095098[func_8002A47C(0x8B)] >> 7;
    obj->unk42 = (func_8002A47C(0x8B) * 4 + 0x20) % 16 |
                 ((func_8002A47C(0x8B) + 8) / 4 + 0x1E0) << 6;
    a = func_8002A47C(0x8B);
    tbl = SCRATCH_20;
    obj->unk3C = tbl + *(s32*)(tbl + a * 4);
    t = obj->unk2;
    if (t == 5) {
        obj->unk16 = t;
    } else {
        obj->unk16 = 0x11;
    }
    set_animation(obj, obj->unk2);
}

#define func_80041AB8 func_800EA02C
#define D_80075FD8 D_800FB41C
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

/* Adapted from sozud/mmx4 @4010f6d src/main/misc/misc_00_static_sprite.c:spawn_common_effect, AGPL-3.0; proven shared with X6 by exact signature 1d1542c14e9b (see THIRD_PARTY.md). */
#include "common.h"
#include "mmx6/x4.h"
void* alloc_sprite_slot();

void func_800EA068(struct X4_MainObj* self, s8 arg1) {
    struct X4_MiscObj* misc;

    misc = alloc_sprite_slot();
    if (misc != NULL) {
        misc->active = 0x41;
        misc->id = 1;
        misc->unk2 = arg1;
        misc->unk15 = self->unk15;
        misc->x_pos = self->x_pos;
        misc->y_pos = self->y_pos;
    }
}

/* Adapted from sozud/mmx4 @4010f6d src/main/misc/misc_01_common_effect.c:common_effect_animate, AGPL-3.0; proven shared with X6 by exact signature ed471c96b830 (see THIRD_PARTY.md). */
#include "common.h"
#include "mmx6/x4.h"
#define M2C_UNK s32
void animate_object();
#define animate_object ((void (*)(struct X4_AnimatedObj*))animate_object)
void func_8002CB50();

void func_800EA0DC(struct X4_MiscObj* self) {
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event != 0) {
        self->state = 2;
    }
    func_8002CB50(BASE_OBJECT(self));
}
#undef animate_object

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EA11C(void) {
    ZeroObjectState();
}

// clang-format off
#include "../shared/rock_10/func_800EA13C.c"

INCLUDE_RODATA("rock_10/nonmatchings/E9860", D_800E987C);

#define func_800EF5B8 func_800EA4CC
#define D_800FC28C D_800FBF48
#define D_800FBCAC D_800FB968
#define D_800FBEA4 D_800FBB60
#define func_800EFAEC func_800EAA00
#include "../shared/rock_22/func_800EF5B8.c"
#undef func_800EF5B8
#undef D_800FC28C
#undef D_800FBCAC
#undef D_800FBEA4
#undef func_800EFAEC
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

void animate_object();
s32 func_80027BA0();
extern s16 D_80097220;
extern u8 D_800FA900[];

#include "../shared/rock_10/func_800EA650.c"

#include "common.h"
#include "mmx6/x4.h"

void func_800ED1CC();
s32 func_80027BA0();
extern struct X4_BackgroundObj background_objects[3];
extern u8 D_800FBEC0[];
extern u8 D_800FBEC8[];
extern u8 D_800FBED0[];
extern u8 D_800FBED8[];
extern u8 D_800FBEE0[];
extern u8 D_800FBEE8[];
extern u8 D_800FBEF0[];

#include "../shared/rock_10/func_800EA7C8.c"

// clang-format off
#define func_800EFAEC func_800EAA00
#define D_800FC004 D_800FBCC0
#define D_800FC084 D_800FBD40
#include "../shared/rock_22/func_800EFAEC.c"
#undef func_800EFAEC
#undef D_800FC004
#undef D_800FC084

#include "../shared/rock_10/func_800EABD8.c"

#include "../shared/rock_10/func_800EADA8.c"
// clang-format on

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void* func_8002C32C();
s32 func_800ED06C(void* arg0);
extern u8 D_800FA900[];

#include "../shared/rock_10/func_800EAF28.c"

// clang-format off
#define func_800F01DC func_800EB0F0
#define D_800FBFF4 D_800FBCB0
#define D_800FBFE4 D_800FBCA0
#define func_800F20BC func_800ECFD0
#define func_800F2100 func_800ED014
#define func_800F2158 func_800ED06C
#include "../shared/rock_22/func_800F01DC.c"
#undef func_800F01DC
#undef D_800FBFF4
#undef D_800FBFE4
#undef func_800F20BC
#undef func_800F2100
#undef func_800F2158
// clang-format on

#include "common.h"
#include "mmx6/x4.h"

void* alloc_sprite_slot();
#include "mmx6/state.h"
extern u8 D_800FA900[];

#define F(p, t, o) (*(t*)((u8*)(p) + (o)))
#define TBL(off) ((u8(*)[2])(D_800FA900 + (off)))

#define SPAWN_HEAD(m, u2)                                                      \
    do {                                                                       \
        F(m, u8, 0x0) = 0x41;                                                  \
        F(m, u8, 0x1) = 7;                                                     \
        F(m, u8, 0x2) = u2;                                                    \
        F(m, u8, 0x15) = F(self, u8, 0x15);                                    \
        F(m, u16, 0x40) = F(self, u16, 0x40);                                  \
        F(m, u16, 0x42) = F(self, u16, 0x42) & 0x7FFF;                         \
        F(m, s32, 0x30) = F(self, s32, 0x30);                                  \
        F(m, s32, 0x3C) = F(self, s32, 0x3C);                                  \
        F(m, u8, 0x14) = F(self, u8, 0x14);                                    \
    } while (0)

#define SPAWN_A(m, k16, a, b, c, off)                                          \
    m = alloc_sprite_slot();                                                   \
    if (m != 0) {                                                              \
        SPAWN_HEAD(m, 1);                                                      \
        t = F(self, u16, a);                                                   \
        F(m, u16, 0x8) = 0;                                                    \
        F(m, u16, 0xA) = t;                                                    \
        F(m, u16, 0xE) = F(self, u16, b);                                      \
        F(m, u16, 0xC) = 0;                                                    \
        F(m, u8*, 0x50) = self;                                                \
        F(m, u8, 0x16) = k16;                                                  \
        i = F(self, u16, 0x84);                                                \
        F(m, u16, 0x54) = i;                                                   \
        F(m, u16, 0x56) = F(self, u16, c);                                     \
        F(m, u8, 0x47) = TBL(off)[(s16)i][0] + F(m, u8, 0x56);                 \
        F(m, u8, 0x15) = TBL(off)[(s16)i][1];                                  \
        F(m, u8, 0x0) = 0x51;                                                  \
    }

#define SPAWN_B(m)                                                             \
    m = alloc_sprite_slot();                                                   \
    if (m != 0) {                                                              \
        SPAWN_HEAD(m, 0);                                                      \
        F(m, u16, 0xA) = F(self, u16, 0x92);                                   \
        F(m, u16, 0x8) = F(self, u16, 0x94);                                   \
        F(m, u16, 0xE) = F(self, u16, 0xA);                                    \
        F(m, u16, 0xC) = F(self, u16, 0xE);                                    \
        F(m, u8*, 0x50) = self;                                                \
        F(m, u8, 0x16) = 6;                                                    \
        F(m, u16, 0x54) = F(self, u16, 0x84);                                  \
        F(m, u16, 0x56) = F(self, u16, 0x88);                                  \
        F(m, u8, 0x0) = 0x51;                                                  \
    }

#include "../shared/rock_10/func_800EB734.c"
#undef F
#undef TBL
#undef SPAWN_HEAD
#undef SPAWN_A
#undef SPAWN_B

// clang-format off
INCLUDE_ASM("rock_10/nonmatchings/E9860", func_800EBCD8);
// clang-format on

#define func_80041AB8 func_800EC8F8
#define D_80075FD8 D_800FBF20
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#define func_80041AB8 func_800EC934
#define D_80075FD8 D_800FBFA0
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "common.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern u8 D_800FA900[];

#include "../shared/rock_10/func_800EC970.c"

#include "common.h"
#define M2C_UNK s32
void animate_object();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
s32 func_800EAA00();
extern u8 D_800FA900[];

#include "../shared/rock_10/func_800EC9B8.c"

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
s32 func_800EAA00();
extern u8 D_800FA900[];

#include "../shared/rock_10/func_800ECA5C.c"

#include "../shared/rock_10/func_800ECB00.c"

#define func_8003744C func_800ECB3C
#define D_80073C1C D_800FBF68
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800ECB78(void* arg0) {
    M2C_FIELD(arg0, s16*, 0x7C) = 3;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "../shared/rock_10/func_800ECB90.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800ECBE4(void* arg0) {
    if (M2C_FIELD(arg0, u8*, 0x89) == 2) {
        M2C_FIELD(arg0, u8*, 0x89) = 0U;
        M2C_FIELD(arg0, s16*, 0x7C) = 0x78;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "../shared/rock_10/func_800ECC10.c"

#define func_8003744C func_800ECC38
#define D_80073C1C D_800FBF78
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
s32 func_800ED0AC(u8* arg0);
extern s16 D_800970AA;

#include "../shared/rock_10/func_800ECC74.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800EABD8(void*, M2C_UNK); /* extern */

void func_800ECD40(void* arg0) {
    s32 temp_v1;
    u8 temp_a0;
    u8 temp_v0;

    temp_a0 = M2C_FIELD(arg0, u8*, 0x86);
    temp_v0 = M2C_FIELD(arg0, u8*, 0x88);
    temp_v1 = temp_a0 - temp_v0;
    if ((temp_v1 >= 0 && temp_v1 != 4) ||
        (temp_v1 < 0 && temp_a0 != (temp_v0 - 4))) {
        func_800EABD8(arg0, 0);
    }
    M2C_FIELD(arg0, s16*, 0x7C) = 0x12E;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "../shared/rock_10/func_800ECDB0.c"

#include "common.h"

void func_800ECDEC(void) {
}

#include "common.h"

#define F(type, off) (*(type*)((u8*)arg0 + (off)))

void func_800EADA8(void*, s8);

#include "../shared/rock_10/func_800ECDF4.c"
#undef F

#define func_8003744C func_800ECE54
#define D_80073C1C D_800FBF84
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800ECE90(void* arg0) {
    M2C_FIELD(arg0, s8*, 5) = 4;
    M2C_FIELD(arg0, s8*, 6) = 0;
}

#define func_8003744C func_800ECEA0
#define D_80073C1C D_800FBF8C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

void func_800ECEDC(void) {
}

// clang-format off
#define func_800F1FD0 func_800ECEE4
#define D_800FBFD4 D_800FBC90
#include "../shared/rock_22/func_800F1FD0.c"
#undef func_800F1FD0
#undef D_800FBFD4
// clang-format on

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800ECFD0(void* arg0) {
    void* temp_a1;

    temp_a1 = M2C_FIELD(arg0, void**, 0x8C);
    M2C_FIELD(arg0, u8*, 0x98) = (u8)M2C_FIELD(temp_a1, u8*, 0x98);
    if ((s8)M2C_FIELD(temp_a1, u8*, 0x98) == 2) {
        M2C_FIELD(arg0, u16*, 0xA) = (u16)M2C_FIELD(temp_a1, u16*, 0xA);
        M2C_FIELD(arg0, u16*, 0xE) = (u16)M2C_FIELD(temp_a1, u16*, 0xE);
    }
    M2C_FIELD(temp_a1, u8*, 0x98) = 0U;
}

#include "../shared/rock_10/func_800ED014.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_800ED06C(void* arg0) {
    u8 temp_v1;
    void* temp_a0;

    temp_a0 = M2C_FIELD(arg0, void**, 0x7C);
    if (M2C_FIELD(temp_a0, s8*, 4) == 4) {
        return 0;
    }
    temp_v1 = M2C_FIELD(temp_a0, u8*, 0x89);
    if (temp_v1 == 1) {
        return 1;
    }
    return temp_v1 != 0;
}

#include "../shared/rock_10/func_800ED0AC.c"

// clang-format off
#define func_800F22B8 func_800ED1CC
#include "../shared/rock_22/func_800F22B8.c"
#undef func_800F22B8
// clang-format on

#include "common.h"

void func_800ED288(void) {
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800ED290(void) {
    ZeroObjectState();
}

#include "common.h"
#define M2C_UNK s32

M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
void func_800EBCD8(void* arg0);

#define UB(p, o) (*(u8*)((u8*)(p) + (o)))
#define SB(p, o) (*(s8*)((u8*)(p) + (o)))

#include "../shared/rock_10/func_800ED2B0.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800ED304(void) {
    ZeroObjectState();
}

#define func_80041AB8 func_800ED324
#define D_80075FD8 D_800FBFB8
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "../shared/rock_10/func_800ED360.c"

#include "../shared/rock_10/func_800ED460.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800ED4AC(void) {
    ZeroObjectState();
}

// clang-format off
#define func_800EC11C func_800ED4CC
#define D_800FADC4 D_800FC034
#define D_800FADF8 D_800FC068
#define D_800FAE00 D_800FC070
#include "../shared/rock_02/func_800EC11C.c"
#undef func_800EC11C
#undef D_800FADC4
#undef D_800FADF8
#undef D_800FAE00

#define func_800EC2B8 func_800ED668
#define D_800FAE14 D_800FC084
#include "../shared/rock_02/func_800EC2B8.c"
#undef func_800EC2B8
#undef D_800FAE14
// clang-format on

#define func_800EC484 func_800ED834
#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
void* func_8002C458();
void* alloc_sprite_slot();
void set_velocity_from_angle(void*, s32);

#define SPAD (*(u8**)0x1F80004C)

void func_800ED834(void* arg0) {
    u8* child;
    u8* child2;

    child = func_8002C458();
    if (child != 0) {
        play_sound(2, 0, arg0);
        child[0] = 0x41;
        child[1] = 4;
        M2C_FIELD(child, s32*, 8) = M2C_FIELD(arg0, s32*, 8);
        M2C_FIELD(child, s32*, 0xC) = M2C_FIELD(arg0, s32*, 0xC);
        child[2] = SPAD[0x85];
        M2C_FIELD(child, void**, 0x7C) = arg0;
        M2C_FIELD(child, s32*, 0x84) = 0;
        set_velocity_from_angle(child, (s8)SPAD[0x85] & 0xFE);
        SPAD[0x80] = 8;
        M2C_FIELD(arg0, u8*, 6) += 1;
        SPAD[0x82] += 1;
    }
    child2 = alloc_sprite_slot();
    if (child2 != 0) {
        child2[0] = 0x41;
        child2[1] = 6;
        M2C_FIELD(child2, s32*, 8) = M2C_FIELD(arg0, s32*, 8);
        M2C_FIELD(child2, s32*, 0xC) = M2C_FIELD(arg0, s32*, 0xC);
        child2[2] = SPAD[0x85];
        M2C_FIELD(child2, void**, 0x50) = arg0;
    }
    if (M2C_FIELD(arg0, s8*, 2) == 3) {
        SPAD[0x89] = 0x5A;
        M2C_FIELD(arg0, u8*, 5) = 7;
        M2C_FIELD(arg0, u8*, 6) = SPAD[0x8A];
        M2C_FIELD(arg0, s16*, 0x7C) = (s8)SPAD[0x8B];
        M2C_FIELD(arg0, u16*, 0xE) = M2C_FIELD(SPAD, u16*, 0x8E);
        M2C_FIELD(arg0, s32*, 0x24) = M2C_FIELD(SPAD, s32*, 0x90);
        M2C_FIELD(arg0, s32*, 0x2C) = M2C_FIELD(SPAD, s32*, 0x94);
    }
}
#undef func_800EC484

#define func_800EC640 func_800ED9F0
#include "../shared/rock_02/func_800EC640.c"
#undef func_800EC640

// clang-format off
#define func_800EC784 func_800EDB34
#define D_800FAE04 D_800FC074
#include "../shared/rock_02/func_800EC784.c"
#undef func_800EC784
#undef D_800FAE04

#define func_800EC848 func_800EDBF8
#include "../shared/rock_02/func_800EC848.c"
#undef func_800EC848

#define func_800EC9C8 func_800EDD78
#include "../shared/rock_02/func_800EC9C8.c"
#undef func_800EC9C8
// clang-format on

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
extern s32 D_800741FC[];
extern s32 D_800FC130[];
extern s32 D_800FC138[];
extern s8 D_800FC13C[];

void func_800EDE10(void* self) {
    void* parent;

    M2C_FIELD(self, s8*, 3) = 1;
    M2C_FIELD(self, void**, 0x68) = D_800FC138;
    M2C_FIELD(self, void**, 0x54) = D_800FC130;
    M2C_FIELD(self, void**, 0x50) = D_800FC130;
    M2C_FIELD(self, s32*, 0x28) = 0;
    M2C_FIELD(self, s32*, 0x2C) = 0;
    M2C_FIELD(self, s8*, 0x67) = 0;
    M2C_FIELD(self, s8*, 0x16) = 1;
    M2C_FIELD(self, void**, 0x58) = D_800741FC;
    M2C_FIELD(self, u8*, 4)++;
    parent = M2C_FIELD(self, void**, 0x7C);
    M2C_FIELD(self, u16*, 0x40) = M2C_FIELD(parent, u16*, 0x40);
    M2C_FIELD(self, u16*, 0x42) = M2C_FIELD(parent, u16*, 0x42) & 0x7FFF;
    M2C_FIELD(self, s32*, 0x30) = M2C_FIELD(parent, s32*, 0x30);
    M2C_FIELD(self, s32*, 0x3C) = M2C_FIELD(parent, s32*, 0x3C);
    M2C_FIELD(self, u8*, 0x15) = M2C_FIELD(parent, u8*, 0x15);
    M2C_FIELD(self, u8*, 0x14) = M2C_FIELD(parent, u8*, 0x14);
    M2C_FIELD(self, s8*, 0x60) = 3;
    M2C_FIELD(self, s8*, 0x5C) = 1;
    M2C_FIELD(self, s32*, 0x20) *= 2;
    M2C_FIELD(self, s32*, 0x24) *= 2;
    switch (M2C_FIELD(self, s8*, 2) & 0xFE) {
    case 2:
    case 4:
    case 6:
        M2C_FIELD(self, s16*, 0xA) += D_800FC13C[6];
        M2C_FIELD(self, s16*, 0xE) += D_800FC13C[7];
        break;
    case 10:
    case 12:
    case 14:
        M2C_FIELD(self, s16*, 0xA) += D_800FC13C[4];
        M2C_FIELD(self, s16*, 0xE) += D_800FC13C[5];
        break;
    case 8:
        M2C_FIELD(self, s16*, 0xA) += D_800FC13C[8];
        M2C_FIELD(self, s16*, 0xE) += D_800FC13C[9];
        break;
    case 18:
    case 20:
    case 22:
        M2C_FIELD(self, s16*, 0xA) += D_800FC13C[12];
        M2C_FIELD(self, s16*, 0xE) += D_800FC13C[13];
        break;
    case 26:
    case 28:
    case 30:
        M2C_FIELD(self, s16*, 0xA) += D_800FC13C[14];
        M2C_FIELD(self, s16*, 0xE) += D_800FC13C[15];
        break;
    case 24:
        M2C_FIELD(self, s16*, 0xA) += D_800FC13C[10];
        M2C_FIELD(self, s16*, 0xE) += D_800FC13C[11];
        break;
    default:
        if (M2C_FIELD(self, u8*, 0x15) & 0x40) {
            M2C_FIELD(self, s16*, 0xA) += D_800FC13C[2];
            M2C_FIELD(self, s16*, 0xE) += D_800FC13C[3];
        } else {
            M2C_FIELD(self, s16*, 0xA) += D_800FC13C[0];
            M2C_FIELD(self, s16*, 0xE) += D_800FC13C[1];
        }
        break;
    }
    set_animation(self, 6);
}

#include "common.h"
#include "mmx6/x4.h"

s32 set_animation();
extern u8 D_800FC15C[];

void func_800EE0A0(struct X4_MainObj* self) {
    struct X4_MainObj* parent;

    parent = (struct X4_MainObj*)self->attack_box;
    self->on_screen = 1;
    self->x_speed = 0;
    self->x_accel = 0;
    self->y_speed = 0;
    self->gravity = 0;
    self->unk16 = 0;
    self->unk40 = parent->unk40;
    self->unk42 = parent->unk42 & 0x7FFF;
    self->animation_table = parent->animation_table;
    self->sprite_frames = parent->sprite_frames;
    self->unk15 = parent->unk15;
    self->bg_offset = parent->bg_offset;
    ((void (*)(void*, s32))set_animation)(self, 7);
    switch (self->unk2 & 0xFE) {
    case 2:
    case 4:
    case 6:
        self->x_pos.i.hi += (s8)D_800FC15C[6];
        self->y_pos.i.hi += (s8)D_800FC15C[7];
        break;
    case 10:
    case 12:
    case 14:
        self->x_pos.i.hi += (s8)D_800FC15C[4];
        self->y_pos.i.hi += (s8)D_800FC15C[5];
        break;
    case 8:
        self->x_pos.i.hi += (s8)D_800FC15C[8];
        self->y_pos.i.hi += (s8)D_800FC15C[9];
        break;
    case 18:
    case 20:
    case 22:
        self->x_pos.i.hi += (s8)D_800FC15C[12];
        self->y_pos.i.hi += (s8)D_800FC15C[13];
        break;
    case 26:
    case 28:
    case 30:
        self->x_pos.i.hi += (s8)D_800FC15C[14];
        self->y_pos.i.hi += (s8)D_800FC15C[15];
        break;
    case 24:
        self->x_pos.i.hi += (s8)D_800FC15C[10];
        self->y_pos.i.hi += (s8)D_800FC15C[11];
        break;
    default:
        if (self->unk15 & 0x40) {
            self->x_pos.i.hi += (s8)D_800FC15C[2];
            self->y_pos.i.hi += (s8)D_800FC15C[3];
        } else {
            self->x_pos.i.hi += (s8)D_800FC15C[0];
            self->y_pos.i.hi += (s8)D_800FC15C[1];
        }
        break;
    }
    self->state++;
}

#define func_80041AB8 func_800EE2EC
#define D_80075FD8 D_800FC0A4
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

// clang-format off
#define func_800ECF78 func_800EE328
#define D_800FAE0C D_800FC07C
#define D_800FAE48 D_800FC0B8
#define func_800EC784 func_800EDB34
#include "../shared/rock_02/func_800ECF78.c"
#undef func_800ECF78
#undef D_800FAE0C
#undef D_800FAE48
#undef func_800EC784
// clang-format on

#define func_800ED09C func_800EE44C
#include "../shared/rock_02/func_800ED09C.c"
#undef func_800ED09C

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 D_800970AA;

void func_800EE524(void* arg0) {
    if ((D_800970AA - M2C_FIELD(arg0, s16*, 0xA)) >= 0xB0) {
        M2C_FIELD(arg0, s8*, 0x15) = 0x40;
        M2C_FIELD(arg0, s8*, 4) = 1;
        M2C_FIELD(arg0, s8*, 5) = 3;
    }
}

#include "common.h"

void func_800EE564(void) {
}

#define func_8003744C func_800EE56C
#define D_80073C1C D_800FC0D8
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800ED1F8 func_800EE5A8
#include "../shared/rock_02/func_800ED1F8.c"
#undef func_800ED1F8

#define func_800ED25C func_800EE60C
#include "../shared/rock_02/func_800ED25C.c"
#undef func_800ED25C

#define func_8003744C func_800EE668
#define D_80073C1C D_800FC0E0
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800ED2F4 func_800EE6A4
#include "../shared/rock_02/func_800ED2F4.c"
#undef func_800ED2F4

#define func_800ED370 func_800EE720
#include "../shared/rock_02/func_800ED370.c"
#undef func_800ED370

#define func_800ED3D4 func_800EE784
#define D_800FAE78 D_800FC0E8
#include "../shared/rock_02/func_800ED3D4.c"
#undef func_800ED3D4
#undef D_800FAE78

#define func_800ED420 func_800EE7D0
#include "../shared/rock_02/func_800ED420.c"
#undef func_800ED420

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EE820(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 0x45) != 0) {
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#define func_800ED498 func_800EE848
#include "../shared/rock_02/func_800ED498.c"
#undef func_800ED498

#define func_800ED520 func_800EE8D0
#include "../shared/rock_02/func_800ED520.c"
#undef func_800ED520

#define func_800ED3D4 func_800EE940
#define D_800FAE78 D_800FC100
#include "../shared/rock_02/func_800ED3D4.c"
#undef func_800ED3D4
#undef D_800FAE78

// clang-format off
#define func_800ED5DC func_800EE98C
#define func_800EC848 func_800EDBF8
#include "../shared/rock_02/func_800ED5DC.c"
#undef func_800ED5DC
#undef func_800EC848
// clang-format on

#define func_800ED67C func_800EEA2C
#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
void* func_8002C458();
void* alloc_sprite_slot();
void set_velocity_from_angle(void*, s32);

#define SPAD (*(u8**)0x1F80004C)

void func_800EEA2C(void* arg0) {
    u8* child;
    u8* child2;

    if (M2C_FIELD(arg0, s8*, 0x45) != 0) {
        child = func_8002C458();
        if (child != 0) {
            play_sound(2, 0, arg0);
            child[0] = 0x41;
            child[1] = 4;
            M2C_FIELD(child, s32*, 8) = M2C_FIELD(arg0, s32*, 8);
            M2C_FIELD(child, s32*, 0xC) = M2C_FIELD(arg0, s32*, 0xC);
            child[2] = SPAD[0x85];
            M2C_FIELD(child, void**, 0x7C) = arg0;
            M2C_FIELD(child, s32*, 0x84) = 0;
            set_velocity_from_angle(child, (s8)SPAD[0x85] & 0xFE);
            SPAD[0x80] = 8;
            M2C_FIELD(arg0, u8*, 6) += 1;
            SPAD[0x82] += 1;
        }
        child2 = alloc_sprite_slot();
        if (child2 != 0) {
            child2[0] = 0x41;
            child2[1] = 6;
            M2C_FIELD(child2, s32*, 8) = M2C_FIELD(arg0, s32*, 8);
            M2C_FIELD(child2, s32*, 0xC) = M2C_FIELD(arg0, s32*, 0xC);
            child2[2] = SPAD[0x85];
            M2C_FIELD(child2, void**, 0x50) = arg0;
        }
    }
}
#undef func_800ED67C

// clang-format off
#define func_800ED7B8 func_800EEB68
#define func_800EC9C8 func_800EDD78
#include "../shared/rock_02/func_800ED7B8.c"
#undef func_800ED7B8
#undef func_800EC9C8
// clang-format on

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EEBC8(void* arg0) {
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EEBDC(void* arg0) {
    M2C_FIELD(arg0, s8*, 0x67) = -1;
    M2C_FIELD(arg0, s8*, 5) = 6;
    M2C_FIELD(arg0, s8*, 6) = 0;
}

#define func_8003744C func_800EEBF4
#define D_80073C1C D_800FC118
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800ED880 func_800EEC30
#include "../shared/rock_02/func_800ED880.c"
#undef func_800ED880

#include "common.h"

#define M2C_UNK s32

void animate_object(); /* extern */
void move_object();    /* extern */

void func_800EEC70(s32 arg0) {
    animate_object();
    move_object(arg0);
}

#define func_800ED8EC func_800EEC9C
#define D_800FAEB0 D_800FC120
#include "../shared/rock_02/func_800ED8EC.c"
#undef func_800ED8EC
#undef D_800FAEB0

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();   /* extern */
void animate_object(); /* extern */
extern s16 D_800970AA;

void func_800EED30(void* arg0) {
    if ((D_800970AA - M2C_FIELD(arg0, s16*, 0xA)) > 0) {
        M2C_FIELD(arg0, s8*, 0x15) = 0x40;
    }
    set_animation(arg0, 1);
    ((s32(*)())animate_object)(arg0);
    M2C_FIELD(arg0, s16*, 0x7E) = 0x20;
    M2C_FIELD(arg0, s16*, 0x7C) = 0x28;
    M2C_FIELD(arg0, s32*, 0x20) = 0;
    M2C_FIELD(arg0, s32*, 0x28) = 0;
    M2C_FIELD(arg0, s32*, 0x24) = 0xFFFE0000;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#define func_800EDA04 func_800EEDB4
#include "../shared/rock_02/func_800EDA04.c"
#undef func_800EDA04

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();         /* extern */
M2C_UNK apply_object_motion(); /* extern */

void func_800EEE2C(void* arg0) {
    ((M2C_UNK(*)())animate_object)();
    apply_object_motion(arg0);
    if (M2C_FIELD(arg0, s32*, 0x24) == 0) {
        M2C_FIELD(arg0, s16*, 0x7C) = 0x28;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = -0x1000;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#define func_800EDAD4 func_800EEE84
#include "../shared/rock_02/func_800EDAD4.c"
#undef func_800EDAD4

#define func_800EDB48 func_800EEEF8
#define D_800FAEDC D_800FC14C
#include "../shared/rock_02/func_800EDB48.c"
#undef func_800EDB48
#undef D_800FAEDC

// clang-format off
#include "../shared/rock_10/func_800EEF64.c"
// clang-format on

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EF01C(void) {
    ZeroObjectState();
}

#include "common.h"

void func_800EF03C(void) {
}

#define func_80048DC8 func_800EF044
#define D_80077BC0 D_800FC16C
#include "../shared/d1000/func_80048DC8.c"
#undef func_80048DC8
#undef D_80077BC0

#define func_800EDCE0 func_800EF090
#include "../shared/rock_02/func_800EDCE0.c"
#undef func_800EDCE0

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EF0F0(void) {
    ZeroObjectState();
}
