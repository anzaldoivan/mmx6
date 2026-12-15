// rolefeed (3.1 T4): func_800EEE14 of src/rock_04/E9860.c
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

#include "common.h"
#define M2C_UNK s32

void animate_object();
extern s32 D_800F6C50[];
extern s32 D_800F6C58[];

#define UB(p, o) (*(u8*)((u8*)(p) + (o)))
#define H(p, o) (*(s16*)((u8*)(p) + (o)))
#define W(p, o) (*(s32*)((u8*)(p) + (o)))

void func_800EEE14(void* arg0) {
    animate_object();
    {
        s32 t = H(arg0, 0x7C);
        if (t != 0) {
            W(arg0, 0x54) = 0;
            W(arg0, 0x50) = 0;
            H(arg0, 0x7C)--;
            UB(arg0, 3) ^= 1;
            return;
        }
    }
    UB(arg0, 5) = 1;
    UB(arg0, 3) = 1;
    W(arg0, 0x54) = (s32)&D_800F6C58[UB(arg0, 0x80)];
    W(arg0, 0x50) = (s32)&D_800F6C50[UB(arg0, 0x80)];
}
