#include "common.h"
#include "mmx6/x4.h"

// clang-format off
INCLUDE_ASM("rock_07/nonmatchings/F0994", func_800F0994);
// clang-format on

#include "../shared/rock_07/func_800F0CF4.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F10A8(void* arg0) {
    M2C_FIELD(arg0, s8*, 0x1C) = 0;
    M2C_FIELD(arg0, s8*, 0x1E) = 0;
    M2C_FIELD(arg0, s32*, 0x14) = 0;
    M2C_FIELD(arg0, s32*, 0x18) = 0;
    M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
}

#define func_800EA704 func_800F10C8
#define g_Player g_Player
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();

extern struct X4_PlayerObj g_Player;
#define PLAYER (*(struct X4_PlayerObj*)&g_Player)

void func_800F10C8(struct X4_BaseObj* self) {
    if (M2C_FIELD(self, s8*, 0x67) != 0) {
        return;
    }
    if (M2C_FIELD(self, u8*, 0x80) & 3) {
        return;
    }
    if (M2C_FIELD(self, u8*, 0x83) != 0) {
        M2C_FIELD(self, u8*, 0x83)--;
        return;
    }
    if ((self->y_pos.i.hi - PLAYER.y_pos.i.hi >= 0
             ? self->y_pos.i.hi - PLAYER.y_pos.i.hi
             : PLAYER.y_pos.i.hi - self->y_pos.i.hi) < 0x28) {
        if (self->unk15 != 0) {
            if (PLAYER.x_pos.i.hi < self->x_pos.i.hi + 0x50) {
                M2C_FIELD(self, u8*, 0x81)++;
            } else {
                M2C_FIELD(self, u8*, 0x81) = 0;
            }
        } else {
            if (self->x_pos.i.hi - 0x50 < PLAYER.x_pos.i.hi) {
                M2C_FIELD(self, u8*, 0x81)++;
            } else {
                M2C_FIELD(self, u8*, 0x81) = 0;
            }
        }
        if (M2C_FIELD(self, u8*, 0x81) >= 0x3D) {
            self->action = 4;
            self->action_phase = 0;
            set_animation(self, 7);
            M2C_FIELD(self, u8*, 0x81) = 0;
            M2C_FIELD(self, u8*, 0x80) |= 2;
        }
    } else {
        M2C_FIELD(self, u8*, 0x81) = 0;
    }
}
#undef func_800EA704
#undef g_Player

#define func_800EA840 func_800F1204
#include "../shared/rock_06/func_800EA840.c"
#undef func_800EA840

#define func_800EA9E0 func_800F13A4
#define D_800950A0 D_800950A0
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();

extern s8 D_800950A0[];
extern struct X4_PlayerObj g_Player;

#define ABS(v) ((v) < 0 ? -(v) : (v))
#define OBJ(p) ((struct X4_BaseObj*)(p))

void func_800F13A4(struct X4_BaseObj* self) {
    s8* p;

    if (M2C_FIELD(self, s8*, 0x67) != 0) {
        return;
    }
    if (M2C_FIELD(self, u8*, 0x80) & 1) {
        return;
    }
    if (M2C_FIELD(self, u8*, 0x82) != 0) {
        M2C_FIELD(self, u8*, 0x82)--;
        return;
    }
    for (p = D_800950A0; p < D_800950A0 + 0x1400; p += 0xA0) {
        if (OBJ(p)->active == 0 || OBJ(p)->id != 0) {
            continue;
        }
        if (self->unk15 != 0) {
            struct X4_PlayerObj* pl = &g_Player;
            if (pl->facing == 0 && self->x_pos.val < pl->x_pos.val &&
                ABS(OBJ(p)->y_pos.i.hi - self->y_pos.i.hi) < 0x18 &&
                OBJ(p)->x_pos.i.hi < self->x_pos.i.hi + 0x80) {
                M2C_FIELD(self, u8*, 0x80) |= 1;
            }
        } else {
            struct X4_PlayerObj* pl = &g_Player;
            if (pl->facing != 0 && self->x_pos.val > pl->x_pos.val &&
                ABS(OBJ(p)->y_pos.i.hi - self->y_pos.i.hi) < 0x18 &&
                self->x_pos.i.hi - 0x80 < OBJ(p)->x_pos.i.hi) {
                M2C_FIELD(self, u8*, 0x80) |= 1;
            }
        }
        if (M2C_FIELD(self, u8*, 0x80) & 1) {
            self->action = 3;
            self->action_phase = 0;
            set_animation(self, 5);
            return;
        }
    }
}
#undef func_800EA9E0
#undef D_800950A0

// clang-format off
#define func_800EABCC func_800F1590
#define D_800F369C D_800F8E00
#define D_800F36A0 D_800F8E04
#define D_800F36A4 D_800F8E08
#include "../shared/rock_06/func_800EABCC.c"
#undef func_800EABCC
#undef D_800F369C
#undef D_800F36A0
#undef D_800F36A4

#define func_800EAD08 func_800F16CC
#define D_800F3698 D_800F8DFC
#define D_800F369C D_800F8E00
#define D_800F36A4 D_800F8E08
#define D_800F379C D_800F8F00
#include "../shared/rock_06/func_800EAD08.c"
#undef func_800EAD08
#undef D_800F3698
#undef D_800F369C
#undef D_800F36A4
#undef D_800F379C

#define func_800EAE48 func_800F180C
#define D_800F37D8 D_800F8F3C
#define D_800F37D4 D_800F8F38
#define func_800EA704 func_800F10C8
#define func_800EA840 func_800F1204
#define func_800EA9E0 func_800F13A4
#include "../shared/rock_06/func_800EAE48.c"
#undef func_800EAE48
#undef D_800F37D8
#undef D_800F37D4
#undef func_800EA704
#undef func_800EA840
#undef func_800EA9E0
// clang-format on

#define func_80041AB8 func_800F1958
#define D_80075FD8 D_800F8F54
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

// clang-format off
#define func_800EAFD0 func_800F1994
#define D_800F36A4 D_800F8E08
#define D_800F369C D_800F8E00
#include "../shared/rock_06/func_800EAFD0.c"
#undef func_800EAFD0
#undef D_800F36A4
#undef D_800F369C
// clang-format on

#define func_800EB070 func_800F1A34
#include "../shared/rock_06/func_800EB070.c"
#undef func_800EB070

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();           /* extern */
void animate_object();         /* extern */
M2C_UNK apply_object_motion(); /* extern */

#include "../shared/rock_07/func_800F1AD0.c"

#include "common.h"

#define NULL ((void*)0)
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();      /* extern */
s32 set_animation();   /* extern */
void animate_object(); /* extern */
void* func_8002C458(); /* extern */

#include "../shared/rock_07/func_800F1B78.c"

// clang-format off
#define func_800EB2B8 func_800F1C7C
#define D_800743DC D_800743DC
#define D_800F369C D_800F8E00
#define D_800F36A4 D_800F8E08
#include "../shared/rock_06/func_800EB2B8.c"
#undef func_800EB2B8
#undef D_800743DC
#undef D_800F369C
#undef D_800F36A4
// clang-format on

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */
s32 func_8002CA54();  /* extern */

void func_800F1D64(struct ObjectHeader* arg0) {
    if (arg0->state == 4) {
        func_8002CA54();
        return;
    }
    ((M2C_UNK(*)())despawn_object)();
}

#define func_80041AB8 func_800F1DA4
#define D_80075FD8 D_800F8F70
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

// clang-format off
#define func_800EB41C func_800F1DE0
#define D_800F3804 D_800F8F68
#define D_800F3808 D_800F8F6C
#include "../shared/rock_06/func_800EB41C.c"
#undef func_800EB41C
#undef D_800F3804
#undef D_800F3808
// clang-format on

#define func_800EB4D4 func_800F1E98
#include "../shared/rock_06/func_800EB4D4.c"
#undef func_800EB4D4

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F1F60(void) {
    ((M2C_UNK(*)())ZeroObjectState)();
}

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
extern u16 D_800CCEDC;
extern M2C_UNK D_800F908C;
extern M2C_UNK D_800F952C;
extern s16 D_800F9868;
extern s16 D_800F986A;
extern u32 D_800F9874;
extern M2C_UNK func_800F9088;

#define SP_9C (*(s32**)0x1F80009C)

#include "../shared/rock_07/func_800F1F80.c"

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
void func_800F66FC(void*);
extern M2C_UNK D_8007433C;
extern void (*D_800F95E0[])(void*);
extern u32 D_800F9874;

#include "../shared/rock_07/func_800F213C.c"

// clang-format off
#define func_800F18C4 func_800F2340
#define D_800F7840 D_800F9874
#define func_800F54B8 func_800F6F60
#include "../shared/rock_04/func_800F18C4.c"
#undef func_800F18C4
#undef D_800F7840
#undef func_800F54B8
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
void move_object();
void func_800F6880(void* arg0, u8 arg1, s16 arg2, s16 arg3);
extern s16 D_800970AA;
extern M2C_UNK D_800F907C;
extern s32 D_800F986C;
extern s32 D_800F9870;

#include "../shared/rock_07/func_800F2468.c"

#include "../shared/rock_07/func_800F25F0.c"

#include "../shared/rock_07/func_800F2738.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK set_animation_frame(void*, M2C_UNK, s8);
void move_object();
void func_800F6880(void* arg0, u8 arg1, s16 arg2, s16 arg3);
void func_800F6E48(struct X4_MainObj*);

#include "../shared/rock_07/func_800F2884.c"

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK set_animation_frame(void*, M2C_UNK, s8);
void move_object();
void func_800F6880(void* arg0, u8 arg1, s16 arg2, s16 arg3);
extern s16 D_800970AA;

#include "../shared/rock_07/func_800F2A04.c"

#include "../shared/rock_07/func_800F2C38.c"

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#include "mmx6/x4.h"

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
s32 set_animation();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
void func_800F6880(void* arg0, u8 arg1, s16 arg2, s16 arg3);
extern struct X4_BackgroundObj background_objects[3];

#include "../shared/rock_07/func_800F2D98.c"

#include "../shared/rock_07/func_800F2EE4.c"

#include "common.h"
#include "mmx6/x4.h"

void func_800F6948(struct X4_AnimatedObj* self, s32 arg1, s32 arg2);
extern s16 D_800970AA;
extern struct X4_BackgroundObj background_objects[3];

#include "../shared/rock_07/func_800F3014.c"

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
void func_800F6C70(void*, s16, s16, s16);
extern struct X4_PlayerObj g_Player;

#include "../shared/rock_07/func_800F3180.c"

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound(); /* extern */
void func_800F6D4C(void*, s32);
extern u8 D_800E9A7C[];
extern s16 D_800F986A;

#include "../shared/rock_07/func_800F3290.c"

// clang-format off
#define func_800F25A0 func_800F33F8
#define D_800F6FB0 D_800F8F7C
#define D_800F7030 D_800F8FFC
#include "../shared/rock_07/func_800F33F8.c"
#undef func_800F25A0
#undef D_800F6FB0
#undef D_800F7030
// clang-format on

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation(); /* extern */
s32 random_byte();   /* extern */
extern s32 D_800741FC[];
extern M2C_UNK D_8007433C;
extern s32 D_800F9788;
extern void* D_800F9878;

#include "../shared/rock_07/func_800F35A8.c"

#include "../shared/rock_07/func_800F37DC.c"

#include "../shared/rock_07/func_800F3988.c"

#include "../shared/rock_07/func_800F3B9C.c"

#include "common.h"

void func_800F6B94(u8* arg0, u8 arg1, s16 arg2, s16 arg3);

void func_800F3C80(u8* self) {
    u8* parent = *(u8**)(self + 0x8C);

    if (*(s8*)(parent + 4) != 3) {
        self[4] = 2;
        self[3] = 0;
        return;
    }
    self[3] = parent[3];
    if (*(u16*)(parent + 0x42) & 0x8000) {
        *(u16*)(self + 0x42) |= 0x8000;
    } else {
        *(u16*)(self + 0x42) &= 0x7FFF;
    }
    if (self[0x15] == 0) {
        switch (*(s8*)(self + 0x45)) {
        case 1:
            func_800F6B94(self, 0x31, *(s16*)(self + 0xA) + 0x70,
                          *(s16*)(self + 0xE) - 0x38);
            break;
        case 2:
            func_800F6B94(self, 0x32, *(s16*)(self + 0xA) + 0x50,
                          *(s16*)(self + 0xE) - 0x28);
            break;
        case 3:
            func_800F6B94(self, 0x33, *(s16*)(self + 0xA) + 0x30,
                          *(s16*)(self + 0xE) - 0x18);
            break;
        case 4:
            func_800F6B94(self, 0x34, *(s16*)(self + 0xA) + 0x10,
                          *(s16*)(self + 0xE) - 0x8);
            break;
        case 5:
            func_800F6B94(self, 0x35, *(s16*)(self + 0xA) - 0x10,
                          *(s16*)(self + 0xE) + 0x8);
            break;
        case 6:
            func_800F6B94(self, 0x36, *(s16*)(self + 0xA) - 0x30,
                          *(s16*)(self + 0xE) + 0x18);
            break;
        case 7:
            func_800F6B94(self, 0x37, *(s16*)(self + 0xA) - 0x50,
                          *(s16*)(self + 0xE) + 0x28);
            break;
        case 16:
            *(s16*)(self + 0x88) = 0x3C;
            self[6]++;
            break;
        }
    } else {
        switch (*(s8*)(self + 0x45)) {
        case 1:
            func_800F6B94(self, 0x31, *(s16*)(self + 0xA) - 0x70,
                          *(s16*)(self + 0xE) - 0x38);
            break;
        case 2:
            func_800F6B94(self, 0x32, *(s16*)(self + 0xA) - 0x50,
                          *(s16*)(self + 0xE) - 0x28);
            break;
        case 3:
            func_800F6B94(self, 0x33, *(s16*)(self + 0xA) - 0x30,
                          *(s16*)(self + 0xE) - 0x18);
            break;
        case 4:
            func_800F6B94(self, 0x34, *(s16*)(self + 0xA) - 0x10,
                          *(s16*)(self + 0xE) - 0x8);
            break;
        case 5:
            func_800F6B94(self, 0x35, *(s16*)(self + 0xA) + 0x10,
                          *(s16*)(self + 0xE) + 0x8);
            break;
        case 6:
            func_800F6B94(self, 0x36, *(s16*)(self + 0xA) + 0x30,
                          *(s16*)(self + 0xE) + 0x18);
            break;
        case 7:
            func_800F6B94(self, 0x37, *(s16*)(self + 0xA) + 0x50,
                          *(s16*)(self + 0xE) + 0x28);
            break;
        case 16:
            *(s16*)(self + 0x88) = 0x3C;
            self[6]++;
            break;
        }
    }
}

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void move_object();
extern struct X4_PlayerObj g_Player;
extern s32 D_800F97A0;

#include "../shared/rock_07/func_800F3F94.c"

#include "../shared/rock_07/func_800F4144.c"

// clang-format off
#define func_80050DFC func_800F4230
#define D_80078DD4 D_800F95CC
#define func_8002CB50 func_8002F288
#include "../shared/main/func_80050DFC.c"
#undef func_80050DFC
#undef D_80078DD4
#undef func_8002CB50
// clang-format on

#define func_80041AB8 func_800F428C
#define D_80075FD8 D_800F9608
#define FAMILY_FIELD 5
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8
#undef FAMILY_FIELD

#include "../shared/rock_07/func_800F42C8.c"

#define func_800F2FB0 func_800F4360
#include "../shared/rock_04/func_800F2FB0.c"
#undef func_800F2FB0

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState(); /* extern */

void func_800F4454(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 2) != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void**, 0x80), s8*, 7) = 0;
    }
    ((M2C_UNK(*)())ZeroObjectState)();
}

#define func_8003744C func_800F4490
#define D_80073C1C D_800F96A8
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8003D308(M2C_UNK, M2C_UNK); /* extern */

void func_800F44CC(void* arg0) {
    func_8003D308(0x14, 0x40);
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#define func_800F4948 func_800F4504
#define g_playthrough_state g_playthrough_state
#include "../shared/rock_04/func_800F4948.c"
#undef func_800F4948
#undef g_playthrough_state

#include "../shared/rock_07/func_800F45A0.c"

#include "../shared/rock_07/func_800F4674.c"

#include "../shared/rock_07/func_800F46CC.c"

#include "../shared/rock_07/func_800F472C.c"

#define func_800F4BA8 func_800F47C8
#include "../shared/rock_04/func_800F4BA8.c"
#undef func_800F4BA8

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_80040498(); /* extern */

void func_800F480C(void* arg0) {
    if (func_80040498() == 0) {
        M2C_FIELD(arg0, s16*, 0x7E) = 3;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#define func_800F4D48 func_800F4848
#include "../shared/rock_04/func_800F4D48.c"
#undef func_800F4D48

#include "common.h"

#define M2C_UNK s32

M2C_UNK func_8003D330();     /* extern */
s32 func_800F33F8(s32 arg0); /* extern */

void func_800F48CC(s32 arg0) {
    func_8003D330();
    func_800F33F8(arg0);
}

#define func_8003744C func_800F48F8
#define D_80073C1C D_800F96D4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
M2C_UNK stop_sound(M2C_UNK, M2C_UNK);
s32 set_animation();
void func_800F4144(void* arg0);
extern M2C_UNK D_800F907C;

#include "../shared/rock_07/func_800F4934.c"

#include "../shared/rock_07/func_800F49D8.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
s32 set_animation();
M2C_UNK apply_object_motion();
void func_800F6E78(void*);

#include "../shared/rock_07/func_800F4A18.c"

#include "../shared/rock_07/func_800F4A9C.c"

#define func_8003744C func_800F4AD8
#define D_80073C1C D_800F96E4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_07/func_800F4B14.c"

#include "../shared/rock_07/func_800F4BE4.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();              /* extern */
M2C_UNK apply_object_motion(); /* extern */

void func_800F4C28(void* arg0) {
    if (M2C_FIELD(arg0, u8*, 0x70) & 8) {
        play_sound(2, 0x5C, arg0);
        M2C_FIELD(arg0, s16*, 0x7C) = 0x32;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
        return;
    }
    apply_object_motion(arg0);
}

#define func_800F4A9C func_800F4C88
#include "../shared/rock_07/func_800F4A9C.c"
#undef func_800F4A9C

#define func_8003744C func_800F4CC4
#define D_80073C1C D_800F9614
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 set_animation();
M2C_UNK apply_object_motion();
s32 random_byte();
void func_800F6E48(struct X4_MainObj*);

#include "../shared/rock_07/func_800F4D00.c"

#include "../shared/rock_07/func_800F4DB0.c"

#include "../shared/rock_07/func_800F4DFC.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
extern M2C_UNK D_800F9080;

#include "../shared/rock_07/func_800F4E4C.c"

// clang-format off
#define func_80042214 func_800F4EE0
#define func_800429D4 func_800F33F8
#include "../shared/main/func_80042214.c"
#undef func_80042214
#undef func_800429D4
// clang-format on

#define func_8003744C func_800F4F1C
#define D_80073C1C D_800F962C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
s32 set_animation();
void func_800F6E48(struct X4_MainObj*);

#include "../shared/rock_07/func_800F4F58.c"

#include "../shared/rock_07/func_800F4FA8.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#include "mmx6/x4.h"

s32 set_animation();
M2C_UNK apply_object_motion();
void func_800F6E48(struct X4_MainObj*);

void func_800F5094(void* arg0) {
    ((void (*)(void*))apply_object_motion)(arg0);
    if (M2C_FIELD(arg0, s32*, 0x24) <= 0) {
        func_800F6E48(arg0);
        ((void (*)(void*, M2C_UNK))set_animation)(arg0, 8);
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"

#define M2C_UNK s32

s32 play_sound();
s32 set_animation();
s32 random_byte();
void func_800F6A1C(void* arg0, s32 arg1);

#include "../shared/rock_07/func_800F50EC.c"

#include "../shared/rock_07/func_800F51F0.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800F33F8(); /* extern */

void func_800F5254(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        ((M2C_UNK(*)())func_800F33F8)();
    }
}

#define func_8003744C func_800F5284
#define D_80073C1C D_800F9644
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 set_animation();
void func_800F6E48(struct X4_MainObj*);

#include "../shared/rock_07/func_800F52C0.c"

#include "../shared/rock_07/func_800F52FC.c"

#include "../shared/rock_07/func_800F53C8.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
s32 set_animation();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
void move_object();
void func_800F6880(void* arg0, u8 arg1, s16 arg2, s16 arg3);

#define F(type, off) M2C_FIELD(arg0, type*, off)

#include "../shared/rock_07/func_800F5430.c"

#undef F

#include "../shared/rock_07/func_800F5530.c"

// clang-format off
#define func_80042214 func_800F5580
#define func_800429D4 func_800F33F8
#include "../shared/main/func_80042214.c"
#undef func_80042214
#undef func_800429D4
// clang-format on

#define func_8003744C func_800F55BC
#define D_80073C1C D_800F9660
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
s32 set_animation();
void func_800F6E48(struct X4_MainObj*);

#include "../shared/rock_07/func_800F55F8.c"

#include "../shared/rock_07/func_800F5648.c"

#include "../shared/rock_07/func_800F56F0.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 set_animation();
void func_800F6880(void* arg0, u8 arg1, s16 arg2, s16 arg3);
void func_800F9084();

#include "../shared/rock_07/func_800F5764.c"

#include "../shared/rock_07/func_800F5814.c"

#define func_800F51F0 func_800F5884
#include "../shared/rock_07/func_800F51F0.c"
#undef func_800F51F0

#include "../shared/rock_07/func_800F58E8.c"

// clang-format off
#define func_80042214 func_800F5934
#define func_800429D4 func_800F33F8
#include "../shared/main/func_80042214.c"
#undef func_80042214
#undef func_800429D4
// clang-format on

#define func_8003744C func_800F5970
#define D_80073C1C D_800F968C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_07/func_800F59AC.c"

#include "../shared/rock_07/func_800F5A1C.c"

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

s32 play_sound();
s32 random_byte();
void func_800F67D0(void*, s32);

#include "../shared/rock_07/func_800F5AA8.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK stop_sound(M2C_UNK, M2C_UNK); /* extern */
s32 set_animation();                  /* extern */

void func_800F5B9C(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 7) == 0) {
        stop_sound(2, 0x14);
        set_animation(arg0, 4);
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x28) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0x105D;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#define func_800F51F0 func_800F5C00
#include "../shared/rock_07/func_800F51F0.c"
#undef func_800F51F0

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800F33F8(); /* extern */

void func_800F5C64(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        ((M2C_UNK(*)())func_800F33F8)();
    }
}

#include "common.h"

void func_800F5C94(void) {
}

#define func_8003744C func_800F5C9C
#define D_80073C1C D_800F9708
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_07/func_800F5CD8.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F5D28(void* arg0) {
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();    /* extern */
s32 set_animation(); /* extern */
void func_800F4144(void* arg0);
extern s16 D_800F9868;

#include "../shared/rock_07/func_800F5D3C.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void func_800F6E78(void*);

#include "../shared/rock_07/func_800F5DA4.c"

#include "../shared/rock_07/func_800F5DF8.c"

#include "common.h"
#define M2C_UNK s32

s32 play_sound();
M2C_UNK set_animation_frame(void*, M2C_UNK, s8);
void func_800F6AD0(u8* arg0, u8 arg1);

#define F16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F8(p, o) (*(u8*)((u8*)(p) + (o)))

#include "../shared/rock_07/func_800F5E48.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F5EBC(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 7) == 0) {
        M2C_FIELD(arg0, s32*, 0x50) = 0;
        M2C_FIELD(arg0, s32*, 0x54) = 0;
        M2C_FIELD(arg0, s16*, 0x7C) = 0x1E;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "../shared/rock_07/func_800F5EEC.c"

#define func_8003744C func_800F5F7C
#define D_80073C1C D_800F972C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800F5CD8 func_800F5FB8
#define D_800E9A70 D_800E9A70
#include "../shared/rock_07/func_800F5CD8.c"
#undef func_800F5CD8
#undef D_800E9A70

#include "common.h"
#include "mmx6/x4.h"

void func_800F6948(struct X4_AnimatedObj* self, s32 arg1, s32 arg2);
extern struct X4_BackgroundObj background_objects[3];

#include "../shared/rock_07/func_800F6008.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();    /* extern */
s32 set_animation(); /* extern */
void func_800F4144(void* arg0);
extern s16 D_800F9868;

#include "../shared/rock_07/func_800F6118.c"

#include "common.h"
#define M2C_UNK s32

s32 set_animation();
void func_800F6E78(void*);

#define F(T, p, o) (*(T*)((u8*)(p) + (o)))

#include "../shared/rock_07/func_800F6180.c"

#include "common.h"
#define M2C_UNK s32

s32 set_animation();
extern s32 D_800F90C0;
extern s32 D_800F90C4;

#define F(T, p, o) (*(T*)((u8*)(p) + (o)))

#include "../shared/rock_07/func_800F61D4.c"

#include "../shared/rock_07/func_800F6220.c"

#include "../shared/rock_07/func_800F62AC.c"

#define func_8003744C func_800F6318
#define D_80073C1C D_800F974C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_07/func_800F6354.c"

#include "common.h"
#include "mmx6/x4.h"

extern struct X4_BackgroundObj background_objects[3];
void func_800F6948(struct X4_AnimatedObj* self, s32 arg1, s32 arg2);

#include "../shared/rock_07/func_800F63AC.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();    /* extern */
s32 set_animation(); /* extern */
void func_800F4144(void* arg0);
extern s16 D_800F9868;

#include "../shared/rock_07/func_800F64BC.c"

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void func_800F6E78(void*);

#include "../shared/rock_07/func_800F6524.c"

#include "common.h"
#define M2C_UNK s32

s32 set_animation();
extern s32 D_800F90C8;
extern s32 D_800F90CC;

#include "../shared/rock_07/func_800F6578.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define F(p, type, off) M2C_FIELD(p, type*, off)

extern s16 D_800F986A;

void func_800F65C4(void* arg0) {
    s16 v;
    s16 q;

    if (F(arg0, s16, 0x7E) == 0 || --F(arg0, s16, 0x7E) == 0) {
        // !FAKE: depin: dropping it breaks the match (43/50)
        register s32 b asm("$3") = F(arg0, u8, 0x6);
        F(arg0, s16, 0x7C) = 0x1E;
        F(arg0, s32, 0x50) = 0;
        F(arg0, s32, 0x54) = 0;
        F(arg0, u8, 0x7) = 1;
        F(arg0, u8, 0x6) = b + 1;
        return;
    }
    v = F(arg0, u16, 0x86);
    q = v / 3;
    if (v % 3 != 0) {
        q++;
    }
    if (v - D_800F986A >= q) {
        F(arg0, u8, 0x7) = 1;
        F(arg0, u8, 0x6) -= 2;
    }
}

#undef F
#undef M2C_FIELD

#include "../shared/rock_07/func_800F668C.c"

// clang-format off
#include "../shared/rock_07/func_800F66FC.c"
// clang-format on

#include "../shared/rock_07/func_800F67D0.c"

#include "../shared/rock_07/func_800F6880.c"

#include "common.h"
#include "mmx6/x4.h"

#define F32_AT(p, off) (*(X4_f32*)((u8*)(p) + (off)))

void* func_8002C458();
extern s16 D_800F9868;

#include "../shared/rock_07/func_800F6948.c"

#include "../shared/rock_07/func_800F6A1C.c"

#include "../shared/rock_07/func_800F6AD0.c"

#include "../shared/rock_07/func_800F6B94.c"

#include "../shared/rock_07/func_800F6C70.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void* func_8002C458();
extern s16 D_800F986A;

#include "../shared/rock_07/func_800F6D4C.c"

#define func_80042C18 func_800F6E48
#include "../shared/commander_yammark/func_80042C18.c"
#undef func_80042C18

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_8002A47C(s32);
extern u16 D_800CCEDC;
#define D_800CCEDC (*(s8*)&D_800CCEDC)

#define SP_20 (*(s8**)0x1F800020)
#define SP_9C (*(s8**)0x1F80009C)

void func_800F6E78(void* arg0) {
    s32 a;
    s32 b;
    s32 c;
    s8* p;

    M2C_FIELD(arg0, s16*, 0x40) = 0x140;
    if (D_800CCEDC != 0xC) {
        a = func_8002A47C(M2C_FIELD(arg0, s8*, 0x1));
        b = func_8002A47C(M2C_FIELD(arg0, s8*, 0x1));
        M2C_FIELD(arg0, s16*, 0x42) =
            ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
        c = func_8002A47C(M2C_FIELD(arg0, s8*, 0x1));
        M2C_FIELD(arg0, s8**, 0x3C) = SP_20 + ((s32*)SP_20)[c];
    } else {
        p = SP_9C;
        c = ((s32*)p)[0];
        M2C_FIELD(arg0, s16*, 0x42) = 0x7948;
        M2C_FIELD(arg0, s8**, 0x3C) = p + c;
    }
}

#undef D_800CCEDC

#define func_800F54B8 func_800F6F60
#include "../shared/rock_04/func_800F54B8.c"
#undef func_800F54B8

#include "../shared/rock_07/func_800F6FA0.c"

#include "common.h"
#define M2C_UNK s32

s32 ZeroObjectState();
extern s16 D_800F9868;
extern s16 D_800F986A;

#include "../shared/rock_07/func_800F7024.c"

#define func_8003744C func_800F7098
#define D_80073C1C D_800F97CC
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32

M2C_UNK apply_object_motion(); /* extern */

void func_800F70D4(void) {
    ((M2C_UNK(*)())apply_object_motion)();
}

#define func_8003744C func_800F70F4
#define D_80073C1C D_800F97D4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#include "psyq/libgte.h"
#include "mmx6/x4.h"

#define OUB(p, o) (*(u8*)((u8*)(p) + (o)))
#define OH(p, o) (*(s16*)((u8*)(p) + (o)))
#define OW(p, o) (*(s32*)((u8*)(p) + (o)))
#define OP(p, o) (*(void**)((u8*)(p) + (o)))

extern struct X4_PlayerObj g_Player;
extern s32 D_800F977C;
extern s32 D_800F9780;
extern s32 D_800F9784;

#include "../shared/rock_07/func_800F7130.c"

#include "../shared/rock_07/func_800F71D8.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F6E48(struct X4_MainObj*);

#include "../shared/rock_07/func_800F7224.c"

#include "../shared/rock_07/func_800F72BC.c"

#define func_8003744C func_800F73B4
#define D_80073C1C D_800F97E4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_07/func_800F73F0.c"

#define func_8003744C func_800F74C4
#define D_80073C1C D_800F97EC
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_07/func_800F7500.c"

#include "../shared/rock_07/func_800F7554.c"

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern void* D_800F9878;

void func_800F75D8(void* arg0) {
    if ((M2C_FIELD(M2C_FIELD(arg0, void**, 0x8C), s8*, 4) != 3) ||
        (M2C_FIELD(D_800F9878, s8*, 0x45) < (M2C_FIELD(arg0, u8*, 2) & 0xF))) {
        M2C_FIELD(arg0, s8*, 4) = 2;
    }
}

#define func_8003744C func_800F7620
#define D_80073C1C D_800F97F8
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#include "psyq/libgte.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define B(p, o) M2C_FIELD(p, u8*, o)
#define W(p, o) M2C_FIELD(p, s32*, o)

extern s32 D_800F978C;
extern s32 D_800F9790;

#include "../shared/rock_07/func_800F765C.c"

#include "../shared/rock_07/func_800F76E0.c"

#include "../shared/rock_07/func_800F7748.c"

#include "../shared/rock_07/func_800F777C.c"

#include "../shared/rock_07/func_800F77C8.c"

#include "common.h"
#include "psyq/libgte.h"

extern s32 D_800F9794;
extern s32 D_800F9798;
extern s32 D_800F979C;

#include "../shared/rock_07/func_800F7820.c"

#include "../shared/rock_07/func_800F78C8.c"

#include "../shared/rock_07/func_800F793C.c"

#include "../shared/rock_07/func_800F7970.c"
#include "mmx6/rock_07.h"

// clang-format off
INCLUDE_ASM("rock_07/nonmatchings/F0994", D_800F79D0);
// clang-format on
