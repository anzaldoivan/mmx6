#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8003D330();
extern struct X4_BackgroundObj background_objects[3];

void func_800EC4D4(void* arg0) {
    struct X4_BackgroundObj* bg = background_objects;

    if (M2C_FIELD(bg, s16*, 0x96) >= -0x4F) {
        M2C_FIELD(bg, s16*, 0x96) = M2C_FIELD(bg, s16*, 0x96) - 1;
        if (M2C_FIELD(arg0, s16*, 0x7C) == 0) {
            func_8002943C(0xA, 2, 2);
            M2C_FIELD(arg0, s16*, 0x7C) = 0xA;
            return;
        }
        M2C_FIELD(arg0, s16*, 0x7C) = M2C_FIELD(arg0, s16*, 0x7C) - 1;
        return;
    }
    func_8003D330();
    M2C_FIELD(bg, s16*, 0x24) = 0x1C00;
    M2C_FIELD(bg, u8*, 0x57) = 0;
    M2C_FIELD(arg0, u8*, 4) = 2;
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern u16 D_8009728E;

void func_800EC56C(void* arg0) {
    M2C_FIELD(arg0, s16*, 0xE) = (s16)(0x2F8 - D_8009728E);
}

#include "common.h"
#include "mmx6/x4.h"

extern struct X4_BackgroundObj background_objects[3];
extern u16 D_800FB700[];

#define F81(p) (((u8*)(p))[0x81])

void func_800EC584(struct X4_MainObj* arg0) {
    u32 t = D_80097420.frame_counter;

    if (t == t / 10 * 10) {
        F81(arg0) = (F81(arg0) + 1) & 3;
        if (arg0->unk2 == 0) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1540;
        } else if (arg0->unk2 == 1) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x17C0;
        } else if (arg0->unk2 == 2) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1B70;
        }
        background_objects[1].unk4C = 1;
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern struct X4_PlayerObj g_Player;
extern s32 D_800FB7A0;
extern s32 D_800FB7A4;
extern s32 D_800FB7A8;
extern s32 D_800FBA80;

void func_800EC670(void* self) {
    u8 t;
    s32 v;

    M2C_FIELD(self, void**, 0x30) = &D_800FBA80;
    t = g_Player.bg_offset;
    M2C_FIELD(self, u8*, 0x16) = 5;
    M2C_FIELD(self, void**, 0x68) = &D_800FB7A0;
    M2C_FIELD(self, void**, 0x50) = &D_800FB7A4;
    M2C_FIELD(self, void**, 0x54) = &D_800FB7A8;
    M2C_FIELD(self, void**, 0x58) = &D_800743DC;
    M2C_FIELD(self, u8*, 0x67) = 0;
    M2C_FIELD(self, s32*, 0x2C) = 0x40000;
    M2C_FIELD(self, u8*, 0x5C) = 12;
    M2C_FIELD(self, u8*, 3) = 0;
    M2C_FIELD(self, u8*, 0x61) = 0;
    M2C_FIELD(self, s32*, 0x20) = 0;
    M2C_FIELD(self, s32*, 0x24) = 0;
    M2C_FIELD(self, s32*, 0x28) = 0;
    M2C_FIELD(self, u8*, 0x60) = 4;
    M2C_FIELD(self, u8*, 0x14) = t;
    switch (M2C_FIELD(self, s8*, 2)) {
    case 0:
        if (g_Player.character == 0) {
            M2C_FIELD(self, u8*, 5) = 6;
        } else {
            M2C_FIELD(self, u8*, 5) = 4;
        }
        break;
    case 1:
        if (g_Player.character == 0) {
            M2C_FIELD(self, u8*, 5) = 7;
        } else {
            M2C_FIELD(self, u8*, 5) = 5;
        }
        break;
    case 2:
        M2C_FIELD(self, u8*, 5) = 2;
        break;
    case 3:
        M2C_FIELD(self, u8*, 5) = 3;
        break;
    case 4:
        v = 2;
        M2C_FIELD(self, u8*, 5) = v;
        M2C_FIELD(self, u8*, 7) = 0;
        M2C_FIELD(self, s32*, 0x68) = 0;
        M2C_FIELD(self, s32*, 0x24) = 0;
        M2C_FIELD(self, s32*, 0x2C) = 0;
        break;
    case 5:
        v = 3;
        M2C_FIELD(self, u8*, 5) = v;
        M2C_FIELD(self, u8*, 7) = 0;
        M2C_FIELD(self, s32*, 0x68) = 0;
        M2C_FIELD(self, s32*, 0x24) = 0;
        M2C_FIELD(self, s32*, 0x2C) = 0;
        break;
    }
    M2C_FIELD(self, u8*, 6) = 0;
    M2C_FIELD(self, u8*, 4)++;
}

// clang-format off
#define func_800E9C84 func_800EC7C4
#define D_800F69F8 D_800FBA78
#define D_800F6A94 D_800FBB14
#include "../shared/rock_04/func_800E9C84.c"
#undef func_800E9C84
#undef D_800F69F8
#undef D_800F6A94
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void* func_8002C458();
extern struct X4_PlayerObj g_Player;
extern s32 D_800FB7A0;

#define EC93C_U8(s, o) M2C_FIELD(s, u8*, o)
#define EC93C_S8(s, o) M2C_FIELD(s, s8*, o)
#define EC93C_S16(s, o) M2C_FIELD(s, s16*, o)
#define EC93C_ABS(v) ((v) < 0 ? -(v) : (v))

void func_800EC93C(void* self) {
    void* parent;
    void* p;

    parent = M2C_FIELD(self, void**, 0x80);
    if (EC93C_S8(self, 2) == 4 && EC93C_S8(self, 7) == 0) {
        EC93C_S16(self, 0xE) = EC93C_S16(parent, 0xE) - 0x27;
        if (EC93C_S16(self, 0xE) >= 0x521 && EC93C_S8(parent, 6) == 6) {
            M2C_FIELD(self, void**, 0x68) = &D_800FB7A0;
        }
    }
    if (g_Player.x_pos.i.hi > EC93C_S16(self, 0xA)) {
        EC93C_U8(self, 0x15) = 0x40;
    } else {
        EC93C_U8(self, 0x15) = 0;
    }
    EC93C_S16(self, 0x7C)++;
    switch (EC93C_S8(self, 6)) {
    case 1:
        if (EC93C_ABS(g_Player.x_pos.i.hi - EC93C_S16(self, 0xA)) <= 0x80) {
            p = func_8002C458();
            if (p != 0) {
                M2C_FIELD(p, u8*, 0) = EC93C_U8(self, 0);
                M2C_FIELD(p, u8*, 1) = 5;
                M2C_FIELD(p, u8*, 2) = 0;
                M2C_FIELD(p, void**, 0x7C) = self;
            }
            ((void (*)(void*, s32))set_animation)(self, 2);
            EC93C_S16(self, 0x7C) = 0;
            EC93C_U8(self, 6) = 3;
            break;
        }
        if ((s16)(EC93C_S16(self, 0x7C) % 200) == 0) {
            ((void (*)(void*, s32))set_animation)(self, 1);
            EC93C_S8(self, 6)++;
        }
        break;
    case 2:
        if (g_Player.x_pos.i.hi - EC93C_S16(self, 0xA) >= 0
                ? g_Player.x_pos.i.hi - EC93C_S16(self, 0xA) <= 0x80
                : EC93C_S16(self, 0xA) - g_Player.x_pos.i.hi <= 0x80) {
            p = func_8002C458();
            if (p != 0) {
                M2C_FIELD(p, u8*, 0) = EC93C_U8(self, 0);
                M2C_FIELD(p, u8*, 1) = 5;
                M2C_FIELD(p, u8*, 2) = 0;
                M2C_FIELD(p, void**, 0x7C) = self;
            }
            ((void (*)(void*, s32))set_animation)(self, 2);
            EC93C_S16(self, 0x7C) = 0;
            EC93C_U8(self, 6) = 3;
            break;
        }
        if (EC93C_S8(self, 0x46) == 0) {
            EC93C_U8(self, 6) = 0;
        }
        break;
    case 3:
        if (EC93C_S16(self, 0x7C) != 0x5A) {
            break;
        }
    case 0:
        ((void (*)(void*, s32))set_animation)(self, 0);
        EC93C_S16(self, 0x7C) = 0;
        EC93C_S8(self, 6)++;
        break;
    case 4:
        if (EC93C_S16(self, 0x7C) == 0x28) {
            EC93C_U8(self, 6) = 0;
        }
        break;
    }
}

#undef EC93C_U8
#undef EC93C_S8
#undef EC93C_S16
#undef EC93C_ABS

// clang-format off
#define func_800EA048 func_800ECB88
#define D_800F6720 D_800FB7A0
#include "../shared/rock_04/func_800EA048.c"
#undef func_800EA048
#undef D_800F6720
// clang-format on

#define func_800EA2A8 func_800ECDE8
#include "../shared/rock_04/func_800EA2A8.c"
#undef func_800EA2A8

#include "../shared/rock_22/func_800ED14C.c"

#define func_800EA970 func_800ED4B0
#include "../shared/rock_04/func_800EA970.c"
#undef func_800EA970

#define func_800EAC6C func_800ED7AC
#include "../shared/rock_04/func_800EAC6C.c"
#undef func_800EAC6C

#define func_800EAF68 func_800EDAA8
#define D_800F6AB4 D_800FBB34
#include "../shared/rock_04/func_800EAF68.c"
#undef func_800EAF68
#undef D_800F6AB4

// clang-format off
#define func_800EB110 func_800EDC50
#define D_800F6ABC D_800FBB3C
#define D_800F6AB8 D_800FBB38
#include "../shared/rock_04/func_800EB110.c"
#undef func_800EB110
#undef D_800F6ABC
#undef D_800F6AB8
// clang-format on

#define func_800EB29C func_800EDDDC
#include "../shared/rock_04/func_800EB29C.c"
#undef func_800EB29C

// clang-format off
#include "../shared/rock_22/func_800EDF08.c"
// clang-format on

#define func_800EB5A0 func_800EE0E0
#define D_800F6A84 D_800FBB04
#include "../shared/rock_04/func_800EB5A0.c"
#undef func_800EB5A0
#undef D_800F6A84

#include "common.h"

void func_800EE140(void) {
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState(); /* extern */
s32 despawn_object();  /* extern */
s32 func_8002CA54();   /* extern */

void func_800EE148(void* arg0) {
    if ((u32)(M2C_FIELD(arg0, u8*, 2) - 4) < 2U) {
        ZeroObjectState();
        return;
    }
    if (M2C_FIELD(arg0, s8*, 4) == 2) {
        despawn_object();
        return;
    }
    func_8002CA54();
}

// clang-format off
#define func_800EB670 func_800EE1B0
#define D_800F6ACC D_800FBB4C
#define D_800F6AD8 D_800FBB58
#define D_800F6AE4 D_800FBB64
#include "../shared/rock_04/func_800EB670.c"
#undef func_800EB670
#undef D_800F6ACC
#undef D_800F6AD8
#undef D_800F6AE4
// clang-format on

#define func_800EB750 func_800EE290
#include "../shared/rock_04/func_800EB750.c"
#undef func_800EB750

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EE360(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EE380(void) {
    ZeroObjectState();
}

#define func_800EB860 func_800EE3A0
#include "../shared/rock_04/func_800EB860.c"
#undef func_800EB860

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EE48C(void) {
    ZeroObjectState();
}

// clang-format off
#define func_800EBFA4 func_800EE4AC
#define D_800F5F04 D_800FBB70
#define D_800F5F0C D_800FBB78
#define D_800F5F8C D_800FBBF8
#include "../shared/rock_09/func_800EBFA4.c"
#undef func_800EBFA4
#undef D_800F5F04
#undef D_800F5F0C
#undef D_800F5F8C

#define func_800EC108 func_800EE610
#define D_800F4BF0 D_800FA85C
#define func_800ECAA0 func_800EEFA8
#include "../shared/rock_09/func_800EC108.c"
#undef func_800EC108
#undef D_800F4BF0
#undef func_800ECAA0
// clang-format on

#define func_80041AB8 func_800EE7A4
#define D_80075FD8 D_800FBC1C
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */
s32 func_8002CA54();  /* extern */
extern u16 D_800CCEDC;

void func_800EE7E0(struct ObjectHeader* arg0) {
    if ((D_800CCEDC == 2) || (arg0->state == 3)) {
        func_8002CA54(arg0, arg0);
        return;
    }
    despawn_object(arg0, arg0);
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EE834(void* arg0) {
    M2C_FIELD(arg0, u8*, 5) = (u8)M2C_FIELD(arg0, u8*, 0x94);
}

// clang-format off
#define func_801EB968 func_800EE840
#define D_801F3738 D_800FBC58
#define animate_object func_800EEF78
#include "../shared/rock_00/func_801EB968.c"
#undef func_801EB968
#undef D_801F3738
#undef animate_object
// clang-format on

#define func_800EC380 func_800EE888
#include "../shared/rock_09/func_800EC380.c"
#undef func_800EC380

#define func_800EC3B8 func_800EE8C0
#define g_Player g_Player
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void animate_object();
void move_object();
s32 func_8002D354(void* arg0, s32 arg1, s32 arg2);
void set_velocity_from_angle(void*, s32);
extern struct X4_PlayerObj g_Player;
#define g_Player (*(struct X4_PlayerObj*)&g_Player)

void func_800EE8C0(struct X4_MainObj* self) {
    struct X4_PlayerObj* pl;
    s32 v;
    s32 dx;

    animate_object();
    move_object(self);
    pl = &g_Player;
    set_velocity_from_angle(
        self,
        func_8002D354(self, pl->x_pos.val, pl->y_pos.val + 0xFFB00000) & 0xFF);
    v = self->x_speed + self->x_speed / 2;
    self->x_speed = v;
    v = (v < 0 ? -v : v) + 0x20000;
    dx = pl->x_pos.val - self->x_pos.val;
    if (dx < 0) {
        dx = self->x_pos.val - pl->x_pos.val;
    }
    if (v >= dx || --self->unk7C == 0) {
        self->action = 3;
        self->action_phase = 0;
    }
}
#undef g_Player
#undef func_800EC3B8
#undef g_Player

#define func_8003744C func_800EE994
#define D_80073C1C D_800FBC60
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

// clang-format off
#define func_800EC4C8 func_800EE9D0
#define D_800F5F04 D_800FBB70
#include "../shared/rock_09/func_800EC4C8.c"
#undef func_800EC4C8
#undef D_800F5F04

#define func_800EC518 func_800EEA20
#define func_800ECAA0 func_800EEFA8
#include "../shared/rock_09/func_800EC518.c"
#undef func_800EC518
#undef func_800ECAA0
// clang-format on

#define func_800EC574 func_800EEA7C
#include "../shared/rock_09/func_800EC574.c"
#undef func_800EC574

#define func_8003744C func_800EEACC
#define D_80073C1C D_800FBC6C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

// clang-format off
#define func_800EC600 func_800EEB08
#define D_800F4BF0 D_800FA85C
#include "../shared/rock_09/func_800EC600.c"
#undef func_800EC600
#undef D_800F4BF0
// clang-format on

#include "common.h"

#define M2C_UNK s32

void animate_object(); /* extern */
void move_object();    /* extern */

void func_800EEB64(s32 arg0) {
    animate_object();
    move_object(arg0);
}

#define func_8003744C func_800EEB90
#define D_80073C1C D_800FBC74
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

// clang-format off
#define func_800EC6C4 func_800EEBCC
#define D_800F4BF0 D_800FA85C
#define D_800F5F04 D_800FBB70
#include "../shared/rock_09/func_800EC6C4.c"
#undef func_800EC6C4
#undef D_800F4BF0
#undef D_800F5F04
// clang-format on

#include "common.h"

#define M2C_UNK s32

void animate_object(); /* extern */
void move_object();    /* extern */

void func_800EEC38(s32 arg0) {
    animate_object();
    move_object(arg0);
}

#define func_8003744C func_800EEC64
#define D_80073C1C D_800FBC7C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

// clang-format off
#define func_800EC798 func_800EECA0
#define D_800F4BF0 D_800FA85C
#include "../shared/rock_09/func_800EC798.c"
#undef func_800EC798
#undef D_800F4BF0
// clang-format on

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EED9C(void* arg0) {
    if (M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
        return;
    }
    M2C_FIELD(arg0, s16*, 0x7C) = (s16)((u16)M2C_FIELD(arg0, s16*, 0x7C) - 1);
}

#define func_800EC8C0 func_800EEDC8
#include "../shared/rock_09/func_800EC8C0.c"
#undef func_800EC8C0

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object(); /* extern */
void move_object();    /* extern */

void func_800EEE00(struct MainObj* arg0) {
    arg0->x_speed = 0;
    arg0->y_speed = 0x20000;
    ((M2C_UNK(*)())move_object)();
    animate_object(arg0);
}

// clang-format off
#define func_801EB968 func_800EEE38
#define D_801F3738 D_800FBC88
#define animate_object func_800EEF78
#include "../shared/rock_00/func_801EB968.c"
#undef func_801EB968
#undef D_801F3738
#undef animate_object

#define func_800EC978 func_800EEE80
#define D_800F5F04 D_800FBB70
#define D_800F4BF0 D_800FA85C
#include "../shared/rock_09/func_800EC978.c"
#undef func_800EC978
#undef D_800F5F04
#undef D_800F4BF0
// clang-format on

#define func_800EC9D0 func_800EEED8
#define g_Player g_Player
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
void move_object();
s32 func_8002D354(void* arg0, s32 arg1, s32 arg2);
void set_velocity_from_angle(void*, s32);
extern struct X4_PlayerObj g_Player;
#define g_Player (*(struct X4_PlayerObj*)&g_Player)

void func_800EEED8(struct X4_MainObj* self) {
    ((void (*)())animate_object)();
    if (--self->unk7C == 0) {
        self->action = 8;
        self->action_phase = 0;
    }
    M2C_FIELD(self, s32*, 0x90) = M2C_FIELD(self, s32*, 0x90) + 1;
    M2C_FIELD(self, s32*, 0x90) = M2C_FIELD(self, u8*, 0x90) & 3;
    if (M2C_FIELD(self, u8*, 0x90) == 0) {
        set_velocity_from_angle(
            self,
            func_8002D354(self, g_Player.x_pos.val, g_Player.y_pos.val) & 0xFF);
    }
    move_object(self);
}
#undef g_Player
#undef func_800EC9D0
#undef g_Player

#define func_800F32A8 func_800EEF78
#include "../shared/rock_08/func_800F32A8.c"
#undef func_800F32A8

#define func_800ECAA0 func_800EEFA8
#include "../shared/rock_09/func_800ECAA0.c"
#undef func_800ECAA0

#define func_80041AB8 func_800EF050
#define D_80075FD8 D_800FBC98
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

// clang-format off
#define func_800EA448 func_800EF08C
#define D_800F5E88 D_800FBC90
#define D_800F5E8C D_800FBC94
#include "../shared/rock_15/func_800EA448.c"
#undef func_800EA448
#undef D_800F5E88
#undef D_800F5E8C
// clang-format on

#define func_800ECC10 func_800EF118
#include "../shared/rock_09/func_800ECC10.c"
#undef func_800ECC10

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EF200(void) {
    ZeroObjectState();
}

#include "common.h"

void func_800EF220(void) {
}
