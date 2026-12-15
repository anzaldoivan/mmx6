// rolefeed (3.1 T4): func_800F84A8 of src/rock_11/F0F30.c
#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK open_text_box(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK load_palette(M2C_UNK, M2C_UNK*, M2C_UNK);
M2C_UNK func_8002B410(M2C_UNK*, M2C_UNK*, M2C_UNK, s32, s32);
s32 is_text_box_seen(M2C_UNK);
M2C_UNK set_text_box_seen(M2C_UNK);

#define F(type, off) M2C_FIELD(self, type*, off)

#include "common.h"

s32 func_800FA4F8(void* arg0, s16 arg1, s32 arg2);
extern u16 D_80097222;
#define CALL func_800FA4F8

void func_800F84A8(void* arg0, s32 arg1) {
    s32 one = 1;
    s32 kind = *((u8*)arg0 + 2) & 0xF;

    switch (kind) {
    case 0:
        arg1 = CALL((u8*)arg0 + 0xC, D_80097222 + 0xF2, 0x50000);
        break;
    case 1:
        arg1 = CALL((u8*)arg0 + 0xC, D_80097222 + 0xC2, 0x50000);
        break;
    case 2:
        arg1 = CALL((u8*)arg0 + 0xC, D_80097222 + 0x92, 0x50000);
        break;
    }
    if (arg1 != 0) {
        *(s16*)((u8*)arg0 + 0x7C) = 0xE10;
        *((u8*)arg0 + 5) += one;
    }
}
