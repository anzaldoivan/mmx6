// rolefeed (3.1 T4): func_800EA8A8 of src/rock_24/E9860.c
#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
M2C_UNK player_set_animation(void*, M2C_UNK);
M2C_UNK func_8003CDF0();
void func_8003F000(void* arg0);
M2C_UNK refresh_weapon_state(void*);

// clang-format on

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define F(expr, type, offset) (*(type*)((u8*)(expr) + (offset)))
#define SPAD_4C (*(u8**)0x1F80004C)

s32 set_animation();
s32 func_8002A47C(s32);
void func_800EB76C(void*, u8);
void func_800EB8B8();

extern s32 D_800F669C;
extern s32 D_800F66A0;
extern s32 D_800F6728;

void func_800EA8A8(void* self) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u8 byte;

    F(self, u8, 0x60) = 4;
    F(self, u8, 0x5C) = 4;
    F(self, u8, 0x61) = 0;
    F(self, u8, 0x3) = 0;
    F(self, void*, 0x30) = &D_800F6728;
    byte = D_800970B4;
    F(self, u8, 0x16) = 7;
    d = F(self, s32, 0x8);
    c = F(self, s32, 0xC);
    F(self, u8, 0x67) = 0;
    F(self, void*, 0x58) = &D_800743DC;
    F(self, s32, 0x20) = 0;
    F(self, s32, 0x24) = 0;
    F(self, s32, 0x28) = 0;
    F(self, s32, 0x2C) = 0;
    F(self, u8, 0x15) = 0;
    F(self, u8, 0x14) = byte;
    F(self, s32, 0x18) = d;
    F(self, s32, 0x1C) = c;
    ((void (*)(void*, s32, s32, u8))set_animation)(self, 0, c, byte);
    F(self, u8, 0x3) = 0;
    F(self, s32, 0x68) = 0;
    F(self, void*, 0x50) = &D_800F669C;
    F(self, void*, 0x54) = &D_800F66A0;
    if (F(self, s8, 0x2) == 0) {
        func_800EB8B8(self);
        SPAD_4C[0x88] = 0;
        if (F(self, u8, 0x15) == 0) {
            F(self, s16, 0xA) += 0x20;
        } else {
            F(self, s16, 0xA) -= 0x20;
        }
        func_800EB76C(self, 0x10);
        func_800EB76C(self, 0x11);
        func_800EB76C(self, 0x12);
        func_800EB76C(self, 0x13);
        if (D_800CCF38 >= 2) {
            F(self, u8, 0x5) = 6;
        } else {
            F(self, u8, 0x5) = 2;
        }
    } else {
        F(self, u8, 0x5) = 3;
        a = func_8002A47C(F(self, s8, 0x1));
        b = func_8002A47C(F(self, s8, 0x1));
        F(self, s16, 0x42) =
            ((a * 4 + 0x21) % 16) | (((b + 8) / 4 + 0x1E0) << 6);
    }
    func_800EB8B8(self);
    F(self, u8, 0x4) = 1;
    F(self, u8, 0x6) = 0;
}
