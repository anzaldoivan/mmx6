// clang-format off
#include "../shared/rock_11/func_800F0F30.c"
// clang-format on

#include "common.h"
#include "mmx6/version_values.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK set_animation_frame(void*, M2C_UNK, s8);
extern struct X4_BackgroundObj background_objects[3];

#define F(type, off) M2C_FIELD(arg0, type*, off)

void func_800F1048(void* arg0) {
    struct X4_BackgroundObj* bg;
    s16 k;
    s32 x;
    s32 y;

    bg = background_objects;
    F(s8, 0x3) = 1;
    x = (s16)(F(s16, 0x8) - bg->x_pos.i.hi) - 0xA0;
    k = F(s16, 0x54);
    x *= k;
    y = ((s16)(F(s16, 0xC) - bg->y_pos.i.hi) - 0x38) * k;
    F(s16, 0xA) = x / 39 + 0xA0;
    F(s16, 0xE) = y / 39 + 0x38;
    ((void (*)(void*, s32, s16))set_animation_frame)(arg0, 0x20,
                                                     F(s16, 0x54) / 3);
    if (F(s16, 0x56) == 0) {
        F(u8, 0x4)++;
    } else {
        F(s16, 0x56)--;
    }
}

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"
#include "mmx6/rock_11.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
void func_800F4588(void* arg0, s32 arg1);

#define F(type, off) M2C_FIELD(arg0, type*, off)
#define SH(off) (((X4_f32*)arg0)[((off) - 2) / 4].i.hi)
#define PF(off) M2C_FIELD(parent, s16*, off)

void func_800F116C(void* arg0) {
    void* parent;
    s8 t;

    parent = F(void*, 0x5C);
    if (D_800971EC != 0) {
        play_sound(2, 0x32, arg0);
    }
    SH(0x16) = PF(0xA) - 2;
    SH(0x1A) = PF(0xE) - 0xE;
    SH(0x1E) = PF(0xA) + 2;
    SH(0x22) = PF(0xE) - 0xE;
    SH(0x26) = D_800FD516 - 2;
    SH(0x2A) = D_800FD518;
    SH(0x2E) = D_800FD516 + 2;
    SH(0x32) = D_800FD518;
    t = D_800FD51B;
    if (t == 0) {
        // !FAKE: keeps the two equality tests apart instead of a range test
        goto on;
    }
    if (t == 1) {
    on:
        F(s8, 0x3) = D_800FD51A;
        if (F(s8, 0x3) != 0) {
            func_800F4588(arg0, 1);
        }
    } else {
        F(u8, 0x3) = 0;
        F(u8, 0x4) += 1;
    }
}

#include "common.h"
#include "psyq/libgte.h"
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern u8 D_800E99B4[];

void func_800F1264(void* self) {
    s16 tbl[16][2];
    X4_f32 px;
    X4_f32 py;
    void* parent;
    void* q;
    s32 ang;
    s32 a;
    s32 dx;
    s32 dy;
    s32 i;
    s32 ox;
    s32 oy;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;

    __builtin_memcpy(tbl, D_800E99B4, 0x40);
    parent = M2C_FIELD(self, void**, 0x5C);
    ang = (s16)M2C_FIELD(parent, u16*, 0x88);
    x0 = M2C_FIELD(parent, u16*, 0xA) + tbl[ang >> 8][0];
    y0 = M2C_FIELD(parent, u16*, 0xE) + tbl[ang >> 8][1];
    px.i.hi = x0;
    py.i.hi = y0;
    dx = rcos(ang) << 8;
    dy = -rsin(ang) << 8;
    i = 0;
    do {
        px.val += dx;
        py.val += dy;
        if ((u16)(px.i.hi + 0x10) >= 0x161 || py.i.hi < -0x10 ||
            py.i.hi >= 0x101) {
            i = 1000;
        }
        i++;
    } while (i < 50);
    x1 = px.i.hi;
    y1 = py.i.hi;

    switch (M2C_FIELD(self, u8*, 0x2) & 0xF) {
    case 0:
        a = ang - 0x400;
        a &= 0xFFF;
        ox = (rcos(a) * 0x60) >> 16;
        oy = (-rsin(a) * 0x60) >> 16;
        M2C_FIELD(self, s16*, 0x16) = x0 + ox;
        M2C_FIELD(self, s16*, 0x1A) = y0 + oy;
        M2C_FIELD(self, s16*, 0x1E) = x0;
        M2C_FIELD(self, s16*, 0x22) = y0;
        M2C_FIELD(self, s16*, 0x26) = x1;
        M2C_FIELD(self, s16*, 0x2A) = y1;
        M2C_FIELD(self, s16*, 0x2E) = x1 + ox;
        M2C_FIELD(self, s16*, 0x32) = y1 + oy;
        break;
    case 1:
        a = ang + 0x400;
        a &= 0xFFF;
        ox = (rcos(a) * 0x60) >> 16;
        oy = (-rsin(a) * 0x60) >> 16;
        M2C_FIELD(self, s16*, 0x1E) = x0 + ox;
        M2C_FIELD(self, s16*, 0x22) = y0 + oy;
        M2C_FIELD(self, s16*, 0x16) = x0;
        M2C_FIELD(self, s16*, 0x1A) = y0;
        M2C_FIELD(self, s16*, 0x26) = x1 + ox;
        M2C_FIELD(self, s16*, 0x2A) = y1 + oy;
        M2C_FIELD(self, s16*, 0x2E) = x1;
        M2C_FIELD(self, s16*, 0x32) = y1;
        break;
    case 2:
        a = ang - 0x400;
        a &= 0xFFF;
        ox = (rcos(a) * 0x80) >> 16;
        oy = (-rsin(a) * 0x80) >> 16;
        M2C_FIELD(self, s16*, 0x16) = x0 + ox;
        M2C_FIELD(self, s16*, 0x1A) = y0 + oy;
        M2C_FIELD(self, s16*, 0x1E) = x0;
        M2C_FIELD(self, s16*, 0x22) = y0;
        M2C_FIELD(self, s16*, 0x26) = x1;
        M2C_FIELD(self, s16*, 0x2A) = y1;
        M2C_FIELD(self, s16*, 0x2E) = x1 + ox;
        M2C_FIELD(self, s16*, 0x32) = y1 + oy;
        break;
    case 3:
        a = ang + 0x400;
        a &= 0xFFF;
        ox = (rcos(a) * 0x80) >> 16;
        oy = (-rsin(a) * 0x80) >> 16;
        M2C_FIELD(self, s16*, 0x1E) = x0 + ox;
        M2C_FIELD(self, s16*, 0x22) = y0 + oy;
        M2C_FIELD(self, s16*, 0x16) = x0;
        M2C_FIELD(self, s16*, 0x1A) = y0;
        M2C_FIELD(self, s16*, 0x26) = x1 + ox;
        M2C_FIELD(self, s16*, 0x2A) = y1 + oy;
        M2C_FIELD(self, s16*, 0x2E) = x1;
        M2C_FIELD(self, s16*, 0x32) = y1;
        break;
    }

    switch ((u32)D_80097420.frame_counter % 3) {
    case 0:
        M2C_FIELD(self, u8*, 0x3) = 1;
        M2C_FIELD(self, u8*, 0x0) = 3;
        break;
    case 1:
        M2C_FIELD(self, u8*, 0x3) = 0;
        break;
    case 2:
        M2C_FIELD(self, u8*, 0x3) = 1;
        M2C_FIELD(self, u8*, 0x0) = 0x13;
        break;
    }

    q = (s8*)self + 0x38;
    if ((M2C_FIELD(q, s16*, 0x10) = M2C_FIELD(self, u16*, 0x48) - 1) == 0) {
        M2C_FIELD(self, u16*, 0x48) = 0;
        M2C_FIELD(self, u8*, 0x6)++;
    }
    M2C_FIELD(self, s16*, 0x44) = x0;
    M2C_FIELD(self, s16*, 0x46) = y0;
    M2C_FIELD(self, s16*, 0x40) = x1;
    M2C_FIELD(self, s16*, 0x42) = y1;
}

#include "common.h"
#include "psyq/libgte.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern u8 D_800E99F4[];

void func_800F166C(void* self) {
    s8 tbl[20][2];
    s16 s;
    s32 c;
    s16 t;
    s32 m;
    s16 x40;
    s16 x42;
    s16 x44;
    s16 x46;
    s32 v;

    __builtin_memcpy(tbl, D_800E99F4, sizeof(tbl));
    switch (M2C_FIELD(self, u8*, 2) & 0xF) {
    case 0:
        s = (rcos((M2C_FIELD(self, s32*, 0x3C) - 0x400) & 0xFFF) *
             tbl[M2C_FIELD(self, s16*, 0x48)][0] * 16) >>
            16;
        c = rsin((M2C_FIELD(self, s32*, 0x3C) - 0x400) & 0xFFF);
        M2C_FIELD(self, s16*, 0x16) = s + M2C_FIELD(self, s16*, 0x44);
        M2C_FIELD(self, s16*, 0x1E) = M2C_FIELD(self, s16*, 0x44);
        M2C_FIELD(self, s16*, 0x22) = M2C_FIELD(self, s16*, 0x46);
        M2C_FIELD(self, s16*, 0x2A) = M2C_FIELD(self, s16*, 0x42);
        M2C_FIELD(self, s16*, 0x26) = M2C_FIELD(self, s16*, 0x40);
        M2C_FIELD(self, s16*, 0x2E) = s + M2C_FIELD(self, s16*, 0x40);
        t = (-c * tbl[M2C_FIELD(self, s16*, 0x48)][0] * 16) >> 16;
        M2C_FIELD(self, s16*, 0x1A) = t + M2C_FIELD(self, s16*, 0x46);
        M2C_FIELD(self, s16*, 0x32) = t + M2C_FIELD(self, s16*, 0x42);
        break;
    case 1:
        s = (rcos((M2C_FIELD(self, s32*, 0x3C) + 0x400) & 0xFFF) *
             tbl[M2C_FIELD(self, s16*, 0x48)][0] * 16) >>
            16;
        c = rsin((M2C_FIELD(self, s32*, 0x3C) + 0x400) & 0xFFF);
        t = (-c * tbl[M2C_FIELD(self, s16*, 0x48)][0] * 16) >> 16;
        M2C_FIELD(self, s16*, 0x1A) = M2C_FIELD(self, s16*, 0x46);
        M2C_FIELD(self, s16*, 0x16) = M2C_FIELD(self, s16*, 0x44);
        M2C_FIELD(self, s16*, 0x1E) = s + M2C_FIELD(self, s16*, 0x44);
        M2C_FIELD(self, s16*, 0x26) = s + M2C_FIELD(self, s16*, 0x40);
        M2C_FIELD(self, s16*, 0x2E) = M2C_FIELD(self, s16*, 0x40);
        M2C_FIELD(self, s16*, 0x22) = t + M2C_FIELD(self, s16*, 0x46);
        M2C_FIELD(self, s16*, 0x2A) = t + M2C_FIELD(self, s16*, 0x42);
        M2C_FIELD(self, s16*, 0x32) = M2C_FIELD(self, s16*, 0x42);
        break;
    case 2:
        s = (rcos((M2C_FIELD(self, s32*, 0x3C) - 0x400) & 0xFFF) *
             tbl[M2C_FIELD(self, s16*, 0x48)][1] * 16) >>
            16;
        c = rsin((M2C_FIELD(self, s32*, 0x3C) - 0x400) & 0xFFF);
        M2C_FIELD(self, s16*, 0x16) = s + M2C_FIELD(self, s16*, 0x44);
        M2C_FIELD(self, s16*, 0x1E) = M2C_FIELD(self, s16*, 0x44);
        M2C_FIELD(self, s16*, 0x22) = M2C_FIELD(self, s16*, 0x46);
        M2C_FIELD(self, s16*, 0x2A) = M2C_FIELD(self, s16*, 0x42);
        M2C_FIELD(self, s16*, 0x26) = M2C_FIELD(self, s16*, 0x40);
        M2C_FIELD(self, s16*, 0x2E) = s + M2C_FIELD(self, s16*, 0x40);
        t = (-c * tbl[M2C_FIELD(self, s16*, 0x48)][1] * 16) >> 16;
        M2C_FIELD(self, s16*, 0x1A) = t + M2C_FIELD(self, s16*, 0x46);
        M2C_FIELD(self, s16*, 0x32) = t + M2C_FIELD(self, s16*, 0x42);
        break;
    case 3:
        s = (rcos((M2C_FIELD(self, s32*, 0x3C) + 0x400) & 0xFFF) *
             tbl[M2C_FIELD(self, s16*, 0x48)][1] * 16) >>
            16;
        c = rsin((M2C_FIELD(self, s32*, 0x3C) + 0x400) & 0xFFF);
        t = (-c * tbl[M2C_FIELD(self, s16*, 0x48)][1] * 16) >> 16;
        M2C_FIELD(self, s16*, 0x1A) = M2C_FIELD(self, s16*, 0x46);
        M2C_FIELD(self, s16*, 0x16) = M2C_FIELD(self, s16*, 0x44);
        M2C_FIELD(self, s16*, 0x1E) = s + M2C_FIELD(self, s16*, 0x44);
        M2C_FIELD(self, s16*, 0x26) = s + M2C_FIELD(self, s16*, 0x40);
        M2C_FIELD(self, s16*, 0x2E) = M2C_FIELD(self, s16*, 0x40);
        M2C_FIELD(self, s16*, 0x22) = t + M2C_FIELD(self, s16*, 0x46);
        M2C_FIELD(self, s16*, 0x2A) = t + M2C_FIELD(self, s16*, 0x42);
        M2C_FIELD(self, s16*, 0x32) = M2C_FIELD(self, s16*, 0x42);
        break;
    }
    switch ((u32)D_80097420.frame_counter % 3) {
    case 0:
        M2C_FIELD(self, u8*, 3) = 1;
        M2C_FIELD(self, u8*, 0) = 3;
        break;
    case 1:
        M2C_FIELD(self, u8*, 3) = 0;
        break;
    case 2:
        M2C_FIELD(self, u8*, 3) = 1;
        M2C_FIELD(self, u8*, 0) = 0x13;
        break;
    }
    if (++M2C_FIELD(self, s16*, 0x48) >= 21) {
        M2C_FIELD(self, u8*, 3) = 0;
        M2C_FIELD(self, u8*, 4)++;
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_800F1A90 (*(s32**)0x1F800020)

s32 func_8002A47C(s32);
void* func_8002C458();
extern u32* D_80095098;

#define F(type, off) M2C_FIELD(self, type*, off)
#define G(type, off) M2C_FIELD(obj, type*, off)

M2C_UNK func_800F1A90(void* self, u8 arg1) {
    s32 a;
    s32 b;
    void* obj;
    s32 k;
    // !FAKE: depin: dropping it breaks the match (84/86)
    register s32 t asm("$4");

    obj = func_8002C458();
    {
        // !FAKE: depin: dropping it breaks the match (84/86)
        register s32 k2 asm("$2") = 0x41;
        if (obj != 0) {
            // !FAKE: depin: dropping it breaks the match (83/86)
            register s32 k3 asm("$3") = 0x1C;
            G(u8, 0) = k2;
            G(u8, 1) = k3;
            t = F(u8, 0x15);
            G(void*, 0x7C) = self;
            G(u8, 2) = arg1;
            G(u8, 0x15) = t;
            G(u16, 0xA) = F(u16, 0xA);
            G(u16, 8) = 0;
            G(u16, 0xE) = F(u16, 0xE);
            G(u16, 0xC) = 0;
            G(s32, 0x30) = F(s32, 0x30);
            G(u8, 0x14) = F(u8, 0x14);
            G(u16, 0x40) = F(u16, 0x40) + 0x400;
            G(u16, 0x40) = D_80095098[func_8002A47C(F(s8, 1)) + 1] >> 7;
            a = func_8002A47C(F(s8, 1));
            b = func_8002A47C(F(s8, 1));
            a = (a + 1) * 4;
            G(s16, 0x42) = ((a + 0x20) % 16) | (((b + 9) / 4 + 0x1E0) << 6);
            G(u8*, 0x3C) = (u8*)SPAD20_800F1A90 +
                           SPAD20_800F1A90[func_8002A47C(F(s8, 1)) + 1];
        }
    }
}

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F1DC4(void* arg0, s32 arg1);
extern struct X4_BackgroundObj background_objects[3];
extern s16 D_800FD526;

void func_800F1BE8(void* arg0) {
    switch (D_800FD514) {
    case 0:
        if (background_objects[0].x_pos.i.hi >= 0x800) {
            D_800FD514++;
            background_objects[0].unk26 = 0x800;
            D_800FD52A = background_objects[0].unk28;
            background_objects[0].unk2A = 0x180;
            background_objects[0].unk28 = 0x180;
            M2C_FIELD(arg0, s8*, 0x89) = 1;
            M2C_FIELD(arg0, s8*, 0x5C) = 1;
            M2C_FIELD(arg0, s32*, 0x50) = 0;
            M2C_FIELD(arg0, s32*, 0x54) = 0;
        } else if (M2C_FIELD(arg0, s8*, 0x5) != 2) {
            func_800F1DC4(arg0, 0);
        }
        break;
    case 1:
        if (M2C_FIELD(D_800FD510, s8*, 0x5C) == 0) {
            D_800FD514++;
            D_800FD51D = 1;
            M2C_FIELD(arg0, s32*, 0x50) = 0;
            M2C_FIELD(arg0, s32*, 0x54) = 0;
            M2C_FIELD(arg0, s8*, 0x5) = 8;
            M2C_FIELD(arg0, s8*, 0x6) = 0;
        }
        func_800F1DC4(arg0, 1);
        break;
    case 2:
        if (background_objects[0].x_pos.i.hi >= 0x1080) {
            D_800FD514++;
            D_800FD526 = 0;
            background_objects[0].unk26 = 0x1080;
            D_800FD52A = background_objects[0].unk28;
            background_objects[0].unk2A = 0x300;
            background_objects[0].unk28 = 0x300;
            M2C_FIELD(arg0, s8*, 0x89) = 1;
            M2C_FIELD(arg0, s8*, 0x5C) = 1;
            M2C_FIELD(arg0, s32*, 0x50) = 0;
            M2C_FIELD(arg0, s32*, 0x54) = 0;
        }
        func_800F1DC4(arg0, 0);
        break;
    case 3:
        D_800FD526++;
        if (M2C_FIELD(D_800FD510, s8*, 0x5C) == 0) {
            D_800CCEED = 2;
            D_800FD514++;
            D_800FD51D = 1;
            M2C_FIELD(arg0, s32*, 0x50) = 0;
            M2C_FIELD(arg0, s32*, 0x54) = 0;
            M2C_FIELD(arg0, s8*, 0x5) = 9;
            M2C_FIELD(arg0, s8*, 0x6) = 0;
        }
        break;
    }
}

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_800F1DC4 (*(s32**)0x1F800020)

s32 func_8002A47C(s32);
void* enemy_slot_alloc();
s32 random_byte();
extern u32* D_80095098;
extern struct X4_BackgroundObj background_objects[3];
extern s16 D_800E9A1C[];

void func_800F1DC4(void* arg0, s32 arg1) {
    s16 offs[2][2];
    s32 sel;
    u8 t;
    void* obj;
    s8* p;

    __builtin_memcpy(offs, D_800E9A1C, 8);
    if ((s8)arg1 == 0) {
        sel = 1;
    } else {
        sel = random_byte() & 1;
    }
    t = M2C_FIELD(arg0, u8*, 0x84);
    if (t != 0) {
        M2C_FIELD(arg0, u8*, 0x84) = --t;
        if (t == 0) {
            obj = enemy_slot_alloc();
            if (obj != 0) {
                M2C_FIELD(obj, u8*, 0) = 0x41;
                M2C_FIELD(obj, u8*, 1) = 8;
                M2C_FIELD(obj, u8*, 2) = 0;
                M2C_FIELD(obj, s16*, 0xA) =
                    background_objects[0].x_pos.i.hi + offs[sel][0];
                M2C_FIELD(obj, s16*, 8) = 0;
                M2C_FIELD(obj, s16*, 0xE) =
                    background_objects[0].y_pos.i.hi + offs[sel][1];
                M2C_FIELD(obj, s16*, 0xC) = 0;
                M2C_FIELD(obj, u16*, 0x40) = D_80095098[func_8002A47C(8)] >> 7;
                M2C_FIELD(obj, s16*, 0x42) =
                    ((func_8002A47C(M2C_FIELD(obj, s8*, 1)) * 4 + 0x20) % 16) |
                    (((func_8002A47C(M2C_FIELD(obj, s8*, 1)) + 8) / 4 + 0x1E0)
                     << 6);
                M2C_FIELD(obj, u8**, 0x3C) =
                    (u8*)SPAD20_800F1DC4 +
                    SPAD20_800F1DC4[func_8002A47C(M2C_FIELD(obj, s8*, 1))];
                M2C_FIELD(arg0, u8*, 0x84) = 0;
            }
        }
    } else {
        for (p = g_enemies; p < g_enemies + 0x1D40; p += 0x9C) {
            if (p[0] != 0 && p[1] == 8) {
                return;
            }
        }
        M2C_FIELD(arg0, u8*, 0x84) = 0x78;
    }
}

#include "common.h"
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_800F1FBC (*(s32**)0x1F800020)

s32 func_8002A47C(s32);
void* enemy_slot_alloc();
extern u32* D_80095098;
extern s16 D_800FD526;

void func_800F1FBC(void) {
    void* obj;

    if ((u16)D_800FD526 < ROCK_03_800F1904_TIME_LIMIT) {
        obj = enemy_slot_alloc();
        if (obj != 0) {
            M2C_FIELD(obj, u8*, 0) = 0x41;
            M2C_FIELD(obj, u8*, 1) = 0x1C;
            M2C_FIELD(obj, u8*, 2) = 1;
            M2C_FIELD(obj, s16*, 0xA) = 0x1120;
            M2C_FIELD(obj, s16*, 8) = 0;
            M2C_FIELD(obj, s16*, 0xE) = 0x360;
            M2C_FIELD(obj, s16*, 0xC) = 0;
            M2C_FIELD(obj, u16*, 0x40) = D_80095098[func_8002A47C(0x1C)] >> 7;
            M2C_FIELD(obj, s16*, 0x42) =
                ((func_8002A47C(M2C_FIELD(obj, s8*, 1)) * 4 + 0x20) % 16) |
                (((func_8002A47C(M2C_FIELD(obj, s8*, 1)) + 8) / 4 + 0x1E0)
                 << 6);
            M2C_FIELD(obj, u8**, 0x3C) =
                (u8*)SPAD20_800F1FBC +
                SPAD20_800F1FBC[func_8002A47C(M2C_FIELD(obj, s8*, 1))];
        }
    }
}

#define func_80048DC8 func_800F20D4
#define D_80077BC0 D_800FCA00
#include "../shared/d1000/func_80048DC8.c"
#undef func_80048DC8
#undef D_80077BC0

#define func_80041AB8 func_800F2120
#define D_80075FD8 D_800FCBAC
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "common.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern void (*D_800FCBE8[])(void*);

void func_800F215C(void* arg0) {
    if (D_8009716C == 0) {
        D_800FCBE8[M2C_FIELD(arg0, s8*, 0x4)](arg0);
        if (M2C_FIELD(arg0, s8*, 0x45) == -1) {
            M2C_FIELD(arg0, s8*, 0x3) = 0;
        }
    }
}

// clang-format off
#define func_800EC970 func_800F21C0
#define D_800FA900 D_800FB55C
#include "../shared/rock_10/func_800EC970.c"
#undef func_800EC970
#undef D_800FA900
// clang-format on

#include "common.h"
#include "mmx6/rock_11.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
void func_800F1BE8(void* arg0);
void func_800F3D24(u8* self);
extern void (*D_800FCA14[])(void*);

void func_800F2208(void* arg0) {
    s32 r;

    M2C_FIELD(arg0, s16*, 0xA) = 0xA0;
    M2C_FIELD(arg0, s16*, 0xE) = 0x88;
    animate_object();
    D_800FCA14[M2C_FIELD(arg0, s8*, 5)](arg0);
    func_800F3D24(arg0);
    r = check_enemy_hits(arg0);
    if (r < 0) {
        M2C_FIELD(arg0, s8*, 0x5C) = 0;
    } else if (r > 0 && r != 0x7F) {
        if (r == 7 || r == 0x10 || r == 0x2B) {
            if (M2C_FIELD(arg0, s8*, 5) != 0xA) {
                D_800FD51D = 1;
                M2C_FIELD(arg0, s8*, 5) = 0xA;
                M2C_FIELD(arg0, s8*, 6) = 0;
            }
        }
    }
    func_80030ECC(arg0);
    func_800F1BE8(arg0);
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F22DC(void) {
    ZeroObjectState();
}

#include "common.h"

#define M2C_UNK s32

s32 func_8002CA54(); /* extern */

void func_800F22FC(void) {
    func_8002CA54();
}

#define func_8003744C func_800F231C
#define D_80073C1C D_800FCA40
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8003D308(M2C_UNK, M2C_UNK); /* extern */

void func_800F2358(void* arg0) {
    func_8003D308(0x14, 0x40);
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}
