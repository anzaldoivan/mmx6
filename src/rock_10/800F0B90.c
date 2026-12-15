#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F0B90(void) {
    ZeroObjectState();
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

extern struct X4_PlayerObj g_Player;
u8 func_80030234(struct X4_PlayerObj*, s16, s16);
extern void (*D_800FC4E8[])(void*);
extern void (*D_800FC4F0)(void*);

#define F530_FLD(p, type, off) (*(type*)((u8*)(p) + (off)))
static inline u8 f530_tile(struct X4_PlayerObj* p, s16 x, s16 y) {
    if (p->terrain_box == 0) {
        return 0;
    }
    return func_80030234(p, x, y);
}
#define F530_TILE(dy)                                                          \
    f530_tile(&g_Player, g_Player.x_pos.i.hi,                                  \
              g_Player.terrain_box->unk1 +                                     \
                  (g_Player.y_pos.i.hi + g_Player.terrain_box->unk3) + (dy))
#define F530_MAX(a, b) ((a) > (b) ? (a) : (b))
#define F530_MIN(a, b) ((a) < (b) ? (a) : (b))
#define F530_ABS(x) ((x) >= 0 ? (x) : -(x))
#define F530_NEG()                                                             \
    {                                                                          \
        g_Player.x_pos.val =                                                   \
            F530_FLD(&g_Player, s32, 0x13C) +                                  \
            F530_MAX(dx - 0x38000, -F530_FLD(&g_Player, s32, 0x104));          \
        g_Player.y_pos.val += F530_ABS(                                        \
            F530_MAX(dx - 0x38000, -F530_FLD(&g_Player, s32, 0x104)));         \
    }
#define F530_POS()                                                             \
    {                                                                          \
        g_Player.x_pos.val =                                                   \
            F530_FLD(&g_Player, s32, 0x13C) +                                  \
            F530_MIN(dx + 0x38000, F530_FLD(&g_Player, s32, 0x104));           \
        g_Player.y_pos.val +=                                                  \
            F530_ABS(F530_MIN(dx + 0x38000, F530_FLD(&g_Player, s32, 0x104))); \
    }

void func_800F0BB0(u8* arg0) {
    s32 dx;

    arg0[0x21] = arg0[0x20];
    arg0[0x20] = F530_TILE(0);
    dx = g_Player.x_pos.val - F530_FLD(&g_Player, s32, 0x13C);
    if (g_Player.state == 1) {
    loop:
        switch (arg0[0x20]) {
        case 17:
        case 18:
        case 19:
        case 20:
            arg0[4] = 1;
            if (arg0[0x21] == 0x3C && g_Player.facing != 0 &&
                g_Player.action != 0xC) {
                g_Player.x_pos.val = F530_FLD(&g_Player, s32, 0x13C);
            } else {
                F530_NEG();
            }
            // !FAKE: goto enters the in-switch tail shared by the slope cases; if/else merge only halved them
            goto tail;
        case 21:
        case 22:
        case 23:
        case 24:
            arg0[4] = 1;
            if (arg0[0x21] == 0x3C && g_Player.facing == 0 &&
                g_Player.action != 0xC) {
                g_Player.x_pos.val = F530_FLD(&g_Player, s32, 0x13C);
            } else {
                F530_POS();
            }
            // !FAKE: goto enters the in-switch tail shared by the slope cases; if/else merge only halved them
            goto tail;
        case 25:
        case 26:
            arg0[4] = 1;
            if (arg0[0x21] == 0x3C && g_Player.facing != 0 &&
                g_Player.action != 0xC) {
                g_Player.x_pos.val = F530_FLD(&g_Player, s32, 0x13C);
            } else {
                F530_NEG();
            }
            // !FAKE: goto enters the in-switch tail shared by the slope cases; if/else merge only halved them
            goto tail;
        case 27:
        case 28:
            arg0[4] = 1;
            if (arg0[0x21] == 0x3C && g_Player.facing == 0 &&
                g_Player.action != 0xC) {
                g_Player.x_pos.val = F530_FLD(&g_Player, s32, 0x13C);
            } else {
                F530_POS();
            }
            // !FAKE: goto enters the in-switch tail shared by the slope cases; if/else merge only halved them
            goto tail;
        case 16:
            arg0[0x20] = F530_TILE(-0x10);
            // !FAKE: goto re-enters the switch; for(;;)+continue moved bytes
            goto loop;
        case 0:
            if (g_Player.latched_collision_flags & 8) {
                // !FAKE: goto shares case 60's call; copied call+break moved
                goto call;
            }
            if ((s8)arg0[4] == 2) {
                D_800FC4F0(arg0);
            }
            arg0[0x1C] = g_Player.action;
            break;
        default:
            arg0[4] = 1;
            arg0[0x1C] = g_Player.action;
            break;
        tail:
            switch (arg0[0x20] = F530_TILE(0)) {
            case 0:
                if ((s8)arg0[4] != 2) {
                    D_800FC4E8[(s8)arg0[4]](arg0);
                }
                arg0[0x1C] = g_Player.action;
                break;
            case 0x10 ... 0x1C:
            case 0x38:
                break;
            default:
                // !FAKE: goto shares case 60's call; copied call+break moved
                goto call;
            }
            break;
        case 60:
        call:
            D_800FC4E8[(s8)arg0[4]](arg0);
            arg0[0x1C] = g_Player.action;
            break;
        }
    }
    if (g_Player.x_pos.val != F530_FLD(&g_Player, s32, 0x13C)) {
        arg0[0x1E] =
            g_Player.x_pos.val < F530_FLD(&g_Player, s32, 0x13C) ? 0 : 0x40;
    }
}

// clang-format off
INCLUDE_ASM("rock_10/nonmatchings/F0B90", func_800F1014);
// clang-format on

#define func_800F0CF4 func_800F1374
#define g_Player g_Player
#include "../shared/rock_07/func_800F0CF4.c"
#undef func_800F0CF4
#undef g_Player

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F1728(void* arg0) {
    M2C_FIELD(arg0, s8*, 0x1C) = 0;
    M2C_FIELD(arg0, s8*, 0x1E) = 0;
    M2C_FIELD(arg0, s32*, 0x14) = 0;
    M2C_FIELD(arg0, s32*, 0x18) = 0;
    M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
}

#define func_800EA704 func_800F1748
#define g_Player g_Player
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();

extern struct X4_PlayerObj g_Player;
#define PLAYER (*(struct X4_PlayerObj*)&g_Player)

void func_800F1748(struct X4_BaseObj* self) {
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

#define func_800EA840 func_800F1884
#include "../shared/rock_06/func_800EA840.c"
#undef func_800EA840

#define func_800EA9E0 func_800F1A24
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

void func_800F1A24(struct X4_BaseObj* self) {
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
#define func_800EABCC func_800F1C10
#define D_800F369C D_800FC4F8
#define D_800F36A0 D_800FC4FC
#define D_800F36A4 D_800FC500
#include "../shared/rock_06/func_800EABCC.c"
#undef func_800EABCC
#undef D_800F369C
#undef D_800F36A0
#undef D_800F36A4

#define func_800EAD08 func_800F1D4C
#define D_800F3698 D_800FC4F4
#define D_800F369C D_800FC4F8
#define D_800F36A4 D_800FC500
#define D_800F379C D_800FC5F8
#include "../shared/rock_06/func_800EAD08.c"
#undef func_800EAD08
#undef D_800F3698
#undef D_800F369C
#undef D_800F36A4
#undef D_800F379C

#define func_800EAE48 func_800F1E8C
#define D_800F37D8 D_800FC634
#define D_800F37D4 D_800FC630
#define func_800EA704 func_800F1748
#define func_800EA840 func_800F1884
#define func_800EA9E0 func_800F1A24
#include "../shared/rock_06/func_800EAE48.c"
#undef func_800EAE48
#undef D_800F37D8
#undef D_800F37D4
#undef func_800EA704
#undef func_800EA840
#undef func_800EA9E0
// clang-format on

#define func_80041AB8 func_800F1FD8
#define D_80075FD8 D_800FC64C
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

// clang-format off
#define func_800EAFD0 func_800F2014
#define D_800F36A4 D_800FC500
#define D_800F369C D_800FC4F8
#include "../shared/rock_06/func_800EAFD0.c"
#undef func_800EAFD0
#undef D_800F36A4
#undef D_800F369C
// clang-format on

#define func_800EB070 func_800F20B4
#include "../shared/rock_06/func_800EB070.c"
#undef func_800EB070

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();           /* extern */
void animate_object();         /* extern */
M2C_UNK apply_object_motion(); /* extern */

void func_800F2150(void* arg0) {
    ((M2C_UNK(*)())animate_object)();
    if (M2C_FIELD(arg0, s8*, 6) == 0) {
        M2C_FIELD(arg0, M2C_UNK**, 0x58) = &D_800743DC;
        apply_object_motion(arg0);
        if (M2C_FIELD(arg0, u8*, 0x70) & 8) {
            set_animation(arg0, 4);
            M2C_FIELD(arg0, s32*, 0x24) = 0;
            M2C_FIELD(arg0, s32*, 0x2C) = 0;
            M2C_FIELD(arg0, s32*, 0x20) = 0;
            M2C_FIELD(arg0, s32*, 0x28) = 0;
            M2C_FIELD(arg0, s8*, 6) = (s8)((u8)M2C_FIELD(arg0, s8*, 6) + 1);
        }
    } else if (M2C_FIELD(arg0, s8*, 0x46) == 0) {
        set_animation(arg0, 1);
        M2C_FIELD(arg0, s8*, 5) = 1;
        M2C_FIELD(arg0, s8*, 6) = 0;
        M2C_FIELD(arg0, s8*, 0x67) = 0;
    }
}

#include "common.h"

#define NULL ((void*)0)
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();      /* extern */
s32 set_animation();   /* extern */
void animate_object(); /* extern */
void* func_8002C458(); /* extern */

void func_800F21F8(void* arg0) {
    void* temp_v0;

    ((M2C_UNK(*)())animate_object)();
    if (M2C_FIELD(arg0, s8*, 0x45) != 0) {
        M2C_FIELD(arg0, s8*, 0x45) = 0;
        temp_v0 = func_8002C458();
        if (temp_v0 != NULL) {
            play_sound(2, 0x2E, arg0);
            M2C_FIELD(temp_v0, s8*, 0) = 0x41;
            M2C_FIELD(temp_v0, s8*, 1) = 0x20;
            M2C_FIELD(temp_v0, s32*, 8) = (s32)M2C_FIELD(arg0, s32*, 8);
            M2C_FIELD(temp_v0, s32*, 0xC) = (s32)M2C_FIELD(arg0, s32*, 0xC);
            M2C_FIELD(temp_v0, s32*, 0x3C) = (s32)M2C_FIELD(arg0, s32*, 0x3C);
            M2C_FIELD(temp_v0, u16*, 0x40) = (u16)M2C_FIELD(arg0, u16*, 0x40);
            M2C_FIELD(temp_v0, u16*, 0x42) = (u16)M2C_FIELD(arg0, u16*, 0x42);
            M2C_FIELD(temp_v0, u8*, 0x14) = (u8)M2C_FIELD(arg0, u8*, 0x14);
            M2C_FIELD(temp_v0, s32*, 0x30) = (s32)M2C_FIELD(arg0, s32*, 0x30);
            M2C_FIELD(temp_v0, u8*, 0x15) = (u8)M2C_FIELD(arg0, u8*, 0x15);
        }
    }
    if (M2C_FIELD(arg0, s8*, 0x46) == 0) {
        M2C_FIELD(arg0, s8*, 5) = 1;
        M2C_FIELD(arg0, s8*, 6) = 0;
        set_animation(arg0, 1);
        M2C_FIELD(arg0, s8*, 0x83) = 0x78;
        M2C_FIELD(arg0, u8*, 0x80) = (u8)(M2C_FIELD(arg0, u8*, 0x80) & 0xFD);
    }
}

// clang-format off
#define func_800EB2B8 func_800F22FC
#define D_800743DC D_800743DC
#define D_800F369C D_800FC4F8
#define D_800F36A4 D_800FC500
#include "../shared/rock_06/func_800EB2B8.c"
#undef func_800EB2B8
#undef D_800743DC
#undef D_800F369C
#undef D_800F36A4
// clang-format on

#include "../shared/rock_10/func_800F23E4.c"

#define func_80041AB8 func_800F2424
#define D_80075FD8 D_800FC668
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

// clang-format off
#define func_800EB41C func_800F2460
#define D_800F3804 D_800FC660
#define D_800F3808 D_800FC664
#include "../shared/rock_06/func_800EB41C.c"
#undef func_800EB41C
#undef D_800F3804
#undef D_800F3808
// clang-format on

#define func_800EB4D4 func_800F2518
#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
void move_object();
M2C_UNK func_8002EE10(void*);
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_80049D90(void*);

void func_800F2518(void* arg0) {
    s32 st;

    ((M2C_UNK(*)())animate_object)();
    move_object(arg0);
    if (func_80030ECC(arg0) != 0) {
        st = 2;
        // !FAKE: inherited from src/shared/rock_06/func_800EB4D4.c
        goto store;
    }
    if (check_enemy_hits(arg0) < 0) {
        st = 2;
        // !FAKE: inherited from src/shared/rock_06/func_800EB4D4.c
        goto store;
    }
    if (M2C_FIELD(arg0, u8*, 0x70) != 0 ||
        (func_8002EE10(arg0), M2C_FIELD(arg0, u8*, 0x70) != 0)) {
        func_80049D90(arg0);
        M2C_FIELD(arg0, u8*, 4) = M2C_FIELD(arg0, u8*, 4) + 1;
        return;
    }
    if (is_off_screen(arg0, 0x20, 0x20) == 0) {
        func_8002CCB0(arg0, 0x10, 0x10);
        return;
    }
    st = M2C_FIELD(arg0, u8*, 4) + 1;
store:
    M2C_FIELD(arg0, u8*, 4) = st;
}
#undef func_800EB4D4

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F25E0(void) {
    ZeroObjectState();
}

#define func_800ECAB8 func_800F2600
#define g_class4_slots g_class4_slots
#include "../shared/rock_06/func_800ECAB8.c"
#undef func_800ECAB8
#undef g_class4_slots

// clang-format off
#define func_800ECBEC func_800F2734
#define D_800F39F4 D_800FC68C
#define D_800F3A14 D_800FC6AC
#define D_800F3A18 D_800FC6B0
#define func_800ECAB8 func_800F2600
#include "../shared/rock_06/func_800ECBEC.c"
#undef func_800ECBEC
#undef D_800F39F4
#undef D_800F3A14
#undef D_800F3A18
#undef func_800ECAB8

#define func_800ECE74 func_800F29BC
#define D_800F3A0C D_800FC6A4
#define D_800F3A10 D_800FC6A8
#define D_800F3A1C D_800FC6B4
#define D_800F3A2C D_800FC6C4
#define func_800ECAB8 func_800F2600
#include "../shared/rock_06/func_800ECE74.c"
#undef func_800ECE74
#undef D_800F3A0C
#undef D_800F3A10
#undef D_800F3A1C
#undef D_800F3A2C
#undef func_800ECAB8

#define func_800ED09C func_800F2BE4
#define func_800ECAB8 func_800F2600
#include "../shared/rock_06/func_800ED09C.c"
#undef func_800ED09C
#undef func_800ECAB8

#define func_800EDAB0 func_800F35F8
#define func_800ECAB8 func_800F2600
#include "../shared/rock_06/func_800EDAB0.c"
#undef func_800EDAB0
#undef func_800ECAB8

#define func_800EDC9C func_800F37E4
#define D_800F3A0C D_800FC6A4
#define D_800F3A10 D_800FC6A8
#define D_800F3A1C D_800FC6B4
#define func_800ECAB8 func_800F2600
#include "../shared/rock_06/func_800EDC9C.c"
#undef func_800EDC9C
#undef D_800F3A0C
#undef D_800F3A10
#undef D_800F3A1C
#undef func_800ECAB8

#define func_800ECDE8 func_800F3B98
#define D_800F6B9C D_800FC6B8
#include "../shared/rock_04/func_800ECDE8.c"
#undef func_800ECDE8
#undef D_800F6B9C
// clang-format on

#include "../shared/rock_10/func_800F3BF8.c"

#include "common.h"

void func_800F3C98(void) {
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define FLD_F3CA0(expr, type, offset) (*(type*)((u8*)(expr) + (offset)))

s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
s32 func_8002DCF4(void*, void*);
s32 check_enemy_hits(void*);

extern struct X4_PlayerObj g_Player;

void func_800F3CA0(void* arg0) {
    struct X4_PlayerObj* pl;
    void* tgt;
    s32 r;
    s32 q;
    s32 t;
    s32 c;

    pl = &g_Player;
    if (FLD_F3CA0(pl, s8, 0xD5) == 0) {
        tgt = pl;
    } else {
        tgt = &D_800CD340;
        if (FLD_F3CA0(tgt, s8, 0x5) == 0) {
            tgt = (u8*)tgt + 0xB0;
        }
    }
    do {
        FLD_F3CA0(arg0, u8, 0x5C) = 0x7F;
        FLD_F3CA0(arg0, s32, 0x18) = FLD_F3CA0(arg0, s32, 0x8);
        FLD_F3CA0(arg0, s32, 0x1C) = FLD_F3CA0(arg0, s32, 0xC);
        q = check_enemy_hits(arg0);
        FLD_F3CA0(arg0, u16, 0x42) &= 0x7FFF;
    } while (0);
    r = q;
    c = FLD_F3CA0(arg0, s16, 0x7C);
    t = FLD_F3CA0(arg0, u16, 0x7C);
    if (c == 0) {
        if (r > 0) {
            r -= 1;
            if (r == 0x2C) {
                FLD_F3CA0(arg0, u8, 0x3) = 1;
                FLD_F3CA0(arg0, s16, 0x7C) = 0x96;
                return;
            }
        }
        if (func_8002DCF4(arg0, tgt) != 0) {
            FLD_F3CA0(arg0, u8, 0x3) = 1;
            FLD_F3CA0(arg0, s16, 0x7C) = 0x96;
            FLD_F3CA0(arg0, s16, 0x7E) = 1;
            return;
        }
    } else {
        FLD_F3CA0(arg0, s16, 0x7C) = t - 1;
        if (FLD_F3CA0(arg0, s16, 0x7C) >= 0x1F) {
            if (FLD_F3CA0(arg0, s16, 0x7E) == 1 &&
                func_8002DCF4(arg0, tgt) == 0) {
                FLD_F3CA0(arg0, s16, 0x7C) = 0x3C;
                FLD_F3CA0(arg0, s16, 0x7E) = 0;
            }
        } else if (FLD_F3CA0(arg0, s16, 0x7C) & 1) {
            FLD_F3CA0(arg0, u8, 0x3) = 1;
        } else {
            FLD_F3CA0(arg0, u8, 0x3) = 0;
        }
        if (FLD_F3CA0(arg0, s16, 0x7C) == 0) {
            FLD_F3CA0(arg0, u8, 0x3) = 0;
            FLD_F3CA0(arg0, s16, 0x7E) = 0;
        }
    }
    if (is_off_screen(arg0, 0x50, 0xA0) == 1) {
        FLD_F3CA0(arg0, u8, 0x4) = 2;
    }
}
#undef FLD_F3CA0

#define func_800EA1D8 func_800F3E2C
#define D_800FAA64 D_800FC6E4
#include "../shared/d1000/func_800EA1D8.c"
#undef func_800EA1D8
#undef D_800FAA64

// clang-format off
INCLUDE_ASM("rock_10/nonmatchings/F0B90", func_800F3E78);
// clang-format on

#include "common.h"

#define M2C_UNK s32

s32 func_8002CA54(); /* extern */

void func_800F3F34(void) {
    func_8002CA54();
}

// clang-format off
#define rock_05_RODATA_START D_800E9DEC_rodata
#define func_800EA07C func_800F3F54
#define D_800E9860 D_800E9DEC
#define D_800F3D24 D_800FC6F4
#define D_800F3D28 D_800FC6F8
#define D_800F3D44 D_800FC714
#include "../shared/rock_05/func_800EA07C.c"
#undef func_800EA07C
#undef D_800E9860
#undef D_800F3D24
#undef D_800F3D28
#undef D_800F3D44
#undef rock_05_RODATA_START
// clang-format on

#define func_800EA224 func_800F40FC
#define g_Player g_Player
#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void animate_object();
void move_object();
extern struct X4_PlayerObj g_Player;

#define EA_U8(p, o) (*(u8*)((u8*)(p) + (o)))
#define EA_S16(p, o) (*(s16*)((u8*)(p) + (o)))
#define EA_S32(p, o) (*(s32*)((u8*)(p) + (o)))

void func_800F40FC(void* arg0) {
    struct X4_PlayerObj* p;
    s16 y;
    s16 x;
    s32 ang;
    s32 c;
    s32 t;
    s32 v;

    if (g_Player.x_pos.i.hi > EA_S16(arg0, 0xA)) {
        EA_U8(arg0, 0x15) = 0x40;
    } else {
        EA_U8(arg0, 0x15) = 0;
    }
    p = &g_Player;
    y = p->y_pos.i.hi + EA_S16(arg0, 0x82);
    x = p->x_pos.i.hi + EA_S16(arg0, 0x80);
    ang = ratan2(y - EA_S16(arg0, 0xE), x - EA_S16(arg0, 0xA));
    c = rcos(ang);
    v = c * 16;
    EA_S32(arg0, 0x20) = c * 64 + v;
    c = -rsin(ang);
    v = c * 16;
    EA_S32(arg0, 0x24) = c * 64 + v;
    if (((EA_S16(arg0, 0xA) - x >= 0) ? (EA_S16(arg0, 0xA) - x)
                                      : (x - EA_S16(arg0, 0xA))) < 0x10 &&
        ((EA_S16(arg0, 0xE) - y >= 0) ? (EA_S16(arg0, 0xE) - y)
                                      : (y - EA_S16(arg0, 0xE))) < 0x20) {
        EA_S32(arg0, 0x20) = 0;
        EA_S32(arg0, 0x24) = 0;
        if (!(*(u8*)&D_80097420 & 1)) {
            t = (EA_U8(arg0, 0x84) + 1) & 0x3F;
            EA_U8(arg0, 0x84) = t;
            EA_S16(arg0, 0xE) += rsin(t << 7) / 2096;
        }
    }
    animate_object(arg0);
    move_object(arg0);
}
#undef func_800EA224
#undef g_Player

#define func_80048DC8 func_800F42AC
#define D_80077BC0 D_800FC718
#include "../shared/d1000/func_80048DC8.c"
#undef func_80048DC8
#undef D_80077BC0

#define func_800EA420 func_800F42F8
#define D_800F3D58 D_800FC728
#include "../shared/rock_05/func_800EA420.c"
#undef func_800EA420
#undef D_800F3D58

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F43F4(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState(); /* extern */

void func_800F4414(void* arg0) {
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

void move_object();
void func_800F4468(struct MainObj* arg0) {
    arg0->x_speed = 0;
    arg0->y_speed = 0x50000;
    ((M2C_UNK(*)())animate_object)();
    ((M2C_UNK(*)())move_object)(arg0);
}

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SCRATCH_9C (*(s32**)0x1F80009C)

s32 play_sound();    /* extern */
s32 set_animation(); /* extern */
#define SET_ANIM(o, n) ((void (*)(void*, s32))set_animation)((o), (n))
extern M2C_UNK D_8007433C;
extern s8 D_800CCEDC;
extern M2C_UNK D_800FC734;
extern M2C_UNK D_800FC738;
extern M2C_UNK D_800FC748;
extern M2C_UNK D_800FC74C;
extern M2C_UNK D_800FC750;
extern M2C_UNK D_800FC754;
extern M2C_UNK D_800FCBBC;
extern u32 D_800FD000;
extern s32 D_800FD004;

#include "../shared/rock_10/func_800F44A0.c"

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

void animate_object();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
extern M2C_UNK D_8007433C;
extern M2C_UNK D_80074E7C;
extern void (*D_800FCC80[])(void*);
extern u32 D_800FD000;

#define G(type, off) (*(type*)((u8*)self + (off)))

#include "../shared/rock_10/func_800F48B4.c"

#undef G

// clang-format off
#define func_800F18C4 func_800F4A74
#define D_800F7840 D_800FD000
#define func_800F54B8 func_800F9FA4
#include "../shared/rock_04/func_800F18C4.c"
#undef func_800F18C4
#undef D_800F7840
#undef func_800F54B8

// clang-format on
