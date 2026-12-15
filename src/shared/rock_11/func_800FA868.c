// rolefeed (3.1 T4): func_800FA868 of src/rock_11/F0F30.c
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

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s32 D_800FD46C[];
extern s32 D_800FD478[];

#define F(type, off) M2C_FIELD(arg0, type*, off)

void func_800FA868(void* arg0) {
    F(s32, 0x54) = 0;
    F(s32*, 0x50) = D_800FD46C;
    F(s32*, 0x68) = D_800FD478;
    if (F(u8, 0x15) == 0) {
        F(s32, 0x20) = 0xFFFEC000;
    } else {
        F(s32, 0x20) = 0x14000;
    }
    if ((F(u8, 0x2) & 0xF) == 1) {
        F(s32, 0x20) = F(s32, 0x20) * 2;
    }
    F(s32, 0x24) = 0;
    F(u8, 0x6) = F(u8, 0x6) + 1;
}
