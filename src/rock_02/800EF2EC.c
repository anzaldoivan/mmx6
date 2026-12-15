#include "common.h"
#include "mmx6/x4.h"

// clang-format off
#include "../shared/rock_02/func_800EF2EC.c"
// clang-format on

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
extern void* D_800FBC78;

void func_800EF3F8(void* arg0) {
    void* p;
    struct ObjectHeader* d;

    p = M2C_FIELD(arg0, void**, 0x7C);
    M2C_FIELD(arg0, u16*, 0x40) = M2C_FIELD(p, u16*, 0x40);
    M2C_FIELD(arg0, s32*, 0x30) = M2C_FIELD(p, s32*, 0x30);
    M2C_FIELD(arg0, u16*, 0x42) = M2C_FIELD(p, u16*, 0x42) & 0x7FFF;
    M2C_FIELD(arg0, u8*, 0x14) = 0;
    M2C_FIELD(arg0, u8*, 0x16) = 4;
    M2C_FIELD(arg0, u8*, 0x15) = M2C_FIELD(p, u8*, 0x15);
    M2C_FIELD(arg0, u8*, 0x67) = 0;
    M2C_FIELD(arg0, u8*, 0x3) = 0;
    d = D_800FBC78;
    M2C_FIELD(arg0, s32*, 0x68) = 0;
    M2C_FIELD(arg0, s32*, 0x50) = 0;
    M2C_FIELD(arg0, s32*, 0x54) = 0;
    M2C_FIELD(arg0, s32*, 0x58) = 0;
    M2C_FIELD(arg0, s32*, 0x3C) =
        SPAD20 + *(s32*)(func_8002A47C(d->id) * 4 + SPAD20 + 4);
    ((void (*)(void*, s32))set_animation)(arg0, 0x12);
    if (M2C_FIELD(arg0, u8*, 0x15) == 0) {
        M2C_FIELD(arg0, u16*, 0xA) =
            M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), u16*, 0xA) - 0xA;
    } else {
        M2C_FIELD(arg0, u16*, 0xA) =
            M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), u16*, 0xA) + 0xA;
    }
    M2C_FIELD(arg0, u16*, 0xE) =
        M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), u16*, 0xE);
    M2C_FIELD(arg0, s32*, 0x20) = 0;
    M2C_FIELD(arg0, s32*, 0x24) = 0;
    M2C_FIELD(arg0, s32*, 0x28) = M2C_FIELD(arg0, s32*, 0x8);
    M2C_FIELD(arg0, u8*, 0x5C) = 0;
    M2C_FIELD(arg0, u8*, 0x60) = 0;
    M2C_FIELD(arg0, u8*, 0x5) = 0;
    M2C_FIELD(arg0, u8*, 0x6) = 0;
    M2C_FIELD(arg0, u8*, 0x4) = M2C_FIELD(arg0, u8*, 0x4) + 1;
    M2C_FIELD(arg0, s32*, 0x2C) = M2C_FIELD(arg0, s32*, 0xC);
}

#include "common.h"
#include "psyq/libgte.h"
#include "mmx6/rock_02.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);

void func_800EF528(void* arg0) {
    s32 ang;
    s32 dx;
    s32 dy;
    s32 t;
    s32 dist;
    s32 spd;
    struct MainObj* p;

    if (D_800FBC70 != 0 || D_800FBC74 != 0) {
        M2C_FIELD(arg0, u8*, 0x4) = 2;
        return;
    }
    {
        struct MainObj* q = M2C_FIELD(arg0, void**, 0x7C);
        M2C_FIELD(arg0, s32*, 0x20) += 8;
        ang = (s16)ratan2(q->y_speed - M2C_FIELD(arg0, s16*, 0x2E),
                          q->x_speed - M2C_FIELD(arg0, s16*, 0x2A));
        p = M2C_FIELD(arg0, void**, 0x7C);
        dx = M2C_FIELD(arg0, s16*, 0x2A) - p->x_speed;
        t = p->x_speed - M2C_FIELD(arg0, s16*, 0x2A);
        if (t >= 0) {
            dx = t;
        }
        {
            s32 u;
            dy = M2C_FIELD(arg0, s16*, 0x2E) - p->y_speed;
            u = p->y_speed - M2C_FIELD(arg0, s16*, 0x2E);
            if (u >= 0) {
                dy = u;
            }
        }
        dist = dx * dx + dy * dy;
        M2C_FIELD(arg0, s32*, 0x8) =
            M2C_FIELD(arg0, s32*, 0x28) +
            ((rcos(ang) * M2C_FIELD(arg0, s32*, 0x20)) << 4);
        M2C_FIELD(arg0, s32*, 0xC) =
            M2C_FIELD(arg0, s32*, 0x2C) +
            ((rsin(ang) * M2C_FIELD(arg0, s32*, 0x20)) << 4);
        spd = M2C_FIELD(arg0, s32*, 0x20);
        if ((u32)(spd * spd) >= (u32)(dist - 0x40)) {
            M2C_FIELD(arg0, u8*, 0x4) = 2;
            return;
        }
    }
    if (++M2C_FIELD(arg0, s8*, 0x6) == 0x64) {
        M2C_FIELD(arg0, u8*, 0x4) = 2;
    }
    func_8002CCB0(arg0, 0x10, 0x10);
    ((void (*)(void*))animate_object)(arg0);
}

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_800EF6B8 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
extern s16 D_800970AA;
extern s32 D_800FB28C;
extern void* D_800FBC78;

void func_800EF6B8(void* arg0) {
    void* p;
    s32 base;
    s32 idx;
    struct ObjectHeader* g;
    s32* f;

    p = M2C_FIELD(arg0, void**, 0x7C);
    M2C_FIELD(arg0, u16*, 0x40) = M2C_FIELD(p, u16*, 0x40);
    M2C_FIELD(arg0, s32*, 0x30) = M2C_FIELD(p, s32*, 0x30);
    M2C_FIELD(arg0, u16*, 0x42) = M2C_FIELD(p, u16*, 0x42) & 0x7FFF;
    M2C_FIELD(arg0, u8*, 0x14) = 0;
    M2C_FIELD(arg0, u8*, 0x16) = 4;
    f = &D_800FB28C;
    M2C_FIELD(arg0, u8*, 0x15) = M2C_FIELD(p, u8*, 0x15);
    M2C_FIELD(arg0, u8*, 0x67) = 0;
    M2C_FIELD(arg0, u8*, 0x3) = 0;
    g = D_800FBC78;
    M2C_FIELD(arg0, s32**, 0x68) = f;
    M2C_FIELD(arg0, s32*, 0x50) = 0;
    M2C_FIELD(arg0, s32*, 0x54) = 0;
    M2C_FIELD(arg0, s32*, 0x58) = 0;
    idx = func_8002A47C(g->id);
    base = SPAD20_800EF6B8;
    M2C_FIELD(arg0, s32*, 0x3C) = base + *(s32*)(idx * 4 + base + 4);
    set_animation(arg0, 0x13);
    {
        // !FAKE: depin: dropping it breaks the match (81/83)
        register s32 c asm("$2") = M2C_FIELD(arg0, u8*, 0x15);
        if (c == 0) {
            M2C_FIELD(arg0, s16*, 0xA) =
                M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), u16*, 0xA) - 0x38;
        } else {
            M2C_FIELD(arg0, s16*, 0xA) =
                M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), u16*, 0xA) + 0x38;
        }
    }
    M2C_FIELD(arg0, s16*, 0xE) =
        M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), u16*, 0xE) - 0x18;
    M2C_FIELD(arg0, s32*, 0x20) = (D_800970AA - M2C_FIELD(arg0, s16*, 0xA))
                                  << 11;
    M2C_FIELD(arg0, s32*, 0x2C) = 0x4000;
    M2C_FIELD(arg0, u8*, 0x60) = 6;
    M2C_FIELD(arg0, s32*, 0x24) = 0;
    M2C_FIELD(arg0, s32*, 0x28) = 0;
    M2C_FIELD(arg0, u8*, 0x5C) = 0;
    M2C_FIELD(arg0, u8*, 0x5) = 0;
    M2C_FIELD(arg0, u8*, 0x4) = M2C_FIELD(arg0, u8*, 0x4) + 1;
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_02.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32*)0x1F800020)

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
s32 set_animation();
void animate_object();
s32 func_8002A47C(s32);
void* func_8002C458();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 func_80030ECC();
extern s32 D_800FB290;
extern void* D_800FBC78;

#define SET_ANIM2(obj, id, src)                                                \
    {                                                                          \
        s32 idx = func_8002A47C(M2C_FIELD(src, s8*, 1));                       \
        s32 base = SPAD20;                                                     \
        register s32 off asm("$6") = *(s32*)(idx * 4 + base + 4);              \
        M2C_FIELD(obj, s32*, 0x3C) = base + off;                               \
        ((void (*)(void*, s32, s32))set_animation)(obj, id, off);              \
    }

#define SET_ANIM(obj, id) SET_ANIM2(obj, id, D_800FBC78)

void func_800EF804(void* arg0) {
    void* p;
    void* q;

    if (D_800FBC70 != 0 || D_800FBC74 != 0) {
        M2C_FIELD(arg0, s8*, 4) = 2;
        return;
    }
    func_80030ECC(arg0);
    switch (M2C_FIELD(arg0, s8*, 5)) {
    case 0:
        if (M2C_FIELD(arg0, u8*, 0x70) & 8) {
            play_sound(2, 0, arg0);
            start_pad_vibration(5);
            {
                s32 t = M2C_FIELD(arg0, u16*, 0xE);
                q = D_800FBC78;
                M2C_FIELD(arg0, s32*, 0x20) = 0;
                M2C_FIELD(arg0, s32*, 0x24) = 0;
                M2C_FIELD(arg0, s32*, 0x2C) = 0;
                M2C_FIELD(arg0, s16*, 0xE) = t - 0x4E;
            }
            // !FAKE: depin: macro pin; drop breaks match (59/150)
            SET_ANIM2(arg0, 0x14, q);
            p = func_8002C458();
            if (p != 0) {
                u8 o = M2C_FIELD(arg0, u8*, 0);
                M2C_FIELD(p, s8*, 1) = 1;
                M2C_FIELD(p, s8*, 2) = 3;
                M2C_FIELD(p, void**, 0x7C) = arg0;
                M2C_FIELD(p, u8*, 0) = o;
            }
            M2C_FIELD(arg0, s8*, 5)++;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, s8*, 0x46) == 0) {
            // !FAKE: depin: macro pin; drop breaks match (59/150)
            SET_ANIM(arg0, 0x15);
            M2C_FIELD(arg0, void**, 0x50) = &D_800FB290;
            M2C_FIELD(arg0, s32*, 0x8C) = 0;
            M2C_FIELD(arg0, s8*, 5)++;
        }
        break;
    case 2:
        if (++M2C_FIELD(arg0, s32*, 0x8C) == 0x32) {
            // !FAKE: depin: macro pin; drop breaks match (59/150)
            SET_ANIM(arg0, 0x16);
            M2C_FIELD(arg0, void**, 0x50) = 0;
            M2C_FIELD(arg0, s8*, 5)++;
        }
        break;
    case 3:
        if (M2C_FIELD(arg0, s8*, 0x46) == 0) {
            M2C_FIELD(arg0, s8*, 4) = 2;
        }
        break;
    }
    animate_object(arg0);
    apply_object_motion(arg0);
    func_8002CCB0(arg0, 0x20, 0x20);
}

#include "common.h"
#include "psyq/libgte.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
extern struct X4_PlayerObj g_Player;
extern s32 D_800FB294;
extern s32 D_800FB298;
extern s32 D_800FB29C;
extern void* D_800FBC78;

void func_800EFA5C(void* arg0) {
    void* p;
    s32 ang;
    s32 t;
    // !FAKE: depin: dropping it breaks the match (13/104)
    register u8 dir asm("$6");

    p = M2C_FIELD(arg0, void**, 0x7C);
    M2C_FIELD(arg0, u16*, 0x40) = M2C_FIELD(p, u16*, 0x40);
    M2C_FIELD(arg0, s32*, 0x30) = M2C_FIELD(p, s32*, 0x30);
    t = M2C_FIELD(p, u16*, 0x42);
    M2C_FIELD(arg0, u8*, 0x16) = 2;
    M2C_FIELD(arg0, u8*, 0x14) = 0;
    M2C_FIELD(arg0, u16*, 0x42) = t & 0x7FFF;
    dir = M2C_FIELD(p, u8*, 0x15);
    M2C_FIELD(arg0, void**, 0x68) = &D_800FB294;
    M2C_FIELD(arg0, void**, 0x50) = &D_800FB298;
    M2C_FIELD(arg0, void**, 0x54) = &D_800FB29C;
    M2C_FIELD(arg0, u8*, 0x67) = 0;
    M2C_FIELD(arg0, u8*, 0x3) = 0;
    M2C_FIELD(arg0, u8*, 0x15) = dir;
    {
        void* a58 = &D_8007429C;
        struct ObjectHeader* q = D_800FBC78;
        s32 idx;
        s32 base;
        // !FAKE: depin: dropping it breaks the match (47/104)
        register s32 off asm("$6");
        M2C_FIELD(arg0, void**, 0x58) = a58;
        idx = func_8002A47C(q->id);
        base = SPAD20;
        off = *(s32*)(idx * 4 + base + 4);
        M2C_FIELD(arg0, s32*, 0x3C) = base + off;
        ((void (*)(void*, s32, s32))set_animation)(arg0, 0xE, off);
    }
    if (M2C_FIELD(arg0, u8*, 0x15) == 0) {
        M2C_FIELD(arg0, s16*, 0xA) =
            M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), s16*, 0xA) - 0xA;
    } else {
        M2C_FIELD(arg0, s16*, 0xA) =
            M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), s16*, 0xA) + 0xA;
    }
    M2C_FIELD(arg0, s16*, 0xE) =
        M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), s16*, 0xE);
    {
        u8* g = (u8*)&g_Player;
        ang = (s16)ratan2(M2C_FIELD(g, s16*, 0xE) - M2C_FIELD(arg0, s16*, 0xE),
                          M2C_FIELD(g, s16*, 0xA) - M2C_FIELD(arg0, s16*, 0xA));
    }
    M2C_FIELD(arg0, s32*, 0x20) = rcos(ang) << 5;
    M2C_FIELD(arg0, s32*, 0x24) = -rsin(ang) << 5;
    M2C_FIELD(arg0, u8*, 0x5C) = 1;
    M2C_FIELD(arg0, s32*, 0x28) = 0;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    M2C_FIELD(arg0, u8*, 0x60) = 4;
    M2C_FIELD(arg0, u8*, 0x5) = 0;
    M2C_FIELD(arg0, u8*, 0x4)++;
}

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
extern void* D_800FBC78;

void func_800EFBFC(void* arg0) {
    void* p;
    struct ObjectHeader* d;

    p = M2C_FIELD(arg0, void**, 0x7C);
    M2C_FIELD(arg0, u16*, 0x40) = M2C_FIELD(p, u16*, 0x40);
    M2C_FIELD(arg0, s32*, 0x30) = M2C_FIELD(p, s32*, 0x30);
    M2C_FIELD(arg0, u16*, 0x42) = M2C_FIELD(p, u16*, 0x42) & 0x7FFF;
    M2C_FIELD(arg0, u8*, 0x14) = 0;
    M2C_FIELD(arg0, u8*, 0x16) = 3;
    M2C_FIELD(arg0, u8*, 0x15) = M2C_FIELD(p, u8*, 0x15);
    M2C_FIELD(arg0, u8*, 0x67) = 0;
    M2C_FIELD(arg0, u8*, 0x3) = 0;
    d = D_800FBC78;
    M2C_FIELD(arg0, s32*, 0x68) = 0;
    M2C_FIELD(arg0, s32*, 0x50) = 0;
    M2C_FIELD(arg0, s32*, 0x54) = 0;
    M2C_FIELD(arg0, s32*, 0x58) = 0;
    M2C_FIELD(arg0, s32*, 0x3C) =
        SPAD20 + *(s32*)(func_8002A47C(d->id) * 4 + SPAD20 + 4);
    ((void (*)(void*, s32))set_animation)(arg0, 0x17);
    if (M2C_FIELD(arg0, u8*, 0x15) == 0) {
        M2C_FIELD(arg0, u16*, 0xA) =
            M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), u16*, 0xA);
    } else {
        M2C_FIELD(arg0, u16*, 0xA) =
            M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), u16*, 0xA);
    }
    M2C_FIELD(arg0, u16*, 0xE) =
        M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), u16*, 0xE) + 0x5C;
    M2C_FIELD(arg0, s32*, 0x20) = 0;
    M2C_FIELD(arg0, s32*, 0x24) = 0;
    M2C_FIELD(arg0, s32*, 0x28) = 0;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    M2C_FIELD(arg0, u8*, 0x5C) = 0;
    M2C_FIELD(arg0, u8*, 0x60) = 0;
    M2C_FIELD(arg0, u8*, 0x4) = M2C_FIELD(arg0, u8*, 0x4) + 1;
    M2C_FIELD(arg0, u8*, 0x5) = 0;
}

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
extern void* D_800FBC78;

void func_800EFD00(void* arg0) {
    void* p;
    struct ObjectHeader* d;
    s32 r;
    s32 t;

    p = M2C_FIELD(arg0, void**, 0x7C);
    M2C_FIELD(arg0, u16*, 0x40) = M2C_FIELD(p, u16*, 0x40);
    M2C_FIELD(arg0, s32*, 0x30) = M2C_FIELD(p, s32*, 0x30);
    M2C_FIELD(arg0, u16*, 0x42) = M2C_FIELD(p, u16*, 0x42) & 0x7FFF;
    M2C_FIELD(arg0, u8*, 0x14) = 0;
    M2C_FIELD(arg0, u8*, 0x16) = 6;
    M2C_FIELD(arg0, u8*, 0x15) = M2C_FIELD(p, u8*, 0x15);
    M2C_FIELD(arg0, u8*, 0x67) = 0;
    M2C_FIELD(arg0, u8*, 0x3) = 0;
    d = D_800FBC78;
    M2C_FIELD(arg0, s32*, 0x68) = 0;
    M2C_FIELD(arg0, s32*, 0x50) = 0;
    M2C_FIELD(arg0, s32*, 0x54) = 0;
    M2C_FIELD(arg0, s32*, 0x58) = 0;
    r = ((s32(*)())func_8002A47C)(d->id, p);
    t = SPAD20;
    {
        // !FAKE: table word lands in the second argument register as retail does
        register s32 x asm("$5") = *(s32*)(r * 4 + t + 4);
        M2C_FIELD(arg0, s32*, 0x3C) = t + x;
    }
    ((void (*)(void*, s32))set_animation)(arg0, 0xA);
    M2C_FIELD(arg0, s32*, 0x20) = 0;
    M2C_FIELD(arg0, s32*, 0x24) = 0;
    M2C_FIELD(arg0, s32*, 0x28) = 0;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    M2C_FIELD(arg0, u8*, 0x5C) = 0;
    M2C_FIELD(arg0, u8*, 0x60) = 0;
    M2C_FIELD(arg0, u8*, 0x5) = 0;
    M2C_FIELD(arg0, u8*, 0x4) = M2C_FIELD(arg0, u8*, 0x4) + 1;
}

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32*)0x1F800020)

s32 set_animation();
s32 func_8002A47C(s32);
extern void* D_800FBC78;

void func_800EFDDC(void* arg0) {
    void* p;
    struct ObjectHeader* d;
    void* q;
    s32 e;

    p = M2C_FIELD(arg0, void**, 0x7C);
    M2C_FIELD(arg0, u16*, 0x40) = M2C_FIELD(p, u16*, 0x40);
    M2C_FIELD(arg0, s32*, 0x30) = M2C_FIELD(p, s32*, 0x30);
    M2C_FIELD(arg0, u16*, 0x42) = M2C_FIELD(p, u16*, 0x42) & 0x7FFF;
    M2C_FIELD(arg0, u8*, 0x14) = 0;
    M2C_FIELD(arg0, u8*, 0x16) = 2;
    M2C_FIELD(arg0, u8*, 0x15) = M2C_FIELD(p, u8*, 0x15);
    M2C_FIELD(arg0, u8*, 0x67) = 0;
    M2C_FIELD(arg0, u8*, 0x3) = 0;
    d = D_800FBC78;
    M2C_FIELD(arg0, s32*, 0x68) = 0;
    M2C_FIELD(arg0, s32*, 0x50) = 0;
    M2C_FIELD(arg0, s32*, 0x54) = 0;
    M2C_FIELD(arg0, s32*, 0x58) = 0;
    M2C_FIELD(arg0, s32*, 0x3C) =
        SPAD20 + *(s32*)(func_8002A47C(d->id) * 4 + SPAD20 + 4);
    ((void (*)(void*, s32))set_animation)(arg0, 0x11);
    q = M2C_FIELD(arg0, void**, 0x7C);
    M2C_FIELD(arg0, u16*, 0xA) = M2C_FIELD(q, u16*, 0xA);
    e = M2C_FIELD(q, u16*, 0xE);
    M2C_FIELD(arg0, s32*, 0x20) = 0;
    M2C_FIELD(arg0, s32*, 0x24) = 0;
    M2C_FIELD(arg0, s32*, 0x28) = 0;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    M2C_FIELD(arg0, u8*, 0x5C) = 0;
    M2C_FIELD(arg0, u8*, 0x60) = 0;
    M2C_FIELD(arg0, u8*, 0x5) = 0;
    M2C_FIELD(arg0, u8*, 0x4) = M2C_FIELD(arg0, u8*, 0x4) + 1;
    M2C_FIELD(arg0, u16*, 0xE) = e;
}
