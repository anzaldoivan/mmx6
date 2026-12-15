// rolefeed (3.1 T4): func_800F7F70 of src/rock_11/F0F30.c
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
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void* alloc_class3_slot();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
extern s8* D_800FDA74;

void func_800F7F70(void* arg0) {
    void* p;
    s32 v;
    s16 r;
    s16 h;

    if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        M2C_FIELD(arg0, u8*, 0x5) = 2;
        p = alloc_class3_slot();
        if (p != 0) {
            M2C_FIELD(p, u8*, 0x0) = 1;
            M2C_FIELD(p, u8*, 0x1) = 0x1A;
            M2C_FIELD(p, s16*, 0xA) = M2C_FIELD(arg0, s16*, 0xA);
            M2C_FIELD(p, s16*, 0xE) = M2C_FIELD(arg0, s16*, 0xE);
            D_800FDA74 = p;
        }
    }
    ((void (*)(void*, s32, s32))func_8002CCB0)(arg0, 0x60, 0x60);
    {
        s32 q;
        q = M2C_FIELD(arg0, u16*, 0x7E) - 1;
        M2C_FIELD(arg0, s16*, 0x7E) = q;
        h = q;
    }
    if (h != -1) {
        return;
    }
    M2C_FIELD(arg0, u16*, 0x42) ^= 0x8000;
    M2C_FIELD(arg0, s8*, 0x61) -= 5;
    if (M2C_FIELD(arg0, s8*, 0x61) >= 0x1A) {
        M2C_FIELD(arg0, s8*, 0x61) = 0;
    }
    v = M2C_FIELD(arg0, s8*, 0x61);
    if (v >= 6) {
        r = v;
    } else {
        r = 5;
    }
    M2C_FIELD(arg0, s16*, 0x7E) = r;
}
