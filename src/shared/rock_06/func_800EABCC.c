// rolefeed (3.1 T4): func_800EABCC of src/rock_06/E9860.c
// clang-format off

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();   /* extern */
void animate_object(); /* extern */
extern M2C_UNK D_8007433C;
extern M2C_UNK D_800F369C;
extern M2C_UNK D_800F36A0;
extern M2C_UNK D_800F36A4;

void func_800EABCC(void* arg0) {
    switch (M2C_FIELD(arg0, s8*, 6)) {
    case 0:
        M2C_FIELD(arg0, s8*, 6)++;
        set_animation(arg0, 5);
        M2C_FIELD(arg0, s16*, 0x7C) = 0x3C;
    case 1:
        if (M2C_FIELD(arg0, s8*, 0x45) != 0) {
            M2C_FIELD(arg0, s32**, 0x58) = &D_8007433C;
            M2C_FIELD(arg0, s32**, 0x54) = &D_800F36A0;
            M2C_FIELD(arg0, s32**, 0x50) = &D_800F36A0;
        }
        if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
            M2C_FIELD(arg0, s8*, 6)++;
            set_animation(arg0, 6);
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s8*, 0x46) == 0) {
            ((void (*)(void*, s32))set_animation)(arg0, 1);
            M2C_FIELD(arg0, s32**, 0x58) = &D_800743DC;
            M2C_FIELD(arg0, s32**, 0x54) = &D_800F36A4;
            M2C_FIELD(arg0, s32**, 0x50) = &D_800F369C;
            {
                u8 l;
                u8 v;
                l = M2C_FIELD(arg0, u8*, 0x80);
                v = 0x78;
                do {
                    M2C_FIELD(arg0, s8*, 5) = 1;
                    M2C_FIELD(arg0, s8*, 6) = 0;
                } while (0);
                M2C_FIELD(arg0, u8*, 0x82) = v;
                M2C_FIELD(arg0, u8*, 0x80) = l & 0xFE;
            }
        }
        break;
    }
    animate_object(arg0);
}
