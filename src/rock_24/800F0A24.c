// clang-format off
#include "../shared/rock_24/func_800F0A24.c"
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"
#define SPAD20 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
extern M2C_UNK D_8007433C;
extern M2C_UNK D_800F77EC;
#define D_800F7800 ((struct X4_MainObj*)D_800F7800)

void func_800F0B90(struct X4_MainObj* arg0) {
    s32 a;
    s32 b;

    arg0->animation_table = D_800F7800->animation_table;
    arg0->bg_offset = D_800F7800->bg_offset;
    arg0->unk16 = 4;
    arg0->air_state = 0;
    arg0->on_screen = 0;
    arg0->terrain_box = 0;
    arg0->attack_box = 0;
    arg0->hurt_box = 0;
    arg0->collision_data = &D_8007433C;
    arg0->unk15 = D_800F7800->unk15;
    arg0->unk40 = 0x140;
    a = func_8002A47C(D_800F7800->id);
    b = func_8002A47C(D_800F7800->id);
    arg0->unk42 = ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
    arg0->sprite_frames =
        (const u8*)(SPAD20 +
                    *(s32*)(func_8002A47C(D_800F7800->id) * 4 + SPAD20));
    ((void (*)(void*, s32))set_animation)(arg0, 9);
    if (arg0->unk15 == 0) {
        arg0->x_pos.i.hi = D_800F7800->x_pos.i.hi - 0x18;
    } else {
        arg0->x_pos.i.hi = D_800F7800->x_pos.i.hi + 0x18;
    }
    arg0->y_pos.i.hi = D_800F7800->y_pos.i.hi - 0xE;
    {
        // !FAKE: depin: dropping it breaks the match (102/111)
        register s32 e asm("$2") = 8;
        // !FAKE: depin: dropping it breaks the match (97/111)
        register s32 f asm("$3") = 4;

        arg0->hp = e;
        arg0->contact_damage = f;
    }
    arg0->x_speed = 0;
    arg0->y_speed = 0;
    arg0->x_accel = 0;
    arg0->gravity = 0;
    arg0->ext.raw[3] = 0;
    D_800F77EC += 1;
    arg0->ext.raw[6] = 0;
    arg0->action = 0;
    arg0->state++;
}
#undef D_800F7800

// clang-format off
#include "../shared/rock_24/func_800F0D4C.c"
INCLUDE_RODATA("rock_24/nonmatchings/F0A24", D_800E99AC);
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"
#define SPAD20 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
extern M2C_UNK D_8007433C;
extern M2C_UNK D_800F77EC;
#define D_800F7800 ((struct X4_MainObj*)D_800F7800)

void func_800F12FC(struct X4_MainObj* arg0) {
    s32 a;
    s32 b;

    arg0->animation_table = D_800F7800->animation_table;
    arg0->bg_offset = D_800F7800->bg_offset;
    arg0->unk16 = 4;
    arg0->air_state = 0;
    arg0->on_screen = 0;
    arg0->terrain_box = 0;
    arg0->attack_box = 0;
    arg0->hurt_box = 0;
    arg0->collision_data = &D_8007433C;
    arg0->unk15 = D_800F7800->unk15;
    arg0->unk40 = 0x140;
    a = func_8002A47C(D_800F7800->id);
    b = func_8002A47C(D_800F7800->id);
    arg0->unk42 = ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
    arg0->sprite_frames =
        (const u8*)(SPAD20 +
                    *(s32*)(func_8002A47C(D_800F7800->id) * 4 + SPAD20));
    ((void (*)(void*, s32))set_animation)(arg0, 0xE);
    if (arg0->unk15 == 0) {
        arg0->x_pos.i.hi = D_800F7800->x_pos.i.hi - 0x18;
    } else {
        arg0->x_pos.i.hi = D_800F7800->x_pos.i.hi + 0x18;
    }
    arg0->y_pos.i.hi = D_800F7800->y_pos.i.hi - 0xE;
    {
        // !FAKE: depin: dropping it breaks the match (102/111)
        register s32 e asm("$2") = 8;
        // !FAKE: depin: dropping it breaks the match (97/111)
        register s32 f asm("$3") = 4;

        arg0->hp = e;
        arg0->contact_damage = f;
    }
    arg0->x_speed = 0;
    arg0->y_speed = 0;
    arg0->x_accel = 0;
    arg0->gravity = 0;
    arg0->ext.raw[3] = 0;
    D_800F77EC += 1;
    arg0->ext.raw[6] = 0;
    arg0->action = 0;
    arg0->state++;
}
#undef D_800F7800

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"
#include "mmx6/rock_24.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
void animate_object();
s32 func_8002A47C(s32);
void* func_8002C458();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_80049E50(void*);
extern s32 D_8007573C[];
extern struct X4_PlayerObj g_Player;
#define g_Player (*(struct X4_PlayerObj*)&g_Player)
extern s16 D_800970AA;
extern u8 D_800E99AC[];
extern s32 D_800F76A4[];
extern s32 D_800F76A8[];
extern s8 D_800F7806;
#define D_1F800020 (*(u8**)SP(0x20))
#define func_80030ECC (*(void (*)(void*)) & func_80030ECC)

void func_800F14B8(void* arg0) {
    u8 tbl[4];
    void* child;
    void* q;
    s32 i;
    s16 angle;
    s32 a;
    s32 b;
    s32 c;
    u8* base;

    __builtin_memcpy(tbl, D_800E99AC, 4);
    ((void (*)(void*))apply_object_motion)(arg0);
    if ((D_800F77D8 != 0) || (D_800F77DC != 0)) {
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x28) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0;
        M2C_FIELD(arg0, s32*, 0x8C) = 0;
        ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x20, 0x20);
        M2C_FIELD(arg0, u8*, 4)++;
        return;
    }
    M2C_FIELD(arg0, s8*, 7) = check_enemy_hits(arg0);
    if (M2C_FIELD(arg0, s8*, 7) < 0) {
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x28) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0;
        M2C_FIELD(arg0, s32*, 0x8C) = 1;
        M2C_FIELD(arg0, s8*, 5) = 10;
    } else {
        M2C_FIELD(arg0, u32*, 0x98) += D_800F7806;
        if ((M2C_FIELD(arg0, u32*, 0x98) >= 0x10) &&
            (M2C_FIELD(arg0, s8*, 5) < 11)) {
            M2C_FIELD(arg0, s32*, 0x20) = 0;
            M2C_FIELD(arg0, s32*, 0x24) = 0;
            M2C_FIELD(arg0, s32*, 0x28) = 0;
            M2C_FIELD(arg0, s32*, 0x2C) = 0;
            M2C_FIELD(arg0, s32*, 0x8C) = 0;
            M2C_FIELD(arg0, void**, 0x50) = 0;
            M2C_FIELD(arg0, void**, 0x54) = 0;
            M2C_FIELD(arg0, s16*, 0x88) = 0x3C;
            M2C_FIELD(arg0, s8*, 5) = 0x14;
        }
    }
    func_80030ECC(arg0);
    switch (M2C_FIELD(arg0, s8*, 5)) {
    case 0:
        if (++M2C_FIELD(arg0, s32*, 0x8C) == 12) {
            M2C_FIELD(arg0, void**, 0x50) = D_800F76A4;
            M2C_FIELD(arg0, void**, 0x54) = D_800F76A8;
            if (g_Player.x_pos.i.hi > M2C_FIELD(arg0, s16*, 0xA)) {
                M2C_FIELD(arg0, u8*, 0x15) = 0x40;
            } else {
                M2C_FIELD(arg0, u8*, 0x15) = 0;
            }
            {
                s32 px = g_Player.x_pos.i.hi;
                s32 py;
                M2C_FIELD(arg0, s32*, 0x90) = px;
                py = g_Player.y_pos.i.hi;
                M2C_FIELD(arg0, s32*, 0x94) = py;
                angle = ratan2(py - M2C_FIELD(arg0, s16*, 0xE),
                               px - M2C_FIELD(arg0, s16*, 0xA));
            }
            M2C_FIELD(arg0, s32*, 0x20) = rcos(angle) * 48;
            M2C_FIELD(arg0, s32*, 0x24) = -rsin(angle) * 48;
            M2C_FIELD(arg0, u8*, 5)++;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, s32*, 0x20) < 0) {
            if ((u32)M2C_FIELD(arg0, s16*, 0xA) < M2C_FIELD(arg0, u32*, 0x90)) {
                M2C_FIELD(arg0, s32*, 0x20) = 0;
                M2C_FIELD(arg0, s16*, 0xA) = M2C_FIELD(arg0, u32*, 0x90);
            }
        } else if (M2C_FIELD(arg0, s32*, 0x20) > 0) {
            if ((u32)M2C_FIELD(arg0, s16*, 0xA) > M2C_FIELD(arg0, u32*, 0x90)) {
                M2C_FIELD(arg0, s32*, 0x20) = 0;
                M2C_FIELD(arg0, s16*, 0xA) = M2C_FIELD(arg0, u32*, 0x90);
            }
        }
        if (M2C_FIELD(arg0, s32*, 0x24) < 0) {
            if ((u32)M2C_FIELD(arg0, s16*, 0xE) > M2C_FIELD(arg0, u32*, 0x94)) {
                M2C_FIELD(arg0, s32*, 0x24) = 0;
                M2C_FIELD(arg0, s16*, 0xE) = M2C_FIELD(arg0, u32*, 0x94);
            }
        } else if (M2C_FIELD(arg0, s32*, 0x24) > 0) {
            if ((u32)M2C_FIELD(arg0, s16*, 0xE) < M2C_FIELD(arg0, u32*, 0x94)) {
                M2C_FIELD(arg0, s32*, 0x24) = 0;
                M2C_FIELD(arg0, s16*, 0xE) = M2C_FIELD(arg0, u32*, 0x94);
            }
        }
        if ((M2C_FIELD(arg0, s32*, 0x20) == 0) &&
            (M2C_FIELD(arg0, s32*, 0x24) == 0)) {
            child = func_8002C458();
            if (child != 0) {
                M2C_FIELD(child, u8*, 0) = M2C_FIELD(arg0, u8*, 0);
                M2C_FIELD(child, u8*, 1) = 0x1A;
                M2C_FIELD(child, u8*, 2) = 0xB;
                M2C_FIELD(child, void**, 0x7C) = arg0;
            }
            M2C_FIELD(arg0, s32**, 0x58) = D_8007573C;
            M2C_FIELD(arg0, s32*, 0x8C) = 0;
            M2C_FIELD(arg0, s32*, 0x90) = 0;
            M2C_FIELD(arg0, u8*, 5)++;
        }
        break;
    case 2:
        if (D_800970AA > M2C_FIELD(arg0, s16*, 0xA)) {
            M2C_FIELD(arg0, u8*, 0x15) = 0x40;
        } else {
            M2C_FIELD(arg0, u8*, 0x15) = 0;
        }
        if (++M2C_FIELD(arg0, s32*, 0x8C) == 60) {
            {
                void* p = D_800F7800;
                M2C_FIELD(arg0, u16*, 0x40) = 0x140;
                a = func_8002A47C(M2C_FIELD(p, s8*, 1));
            }
            b = func_8002A47C(M2C_FIELD(D_800F7800, s8*, 1));
            c = ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
            q = D_800F7800;
            M2C_FIELD(arg0, u16*, 0x42) = c;
            b = func_8002A47C(M2C_FIELD(q, s8*, 1));
            base = D_1F800020;
            M2C_FIELD(arg0, u8**, 0x3C) = base + ((s32*)base)[b];
            ((void (*)(void*, s32))set_animation)(arg0, 0xF);
            M2C_FIELD(arg0, s32*, 0x8C) = 0;
            M2C_FIELD(arg0, s32*, 0x90) = 0;
            M2C_FIELD(arg0, u8*, 5)++;
        }
        break;
    case 3:
        if (D_800970AA > M2C_FIELD(arg0, s16*, 0xA)) {
            M2C_FIELD(arg0, u8*, 0x15) = 0x40;
        } else {
            M2C_FIELD(arg0, u8*, 0x15) = 0;
        }
        if (++M2C_FIELD(arg0, s32*, 0x8C) == 180) {
            if (M2C_FIELD(arg0, u32*, 0x90) < tbl[D_800CCF5F]) {
                child = func_8002C458();
                if (child != 0) {
                    M2C_FIELD(child, u8*, 0) = M2C_FIELD(arg0, u8*, 0);
                    M2C_FIELD(child, u8*, 1) = 0x1A;
                    M2C_FIELD(child, u8*, 2) = 0xD;
                    M2C_FIELD(child, void**, 0x7C) = arg0;
                }
                M2C_FIELD(arg0, s32*, 0x90)++;
            }
            M2C_FIELD(arg0, s32*, 0x8C) = 0;
        }
        break;
    case 10:
        if (--M2C_FIELD(arg0, s32*, 0x8C) == 0) {
            ((void (*)(s32, s32, s32))play_sound)(2, 0x8B, (s32)arg0);
            ((void (*)(void*))func_80049E50)(arg0);
            for (i = 0; i < 6; i++) {
                child = func_8002C458();
                if (child != 0) {
                    M2C_FIELD(child, u8*, 0) = M2C_FIELD(arg0, u8*, 0);
                    M2C_FIELD(child, u8*, 1) = 0x1A;
                    M2C_FIELD(child, u8*, 2) = i + 5;
                    M2C_FIELD(child, u8*, 7) = M2C_FIELD(arg0, u8*, 2);
                    M2C_FIELD(child, s16*, 0xA) = M2C_FIELD(arg0, s16*, 0xA);
                    M2C_FIELD(child, s16*, 0xE) = M2C_FIELD(arg0, s16*, 0xE);
                    M2C_FIELD(child, void**, 0x7C) = arg0;
                }
            }
            M2C_FIELD(arg0, u8*, 4)++;
        }
        break;
    case 20:
        if (--M2C_FIELD(arg0, s16*, 0x88) == 0) {
            M2C_FIELD(arg0, u8*, 3) = 0;
            M2C_FIELD(arg0, u8*, 4)++;
        } else if (M2C_FIELD(arg0, s16*, 0x88) & 1) {
            ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x20, 0x20);
        } else {
            M2C_FIELD(arg0, u8*, 3) = 0;
        }
        break;
    }
    if ((M2C_FIELD(arg0, s8*, 5) != 10) || (M2C_FIELD(arg0, s32*, 0x8C) & 1)) {
        ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x20, 0x20);
    }
    ((void (*)(void*))animate_object)(arg0);
}
#undef func_80030ECC
#undef g_Player

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"
#define SPAD20 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
extern M2C_UNK D_8007433C;
extern M2C_UNK D_800F77EC;
#define D_800F7800 ((struct X4_MainObj*)D_800F7800)

void func_800F1AC0(struct X4_MainObj* arg0) {
    s32 a;
    s32 b;
    u8 bg;

    arg0->animation_table = D_800F7800->animation_table;
    bg = D_800F7800->bg_offset;
    arg0->unk16 = 4;
    arg0->air_state = 0;
    arg0->on_screen = 0;
    arg0->bg_offset = bg;
    arg0->terrain_box = 0;
    arg0->attack_box = 0;
    arg0->hurt_box = 0;
    arg0->collision_data = &D_8007433C;
    arg0->unk15 = D_800F7800->unk15;
    arg0->unk40 = 0x140;
    a = func_8002A47C(D_800F7800->id);
    b = func_8002A47C(D_800F7800->id);
    arg0->unk42 = ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
    arg0->sprite_frames =
        (const u8*)(SPAD20 +
                    *(s32*)(func_8002A47C(D_800F7800->id) * 4 + SPAD20));
    ((void (*)(void*, s32))set_animation)(arg0, 0x12);
    if (arg0->unk15 == 0) {
        arg0->x_pos.i.hi = D_800F7800->x_pos.i.hi - 0x18;
    } else {
        arg0->x_pos.i.hi = D_800F7800->x_pos.i.hi + 0x18;
    }
    arg0->y_pos.i.hi = D_800F7800->y_pos.i.hi - 0xE;
    {
        // !FAKE: depin: dropping it breaks the match (102/111)
        register s32 e asm("$2") = 8;
        // !FAKE: depin: dropping it breaks the match (97/111)
        register s32 f asm("$3") = 4;

        arg0->hp = e;
        arg0->contact_damage = f;
    }
    arg0->x_speed = 0;
    arg0->y_speed = 0;
    arg0->x_accel = 0;
    arg0->gravity = 0;
    arg0->ext.raw[3] = 0;
    D_800F77EC += 1;
    arg0->ext.raw[6] = 0;
    arg0->action = 0;
    arg0->state++;
}
#undef D_800F7800

// clang-format off
#include "../shared/rock_24/func_800F1C7C.c"
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"
#define SPAD20 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
extern M2C_UNK D_8007433C;
extern M2C_UNK D_800F77EC;
#define D_800F7800 ((struct X4_MainObj*)D_800F7800)

void func_800F23C4(struct X4_MainObj* arg0) {
    s32 a;
    s32 b;
    struct X4_MainObj* p;

    p = D_800F7800;
    arg0->animation_table = p->animation_table;
    arg0->bg_offset = p->bg_offset;
    arg0->unk16 = 4;
    arg0->air_state = 0;
    arg0->on_screen = 0;
    arg0->terrain_box = 0;
    arg0->attack_box = 0;
    arg0->hurt_box = 0;
    arg0->collision_data = &D_8007433C;
    arg0->unk15 = D_800F7800->unk15;
    arg0->unk40 = 0x140;
    a = func_8002A47C(D_800F7800->id);
    b = func_8002A47C(D_800F7800->id);
    arg0->unk42 = ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
    arg0->sprite_frames =
        (const u8*)(SPAD20 +
                    *(s32*)(func_8002A47C(D_800F7800->id) * 4 + SPAD20));
    ((void (*)(void*, s32))set_animation)(arg0, 0x16);
    if (arg0->unk15 == 0) {
        arg0->x_pos.i.hi = D_800F7800->x_pos.i.hi - 0x18;
    } else {
        arg0->x_pos.i.hi = D_800F7800->x_pos.i.hi + 0x18;
    }
    arg0->y_pos.i.hi = D_800F7800->y_pos.i.hi - 0xE;
    arg0->contact_damage = 4;
    arg0->hp = 8;
    arg0->x_speed = 0;
    arg0->y_speed = 0;
    arg0->x_accel = 0;
    arg0->gravity = 0;
    arg0->ext.raw[3] = 0;
    D_800F77EC += 1;
    D_800F77F0 = 1;
    *(s16*)((u8*)arg0 + 0x8A) = 0;
    arg0->ext.raw[6] = 0;
    arg0->action = 0;
    arg0->state++;
}
#undef D_800F7800

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
void animate_object();
s32 func_8002A47C(s32);
void* func_8002C458();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_80049E50(void*);
extern s32 D_8007573C[];
extern struct X4_PlayerObj g_Player;
#define g_Player (*(struct X4_PlayerObj*)&g_Player)
extern s16 D_800970AA;
extern s32 D_800F76A4[];
extern s32 D_800F76A8[];
extern s8 D_800F7806;
#define D_1F800020 (*(u8**)SP(0x20))
#define func_80030ECC (*(void (*)(void*)) & func_80030ECC)

void func_800F2590(void* arg0) {
    void* child;
    void* q;
    s32 i;
    s16 angle;
    s32 a;
    s32 b;
    s32 c;
    u8* base;

    ((void (*)(void*))apply_object_motion)(arg0);
    if ((D_800F77D8 != 0) || (D_800F77DC != 0)) {
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x28) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0;
        M2C_FIELD(arg0, s32*, 0x8C) = 0;
        ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x20, 0x20);
        M2C_FIELD(arg0, u8*, 4)++;
        return;
    }
    M2C_FIELD(arg0, s8*, 7) = check_enemy_hits(arg0);
    if (M2C_FIELD(arg0, s8*, 7) < 0) {
        D_800F77E8 = 0;
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x8C) = 1;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x28) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0;
        M2C_FIELD(arg0, s16*, 0x8A) = 0;
        M2C_FIELD(arg0, s8*, 5) = 10;
    } else {
        if (M2C_FIELD(arg0, s16*, 0x8A) != 0) {
            if (--M2C_FIELD(arg0, s16*, 0x8A) != 0) {
                // !FAKE: goto skips the reset block from three tests; one ternary test moved bytes
                goto block_skip;
            }
            D_800F77E8 = 0;
        } else {
            M2C_FIELD(arg0, u32*, 0x98) += D_800F7806;
            if (M2C_FIELD(arg0, u32*, 0x98) < 0x10) {
                // !FAKE: goto skips the reset block from three tests; one ternary test moved bytes
                goto block_skip;
            }
            if (M2C_FIELD(arg0, s8*, 5) >= 11) {
                // !FAKE: goto skips the reset block from three tests; one ternary test moved bytes
                goto block_skip;
            }
            D_800F77E8 = 0;
        }
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x28) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0;
        M2C_FIELD(arg0, s32*, 0x8C) = 0;
        M2C_FIELD(arg0, void**, 0x50) = 0;
        M2C_FIELD(arg0, void**, 0x54) = 0;
        M2C_FIELD(arg0, s16*, 0x88) = 0x3C;
        M2C_FIELD(arg0, s8*, 5) = 0x14;
    }
block_skip:
    func_80030ECC(arg0);
    switch (M2C_FIELD(arg0, s8*, 5)) {
    case 0:
        if (++M2C_FIELD(arg0, s32*, 0x8C) == 12) {
            M2C_FIELD(arg0, void**, 0x50) = D_800F76A4;
            M2C_FIELD(arg0, void**, 0x54) = D_800F76A8;
            if (g_Player.x_pos.i.hi > M2C_FIELD(arg0, s16*, 0xA)) {
                M2C_FIELD(arg0, u8*, 0x15) = 0x40;
            } else {
                M2C_FIELD(arg0, u8*, 0x15) = 0;
            }
            {
                s32 px = g_Player.x_pos.i.hi;
                s32 py;
                M2C_FIELD(arg0, s32*, 0x90) = px;
                py = g_Player.y_pos.i.hi;
                M2C_FIELD(arg0, s32*, 0x94) = py;
                angle = ratan2(py - M2C_FIELD(arg0, s16*, 0xE),
                               px - M2C_FIELD(arg0, s16*, 0xA));
            }
            M2C_FIELD(arg0, s32*, 0x20) = rcos(angle) * 48;
            M2C_FIELD(arg0, s32*, 0x24) = -rsin(angle) * 48;
            M2C_FIELD(arg0, u8*, 5)++;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, s32*, 0x20) < 0) {
            if ((u32)M2C_FIELD(arg0, s16*, 0xA) < M2C_FIELD(arg0, u32*, 0x90)) {
                M2C_FIELD(arg0, s32*, 0x20) = 0;
                M2C_FIELD(arg0, s16*, 0xA) = M2C_FIELD(arg0, u32*, 0x90);
            }
        } else if (M2C_FIELD(arg0, s32*, 0x20) > 0) {
            if ((u32)M2C_FIELD(arg0, s16*, 0xA) > M2C_FIELD(arg0, u32*, 0x90)) {
                M2C_FIELD(arg0, s32*, 0x20) = 0;
                M2C_FIELD(arg0, s16*, 0xA) = M2C_FIELD(arg0, u32*, 0x90);
            }
        }
        if (M2C_FIELD(arg0, s32*, 0x24) < 0) {
            if ((u32)M2C_FIELD(arg0, s16*, 0xE) > M2C_FIELD(arg0, u32*, 0x94)) {
                M2C_FIELD(arg0, s32*, 0x24) = 0;
                M2C_FIELD(arg0, s16*, 0xE) = M2C_FIELD(arg0, u32*, 0x94);
            }
        } else if (M2C_FIELD(arg0, s32*, 0x24) > 0) {
            if ((u32)M2C_FIELD(arg0, s16*, 0xE) < M2C_FIELD(arg0, u32*, 0x94)) {
                M2C_FIELD(arg0, s32*, 0x24) = 0;
                M2C_FIELD(arg0, s16*, 0xE) = M2C_FIELD(arg0, u32*, 0x94);
            }
        }
        if ((M2C_FIELD(arg0, s32*, 0x20) == 0) &&
            (M2C_FIELD(arg0, s32*, 0x24) == 0)) {
            child = func_8002C458();
            if (child != 0) {
                M2C_FIELD(child, u8*, 0) = M2C_FIELD(arg0, u8*, 0);
                M2C_FIELD(child, u8*, 1) = 0x1A;
                M2C_FIELD(child, u8*, 2) = 0xB;
                M2C_FIELD(child, void**, 0x7C) = arg0;
            }
            M2C_FIELD(arg0, s32**, 0x58) = D_8007573C;
            M2C_FIELD(arg0, s32*, 0x8C) = 0;
            M2C_FIELD(arg0, s32*, 0x90) = 0;
            M2C_FIELD(arg0, u8*, 5)++;
        }
        break;
    case 2:
        if (D_800970AA > M2C_FIELD(arg0, s16*, 0xA)) {
            M2C_FIELD(arg0, u8*, 0x15) = 0x40;
        } else {
            M2C_FIELD(arg0, u8*, 0x15) = 0;
        }
        if (++M2C_FIELD(arg0, s32*, 0x8C) == 60) {
            {
                void* p = D_800F7800;
                M2C_FIELD(arg0, u16*, 0x40) = 0x140;
                a = func_8002A47C(M2C_FIELD(p, s8*, 1));
            }
            b = func_8002A47C(M2C_FIELD(D_800F7800, s8*, 1));
            c = ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
            q = D_800F7800;
            M2C_FIELD(arg0, u16*, 0x42) = c;
            b = func_8002A47C(M2C_FIELD(q, s8*, 1));
            base = D_1F800020;
            M2C_FIELD(arg0, u8**, 0x3C) = base + ((s32*)base)[b];
            ((void (*)(void*, s32))set_animation)(arg0, 0x17);
            M2C_FIELD(arg0, s32*, 0x8C) = 0;
            D_800F77E8 = 1;
            M2C_FIELD(arg0, s16*, 0x8A) = 0xB4;
            M2C_FIELD(arg0, u8*, 5)++;
        }
        break;
    case 3:
        if (D_800970AA > M2C_FIELD(arg0, s16*, 0xA)) {
            M2C_FIELD(arg0, u8*, 0x15) = 0x40;
        } else {
            M2C_FIELD(arg0, u8*, 0x15) = 0;
        }
        break;
    case 10:
        if (--M2C_FIELD(arg0, s32*, 0x8C) == 0) {
            ((void (*)(s32, s32, s32))play_sound)(2, 0x8B, (s32)arg0);
            ((void (*)(void*))func_80049E50)(arg0);
            for (i = 0; i < 6; i++) {
                child = func_8002C458();
                if (child != 0) {
                    M2C_FIELD(child, u8*, 0) = M2C_FIELD(arg0, u8*, 0);
                    M2C_FIELD(child, u8*, 1) = 0x1A;
                    M2C_FIELD(child, u8*, 2) = i + 5;
                    M2C_FIELD(child, u8*, 7) = M2C_FIELD(arg0, u8*, 2);
                    M2C_FIELD(child, s16*, 0xA) = M2C_FIELD(arg0, s16*, 0xA);
                    M2C_FIELD(child, s16*, 0xE) = M2C_FIELD(arg0, s16*, 0xE);
                    M2C_FIELD(child, void**, 0x7C) = arg0;
                }
            }
            M2C_FIELD(arg0, u8*, 4)++;
        }
        break;
    case 20:
        if (--M2C_FIELD(arg0, s16*, 0x88) == 0) {
            M2C_FIELD(arg0, u8*, 3) = 0;
            M2C_FIELD(arg0, u8*, 4)++;
        } else if (M2C_FIELD(arg0, s16*, 0x88) & 1) {
            ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x20, 0x20);
        } else {
            M2C_FIELD(arg0, u8*, 3) = 0;
        }
        break;
    }
    if (((M2C_FIELD(arg0, s8*, 5) != 10) && (M2C_FIELD(arg0, s8*, 5) != 20)) ||
        (M2C_FIELD(arg0, s32*, 0x8C) & 1)) {
        ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x20, 0x20);
    }
    ((void (*)(void*))animate_object)(arg0);
}
#undef func_80030ECC
#undef g_Player

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"
#define SPAD20 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
extern M2C_UNK D_8007433C;
extern M2C_UNK D_800F77EC;
#define D_800F7800 ((struct X4_MainObj*)D_800F7800)

void func_800F2B5C(struct X4_MainObj* arg0) {
    s32 a;
    s32 b;
    struct X4_MainObj* p;

    p = D_800F7800;
    arg0->animation_table = p->animation_table;
    arg0->bg_offset = p->bg_offset;
    arg0->unk16 = 4;
    arg0->air_state = 0;
    arg0->on_screen = 0;
    arg0->terrain_box = 0;
    arg0->attack_box = 0;
    arg0->hurt_box = 0;
    arg0->collision_data = &D_8007433C;
    arg0->unk15 = D_800F7800->unk15;
    arg0->unk40 = 0x140;
    a = func_8002A47C(D_800F7800->id);
    b = func_8002A47C(D_800F7800->id);
    arg0->unk42 = ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
    arg0->sprite_frames =
        (const u8*)(SPAD20 +
                    *(s32*)(func_8002A47C(D_800F7800->id) * 4 + SPAD20));
    ((void (*)(void*, s32))set_animation)(arg0, 0x1A);
    if (arg0->unk15 == 0) {
        arg0->x_pos.i.hi = D_800F7800->x_pos.i.hi - 0x18;
    } else {
        arg0->x_pos.i.hi = D_800F7800->x_pos.i.hi + 0x18;
    }
    arg0->y_pos.i.hi = D_800F7800->y_pos.i.hi - 0xE;
    arg0->contact_damage = 4;
    arg0->hp = 8;
    arg0->x_speed = 0;
    arg0->y_speed = 0;
    arg0->x_accel = 0;
    arg0->gravity = 0;
    arg0->ext.raw[3] = 0;
    D_800F77EC += 1;
    D_800F77F4 = 1;
    *(s16*)((u8*)arg0 + 0x8A) = 0;
    arg0->action = 0;
    arg0->state++;
}
#undef D_800F7800

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
void animate_object();
s32 func_8002A47C(s32);
void* func_8002C458();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_80049E50(void*);
extern s32 D_8007573C[];
extern struct X4_PlayerObj g_Player;
#define g_Player (*(struct X4_PlayerObj*)&g_Player)
extern s16 D_800970AA;
extern s32 D_800F76A4[];
extern s32 D_800F76A8[];
extern s8 D_800F7806;
#define D_1F800020 (*(u8**)SP(0x20))
#define func_80030ECC (*(void (*)(void*)) & func_80030ECC)

void func_800F2D24(void* arg0) {
    void* child;
    void* q;
    s32 i;
    s16 angle;
    s32 a;
    s32 b;
    s32 c;
    u8* base;

    ((void (*)(void*))apply_object_motion)(arg0);
    if ((D_800F77D8 != 0) || (D_800F77DC != 0)) {
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x28) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0;
        M2C_FIELD(arg0, s32*, 0x8C) = 0;
        ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x20, 0x20);
        M2C_FIELD(arg0, u8*, 4)++;
        return;
    }
    M2C_FIELD(arg0, s8*, 7) = check_enemy_hits(arg0);
    if (M2C_FIELD(arg0, s8*, 7) < 0) {
        M2C_FIELD(arg0, s32*, 0x8C) = 1;
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x28) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0;
        M2C_FIELD(arg0, s16*, 0x8A) = 0;
        M2C_FIELD(arg0, s8*, 5) = 10;
    } else {
        if (M2C_FIELD(arg0, s16*, 0x8A) != 0) {
            if (--M2C_FIELD(arg0, s16*, 0x8A) != 0) {
                // !FAKE: goto skips the reset block from three tests; one ternary test moved bytes
                goto block_skip;
            }
        } else {
            M2C_FIELD(arg0, u32*, 0x98) += D_800F7806;
            if (M2C_FIELD(arg0, u32*, 0x98) < 0x10) {
                // !FAKE: goto skips the reset block from three tests; one ternary test moved bytes
                goto block_skip;
            }
            if (M2C_FIELD(arg0, s8*, 5) >= 11) {
                // !FAKE: goto skips the reset block from three tests; one ternary test moved bytes
                goto block_skip;
            }
        }
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x28) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0;
        M2C_FIELD(arg0, s32*, 0x8C) = 0;
        M2C_FIELD(arg0, void**, 0x50) = 0;
        M2C_FIELD(arg0, void**, 0x54) = 0;
        M2C_FIELD(arg0, s16*, 0x88) = 0x3C;
        M2C_FIELD(arg0, s8*, 5) = 0x14;
    }
block_skip:
    func_80030ECC(arg0);
    switch (M2C_FIELD(arg0, s8*, 5)) {
    case 0:
        if (++M2C_FIELD(arg0, s32*, 0x8C) == 12) {
            M2C_FIELD(arg0, void**, 0x50) = D_800F76A4;
            M2C_FIELD(arg0, void**, 0x54) = D_800F76A8;
            if (g_Player.x_pos.i.hi > M2C_FIELD(arg0, s16*, 0xA)) {
                M2C_FIELD(arg0, u8*, 0x15) = 0x40;
            } else {
                M2C_FIELD(arg0, u8*, 0x15) = 0;
            }
            {
                s32 px = g_Player.x_pos.i.hi;
                s32 py;
                M2C_FIELD(arg0, s32*, 0x90) = px;
                py = g_Player.y_pos.i.hi;
                M2C_FIELD(arg0, s32*, 0x94) = py;
                angle = ratan2(py - M2C_FIELD(arg0, s16*, 0xE),
                               px - M2C_FIELD(arg0, s16*, 0xA));
            }
            M2C_FIELD(arg0, s32*, 0x20) = rcos(angle) * 48;
            M2C_FIELD(arg0, s32*, 0x24) = -rsin(angle) * 48;
            M2C_FIELD(arg0, u8*, 5)++;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, s32*, 0x20) < 0) {
            if ((u32)M2C_FIELD(arg0, s16*, 0xA) < M2C_FIELD(arg0, u32*, 0x90)) {
                M2C_FIELD(arg0, s32*, 0x20) = 0;
                M2C_FIELD(arg0, s16*, 0xA) = M2C_FIELD(arg0, u32*, 0x90);
            }
        } else if (M2C_FIELD(arg0, s32*, 0x20) > 0) {
            if ((u32)M2C_FIELD(arg0, s16*, 0xA) > M2C_FIELD(arg0, u32*, 0x90)) {
                M2C_FIELD(arg0, s32*, 0x20) = 0;
                M2C_FIELD(arg0, s16*, 0xA) = M2C_FIELD(arg0, u32*, 0x90);
            }
        }
        if (M2C_FIELD(arg0, s32*, 0x24) < 0) {
            if ((u32)M2C_FIELD(arg0, s16*, 0xE) > M2C_FIELD(arg0, u32*, 0x94)) {
                M2C_FIELD(arg0, s32*, 0x24) = 0;
                M2C_FIELD(arg0, s16*, 0xE) = M2C_FIELD(arg0, u32*, 0x94);
            }
        } else if (M2C_FIELD(arg0, s32*, 0x24) > 0) {
            if ((u32)M2C_FIELD(arg0, s16*, 0xE) < M2C_FIELD(arg0, u32*, 0x94)) {
                M2C_FIELD(arg0, s32*, 0x24) = 0;
                M2C_FIELD(arg0, s16*, 0xE) = M2C_FIELD(arg0, u32*, 0x94);
            }
        }
        if ((M2C_FIELD(arg0, s32*, 0x20) == 0) &&
            (M2C_FIELD(arg0, s32*, 0x24) == 0)) {
            child = func_8002C458();
            if (child != 0) {
                M2C_FIELD(child, u8*, 0) = M2C_FIELD(arg0, u8*, 0);
                M2C_FIELD(child, u8*, 1) = 0x1A;
                M2C_FIELD(child, u8*, 2) = 0xB;
                M2C_FIELD(child, void**, 0x7C) = arg0;
            }
            M2C_FIELD(arg0, s32**, 0x58) = D_8007573C;
            M2C_FIELD(arg0, s32*, 0x8C) = 0;
            M2C_FIELD(arg0, s32*, 0x90) = 0;
            M2C_FIELD(arg0, u8*, 5)++;
        }
        break;
    case 2:
        if (D_800970AA > M2C_FIELD(arg0, s16*, 0xA)) {
            M2C_FIELD(arg0, u8*, 0x15) = 0x40;
        } else {
            M2C_FIELD(arg0, u8*, 0x15) = 0;
        }
        if (++M2C_FIELD(arg0, s32*, 0x8C) == 60) {
            {
                void* p = D_800F7800;
                M2C_FIELD(arg0, u16*, 0x40) = 0x140;
                a = func_8002A47C(M2C_FIELD(p, s8*, 1));
            }
            b = func_8002A47C(M2C_FIELD(D_800F7800, s8*, 1));
            c = ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
            q = D_800F7800;
            M2C_FIELD(arg0, u16*, 0x42) = c;
            b = func_8002A47C(M2C_FIELD(q, s8*, 1));
            base = D_1F800020;
            M2C_FIELD(arg0, u8**, 0x3C) = base + ((s32*)base)[b];
            ((void (*)(void*, s32))set_animation)(arg0, 0x1B);
            M2C_FIELD(arg0, s32*, 0x8C) = 0;
            M2C_FIELD(arg0, s16*, 0x8A) = 0xB4;
            M2C_FIELD(arg0, u8*, 5)++;
        }
        break;
    case 3:
        if (g_Player.x_pos.i.hi > M2C_FIELD(arg0, s16*, 0xA)) {
            M2C_FIELD(arg0, u8*, 0x15) = 0x40;
        } else {
            M2C_FIELD(arg0, u8*, 0x15) = 0;
        }
        if (g_Player.hp != 0) {
            if (g_Player.x_pos.val > M2C_FIELD(arg0, s32*, 8)) {
                g_Player.x_pos.val -= 0xC000;
                if (g_Player.x_pos.val < M2C_FIELD(arg0, s32*, 8)) {
                    g_Player.x_pos.val = M2C_FIELD(arg0, s32*, 8);
                }
            } else if (g_Player.x_pos.val < M2C_FIELD(arg0, s32*, 8)) {
                g_Player.x_pos.val += 0xC000;
                if (M2C_FIELD(arg0, s32*, 8) < g_Player.x_pos.val) {
                    g_Player.x_pos.val = M2C_FIELD(arg0, s32*, 8);
                }
            }
        }
        break;
    case 10:
        if (--M2C_FIELD(arg0, s32*, 0x8C) == 0) {
            ((void (*)(s32, s32, s32))play_sound)(2, 0x8B, (s32)arg0);
            ((void (*)(void*))func_80049E50)(arg0);
            for (i = 0; i < 6; i++) {
                child = func_8002C458();
                if (child != 0) {
                    M2C_FIELD(child, u8*, 0) = M2C_FIELD(arg0, u8*, 0);
                    M2C_FIELD(child, u8*, 1) = 0x1A;
                    M2C_FIELD(child, u8*, 2) = i + 5;
                    M2C_FIELD(child, u8*, 7) = M2C_FIELD(arg0, u8*, 2);
                    M2C_FIELD(child, s16*, 0xA) = M2C_FIELD(arg0, s16*, 0xA);
                    M2C_FIELD(child, s16*, 0xE) = M2C_FIELD(arg0, s16*, 0xE);
                    M2C_FIELD(child, void**, 0x7C) = arg0;
                }
            }
            M2C_FIELD(arg0, u8*, 4)++;
        }
        break;
    case 20:
        if (--M2C_FIELD(arg0, s16*, 0x88) == 0) {
            M2C_FIELD(arg0, u8*, 3) = 0;
            M2C_FIELD(arg0, u8*, 4)++;
        } else if (M2C_FIELD(arg0, s16*, 0x88) & 1) {
            ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x20, 0x20);
        } else {
            M2C_FIELD(arg0, u8*, 3) = 0;
        }
        break;
    }
    if (((M2C_FIELD(arg0, s8*, 5) != 10) && (M2C_FIELD(arg0, s8*, 5) != 20)) ||
        (M2C_FIELD(arg0, s32*, 0x8C) & 1)) {
        ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x20, 0x20);
    }
    ((void (*)(void*))animate_object)(arg0);
}
#undef func_80030ECC
#undef g_Player

// clang-format off
#include "../shared/rock_24/func_800F3348.c"
// clang-format on

#include "common.h"
#include "mmx6/rock_24.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();                          /* extern */
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK apply_object_motion();                  /* extern */
s32 func_80030ECC();                            /* extern */
s32 check_enemy_hits(void*);                    /* extern */
M2C_UNK func_80049E50(void*);                   /* extern */

void func_800F3660(void* arg0) {
    s16 temp_a0;
    s16 temp_a0_2;
    s16 var_a1;
    s32 temp_v0;
    s32 temp_v0_2;
    s8 temp_v1;
    u32 temp_v0_3;
    u32 temp_v0_4;

    if ((D_800F77D8 != 0) || (D_800F77DC != 0)) {
        M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
        return;
    }
    if (((u32)M2C_FIELD(arg0, u32*, 0x8C) >= 5U) &&
        (check_enemy_hits(arg0) < 0)) {
        func_80049E50(arg0);
        M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
        return;
    }
    temp_a0 = M2C_FIELD(arg0, s16*, 0xA);
    var_a1 = M2C_FIELD(D_800F7800, s16*, 0xA);
    temp_v0 = var_a1 - temp_a0;
    if (temp_v0 >= 0) {
        if (temp_v0 >= 0x18) {

        } else {
            // !FAKE: range test needs per-sign compares jumping to one shared block (C0144); abs() form folds to a negate
            goto block_10;
        }
    } else if ((temp_a0 - var_a1) < 0x18) {
    block_10:
        temp_a0_2 = M2C_FIELD(arg0, s16*, 0xE);
        var_a1 = M2C_FIELD(D_800F7800, s16*, 0xE);
        temp_v0_2 = var_a1 - temp_a0_2;
        if (temp_v0_2 >= 0) {
            if (temp_v0_2 >= 0x20) {

            } else {
                // !FAKE: range test needs per-sign compares jumping to one shared block (C0144); abs() form folds to a negate
                goto block_14;
            }
        } else if ((temp_a0_2 - var_a1) < 0x20) {
        block_14:
            if (M2C_FIELD(D_800F7800, s8*, 5) != 7) {
                D_800F77DC = 1;
                M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
            }
        }
    }
    func_80030ECC(arg0, var_a1);
    temp_v1 = M2C_FIELD(arg0, s8*, 5);
    switch (temp_v1) { /* irregular */
    case 0:
        temp_v0_3 = M2C_FIELD(arg0, u32*, 0x8C) + 1;
        M2C_FIELD(arg0, u32*, 0x8C) = temp_v0_3;
        if (temp_v0_3 == 0x3C) {
            M2C_FIELD(arg0, s32*, 0x50) = 0;
            M2C_FIELD(arg0, s32*, 0x54) = 0;
            M2C_FIELD(arg0, s8*, 5) = (s8)((u8)M2C_FIELD(arg0, s8*, 5) + 1);
        }
        break;
    case 1:
        temp_v0_4 = M2C_FIELD(arg0, u32*, 0x8C) + 1;
        M2C_FIELD(arg0, u32*, 0x8C) = temp_v0_4;
        if (temp_v0_4 == 0x50) {
            M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
        }
        break;
    }
    if ((M2C_FIELD(arg0, s8*, 5) != 1) || (M2C_FIELD(arg0, u32*, 0x8C) & 1)) {
        func_8002CCB0(arg0, 0x20, 0x20);
    }
    animate_object(arg0);
    apply_object_motion(arg0);
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"
#define SPAD20 (*(s32*)0x1F800020)

s32 set_animation();
void animate_object();
s32 func_8002A47C(s32);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
#define D_800F7800 ((struct X4_MainObj*)D_800F7800)

void func_800F3854(struct X4_MainObj* arg0) {
    struct X4_MainObj* p;
    s32 a;
    s32 b;

    p = *(struct X4_MainObj**)((u8*)arg0 + 0x7C);
    arg0->unk15 = p->unk15;
    arg0->x_pos.i.hi = p->x_pos.i.hi;
    arg0->y_pos.i.hi = p->y_pos.i.hi;
    if (p->state == 2) {
        arg0->state++;
        return;
    }
    switch (arg0->action) {
    case 0:
        if (p->unk7 > 0) {
            arg0->unk40 = 0x140;
            a = func_8002A47C(D_800F7800->id);
            b = func_8002A47C(D_800F7800->id);
            arg0->unk42 = ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
            arg0->sprite_frames =
                (const u8*)(SPAD20 + *(s32*)(func_8002A47C(D_800F7800->id) * 4 +
                                             SPAD20));
            ((void (*)(void*, s32))set_animation)(arg0, 0x1E);
            func_8002CCB0(arg0, 0x20, 0x20);
            animate_object(arg0);
            {
                // !FAKE: depin: dropping it breaks the match (107/110)
                register s32 t asm("$2") = (u8)arg0->action + 1;

                arg0->action = t;
            }
        }
        break;
    case 1:
        if (arg0->animation_step.fields.relative_step == 0) {
            arg0->action--;
        }
        func_8002CCB0(arg0, 0x20, 0x20);
        animate_object(arg0);
        break;
    }
    apply_object_motion(arg0);
}
#undef D_800F7800

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"
#define SPAD20 (*(s32*)0x1F800020)

s32 play_sound();
s32 set_animation();
s32 func_8002A47C(s32);
extern s32 D_8007573C[];
extern struct X4_PlayerObj g_Player;
#define g_Player (*(struct X4_PlayerObj*)&g_Player)
extern M2C_UNK D_800F76B8;
extern M2C_UNK D_800F76BC;
#define D_800F7800 ((struct X4_MainObj*)D_800F7800)

void func_800F3A0C(struct X4_MainObj* arg0) {
    struct X4_MainObj* p;
    struct X4_MainObj* q;
    u8 bg;
    s32 a;
    s32 b;
    s16 angle;

    p = D_800F7800;
    arg0->animation_table = p->animation_table;
    bg = p->bg_offset;
    {
        s32 k = 3;

        arg0->unk16 = k;
    }
    arg0->air_state = 0;
    arg0->on_screen = 0;
    arg0->attack_box = &D_800F76B8;
    arg0->hurt_box = &D_800F76BC;
    arg0->collision_data = D_8007573C;
    arg0->bg_offset = bg;
    arg0->terrain_box = 0;
    arg0->unk40 = 0x140;
    a = func_8002A47C(D_800F7800->id);
    b = func_8002A47C(D_800F7800->id);
    arg0->unk42 = ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
    arg0->sprite_frames =
        (const u8*)(SPAD20 +
                    *(s32*)(func_8002A47C(D_800F7800->id) * 4 + SPAD20));
    ((void (*)(void*, s32))set_animation)(arg0, 0xD);
    q = *(struct X4_MainObj**)((u8*)arg0 + 0x7C);
    arg0->x_pos.i.hi = q->x_pos.i.hi;
    arg0->y_pos.i.hi = q->y_pos.i.hi;
    angle = ratan2(g_Player.y_pos.i.hi - arg0->y_pos.i.hi,
                   g_Player.x_pos.i.hi - arg0->x_pos.i.hi);
    arg0->x_speed = rcos(angle) << 6;
    arg0->y_speed = -rsin(angle) << 6;
    if (arg0->x_speed < 0) {
        arg0->unk15 = 0;
    } else {
        arg0->unk15 = 0x40;
    }
    arg0->x_accel = 0;
    arg0->gravity = 0;
    arg0->hp = 1;
    arg0->contact_damage = 4;
    arg0->ext.raw[3] = 0;
    ((void (*)(s32, s32, void*))play_sound)(2, 0x8C, arg0);
    arg0->action = 0;
    {
        // !FAKE: depin: dropping it breaks the match (121/124)
        register s32 t asm("$3") = (u8)arg0->state + 1;

        arg0->state = t;
    }
}
#undef D_800F7800
#undef g_Player

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"
#define SPAD20 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
extern s32 D_8007573C[];
#define D_800F7800 ((struct X4_MainObj*)D_800F7800)

void func_800F3BFC(struct X4_MainObj* arg0) {
    struct X4_MainObj* p;
    struct X4_MainObj* q;
    u8 bg;
    s32 a;
    s32 b;

    p = D_800F7800;
    arg0->animation_table = p->animation_table;
    bg = p->bg_offset;
    arg0->unk16 = 3;
    arg0->air_state = 0;
    arg0->on_screen = 0;
    arg0->collision_data = D_8007573C;
    arg0->bg_offset = bg;
    arg0->terrain_box = 0;
    arg0->attack_box = 0;
    arg0->hurt_box = 0;
    arg0->unk40 = 0x540;
    a = func_8002A47C(D_800F7800->id);
    b = func_8002A47C(D_800F7800->id);
    arg0->unk42 = (((a + 1) * 4 + 0x20) % 16) | (((b + 9) / 4 + 0x1E0) << 6);
    arg0->sprite_frames =
        (const u8*)(SPAD20 +
                    *(s32*)(func_8002A47C(D_800F7800->id) * 4 + SPAD20 + 4));
    ((void (*)(void*, s32))set_animation)(arg0, 0x1F);
    q = *(struct X4_MainObj**)((u8*)arg0 + 0x7C);
    arg0->unk15 = q->unk15;
    arg0->x_pos.i.hi = q->x_pos.i.hi;
    arg0->y_pos.i.hi = q->y_pos.i.hi - 0xC;
    arg0->hp = 2;
    arg0->x_speed = 0;
    arg0->y_speed = 0;
    arg0->x_accel = 0;
    arg0->gravity = 0;
    arg0->contact_damage = 4;
    arg0->ext.raw[3] = 0;
    arg0->action = 0;
    arg0->state++;
}
#undef D_800F7800

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void animate_object();
s32 func_8002A47C(s32);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_80049E50(void*);
extern struct X4_PlayerObj g_Player;
#define g_Player (*(struct X4_PlayerObj*)&g_Player)
extern s16 D_800970AA;
extern s32 D_800F76C0[];
extern s32 D_800F76C4[];
#define D_1F800020 (*(u8**)SP(0x20))

void func_800F3D74(void* arg0) {
    s32 a;
    s32 b;
    // !FAKE: depin: dropping it breaks the match (189/194)
    register s32 t asm("$3");
    u8* base;
    u8 st;
    s32 c;
    void* q;

    if ((D_800F77D8 != 0) || (D_800F77DC != 0)) {
        M2C_FIELD(arg0, u8*, 4)++;
        return;
    }
    if ((check_enemy_hits(arg0) < 0) ||
        (((s32(*)(void*))func_80030ECC)(arg0) != 0)) {
        func_80049E50(arg0);
        M2C_FIELD(arg0, u8*, 4)++;
        return;
    }
    switch (M2C_FIELD(arg0, s8*, 5)) {
    case 0:
        if (++M2C_FIELD(arg0, s32*, 0x8C) == 0x1E) {
            {
                void* p = D_800F7800;
                M2C_FIELD(arg0, u16*, 0x40) = 0x540;
                a = func_8002A47C(M2C_FIELD(p, s8*, 1));
            }
            b = func_8002A47C(M2C_FIELD(D_800F7800, s8*, 1));
            c = (((a + 1) * 4 + 0x20) % 16) | (((b + 9) / 4 + 0x1E0) << 6);
            q = D_800F7800;
            M2C_FIELD(arg0, u16*, 0x42) = c;
            b = func_8002A47C(M2C_FIELD(q, s8*, 1));
            base = D_1F800020;
            M2C_FIELD(arg0, u8**, 0x3C) = base + ((s32*)base)[b + 1];
            set_animation(arg0, 0x20);
            {
                // !FAKE: depin: dropping it breaks the match (190/194)
                register void* t0 asm("$2") = D_800F76C0;
                // !FAKE: depin: dropping it breaks the match (188/194)
                register void* t1 asm("$3") = D_800F76C4;
                M2C_FIELD(arg0, void**, 0x50) = t0;
                M2C_FIELD(arg0, void**, 0x54) = t1;
            }
            if (M2C_FIELD(arg0, s16*, 0xA) < D_800970AA) {
                M2C_FIELD(arg0, u8*, 0x15) = 0x40;
                M2C_FIELD(arg0, s32*, 0x20) = 0x8000;
            } else {
                M2C_FIELD(arg0, u8*, 0x15) = 0;
                M2C_FIELD(arg0, s32*, 0x20) = -0x8000;
            }
            M2C_FIELD(arg0, s8*, 6) = 0;
            M2C_FIELD(arg0, u8*, 5)++;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, s16*, 0xE) < g_Player.y_pos.i.hi) {
            M2C_FIELD(arg0, s16*, 0xE)++;
        } else if (g_Player.y_pos.i.hi < M2C_FIELD(arg0, s16*, 0xE)) {
            M2C_FIELD(arg0, s16*, 0xE)--;
        }
        st = M2C_FIELD(arg0, u8*, 6);
        switch (M2C_FIELD(arg0, s8*, 6)) {
        case 0:
            if (M2C_FIELD(arg0, s32*, 0x20) < 0) {
                t = M2C_FIELD(arg0, s16*, 0xA);
                t = t < g_Player.x_pos.i.hi;
            } else {
                t = M2C_FIELD(arg0, s16*, 0xA) > g_Player.x_pos.i.hi;
            }
            if (t != 0) {
                M2C_FIELD(arg0, s32*, 0x8C) = 0;
                M2C_FIELD(arg0, u8*, 6) = st + 1;
            }
            break;
        case 1:
            if (++M2C_FIELD(arg0, s32*, 0x8C) == 0x1E) {
                if (M2C_FIELD(arg0, u8*, 0x15) != 0) {
                    M2C_FIELD(arg0, u8*, 0x15) = 0;
                } else {
                    M2C_FIELD(arg0, u8*, 0x15) = 0x40;
                }
                M2C_FIELD(arg0, s32*, 0x20) = -M2C_FIELD(arg0, s32*, 0x20);
                M2C_FIELD(arg0, u8*, 6)--;
            }
            break;
        }
        break;
    }
    if ((M2C_FIELD(arg0, s8*, 5) > 0) || (M2C_FIELD(arg0, s32*, 0x8C) & 1)) {
        func_8002CCB0(arg0, 0x40, 0x40);
    }
    animate_object(arg0);
    apply_object_motion(arg0);
}
#undef g_Player

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
s32 func_8002A47C(s32);
extern s32 D_8007573C[];
#define D_1F800020 (*(u8**)SP(0x20))

void func_800F407C(void* arg0) {
    s32 a;
    s32 b;
    u8* base;
    u8 st;
    s32 c;
    void* q;

    {
        void* p = D_800F7800;
        u8 sb;
        M2C_FIELD(arg0, s32*, 0x30) = M2C_FIELD(p, s32*, 0x30);
        sb = M2C_FIELD(p, u8*, 0x14);
        M2C_FIELD(arg0, u8*, 0x16) = 2;
        M2C_FIELD(arg0, u8*, 0x67) = 0;
        M2C_FIELD(arg0, u8*, 3) = 0;
        M2C_FIELD(arg0, s32**, 0x58) = D_8007573C;
        M2C_FIELD(arg0, u8*, 0x14) = sb;
    }
    {
        void* p = D_800F7800;
        M2C_FIELD(arg0, s32*, 0x68) = 0;
        M2C_FIELD(arg0, s32*, 0x50) = 0;
        M2C_FIELD(arg0, s32*, 0x54) = 0;
        M2C_FIELD(arg0, u16*, 0x40) = 0x140;
        a = func_8002A47C(M2C_FIELD(p, s8*, 1));
    }
    b = func_8002A47C(M2C_FIELD(D_800F7800, s8*, 1));
    c = ((a * 4 + 0x20) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
    q = D_800F7800;
    M2C_FIELD(arg0, u16*, 0x42) = c;
    b = func_8002A47C(M2C_FIELD(q, s8*, 1));
    base = D_1F800020;
    M2C_FIELD(arg0, u8**, 0x3C) = base + ((s32*)base)[b];
    set_animation(arg0, 5);
    st = M2C_FIELD(D_800F7800, u8*, 0x15);
    M2C_FIELD(arg0, u8*, 0x15) = st;
    if (st == 0) {
        M2C_FIELD(arg0, u16*, 0xA) = M2C_FIELD(D_800F7800, u16*, 0xA) - 0x28;
    } else {
        M2C_FIELD(arg0, u16*, 0xA) = M2C_FIELD(D_800F7800, u16*, 0xA) + 0x28;
    }
    M2C_FIELD(arg0, u16*, 0xE) = M2C_FIELD(D_800F7800, u16*, 0xE);
    if (M2C_FIELD(arg0, s32*, 0x20) < 0) {
        M2C_FIELD(arg0, u8*, 0x15) = 0;
    } else {
        M2C_FIELD(arg0, u8*, 0x15) = 0x40;
    }
    M2C_FIELD(arg0, s32*, 0x20) = 0;
    M2C_FIELD(arg0, s32*, 0x24) = 0;
    M2C_FIELD(arg0, s32*, 0x28) = 0;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    M2C_FIELD(arg0, u8*, 0x5C) = 1;
    M2C_FIELD(arg0, u8*, 0x60) = 8;
    play_sound(2, 0x8D, arg0);
    M2C_FIELD(arg0, s32*, 0x8C) = 0;
    M2C_FIELD(arg0, u8*, 5) = 0;
    M2C_FIELD(arg0, u8*, 4)++;
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"

#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#endif

M2C_UNK start_pad_vibration(M2C_UNK);
void animate_object();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 func_80030ECC();
#define func_80030ECC (*(void (*)(void*)) & func_80030ECC)
extern s32 D_800F76C8;
extern s16 D_800F77F8;
extern s16 D_800F77FA;
extern s16 D_800F77FC;

void func_800F4240(void* arg0) {
    if ((D_800F77D8 != 0) || (D_800F77DC != 0)) {
        D_800F77F8 = 0;
        M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
        return;
    }
    func_80030ECC(arg0);
    switch (M2C_FIELD(arg0, s8*, 5)) {
    case 0:
        if (M2C_FIELD(arg0, s32*, 0x8C) == 5) {
            start_pad_vibration(3);
        }
        if (M2C_FIELD(arg0, s32*, 0x8C) == 0xA) {
            D_800F77F8 = 1;
            D_800F77FA = ((struct X4_ObjectHeader*)arg0)->x_pos.u.hi;
            D_800F77FC = ((struct X4_ObjectHeader*)arg0)->y_pos.u.hi;
            M2C_FIELD(arg0, s32**, 0x50) = &D_800F76C8;
            M2C_FIELD(arg0, s8*, 5) = (s8)((u8)M2C_FIELD(arg0, s8*, 5) + 1);
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, s32*, 0x8C) == 0x34) {
            D_800F77F8 = 0;
            M2C_FIELD(arg0, s32*, 0x50) = 0;
            M2C_FIELD(arg0, s8*, 5) = (s8)((u8)M2C_FIELD(arg0, s8*, 5) + 1);
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s8*, 0x46) == 0) {
            M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
        }
        break;
    }
    M2C_FIELD(arg0, s32*, 0x8C) = M2C_FIELD(arg0, s32*, 0x8C) + 1;
    func_8002CCB0(arg0, 0x20, 0xC0);
    animate_object(arg0);
    apply_object_motion(arg0);
}
#undef func_80030ECC

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"

#define SPAD20_800F43B8 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_80027BA0();
s32 func_8002A47C(s32);
extern u8 D_800F7518[];
extern u16 D_800F7768[];
#define D_800F7800 ((struct X4_MainObj*)D_800F7800)

void func_800F43B8(struct X4_MainObj* arg0) {
    s32 i;

    {
        struct X4_MainObj* p = D_800F7800;
        s32 b;
        arg0->animation_table = p->animation_table;
        b = (u8)p->bg_offset;
        arg0->unk16 = 6;
        arg0->air_state = 0;
        arg0->on_screen = 0;
        arg0->unk15 = 0;
        arg0->bg_offset = b;
    }
    arg0->terrain_box = 0;
    arg0->attack_box = 0;
    arg0->hurt_box = 0;
    arg0->collision_data = 0;
    arg0->unk40 = 0x540;
    arg0->unk42 = (((func_8002A47C(D_800F7800->id) + 1) * 4 + 0x20) % 16) |
                  (((func_8002A47C(D_800F7800->id) + 9) / 4 + 0x1E0) << 6);
    arg0->sprite_frames =
        (const u8*)(SPAD20_800F43B8 +
                    *(s32*)(func_8002A47C(D_800F7800->id) * 4 +
                            SPAD20_800F43B8 + 4));
    set_animation(arg0, 0x21);
    i = arg0->unk2 - 0xF;
    arg0->x_pos.u.hi = D_800F7768[i * 2];
    arg0->y_pos.u.hi = D_800F7768[i * 2 + 1];
    func_80027BA0(0, (s16)arg0->x_pos.u.hi - 0x10, (s16)arg0->y_pos.u.hi - 0x18,
                  D_800F7518 + arg0->unk2 * 8);
    {
        // !FAKE: depin: dropping it breaks the match (103/106)
        register u8 s asm("$3") = arg0->state;
        arg0->x_speed = 0;
        arg0->y_speed = 0;
        arg0->x_accel = 0;
        arg0->gravity = 0;
        arg0->hp = 0;
        arg0->contact_damage = 0;
        arg0->ext.raw[3] = 0;
        arg0->action = 0;
        arg0->state = s + 1;
    }
}

#undef D_800F7800
#undef SPAD20_800F43B8

#include "common.h"
#define M2C_UNK s32

#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#endif

void animate_object();
s32 func_80027BA0();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
M2C_UNK func_80049E50(void*);
extern s8 D_80097244;
extern u8 D_800F7518[];
extern u8 D_800F7548[];
extern s16 D_800F77F8;
extern s16 D_800F77FA;
extern s16 D_800F77FC;

void func_800F4560(void* arg0) {
    s32 d;

    switch (M2C_FIELD(arg0, s8*, 5)) {
    case 0:
        if (D_800F77F8 != 0) {
            d = D_800F77FA - M2C_FIELD(arg0, s16*, 0xA);
            if (d >= 0) {
                if (d < 0x18) {
                    // !FAKE: range test needs per-sign compares jumping to one shared block (C0144); abs() form folds to a negate
                    goto near_x;
                }
            } else if ((M2C_FIELD(arg0, s16*, 0xA) - D_800F77FA) < 0x18) {
            near_x:
                d = D_800F77FC - M2C_FIELD(arg0, s16*, 0xE);
                if (d >= 0) {
                    if (d < 0x60) {
                        // !FAKE: range test needs per-sign compares jumping to one shared block (C0144); abs() form folds to a negate
                        goto near_y;
                    }
                } else if ((M2C_FIELD(arg0, s16*, 0xE) - D_800F77FC) < 0x60) {
                near_y:
                    func_80049E50(arg0);
                    M2C_FIELD(arg0, s32*, 0x8C) = 0;
                    M2C_FIELD(arg0, s8*, 5)++;
                }
            }
        }
    draw:
        func_8002CCB0(arg0, 0x40, 0x20);
        break;
    case 1:
        if (++M2C_FIELD(arg0, s32*, 0x8C) == 0x14) {
            M2C_FIELD(arg0, s32*, 0x8C) = 0;
            ((s32(*)(s32, s32, s32, void*))func_80027BA0)(
                0, M2C_FIELD(arg0, s16*, 0xA) - 0x10,
                M2C_FIELD(arg0, s16*, 0xE) - 0x18,
                D_800F7548 + M2C_FIELD(arg0, s8*, 2) * 8);
            D_80097244 = 1;
            M2C_FIELD(arg0, s8*, 5)++;
        }
        if (M2C_FIELD(arg0, s32*, 0x8C) & 1) {
            func_8002CCB0(arg0, 0x40, 0x20);
        }
        break;
    case 2:
        if (++M2C_FIELD(arg0, s32*, 0x8C) == 0xB4) {
            M2C_FIELD(arg0, s32*, 0x8C) = 0;
            M2C_FIELD(arg0, s8*, 5)++;
        }
        break;
    case 3:
        if (++M2C_FIELD(arg0, s32*, 0x8C) == 0x3C) {
            ((s32(*)(s32, s32, s32, void*))func_80027BA0)(
                0, M2C_FIELD(arg0, s16*, 0xA) - 0x10,
                M2C_FIELD(arg0, s16*, 0xE) - 0x18,
                D_800F7518 + M2C_FIELD(arg0, s8*, 2) * 8);
            D_80097244 = 1;
            M2C_FIELD(arg0, s8*, 5) = 0;
        }
        if (M2C_FIELD(arg0, s32*, 0x8C) & 1) {
            func_8002CCB0(arg0, 0x40, 0x20);
        }
        break;
    }
    animate_object(arg0);
    apply_object_motion(arg0);
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_24.h"

#define SPAD20_800F4790 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
extern s16 D_800F7780[];
#define D_800F7800 ((struct X4_MainObj*)D_800F7800)

void func_800F4790(struct X4_MainObj* arg0) {
    u16 y;
    s32 xv;
    u8 s;

    arg0->animation_table = D_800F7800->animation_table;
    arg0->bg_offset = D_800F7800->bg_offset;
    arg0->unk16 = 2;
    arg0->air_state = 0;
    arg0->on_screen = 0;
    arg0->terrain_box = 0;
    arg0->attack_box = 0;
    arg0->hurt_box = 0;
    arg0->collision_data = 0;
    if (D_800F7780[arg0->unk2 - 0x1E] < 0x1F) {
        arg0->unk40 = 0x140;
        arg0->unk42 = ((func_8002A47C(D_800F7800->id) * 4 + 0x20) % 16) |
                      (((func_8002A47C(D_800F7800->id) + 8) / 4 + 0x1E0) << 6);
        arg0->sprite_frames =
            (const u8*)(SPAD20_800F4790 +
                        *(s32*)(func_8002A47C(D_800F7800->id) * 4 +
                                SPAD20_800F4790));
    } else {
        arg0->unk40 = 0x540;
        arg0->unk42 = (((func_8002A47C(D_800F7800->id) + 1) * 4 + 0x20) % 16) |
                      (((func_8002A47C(D_800F7800->id) + 9) / 4 + 0x1E0) << 6);
        arg0->sprite_frames =
            (const u8*)(SPAD20_800F4790 +
                        *(s32*)(func_8002A47C(D_800F7800->id) * 4 +
                                SPAD20_800F4790 + 4));
    }
    set_animation(arg0, D_800F7780[arg0->unk2 - 0x1E]);
    do {
        // !FAKE: depin: dropping it breaks the match (144/152)
        register u8 c asm("$2") = D_800F7800->unk15;
        arg0->unk15 = c;
        xv = D_800F7800->x_pos.u.hi;
    } while (0);
    *(u16*)((u8*)arg0 + 0xA) = xv;
    s = arg0->state;
    y = D_800F7800->y_pos.u.hi;
    arg0->x_speed = 0;
    arg0->y_speed = 0;
    arg0->x_accel = 0;
    arg0->gravity = 0;
    arg0->hp = 0;
    arg0->contact_damage = 0;
    arg0->ext.raw[3] = 0;
    arg0->state = s + 1;
    arg0->action = 0;
    arg0->y_pos.u.hi = y;
}

#undef D_800F7800
#undef SPAD20_800F4790
