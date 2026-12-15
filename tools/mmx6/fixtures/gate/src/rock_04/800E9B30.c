#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern struct X4_PlayerObj g_Player;
extern s32 D_800F6720;
extern s32 D_800F6724;
extern s32 D_800F6728;
extern s32 D_800F6A00;

void func_800E9B30(void* self) {
    u8 t;
    s32 v;

    M2C_FIELD(self, void**, 0x30) = &D_800F6A00;
    t = g_Player.bg_offset;
    M2C_FIELD(self, u8*, 0x16) = 5;
    M2C_FIELD(self, void**, 0x68) = &D_800F6720;
    M2C_FIELD(self, void**, 0x50) = &D_800F6724;
    M2C_FIELD(self, void**, 0x54) = &D_800F6728;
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

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);
void func_8004E654();
extern M2C_UNK D_800F69F8;
extern M2C_UNK D_800F6A94;

#include "../shared/rock_04/func_800E9C84.c"

// clang-format off
#include "../shared/rock_04/func_800E9DFC.c"
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void* func_8002C458();
extern struct X4_PlayerObj g_Player;
extern s32 D_800F6720;

#define S_ID(s) M2C_FIELD(s, u8*, 0x0)
#define S_2(s) M2C_FIELD(s, s8*, 0x2)
#define S_STATE(s) M2C_FIELD(s, s8*, 0x6)
#define S_7(s) M2C_FIELD(s, s8*, 0x7)
#define S_X(s) M2C_FIELD(s, s16*, 0xA)
#define S_Y(s) M2C_FIELD(s, s16*, 0xE)
#define S_FACE(s) M2C_FIELD(s, u8*, 0x15)
#define S_46(s) M2C_FIELD(s, s8*, 0x46)
#define S_TIMER(s) M2C_FIELD(s, s16*, 0x7C)

#define ABS(v) ((v) < 0 ? -(v) : (v))

#include "../shared/rock_04/func_800EA048.c"

#include "../shared/rock_04/func_800EA2A8.c"

#define func_800ED14C func_800EA60C
#include "../shared/rock_22/func_800ED14C.c"
#undef func_800ED14C

#include "../shared/rock_04/func_800EA970.c"

#include "../shared/rock_04/func_800EAC6C.c"

#include "../shared/rock_04/func_800EAF68.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
extern s32 D_800F6AB8;
extern s32 D_800F6ABC;

#include "../shared/rock_04/func_800EB110.c"

#include "../shared/rock_04/func_800EB29C.c"

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
extern s16 D_800970AA;
extern s32 D_800F6AC0;
extern s32 D_800F6AC4;
extern s32 D_800F6AC8;

#include "../shared/rock_04/func_800EB3C8.c"

#include "../shared/rock_04/func_800EB5A0.c"

#include "common.h"

void func_800EB600(void) {
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState(); /* extern */
s32 despawn_object();  /* extern */
s32 func_8002CA54();   /* extern */

void func_800EB608(void* arg0) {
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

#include "common.h"
#define M2C_UNK s32

M2C_UNK func_8002EE10(void*);

extern void (*D_800F6ACC[])(void*);
extern void (*D_800F6AD8[])(void*);
extern void (*D_800F6AE4[])(void*);

#include "../shared/rock_04/func_800EB670.c"

#include "../shared/rock_04/func_800EB750.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EB820(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EB840(void) {
    ZeroObjectState();
}

#include "../shared/rock_04/func_800EB860.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EB94C(void) {
    ZeroObjectState();
}

#define func_800ECAB8 func_800EB96C
#define g_class4_slots g_class4_slots
#include "../shared/rock_06/func_800ECAB8.c"
#undef func_800ECAB8
#undef g_class4_slots

// clang-format off
INCLUDE_ASM("rock_04/nonmatchings/E9860", func_800EBAA0);
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState();
void func_8002CB50();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
void func_8002F288();
M2C_UNK collide_solid_object();
void func_80031F4C(struct X4_PlayerObj*);
M2C_UNK func_8003208C();
s32 func_80032B34(struct X4_PlayerObj*);
void func_80032BE8(struct X4_PlayerObj*);
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
extern struct X4_PlayerObj g_Player;
extern M2C_UNK D_800F6B8C;
extern void (*D_800F6BD8[])(s8*);
extern M2C_UNK D_800F76EC;

void func_800EBF18(s8* arg0) {
    s8* s2;
    s32 d;

    s2 = M2C_FIELD(arg0, s8**, 0x7C);
    D_800F6BD8[arg0[6]](arg0);
    if (arg0[6] == 4 || arg0[6] >= 8) {
        arg0[3] = 0;
        return;
    }
    if (arg0[6] == 5) {
        arg0[3] ^= 1;
        return;
    }
    M2C_FIELD(arg0, u16*, 0x42) &= 0x7FFF;
    func_80032B34((struct X4_PlayerObj*)arg0);
    if (is_off_screen(arg0, 0x80, 0x80) == 0) {
        func_8002CB50(arg0);
    }
    if (arg0[2] == 0xC) {
        func_80031F4C((struct X4_PlayerObj*)arg0);
    }
    func_80032BE8((struct X4_PlayerObj*)arg0);
    func_8003208C(arg0);
    {
        struct X4_PlayerObj* p = &g_Player;
        if (((u8*)p)[0xE5] == 0) {
            d = p->x_pos.i.hi - M2C_FIELD(arg0, s16*, 0xA);
            if (d >= 0) {
                if (d < 0x30) {
                    // !FAKE: per-sign range test needs the goto (C0144); a duplicated call moved bytes
                    goto call;
                }
            } else if (M2C_FIELD(arg0, s16*, 0xA) - p->x_pos.i.hi < 0x30) {
            call:
                collide_solid_object(arg0);
            }
        }
    }
    if (arg0[2] == 0xA) {
        if (s2[7] == 4) {
            func_800477E4(2, &D_800F6B8C, arg0);
            ZeroObjectState(arg0);
            return;
        }
        if (arg0[0x72] & 4) {
            __builtin_memcpy(&D_800F76EC, (s32*)&g_Player, 0x154);
            ((void (*)(M2C_UNK*))func_8002F288)(&D_800F76EC);
            if (((u8*)&D_800F76EC)[0x70] & 8) {
                s2[7] = 4;
            }
        }
    } else if ((arg0[0x72] & 4) && arg0[6] == 6) {
        __builtin_memcpy(&D_800F76EC, (s32*)&g_Player, 0x154);
        ((void (*)(M2C_UNK*))func_8002F288)(&D_800F76EC);
        if (((u8*)&D_800F76EC)[0x70] & 8) {
            func_800477E4(3, &D_800F6B8C, arg0);
            s2[7]--;
            {
                u8* q = (u8*)s2 + 0x86;
                q += arg0[7];
                *q -= 1;
            }
            arg0[4] = 4;
        }
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void move_object();
void func_8002F288();
s32 func_800EB96C(struct X4_PlayerObj*, s16, s16);

#define F_6(p) M2C_FIELD(p, u8*, 0x6)
#define F_8(p) M2C_FIELD(p, s16*, 0x8)
#define F_A(p) M2C_FIELD(p, s16*, 0xA)
#define F_E(p) M2C_FIELD(p, s16*, 0xE)
#define F_20(p) M2C_FIELD(p, s32*, 0x20)
#define F_24(p) M2C_FIELD(p, s32*, 0x24)
#define F_70(p) M2C_FIELD(p, u8*, 0x70)
#define F_80(p) M2C_FIELD(p, s8*, 0x80)
#define F_81(p) M2C_FIELD(p, s8*, 0x81)
#define F_82(p) M2C_FIELD(p, u8*, 0x82)
#define F_83(p) M2C_FIELD(p, u8*, 0x83)

#define RX(p) (F_A(p) + F_80(p) + F_82(p))
#define LX(p) (F_A(p) + F_80(p) - F_82(p))
#define FY(p) (F_E(p) + F_81(p) + F_83(p))

void func_800EC1DC(void* arg0) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 vx;
    s16 t;

    ((void (*)(void))move_object)();
    ((void (*)(void*))func_8002F288)(arg0);
    a = func_800EB96C(arg0, (t = RX(arg0), t - 1), FY(arg0));
    b = func_800EB96C(arg0, (t = LX(arg0), t + 1), FY(arg0));
    c = func_800EB96C(arg0, RX(arg0), F_E(arg0) + 0x10);
    d = func_800EB96C(arg0, (t = LX(arg0), t - 1), F_E(arg0) + 0x10);
    e = func_800EB96C(arg0, RX(arg0), F_E(arg0));
    f = func_800EB96C(arg0, (t = LX(arg0), t - 1), F_E(arg0));
    vx = F_20(arg0);
    if ((vx > 0 && (c != 0 || (F_70(arg0) & 1))) ||
        (vx < 0 && (d != 0 || (F_70(arg0) & 2))) ||
        (vx > 0 && (e != 0 || (F_70(arg0) & 1))) ||
        (vx < 0 && (f != 0 || (F_70(arg0) & 2)))) {
        F_20(arg0) = 0;
        F_6(arg0) = 7;
        F_A(arg0) = (F_A(arg0) & 0xFFF0) | 8;
    } else if (a == 0 && b == 0 && !(F_70(arg0) & 8)) {
        F_8(arg0) = 0;
        F_20(arg0) = 0;
        F_24(arg0) = 0xFFFF0000;
        F_6(arg0) = 6;
        F_A(arg0) = (F_A(arg0) & 0xFFF0) | 8;
    }
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void animate_object();
s32 func_80027BA0();
s32 func_80030CCC(void*, s32, s32, s16);
extern s8 D_80097244;
extern u8 D_800F6C00[];
extern void* D_800F6C08;

void func_800EC4DC(void* arg0) {
    animate_object();
    {
        // !FAKE: depin: dropping it breaks the match (77/83)
        register s32 t asm("$2") = M2C_FIELD(arg0, u8*, 0x84) + 1;
        M2C_FIELD(arg0, u8*, 0x84) = t;
        if ((u8)t == 0x20) {
            if (M2C_FIELD(arg0, s8*, 2) == 0xB) {
                if (!(((s32(*)())func_80030CCC)(
                          arg0, M2C_FIELD(arg0, s16*, 0xA),
                          M2C_FIELD(arg0, s16*, 0xE) - 0x1A) &
                      0xFF)) {
                    set_animation(arg0, 2);
                } else {
                    set_animation(arg0, 3);
                }
            } else {
                set_animation(arg0, 2);
            }
        }
    }
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        if (M2C_FIELD(arg0, s8*, 2) == 0xB) {
            if (!(((s32(*)())func_80030CCC)(arg0, M2C_FIELD(arg0, s16*, 0xA),
                                            M2C_FIELD(arg0, s16*, 0xE) - 0x1A) &
                  0xFF)) {
                func_80027BA0(0, M2C_FIELD(arg0, s16*, 0xA) - 0x18,
                              M2C_FIELD(arg0, s16*, 0xE) - 0x20, D_800F6C00);
            } else {
                func_80027BA0(0, M2C_FIELD(arg0, s16*, 0xA) - 0x18,
                              M2C_FIELD(arg0, s16*, 0xE) - 0x18,
                              (u8*)&D_800F6C08);
            }
        } else {
            func_80027BA0(0, M2C_FIELD(arg0, s16*, 0xA) - 0x18,
                          M2C_FIELD(arg0, s16*, 0xE) - 0x20, D_800F6C00);
        }
        D_80097244 = 1;
        M2C_FIELD(arg0, s8*, 4) = 2;
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define FX(p, type, off) (*(type*)((u8*)(p) + (off)))

s32 play_sound();
void move_object();
void func_8002F288();
u8 func_80030234(struct X4_PlayerObj*, s16, s16);
s32 func_800EB96C(struct X4_PlayerObj*, s16, s16);

void func_800EC628(void* arg0) {
    s32 a;
    s32 b;

    ((void (*)(void*))move_object)(arg0);
    if (FX(arg0, s16, 0xE) >= 0x510) {
        ((void (*)(void*))func_8002F288)(arg0);
        {
            s16 hx =
                FX(arg0, u8, 0x82) + (FX(arg0, s16, 0xA) + FX(arg0, s8, 0x80));
            s16 hy =
                FX(arg0, u8, 0x83) + (FX(arg0, s16, 0xE) + FX(arg0, s8, 0x81));
            a = func_800EB96C(arg0, hx - 1, hy - 1);
        }
        {
            s16 hx =
                FX(arg0, s16, 0xA) + FX(arg0, s8, 0x80) - FX(arg0, u8, 0x82);
            s16 hy =
                FX(arg0, u8, 0x83) + (FX(arg0, s16, 0xE) + FX(arg0, s8, 0x81));
            b = func_800EB96C(arg0, hx, hy - 1);
        }
        if (((u8(*)(void*, s32, s16))func_80030234)(
                arg0, FX(arg0, s16, 0xA) - 0x20, FX(arg0, s16, 0xE)) != 0 &&
            ((u8(*)(void*, s32, s16))func_80030234)(
                arg0, FX(arg0, s16, 0xA) + 0x20, FX(arg0, s16, 0xE)) != 0) {
            FX(arg0, s8, 0x60) = 0x7F;
        }
        if (a != 0 || b != 0) {
            FX(arg0, s32, 0xC) = FX(arg0, s32, 0x1C);
            return;
        }
        if (FX(arg0, u8, 0x70) & 8) {
            FX(arg0, s8, 0x6) = 7;
            FX(arg0, s16, 0xC) = 0;
            FX(arg0, s16, 0x8) = 0;
            FX(arg0, s32, 0x20) = 0;
            FX(arg0, s32, 0x24) = 0;
            FX(arg0, u16, 0xE) = (FX(arg0, u16, 0xE) & 0xFFF0) | 8;
            if (FX(arg0, s8, 0x3) != 0) {
                play_sound(2, 0x11, arg0);
            }
        }
    }
}

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void* func_8002BFD0(void*, s32);
s32 random_byte();
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];

void func_800EC7DC(struct X4_PlayerObj* arg0) {
    s32 m;
    u8 idx;
    s16 y;
    s32 i;
    u8* tbl;
    u8* p;
    u8* q;
    struct X4_PlayerObj* obj;

    m = 0x80;
    if (D_800CCF38 >= 2) {
        m = 0x40;
    }
    idx = (u32)random_byte() % 6;
    if (arg0->x_pos.i.hi < 0x14C0) {
        if ((M2C_FIELD(arg0, u8*, 0x84) % m) == 0 &&
            arg0->action_timer < 0x12) {
            y = idx * 0x30 + 0x1398;
            p = (u8*)arg0 + 0x86;
            {
                // !FAKE: depin: dropping it breaks the match (265/269)
                register s32 k asm("$2") = 3;
                if (p[idx] == k) {
                    idx++;
                    idx %= 6;
                    for (i = 0; i < 5; i++) {
                        y = idx * 0x30 + 0x1398;
                        q = (u8*)arg0 + 0x86;
                        if (q[idx] == 3) {
                            idx++;
                            idx %= 6;
                        } else {
                            i = 5;
                        }
                    }
                }
                tbl = (u8*)arg0 + 0x86;
            }
            obj = func_8002BFD0(arg0, 0);
            if (obj != 0) {
                obj->active = 0x41;
                obj->id = 7;
                obj->character = 0xC;
                obj->unk40 = arg0->unk40;
                obj->animation_table = arg0->animation_table;
                obj->unk3C = arg0->unk3C;
                obj->unk42 = arg0->unk42;
                obj->x_pos.i.hi = y;
                obj->y_pos.i.hi = 0x4E0;
                obj->action_timer = idx;
                M2C_FIELD(obj, void**, 0x7C) = arg0;
            }
            tbl[idx]++;
            arg0->action_timer++;
        }
        if (g_Player.x_pos.i.hi > 0x14A0 &&
            background_objects[0].unk24 == 0x1370) {
            background_objects[0].unk24 = 0x14D0;
            background_objects[0].unk26 = 0x14D0;
            arg0->state = 2;
        }
    } else {
        if ((M2C_FIELD(arg0, u8*, 0x84) % m) == 0 &&
            arg0->action_timer < 0x18) {
            y = idx * 0x30 + 0x14F8;
            p = (u8*)arg0 + 0x86;
            {
                // !FAKE: depin: dropping it breaks the match (265/269)
                register s32 k asm("$2") = 4;
                if (p[idx] == k) {
                    idx++;
                    idx %= 6;
                    for (i = 0; i < 5; i++) {
                        y = idx * 0x30 + 0x14F8;
                        q = (u8*)arg0 + 0x86;
                        if (q[idx] == 4) {
                            idx++;
                            idx %= 6;
                        } else {
                            i = 5;
                        }
                    }
                }
                tbl = (u8*)arg0 + 0x86;
            }
            obj = func_8002BFD0(arg0, 0);
            if (obj != 0) {
                obj->active = 0x41;
                obj->id = 7;
                obj->character = 0xC;
                obj->unk40 = arg0->unk40;
                obj->animation_table = arg0->animation_table;
                obj->unk3C = arg0->unk3C;
                obj->unk42 = arg0->unk42;
                obj->x_pos.i.hi = y;
                obj->y_pos.i.hi = 0x4E0;
                obj->action_timer = idx;
                M2C_FIELD(obj, void**, 0x7C) = arg0;
            }
            tbl[idx]++;
            arg0->action_timer++;
        }
        if (g_Player.x_pos.i.hi > 0x1600 &&
            background_objects[0].unk24 == 0x14D0) {
            background_objects[0].unk24 = 0x1650;
            background_objects[0].unk26 = 0x1650;
            arg0->state = 2;
        }
    }
    M2C_FIELD(arg0, u8*, 0x84)++;
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
void* alloc_class4_slot();
void func_8002F288();
extern s16 D_800F6C10[];

void func_800ECC10(void* arg0) {
    void* p;
    void* e;

    p = M2C_FIELD(arg0, void**, 0x7C);
    if (M2C_FIELD(arg0, s8*, 7) == 4) {
        M2C_FIELD(p, u8*, 5)--;
        M2C_FIELD(arg0, s8*, 4) = 2;
        return;
    }
    if (M2C_FIELD(arg0, s16*, 0xE) > 0x170) {
        ((void (*)(void*))func_8002F288)(arg0);
        if (M2C_FIELD(arg0, u8*, 0x70) & 8) {
            if (M2C_FIELD(arg0, s8*, 3) != 0) {
                play_sound(2, 0x11, arg0);
            }
            M2C_FIELD(arg0, s8*, 7) = 1;
            M2C_FIELD(arg0, s32*, 0x68) = 0;
            e = alloc_class4_slot();
            if (e != 0) {
                M2C_FIELD(e, u8*, 0) = 0x41;
                M2C_FIELD(e, u8*, 1) = 7;
                M2C_FIELD(e, u8*, 2) = 0xB;
                M2C_FIELD(e, s16*, 0xA) =
                    M2C_FIELD(arg0, s16*, 0xA) +
                    D_800F6C10[M2C_FIELD(arg0, s8*, 2) - 1];
                M2C_FIELD(e, s16*, 0xE) = M2C_FIELD(arg0, s16*, 0xE);
            }
            if ((u16)(M2C_FIELD(arg0, u16*, 0xE) - 0x3D1) < 0x2E ||
                (u16)(M2C_FIELD(arg0, u16*, 0xE) - 0x2E1) < 0x2E) {
                e = alloc_class4_slot();
                if (e != 0) {
                    M2C_FIELD(e, u8*, 0) = 0x41;
                    M2C_FIELD(e, u8*, 1) = 7;
                    M2C_FIELD(e, u8*, 2) = 0xB;
                    M2C_FIELD(e, s16*, 0xA) = M2C_FIELD(arg0, s16*, 0xA) - 0x90;
                    M2C_FIELD(e, s16*, 0xE) = M2C_FIELD(arg0, s16*, 0xE);
                }
            }
            if ((u16)(M2C_FIELD(arg0, u16*, 0xE) - 0x341) < 0x2E ||
                (u16)(M2C_FIELD(arg0, u16*, 0xE) - 0x2B1) < 0x2E) {
                e = alloc_class4_slot();
                if (e != 0) {
                    M2C_FIELD(e, u8*, 0) = 0x41;
                    M2C_FIELD(e, u8*, 1) = 7;
                    M2C_FIELD(e, u8*, 2) = 0xB;
                    M2C_FIELD(e, s16*, 0xA) = M2C_FIELD(arg0, s16*, 0xA) + 0x90;
                    M2C_FIELD(e, s16*, 0xE) = M2C_FIELD(arg0, s16*, 0xE);
                }
            }
            M2C_FIELD(arg0, s8*, 4) = 2;
        }
    }
}

#include "common.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s32 D_800F6B9C;

#include "../shared/rock_04/func_800ECDE8.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800ECE48(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800ECE68(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
void move_object();                               /* extern */

void func_800ECE88(void* arg0) {
    void* temp_s0;

    temp_s0 = M2C_FIELD(arg0, void**, 0x7C);
    if (M2C_FIELD(temp_s0, s16*, 0xE) != M2C_FIELD(arg0, s16*, 0xE)) {
        M2C_FIELD(temp_s0, s16*, 0xE) = (s16)(u16)M2C_FIELD(arg0, s16*, 0xE);
    }
    move_object(arg0);
    if (M2C_FIELD(temp_s0, s8*, 7) == 1) {
        M2C_FIELD(arg0, s8*, 6) = 2;
        M2C_FIELD(arg0, s16*, 0xC) = 0;
        M2C_FIELD(arg0, s16*, 8) = 0;
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s16*, 0xE) =
            (s16)(((u16)M2C_FIELD(arg0, s16*, 0xE) & 0xFFF0) | 8);
        if (M2C_FIELD(arg0, s8*, 3) != 0) {
            func_8002943C(0x10, 3, 1);
        }
    }
}

#include "common.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void* alloc_sprite_slot();

void func_800ECF20(void* arg0) {
    void* temp_v0;

    temp_v0 = alloc_sprite_slot();
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, u8*, 0) = 0x41;
        M2C_FIELD(temp_v0, u8*, 1) = 9;
        M2C_FIELD(temp_v0, u8*, 0x15) = M2C_FIELD(arg0, u8*, 0x15);
        M2C_FIELD(temp_v0, u16*, 0x40) = M2C_FIELD(arg0, u16*, 0x40);
        M2C_FIELD(temp_v0, u16*, 0x42) = M2C_FIELD(arg0, u16*, 0x42) & 0x7FFF;
        M2C_FIELD(temp_v0, s32*, 0x30) = M2C_FIELD(arg0, s32*, 0x30);
        M2C_FIELD(temp_v0, s32*, 0x3C) = M2C_FIELD(arg0, s32*, 0x3C);
        M2C_FIELD(temp_v0, u8*, 0x14) = M2C_FIELD(arg0, u8*, 0x14);
        M2C_FIELD(temp_v0, u16*, 0xA) = M2C_FIELD(arg0, u16*, 0xA);
        M2C_FIELD(temp_v0, u16*, 8) = 0;
        M2C_FIELD(temp_v0, u16*, 0xE) = M2C_FIELD(arg0, u16*, 0xE);
        M2C_FIELD(temp_v0, u16*, 0xC) = 0;
        M2C_FIELD(temp_v0, void**, 0x50) = arg0;
    }
    M2C_FIELD(arg0, void**, 0x58) = &D_80075B9C;
    M2C_FIELD(arg0, u8*, 0x16) = 7;
    M2C_FIELD(arg0, u8*, 0x84) = 0x1F;
    M2C_FIELD(arg0, u8*, 6) = 3;
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_80030CCC(void*, s32, s32, s16);

void func_800ECFE8(void* arg0) {
    M2C_FIELD(arg0, u8*, 0x3) = 0;
    if (!(((s32(*)())func_80030CCC)(arg0, M2C_FIELD(arg0, s16*, 0xA),
                                    M2C_FIELD(arg0, s16*, 0xE)) &
          0xFF)) {
        M2C_FIELD(arg0, u8*, 0x3) = 1;
        M2C_FIELD(arg0, u8*, 0x5C) = 0x20;
        M2C_FIELD(arg0, u8*, 0x6) = 5;
        return;
    }
    M2C_FIELD(arg0, u8*, 0x4) = 2;
}

#include "common.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s32 D_800F6B90;
extern s32 D_800F6B94;

void func_800ED044(void* arg0) {
    M2C_FIELD(arg0, void**, 0x58) = &D_80075B9C;
    M2C_FIELD(arg0, void**, 0x54) = &D_800F6B94;
    M2C_FIELD(arg0, void**, 0x68) = (s8*)arg0 + 0x80;
    __builtin_memcpy((s8*)arg0 + 0x80, &D_800F6B90, 4);
    M2C_FIELD(arg0, u8*, 0x6) = 2;
}

#include "common.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void* alloc_sprite_slot();

void func_800ED08C(void* arg0) {
    void* temp_v0;

    temp_v0 = alloc_sprite_slot();
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, u8*, 0) = 0x41;
        M2C_FIELD(temp_v0, u8*, 1) = 9;
        M2C_FIELD(temp_v0, u8*, 0x15) = M2C_FIELD(arg0, u8*, 0x15);
        M2C_FIELD(temp_v0, u16*, 0x40) = M2C_FIELD(arg0, u16*, 0x40);
        M2C_FIELD(temp_v0, u16*, 0x42) = M2C_FIELD(arg0, u16*, 0x42) & 0x7FFF;
        M2C_FIELD(temp_v0, s32*, 0x30) = M2C_FIELD(arg0, s32*, 0x30);
        M2C_FIELD(temp_v0, s32*, 0x3C) = M2C_FIELD(arg0, s32*, 0x3C);
        M2C_FIELD(temp_v0, u8*, 0x14) = M2C_FIELD(arg0, u8*, 0x14);
        M2C_FIELD(temp_v0, u16*, 0xA) = M2C_FIELD(arg0, u16*, 0xA);
        M2C_FIELD(temp_v0, u16*, 8) = 0;
        M2C_FIELD(temp_v0, u16*, 0xE) = M2C_FIELD(arg0, u16*, 0xE);
        M2C_FIELD(temp_v0, u16*, 0xC) = 0;
        M2C_FIELD(temp_v0, void**, 0x50) = arg0;
    }
    M2C_FIELD(arg0, void**, 0x58) = &D_80075B9C;
    M2C_FIELD(arg0, u8*, 0x16) = 7;
    M2C_FIELD(arg0, u8*, 0x84) = 0;
    M2C_FIELD(arg0, u8*, 6) = 3;
}

#include "common.h"
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];

void func_800ED150(void* arg0) {
    struct X4_BackgroundObj* bg;
    // !FAKE: value lives in the first argument register as in the target
    register s32 v asm("$4");

    if (M2C_FIELD(arg0, s16*, 0xA) < 0x14C0) {
        if (g_Player.y_pos.i.hi >= 0x5C1 && g_Player.x_pos.i.hi >= 0x1411) {
            bg = background_objects;
            v = 0x1370;
            // !FAKE: shared store block as in the target
            goto store;
        }
    } else if (g_Player.y_pos.i.hi >= 0x5D1 && g_Player.x_pos.i.hi >= 0x14E1) {
        bg = background_objects;
        v = 0x14D0;
    store: {
        // !FAKE: the state constant loads before the stores as in the target
        register s32 n asm("$3") = 9;
        bg->unk26 = v;
        bg->unk24 = v;
        M2C_FIELD(arg0, u8*, 6) = n;
    }
    }
}

#define func_80048DC8 func_800ED1EC
#define D_80077BC0 D_800F6C1C
#include "../shared/d1000/func_80048DC8.c"
#undef func_80048DC8
#undef D_80077BC0

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();                               /* extern */
s32 set_animation();                            /* extern */
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK); /* extern */

void func_800ED238(void* arg0) {
    void* temp_a2;

    temp_a2 = M2C_FIELD(arg0, void**, 0x50);
    M2C_FIELD(arg0, s8*, 3) = 1;
    M2C_FIELD(arg0, u8*, 0x16) = 0;
    M2C_FIELD(arg0, u16*, 0x40) = M2C_FIELD(temp_a2, u16*, 0x40);
    M2C_FIELD(arg0, s16*, 0x42) = M2C_FIELD(temp_a2, u16*, 0x42) & 0x7FFF;
    M2C_FIELD(arg0, s32*, 0x30) = M2C_FIELD(temp_a2, s32*, 0x30);
    M2C_FIELD(arg0, s32*, 0x3C) = M2C_FIELD(temp_a2, s32*, 0x3C);
    M2C_FIELD(arg0, u8*, 0x15) = M2C_FIELD(temp_a2, u8*, 0x15);
    M2C_FIELD(arg0, u8*, 0x14) = M2C_FIELD(temp_a2, u8*, 0x14);
    ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x30, 0x10);
    if (M2C_FIELD(arg0, s8*, 3) != 0) {
        ((void (*)(s32, s32, void*))play_sound)(2, 0x15, arg0);
    }
    ((void (*)(void*, s32))set_animation)(arg0, 4);
    M2C_FIELD(arg0, u8*, 6) = 0x3C;
    M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();                          /* extern */
s32 func_8002CAB4(void*);                       /* extern */
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK); /* extern */

void func_800ED2F4(void* arg0) {
    animate_object();
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        if (M2C_FIELD(arg0, s8*, 6) != 0) {
            M2C_FIELD(arg0, s8*, 6) = (s8)((u8)M2C_FIELD(arg0, s8*, 6) - 1);
        } else {
            M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
        }
    }
    if (func_8002CAB4(arg0) == 0) {
        func_8002CCB0(arg0, 0x30, 0x10);
        return;
    }
    M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800ED384(void) {
    ZeroObjectState();
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

u8 func_80030234(struct X4_PlayerObj*, s16, s16);
extern struct X4_PlayerObj g_Player;
extern void (*D_800F6C28[])(void*);

#define PL_104 M2C_FIELD(&g_Player, s32*, 0x104)
#define PL_13C M2C_FIELD(&g_Player, s32*, 0x13C)

#define LOWER(v, lo) ((v) > (lo) ? (v) : (lo))
#define UPPER(v, hi) ((v) < (hi) ? (v) : (hi))
#define ABS(v) ((v) < 0 ? -(v) : (v))

#define TILE(dy)                                                               \
    ({                                                                         \
        struct X4_PlayerObj* p_ = &g_Player;                                   \
        struct X4_Unk_unk68* u_ = p_->terrain_box;                             \
        s16 y_ = u_->unk1 + (p_->y_pos.u.hi + u_->unk3) + (dy);                \
        s16 x_ = p_->x_pos.i.hi;                                               \
        u8 t_;                                                                 \
        if (u_ == NULL) {                                                      \
            t_ = 0;                                                            \
        } else {                                                               \
            t_ = func_80030234(p_, x_, y_);                                    \
        }                                                                      \
        t_;                                                                    \
    })

void func_800ED3A4(void* self) {
    s32 dx;
    s32 d;

    M2C_FIELD(self, u8*, 0x21) = M2C_FIELD(self, u8*, 0x20);
    M2C_FIELD(self, u8*, 0x20) = TILE(0);
    dx = g_Player.x_pos.val - PL_13C;
    if (g_Player.state == 1) {
    loop:
        switch (M2C_FIELD(self, u8*, 0x20)) {
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
            M2C_FIELD(self, s8*, 4) = 1;
            if (M2C_FIELD(self, u8*, 0x21) == 0x3C && g_Player.facing != 0 &&
                g_Player.action != 0xC) {
                g_Player.x_pos.val = PL_13C;
            } else {
                g_Player.x_pos.val = PL_13C + LOWER(dx - 0x38000, -PL_104);
                g_Player.y_pos.val += ABS(LOWER(dx - 0x38000, -PL_104));
            }
            break;
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
            M2C_FIELD(self, s8*, 4) = 1;
            if (M2C_FIELD(self, u8*, 0x21) == 0x3C && g_Player.facing == 0 &&
                g_Player.action != 0xC) {
                g_Player.x_pos.val = PL_13C;
            } else {
                d = dx + 0x38000;
                g_Player.x_pos.val = PL_13C + UPPER(d, PL_104);
                g_Player.y_pos.val += ABS(UPPER(d, PL_104));
            }
            break;
        case 0x19:
        case 0x1A:
            M2C_FIELD(self, s8*, 4) = 1;
            if (M2C_FIELD(self, u8*, 0x21) == 0x3C && g_Player.facing != 0 &&
                g_Player.action != 0xC) {
                g_Player.x_pos.val = PL_13C;
            } else {
                g_Player.x_pos.val = PL_13C + LOWER(dx - 0x38000, -PL_104);
                g_Player.y_pos.val += ABS(LOWER(dx - 0x38000, -PL_104));
            }
            break;
        case 0x1B:
        case 0x1C:
            M2C_FIELD(self, s8*, 4) = 1;
            if (M2C_FIELD(self, u8*, 0x21) == 0x3C && g_Player.facing == 0 &&
                g_Player.action != 0xC) {
                g_Player.x_pos.val = PL_13C;
            } else {
                d = dx + 0x38000;
                g_Player.x_pos.val = PL_13C + UPPER(d, PL_104);
                g_Player.y_pos.val += ABS(UPPER(d, PL_104));
            }
            break;
        case 0x10:
            M2C_FIELD(self, u8*, 0x20) = TILE(-0x10);
            // !FAKE: backward goto re-enters the tile switch after the retile; no loop form keeps one table
            goto loop;
        case 0:
            if (g_Player.latched_collision_flags & 8) {
                // !FAKE: goto to the call arm; copied call+end tail moved bytes
                goto call;
            }
            if (M2C_FIELD(self, s8*, 4) == 2) {
                D_800F6C28[M2C_FIELD(self, s8*, 4)](self);
            }
            M2C_FIELD(self, u8*, 0x1C) = g_Player.action;
            // !FAKE: goto to the end block; copied tail+return moved bytes
            goto end;
        case 0x3C:
            // !FAKE: goto to the call arm; copied call+end tail moved bytes
            goto call;
        default:
            M2C_FIELD(self, s8*, 4) = 1;
            M2C_FIELD(self, u8*, 0x1C) = g_Player.action;
            // !FAKE: goto to the end block; copied tail+return moved bytes
            goto end;
        }
        M2C_FIELD(self, u8*, 0x20) = TILE(0);
        switch (M2C_FIELD(self, u8*, 0x20)) {
        case 0:
            if (M2C_FIELD(self, s8*, 4) != 2) {
                D_800F6C28[M2C_FIELD(self, s8*, 4)](self);
            }
            M2C_FIELD(self, u8*, 0x1C) = g_Player.action;
            break;
        default:
        call:
            D_800F6C28[M2C_FIELD(self, s8*, 4)](self);
            M2C_FIELD(self, u8*, 0x1C) = g_Player.action;
            break;
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x38:
            break;
        }
    }
end:
    if (g_Player.x_pos.val != PL_13C) {
        M2C_FIELD(self, u8*, 0x1E) = (g_Player.x_pos.val >= PL_13C) << 6;
    }
}

// clang-format off
#include "../shared/rock_04/func_800ED808.c"
// clang-format on

#define func_800F0CF4 func_800EDB68
#define g_Player g_Player
#include "../shared/rock_07/func_800F0CF4.c"
#undef func_800F0CF4
#undef g_Player

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EDF1C(void* arg0) {
    M2C_FIELD(arg0, s8*, 0x1C) = 0;
    M2C_FIELD(arg0, s8*, 0x1E) = 0;
    M2C_FIELD(arg0, s32*, 0x14) = 0;
    M2C_FIELD(arg0, s32*, 0x18) = 0;
    M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
}

#include "common.h"
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_80027BA0();
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];
extern s32 g_class4_slots[];
extern u8 D_800F6C40[];

#include "../shared/rock_04/func_800EDF3C.c"

#include "../shared/rock_04/func_800EE038.c"

#include "../shared/rock_04/func_800EE208.c"

#include "../shared/rock_04/func_800EE258.c"
