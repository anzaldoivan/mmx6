// rolefeed (3.1 T4): func_800F73B0 of src/rock_11/F0F30.c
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
#define M2C_UNK s32

s32 set_animation();
void move_object();
s32 func_800FA630(void*, s16, s16);
extern s16 D_800970AA;

#define F_U8(o) (*(u8*)((u8*)self + (o)))
#define F_S16(o) (*(s16*)((u8*)self + (o)))
#define F_S32(o) (*(s32*)((u8*)self + (o)))

void func_800F73B0(void* self) {
    s16 x;
    s32 d;
    s32 v;

    if (F_U8(0x15) == 0) {
        if (func_800FA630(self, F_S16(0xA) - 0x10, F_S16(0xE)) != 0) {
            ((void (*)(void*, s32))set_animation)(self, 0xC);
            F_S32(0x50) = 0;
            F_U8(0x6) = 4;
            F_S16(0xA) -= 0x12;
            return;
        }
        if (F_U8(0x70) & 2) {
            F_U8(0x6)++;
            return;
        }
    } else if (F_U8(0x15) == 0x40) {
        if (func_800FA630(self, F_S16(0xA) + 0x10, F_S16(0xE)) != 0) {
            ((void (*)(void*, s32))set_animation)(self, 0xC);
            F_S32(0x50) = 0;
            F_U8(0x6) = 4;
            F_S16(0xA) += 0x12;
            return;
        }
        if (F_U8(0x70) & 1) {
            F_U8(0x6)++;
            return;
        }
    }
    x = F_S16(0xA);
    d = x - D_800970AA;
    if (d >= 0 ? d < 9 : D_800970AA - x < 9) {
        F_U8(0x6)++;
        return;
    }
    if (F_S32(0x84) == 1) {
        ((void (*)(void*, s32))set_animation)(self, 0xC);
        if (F_U8(0x15) == 0) {
            v = (u16)F_S16(0xA) - 0x12;
        } else {
            v = (u16)F_S16(0xA) + 0x12;
        }
        F_S16(0xA) = v;
        F_S32(0x50) = 0;
        F_U8(0x6) = 4;
        return;
    }
    move_object(self);
}
