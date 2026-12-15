// rolefeed (3.1 T4): func_800EE78C of src/rock_04/E9860.c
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

s32 play_sound();
void animate_object();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
void func_8002F288();
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
extern s32 D_800F6C50[];
extern s32 D_800F6C58[];
extern M2C_UNK D_800F6CE0;

#define UB(p, o) (*(u8*)((u8*)(p) + (o)))
#define H(p, o) (*(s16*)((u8*)(p) + (o)))
#define W(p, o) (*(s32*)((u8*)(p) + (o)))

void func_800EE78C(void* arg0) {
    s32 t;

    if (H(arg0, 0x7C) != 0) {
        W(arg0, 0x54) = 0;
        W(arg0, 0x50) = 0;
        H(arg0, 0x7C)--;
        UB(arg0, 3) ^= 1;
        return;
    }
    if (((UB(arg0, 0x70) & 1) && W(arg0, 0x20) > 0) ||
        ((UB(arg0, 0x70) & 2) && W(arg0, 0x20) < 0)) {
        play_sound(2, 0x11, arg0);
        ((void (*)(M2C_UNK, M2C_UNK*, void*))func_800477E4)(3, &D_800F6CE0,
                                                            arg0);
        {
            s32 c = 2;
            UB(arg0, 4) = c;
        }
    }
    UB(arg0, 3) = 1;
    W(arg0, 0x54) = (s32)&D_800F6C58[UB(arg0, 0x80)];
    W(arg0, 0x50) = (s32)&D_800F6C50[UB(arg0, 0x80)];
    animate_object(arg0);
    ((void (*)(void*))apply_object_motion)(arg0);
    t = UB(arg0, 0x70);
    if (t & 8) {
        W(arg0, 0x24) = 0x21000;
        W(arg0, 0x2C) = 0x1080;
        func_8002943C(8, 2, 2);
        play_sound(2, 0x11, arg0);
    }
    func_8002F288(arg0);
}
