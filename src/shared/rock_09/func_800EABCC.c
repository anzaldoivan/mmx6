// rolefeed (3.1 T4): func_800EABCC of src/rock_09/E9860.c
#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#undef g_Player
extern struct X4_PlayerObj g_Player;

void func_800E9970(s8* self, s8* parent);
void func_800E9A60(struct X4_VisualObj* arg0, struct X4_PlayerObj* arg1);

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD (*(u8**)0x1F80004C)

s32 set_animation();
void func_800EB284();
extern s32 D_800F5C28;
extern s32 D_800F5B98;
extern s32 D_800F5B9C;

void func_800EABCC(void* arg0) {
    s8 v;
    s32 c;
    u8 b;
    s32 e;
    void* q;
    void* q54;
    s32 t;

    M2C_FIELD(arg0, u8*, 0x60) = 4;
    M2C_FIELD(arg0, u8*, 0x5C) = 6;
    M2C_FIELD(arg0, u8*, 0x61) = 0;
    M2C_FIELD(arg0, u8*, 0x3) = 0;
    M2C_FIELD(arg0, void**, 0x30) = &D_800F5C28;
    b = D_800970B4;
    do {
        t = 7;
        M2C_FIELD(arg0, u8*, 0x16) = t;
    } while (0);
    q = &D_800743DC;
    M2C_FIELD(arg0, void**, 0x58) = q;
    q = &D_800F5B98;
    do {
        q54 = &D_800F5B9C;
        M2C_FIELD(arg0, void**, 0x50) = q;
        e = M2C_FIELD(arg0, s32*, 0x8);
        c = M2C_FIELD(arg0, s32*, 0xC);
    } while (0);
    M2C_FIELD(arg0, u8*, 0x15) = 0;
    M2C_FIELD(arg0, u8*, 0x67) = 0;
    M2C_FIELD(arg0, s32*, 0x20) = 0;
    M2C_FIELD(arg0, s32*, 0x24) = 0;
    M2C_FIELD(arg0, s32*, 0x28) = 0;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    M2C_FIELD(arg0, u8*, 0x3) = 0;
    M2C_FIELD(arg0, s32*, 0x68) = 0;
    M2C_FIELD(arg0, void**, 0x54) = q54;
    M2C_FIELD(arg0, u8*, 0x14) = b;
    M2C_FIELD(arg0, s32*, 0x18) = e;
    M2C_FIELD(arg0, s32*, 0x1C) = c;
    M2C_FIELD(SPAD, s16*, 0x80) = 0x1E;
    func_800EB284(arg0);
    if (M2C_FIELD(arg0, s8*, 2) == 0) {
        set_animation(arg0, 0);
        v = 2;
    } else {
        set_animation(arg0, 3);
        v = 3;
    }
    M2C_FIELD(arg0, s8*, 5) = v;
    do {
        func_800EB284(arg0);
        t = 1;
        M2C_FIELD(arg0, u8*, 4) = t;
        M2C_FIELD(arg0, u8*, 6) = 0;
    } while (0);
}
